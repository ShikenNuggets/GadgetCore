#include <atomic>
#include <latch>
#include <semaphore>
#include <thread>

#include <catch2/catch_all.hpp>

#include <GCore/ThreadPool.hpp>

using namespace Gadget;

TEST_CASE("ThreadPool::~ThreadPool", "[thread_pool_destructor]")
{
	SECTION("Destroying an unstarted pool is safe")
	{
		const ThreadPool pool{};
		REQUIRE_FALSE(pool.IsBusy());
	}

	SECTION("Joins active workers safely without explicit Stop")
	{
		std::atomic<size_t> completed = 0;
		{
			ThreadPool pool;
			pool.Start(2);
			for (size_t i = 0; i < 16; ++i)
			{
				pool.QueueJob([&]()
				{
					completed.fetch_add(1, std::memory_order_relaxed);
				});
			}
		}

		REQUIRE(completed.load() == 16);
	}
}

TEST_CASE("ThreadPool::Start", "[thread_pool_start]")
{
	SECTION("Default Start spawns workers and runs queued work")
	{
		ThreadPool pool;
		pool.Start();

		std::latch done(1);
		bool ran = false;
		pool.QueueJob([&]()
		{
			ran = true;
			done.count_down();
		});

		done.wait();
		pool.Stop();

		REQUIRE(ran);
		REQUIRE_FALSE(pool.IsBusy());
	}

	SECTION("Explicit thread count executes jobs concurrently across workers")
	{
		constexpr size_t numWorkers = 4;
		ThreadPool pool;
		pool.Start(numWorkers);

		// Both jobs must run concurrently for arrive_and_wait() to unblock.
		std::latch concurrentGate(2);
		std::atomic<size_t> jobsCompleted = 0;

		for (size_t i = 0; i < 2; ++i)
		{
			pool.QueueJob([&]()
			{
				concurrentGate.arrive_and_wait();
				jobsCompleted.fetch_add(1, std::memory_order_relaxed);
			});
		}

		pool.Stop();
		REQUIRE(jobsCompleted.load() == 2);
		REQUIRE_FALSE(pool.IsBusy());
	}

	SECTION("Can be restarted after Stop")
	{
		ThreadPool pool;
		std::atomic<size_t> count = 0;

		pool.Start(2);
		pool.QueueJob([&]() { count.fetch_add(1, std::memory_order_relaxed); });
		pool.Stop();
		REQUIRE(count.load() == 1);
		REQUIRE_FALSE(pool.IsBusy());

		pool.Start(2);
		pool.QueueJob([&]() { count.fetch_add(1, std::memory_order_relaxed); });
		pool.Stop();
		REQUIRE(count.load() == 2);
		REQUIRE_FALSE(pool.IsBusy());
	}
}

TEST_CASE("ThreadPool::Stop", "[thread_pool_stop]")
{
	SECTION("Stop on an unstarted pool and repeated Stop calls are safe")
	{
		ThreadPool pool;
		pool.Stop();
		pool.Start(2);
		pool.Stop();
		pool.Stop();
		REQUIRE_FALSE(pool.IsBusy());
	}

	SECTION("Drains queued jobs before returning")
	{
		constexpr size_t queuedBehindCount = 64;

		ThreadPool pool;
		pool.Start(1);

		std::binary_semaphore workerBlocked(0);
		std::binary_semaphore releaseWorker(0);
		std::atomic<size_t> completed = 0;

		pool.QueueJob([&]()
		{
			workerBlocked.release();
			releaseWorker.acquire();
			completed.fetch_add(1, std::memory_order_relaxed);
		});

		// Hold the single worker so all remaining jobs sit queued before Stop().
		workerBlocked.acquire();
		for (size_t i = 0; i < queuedBehindCount; ++i)
		{
			pool.QueueJob([&]()
			{
				completed.fetch_add(1, std::memory_order_relaxed);
			});
		}

		REQUIRE(pool.IsBusy());
		releaseWorker.release();
		pool.Stop();

		REQUIRE(completed.load() == queuedBehindCount + 1);
		REQUIRE_FALSE(pool.IsBusy());
	}
}

TEST_CASE("ThreadPool::QueueJob", "[thread_pool_queue_job]")
{
	constexpr size_t jobCount = 32;

	ThreadPool pool;
	pool.Start(4);

	std::atomic<size_t> completed = 0;
	for (size_t i = 0; i < jobCount; ++i)
	{
		pool.QueueJob([&]()
		{
			completed.fetch_add(1, std::memory_order_relaxed);
		});
	}

	pool.Stop();
	REQUIRE(completed.load() == jobCount);
	REQUIRE_FALSE(pool.IsBusy());
}

TEST_CASE("ThreadPool::IsBusy", "[thread_pool_is_busy]")
{
	SECTION("Is false before Start and after Stop")
	{
		ThreadPool pool;
		REQUIRE_FALSE(pool.IsBusy());

		pool.Start(1);
		REQUIRE_FALSE(pool.IsBusy());

		pool.Stop();
		REQUIRE_FALSE(pool.IsBusy());
	}

	SECTION("Stays true while a job is executing even when the queue is empty")
	{
		ThreadPool pool;
		pool.Start(1);

		std::binary_semaphore jobStarted(0);
		std::binary_semaphore allowJobFinish(0);

		pool.QueueJob([&]()
		{
			jobStarted.release();
			allowJobFinish.acquire();
		});

		// Wait until the sole job has been popped from the queue and is actively running.
		jobStarted.acquire();
		REQUIRE(pool.IsBusy());

		allowJobFinish.release();
		pool.Stop();

		REQUIRE_FALSE(pool.IsBusy());
	}
}
