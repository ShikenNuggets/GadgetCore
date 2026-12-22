#include <stdexcept>
#include <utility>
#include <vector>

#include <catch2/catch_all.hpp>

#include <GCore/Data/RingBuffer.hpp>

#include "TestUtils.hpp"

using namespace Gadget;

TEST_CASE("RingBuffer::RingBuffer", "[ring_buffer_constructor]")
{
	const RingBuffer<int, 5> ringBuffer;
	REQUIRE(ringBuffer.IsEmpty());
	REQUIRE(!ringBuffer.IsFull());
}

TEST_CASE("RingBuffer::Add", "[ring_buffer_add]")
{
	SECTION("Wraps around and overwrites oldest")
	{
		RingBuffer<int, 2> ringBuffer;
		REQUIRE(ringBuffer.IsEmpty());
		REQUIRE(!ringBuffer.IsFull());

		ringBuffer.Add(0);
		REQUIRE(!ringBuffer.IsEmpty());
		REQUIRE(!ringBuffer.IsFull());
		REQUIRE(ringBuffer.GetOldest() == 0);
		REQUIRE(ringBuffer.GetNewest() == 0);

		ringBuffer.Add(1);
		REQUIRE(!ringBuffer.IsEmpty());
		REQUIRE(ringBuffer.IsFull());
		REQUIRE(ringBuffer.GetOldest() == 0);
		REQUIRE(ringBuffer.GetNewest() == 1);

		ringBuffer.Add(2);
		REQUIRE(!ringBuffer.IsEmpty());
		REQUIRE(ringBuffer.IsFull());
		REQUIRE(ringBuffer.GetOldest() == 1);
		REQUIRE(ringBuffer.GetNewest() == 2);

		ringBuffer.Add(3);
		REQUIRE(!ringBuffer.IsEmpty());
		REQUIRE(ringBuffer.IsFull());
		REQUIRE(ringBuffer.GetOldest() == 2);
		REQUIRE(ringBuffer.GetNewest() == 3);
	}

	SECTION("Multiple full wrap-arounds")
	{
		RingBuffer<int, 3> ringBuffer;
		for (int i = 0; i < 9; ++i)
		{
			ringBuffer.Add(i);
			REQUIRE(ringBuffer.GetNewest() == i);
			const int expectedOldest = (i < 3) ? 0 : (i - 2);
			REQUIRE(ringBuffer.GetOldest() == expectedOldest);
			REQUIRE(ringBuffer.IsFull() == (i >= 2));
		}
	}

	SECTION("Size == 1")
	{
		RingBuffer<int, 1> ringBuffer;
		REQUIRE(ringBuffer.IsEmpty());
		REQUIRE(!ringBuffer.IsFull());

		for (int i = 1; i <= 3; ++i)
		{
			ringBuffer.Add(i);
			REQUIRE(!ringBuffer.IsEmpty());
			REQUIRE(ringBuffer.IsFull());
			REQUIRE(ringBuffer.GetOldest() == i);
			REQUIRE(ringBuffer.GetNewest() == i);
		}
	}

	SECTION("Move-only type")
	{
		RingBuffer<TestUtils::MoveOnly, 2> moveOnlyBuffer;
		moveOnlyBuffer.Add(TestUtils::MoveOnly{ 1 });

		TestUtils::MoveOnly moved{ 2 };
		moveOnlyBuffer.Add(std::move(moved));
		REQUIRE(moveOnlyBuffer.GetOldest().value == 1);
		REQUIRE(moveOnlyBuffer.GetNewest().value == 2);

		moveOnlyBuffer.Add(TestUtils::MoveOnly{ 3 });
		REQUIRE(moveOnlyBuffer.GetOldest().value == 2);
		REQUIRE(moveOnlyBuffer.GetNewest().value == 3);
	}
}

TEST_CASE("RingBuffer::Emplace", "[ring_buffer_emplace]")
{
	SECTION("Constructs non-copyable, non-movable types in place")
	{
		RingBuffer<TestUtils::Immovable, 2> buffer;
		buffer.Emplace(1, 2);
		REQUIRE(buffer.GetOldest().a == 1);
		REQUIRE(buffer.GetOldest().b == 2);
		REQUIRE(buffer.GetNewest().a == 1);
		REQUIRE(buffer.GetNewest().b == 2);

		buffer.Emplace(3, 4);
		REQUIRE(buffer.GetOldest().a == 1);
		REQUIRE(buffer.GetOldest().b == 2);
		REQUIRE(buffer.GetNewest().a == 3);
		REQUIRE(buffer.GetNewest().b == 4);

		buffer.Emplace(5, 6);
		REQUIRE(buffer.GetOldest().a == 3);
		REQUIRE(buffer.GetOldest().b == 4);
		REQUIRE(buffer.GetNewest().a == 5);
		REQUIRE(buffer.GetNewest().b == 6);
	}

	SECTION("Performs no extra copies or moves")
	{
		struct Counters
		{
			int copies = 0;
			int moves = 0;
		};

		struct Tracked
		{
			int value;
			Counters* counters;

			Tracked(int val, Counters* inCounters)
				: value(val)
				, counters(inCounters)
			{
			}

			Tracked(const Tracked& other)
				: value(other.value)
				, counters(other.counters)
			{
				++counters->copies;
			}

			Tracked(Tracked&& other) noexcept
				: value(other.value)
				, counters(other.counters)
			{
				++counters->moves;
			}

			Tracked& operator=(const Tracked&) = delete;
			Tracked& operator=(Tracked&&) = delete;
			~Tracked() = default;
		};

		Counters counters;
		RingBuffer<Tracked, 2> buffer;

		const Tracked lvalue{ 1, &counters };
		buffer.Add(lvalue);
		REQUIRE(counters.copies == 1);
		REQUIRE(counters.moves == 0);

		Tracked rvalue{ 2, &counters };
		buffer.Add(std::move(rvalue));
		REQUIRE(counters.copies == 1);
		REQUIRE(counters.moves == 1);

		buffer.Emplace(3, &counters);
		REQUIRE(counters.copies == 1);
		REQUIRE(counters.moves == 1);
		REQUIRE(buffer.GetOldest().value == 2);
		REQUIRE(buffer.GetNewest().value == 3);
	}
}

TEST_CASE("RingBuffer::Iteration", "[ring_buffer_iteration]")
{
	SECTION("Empty buffer")
	{
		const RingBuffer<int, 3> ringBuffer;
		std::vector<int> values;
		for (const auto& i : ringBuffer)
		{
			values.push_back(i);
		}

		REQUIRE(values.empty());
	}

	SECTION("Partial fill")
	{
		RingBuffer<int, 3> ringBuffer;
		ringBuffer.Add(1);
		ringBuffer.Add(2);

		std::vector<int> values;
		for (const auto& i : ringBuffer)
		{
			values.push_back(i);
		}

		REQUIRE(values == std::vector<int>{ 1, 2 });
	}

	SECTION("After wrap-around")
	{
		RingBuffer<int, 3> ringBuffer;

		ringBuffer.Add(1);
		ringBuffer.Add(2);
		ringBuffer.Add(3);
		ringBuffer.Add(4);

		std::vector<int> values;
		for (const auto& i : ringBuffer)
		{
			values.push_back(i);
		}

		REQUIRE(values == std::vector<int>{ 2, 3, 4 });
	}

	SECTION("After multiple full wrap-arounds")
	{
		RingBuffer<int, 3> ringBuffer;
		for (int i = 1; i <= 8; ++i)
		{
			ringBuffer.Add(i);
		}

		const auto& constBuffer = ringBuffer;
		std::vector<int> values;
		for (const auto& i : constBuffer)
		{
			values.push_back(i);
		}

		REQUIRE(values == std::vector<int>{ 6, 7, 8 });
	}

	SECTION("Size == 1")
	{
		RingBuffer<int, 1> ringBuffer;
		std::vector<int> values;
		for (const auto& i : ringBuffer)
		{
			values.push_back(i);
		}
		REQUIRE(values.empty());

		ringBuffer.Add(1);
		ringBuffer.Add(2);
		ringBuffer.Add(3);

		values.clear();
		for (const auto& i : ringBuffer)
		{
			values.push_back(i);
		}
		REQUIRE(values == std::vector<int>{ 3 });
	}
}

TEST_CASE("RingBuffer::GetOldest", "[ring_buffer_get_oldest]")
{
	const RingBuffer<int, 2> ringBuffer;
	REQUIRE(ringBuffer.IsEmpty()); // Sanity check
	REQUIRE_THROWS_AS(ringBuffer.GetOldest(), std::out_of_range);
}

TEST_CASE("RingBuffer::GetNewest", "[ring_buffer_get_newest]")
{
	const RingBuffer<int, 2> ringBuffer;
	REQUIRE(ringBuffer.IsEmpty()); // Sanity check
	REQUIRE_THROWS_AS(ringBuffer.GetNewest(), std::out_of_range);
}
