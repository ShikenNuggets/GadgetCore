#include <limits>

#include <catch2/catch_all.hpp>

#include "GCore/Math/Prime.hpp"

using namespace Gadget;

TEST_CASE("Math::IsPrime", "[math_is_prime]")
{
	REQUIRE(!Math::IsPrime(0));
	REQUIRE(!Math::IsPrime(1));
	REQUIRE(Math::IsPrime(2));
	REQUIRE(Math::IsPrime(3));
	REQUIRE(!Math::IsPrime(4));
	REQUIRE(Math::IsPrime(5));
	REQUIRE(!Math::IsPrime(6));
	REQUIRE(Math::IsPrime(7));

	SECTION("Small-prime sieve boundary")
	{
		REQUIRE(Math::IsPrime(37));
		REQUIRE(Math::IsPrime(41));
		REQUIRE(!Math::IsPrime(41ULL * 41ULL));
		REQUIRE(Math::IsPrime(1693));
	}

	SECTION("Carmichael numbers")
	{
		REQUIRE(!Math::IsPrime(561));
		REQUIRE(!Math::IsPrime(1105));
		REQUIRE(!Math::IsPrime(1729));
	}

	SECTION("Large 64-bit values")
	{
		REQUIRE(Math::IsPrime(Math::LargestPrime));
		REQUIRE(!Math::IsPrime(Math::LargestPrime - 1));
		REQUIRE(!Math::IsPrime(Math::LargestPrime - 2));
		REQUIRE(!Math::IsPrime(4294967291ULL * 4294967291ULL));
		REQUIRE(!Math::IsPrime(std::numeric_limits<uint64_t>::max()));
		static_assert(Math::IsPrime(Math::LargestPrime));
	}
}

TEST_CASE("Math::NextPrime", "[math_next_prime]")
{
	REQUIRE(Math::NextPrime(0) == 2);
	REQUIRE(Math::NextPrime(1) == 2);
	REQUIRE(Math::NextPrime(2) == 3);
	REQUIRE(Math::NextPrime(3) == 5);
	REQUIRE(Math::NextPrime(4) == 5);
	REQUIRE(Math::NextPrime(5) == 7);
	REQUIRE(Math::NextPrime(6) == 7);
	REQUIRE(Math::NextPrime(7) == 11);
	REQUIRE(Math::NextPrime(37) == 41);
	REQUIRE(Math::NextPrime(Math::LargestPrime) == 0);
}
