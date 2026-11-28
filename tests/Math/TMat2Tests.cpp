#include <tuple>

#include <catch2/catch_all.hpp>

#include "GCore/Math/TMat2.hpp"

using namespace Gadget;
using Catch::Approx;

using FloatTypes = std::tuple<float, double, long double, Gadget::Math::GFloat>;

TEMPLATE_LIST_TEST_CASE("TMat2::TMat2", "[tmat2_constructor]", FloatTypes)
{
	const TMat2<TestType> defaultConstructed;
	const auto identity = TMat2<TestType>::Identity();

	for (size_t i = 0; i < TMat2<TestType>::Size(); ++i)
	{
		REQUIRE(defaultConstructed[i] == identity[i]);
	}
}

TEMPLATE_LIST_TEST_CASE("TMat2::TMat2(T...)", "[tmat2_constructor_t]", FloatTypes)
{
	const auto mat2 = TMat2<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0));
	for (size_t i = 0; i < TMat2<TestType>::Size(); ++i)
	{
		REQUIRE(mat2[i] == static_cast<TestType>(i));
	}
}

TEMPLATE_LIST_TEST_CASE("TMat2::operator[]", "[tmat2_operator_array]", FloatTypes)
{
	auto mat = TMat2<TestType>::Identity();
	mat[0] = static_cast<TestType>(0.0);
	mat[1] = static_cast<TestType>(1.0);
	mat[2] = static_cast<TestType>(2.0);
	mat[3] = static_cast<TestType>(3.0);

	for (size_t i = 0; i < TMat2<TestType>::Size(); ++i)
	{
		REQUIRE(mat[i] == static_cast<TestType>(i));
	}

	REQUIRE_THROWS(mat[static_cast<size_t>(-1)]);
	REQUIRE_THROWS(mat[TMat2<TestType>::Size()]);
}

TEMPLATE_LIST_TEST_CASE("TMat2::operator*(TMat2)", "[tmat2_operator_*_tmat2]", FloatTypes)
{
	const auto identity = TMat2<TestType>::Identity();
	const auto zero = TMat2<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0));
	const auto testMat1 = TMat2<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0));
	const auto testMat2 = TMat2<TestType>(static_cast<TestType>(5.0), static_cast<TestType>(6.0), static_cast<TestType>(7.0), static_cast<TestType>(8.0));

	const auto resultA = identity * testMat1;
	for (size_t i = 0; i < TMat2<TestType>::Size(); ++i)
	{
		REQUIRE(resultA[i] == testMat1[i]);
	}

	const auto resultB = testMat1 * identity;
	for (size_t i = 0; i < TMat2<TestType>::Size(); ++i)
	{
		REQUIRE(resultB[i] == testMat1[i]);
	}

	const auto resultC = zero * testMat1;
	for (size_t i = 0; i < TMat2<TestType>::Size(); ++i)
	{
		REQUIRE(resultC[i] == zero[i]);
	}

	const auto resultD = testMat1 * testMat2;
	REQUIRE(resultD[0] == static_cast<TestType>(23.0));
	REQUIRE(resultD[1] == static_cast<TestType>(34.0));
	REQUIRE(resultD[2] == static_cast<TestType>(31.0));
	REQUIRE(resultD[3] == static_cast<TestType>(46.0));
}

TEMPLATE_LIST_TEST_CASE("TMat2::operator*=(TMat2)", "[tmat2_operator_*=_tmat2]", FloatTypes)
{
	const auto identity = TMat2<TestType>::Identity();
	const auto zero = TMat2<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0));
	const auto testMat1 = TMat2<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0));
	const auto testMat2 = TMat2<TestType>(static_cast<TestType>(5.0), static_cast<TestType>(6.0), static_cast<TestType>(7.0), static_cast<TestType>(8.0));

	const auto truthA = identity * testMat1;
	auto resultA = identity;
	resultA *= testMat1;
	for (size_t i = 0; i < TMat2<TestType>::Size(); ++i)
	{
		REQUIRE(resultA[i] == truthA[i]);
	}

	const auto truthB = testMat1 * identity;
	auto resultB = testMat1;
	resultB *= identity;
	for (size_t i = 0; i < TMat2<TestType>::Size(); ++i)
	{
		REQUIRE(resultB[i] == truthB[i]);
	}

	const auto truthC = zero * testMat1;
	auto resultC = zero;
	resultC *= testMat1;
	for (size_t i = 0; i < TMat2<TestType>::Size(); ++i)
	{
		REQUIRE(resultC[i] == truthC[i]);
	}

	const auto truthD = testMat1 * testMat2;
	auto resultD = testMat1;
	resultD *= testMat2;
	for (size_t i = 0; i < TMat2<TestType>::Size(); ++i)
	{
		REQUIRE(resultD[i] == truthD[i]);
	}
}

TEMPLATE_LIST_TEST_CASE("TMat2::Identity", "[tmat2_identity]", FloatTypes)
{
	const auto identity = TMat2<TestType>::Identity();
	REQUIRE(identity[0] == static_cast<TestType>(1.0));
	REQUIRE(identity[1] == static_cast<TestType>(0.0));

	REQUIRE(identity[2] == static_cast<TestType>(0.0));
	REQUIRE(identity[3] == static_cast<TestType>(1.0));
}

TEMPLATE_LIST_TEST_CASE("TMat2::Transpose", "[tmat2_transpose]", FloatTypes)
{
	const auto identity = TMat2<TestType>::Identity();
	const auto transposeIdentity = identity.Transpose();
	REQUIRE(transposeIdentity[0] == identity[0]);
	REQUIRE(transposeIdentity[1] == identity[1]);
	REQUIRE(transposeIdentity[2] == identity[2]);
	REQUIRE(transposeIdentity[3] == identity[3]);

	const auto mat = TMat2<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0));
	const auto trMat = mat.Transpose();
	REQUIRE(trMat[0] == mat[0]);
	REQUIRE(trMat[1] == mat[2]);
	REQUIRE(trMat[2] == mat[1]);
	REQUIRE(trMat[3] == mat[3]);
}

TEMPLATE_LIST_TEST_CASE("TMat2::Determinant", "[tmat2_determinant]", FloatTypes)
{
	const auto identity = TMat2<TestType>::Identity();
	REQUIRE(identity.Determinant() == Approx(1.0));

	auto m = TMat2<TestType>(static_cast<TestType>(4.0), static_cast<TestType>(3.0), static_cast<TestType>(6.0), static_cast<TestType>(3.0));
	REQUIRE(m.Determinant() == Approx(-6.0));

	m = TMat2<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0));
	REQUIRE(m.Determinant() == static_cast<TestType>(0.0));

	m = TMat2<TestType>(static_cast<TestType>(-2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0), static_cast<TestType>(5.0));
	REQUIRE(m.Determinant() == Approx(-22.0));
}

TEMPLATE_LIST_TEST_CASE("TMat2::Inverse", "[tmat2_inverse]", FloatTypes)
{
	const auto identity = TMat2<TestType>::Identity();
	const auto invId = identity.Inverse();
	for (size_t i = 0; i < TMat2<TestType>::Size(); ++i)
	{
		REQUIRE(invId[i] == identity[i]);
	}

	auto m = TMat2<TestType>(static_cast<TestType>(4.0), static_cast<TestType>(7.0), static_cast<TestType>(2.0), static_cast<TestType>(6.0)).Inverse();
	REQUIRE(m[0] == Approx(0.6));
	REQUIRE(m[1] == Approx(-0.7));
	REQUIRE(m[2] == Approx(-0.2));
	REQUIRE(m[3] == Approx(0.4));

	// TODO - Matrix * Inverse == Identity

	m = TMat2<TestType>(static_cast<TestType>(2.0), static_cast<TestType>(4.0), static_cast<TestType>(1.0), static_cast<TestType>(2.0)).Inverse();
	REQUIRE(m[0] == static_cast<TestType>(0.0));
	REQUIRE(m[1] == static_cast<TestType>(0.0));
	REQUIRE(m[2] == static_cast<TestType>(0.0));
	REQUIRE(m[3] == static_cast<TestType>(0.0));
}

TEMPLATE_LIST_TEST_CASE("TMat2::IsValid", "[tmat2_is_valid]", FloatTypes)
{
	const auto identity = TMat2<TestType>::Identity();
	REQUIRE(identity.IsValid());

	const auto inf = TMat2<TestType>(Math::TInfinity<TestType>, static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0));
	REQUIRE(!inf.IsValid());
}
