#include <tuple>

#include <catch2/catch_all.hpp>

#include "GCore/Math/Euler.hpp"

using namespace Gadget;
using Catch::Approx;

using FloatTypes = std::tuple<float, double, long double, Gadget::Math::GFloat>;

TEMPLATE_LIST_TEST_CASE("TEuler::TEuler", "[teuler_constructor]", FloatTypes)
{
	const TEuler<TestType> euler;
	REQUIRE(euler.x == static_cast<TestType>(0.0));
	REQUIRE(euler.y == static_cast<TestType>(0.0));
	REQUIRE(euler.z == static_cast<TestType>(0.0));
}

TEMPLATE_LIST_TEST_CASE("TEuler::TEuler(TVec3)", "[teuler_constructor_tvec3]", FloatTypes)
{
	const auto vec3 = TVec3<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0));
	const auto euler = TEuler<TestType>(vec3);

	REQUIRE(euler.x == vec3.x);
	REQUIRE(euler.y == vec3.y);
	REQUIRE(euler.z == vec3.z);
}

TEMPLATE_LIST_TEST_CASE("TEuler::+", "[teuler_operator_+]", FloatTypes)
{
	const auto plusTest = TEuler<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0))
		+ TEuler<TestType>(static_cast<TestType>(4.0), static_cast<TestType>(5.0), static_cast<TestType>(6.0));
	REQUIRE(plusTest.x == static_cast<TestType>(5.0));
	REQUIRE(plusTest.y == static_cast<TestType>(7.0));
	REQUIRE(plusTest.z == static_cast<TestType>(9.0));
}

TEMPLATE_LIST_TEST_CASE("TEuler::-", "[teuler_operator_-]", FloatTypes)
{
	const auto subTest = TEuler<TestType>(static_cast<TestType>(6.0), static_cast<TestType>(5.0), static_cast<TestType>(4.0))
		- TEuler<TestType>(static_cast<TestType>(3.0), static_cast<TestType>(2.0), static_cast<TestType>(1.0));
	REQUIRE(subTest.x == static_cast<TestType>(3.0));
	REQUIRE(subTest.y == static_cast<TestType>(3.0));
	REQUIRE(subTest.z == static_cast<TestType>(3.0));
}

TEMPLATE_LIST_TEST_CASE("TEuler::*", "[teuler_operator_*]", FloatTypes)
{
	constexpr auto x = static_cast<TestType>(1.0);
	constexpr auto y = static_cast<TestType>(2.0);
	constexpr auto z = static_cast<TestType>(3.0);

	const auto multTest = TEuler<TestType>(x, y, z) * static_cast<TestType>(4.0);
	REQUIRE(multTest.x == static_cast<TestType>(4.0));
	REQUIRE(multTest.y == static_cast<TestType>(8.0));
	REQUIRE(multTest.z == static_cast<TestType>(12.0));

	const auto multTest2 = static_cast<TestType>(4.0) * TEuler<TestType>(x, y, z);
	REQUIRE(multTest.x == multTest2.x);
	REQUIRE(multTest.y == multTest2.y);
	REQUIRE(multTest.z == multTest2.z);
}

TEMPLATE_LIST_TEST_CASE("TEuler::+=", "[teuler_operator_+=]", FloatTypes)
{
	auto plusTest = TEuler<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0));
	plusTest += TEuler<TestType>(static_cast<TestType>(4.0), static_cast<TestType>(5.0), static_cast<TestType>(6.0));
	REQUIRE(plusTest.x == static_cast<TestType>(5.0));
	REQUIRE(plusTest.y == static_cast<TestType>(7.0));
	REQUIRE(plusTest.z == static_cast<TestType>(9.0));
}

TEMPLATE_LIST_TEST_CASE("TEuler::-=", "[teuler_operator_-=]", FloatTypes)
{
	auto subTest = TEuler<TestType>(static_cast<TestType>(6.0), static_cast<TestType>(5.0), static_cast<TestType>(4.0));
	subTest -= TEuler<TestType>(static_cast<TestType>(3.0), static_cast<TestType>(2.0), static_cast<TestType>(1.0));
	REQUIRE(subTest.x == static_cast<TestType>(3.0));
	REQUIRE(subTest.y == static_cast<TestType>(3.0));
	REQUIRE(subTest.z == static_cast<TestType>(3.0));
}

TEMPLATE_LIST_TEST_CASE("TEuler::*=", "[teuler_operator_*=]", FloatTypes)
{
	constexpr auto x = static_cast<TestType>(1.0);
	constexpr auto y = static_cast<TestType>(2.0);
	constexpr auto z = static_cast<TestType>(3.0);

	auto multTest = TEuler<TestType>(x, y, z);
	multTest *= static_cast<TestType>(4.0);
	REQUIRE(multTest.x == static_cast<TestType>(4.0));
	REQUIRE(multTest.y == static_cast<TestType>(8.0));
	REQUIRE(multTest.z == static_cast<TestType>(12.0));
}

TEMPLATE_LIST_TEST_CASE("TEuler::Lerp", "[teuler_lerp]", FloatTypes)
{
	const auto a = TEuler<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(1.0), static_cast<TestType>(2.0));
	const auto b = TEuler<TestType>(static_cast<TestType>(4.0), static_cast<TestType>(5.0), static_cast<TestType>(6.0));
	const auto lerpTest = TEuler<TestType>::Lerp(a, b, static_cast<TestType>(0.5));

	REQUIRE(lerpTest.x == Approx(2.0));
	REQUIRE(lerpTest.y == Approx(3.0));
	REQUIRE(lerpTest.z == Approx(4.0));
}

TEMPLATE_LIST_TEST_CASE("TEuler::IsValid", "[teuler_is_valid]", FloatTypes)
{
	const auto valid = TEuler<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0));
	const auto invalid = TEuler<TestType>(Math::TInfinity<TestType>, static_cast<TestType>(0.0), static_cast<TestType>(-1.0));

	REQUIRE(valid.IsValid());
	REQUIRE(!invalid.IsValid());
}
