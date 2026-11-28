#include <tuple>

#include <catch2/catch_all.hpp>

#include <GCore/Math/Quaternion.hpp>

using namespace Gadget;
using Catch::Approx;

using FloatTypes = std::tuple<float, double, long double, Gadget::Math::GFloat>;

TEMPLATE_LIST_TEST_CASE("TQuat::TQuat", "[tquat_constructor]", FloatTypes)
{
	const auto defaultInit = TQuat<TestType>();
	REQUIRE(defaultInit.w == static_cast<TestType>(1.0));
	REQUIRE(defaultInit.x == static_cast<TestType>(0.0));
	REQUIRE(defaultInit.y == static_cast<TestType>(0.0));
	REQUIRE(defaultInit.z == static_cast<TestType>(0.0));

	const auto customInit = TQuat<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0));
	REQUIRE(customInit.w == static_cast<TestType>(1.0));
	REQUIRE(customInit.x == static_cast<TestType>(2.0));
	REQUIRE(customInit.y == static_cast<TestType>(3.0));
	REQUIRE(customInit.z == static_cast<TestType>(4.0));
}

TEMPLATE_LIST_TEST_CASE("TQuat::Identity", "[tquat_identity]", FloatTypes)
{
	const TQuat<TestType> quat = TQuat<TestType>::Identity();
	REQUIRE(quat.w == static_cast<TestType>(1.0));
	REQUIRE(quat.x == static_cast<TestType>(0.0));
	REQUIRE(quat.y == static_cast<TestType>(0.0));
	REQUIRE(quat.z == static_cast<TestType>(0.0));
}

TEMPLATE_LIST_TEST_CASE("TQuat::*", "[tquat_*]", FloatTypes)
{
	const auto identityTimesQ = TQuat<TestType>::Identity() * TQuat<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0));
	REQUIRE(identityTimesQ.w == Approx(1.0));
	REQUIRE(identityTimesQ.x == Approx(2.0));
	REQUIRE(identityTimesQ.y == Approx(3.0));
	REQUIRE(identityTimesQ.z == Approx(4.0));

	const auto qTimesIdentity = TQuat<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0)) * TQuat<TestType>::Identity();
	REQUIRE(qTimesIdentity.w == Approx(1.0));
	REQUIRE(qTimesIdentity.x == Approx(2.0));
	REQUIRE(qTimesIdentity.y == Approx(3.0));
	REQUIRE(qTimesIdentity.z == Approx(4.0));

	// TODO - q * inverse(q)

	const auto multTest = TQuat<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0))
		* TQuat<TestType>(static_cast<TestType>(5.0), static_cast<TestType>(6.0), static_cast<TestType>(7.0), static_cast<TestType>(8.0));
	REQUIRE(multTest.w == Approx(-60.0));
	REQUIRE(multTest.x == Approx(12.0));
	REQUIRE(multTest.y == Approx(30.0));
	REQUIRE(multTest.z == Approx(24.0));

	// Test associativity
	const auto assocTestA = TQuat<TestType>(static_cast<TestType>(0.3), static_cast<TestType>(-0.5), static_cast<TestType>(0.1), static_cast<TestType>(0.8));
	const auto assocTestB = TQuat<TestType>(static_cast<TestType>(0.1), static_cast<TestType>(0.3), static_cast<TestType>(0.6), static_cast<TestType>(0.8));
	const auto assocTestC = TQuat<TestType>(static_cast<TestType>(-0.2), static_cast<TestType>(0.4), static_cast<TestType>(0.2), static_cast<TestType>(0.9));

	const auto leftMult = (assocTestA * assocTestB) * assocTestC;
	const auto rightMult = assocTestA * (assocTestB * assocTestC);

	REQUIRE(leftMult.w == Approx(rightMult.w).margin(1e-5));
	REQUIRE(leftMult.x == Approx(rightMult.x).margin(1e-5));
	REQUIRE(leftMult.y == Approx(rightMult.y).margin(1e-5));
	REQUIRE(leftMult.z == Approx(rightMult.z).margin(1e-5));
}

TEMPLATE_LIST_TEST_CASE("TQuat::*TVec3", "[tquat_*_tvec3]", FloatTypes)
{
	const auto identityRotation = TQuat<TestType>::Identity() * TVec3<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(-2.0), static_cast<TestType>(3.0));
	REQUIRE(identityRotation.x == Approx(1.0).margin(1e-5));
	REQUIRE(identityRotation.y == Approx(-2.0).margin(1e-5));
	REQUIRE(identityRotation.z == Approx(3.0).margin(1e-5));

	const auto rotationX90 = TQuat<TestType>(Math::Cos(static_cast<TestType>(45.0)), Math::Sin(static_cast<TestType>(45.0)), static_cast<TestType>(0.0), static_cast<TestType>(0.0))
		* TVec3<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(1.0), static_cast<TestType>(0.0));
	REQUIRE(rotationX90.x == Approx(0.0).margin(1e-5));
	REQUIRE(rotationX90.y == Approx(0.0).margin(1e-5));
	REQUIRE(rotationX90.z == Approx(1.0).margin(1e-5));

	const auto rotationZ180 = TQuat<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(1.0))
		* TVec3<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0));
	REQUIRE(rotationZ180.x == Approx(-1.0).margin(1e-5));
	REQUIRE(rotationZ180.y == Approx(-2.0).margin(1e-5));
	REQUIRE(rotationZ180.z == Approx(3.0).margin(1e-5));
}

TEMPLATE_LIST_TEST_CASE("TQuat::*T", "[tquat_operator_*t]", FloatTypes)
{
	constexpr auto w = static_cast<TestType>(1.0);
	constexpr auto x = static_cast<TestType>(2.0);
	constexpr auto y = static_cast<TestType>(3.0);
	constexpr auto z = static_cast<TestType>(4.0);

	const auto multTest = TQuat<TestType>(w, x, y, z) * static_cast<TestType>(5.0);
	REQUIRE(multTest.w == static_cast<TestType>(5.0));
	REQUIRE(multTest.x == static_cast<TestType>(10.0));
	REQUIRE(multTest.y == static_cast<TestType>(15.0));
	REQUIRE(multTest.z == static_cast<TestType>(20.0));

	const auto multTest2 = static_cast<TestType>(5.0) * TQuat<TestType>(w, x, y, z);
	REQUIRE(multTest.w == multTest2.w);
	REQUIRE(multTest.x == multTest2.x);
	REQUIRE(multTest.y == multTest2.y);
	REQUIRE(multTest.z == multTest2.z);
}

TEMPLATE_LIST_TEST_CASE("TVec4::/T", "[tvec4_operator_/t]", FloatTypes)
{
	const auto divTest = TQuat<TestType>(static_cast<TestType>(3.0), static_cast<TestType>(6.0), static_cast<TestType>(9.0), static_cast<TestType>(12.0)) / static_cast<TestType>(3.0);
	REQUIRE(divTest.w == static_cast<TestType>(1.0));
	REQUIRE(divTest.x == static_cast<TestType>(2.0));
	REQUIRE(divTest.y == static_cast<TestType>(3.0));
	REQUIRE(divTest.z == static_cast<TestType>(4.0));
}

TEMPLATE_LIST_TEST_CASE("TQuat::*=", "[tquat_*=]", FloatTypes)
{
	auto identityTimesQ = TQuat<TestType>::Identity();
	identityTimesQ *= TQuat<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0));
	REQUIRE(identityTimesQ.w == static_cast<TestType>(1.0));
	REQUIRE(identityTimesQ.x == static_cast<TestType>(2.0));
	REQUIRE(identityTimesQ.y == static_cast<TestType>(3.0));
	REQUIRE(identityTimesQ.z == static_cast<TestType>(4.0));

	auto qTimesIdentity = TQuat<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0));
	qTimesIdentity *= TQuat<TestType>::Identity();
	REQUIRE(qTimesIdentity.w == static_cast<TestType>(1.0));
	REQUIRE(qTimesIdentity.x == static_cast<TestType>(2.0));
	REQUIRE(qTimesIdentity.y == static_cast<TestType>(3.0));
	REQUIRE(qTimesIdentity.z == static_cast<TestType>(4.0));

	// TODO - q *= inverse(q)

	auto multTest = TQuat<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0));
	multTest *= TQuat<TestType>(static_cast<TestType>(5.0), static_cast<TestType>(6.0), static_cast<TestType>(7.0), static_cast<TestType>(8.0));
	REQUIRE(multTest.w == static_cast<TestType>(-60.0));
	REQUIRE(multTest.x == static_cast<TestType>(12.0));
	REQUIRE(multTest.y == static_cast<TestType>(30.0));
	REQUIRE(multTest.z == static_cast<TestType>(24.0));

	// Test associativity
	const auto assocTestA = TQuat<TestType>(static_cast<TestType>(0.3), static_cast<TestType>(-0.5), static_cast<TestType>(0.1), static_cast<TestType>(0.8));
	const auto assocTestB = TQuat<TestType>(static_cast<TestType>(0.1), static_cast<TestType>(0.3), static_cast<TestType>(0.6), static_cast<TestType>(0.8));
	const auto assocTestC = TQuat<TestType>(static_cast<TestType>(-0.2), static_cast<TestType>(0.4), static_cast<TestType>(0.2), static_cast<TestType>(0.9));

	auto leftMult = (assocTestA * assocTestB);
	leftMult *= assocTestC;

	auto rightMult = assocTestA;
	rightMult *= (assocTestB * assocTestC);

	REQUIRE(leftMult.w == Approx(rightMult.w).margin(1e-5));
	REQUIRE(leftMult.x == Approx(rightMult.x).margin(1e-5));
	REQUIRE(leftMult.y == Approx(rightMult.y).margin(1e-5));
	REQUIRE(leftMult.z == Approx(rightMult.z).margin(1e-5));
}

TEMPLATE_LIST_TEST_CASE("TQuat::*=T", "[tquat_operator_*=t]", FloatTypes)
{
	auto multEqualTest = TQuat<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0));
	multEqualTest *= static_cast<TestType>(5.0);
	REQUIRE(multEqualTest.w == static_cast<TestType>(5.0));
	REQUIRE(multEqualTest.x == static_cast<TestType>(10.0));
	REQUIRE(multEqualTest.y == static_cast<TestType>(15.0));
	REQUIRE(multEqualTest.z == static_cast<TestType>(20.0));
}

TEMPLATE_LIST_TEST_CASE("TVec4::/=T", "[tvec4_operator_/=t]", FloatTypes)
{
	auto divTest = TQuat<TestType>(static_cast<TestType>(3.0), static_cast<TestType>(6.0), static_cast<TestType>(9.0), static_cast<TestType>(12.0));
	divTest /= static_cast<TestType>(3.0);
	REQUIRE(divTest.w == static_cast<TestType>(1.0));
	REQUIRE(divTest.x == static_cast<TestType>(2.0));
	REQUIRE(divTest.y == static_cast<TestType>(3.0));
	REQUIRE(divTest.z == static_cast<TestType>(4.0));
}

TEMPLATE_LIST_TEST_CASE("TQuat::SquaredMagnitude", "[tquat_squared_magnitude]", FloatTypes)
{
	auto magTest = TQuat<TestType>(static_cast<TestType>(4.0), static_cast<TestType>(4.0), static_cast<TestType>(4.0), static_cast<TestType>(4.0));
	REQUIRE(magTest.SquaredMagnitude() == static_cast<TestType>(64.0));
}

TEMPLATE_LIST_TEST_CASE("TQuat::Magnitude", "[tquat_magnitude]", FloatTypes)
{
	auto magTest = TQuat<TestType>(static_cast<TestType>(4.0), static_cast<TestType>(4.0), static_cast<TestType>(4.0), static_cast<TestType>(4.0));
	REQUIRE(magTest.Magnitude() == Math::Sqrt(static_cast<TestType>(64.0)));

	auto magTest2 = TQuat<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0));
	REQUIRE(magTest2.Magnitude() == static_cast<TestType>(0.0));
}

TEMPLATE_LIST_TEST_CASE("TQuat::Normal", "[tquat_normal]", FloatTypes)
{
	auto normalTest = TQuat<TestType>(static_cast<TestType>(4.0), static_cast<TestType>(4.0), static_cast<TestType>(4.0), static_cast<TestType>(4.0));
	auto normal = normalTest.Normal();
	const auto expected = normalTest / Math::Sqrt(static_cast<TestType>(64.0));
	REQUIRE(Math::IsNear(normal.Magnitude(), static_cast<TestType>(1.0)));
	REQUIRE(Math::IsNear(normal.w, expected.w));
	REQUIRE(Math::IsNear(normal.x, expected.x));
	REQUIRE(Math::IsNear(normal.y, expected.y));
	REQUIRE(Math::IsNear(normal.z, expected.z));
}

TEMPLATE_LIST_TEST_CASE("TQuat::Dot", "[tquat_dot]", FloatTypes)
{
	REQUIRE(TQuat<TestType>::Dot(
		TQuat<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0)),
		TQuat<TestType>(static_cast<TestType>(5.0), static_cast<TestType>(6.0), static_cast<TestType>(7.0), static_cast<TestType>(8.0))) == Approx(70.0));
	REQUIRE(TQuat<TestType>::Dot(
		TQuat<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0)),
		TQuat<TestType>(static_cast<TestType>(3.0), static_cast<TestType>(2.0), static_cast<TestType>(1.0), static_cast<TestType>(4.0))) == Approx(0.0));
	REQUIRE(TQuat<TestType>::Dot(
		TQuat<TestType>(static_cast<TestType>(-1.0), static_cast<TestType>(2.0), static_cast<TestType>(-3.0), static_cast<TestType>(4.0)),
		TQuat<TestType>(static_cast<TestType>(-4.0), static_cast<TestType>(3.0), static_cast<TestType>(-2.0), static_cast<TestType>(1.0))) == Approx(20.0));
}

TEMPLATE_LIST_TEST_CASE("TQuat::Lerp", "[tquat_lerp]", FloatTypes)
{
	const auto q1 = TQuat<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(1.0));
	const auto q2 = TQuat<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(1.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0));

	const auto q1Norm = q1.Normal();
	auto result = TQuat<TestType>::Lerp(q1, q2, static_cast<TestType>(0.0));
	REQUIRE(result.w == Approx(q1Norm.w));
	REQUIRE(result.x == Approx(q1Norm.x));
	REQUIRE(result.y == Approx(q1Norm.y));
	REQUIRE(result.z == Approx(q1Norm.z));

	const auto q2Norm = q2.Normal();
	result = TQuat<TestType>::Lerp(q1, q2, static_cast<TestType>(1.0));
	REQUIRE(result.w == Approx(q2Norm.w));
	REQUIRE(result.x == Approx(q2Norm.x));
	REQUIRE(result.y == Approx(q2Norm.y));
	REQUIRE(result.z == Approx(q2Norm.z));

	result = TQuat<TestType>::Lerp(q1, q2, static_cast<TestType>(0.5));
	REQUIRE(result.w == Approx(0.0));
	REQUIRE(result.x == Approx(0.70710678118654746));
	REQUIRE(result.y == Approx(0.0));
	REQUIRE(result.z == Approx(0.70710678118654746));

	const auto q3 = TQuat<TestType>::Identity();
	const auto q4 = TQuat<TestType>(static_cast<TestType>(-0.5), static_cast<TestType>(-0.866025403784), static_cast<TestType>(0.0), static_cast<TestType>(0.0));
	REQUIRE(TQuat<TestType>::Dot(q3, q4) < static_cast<TestType>(0.0));

	result = TQuat<TestType>::Lerp(q3, q4, static_cast<TestType>(0.5));
	REQUIRE(result.w == Approx(0.86602540378454829));
	REQUIRE(result.x == Approx(0.49999999999980999));
	REQUIRE(result.y == Approx(0.0));
	REQUIRE(result.z == Approx(0.0));
}

TEMPLATE_LIST_TEST_CASE("TQuat::IsNear", "[tquat_is_near]", FloatTypes)
{
	const auto testA = TQuat<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0));
	const auto testB = TQuat<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0));
	const auto testC = TQuat<TestType>(static_cast<TestType>(1.0001), static_cast<TestType>(2.0001), static_cast<TestType>(3.1), static_cast<TestType>(3.9995));

	REQUIRE(testA.IsNear(testA));
	REQUIRE(testA.IsNear(testB));
	REQUIRE(!testA.IsNear(testC));

	REQUIRE(testB.IsNear(testB));
	REQUIRE(!testB.IsNear(testC));

	REQUIRE(testC.IsNear(testC));
}

TEMPLATE_LIST_TEST_CASE("TQuat::IsValid", "[tquat_is_valid]", FloatTypes)
{
	const auto valid = TQuat<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0));
	const auto invalid = TQuat<TestType>(Math::TInfinity<TestType>, static_cast<TestType>(0.0), static_cast<TestType>(-1.0), static_cast<TestType>(-2.0));

	REQUIRE(valid.IsValid());
	REQUIRE(!invalid.IsValid());
}
