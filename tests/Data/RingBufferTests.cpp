#include <iostream>
#include <stdexcept>
#include <vector>

#include <catch2/catch_all.hpp>

#include <GCore/Data/RingBuffer.hpp>

using namespace Gadget;

TEST_CASE("RingBuffer::RingBuffer", "[ring_buffer_constructor]")
{
	const RingBuffer<int, 5> ringBuffer;
	REQUIRE(ringBuffer.IsEmpty());
	REQUIRE(!ringBuffer.IsFull());
}

TEST_CASE("RingBuffer::Add", "[ring_buffer_add]")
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

TEST_CASE("RingBuffer::Iteration", "[ring_buffer_iteration]")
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
