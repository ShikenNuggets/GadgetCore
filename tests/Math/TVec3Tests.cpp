#include <tuple>

#include <catch2/catch_all.hpp>

#include "GCore/Math/TVec3.hpp"

using namespace Gadget;

using FloatTypes = std::tuple<float, double, long double, Gadget::Math::GFloat>;

TEMPLATE_LIST_TEST_CASE("TVec3::TVec3", "[tvec3_constructor]", FloatTypes)
{
	const TVec3<TestType> vec3;
	REQUIRE(vec3.x == static_cast<TestType>(0.0));
	REQUIRE(vec3.y == static_cast<TestType>(0.0));
	REQUIRE(vec3.z == static_cast<TestType>(0.0));
}

TEMPLATE_LIST_TEST_CASE("TVec3::Zero", "[tvec3_zero]", FloatTypes)
{
	const TVec3<TestType> zeroVec = TVec3<TestType>::Zero();
	REQUIRE(zeroVec.x == static_cast<TestType>(0.0));
	REQUIRE(zeroVec.y == static_cast<TestType>(0.0));
	REQUIRE(zeroVec.z == static_cast<TestType>(0.0));
}

TEMPLATE_LIST_TEST_CASE("TVec3::Fill", "[tvec3_fill]", FloatTypes)
{
	const auto fillTest = TVec3<TestType>::Fill(static_cast<TestType>(0.5));
	REQUIRE(fillTest.x == static_cast<TestType>(0.5));
	REQUIRE(fillTest.y == static_cast<TestType>(0.5));
	REQUIRE(fillTest.z == static_cast<TestType>(0.5));
}

TEMPLATE_LIST_TEST_CASE("TVec3::unary_-", "[tvec3_unary_-]", FloatTypes)
{
	const auto negTest = -TVec3<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0));
	REQUIRE(negTest.x == static_cast<TestType>(-1.0));
	REQUIRE(negTest.y == static_cast<TestType>(-2.0));
	REQUIRE(negTest.z == static_cast<TestType>(-3.0));
}

TEMPLATE_LIST_TEST_CASE("TVec3::+", "[tvec3_operator_+]", FloatTypes)
{
	const auto plusTest = TVec3<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0))
		+ TVec3<TestType>(static_cast<TestType>(4.0), static_cast<TestType>(5.0), static_cast<TestType>(6.0));
	REQUIRE(plusTest.x == static_cast<TestType>(5.0));
	REQUIRE(plusTest.y == static_cast<TestType>(7.0));
	REQUIRE(plusTest.z == static_cast<TestType>(9.0));
}

TEMPLATE_LIST_TEST_CASE("TVec3::-", "[tvec3_operator_-]", FloatTypes)
{
	const auto subTest = TVec3<TestType>(static_cast<TestType>(6.0), static_cast<TestType>(5.0), static_cast<TestType>(4.0))
		- TVec3<TestType>(static_cast<TestType>(3.0), static_cast<TestType>(2.0), static_cast<TestType>(1.0));
	REQUIRE(subTest.x == static_cast<TestType>(3.0));
	REQUIRE(subTest.y == static_cast<TestType>(3.0));
	REQUIRE(subTest.z == static_cast<TestType>(3.0));
}

TEMPLATE_LIST_TEST_CASE("TVec3::*", "[tvec3_operator_*]", FloatTypes)
{
	constexpr auto x = static_cast<TestType>(1.0);
	constexpr auto y = static_cast<TestType>(2.0);
	constexpr auto z = static_cast<TestType>(3.0);

	const auto multTest = TVec3<TestType>(x, y, z) * static_cast<TestType>(4.0);
	REQUIRE(multTest.x == static_cast<TestType>(4.0));
	REQUIRE(multTest.y == static_cast<TestType>(8.0));
	REQUIRE(multTest.z == static_cast<TestType>(12.0));

	const auto multTest2 = static_cast<TestType>(4.0) * TVec3<TestType>(x, y, z);
	REQUIRE(multTest.x == multTest2.x);
	REQUIRE(multTest.y == multTest2.y);
	REQUIRE(multTest.z == multTest2.z);
}

TEMPLATE_LIST_TEST_CASE("TVec3::/", "[tvec3_operator_/]", FloatTypes)
{
	const auto divTest = TVec3<TestType>(static_cast<TestType>(3.0), static_cast<TestType>(6.0), static_cast<TestType>(9.0)) / static_cast<TestType>(3.0);
	REQUIRE(divTest.x == static_cast<TestType>(1.0));
	REQUIRE(divTest.y == static_cast<TestType>(2.0));
	REQUIRE(divTest.z == static_cast<TestType>(3.0));
}

TEMPLATE_LIST_TEST_CASE("TVec3::+=", "[tvec3_operator_+=]", FloatTypes)
{
	auto plusEqualTest = TVec3<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0));
	plusEqualTest += TVec3<TestType>(static_cast<TestType>(4.0), static_cast<TestType>(5.0), static_cast<TestType>(6.0));
	REQUIRE(plusEqualTest.x == static_cast<TestType>(5.0));
	REQUIRE(plusEqualTest.y == static_cast<TestType>(7.0));
	REQUIRE(plusEqualTest.z == static_cast<TestType>(9.0));
}

TEMPLATE_LIST_TEST_CASE("TVec3::-=", "[tvec3_operator_-=]", FloatTypes)
{
	auto subEqualTest = TVec3<TestType>(static_cast<TestType>(6.0), static_cast<TestType>(5.0), static_cast<TestType>(4.0));
	subEqualTest -= TVec3<TestType>(static_cast<TestType>(3.0), static_cast<TestType>(2.0), static_cast<TestType>(1.0));
	REQUIRE(subEqualTest.x == static_cast<TestType>(3.0));
	REQUIRE(subEqualTest.y == static_cast<TestType>(3.0));
	REQUIRE(subEqualTest.z == static_cast<TestType>(3.0));
}

TEMPLATE_LIST_TEST_CASE("TVec3::*=", "[tvec3_operator_*=]", FloatTypes)
{
	auto multEqualTest = TVec3<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0));
	multEqualTest *= static_cast<TestType>(4.0);
	REQUIRE(multEqualTest.x == static_cast<TestType>(4.0));
	REQUIRE(multEqualTest.y == static_cast<TestType>(8.0));
	REQUIRE(multEqualTest.z == static_cast<TestType>(12.0));
}

TEMPLATE_LIST_TEST_CASE("TVec3::/=", "[tvec3_operator_/=]", FloatTypes)
{
	auto divTest = TVec3<TestType>(static_cast<TestType>(3.0), static_cast<TestType>(6.0), static_cast<TestType>(9.0));
	divTest /= static_cast<TestType>(3.0);
	REQUIRE(divTest.x == static_cast<TestType>(1.0));
	REQUIRE(divTest.y == static_cast<TestType>(2.0));
	REQUIRE(divTest.z == static_cast<TestType>(3.0));
}

TEMPLATE_LIST_TEST_CASE("TVec3::SquaredMagnitude", "[tvec3_squared_magnitude]", FloatTypes)
{
	auto magTest = TVec3<TestType>(static_cast<TestType>(4.0), static_cast<TestType>(4.0), static_cast<TestType>(4.0));
	REQUIRE(magTest.SquaredMagnitude() == static_cast<TestType>(48.0));
}

TEMPLATE_LIST_TEST_CASE("TVec3::Magnitude", "[tvec3_magnitude]", FloatTypes)
{
	auto magTest = TVec3<TestType>(static_cast<TestType>(4.0), static_cast<TestType>(4.0), static_cast<TestType>(4.0));
	REQUIRE(magTest.Magnitude() == Math::Sqrt(static_cast<TestType>(48.0)));

	auto magTest2 = TVec3<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0));
	REQUIRE(magTest2.Magnitude() == static_cast<TestType>(0.0));
}

TEMPLATE_LIST_TEST_CASE("TVec3::Normal", "[tvec3_normal]", FloatTypes)
{
	auto normalTest = TVec3<TestType>(static_cast<TestType>(4.0), static_cast<TestType>(4.0), static_cast<TestType>(4.0));
	auto normal = normalTest.Normal();
	const auto expected = normalTest / Math::Sqrt(static_cast<TestType>(48.0));
	REQUIRE(Math::IsNear(normal.Magnitude(), static_cast<TestType>(1.0)));
	REQUIRE(Math::IsNear(normal.x, expected.x));
	REQUIRE(Math::IsNear(normal.y, expected.y));
	REQUIRE(Math::IsNear(normal.z, expected.z));
}

TEMPLATE_LIST_TEST_CASE("TVec3::Dot", "[tvec3_dot]", FloatTypes)
{
	const auto dotTestA = TVec3<TestType>::Dot(
		TVec3<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0)),
		TVec3<TestType>(static_cast<TestType>(4.0), static_cast<TestType>(5.0), static_cast<TestType>(6.0)));
	const auto dotTestB = TVec3<TestType>::Dot(
		TVec3<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0)),
		TVec3<TestType>(static_cast<TestType>(9.0), static_cast<TestType>(8.0), static_cast<TestType>(7.0)));
	const auto dotTestC = TVec3<TestType>::Dot(
		TVec3<TestType>(static_cast<TestType>(-1.0), static_cast<TestType>(2.0), static_cast<TestType>(-3.0)),
		TVec3<TestType>(static_cast<TestType>(4.0), static_cast<TestType>(-5.0), static_cast<TestType>(6.0)));

	REQUIRE(Math::IsNear(dotTestA, static_cast<TestType>(32.0)));
	REQUIRE(Math::IsNear(dotTestB, static_cast<TestType>(0.0)));
	REQUIRE(Math::IsNear(dotTestC, static_cast<TestType>(-32.0)));
}

TEMPLATE_LIST_TEST_CASE("TVec3::Cross", "[tvec3_cross]", FloatTypes)
{
	// Basic axis-vector test
	{
		const auto a = TVec3<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0));
		const auto b = TVec3<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(1.0), static_cast<TestType>(0.0));
		const auto c = TVec3<TestType>::Cross(a, b);

		REQUIRE(c.x == static_cast<TestType>(0.0));
		REQUIRE(c.y == static_cast<TestType>(0.0));
		REQUIRE(c.z == static_cast<TestType>(1.0));
	}

	// Known computed value
	{
		const auto a = TVec3<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0));
		const auto b = TVec3<TestType>(static_cast<TestType>(4.0), static_cast<TestType>(5.0), static_cast<TestType>(6.0));
		const auto c = TVec3<TestType>::Cross(a, b);

		REQUIRE(c.x == static_cast<TestType>(-3.0));	// 2*6 - 3*5
		REQUIRE(c.y == static_cast<TestType>(6.0));		// 3*4 - 1*6
		REQUIRE(c.z == static_cast<TestType>(-3.0));	// 1*5 - 2*4
	}

	// Anti-commutativity: a x b = -(b x a)
	{
		const auto a = TVec3<TestType>(static_cast<TestType>(3.0), static_cast<TestType>(-2.0), static_cast<TestType>(5.0));
		const auto b = TVec3<TestType>(static_cast<TestType>(-1.0), static_cast<TestType>(4.0), static_cast<TestType>(2.0));

		const auto c1 = TVec3<TestType>::Cross(a, b);
		const auto c2 = TVec3<TestType>::Cross(b, a);

		REQUIRE(c1.x == -c2.x);
		REQUIRE(c1.y == -c2.y);
		REQUIRE(c1.z == -c2.z);
	}

	// Vector crossed with itself yields zero
	{
		const auto a = TVec3<TestType>(static_cast<TestType>(4.0), static_cast<TestType>(-3.0), static_cast<TestType>(1.0));
		const auto c = TVec3<TestType>::Cross(a, a);

		REQUIRE(c.x == static_cast<TestType>(0.0));
		REQUIRE(c.y == static_cast<TestType>(0.0));
		REQUIRE(c.z == static_cast<TestType>(0.0));
	}

	// Orthogonality: dot(a x b, a) == 0 and dot(a x b, b) == 0
	{
		const auto a = TVec3<TestType>(static_cast<TestType>(2.0), static_cast<TestType>(1.0), static_cast<TestType>(3.0));
		const auto b = TVec3<TestType>(static_cast<TestType>(-1.0), static_cast<TestType>(4.0), static_cast<TestType>(2.0));
		const auto c = TVec3<TestType>::Cross(a, b);

		const auto dot1 = TVec3<TestType>::Dot(a, c);
		const auto dot2 = TVec3<TestType>::Dot(b, c);

		REQUIRE(Math::IsNearZero(dot1));
		REQUIRE(Math::IsNearZero(dot2));
	}
}

TEMPLATE_LIST_TEST_CASE("TVec3::Lerp", "[tvec3_lerp]", FloatTypes)
{
	const auto a = TVec3<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(1.0), static_cast<TestType>(2.0));
	const auto b = TVec3<TestType>(static_cast<TestType>(4.0), static_cast<TestType>(5.0), static_cast<TestType>(6.0));
	const auto lerpTest = TVec3<TestType>::Lerp(a, b, static_cast<TestType>(0.5));

	REQUIRE(Math::IsNear(lerpTest.x, static_cast<TestType>(2.0)));
	REQUIRE(Math::IsNear(lerpTest.y, static_cast<TestType>(3.0)));
	REQUIRE(Math::IsNear(lerpTest.z, static_cast<TestType>(4.0)));
}

TEMPLATE_LIST_TEST_CASE("TVec3::IsNear", "[tvec3_is_near]", FloatTypes)
{
	const auto testA = TVec3<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0));
	const auto testB = TVec3<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0));
	const auto testC = TVec3<TestType>(static_cast<TestType>(1.0001), static_cast<TestType>(2.0001), static_cast<TestType>(3.1));

	REQUIRE(testA.IsNear(testA));
	REQUIRE(testA.IsNear(testB));
	REQUIRE(!testA.IsNear(testC));

	REQUIRE(testB.IsNear(testB));
	REQUIRE(!testB.IsNear(testC));

	REQUIRE(testC.IsNear(testC));
}

TEMPLATE_LIST_TEST_CASE("TVec3::IsValid", "[tvec3_is_valid]", FloatTypes)
{
	const auto valid = TVec3<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0));
	const auto invalid = TVec3<TestType>(Math::TInfinity<TestType>, static_cast<TestType>(0.0), static_cast<TestType>(-1.0));

	REQUIRE(valid.IsValid());
	REQUIRE(!invalid.IsValid());
}
