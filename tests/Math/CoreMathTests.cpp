#include <limits>
#include <tuple>
#include <type_traits>

#include <catch2/catch_all.hpp>

#include "GCore/Math/CoreMath.hpp"

using namespace Gadget;
using Catch::Approx;

using FloatTypes = std::tuple<float, double, long double, Gadget::Math::GFloat>;
using NumericTypes = std::tuple<int8_t, uint8_t, int16_t, uint16_t, int32_t, uint32_t, int64_t, uint64_t, float, double, long double, Gadget::Math::GFloat>;

TEMPLATE_LIST_TEST_CASE("Math::IsValidNumber", "[math_is_valid_number]", FloatTypes)
{
	REQUIRE(Math::IsValidNumber(static_cast<TestType>(0.0)));
	REQUIRE(Math::IsValidNumber(static_cast<TestType>(1024.0)));
	REQUIRE(!Math::IsValidNumber(Math::TInfinity<TestType>));
	REQUIRE(!Math::IsValidNumber(std::numeric_limits<TestType>::quiet_NaN()));
}

TEMPLATE_LIST_TEST_CASE("Math::DegreesToRadians", "[math_degrees_to_radians]", FloatTypes)
{
	REQUIRE(Math::IsNear(Math::DegreesToRadians(static_cast<TestType>(0.0)), static_cast<TestType>(0.0)));
	REQUIRE(Math::IsNear(Math::DegreesToRadians(static_cast<TestType>(90.0)), std::numbers::pi_v<TestType> / static_cast<TestType>(2.0)));
	REQUIRE(Math::IsNear(Math::DegreesToRadians(static_cast<TestType>(180.0)), std::numbers::pi_v<TestType>));
	REQUIRE(Math::IsNear(Math::DegreesToRadians(static_cast<TestType>(360.0)), std::numbers::pi_v<TestType> * static_cast<TestType>(2.0)));
}

TEMPLATE_LIST_TEST_CASE("Math::RadiansToDegrees", "[math_radians_to_degrees]", FloatTypes)
{
	REQUIRE(Math::IsNear(Math::RadiansToDegrees(static_cast<TestType>(0.0)), static_cast<TestType>(0.0)));
	REQUIRE(Math::RadiansToDegrees(std::numbers::pi_v<TestType> / static_cast<TestType>(2.0)) == Approx(90.0));
	REQUIRE(Math::RadiansToDegrees(std::numbers::pi_v<TestType>) == Approx(180.0));
	REQUIRE(Math::RadiansToDegrees(std::numbers::pi_v<TestType> * static_cast<TestType>(2.0)) == Approx(360.0));
}

TEMPLATE_LIST_TEST_CASE("Math::Sqrt", "[math_sqrt]", NumericTypes)
{
	if constexpr (Math::FloatLike<TestType>)
	{
		REQUIRE(Math::IsNear(Math::Sqrt(static_cast<TestType>(16.0)), static_cast<TestType>(4.0)));
		REQUIRE(Math::IsNear(Math::Sqrt(static_cast<TestType>(0.0)), static_cast<TestType>(0.0)));
		REQUIRE(Math::IsNear(Math::Sqrt(static_cast<TestType>(1.0)), static_cast<TestType>(1.0)));
		REQUIRE(!Math::IsValidNumber(Math::Sqrt(static_cast<TestType>(-1.0))));
	}
	else
	{
		REQUIRE(Math::Sqrt(static_cast<TestType>(16)) == static_cast<TestType>(4));
		REQUIRE(Math::Sqrt(static_cast<TestType>(0)) == static_cast<TestType>(0));
		REQUIRE(Math::Sqrt(static_cast<TestType>(1)) == static_cast<TestType>(1));
	}
}

TEMPLATE_LIST_TEST_CASE("Math::IsNearZero", "[math_is_near_zero]", FloatTypes)
{
	REQUIRE(Math::IsNearZero(static_cast<TestType>(0.0)));
	REQUIRE(Math::IsNearZero(static_cast<TestType>(-0.0)));

	REQUIRE_FALSE(Math::IsNearZero(static_cast<TestType>(0.001)));
	REQUIRE_FALSE(Math::IsNearZero(static_cast<TestType>(-0.001)));
	REQUIRE_FALSE(Math::IsNearZero(static_cast<TestType>(1.0)));
	REQUIRE_FALSE(Math::IsNearZero(static_cast<TestType>(-1.0)));

	REQUIRE_FALSE(Math::IsNearZero(Math::TInfinity<TestType>));
	REQUIRE_FALSE(Math::IsNearZero(std::numeric_limits<TestType>::quiet_NaN()));
	REQUIRE(Math::IsNearZero(std::numeric_limits<TestType>::denorm_min()));

	REQUIRE_FALSE(Math::IsNearZero(std::numeric_limits<TestType>::max()));
	REQUIRE_FALSE(Math::IsNearZero(-std::numeric_limits<TestType>::max()));
}

TEMPLATE_LIST_TEST_CASE("Math::IsNear", "[math_is_near]", FloatTypes)
{
	REQUIRE(Math::IsNear(static_cast<TestType>(0.0), static_cast<TestType>(0.0)));
	REQUIRE(Math::IsNear(static_cast<TestType>(1.0), static_cast<TestType>(1.0)));
	REQUIRE(Math::IsNear(static_cast<TestType>(1024.0), static_cast<TestType>(1024.0)));
	REQUIRE(Math::IsNear(static_cast<TestType>(0.00001), static_cast<TestType>(0.00001)));
	REQUIRE(Math::IsNear(static_cast<TestType>(0.0), static_cast<TestType>(-0.0)));

	REQUIRE_FALSE(Math::IsNear(static_cast<TestType>(0.0), static_cast<TestType>(1.0)));
	REQUIRE_FALSE(Math::IsNear(static_cast<TestType>(12.0), static_cast<TestType>(12.0 + 0.001)));
	REQUIRE_FALSE(Math::IsNear(static_cast<TestType>(1024.0), static_cast<TestType>(1024.0 + 0.001)));

	REQUIRE_FALSE(Math::IsNear(static_cast<TestType>(0.0), Math::TInfinity<TestType>));
	REQUIRE_FALSE(Math::IsNear(static_cast<TestType>(0.0), std::numeric_limits<TestType>::quiet_NaN()));
}

TEMPLATE_LIST_TEST_CASE("Math::SafeDivide", "[math_safe_divide]", FloatTypes)
{
	REQUIRE(Math::IsNear(Math::SafeDivide(static_cast<TestType>(9.0), static_cast<TestType>(3.0)), static_cast<TestType>(3.0)));
	REQUIRE(Math::IsNearZero(Math::SafeDivide(static_cast<TestType>(9.0), static_cast<TestType>(0.0))));
}

TEMPLATE_LIST_TEST_CASE("Math::Abs", "[math_abs]", NumericTypes)
{
	REQUIRE(Math::Abs(static_cast<TestType>(1)) == static_cast<TestType>(1));
	if constexpr (std::is_signed_v<TestType>)
	{
		REQUIRE(Math::Abs(static_cast<TestType>(-1)) == static_cast<TestType>(1));
	}

	if constexpr (std::numeric_limits<TestType>::max() >= 254)
	{
		REQUIRE(Math::Abs(static_cast<TestType>(254)) == static_cast<TestType>(254));
	}

	if constexpr (std::is_same_v<TestType, int64_t>)
	{
		constexpr int64_t beyondDoublePrecision = -9007199254740993LL;
		REQUIRE(Math::Abs(beyondDoublePrecision) == 9007199254740993LL);
		REQUIRE(Math::Abs(-std::numeric_limits<int64_t>::max()) == std::numeric_limits<int64_t>::max());
	}

	if constexpr (std::is_same_v<TestType, uint64_t>)
	{
		REQUIRE(Math::Abs(std::numeric_limits<uint64_t>::max()) == std::numeric_limits<uint64_t>::max());
	}

	if constexpr (Math::FloatLike<TestType>)
	{
		REQUIRE(Math::Abs(Math::TInfinity<TestType>) == Math::TInfinity<TestType>);
		REQUIRE(Math::Abs(-Math::TInfinity<TestType>) == Math::TInfinity<TestType>);
		REQUIRE(Math::Abs(static_cast<TestType>(-0.0)) == static_cast<TestType>(0.0));
	}
}

TEMPLATE_LIST_TEST_CASE("Math::Dot2D", "[math_dot_2d]", FloatTypes)
{
	REQUIRE(Math::IsNear(Math::Dot2D(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0)), static_cast<TestType>(11.0)));
	REQUIRE(Math::IsNear(Math::Dot2D(static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(5.0), static_cast<TestType>(7.0)), static_cast<TestType>(0.0)));
	REQUIRE(Math::IsNear(Math::Dot2D(static_cast<TestType>(-1.0), static_cast<TestType>(4.0), static_cast<TestType>(2.0), static_cast<TestType>(-3.0)), static_cast<TestType>(-14.0)));
}

TEMPLATE_LIST_TEST_CASE("Math::Dot3D", "[math_dot_3d]", FloatTypes)
{
	REQUIRE(Math::IsNear(Math::Dot3D(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0), static_cast<TestType>(5.0), static_cast<TestType>(6.0)), static_cast<TestType>(32.0)));
	REQUIRE(Math::IsNear(Math::Dot3D(static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(9.0), static_cast<TestType>(8.0), static_cast<TestType>(7.0)), static_cast<TestType>(0.0)));
	REQUIRE(Math::IsNear(Math::Dot3D(static_cast<TestType>(-1.0), static_cast<TestType>(2.0), static_cast<TestType>(-3.0), static_cast<TestType>(4.0), static_cast<TestType>(-5.0), static_cast<TestType>(6.0)), static_cast<TestType>(-32.0)));
}

TEMPLATE_LIST_TEST_CASE("Math::Dot4D", "[math_dot_4d]", FloatTypes)
{
	REQUIRE(Math::IsNear(Math::Dot4D(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0), static_cast<TestType>(5.0), static_cast<TestType>(6.0), static_cast<TestType>(7.0), static_cast<TestType>(8.0)), static_cast<TestType>(70.0)));
	REQUIRE(Math::IsNear(Math::Dot4D(static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(3.0), static_cast<TestType>(2.0), static_cast<TestType>(1.0), static_cast<TestType>(4.0)), static_cast<TestType>(0.0)));
	REQUIRE(Math::IsNear(Math::Dot4D(static_cast<TestType>(-1.0), static_cast<TestType>(2.0), static_cast<TestType>(-3.0), static_cast<TestType>(4.0), static_cast<TestType>(-4.0), static_cast<TestType>(3.0), static_cast<TestType>(-2.0), static_cast<TestType>(1.0)), static_cast<TestType>(20.0)));
}

TEMPLATE_LIST_TEST_CASE("Math::Clamp", "[math_clamp]", NumericTypes)
{
	REQUIRE(Math::Clamp(static_cast<TestType>(0), static_cast<TestType>(9), static_cast<TestType>(10)) == static_cast<TestType>(9));
	if constexpr (std::is_signed_v<TestType>)
	{
		REQUIRE(Math::Clamp(static_cast<TestType>(0), static_cast<TestType>(9), static_cast<TestType>(-10)) == static_cast<TestType>(0));
	}
	if constexpr (Math::FloatLike<TestType>)
	{
		REQUIRE(Math::IsNear(Math::Clamp(static_cast<TestType>(0.0), static_cast<TestType>(1.0), static_cast<TestType>(0.5)), static_cast<TestType>(0.5)));
		REQUIRE(Math::IsNear(Math::Clamp(static_cast<TestType>(0.0), static_cast<TestType>(1.0), std::numeric_limits<TestType>::quiet_NaN()), static_cast<TestType>(0.0)));
		REQUIRE(Math::IsNear(Math::Clamp(static_cast<TestType>(0.0), static_cast<TestType>(1.0), std::numeric_limits<TestType>::infinity()), static_cast<TestType>(1.0)));
	}
}

TEMPLATE_LIST_TEST_CASE("Math::SinR", "[math_sin_r]", FloatTypes)
{
	REQUIRE(Math::IsNear(Math::SinR(static_cast<TestType>(0.0)), static_cast<TestType>(0.0)));
	REQUIRE(Math::IsNear(Math::SinR(std::numbers::pi_v<TestType> / static_cast<TestType>(6.0)), static_cast<TestType>(0.5)));
	REQUIRE(Math::IsNear(Math::SinR(std::numbers::pi_v<TestType> / static_cast<TestType>(4.0)), std::sin(std::numbers::pi_v<TestType> / static_cast<TestType>(4.0))));
	REQUIRE(Math::IsNear(Math::SinR(std::numbers::pi_v<TestType> / static_cast<TestType>(2.0)), static_cast<TestType>(1.0)));
	REQUIRE(Math::IsNear(Math::SinR(std::numbers::pi_v<TestType>), static_cast<TestType>(0.0)));
	REQUIRE(Math::IsNear(Math::SinR(static_cast<TestType>(3.0) * std::numbers::pi_v<TestType> / static_cast<TestType>(2.0)), static_cast<TestType>(-1.0)));
	REQUIRE(Math::IsNear(Math::SinR(static_cast<TestType>(2.0) * std::numbers::pi_v<TestType>), static_cast<TestType>(0.0)));
}

TEMPLATE_LIST_TEST_CASE("Math::CosR", "[math_cos_r]", FloatTypes)
{
	REQUIRE(Math::IsNear(Math::CosR(static_cast<TestType>(0.0)), static_cast<TestType>(1.0)));
	REQUIRE(Math::IsNear(Math::CosR(std::numbers::pi_v<TestType> / static_cast<TestType>(6.0)), std::cos(std::numbers::pi_v<TestType> / static_cast<TestType>(6.0))));
	REQUIRE(Math::IsNear(Math::CosR(std::numbers::pi_v<TestType> / static_cast<TestType>(4.0)), std::cos(std::numbers::pi_v<TestType> / static_cast<TestType>(4.0))));
	REQUIRE(Math::IsNear(Math::CosR(std::numbers::pi_v<TestType> / static_cast<TestType>(2.0)), static_cast<TestType>(0.0)));
	REQUIRE(Math::IsNear(Math::CosR(std::numbers::pi_v<TestType>), static_cast<TestType>(-1.0)));
	REQUIRE(Math::IsNear(Math::CosR(static_cast<TestType>(3.0) * std::numbers::pi_v<TestType> / static_cast<TestType>(2.0)), static_cast<TestType>(0.0)));
	REQUIRE(Math::IsNear(Math::CosR(static_cast<TestType>(2.0) * std::numbers::pi_v<TestType>), static_cast<TestType>(1.0)));
}

TEMPLATE_LIST_TEST_CASE("Math::TanR", "[math_tan_r]", FloatTypes)
{
	REQUIRE(Math::IsNear(Math::TanR(static_cast<TestType>(0.0)), static_cast<TestType>(0.0)));
	REQUIRE(Math::IsNear(Math::TanR(std::numbers::pi_v<TestType> / static_cast<TestType>(4.0)), static_cast<TestType>(1.0)));
	REQUIRE(Math::IsNear(Math::TanR(std::numbers::pi_v<TestType> / static_cast<TestType>(6.0)), std::tan(std::numbers::pi_v<TestType> / static_cast<TestType>(6.0))));
	REQUIRE(Math::TanR(std::numbers::pi_v<TestType> / static_cast<TestType>(2.0)) == Approx(std::tan(std::numbers::pi_v<TestType> / static_cast<TestType>(2.0))));
	REQUIRE(Math::IsNear(Math::TanR(static_cast<TestType>(3.0) * std::numbers::pi_v<TestType> / static_cast<TestType>(4.0)), static_cast<TestType>(-1.0)));
	REQUIRE(Math::IsNear(Math::TanR(std::numbers::pi_v<TestType>), static_cast<TestType>(0.0)));
	REQUIRE(Math::TanR(static_cast<TestType>(3.0) * std::numbers::pi_v<TestType> / static_cast<TestType>(2.0)) == Approx(std::tan(static_cast<TestType>(3.0) * std::numbers::pi_v<TestType> / static_cast<TestType>(2.0))));
}

TEMPLATE_LIST_TEST_CASE("Math::Sin", "[math_sin]", FloatTypes)
{
	REQUIRE(Math::IsNear(Math::Sin(static_cast<TestType>(0.0)), static_cast<TestType>(0.0)));
	REQUIRE(Math::IsNear(Math::Sin(static_cast<TestType>(30.0)), static_cast<TestType>(0.5)));
	REQUIRE(Math::IsNear(Math::Sin(static_cast<TestType>(45.0)), std::sin(std::numbers::pi_v<TestType> / static_cast<TestType>(4.0))));
	REQUIRE(Math::IsNear(Math::Sin(static_cast<TestType>(90.0)), static_cast<TestType>(1.0)));
	REQUIRE(Math::IsNear(Math::Sin(static_cast<TestType>(180.0)), static_cast<TestType>(0.0)));
	REQUIRE(Math::IsNear(Math::Sin(static_cast<TestType>(270.0)), static_cast<TestType>(-1.0)));
	REQUIRE(Math::IsNear(Math::Sin(static_cast<TestType>(360.0)), static_cast<TestType>(0.0)));
}

TEMPLATE_LIST_TEST_CASE("Math::Cos", "[math_cos]", FloatTypes)
{
	REQUIRE(Math::IsNear(Math::Cos(static_cast<TestType>(0.0)), static_cast<TestType>(1.0)));
	REQUIRE(Math::IsNear(Math::Cos(static_cast<TestType>(30.0)), std::cos(std::numbers::pi_v<TestType> / static_cast<TestType>(6.0))));
	REQUIRE(Math::IsNear(Math::Cos(static_cast<TestType>(45.0)), std::cos(std::numbers::pi_v<TestType> / static_cast<TestType>(4.0))));
	REQUIRE(Math::IsNear(Math::Cos(static_cast<TestType>(90.0)), static_cast<TestType>(0.0)));
	REQUIRE(Math::IsNear(Math::Cos(static_cast<TestType>(180.0)), static_cast<TestType>(-1.0)));
	REQUIRE(Math::IsNear(Math::Cos(static_cast<TestType>(270.0)), static_cast<TestType>(0.0)));
	REQUIRE(Math::IsNear(Math::Cos(static_cast<TestType>(360.0)), static_cast<TestType>(1.0)));
}

TEMPLATE_LIST_TEST_CASE("Math::Tan", "[math_tan]", FloatTypes)
{
	REQUIRE(Math::IsNear(Math::Tan(static_cast<TestType>(0.0)), static_cast<TestType>(0.0)));
	REQUIRE(Math::IsNear(Math::Tan(static_cast<TestType>(45.0)), static_cast<TestType>(1.0)));
	REQUIRE(Math::Tan(static_cast<TestType>(90.0)) == Approx(std::tan(Math::DegreesToRadians(static_cast<TestType>(90.0)))));
	REQUIRE(Math::IsNear(Math::Tan(static_cast<TestType>(180.0)), static_cast<TestType>(0.0)));
	REQUIRE(Math::Tan(static_cast<TestType>(270.0)) == Approx(std::tan(Math::DegreesToRadians(static_cast<TestType>(270.0)))));
}

TEMPLATE_LIST_TEST_CASE("Math::AsinR", "[math_asin_r]", FloatTypes)
{
	REQUIRE(Math::IsNear(Math::AsinR(static_cast<TestType>(0.0)), Math::DegreesToRadians(static_cast<TestType>(0.0))));
	REQUIRE(Math::IsNear(Math::AsinR(static_cast<TestType>(0.5)), Math::DegreesToRadians(static_cast<TestType>(30.0))));
	REQUIRE(Math::IsNear(Math::AsinR(static_cast<TestType>(1.0)), Math::DegreesToRadians(static_cast<TestType>(90.0))));
	REQUIRE(Math::IsNear(Math::AsinR(static_cast<TestType>(-1.0)), Math::DegreesToRadians(static_cast<TestType>(-90.0))));
}

TEMPLATE_LIST_TEST_CASE("Math::AcosR", "[math_acos_r]", FloatTypes)
{
	REQUIRE(Math::IsNear(Math::AcosR(static_cast<TestType>(1.0)), Math::DegreesToRadians(static_cast<TestType>(0.0))));
	REQUIRE(Math::IsNear(Math::AcosR(static_cast<TestType>(0.5)), Math::DegreesToRadians(static_cast<TestType>(60.0))));
	REQUIRE(Math::IsNear(Math::AcosR(static_cast<TestType>(0.0)), Math::DegreesToRadians(static_cast<TestType>(90.0))));
	REQUIRE(Math::IsNear(Math::AcosR(static_cast<TestType>(-1.0)), Math::DegreesToRadians(static_cast<TestType>(180.0))));
}

TEMPLATE_LIST_TEST_CASE("Math::AtanR", "[math_atan_r]", FloatTypes)
{
	REQUIRE(Math::IsNear(Math::AtanR(static_cast<TestType>(0.0)), Math::DegreesToRadians(static_cast<TestType>(0.0))));
	REQUIRE(Math::IsNear(Math::AtanR(static_cast<TestType>(1.0)), Math::DegreesToRadians(static_cast<TestType>(45.0))));
	REQUIRE(Math::IsNear(Math::AtanR(static_cast<TestType>(-1.0)), Math::DegreesToRadians(static_cast<TestType>(-45.0))));
	REQUIRE(Math::IsNear(Math::AtanR(static_cast<TestType>(10.0)), Math::DegreesToRadians(static_cast<TestType>(84.289406))));
}

TEMPLATE_LIST_TEST_CASE("Math::Atan2R", "[math_atan2_r]", FloatTypes)
{
	REQUIRE(Math::IsNear(Math::Atan2R(static_cast<TestType>(0.0), static_cast<TestType>(0.0)), Math::DegreesToRadians(static_cast<TestType>(0.0))));
	REQUIRE(Math::IsNear(Math::Atan2R(static_cast<TestType>(1.0), static_cast<TestType>(1.0)), Math::DegreesToRadians(static_cast<TestType>(45.0))));
	REQUIRE(Math::IsNear(Math::Atan2R(static_cast<TestType>(-1.0), static_cast<TestType>(-1.0)), Math::DegreesToRadians(static_cast<TestType>(-135.0))));
	REQUIRE(Math::IsNear(Math::Atan2R(static_cast<TestType>(1.0), static_cast<TestType>(0.0)), Math::DegreesToRadians(static_cast<TestType>(90.0))));
	REQUIRE(Math::IsNear(Math::Atan2R(static_cast<TestType>(0.0), static_cast<TestType>(1.0)), Math::DegreesToRadians(static_cast<TestType>(0.0))));
}

TEMPLATE_LIST_TEST_CASE("Math::Asin", "[math_asin]", FloatTypes)
{
	REQUIRE(Math::IsNear(Math::Asin(static_cast<TestType>(0.0)), static_cast<TestType>(0.0)));
	REQUIRE(Math::IsNear(Math::Asin(static_cast<TestType>(0.5)), static_cast<TestType>(30.0)));
	REQUIRE(Math::IsNear(Math::Asin(static_cast<TestType>(1.0)), static_cast<TestType>(90.0)));
	REQUIRE(Math::IsNear(Math::Asin(static_cast<TestType>(-1.0)), static_cast<TestType>(-90.0)));
}

TEMPLATE_LIST_TEST_CASE("Math::Acos", "[math_acos]", FloatTypes)
{
	REQUIRE(Math::Acos(static_cast<TestType>(1.0)) == Approx(0.0).margin(Math::TNearZero<TestType>));
	REQUIRE(Math::Acos(static_cast<TestType>(0.5)) == Approx(60.0));
	REQUIRE(Math::Acos(static_cast<TestType>(0.0)) == Approx(90.0));
	REQUIRE(Math::Acos(static_cast<TestType>(-1.0)) == Approx(180.0));
}

TEMPLATE_LIST_TEST_CASE("Math::Atan", "[math_atan]", FloatTypes)
{
	REQUIRE(Math::IsNear(Math::Atan(static_cast<TestType>(0.0)), static_cast<TestType>(0.0)));
	REQUIRE(Math::IsNear(Math::Atan(static_cast<TestType>(1.0)), static_cast<TestType>(45.0)));
	REQUIRE(Math::IsNear(Math::Atan(static_cast<TestType>(-1.0)), static_cast<TestType>(-45.0)));
	REQUIRE(Math::IsNear(Math::Atan(static_cast<TestType>(10.0)), static_cast<TestType>(84.289406)));
}

TEMPLATE_LIST_TEST_CASE("Math::Atan2", "[math_atan2]", FloatTypes)
{
	REQUIRE(Math::IsNear(Math::Atan2(static_cast<TestType>(0.0), static_cast<TestType>(0.0)), static_cast<TestType>(0.0)));
	REQUIRE(Math::IsNear(Math::Atan2(static_cast<TestType>(1.0), static_cast<TestType>(1.0)), static_cast<TestType>(45.0)));
	REQUIRE(Math::IsNear(Math::Atan2(static_cast<TestType>(-1.0), static_cast<TestType>(-1.0)), static_cast<TestType>(-135.0)));
	REQUIRE(Math::IsNear(Math::Atan2(static_cast<TestType>(1.0), static_cast<TestType>(0.0)), static_cast<TestType>(90.0)));
	REQUIRE(Math::IsNear(Math::Atan2(static_cast<TestType>(0.0), static_cast<TestType>(1.0)), static_cast<TestType>(0.0)));
}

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

	//REQUIRE(Math::IsPrime(Math::LargestPrime)); // This is pretty slow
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
}

TEMPLATE_LIST_TEST_CASE("Math::IsInteger", "[math_is_integer]", FloatTypes)
{
	REQUIRE(Math::IsInteger(static_cast<TestType>(0.0)));
	REQUIRE(Math::IsInteger(static_cast<TestType>(1.0)));
	REQUIRE(Math::IsInteger(static_cast<TestType>(2.0)));
	REQUIRE(!Math::IsInteger(static_cast<TestType>(2.01)));
	REQUIRE(Math::IsInteger(static_cast<TestType>(-3.0)));
	REQUIRE(!Math::IsInteger(static_cast<TestType>(-3.9)));

	const auto epsilon = Math::TNearZero<TestType> / static_cast<TestType>(10.0);
	REQUIRE(Math::IsInteger(static_cast<TestType>(2.0) - epsilon));
	REQUIRE(Math::IsInteger(static_cast<TestType>(2.0) + epsilon));

	REQUIRE(!Math::IsInteger(std::numeric_limits<TestType>::quiet_NaN()));
	REQUIRE(!Math::IsInteger(Math::TInfinity<TestType>));
	REQUIRE(!Math::IsInteger(-Math::TInfinity<TestType>));

	REQUIRE(Math::IsInteger(static_cast<TestType>(1e20)));
	REQUIRE(Math::IsInteger(static_cast<TestType>(-1e20)));
	REQUIRE(Math::IsInteger(std::numeric_limits<TestType>::max()));
	REQUIRE(Math::IsInteger(std::numeric_limits<TestType>::lowest()));
}

TEMPLATE_LIST_TEST_CASE("Math::RemapRange", "[math_remap_range]", FloatTypes)
{
	REQUIRE(Math::IsNear(Math::RemapRange(static_cast<TestType>(5.0), static_cast<TestType>(0.0), static_cast<TestType>(10.0), static_cast<TestType>(0.0), static_cast<TestType>(100.0)), static_cast<TestType>(50.0)));
	REQUIRE(Math::IsNear(Math::RemapRange(static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(10.0), static_cast<TestType>(0.0), static_cast<TestType>(100.0)), static_cast<TestType>(0.0)));
	REQUIRE(Math::IsNear(Math::RemapRange(static_cast<TestType>(10.0), static_cast<TestType>(0.0), static_cast<TestType>(10.0), static_cast<TestType>(0.0), static_cast<TestType>(100.0)), static_cast<TestType>(100.0)));
	REQUIRE(Math::IsNear(Math::RemapRange(static_cast<TestType>(5.0), static_cast<TestType>(0.0), static_cast<TestType>(10.0), static_cast<TestType>(0.0), static_cast<TestType>(1.0)), static_cast<TestType>(0.5)));
	REQUIRE(Math::IsNear(Math::RemapRange(static_cast<TestType>(2.5), static_cast<TestType>(0.0), static_cast<TestType>(5.0), static_cast<TestType>(-100.0), static_cast<TestType>(100.0)), static_cast<TestType>(0.0)));
	REQUIRE(Math::IsNear(Math::RemapRange(static_cast<TestType>(-5.0), static_cast<TestType>(-10.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(100.0)), static_cast<TestType>(50.0)));
	REQUIRE(Math::IsNear(Math::RemapRange(static_cast<TestType>(5.0), static_cast<TestType>(0.0), static_cast<TestType>(5.0), static_cast<TestType>(0.0), static_cast<TestType>(2.0)), static_cast<TestType>(2.0)));

	REQUIRE(Math::IsNear(Math::RemapRange(static_cast<TestType>(5.0), static_cast<TestType>(5.0), static_cast<TestType>(5.0), static_cast<TestType>(0.0), static_cast<TestType>(10.0)), static_cast<TestType>(0.0)));
	REQUIRE(Math::IsNear(Math::RemapRange(static_cast<TestType>(5.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(10.0)), static_cast<TestType>(0.0)));

	REQUIRE(Math::IsNear(Math::RemapRange(static_cast<TestType>(5.0), static_cast<TestType>(0.0), static_cast<TestType>(10.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0)), static_cast<TestType>(0.0)));
	REQUIRE(Math::IsNear(Math::RemapRange(static_cast<TestType>(5.0), static_cast<TestType>(0.0), static_cast<TestType>(10.0), static_cast<TestType>(10.0), static_cast<TestType>(10.0)), static_cast<TestType>(10.0)));
}

TEMPLATE_LIST_TEST_CASE("Math::Lerp", "[math_lerp]", FloatTypes)
{
	const auto lerpTest1 = Math::Lerp(static_cast<TestType>(0.0), static_cast<TestType>(1.0), static_cast<TestType>(0.5));
	REQUIRE(Math::IsNear(lerpTest1, static_cast<TestType>(0.5)));

	const auto lerpTest2 = Math::Lerp(static_cast<TestType>(0.0), static_cast<TestType>(10.0), static_cast<TestType>(0.25));
	REQUIRE(Math::IsNear(lerpTest2, static_cast<TestType>(2.5)));
}

TEMPLATE_LIST_TEST_CASE("Math::Quantize", "[math_quantize]", FloatTypes)
{
	REQUIRE(Math::Quantize<int32_t>(static_cast<TestType>(0.0)) == 0);
	REQUIRE(Math::Quantize<int32_t>(static_cast<TestType>(0.5)) == 1073741824);
	REQUIRE(Math::Quantize<int32_t>(static_cast<TestType>(1.0)) == 2147483647);
	REQUIRE(Math::Quantize<int32_t>(static_cast<TestType>(-0.5)) == -1073741824);
	REQUIRE(Math::Quantize<int32_t>(static_cast<TestType>(-1.0)) == -2147483648);

	REQUIRE(Math::Quantize<uint16_t>(static_cast<TestType>(0.0)) == 0);
	REQUIRE(Math::Quantize<uint16_t>(static_cast<TestType>(0.5)) == 32768);
	REQUIRE(Math::Quantize<uint16_t>(static_cast<TestType>(1.0)) == 65535);
	REQUIRE(Math::Quantize<uint16_t>(static_cast<TestType>(-0.5)) == 0);
	REQUIRE(Math::Quantize<uint16_t>(static_cast<TestType>(-1.0)) == 0);
}

TEMPLATE_LIST_TEST_CASE("Math::Dequantize", "[math_dequantize]", FloatTypes)
{
	REQUIRE(Math::Dequantize<TestType, int32_t>(0) == static_cast<TestType>(0.0));
	REQUIRE(Math::Dequantize<TestType, int32_t>(1073741824) == Approx(0.5));
	REQUIRE(Math::Dequantize<TestType, int32_t>(2147483647) == static_cast<TestType>(1.0));
	REQUIRE(Math::Dequantize<TestType, int32_t>(-1073741824) == Approx(-0.5));
	REQUIRE(Math::Dequantize<TestType, int32_t>(-2147483648) == static_cast<TestType>(-1.0));

	REQUIRE(Math::Dequantize<TestType, uint16_t>(0) == static_cast<TestType>(0.0));
	REQUIRE(Math::Dequantize<TestType, uint16_t>(32768) == Approx(0.5).epsilon(1e-4));
	REQUIRE(Math::Dequantize<TestType, uint16_t>(65535) == static_cast<TestType>(1.0));

	static_assert(Math::Dequantize<TestType, int32_t>(0) == static_cast<TestType>(0.0));
	static_assert(Math::Dequantize<TestType, int32_t>(2147483647) == static_cast<TestType>(1.0));
}
