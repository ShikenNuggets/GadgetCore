#include <tuple>

#include <catch2/catch_all.hpp>

#include "GCore/Math/TMat3.hpp"

using namespace Gadget;
using Catch::Approx;

using FloatTypes = std::tuple<float, double, long double, Gadget::Math::GFloat>;

TEMPLATE_LIST_TEST_CASE("TMat3::TMat3", "[tmat3_constructor]", FloatTypes)
{
	const TMat3<TestType> defaultConstructed;
	const auto identity = TMat3<TestType>::Identity();

	for (size_t i = 0; i < 3 * 3; ++i)
	{
		REQUIRE(defaultConstructed[i] == identity[i]);
	}
}

TEMPLATE_LIST_TEST_CASE("TMat3::TMat3(T...)", "[tmat3_constructor_t]", FloatTypes)
{
	const auto mat3 = TMat3<TestType>(
		static_cast<TestType>(0.0), static_cast<TestType>(1.0), static_cast<TestType>(2.0),
		static_cast<TestType>(3.0), static_cast<TestType>(4.0), static_cast<TestType>(5.0),
		static_cast<TestType>(6.0), static_cast<TestType>(7.0), static_cast<TestType>(8.0));
	for (size_t i = 0; i < 3 * 3; ++i)
	{
		REQUIRE(mat3[i] == static_cast<TestType>(i));
	}
}

TEMPLATE_LIST_TEST_CASE("TMat3::operator[]", "[tmat3_operator_array]", FloatTypes)
{
	auto mat = TMat3<TestType>::Identity();
	mat[0] = static_cast<TestType>(0.0);
	mat[1] = static_cast<TestType>(1.0);
	mat[2] = static_cast<TestType>(2.0);
	mat[3] = static_cast<TestType>(3.0);
	mat[4] = static_cast<TestType>(4.0);
	mat[5] = static_cast<TestType>(5.0);
	mat[6] = static_cast<TestType>(6.0);
	mat[7] = static_cast<TestType>(7.0);
	mat[8] = static_cast<TestType>(8.0);

	for (size_t i = 0; i < TMat3<TestType>::Size(); ++i)
	{
		REQUIRE(mat[i] == static_cast<TestType>(i));
	}

	REQUIRE_THROWS(mat[static_cast<size_t>(-1)]);
	REQUIRE_THROWS(mat[TMat3<TestType>::Size()]);
}

TEMPLATE_LIST_TEST_CASE("TMat3::operator*(TMat3)", "[tmat3_operator_*_tmat3]", FloatTypes)
{
	const auto identity = TMat3<TestType>::Identity();
	const auto zero = TMat3<TestType>(
		static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0),
		static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0),
		static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0));
	const auto testMat1 = TMat3<TestType>(
		static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0),
		static_cast<TestType>(4.0), static_cast<TestType>(5.0), static_cast<TestType>(6.0),
		static_cast<TestType>(7.0), static_cast<TestType>(8.0), static_cast<TestType>(9.0));
	const auto testMat2 = TMat3<TestType>(
		static_cast<TestType>(9.0), static_cast<TestType>(8.0), static_cast<TestType>(7.0),
		static_cast<TestType>(6.0), static_cast<TestType>(5.0), static_cast<TestType>(4.0),
		static_cast<TestType>(3.0), static_cast<TestType>(2.0), static_cast<TestType>(1.0));

	const auto resultA = identity * testMat1;
	for (size_t i = 0; i < TMat3<TestType>::Size(); ++i)
	{
		REQUIRE(resultA[i] == testMat1[i]);
	}

	const auto resultB = testMat1 * identity;
	for (size_t i = 0; i < TMat3<TestType>::Size(); ++i)
	{
		REQUIRE(resultB[i] == testMat1[i]);
	}

	const auto resultC = zero * testMat1;
	for (size_t i = 0; i < TMat3<TestType>::Size(); ++i)
	{
		REQUIRE(resultC[i] == zero[i]);
	}

	const auto resultD = testMat1 * testMat2;
	REQUIRE(resultD[0] == static_cast<TestType>(90.0));
	REQUIRE(resultD[1] == static_cast<TestType>(114.0));
	REQUIRE(resultD[2] == static_cast<TestType>(138.0));

	REQUIRE(resultD[3] == static_cast<TestType>(54.0));
	REQUIRE(resultD[4] == static_cast<TestType>(69.0));
	REQUIRE(resultD[5] == static_cast<TestType>(84.0));

	REQUIRE(resultD[6] == static_cast<TestType>(18.0));
	REQUIRE(resultD[7] == static_cast<TestType>(24.0));
	REQUIRE(resultD[8] == static_cast<TestType>(30.0));
}

TEMPLATE_LIST_TEST_CASE("TMat3::operator*=(TMat3)", "[tmat3_operator_*=_tmat3]", FloatTypes)
{
	const auto identity = TMat3<TestType>::Identity();
	const auto zero = TMat3<TestType>(
		static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0),
		static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0),
		static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0));
	const auto testMat1 = TMat3<TestType>(
		static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0),
		static_cast<TestType>(4.0), static_cast<TestType>(5.0), static_cast<TestType>(6.0),
		static_cast<TestType>(7.0), static_cast<TestType>(8.0), static_cast<TestType>(9.0));
	const auto testMat2 = TMat3<TestType>(
		static_cast<TestType>(9.0), static_cast<TestType>(8.0), static_cast<TestType>(7.0),
		static_cast<TestType>(6.0), static_cast<TestType>(5.0), static_cast<TestType>(4.0),
		static_cast<TestType>(3.0), static_cast<TestType>(2.0), static_cast<TestType>(1.0));

	const auto truthA = identity * testMat1;
	auto resultA = identity;
	resultA *= testMat1;
	for (size_t i = 0; i < TMat3<TestType>::Size(); ++i)
	{
		REQUIRE(resultA[i] == truthA[i]);
	}

	const auto truthB = testMat1 * identity;
	auto resultB = testMat1;
	resultB *= identity;
	for (size_t i = 0; i < TMat3<TestType>::Size(); ++i)
	{
		REQUIRE(resultB[i] == truthB[i]);
	}

	const auto truthC = zero * testMat1;
	auto resultC = zero;
	resultC *= testMat1;
	for (size_t i = 0; i < TMat3<TestType>::Size(); ++i)
	{
		REQUIRE(resultC[i] == truthC[i]);
	}

	const auto truthD = testMat1 * testMat2;
	auto resultD = testMat1;
	resultD *= testMat2;
	for (size_t i = 0; i < TMat3<TestType>::Size(); ++i)
	{
		REQUIRE(resultD[i] == truthD[i]);
	}
}

TEMPLATE_LIST_TEST_CASE("TMat3::Identity", "[tmat3_identity]", FloatTypes)
{
	const auto identity = TMat3<TestType>::Identity();
	REQUIRE(identity[0] == static_cast<TestType>(1.0));
	REQUIRE(identity[1] == static_cast<TestType>(0.0));
	REQUIRE(identity[2] == static_cast<TestType>(0.0));

	REQUIRE(identity[3] == static_cast<TestType>(0.0));
	REQUIRE(identity[4] == static_cast<TestType>(1.0));
	REQUIRE(identity[5] == static_cast<TestType>(0.0));

	REQUIRE(identity[6] == static_cast<TestType>(0.0));
	REQUIRE(identity[7] == static_cast<TestType>(0.0));
	REQUIRE(identity[8] == static_cast<TestType>(1.0));
}

TEMPLATE_LIST_TEST_CASE("TMat3::Transpose", "[tmat3_transpose]", FloatTypes)
{
	const auto identity = TMat3<TestType>::Identity();
	const auto transposeIdentity = identity.Transpose();
	REQUIRE(transposeIdentity[0] == identity[0]);
	REQUIRE(transposeIdentity[1] == identity[1]);
	REQUIRE(transposeIdentity[2] == identity[2]);
	REQUIRE(transposeIdentity[3] == identity[3]);

	const auto mat = TMat3<TestType>(
		static_cast<TestType>(0.0), static_cast<TestType>(1.0), static_cast<TestType>(2.0),
		static_cast<TestType>(3.0), static_cast<TestType>(4.0), static_cast<TestType>(5.0),
		static_cast<TestType>(6.0), static_cast<TestType>(7.0), static_cast<TestType>(8.0));
	const auto trMat = mat.Transpose();
	REQUIRE(trMat[0] == mat[0]);
	REQUIRE(trMat[1] == mat[3]);
	REQUIRE(trMat[2] == mat[6]);
	REQUIRE(trMat[3] == mat[1]);
	REQUIRE(trMat[4] == mat[4]);
	REQUIRE(trMat[5] == mat[7]);
	REQUIRE(trMat[6] == mat[2]);
	REQUIRE(trMat[7] == mat[5]);
	REQUIRE(trMat[8] == mat[8]);
}

TEMPLATE_LIST_TEST_CASE("TMat3::Determinant", "[tmat3_determinant]", FloatTypes)
{
	const auto identity = TMat3<TestType>::Identity();
	REQUIRE(identity.Determinant() == Approx(1.0));

	auto m = TMat3<TestType>(
		static_cast<TestType>(1.0), static_cast<TestType>(0.0), static_cast<TestType>(5.0),
		static_cast<TestType>(2.0), static_cast<TestType>(1.0), static_cast<TestType>(6.0),
		static_cast<TestType>(3.0), static_cast<TestType>(4.0), static_cast<TestType>(0.0));
	REQUIRE(m.Determinant() == Approx(1.0));

	m = TMat3<TestType>(
		static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0),
		static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0),
		static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0));
	REQUIRE(m.Determinant() == static_cast<TestType>(0.0));

	m = TMat3<TestType>(
		static_cast<TestType>(-2.0), static_cast<TestType>(3.0), static_cast<TestType>(1.0),
		static_cast<TestType>(4.0), static_cast<TestType>(-5.0), static_cast<TestType>(2.0),
		static_cast<TestType>(0.0), static_cast<TestType>(1.0), static_cast<TestType>(-1.0));
	REQUIRE(m.Determinant() == Approx(10.0));
}

TEMPLATE_LIST_TEST_CASE("TMat3::Inverse", "[tmat3_inverse]", FloatTypes)
{
	const auto identity = TMat3<TestType>::Identity();
	const auto invId = identity.Inverse();
	for (size_t i = 0; i < TMat3<TestType>::Size(); ++i)
	{
		REQUIRE(invId[i] == identity[i]);
	}

	auto m = TMat3<TestType>(
		static_cast<TestType>(1.0), static_cast<TestType>(0.0), static_cast<TestType>(5.0),
		static_cast<TestType>(2.0), static_cast<TestType>(1.0), static_cast<TestType>(6.0),
		static_cast<TestType>(3.0), static_cast<TestType>(4.0), static_cast<TestType>(0.0)).Inverse();
	REQUIRE(m[0] == Approx(-24.0));
	REQUIRE(m[1] == Approx(20.0));
	REQUIRE(m[2] == Approx(-5.0));
	REQUIRE(m[3] == Approx(18.0));
	REQUIRE(m[4] == Approx(-15.0));
	REQUIRE(m[5] == Approx(4.0));
	REQUIRE(m[6] == Approx(5.0));
	REQUIRE(m[7] == Approx(-4.0));
	REQUIRE(m[8] == Approx(1.0));

	// TODO - Matrix * Inverse == Identity

	m = TMat3<TestType>(
		static_cast<TestType>(2.0), static_cast<TestType>(1.0), static_cast<TestType>(0.0),
		static_cast<TestType>(4.0), static_cast<TestType>(2.0), static_cast<TestType>(0.0),
		static_cast<TestType>(1.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0)).Inverse();
	for (size_t i = 0; i < TMat3<TestType>::Size(); ++i)
	{
		REQUIRE(m[i] == static_cast<TestType>(0.0));
	}
}

TEMPLATE_LIST_TEST_CASE("TMat3::IsValid", "[tmat3_is_valid]", FloatTypes)
{
	const auto identity = TMat3<TestType>::Identity();
	REQUIRE(identity.IsValid());

	const auto inf = TMat3<TestType>(
		Math::TInfinity<TestType>, static_cast<TestType>(0.0), static_cast<TestType>(0.0),
		static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0),
		static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0));
	REQUIRE(!inf.IsValid());
}
