#include <tuple>

#include <catch2/catch_all.hpp>

#include "GCore/Math/TVec2.hpp"

using namespace Gadget;
using Catch::Approx;

using FloatTypes = std::tuple<float, double, long double, Gadget::Math::GFloat>;

TEMPLATE_LIST_TEST_CASE("TVec2::TVec2", "[tvec2_constructor]", FloatTypes)
{
	const TVec2<TestType> vec2;
	REQUIRE(vec2.x == static_cast<TestType>(0.0));
	REQUIRE(vec2.y == static_cast<TestType>(0.0));
}

TEMPLATE_LIST_TEST_CASE("TVec2::Zero", "[tvec2_zero]", FloatTypes)
{
	const TVec2<TestType> zeroVec = TVec2<TestType>::Zero();
	REQUIRE(zeroVec.x == static_cast<TestType>(0.0));
	REQUIRE(zeroVec.y == static_cast<TestType>(0.0));
}

TEMPLATE_LIST_TEST_CASE("TVec2::Fill", "[tvec2_fill]", FloatTypes)
{
	const auto fillTest = TVec2<TestType>::Fill(static_cast<TestType>(0.5));
	REQUIRE(fillTest.x == static_cast<TestType>(0.5));
	REQUIRE(fillTest.y == static_cast<TestType>(0.5));
}

TEMPLATE_LIST_TEST_CASE("TVec2::unary_-", "[tvec2_unary_-]", FloatTypes)
{
	const auto negTest = -TVec2<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0));
	REQUIRE(negTest.x == static_cast<TestType>(-1.0));
	REQUIRE(negTest.y == static_cast<TestType>(-2.0));
}

TEMPLATE_LIST_TEST_CASE("TVec2::+", "[tvec2_operator_+]", FloatTypes)
{
	const auto plusTest = TVec2<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0))
		+ TVec2<TestType>(static_cast<TestType>(3.0), static_cast<TestType>(4.0));
	REQUIRE(plusTest.x == static_cast<TestType>(4.0));
	REQUIRE(plusTest.y == static_cast<TestType>(6.0));
}

TEMPLATE_LIST_TEST_CASE("TVec2::-", "[tvec2_operator_-]", FloatTypes)
{
	const auto subTest = TVec2<TestType>(static_cast<TestType>(6.0), static_cast<TestType>(5.0))
		- TVec2<TestType>(static_cast<TestType>(4.0), static_cast<TestType>(3.0));
	REQUIRE(subTest.x == static_cast<TestType>(2.0));
	REQUIRE(subTest.y == static_cast<TestType>(2.0));
}

TEMPLATE_LIST_TEST_CASE("TVec2::*", "[tvec2_operator_*]", FloatTypes)
{
	constexpr auto x = static_cast<TestType>(1.0);
	constexpr auto y = static_cast<TestType>(2.0);

	const auto multTest = TVec2<TestType>(x, y) * static_cast<TestType>(3.0);
	REQUIRE(multTest.x == static_cast<TestType>(3.0));
	REQUIRE(multTest.y == static_cast<TestType>(6.0));

	const auto multTest2 = static_cast<TestType>(3.0) * TVec2<TestType>(x, y); // Friend multiplication also works
	REQUIRE(multTest.x == multTest2.x);
	REQUIRE(multTest.y == multTest2.y);
}

TEMPLATE_LIST_TEST_CASE("TVec2::/", "[tvec2_operator_/]", FloatTypes)
{
	const auto divTest = TVec2<TestType>(static_cast<TestType>(3.0), static_cast<TestType>(6.0)) / static_cast<TestType>(3.0);
	REQUIRE(divTest.x == static_cast<TestType>(1.0));
	REQUIRE(divTest.y == static_cast<TestType>(2.0));
}

TEMPLATE_LIST_TEST_CASE("TVec2::+=", "[tvec2_operator_+=]", FloatTypes)
{
	auto plusEqualTest = TVec2<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0));
	plusEqualTest += TVec2<TestType>(static_cast<TestType>(3.0), static_cast<TestType>(4.0));
	REQUIRE(plusEqualTest.x == static_cast<TestType>(4.0));
	REQUIRE(plusEqualTest.y == static_cast<TestType>(6.0));
}

TEMPLATE_LIST_TEST_CASE("TVec2::-=", "[tvec2_operator_-=]", FloatTypes)
{
	auto subEqualTest = TVec2<TestType>(static_cast<TestType>(6.0), static_cast<TestType>(5.0));
	subEqualTest -= TVec2<TestType>(static_cast<TestType>(4.0), static_cast<TestType>(3.0));
	REQUIRE(subEqualTest.x == static_cast<TestType>(2.0));
	REQUIRE(subEqualTest.y == static_cast<TestType>(2.0));
}

TEMPLATE_LIST_TEST_CASE("TVec2::*=", "[tvec2_operator_*=]", FloatTypes)
{
	auto multEqualTest = TVec2<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0));
	multEqualTest *= static_cast<TestType>(3.0);
	REQUIRE(multEqualTest.x == static_cast<TestType>(3.0));
	REQUIRE(multEqualTest.y == static_cast<TestType>(6.0));
}

TEMPLATE_LIST_TEST_CASE("TVec2::/=", "[tvec2_operator_/=]", FloatTypes)
{
	auto divTest = TVec2<TestType>(static_cast<TestType>(3.0), static_cast<TestType>(6.0));
	divTest /= static_cast<TestType>(3.0);
	REQUIRE(divTest.x == static_cast<TestType>(1.0));
	REQUIRE(divTest.y == static_cast<TestType>(2.0));
}

TEMPLATE_LIST_TEST_CASE("TVec2::SquaredMagnitude", "[tvec2_squared_magnitude]", FloatTypes)
{
	auto magTest = TVec2<TestType>(static_cast<TestType>(4.0), static_cast<TestType>(4.0));
	REQUIRE(magTest.SquaredMagnitude() == static_cast<TestType>(32.0));
}

TEMPLATE_LIST_TEST_CASE("TVec2::Magnitude", "[tvec2_magnitude]", FloatTypes)
{
	auto magTest = TVec2<TestType>(static_cast<TestType>(4.0), static_cast<TestType>(4.0));
	REQUIRE(magTest.Magnitude() == Math::Sqrt(static_cast<TestType>(32.0)));

	auto magTest2 = TVec2<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(0.0));
	REQUIRE(magTest2.Magnitude() == static_cast<TestType>(0.0));
}

TEMPLATE_LIST_TEST_CASE("TVec2::Normal", "[tvec2_normal]", FloatTypes)
{
	auto normalTest = TVec2<TestType>(static_cast<TestType>(4.0), static_cast<TestType>(4.0));
	auto normal = normalTest.Normal();
	const auto expected = normalTest / Math::Sqrt(static_cast<TestType>(32.0));
	REQUIRE(Math::IsNear(normal.Magnitude(), static_cast<TestType>(1.0)));
	REQUIRE(Math::IsNear(normal.x, expected.x));
	REQUIRE(Math::IsNear(normal.y, expected.y));
}

TEMPLATE_LIST_TEST_CASE("TVec2::Dot", "[tvec2_dot]", FloatTypes)
{
	const auto dotTestA = TVec2<TestType>::Dot(TVec2<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0)), TVec2<TestType>(static_cast<TestType>(3.0), static_cast<TestType>(4.0)));
	const auto dotTestB = TVec2<TestType>::Dot(TVec2<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(0.0)), TVec2<TestType>(static_cast<TestType>(5.0), static_cast<TestType>(7.0)));
	const auto dotTestC = TVec2<TestType>::Dot(TVec2<TestType>(static_cast<TestType>(-1.0), static_cast<TestType>(4.0)), TVec2<TestType>(static_cast<TestType>(2.0), static_cast<TestType>(-3.0)));

	REQUIRE(Math::IsNear(dotTestA, static_cast<TestType>(11.0)));
	REQUIRE(Math::IsNear(dotTestB, static_cast<TestType>(0.0)));
	REQUIRE(Math::IsNear(dotTestC, static_cast<TestType>(-14.0)));
}

TEMPLATE_LIST_TEST_CASE("TVec2::Lerp", "[tvec2_lerp]", FloatTypes)
{
	const auto a = TVec2<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(1.0));
	const auto b = TVec2<TestType>(static_cast<TestType>(4.0), static_cast<TestType>(5.0));
	const auto lerpTest = TVec2<TestType>::Lerp(a, b, static_cast<TestType>(0.5));

	REQUIRE(Math::IsNear(lerpTest.x, static_cast<TestType>(2.0)));
	REQUIRE(Math::IsNear(lerpTest.y, static_cast<TestType>(3.0)));
}

TEMPLATE_LIST_TEST_CASE("TVec2::Determinant", "[tvec2_determinant]", FloatTypes)
{
	const auto a = TVec2<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(1.0));
	const auto b = TVec2<TestType>(static_cast<TestType>(2.0), static_cast<TestType>(3.0));
	REQUIRE(TVec2<TestType>::Determinant(a, b) == Approx(-2.0));
}

TEMPLATE_LIST_TEST_CASE("TVec2::IsNear", "[tvec2_is_near]", FloatTypes)
{
	const auto testA = TVec2<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0));
	const auto testB = TVec2<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0));
	const auto testC = TVec2<TestType>(static_cast<TestType>(1.0001), static_cast<TestType>(2.0001));

	REQUIRE(testA.IsNear(testA));
	REQUIRE(testA.IsNear(testB));
	REQUIRE(!testA.IsNear(testC));

	REQUIRE(testB.IsNear(testB));
	REQUIRE(!testB.IsNear(testC));

	REQUIRE(testC.IsNear(testC));
}

TEMPLATE_LIST_TEST_CASE("TVec2::IsValid", "[tvec2_is_valid]", FloatTypes)
{
	const auto valid = TVec2<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0));
	const auto invalid = TVec2<TestType>(Math::TInfinity<TestType>, static_cast<TestType>(0.0));

	REQUIRE(valid.IsValid());
	REQUIRE(!invalid.IsValid());
}
