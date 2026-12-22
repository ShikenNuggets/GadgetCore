#pragma once

#include <cstdint>
#include <limits>

#include "CoreMath.hpp"

namespace Gadget::Math
{
	static constexpr uint64_t LargestPrime = 18'446'744'073'709'551'557ULL; //Largest prime number that can be represented by a 64 bit integer

	[[nodiscard]] static inline bool IsPrime(uint64_t num)
	{
		if (num <= 1)
		{
			return false;
		}

		if (num == 2)
		{
			return true;
		}

		if (num % 2 == 0)
		{
			return false;
		}

		auto sqrtNum = Sqrt<uint64_t>(num); // TODO - constexpr in C++26
		for (uint64_t i = 3; i <= sqrtNum; i += 2)
		{
			if (num % i == 0)
			{
				return false;
			}
		}

		return true;
	}

	[[nodiscard]] static inline uint64_t NextPrime(uint64_t start)
	{
		if (start >= LargestPrime)
		{
			return 0;
		}

		for (uint64_t i = start + 1; i <= std::numeric_limits<uint64_t>::max(); i++)
		{
			if (IsPrime(i))
			{
				return i;
			}
		}

		return 0;
	}
}
