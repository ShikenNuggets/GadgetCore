#include <tuple>
#include <type_traits>

#include <catch2/catch_all.hpp>

#include "GCore/Math/Math.hpp"
#include "GCore/Math/TMat4.hpp"

using namespace Gadget;
using Catch::Approx;

using FloatTypes = std::tuple<float, double, long double, Gadget::Math::GFloat>;

TEMPLATE_LIST_TEST_CASE("TMat4::TMat4", "[tmat4_constructor]", FloatTypes)
{
	const TMat4<TestType> defaultConstructed;
	const auto identity = TMat4<TestType>::Identity();

	for (size_t i = 0; i < 4 * 4; ++i)
	{
		REQUIRE(defaultConstructed[i] == identity[i]);
	}
}

TEMPLATE_LIST_TEST_CASE("TMat4::TMat4(T...)", "[tmat4_constructor_t]", FloatTypes)
{
	const auto mat4 = TMat4<TestType>(
		static_cast<TestType>(0.0), static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0),
		static_cast<TestType>(4.0), static_cast<TestType>(5.0), static_cast<TestType>(6.0), static_cast<TestType>(7.0),
		static_cast<TestType>(8.0), static_cast<TestType>(9.0), static_cast<TestType>(10.0), static_cast<TestType>(11.0),
		static_cast<TestType>(12.0), static_cast<TestType>(13.0), static_cast<TestType>(14.0), static_cast<TestType>(15.0));
	for (size_t i = 0; i < 4 * 4; ++i)
	{
		REQUIRE(mat4[i] == static_cast<TestType>(i));
	}
}

TEMPLATE_LIST_TEST_CASE("TMat4::operator[]", "[tmat4_operator_array]", FloatTypes)
{
	auto mat = TMat4<TestType>::Identity();
	for (size_t i = 0; i < TMat4<TestType>::Size(); ++i)
	{
		mat[i] = static_cast<TestType>(i);
	}

	for (size_t i = 0; i < TMat4<TestType>::Size(); ++i)
	{
		REQUIRE(mat[i] == static_cast<TestType>(i));
	}

	REQUIRE_THROWS(mat[static_cast<size_t>(-1)]);
	REQUIRE_THROWS(mat[TMat4<TestType>::Size()]);
}

TEMPLATE_LIST_TEST_CASE("TMat4::operator*(TMat4)", "[tmat4_operator_*_tmat4]", FloatTypes)
{
	const auto identity = TMat4<TestType>::Identity();
	const auto zero = TMat4<TestType>(
		static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0),
		static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0),
		static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0),
		static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0));
	const auto testMat1 = TMat4<TestType>(
		static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0),
		static_cast<TestType>(5.0), static_cast<TestType>(6.0), static_cast<TestType>(7.0), static_cast<TestType>(8.0),
		static_cast<TestType>(9.0), static_cast<TestType>(10.0), static_cast<TestType>(11.0), static_cast<TestType>(12.0),
		static_cast<TestType>(13.0), static_cast<TestType>(14.0), static_cast<TestType>(15.0), static_cast<TestType>(16.0));
	const auto testMat2 = TMat4<TestType>(
		static_cast<TestType>(16.0), static_cast<TestType>(15.0), static_cast<TestType>(14.0), static_cast<TestType>(13.0),
		static_cast<TestType>(12.0), static_cast<TestType>(11.0), static_cast<TestType>(10.0), static_cast<TestType>(9.0),
		static_cast<TestType>(8.0), static_cast<TestType>(7.0), static_cast<TestType>(6.0), static_cast<TestType>(5.0),
		static_cast<TestType>(4.0), static_cast<TestType>(3.0), static_cast<TestType>(2.0), static_cast<TestType>(1.0));

	const auto resultA = identity * testMat1;
	for (size_t i = 0; i < TMat4<TestType>::Size(); ++i)
	{
		REQUIRE(resultA[i] == testMat1[i]);
	}

	const auto resultB = testMat1 * identity;
	for (size_t i = 0; i < TMat4<TestType>::Size(); ++i)
	{
		REQUIRE(resultB[i] == testMat1[i]);
	}

	const auto resultC = zero * testMat1;
	for (size_t i = 0; i < TMat4<TestType>::Size(); ++i)
	{
		REQUIRE(resultC[i] == zero[i]);
	}

	const auto resultD = testMat1 * testMat2;
	REQUIRE(resultD[0] == static_cast<TestType>(386.0));
	REQUIRE(resultD[1] == static_cast<TestType>(444.0));
	REQUIRE(resultD[2] == static_cast<TestType>(502.0));
	REQUIRE(resultD[3] == static_cast<TestType>(560.0));

	REQUIRE(resultD[4] == static_cast<TestType>(274.0));
	REQUIRE(resultD[5] == static_cast<TestType>(316.0));
	REQUIRE(resultD[6] == static_cast<TestType>(358.0));
	REQUIRE(resultD[7] == static_cast<TestType>(400.0));

	REQUIRE(resultD[8] == static_cast<TestType>(162.0));
	REQUIRE(resultD[9] == static_cast<TestType>(188.0));
	REQUIRE(resultD[10] == static_cast<TestType>(214.0));
	REQUIRE(resultD[11] == static_cast<TestType>(240.0));

	REQUIRE(resultD[12] == static_cast<TestType>(50.0));
	REQUIRE(resultD[13] == static_cast<TestType>(60.0));
	REQUIRE(resultD[14] == static_cast<TestType>(70.0));
	REQUIRE(resultD[15] == static_cast<TestType>(80.0));
}

TEMPLATE_LIST_TEST_CASE("TMat4::operator*(TVec3)", "[tmat4_operator_*_tvec3]", FloatTypes)
{
	const auto identity = TMat4<TestType>::Identity();
	const auto testVec = TVec3<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0));

	const auto resultA = identity * testVec;
	REQUIRE(resultA.x == Approx(testVec.x));
	REQUIRE(resultA.y == Approx(testVec.y));
	REQUIRE(resultA.z == Approx(testVec.z));

	const auto translate = Math::Translate(TVec3<TestType>(static_cast<TestType>(10.0), static_cast<TestType>(20.0), static_cast<TestType>(30.0)));
	const auto resultB = translate * testVec;
	REQUIRE(resultB.x == Approx(11.0));
	REQUIRE(resultB.y == Approx(22.0));
	REQUIRE(resultB.z == Approx(33.0));
}

TEMPLATE_LIST_TEST_CASE("TMat4::operator*(TVec4)", "[tmat4_operator_*_tvec4]", FloatTypes)
{
	const auto identity = TMat4<TestType>::Identity();
	const auto testVec = TVec4<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(1.0));

	const auto resultA = identity * testVec;
	REQUIRE(resultA.x == Approx(testVec.x));
	REQUIRE(resultA.y == Approx(testVec.y));
	REQUIRE(resultA.z == Approx(testVec.z));
	REQUIRE(resultA.w == Approx(testVec.w));

	const auto translate = Math::Translate(TVec3<TestType>(static_cast<TestType>(10.0), static_cast<TestType>(20.0), static_cast<TestType>(30.0)));
	const auto resultB = translate * testVec;
	CHECK(resultB.x == Approx(11.0));
	CHECK(resultB.y == Approx(22.0));
	CHECK(resultB.z == Approx(33.0));
	CHECK(resultB.w == Approx(1.0));

	const auto directionVec = TVec4<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(0.0));
	const auto resultC = translate * directionVec;
	CHECK(resultC.x == Approx(1.0)); // No translation applied because w=0
	CHECK(resultC.y == Approx(2.0));
	CHECK(resultC.z == Approx(3.0));
	CHECK(resultC.w == Approx(0.0));
}

TEMPLATE_LIST_TEST_CASE("TMat4::operator*=(TMat4)", "[tmat4_operator_*=_tmat4]", FloatTypes)
{
	const auto identity = TMat4<TestType>::Identity();
	const auto zero = TMat4<TestType>(
		static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0),
		static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0),
		static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0),
		static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0));
	const auto testMat1 = TMat4<TestType>(
		static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0),
		static_cast<TestType>(5.0), static_cast<TestType>(6.0), static_cast<TestType>(7.0), static_cast<TestType>(8.0),
		static_cast<TestType>(9.0), static_cast<TestType>(10.0), static_cast<TestType>(11.0), static_cast<TestType>(12.0),
		static_cast<TestType>(13.0), static_cast<TestType>(14.0), static_cast<TestType>(15.0), static_cast<TestType>(16.0));
	const auto testMat2 = TMat4<TestType>(
		static_cast<TestType>(16.0), static_cast<TestType>(15.0), static_cast<TestType>(14.0), static_cast<TestType>(13.0),
		static_cast<TestType>(12.0), static_cast<TestType>(11.0), static_cast<TestType>(10.0), static_cast<TestType>(9.0),
		static_cast<TestType>(8.0), static_cast<TestType>(7.0), static_cast<TestType>(6.0), static_cast<TestType>(5.0),
		static_cast<TestType>(4.0), static_cast<TestType>(3.0), static_cast<TestType>(2.0), static_cast<TestType>(1.0));

	const auto truthA = identity * testMat1;
	auto resultA = identity;
	resultA *= testMat1;
	for (size_t i = 0; i < TMat4<TestType>::Size(); ++i)
	{
		REQUIRE(resultA[i] == truthA[i]);
	}

	const auto truthB = testMat1 * identity;
	auto resultB = testMat1;
	resultB *= identity;
	for (size_t i = 0; i < TMat4<TestType>::Size(); ++i)
	{
		REQUIRE(resultB[i] == truthB[i]);
	}

	const auto truthC = zero * testMat1;
	auto resultC = zero;
	resultC *= testMat1;
	for (size_t i = 0; i < TMat4<TestType>::Size(); ++i)
	{
		REQUIRE(resultC[i] == truthC[i]);
	}

	const auto truthD = testMat1 * testMat2;
	auto resultD = testMat1;
	resultD *= testMat2;
	for (size_t i = 0; i < TMat4<TestType>::Size(); ++i)
	{
		REQUIRE(resultD[i] == truthD[i]);
	}
}

TEMPLATE_LIST_TEST_CASE("TMat4::Identity", "[tmat4_identity]", FloatTypes)
{
	const auto identity = TMat4<TestType>::Identity();
	REQUIRE(identity[0] == static_cast<TestType>(1.0));
	REQUIRE(identity[1] == static_cast<TestType>(0.0));
	REQUIRE(identity[2] == static_cast<TestType>(0.0));
	REQUIRE(identity[3] == static_cast<TestType>(0.0));

	REQUIRE(identity[4] == static_cast<TestType>(0.0));
	REQUIRE(identity[5] == static_cast<TestType>(1.0));
	REQUIRE(identity[6] == static_cast<TestType>(0.0));
	REQUIRE(identity[7] == static_cast<TestType>(0.0));

	REQUIRE(identity[8] == static_cast<TestType>(0.0));
	REQUIRE(identity[9] == static_cast<TestType>(0.0));
	REQUIRE(identity[10] == static_cast<TestType>(1.0));
	REQUIRE(identity[11] == static_cast<TestType>(0.0));

	REQUIRE(identity[12] == static_cast<TestType>(0.0));
	REQUIRE(identity[13] == static_cast<TestType>(0.0));
	REQUIRE(identity[14] == static_cast<TestType>(0.0));
	REQUIRE(identity[15] == static_cast<TestType>(1.0));
}

TEMPLATE_LIST_TEST_CASE("TMat4::Transpose", "[tmat4_transpose]", FloatTypes)
{
	const auto identity = TMat4<TestType>::Identity();
	const auto transposeIdentity = identity.Transpose();
	REQUIRE(transposeIdentity[0] == identity[0]);
	REQUIRE(transposeIdentity[1] == identity[1]);
	REQUIRE(transposeIdentity[2] == identity[2]);
	REQUIRE(transposeIdentity[3] == identity[3]);

	const auto mat = TMat4<TestType>(
		static_cast<TestType>(0.0), static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0),
		static_cast<TestType>(4.0), static_cast<TestType>(5.0), static_cast<TestType>(6.0), static_cast<TestType>(7.0),
		static_cast<TestType>(8.0), static_cast<TestType>(9.0), static_cast<TestType>(10.0), static_cast<TestType>(11.0),
		static_cast<TestType>(12.0), static_cast<TestType>(13.0), static_cast<TestType>(14.0), static_cast<TestType>(15.0));
	const auto trMat = mat.Transpose();
	REQUIRE(trMat[0] == mat[0]);
	REQUIRE(trMat[1] == mat[4]);
	REQUIRE(trMat[2] == mat[8]);
	REQUIRE(trMat[3] == mat[12]);
	REQUIRE(trMat[4] == mat[1]);
	REQUIRE(trMat[5] == mat[5]);
	REQUIRE(trMat[6] == mat[9]);
	REQUIRE(trMat[7] == mat[13]);
	REQUIRE(trMat[8] == mat[2]);
	REQUIRE(trMat[9] == mat[6]);
	REQUIRE(trMat[10] == mat[10]);
	REQUIRE(trMat[11] == mat[14]);
	REQUIRE(trMat[12] == mat[3]);
	REQUIRE(trMat[13] == mat[7]);
	REQUIRE(trMat[14] == mat[11]);
	REQUIRE(trMat[15] == mat[15]);
}

TEMPLATE_LIST_TEST_CASE("TMat4::Determinant", "[tmat4_determinant]", FloatTypes)
{
	const auto identity = TMat4<TestType>::Identity();
	REQUIRE(identity.Determinant() == Approx(1.0));

	auto m = TMat4<TestType>(
		static_cast<TestType>(1.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0),
		static_cast<TestType>(2.0), static_cast<TestType>(1.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0),
		static_cast<TestType>(3.0), static_cast<TestType>(2.0), static_cast<TestType>(1.0), static_cast<TestType>(0.0),
		static_cast<TestType>(4.0), static_cast<TestType>(3.0), static_cast<TestType>(2.0), static_cast<TestType>(1.0));
	REQUIRE(m.Determinant() == Approx(1.0));

	m = TMat4<TestType>(
		static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0),
		static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0),
		static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0),
		static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0));
	REQUIRE(m.Determinant() == static_cast<TestType>(0.0));

	m = identity;
	m[15] = static_cast<TestType>(-1.0);
	REQUIRE(m.Determinant() == Approx(-1.0));

	const auto dense = TMat4<TestType>(
		static_cast<TestType>(2.0), static_cast<TestType>(2.0), static_cast<TestType>(4.0), static_cast<TestType>(2.0),
		static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0),
		static_cast<TestType>(3.0), static_cast<TestType>(5.0), static_cast<TestType>(9.0), static_cast<TestType>(10.0),
		static_cast<TestType>(4.0), static_cast<TestType>(5.0), static_cast<TestType>(10.0), static_cast<TestType>(9.0)
	);
	REQUIRE(dense.Determinant() == Approx(6.0));

	const auto unique = TMat4<TestType>(
		static_cast<TestType>(3.0), static_cast<TestType>(-8.0), static_cast<TestType>(-7.0), static_cast<TestType>(4.0),
		static_cast<TestType>(5.0), static_cast<TestType>(-4.0), static_cast<TestType>(7.0), static_cast<TestType>(-3.0),
		static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(6.0), static_cast<TestType>(-2.0),
		static_cast<TestType>(-9.0), static_cast<TestType>(9.0), static_cast<TestType>(-6.0), static_cast<TestType>(-1.0)
	);
	REQUIRE(unique.Determinant() == Approx(1.0));
}

TEMPLATE_LIST_TEST_CASE("TMat4::Inverse", "[tmat4_inverse]", FloatTypes)
{
	constexpr double prodMargin = std::is_same_v<TestType, float> ? 1e-3 : 1e-6;

	const auto identity = TMat4<TestType>::Identity();
	const auto invId = identity.Inverse();
	for (size_t i = 0; i < TMat4<TestType>::Size(); ++i)
	{
		REQUIRE(invId[i] == identity[i]);
	}

	auto m = TMat4<TestType>(
		static_cast<TestType>(1.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0),
		static_cast<TestType>(2.0), static_cast<TestType>(1.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0),
		static_cast<TestType>(3.0), static_cast<TestType>(2.0), static_cast<TestType>(1.0), static_cast<TestType>(0.0),
		static_cast<TestType>(4.0), static_cast<TestType>(3.0), static_cast<TestType>(2.0), static_cast<TestType>(1.0)).Inverse();
	REQUIRE(m[0] == Approx(1.0));
	REQUIRE(m[1] == Approx(0.0));
	REQUIRE(m[2] == Approx(0.0));
	REQUIRE(m[3] == Approx(0.0));
	REQUIRE(m[4] == Approx(-2.0));
	REQUIRE(m[5] == Approx(1.0));
	REQUIRE(m[6] == Approx(0.0));
	REQUIRE(m[7] == Approx(0.0));
	REQUIRE(m[8] == Approx(1.0));
	REQUIRE(m[9] == Approx(-2.0));
	REQUIRE(m[10] == Approx(1.0));
	REQUIRE(m[11] == Approx(0.0));
	REQUIRE(m[12] == Approx(0.0));
	REQUIRE(m[13] == Approx(1.0));
	REQUIRE(m[14] == Approx(-2.0));
	REQUIRE(m[15] == Approx(1.0));

	m = TMat4<TestType>(
		static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0),
		static_cast<TestType>(2.0), static_cast<TestType>(4.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0),
		static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0),
		static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0)).Inverse();
	for (size_t i = 0; i < TMat4<TestType>::Size(); ++i)
	{
		REQUIRE(m[i] == static_cast<TestType>(0.0));
	}

	const auto dense = TMat4<TestType>(
		static_cast<TestType>(2.0), static_cast<TestType>(2.0), static_cast<TestType>(4.0), static_cast<TestType>(2.0),
		static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0),
		static_cast<TestType>(3.0), static_cast<TestType>(5.0), static_cast<TestType>(9.0), static_cast<TestType>(10.0),
		static_cast<TestType>(4.0), static_cast<TestType>(5.0), static_cast<TestType>(10.0), static_cast<TestType>(9.0)
	);
	const auto denseInv = dense.Inverse();
	const auto prodLeft = dense * denseInv;
	const auto prodRight = denseInv * dense;
	for (size_t i = 0; i < TMat4<TestType>::Size(); ++i)
	{
		REQUIRE(prodLeft[i] == Approx(identity[i]).margin(prodMargin));
		REQUIRE(prodRight[i] == Approx(identity[i]).margin(prodMargin));
	}

	const auto unique = TMat4<TestType>(
		static_cast<TestType>(3.0), static_cast<TestType>(-8.0), static_cast<TestType>(-7.0), static_cast<TestType>(4.0),
		static_cast<TestType>(5.0), static_cast<TestType>(-4.0), static_cast<TestType>(7.0), static_cast<TestType>(-3.0),
		static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(6.0), static_cast<TestType>(-2.0),
		static_cast<TestType>(-9.0), static_cast<TestType>(9.0), static_cast<TestType>(-6.0), static_cast<TestType>(-1.0)
	);
	const auto expectedUniqueInv = TMat4<TestType>(
		static_cast<TestType>(158.0), static_cast<TestType>(8.0), static_cast<TestType>(261.0), static_cast<TestType>(86.0),
		static_cast<TestType>(101.0), static_cast<TestType>(5.0), static_cast<TestType>(167.0), static_cast<TestType>(55.0),
		static_cast<TestType>(-77.0), static_cast<TestType>(-4.0), static_cast<TestType>(-127.0), static_cast<TestType>(-42.0),
		static_cast<TestType>(-51.0), static_cast<TestType>(-3.0), static_cast<TestType>(-84.0), static_cast<TestType>(-28.0)
	);
	const auto uniqueInv = unique.Inverse();
	const auto uniqueProdLeft = unique * uniqueInv;
	const auto uniqueProdRight = uniqueInv * unique;
	for (size_t i = 0; i < TMat4<TestType>::Size(); ++i)
	{
		REQUIRE(uniqueInv[i] == Approx(expectedUniqueInv[i]));
		REQUIRE(uniqueProdLeft[i] == Approx(identity[i]).margin(prodMargin));
		REQUIRE(uniqueProdRight[i] == Approx(identity[i]).margin(prodMargin));
	}
}

TEMPLATE_LIST_TEST_CASE("TMat4::Orthographic", "[tmat4_orthographic]", FloatTypes)
{
	auto m = TMat4<TestType>::Orthographic(
		static_cast<TestType>(-1.0), static_cast<TestType>(1.0),
		static_cast<TestType>(-1.0), static_cast<TestType>(1.0),
		static_cast<TestType>(-1.0), static_cast<TestType>(1.0));
	REQUIRE(m[0] == Approx(1.0));
	REQUIRE(m[5] == Approx(1.0));
	REQUIRE(m[10] == Approx(-1.0));
	REQUIRE(m[15] == Approx(1.0));
	REQUIRE(m[12] == Approx(0.0));
	REQUIRE(m[13] == Approx(0.0));
	REQUIRE(m[14] == Approx(0.0));

	const auto left = static_cast<TestType>(-2.0);
	const auto right = static_cast<TestType>(6.0);
	const auto bottom = static_cast<TestType>(-1.0);
	const auto top = static_cast<TestType>(3.0);
	const auto near = static_cast<TestType>(-5.0);
	const auto far = static_cast<TestType>(15.0);

	m = TMat4<TestType>::Orthographic(left, right, bottom, top, near, far);
	REQUIRE(m[0] == Approx(0.25));
	REQUIRE(m[5] == Approx(0.5));
	REQUIRE(m[10] == Approx(-0.1));

	REQUIRE(m[12] == Approx(-0.5));
	REQUIRE(m[13] == Approx(-0.5));
	REQUIRE(m[14] == Approx(-0.5));
	REQUIRE(m[15] == Approx(1.0));
}

TEMPLATE_LIST_TEST_CASE("TMat4::PerspectiveGL", "[tmat4_perspective_gl]", FloatTypes)
{
	SECTION("Basic perspective matrix")
	{
		const auto fov = static_cast<TestType>(90.0);
		const auto aspect = static_cast<TestType>(1.0);
		const auto nearPlane = static_cast<TestType>(0.1);
		const auto farPlane = static_cast<TestType>(100.0);

		const auto m = TMat4<TestType>::PerspectiveGL(fov, aspect, nearPlane, farPlane);
		const auto cot = static_cast<TestType>(1.0) / Math::Tan(fov * static_cast<TestType>(0.5));

		REQUIRE(m[0] == Approx(cot / aspect));
		REQUIRE(m[5] == Approx(cot));

		REQUIRE(m[10] == Approx((nearPlane + farPlane) / (nearPlane - farPlane)));
		REQUIRE(m[11] == Approx(-1.0));
		REQUIRE(m[14] == Approx((static_cast<TestType>(2.0) * nearPlane * farPlane) / (nearPlane - farPlane)));

		REQUIRE(m[1] == Approx(0.0));
		REQUIRE(m[2] == Approx(0.0));
		REQUIRE(m[3] == Approx(0.0));
		REQUIRE(m[4] == Approx(0.0));
		REQUIRE(m[6] == Approx(0.0));
		REQUIRE(m[7] == Approx(0.0));
		REQUIRE(m[8] == Approx(0.0));
		REQUIRE(m[9] == Approx(0.0));
		REQUIRE(m[12] == Approx(0.0));
		REQUIRE(m[13] == Approx(0.0));
		REQUIRE(m[15] == Approx(0.0));
	}

	SECTION("Aspect ratio variation")
	{
		const auto fov = static_cast<TestType>(60.0);
		const auto aspect = static_cast<TestType>(16.0 / 9.0);
		const auto nearPlane = static_cast<TestType>(0.5);
		const auto farPlane = static_cast<TestType>(500.0);

		const auto m = TMat4<TestType>::PerspectiveGL(fov, aspect, nearPlane, farPlane);
		const auto cot = static_cast<TestType>(1.0) / Math::Tan(fov * static_cast<TestType>(0.5));

		REQUIRE(m[0] == Approx(cot / aspect));
		REQUIRE(m[5] == Approx(cot));

		REQUIRE(m[10] == Approx((nearPlane + farPlane) / (nearPlane - farPlane)));
		REQUIRE(m[14] == Approx((static_cast<TestType>(2.0) * nearPlane * farPlane) / (nearPlane - farPlane)));
	}
}

TEMPLATE_LIST_TEST_CASE("TMat4::PerspectiveVK", "[tmat4_perspective_vk]", FloatTypes)
{
	SECTION("Basic perspective matrix")
	{
		const auto fov = static_cast<TestType>(90.0);
		const auto aspect = static_cast<TestType>(1.0);
		const auto nearPlane = static_cast<TestType>(0.1);
		const auto farPlane = static_cast<TestType>(100.0);

		const auto m = TMat4<TestType>::PerspectiveVK(fov, aspect, nearPlane, farPlane);
		const auto cot = static_cast<TestType>(1.0) / Math::Tan(fov * static_cast<TestType>(0.5));

		REQUIRE(m[0] == Approx(cot / aspect));
		REQUIRE(m[5] == Approx(-cot));

		REQUIRE(m[10] == Approx(farPlane / (nearPlane - farPlane)));
		REQUIRE(m[11] == Approx(-1.0));
		REQUIRE(m[14] == Approx((nearPlane * farPlane) / (nearPlane - farPlane)));

		REQUIRE(m[1] == Approx(0.0));
		REQUIRE(m[2] == Approx(0.0));
		REQUIRE(m[3] == Approx(0.0));
		REQUIRE(m[4] == Approx(0.0));
		REQUIRE(m[6] == Approx(0.0));
		REQUIRE(m[7] == Approx(0.0));
		REQUIRE(m[8] == Approx(0.0));
		REQUIRE(m[9] == Approx(0.0));
		REQUIRE(m[12] == Approx(0.0));
		REQUIRE(m[13] == Approx(0.0));
		REQUIRE(m[15] == Approx(0.0));
	}

	SECTION("Aspect ratio variation")
	{
		const auto fov = static_cast<TestType>(60.0);
		const auto aspect = static_cast<TestType>(16.0 / 9.0);
		const auto nearPlane = static_cast<TestType>(0.5);
		const auto farPlane = static_cast<TestType>(500.0);

		const auto m = TMat4<TestType>::PerspectiveVK(fov, aspect, nearPlane, farPlane);
		const auto cot = static_cast<TestType>(1.0) / Math::Tan(fov * static_cast<TestType>(0.5));

		REQUIRE(m[0] == Approx(cot / aspect));
		REQUIRE(m[5] == Approx(-cot));

		REQUIRE(m[10] == Approx(farPlane / (nearPlane - farPlane)));
		REQUIRE(m[14] == Approx((nearPlane * farPlane) / (nearPlane - farPlane)));
	}
}

TEMPLATE_LIST_TEST_CASE("TMat4::PerspectiveGPU", "[tmat4_perspective_gpu]", FloatTypes)
{
	SECTION("Basic perspective matrix")
	{
		const auto fov = static_cast<TestType>(90.0);
		const auto aspect = static_cast<TestType>(1.0);
		const auto nearPlane = static_cast<TestType>(0.1);
		const auto farPlane = static_cast<TestType>(100.0);

		const auto m = TMat4<TestType>::PerspectiveGPU(fov, aspect, nearPlane, farPlane);
		const auto cot = static_cast<TestType>(1.0) / Math::Tan(fov * static_cast<TestType>(0.5));

		REQUIRE(m[0] == Approx(cot / aspect));
		REQUIRE(m[5] == Approx(cot));

		REQUIRE(m[10] == Approx(farPlane / (nearPlane - farPlane)));
		REQUIRE(m[11] == Approx(-1.0));
		REQUIRE(m[14] == Approx((nearPlane * farPlane) / (nearPlane - farPlane)));

		REQUIRE(m[1] == Approx(0.0));
		REQUIRE(m[2] == Approx(0.0));
		REQUIRE(m[3] == Approx(0.0));
		REQUIRE(m[4] == Approx(0.0));
		REQUIRE(m[6] == Approx(0.0));
		REQUIRE(m[7] == Approx(0.0));
		REQUIRE(m[8] == Approx(0.0));
		REQUIRE(m[9] == Approx(0.0));
		REQUIRE(m[12] == Approx(0.0));
		REQUIRE(m[13] == Approx(0.0));
		REQUIRE(m[15] == Approx(0.0));
	}

	SECTION("Aspect ratio variation")
	{
		const auto fov = static_cast<TestType>(60.0);
		const auto aspect = static_cast<TestType>(16.0 / 9.0);
		const auto nearPlane = static_cast<TestType>(0.5);
		const auto farPlane = static_cast<TestType>(500.0);

		const auto m = TMat4<TestType>::PerspectiveGPU(fov, aspect, nearPlane, farPlane);
		const auto cot = static_cast<TestType>(1.0) / Math::Tan(fov * static_cast<TestType>(0.5));

		REQUIRE(m[0] == Approx(cot / aspect));
		REQUIRE(m[5] == Approx(cot));

		REQUIRE(m[10] == Approx(farPlane / (nearPlane - farPlane)));
		REQUIRE(m[14] == Approx((nearPlane * farPlane) / (nearPlane - farPlane)));
	}
}

TEMPLATE_LIST_TEST_CASE("TMat4::IsValid", "[tmat4_is_valid]", FloatTypes)
{
	const auto identity = TMat4<TestType>::Identity();
	REQUIRE(identity.IsValid());

	const auto inf = TMat4<TestType>(
		Math::TInfinity<TestType>, static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0),
		static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0),
		static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0),
		static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0));
	REQUIRE(!inf.IsValid());
}
