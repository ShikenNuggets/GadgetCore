#include <tuple>

#include <catch2/catch_all.hpp>

#include "GCore/Math/TVec4.hpp"

using namespace Gadget;

using FloatTypes = std::tuple<float, double, long double, Gadget::Math::GFloat>;

TEMPLATE_LIST_TEST_CASE("TVec4::TVec4", "[tvec4_constructor]", FloatTypes)
{
	const TVec4<TestType> vec4;
	REQUIRE(vec4.x == static_cast<TestType>(0.0));
	REQUIRE(vec4.y == static_cast<TestType>(0.0));
	REQUIRE(vec4.z == static_cast<TestType>(0.0));
	REQUIRE(vec4.w == static_cast<TestType>(0.0));
}

TEMPLATE_LIST_TEST_CASE("TVec4::TVec4(TVec3)", "[tvec4_constructor_tvec3]", FloatTypes)
{
	const TVec3<TestType> vec3(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0));

	const TVec4<TestType> vec4 = TVec4<TestType>(vec3, static_cast<TestType>(4.0));
	REQUIRE(vec4.x == static_cast<TestType>(1.0));
	REQUIRE(vec4.y == static_cast<TestType>(2.0));
	REQUIRE(vec4.z == static_cast<TestType>(3.0));
	REQUIRE(vec4.w == static_cast<TestType>(4.0));
}

TEMPLATE_LIST_TEST_CASE("TVec4::Zero", "[tvec4_zero]", FloatTypes)
{
	const TVec4<TestType> zeroVec = TVec4<TestType>::Zero();
	REQUIRE(zeroVec.x == static_cast<TestType>(0.0));
	REQUIRE(zeroVec.y == static_cast<TestType>(0.0));
	REQUIRE(zeroVec.z == static_cast<TestType>(0.0));
	REQUIRE(zeroVec.w == static_cast<TestType>(0.0));
}

TEMPLATE_LIST_TEST_CASE("TVec4::Fill", "[tvec4_fill]", FloatTypes)
{
	const auto fillTest = TVec4<TestType>::Fill(static_cast<TestType>(0.5));
	REQUIRE(fillTest.x == static_cast<TestType>(0.5));
	REQUIRE(fillTest.y == static_cast<TestType>(0.5));
	REQUIRE(fillTest.z == static_cast<TestType>(0.5));
	REQUIRE(fillTest.w == static_cast<TestType>(0.5));
}

TEMPLATE_LIST_TEST_CASE("TVec4::unary_-", "[tvec4_unary_-]", FloatTypes)
{
	const auto negTest = -TVec4<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0));
	REQUIRE(negTest.x == static_cast<TestType>(-1.0));
	REQUIRE(negTest.y == static_cast<TestType>(-2.0));
	REQUIRE(negTest.z == static_cast<TestType>(-3.0));
	REQUIRE(negTest.w == static_cast<TestType>(-4.0));
}

TEMPLATE_LIST_TEST_CASE("TVec4::+", "[tvec4_operator_+]", FloatTypes)
{
	const auto plusTest = TVec4<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0))
		+ TVec4<TestType>(static_cast<TestType>(5.0), static_cast<TestType>(6.0), static_cast<TestType>(7.0), static_cast<TestType>(8.0));
	REQUIRE(plusTest.x == static_cast<TestType>(6.0));
	REQUIRE(plusTest.y == static_cast<TestType>(8.0));
	REQUIRE(plusTest.z == static_cast<TestType>(10.0));
	REQUIRE(plusTest.w == static_cast<TestType>(12.0));
}

TEMPLATE_LIST_TEST_CASE("TVec4::-", "[tvec4_operator_-]", FloatTypes)
{
	const auto subTest = TVec4<TestType>(static_cast<TestType>(6.0), static_cast<TestType>(5.0), static_cast<TestType>(4.0), static_cast<TestType>(3.0))
		- TVec4<TestType>(static_cast<TestType>(3.0), static_cast<TestType>(2.0), static_cast<TestType>(1.0), static_cast<TestType>(0.0));
	REQUIRE(subTest.x == static_cast<TestType>(3.0));
	REQUIRE(subTest.y == static_cast<TestType>(3.0));
	REQUIRE(subTest.z == static_cast<TestType>(3.0));
	REQUIRE(subTest.w == static_cast<TestType>(3.0));
}

TEMPLATE_LIST_TEST_CASE("TVec4::*", "[tvec4_operator_*]", FloatTypes)
{
	constexpr auto x = static_cast<TestType>(1.0);
	constexpr auto y = static_cast<TestType>(2.0);
	constexpr auto z = static_cast<TestType>(3.0);
	constexpr auto w = static_cast<TestType>(4.0);

	const auto multTest = TVec4<TestType>(x, y, z, w) * static_cast<TestType>(5.0);
	REQUIRE(multTest.x == static_cast<TestType>(5.0));
	REQUIRE(multTest.y == static_cast<TestType>(10.0));
	REQUIRE(multTest.z == static_cast<TestType>(15.0));
	REQUIRE(multTest.w == static_cast<TestType>(20.0));

	const auto multTest2 = static_cast<TestType>(5.0) * TVec4<TestType>(x, y, z, w);
	REQUIRE(multTest.x == multTest2.x);
	REQUIRE(multTest.y == multTest2.y);
	REQUIRE(multTest.z == multTest2.z);
	REQUIRE(multTest.w == multTest2.w);
}

TEMPLATE_LIST_TEST_CASE("TVec4::/", "[tvec4_operator_/]", FloatTypes)
{
	const auto divTest = TVec4<TestType>(static_cast<TestType>(3.0), static_cast<TestType>(6.0), static_cast<TestType>(9.0), static_cast<TestType>(12.0)) / static_cast<TestType>(3.0);
	REQUIRE(divTest.x == static_cast<TestType>(1.0));
	REQUIRE(divTest.y == static_cast<TestType>(2.0));
	REQUIRE(divTest.z == static_cast<TestType>(3.0));
	REQUIRE(divTest.w == static_cast<TestType>(4.0));
}

TEMPLATE_LIST_TEST_CASE("TVec4::+=", "[tvec4_operator_+=]", FloatTypes)
{
	auto plusEqualTest = TVec4<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0));
	plusEqualTest += TVec4<TestType>(static_cast<TestType>(5.0), static_cast<TestType>(6.0), static_cast<TestType>(7.0), static_cast<TestType>(8.0));
	REQUIRE(plusEqualTest.x == static_cast<TestType>(6.0));
	REQUIRE(plusEqualTest.y == static_cast<TestType>(8.0));
	REQUIRE(plusEqualTest.z == static_cast<TestType>(10.0));
	REQUIRE(plusEqualTest.w == static_cast<TestType>(12.0));
}

TEMPLATE_LIST_TEST_CASE("TVec4::-=", "[tvec4_operator_-=]", FloatTypes)
{
	auto subEqualTest = TVec4<TestType>(static_cast<TestType>(6.0), static_cast<TestType>(5.0), static_cast<TestType>(4.0), static_cast<TestType>(3.0));
	subEqualTest -= TVec4<TestType>(static_cast<TestType>(3.0), static_cast<TestType>(2.0), static_cast<TestType>(1.0), static_cast<TestType>(0.0));
	REQUIRE(subEqualTest.x == static_cast<TestType>(3.0));
	REQUIRE(subEqualTest.y == static_cast<TestType>(3.0));
	REQUIRE(subEqualTest.z == static_cast<TestType>(3.0));
	REQUIRE(subEqualTest.w == static_cast<TestType>(3.0));
}

TEMPLATE_LIST_TEST_CASE("TVec4::*=", "[tvec4_operator_*=]", FloatTypes)
{
	auto multEqualTest = TVec4<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0));
	multEqualTest *= static_cast<TestType>(5.0);
	REQUIRE(multEqualTest.x == static_cast<TestType>(5.0));
	REQUIRE(multEqualTest.y == static_cast<TestType>(10.0));
	REQUIRE(multEqualTest.z == static_cast<TestType>(15.0));
	REQUIRE(multEqualTest.w == static_cast<TestType>(20.0));
}

TEMPLATE_LIST_TEST_CASE("TVec4::/=", "[tvec4_operator_/=]", FloatTypes)
{
	auto divTest = TVec4<TestType>(static_cast<TestType>(3.0), static_cast<TestType>(6.0), static_cast<TestType>(9.0), static_cast<TestType>(12.0));
	divTest /= static_cast<TestType>(3.0);
	REQUIRE(divTest.x == static_cast<TestType>(1.0));
	REQUIRE(divTest.y == static_cast<TestType>(2.0));
	REQUIRE(divTest.z == static_cast<TestType>(3.0));
	REQUIRE(divTest.w == static_cast<TestType>(4.0));
}

TEMPLATE_LIST_TEST_CASE("TVec4::SquaredMagnitude", "[tvec4_squared_magnitude]", FloatTypes)
{
	auto magTest = TVec4<TestType>(static_cast<TestType>(4.0), static_cast<TestType>(4.0), static_cast<TestType>(4.0), static_cast<TestType>(4.0));
	REQUIRE(magTest.SquaredMagnitude() == static_cast<TestType>(64.0));
}

TEMPLATE_LIST_TEST_CASE("TVec4::Magnitude", "[tvec4_magnitude]", FloatTypes)
{
	auto magTest = TVec4<TestType>(static_cast<TestType>(4.0), static_cast<TestType>(4.0), static_cast<TestType>(4.0), static_cast<TestType>(4.0));
	REQUIRE(magTest.Magnitude() == Math::Sqrt(static_cast<TestType>(64.0)));

	auto magTest2 = TVec4<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0));
	REQUIRE(magTest2.Magnitude() == static_cast<TestType>(0.0));
}

TEMPLATE_LIST_TEST_CASE("TVec4::Normal", "[tvec4_normal]", FloatTypes)
{
	auto normalTest = TVec4<TestType>(static_cast<TestType>(4.0), static_cast<TestType>(4.0), static_cast<TestType>(4.0), static_cast<TestType>(4.0));
	auto normal = normalTest.Normal();
	const auto expected = normalTest / Math::Sqrt(static_cast<TestType>(64.0));
	REQUIRE(Math::IsNear(normal.Magnitude(), static_cast<TestType>(1.0)));
	REQUIRE(Math::IsNear(normal.x, expected.x));
	REQUIRE(Math::IsNear(normal.y, expected.y));
	REQUIRE(Math::IsNear(normal.z, expected.z));
	REQUIRE(Math::IsNear(normal.w, expected.w));
}

TEMPLATE_LIST_TEST_CASE("TVec4::Dot", "[tvec4_dot]", FloatTypes)
{
	const auto dotTestA = TVec4<TestType>::Dot(
		TVec4<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0)),
		TVec4<TestType>(static_cast<TestType>(5.0), static_cast<TestType>(6.0), static_cast<TestType>(7.0), static_cast<TestType>(8.0)));
	const auto dotTestB = TVec4<TestType>::Dot(
		TVec4<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0)),
		TVec4<TestType>(static_cast<TestType>(3.0), static_cast<TestType>(2.0), static_cast<TestType>(1.0), static_cast<TestType>(4.0)));
	const auto dotTestC = TVec4<TestType>::Dot(
		TVec4<TestType>(static_cast<TestType>(-1.0), static_cast<TestType>(2.0), static_cast<TestType>(-3.0), static_cast<TestType>(4.0)),
		TVec4<TestType>(static_cast<TestType>(-4.0), static_cast<TestType>(3.0), static_cast<TestType>(-2.0), static_cast<TestType>(1.0)));

	REQUIRE(Math::IsNear(dotTestA, static_cast<TestType>(70.0)));
	REQUIRE(Math::IsNear(dotTestB, static_cast<TestType>(0.0)));
	REQUIRE(Math::IsNear(dotTestC, static_cast<TestType>(20.0)));
}

TEMPLATE_LIST_TEST_CASE("TVec4::Lerp", "[tvec4_lerp]", FloatTypes)
{
	const auto a = TVec4<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0));
	const auto b = TVec4<TestType>(static_cast<TestType>(4.0), static_cast<TestType>(5.0), static_cast<TestType>(6.0), static_cast<TestType>(7.0));
	const auto lerpTest = TVec4<TestType>::Lerp(a, b, static_cast<TestType>(0.5));

	REQUIRE(Math::IsNear(lerpTest.x, static_cast<TestType>(2.0)));
	REQUIRE(Math::IsNear(lerpTest.y, static_cast<TestType>(3.0)));
	REQUIRE(Math::IsNear(lerpTest.z, static_cast<TestType>(4.0)));
	REQUIRE(Math::IsNear(lerpTest.w, static_cast<TestType>(5.0)));
}

TEMPLATE_LIST_TEST_CASE("TVec4::IsNear", "[tvec4_is_near]", FloatTypes)
{
	const auto testA = TVec4<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0));
	const auto testB = TVec4<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0));
	const auto testC = TVec4<TestType>(static_cast<TestType>(1.0001), static_cast<TestType>(2.0001), static_cast<TestType>(3.1), static_cast<TestType>(3.9995));

	REQUIRE(testA.IsNear(testA));
	REQUIRE(testA.IsNear(testB));
	REQUIRE(!testA.IsNear(testC));

	REQUIRE(testB.IsNear(testB));
	REQUIRE(!testB.IsNear(testC));

	REQUIRE(testC.IsNear(testC));
}

TEMPLATE_LIST_TEST_CASE("TVec4::IsValid", "[tvec4_is_valid]", FloatTypes)
{
	const auto valid = TVec4<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0));
	const auto invalid = TVec4<TestType>(Math::TInfinity<TestType>, static_cast<TestType>(0.0), static_cast<TestType>(-1.0), static_cast<TestType>(-2.0));

	REQUIRE(valid.IsValid());
	REQUIRE(!invalid.IsValid());
}
