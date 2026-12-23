#pragma once

#include <array>
#include <bit>
#include <cstdint>
#include <limits>

namespace Gadget::Math
{
	namespace Internal
	{
		template <typename Combine>
		[[nodiscard]] static inline constexpr uint64_t BinaryFold(uint64_t value, uint64_t count, uint64_t identity, Combine combine) noexcept
		{
			uint64_t result = identity;
			while (count > 0)
			{
				if ((count & 1ULL) != 0)
				{
					result = combine(result, value);
				}

				count >>= 1;
				if (count > 0)
				{
					value = combine(value, value);
				}
			}

			return result;
		}

		[[nodiscard]] static inline constexpr uint64_t MulMod(uint64_t a, uint64_t b, uint64_t mod) noexcept
		{
#if defined(__SIZEOF_INT128__) && !defined(_MSC_VER)
			__extension__ using uint128_t = unsigned __int128;
			return static_cast<uint64_t>((static_cast<uint128_t>(a) * static_cast<uint128_t>(b)) % static_cast<uint128_t>(mod));
#else
			auto func = [mod](uint64_t x, uint64_t y) constexpr noexcept -> uint64_t
			{
				return (x >= mod - y) ? (x - (mod - y)) : (x + y);
			};

			return BinaryFold(a % mod, b, 0, func);
#endif
		}

		[[nodiscard]] static inline constexpr uint64_t PowMod(uint64_t base, uint64_t exp, uint64_t mod) noexcept
		{
			auto func = [mod](uint64_t x, uint64_t y) constexpr noexcept -> uint64_t
			{
				return MulMod(x, y, mod);
			};

			return BinaryFold(base % mod, exp, 1, func);
		}

		[[nodiscard]] static inline constexpr bool IsCompositeWitness(uint64_t num, uint64_t base, uint64_t d, int s) noexcept
		{
			uint64_t x = PowMod(base, d, num);
			if (x == 1 || x == num - 1)
			{
				return false;
			}

			for (int r = 1; r < s; ++r)
			{
				x = MulMod(x, x, num);
				if (x == num - 1)
				{
					return false;
				}
			}

			return true;
		}
	}

	static constexpr uint64_t LargestPrime = 18'446'744'073'709'551'557ULL; //Largest prime number that can be represented by a 64 bit integer

	[[nodiscard]] static inline constexpr bool IsPrime(uint64_t num) noexcept
	{
		if (num <= 1)
		{
			return false;
		}

		constexpr std::array<uint64_t, 12> witnessBases = { 2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37 };
		for (const auto p : witnessBases)
		{
			if (num == p)
			{
				return true;
			}

			if (num % p == 0)
			{
				return false;
			}
		}

		constexpr auto minUncheckedComposite = 41ULL * 41ULL;
		if (num < minUncheckedComposite)
		{
			return true;
		}

		const auto evenPart = num - 1;
		const auto s = std::countr_zero(evenPart);
		const auto d = evenPart >> s;

		for (const auto base : witnessBases)
		{
			if (Internal::IsCompositeWitness(num, base, d, s))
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
