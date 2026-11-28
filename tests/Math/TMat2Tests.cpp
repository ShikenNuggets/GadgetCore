#include <catch2/catch_all.hpp>

#include "GCore/Math/TMat2.hpp"

using namespace Gadget;
using Catch::Approx;

TEST_CASE("TMat2::TMat2", "[tmat2_constructor]")
{
	const TMat2<double> defaultConstructed;
	const auto identity = TMat2<double>::Identity();

	for (size_t i = 0; i < TMat2<double>::Size(); ++i)
	{
		REQUIRE(defaultConstructed[i] == identity[i]);
	}
}

TEST_CASE("TMat2::TMat2(T...)", "[tmat2_constructor_t]")
{
	const auto doubleMat2 = TMat2<double>(0.0, 1.0, 2.0, 3.0);
	for (size_t i = 0; i < TMat2<double>::Size(); ++i)
	{
		REQUIRE(doubleMat2[i] == static_cast<double>(i));
	}
}

TEST_CASE("TMat2::operator[]", "[tmat2_operator_array]")
{
	auto mat = TMat2<double>::Identity();
	mat[0] = 0.0;
	mat[1] = 1.0;
	mat[2] = 2.0;
	mat[3] = 3.0;

	for (size_t i = 0; i < TMat2<double>::Size(); ++i)
	{
		REQUIRE(mat[i] == static_cast<double>(i));
	}

	REQUIRE_THROWS(mat[-1]);
	REQUIRE_THROWS(mat[TMat2<double>::Size()]);
}

TEST_CASE("TMat2::operator*(TMat2)", "[tmat2_operator_*_tmat2]")
{
	const auto identity = TMat2<double>::Identity();
	const auto zero = TMat2<double>(0.0, 0.0, 0.0, 0.0);
	const auto testMat1 = TMat2<double>(1.0, 2.0, 3.0, 4.0);
	const auto testMat2 = TMat2<double>(5.0, 6.0, 7.0, 8.0);
	
	const auto resultA = identity * testMat1;
	for (size_t i = 0; i < TMat2<double>::Size(); ++i)
	{
		REQUIRE(resultA[i] == testMat1[i]);
	}

	const auto resultB = testMat1 * identity;
	for (size_t i = 0; i < TMat2<double>::Size(); ++i)
	{
		REQUIRE(resultB[i] == testMat1[i]);
	}

	const auto resultC = zero * testMat1;
	for (size_t i = 0; i < TMat2<double>::Size(); ++i)
	{
		REQUIRE(resultC[i] == zero[i]);
	}

	const auto resultD = testMat1 * testMat2;
	REQUIRE(resultD[0] == 23.0);
	REQUIRE(resultD[1] == 34.0);
	REQUIRE(resultD[2] == 31.0);
	REQUIRE(resultD[3] == 46.0);
}

TEST_CASE("TMat2::operator*=(TMat2)", "[tmat2_operator_*=_tmat2]")
{
	const auto identity = TMat2<double>::Identity();
	const auto zero = TMat2<double>(0.0, 0.0, 0.0, 0.0);
	const auto testMat1 = TMat2<double>(1.0, 2.0, 3.0, 4.0);
	const auto testMat2 = TMat2<double>(5.0, 6.0, 7.0, 8.0);
	
	const auto truthA = identity * testMat1;
	auto resultA = identity;
	resultA *= testMat1;
	for (size_t i = 0; i < TMat2<double>::Size(); ++i)
	{
		REQUIRE(resultA[i] == truthA[i]);
	}

	const auto truthB = testMat1 * identity;
	auto resultB = testMat1;
	resultB *= identity;
	for (size_t i = 0; i < TMat2<double>::Size(); ++i)
	{
		REQUIRE(resultB[i] == truthB[i]);
	}

	const auto truthC = zero * testMat1;
	auto resultC = zero;
	resultC *= testMat1;
	for (size_t i = 0; i < TMat2<double>::Size(); ++i)
	{
		REQUIRE(resultC[i] == truthC[i]);
	}

	const auto truthD = testMat1 * testMat2;
	auto resultD = testMat1;
	resultD *= testMat2;
	for (size_t i = 0; i < TMat2<double>::Size(); ++i)
	{
		REQUIRE(resultD[i] == truthD[i]);
	}
}

TEST_CASE("TMat2::Identity", "[tmat2_identity]")
{
	const auto identity = TMat2<double>::Identity();
	REQUIRE(identity[0] == 1.0);
	REQUIRE(identity[1] == 0.0);

	REQUIRE(identity[2] == 0.0);
	REQUIRE(identity[3] == 1.0);
}

TEST_CASE("TMat2::Transpose", "[tmat2_transpose]")
{
	const auto identity = TMat2<double>::Identity();
	const auto transposeIdentity = identity.Transpose();
	REQUIRE(transposeIdentity[0] == identity[0]);
	REQUIRE(transposeIdentity[1] == identity[1]);
	REQUIRE(transposeIdentity[2] == identity[2]);
	REQUIRE(transposeIdentity[3] == identity[3]);

	const auto mat = TMat2<double>(0.0, 1.0, 2.0, 3.0);
	const auto trMat = mat.Transpose();
	REQUIRE(trMat[0] == mat[0]);
	REQUIRE(trMat[1] == mat[2]);
	REQUIRE(trMat[2] == mat[1]);
	REQUIRE(trMat[3] == mat[3]);
}

TEST_CASE("TMat2::Determinant", "[tmat2_determinant]")
{
	const auto identity = TMat2<double>::Identity();
	REQUIRE(identity.Determinant() == Approx(1.0));

	auto m = TMat2<double>(4.0, 3.0, 6.0, 3.0);
	REQUIRE(m.Determinant() == Approx(-6.0));

	m = TMat2<double>(0.0, 0.0, 0.0, 0.0);
	REQUIRE(m.Determinant() == 0.0);

	m = TMat2<double>(-2.0, 3.0, 4.0, 5.0);
	REQUIRE(m.Determinant() == Approx(-22.0));
}

TEST_CASE("TMat2::Inverse", "[tmat2_inverse]")
{
	const auto identity = TMat2<double>::Identity();
	const auto invId = identity.Inverse();
	for (size_t i = 0; i < TMat2<double>::Size(); ++i)
	{
		REQUIRE(invId[i] == identity[i]);
	}

	auto m = TMat2<double>(4.0, 7.0, 2.0, 6.0).Inverse();
	REQUIRE(m[0] == Approx(0.6));
	REQUIRE(m[1] == Approx(-0.7));
	REQUIRE(m[2] == Approx(-0.2));
	REQUIRE(m[3] == Approx(0.4));

	// TODO - Matrix * Inverse == Identity

	m = TMat2<double>(2.0, 4.0, 1.0, 2.0).Inverse();
	REQUIRE(m[0] == 0.0);
	REQUIRE(m[1] == 0.0);
	REQUIRE(m[2] == 0.0);
	REQUIRE(m[3] == 0.0);

	const auto floatTest = TMat2<float>(4.0f, 7.0f, 2.0f, 6.0f).Inverse();
	REQUIRE(floatTest[0] == Approx(0.6f));
	REQUIRE(floatTest[1] == Approx(-0.7f));
	REQUIRE(floatTest[2] == Approx(-0.2f));
	REQUIRE(floatTest[3] == Approx(0.4f));
}

TEST_CASE("TMat2::IsValid", "[tmat2_is_valid]")
{
	const auto identity = TMat2<double>::Identity();
	REQUIRE(identity.IsValid());

	const auto inf = TMat2<double>(Math::TInfinity<double>, 0.0, 0.0, 0.0);
	REQUIRE(!inf.IsValid());
}
