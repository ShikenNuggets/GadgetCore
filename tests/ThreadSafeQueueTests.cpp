#include <atomic>
#include <latch>
#include <memory>
#include <stop_token>
#include <string>
#include <thread>
#include <vector>

#include <catch2/catch_all.hpp>

#include <GCore/ThreadSafeQueue.hpp>

using namespace Gadget;

TEST_CASE("ThreadSafeQueue::Push", "[thread_safe_queue_push]")
{
	SECTION("Copies lvalues and preserves FIFO order")
	{
		ThreadSafeQueue<int> queue;
		const int first = 10;
		const int second = 20;
		queue.Push(first);
		queue.Push(second);

		int value = 0;
		REQUIRE(queue.Pop(value));
		REQUIRE(value == 10);
		REQUIRE(queue.Pop(value));
		REQUIRE(value == 20);
	}

	SECTION("Moves rvalues including move-only types")
	{
		ThreadSafeQueue<std::unique_ptr<int>> queue;
		queue.Push(std::make_unique<int>(42));

		std::unique_ptr<int> popped;
		REQUIRE(queue.Pop(popped));
		REQUIRE(popped != nullptr);
		REQUIRE(*popped == 42);
	}
}

TEST_CASE("ThreadSafeQueue::Emplace", "[thread_safe_queue_emplace]")
{
	SECTION("Constructs items in-place in FIFO order")
	{
		ThreadSafeQueue<std::string> queue;
		queue.Emplace(3, 'a');
		queue.Emplace("beta");

		std::string popped;
		REQUIRE(queue.Pop(popped));
		REQUIRE(popped == "aaa");
		REQUIRE(queue.Pop(popped));
		REQUIRE(popped == "beta");
	}

	SECTION("Supports move-only types")
	{
		ThreadSafeQueue<std::unique_ptr<int>> queue;
		queue.Emplace(std::make_unique<int>(84));

		std::unique_ptr<int> popped;
		REQUIRE(queue.Pop(popped));
		REQUIRE(popped != nullptr);
		REQUIRE(*popped == 84);
	}
}

TEST_CASE("ThreadSafeQueue::Pop", "[thread_safe_queue_pop]")
{
	SECTION("Returns false when empty and leaves outValue unchanged")
	{
		ThreadSafeQueue<int> queue;
		int value = 99;
		REQUIRE_FALSE(queue.Pop(value));
		REQUIRE(value == 99);
	}

	SECTION("Pops items in FIFO order and moves out values")
	{
		ThreadSafeQueue<std::unique_ptr<int>> queue;
		queue.Push(std::make_unique<int>(1));
		queue.Push(std::make_unique<int>(2));

		std::unique_ptr<int> popped;
		REQUIRE(queue.Pop(popped));
		REQUIRE(popped != nullptr);
		REQUIRE(*popped == 1);

		REQUIRE(queue.Pop(popped));
		REQUIRE(popped != nullptr);
		REQUIRE(*popped == 2);

		REQUIRE_FALSE(queue.Pop(popped));
	}
}

TEST_CASE("ThreadSafeQueue::WaitAndPop", "[thread_safe_queue_wait_and_pop]")
{
	SECTION("Returns immediately when queue already has items")
	{
		ThreadSafeQueue<int> queue;
		queue.Push(7);

		const std::stop_source stopSource;
		int popped = 0;
		REQUIRE(queue.WaitAndPop(popped, stopSource.get_token()));
		REQUIRE(popped == 7);
	}

	SECTION("Moves out move-only items")
	{
		ThreadSafeQueue<std::unique_ptr<int>> queue;
		queue.Emplace(std::make_unique<int>(64));

		const std::stop_source stopSource;
		std::unique_ptr<int> popped;
		REQUIRE(queue.WaitAndPop(popped, stopSource.get_token()));
		REQUIRE(popped != nullptr);
		REQUIRE(*popped == 64);
		REQUIRE(queue.IsEmpty());
	}

	SECTION("Blocks until item is pushed by another thread")
	{
		ThreadSafeQueue<int> queue;
		std::stop_source stopSource;
		std::latch consumerReady(1);
		int popped = 0;
		bool popSucceeded = false;

		std::jthread consumer([&]()
		{
			consumerReady.count_down();
			popSucceeded = queue.WaitAndPop(popped, stopSource.get_token());
		});

		consumerReady.wait();
		queue.Push(128);
		consumer.join();

		REQUIRE(popSucceeded);
		REQUIRE(popped == 128);
		REQUIRE(queue.IsEmpty());
	}

	SECTION("Unblocks and returns false when stop is requested on empty queue")
	{
		ThreadSafeQueue<int> queue;
		std::stop_source stopSource;
		std::latch consumerReady(1);
		int popped = -1;
		bool popSucceeded = true;

		std::jthread consumer([&]()
		{
			consumerReady.count_down();
			popSucceeded = queue.WaitAndPop(popped, stopSource.get_token());
		});

		consumerReady.wait();
		REQUIRE(stopSource.request_stop());
		consumer.join();

		REQUIRE_FALSE(popSucceeded);
		REQUIRE(popped == -1);
	}

	SECTION("Drains already queued items even when stop is already requested")
	{
		ThreadSafeQueue<int> queue;
		queue.Push(1);
		queue.Push(2);

		std::stop_source stopSource;
		REQUIRE(stopSource.request_stop());

		int popped = 0;
		REQUIRE(queue.WaitAndPop(popped, stopSource.get_token()));
		REQUIRE(popped == 1);
		REQUIRE(queue.WaitAndPop(popped, stopSource.get_token()));
		REQUIRE(popped == 2);
		REQUIRE_FALSE(queue.WaitAndPop(popped, stopSource.get_token()));
	}

	SECTION("Handles concurrent multi-producer multi-consumer workloads")
	{
		constexpr size_t numProducers = 4;
		constexpr size_t numConsumers = 4;
		constexpr size_t itemsPerProducer = 256;
		constexpr size_t totalItems = numProducers * itemsPerProducer;

		ThreadSafeQueue<size_t> queue;
		std::vector<std::atomic<size_t>> seenCounts(totalItems);
		std::latch producersDone(static_cast<std::ptrdiff_t>(numProducers));
		std::stop_source stopSource;

		std::vector<std::jthread> consumers;
		consumers.reserve(numConsumers);
		for (size_t c = 0; c < numConsumers; ++c)
		{
			consumers.emplace_back([&]()
			{
				size_t item = 0;
				while (queue.WaitAndPop(item, stopSource.get_token()))
				{
					seenCounts[item].fetch_add(1, std::memory_order_relaxed);
				}
			});
		}

		std::vector<std::jthread> producers;
		producers.reserve(numProducers);
		for (size_t p = 0; p < numProducers; ++p)
		{
			producers.emplace_back([&, p]()
			{
				const size_t base = p * itemsPerProducer;
				for (size_t i = 0; i < itemsPerProducer; ++i)
				{
					queue.Push(base + i);
				}
				producersDone.count_down();
			});
		}

		producersDone.wait();
		producers.clear();
		REQUIRE(stopSource.request_stop());
		consumers.clear();

		REQUIRE(queue.IsEmpty());
		for (size_t i = 0; i < totalItems; ++i)
		{
			REQUIRE(seenCounts[i].load() == 1);
		}
	}
}

TEST_CASE("ThreadSafeQueue::Clear", "[thread_safe_queue_clear]")
{
	ThreadSafeQueue<std::string> queue;
	queue.Emplace("alpha");
	queue.Emplace("beta");
	REQUIRE_FALSE(queue.IsEmpty());

	queue.Clear();
	REQUIRE(queue.IsEmpty());

	std::string popped;
	REQUIRE_FALSE(queue.Pop(popped));
}

TEST_CASE("ThreadSafeQueue::IsEmpty", "[thread_safe_queue_is_empty]")
{
	ThreadSafeQueue<int> queue;
	REQUIRE(queue.IsEmpty());

	queue.Push(1);
	REQUIRE_FALSE(queue.IsEmpty());

	int popped = 0;
	REQUIRE(queue.Pop(popped));
	REQUIRE(queue.IsEmpty());
}
