#include <tuple>
#include <vector>

#include <catch2/catch_all.hpp>

#include "GCore/Math/Math.hpp"

using namespace Gadget;
using Catch::Approx;

using FloatTypes = std::tuple<float, double, long double, Gadget::Math::GFloat>;

TEMPLATE_LIST_TEST_CASE("Math::ToEuler(Quaternion)", "[math_to_euler_quaternion]", FloatTypes)
{
	const auto quarterPi = Math::TPi<TestType> / static_cast<TestType>(4.0);

	auto q = TQuat<TestType>::Identity();
	auto e = Math::ToEuler(q);
	REQUIRE(e.x == static_cast<TestType>(0.0));
	REQUIRE(e.y == static_cast<TestType>(0.0));
	REQUIRE(e.z == static_cast<TestType>(0.0));

	q = TQuat<TestType>(Math::CosR(quarterPi), static_cast<TestType>(0.0), Math::SinR(quarterPi), static_cast<TestType>(0.0));
	e = Math::ToEuler(q);
	REQUIRE(e.x == Approx(0.0).margin(1e-4));
	REQUIRE(e.y == Approx(90.0));
	REQUIRE(e.z == Approx(0.0).margin(1e-4));

	q = TQuat<TestType>(Math::CosR(quarterPi), Math::SinR(quarterPi), static_cast<TestType>(0.0), static_cast<TestType>(0.0));
	e = Math::ToEuler(q);
	REQUIRE(e.x == Approx(90.0));
	REQUIRE(e.y == Approx(0.0).margin(1e-4));
	REQUIRE(e.z == Approx(0.0).margin(1e-4));

	q = TQuat<TestType>(Math::CosR(quarterPi), static_cast<TestType>(0.0), static_cast<TestType>(0.0), Math::SinR(quarterPi));
	e = Math::ToEuler(q);
	REQUIRE(e.x == Approx(0.0).margin(1e-4));
	REQUIRE(e.y == Approx(0.0).margin(1e-4));
	REQUIRE(e.z == Approx(90.0));
}

TEMPLATE_LIST_TEST_CASE("Math::ToQuaternion(Euler)", "[math_to_quaternion_euler]", FloatTypes)
{
	const auto quarterPi = Math::TPi<TestType> / static_cast<TestType>(4.0);

	auto e = TEuler<TestType>();
	auto q = Math::ToQuaternion(e);
	REQUIRE(q.Magnitude() == Approx(1.0));
	REQUIRE(q.w == Approx(1.0));
	REQUIRE(q.x == Approx(0.0));
	REQUIRE(q.y == Approx(0.0));
	REQUIRE(q.z == Approx(0.0));

	e = TEuler<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(90.0), static_cast<TestType>(0.0));
	q = Math::ToQuaternion(e);
	REQUIRE(q.Magnitude() == Approx(1.0));
	REQUIRE(q.w == Approx(Math::CosR(quarterPi)));
	REQUIRE(q.x == Approx(0.0));
	REQUIRE(q.y == Approx(Math::SinR(quarterPi)));
	REQUIRE(q.z == Approx(0.0));

	e = TEuler<TestType>(static_cast<TestType>(90.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0));
	q = Math::ToQuaternion(e);
	REQUIRE(q.Magnitude() == Approx(1.0));
	REQUIRE(q.w == Approx(Math::CosR(quarterPi)));
	REQUIRE(q.x == Approx(Math::SinR(quarterPi)));
	REQUIRE(q.y == Approx(0.0));
	REQUIRE(q.z == Approx(0.0));

	e = TEuler<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(90.0));
	q = Math::ToQuaternion(e);
	REQUIRE(q.Magnitude() == Approx(1.0));
	REQUIRE(q.w == Approx(Math::CosR(quarterPi)));
	REQUIRE(q.x == Approx(0.0));
	REQUIRE(q.y == Approx(0.0));
	REQUIRE(q.z == Approx(Math::SinR(quarterPi)));

	e = TEuler<TestType>(static_cast<TestType>(45.0), static_cast<TestType>(45.0), static_cast<TestType>(45.0));
	q = Math::ToQuaternion(e);
	REQUIRE(q.Magnitude() == Approx(1.0));
}

TEMPLATE_LIST_TEST_CASE("Math::ToMatrix3(TMat4)", "[math_to_matrix3_tmat4]", FloatTypes)
{
	const auto mat4 = TMat4<TestType>(
		static_cast<TestType>(0.0), static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0),
		static_cast<TestType>(4.0), static_cast<TestType>(5.0), static_cast<TestType>(6.0), static_cast<TestType>(7.0),
		static_cast<TestType>(8.0), static_cast<TestType>(9.0), static_cast<TestType>(10.0), static_cast<TestType>(11.0),
		static_cast<TestType>(12.0), static_cast<TestType>(13.0), static_cast<TestType>(14.0), static_cast<TestType>(15.0));
	const auto mat3 = Math::ToMatrix3(mat4);
	REQUIRE(mat3[0] == mat4[0]);
	REQUIRE(mat3[1] == mat4[1]);
	REQUIRE(mat3[2] == mat4[2]);
	REQUIRE(mat3[3] == mat4[4]);
	REQUIRE(mat3[4] == mat4[5]);
	REQUIRE(mat3[5] == mat4[6]);
	REQUIRE(mat3[6] == mat4[8]);
	REQUIRE(mat3[7] == mat4[9]);
	REQUIRE(mat3[8] == mat4[10]);
}

TEMPLATE_LIST_TEST_CASE("Math::ToMatrix4(TMat3)", "[math_to_matrix4_tmat3]", FloatTypes)
{
	const auto mat3 = TMat3<TestType>(
		static_cast<TestType>(0.0), static_cast<TestType>(1.0), static_cast<TestType>(2.0),
		static_cast<TestType>(3.0), static_cast<TestType>(4.0), static_cast<TestType>(5.0),
		static_cast<TestType>(6.0), static_cast<TestType>(7.0), static_cast<TestType>(8.0));
	const auto mat4 = Math::ToMatrix4(mat3);
	REQUIRE(mat4[0] == mat3[0]);
	REQUIRE(mat4[1] == mat3[1]);
	REQUIRE(mat4[2] == mat3[2]);
	REQUIRE(mat4[3] == static_cast<TestType>(0.0));
	REQUIRE(mat4[4] == mat3[3]);
	REQUIRE(mat4[5] == mat3[4]);
	REQUIRE(mat4[6] == mat3[5]);
	REQUIRE(mat4[7] == static_cast<TestType>(0.0));
	REQUIRE(mat4[8] == mat3[6]);
	REQUIRE(mat4[9] == mat3[7]);
	REQUIRE(mat4[10] == mat3[8]);
	REQUIRE(mat4[11] == static_cast<TestType>(0.0));
	REQUIRE(mat4[12] == static_cast<TestType>(0.0));
	REQUIRE(mat4[13] == static_cast<TestType>(0.0));
	REQUIRE(mat4[14] == static_cast<TestType>(0.0));
	REQUIRE(mat4[15] == static_cast<TestType>(1.0));
}

TEMPLATE_LIST_TEST_CASE("Math::ToMatrix4(TQuat)", "[math_to_matrix4_quat]", FloatTypes)
{
	const auto quarterPi = Math::TPi<TestType> / static_cast<TestType>(4.0);
	const auto thirdPi = Math::TPi<TestType> / static_cast<TestType>(3.0);

	const auto qIdentity = TQuat<TestType>::Identity();
	const auto mIdentity = TMat4<TestType>::Identity();
	auto m = Math::ToMatrix4(qIdentity);
	for (size_t i = 0; i < TMat4<TestType>::Size(); ++i)
	{
		REQUIRE(m[i] == mIdentity[i]);
	}

	const auto q90X = TQuat<TestType>(Math::CosR(quarterPi), Math::SinR(quarterPi), static_cast<TestType>(0.0), static_cast<TestType>(0.0));
	const auto m90X = Math::Rotate<TestType>(static_cast<TestType>(90.0), TVec3<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0)));
	m = Math::ToMatrix4(q90X);
	for (size_t i = 0; i < TMat4<TestType>::Size(); ++i)
	{
		REQUIRE(m[i] == Approx(m90X[i]).margin(1e-6));
	}

	const auto q90Y = TQuat<TestType>(Math::CosR(quarterPi), static_cast<TestType>(0.0), Math::SinR(quarterPi), static_cast<TestType>(0.0));
	const auto m90Y = Math::Rotate<TestType>(static_cast<TestType>(90.0), TVec3<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(1.0), static_cast<TestType>(0.0)));
	m = Math::ToMatrix4(q90Y);
	for (size_t i = 0; i < TMat4<TestType>::Size(); ++i)
	{
		REQUIRE(m[i] == Approx(m90Y[i]).margin(1e-6));
	}

	const auto q90Z = TQuat<TestType>(Math::CosR(quarterPi), static_cast<TestType>(0.0), static_cast<TestType>(0.0), Math::SinR(quarterPi));
	const auto m90Z = Math::Rotate<TestType>(static_cast<TestType>(90.0), TVec3<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(1.0)));
	m = Math::ToMatrix4(q90Z);
	for (size_t i = 0; i < TMat4<TestType>::Size(); ++i)
	{
		REQUIRE(m[i] == Approx(m90Z[i]).margin(1e-6));
	}

	const auto qNormal = TQuat<TestType>(Math::CosR(thirdPi), Math::SinR(thirdPi), static_cast<TestType>(0.0), static_cast<TestType>(0.0)).Normal();
	const auto qScaled = qNormal * static_cast<TestType>(3.0);
	const auto mNormal = Math::ToMatrix4(qNormal);
	const auto mScaled = Math::ToMatrix4(qScaled);
	for (size_t i = 0; i < TMat4<TestType>::Size(); ++i)
	{
		CHECK(mNormal[i] == Approx(mScaled[i]));
	}
}

TEMPLATE_LIST_TEST_CASE("Math::ToMatrix4(TEuler)", "[math_to_matrix4_euler]", FloatTypes)
{
	const auto eulerIdentity = TEuler<TestType>();
	const auto mIdentity = TMat4<TestType>::Identity();
	auto m = Math::ToMatrix4(eulerIdentity);
	for (size_t i = 0; i < TMat4<TestType>::Size(); ++i)
	{
		REQUIRE(m[i] == mIdentity[i]);
	}

	const auto e90X = TEuler<TestType>(static_cast<TestType>(90.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0));
	const auto m90X = Math::Rotate<TestType>(static_cast<TestType>(90.0), TVec3<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0)));
	m = Math::ToMatrix4(e90X);
	for (size_t i = 0; i < TMat4<TestType>::Size(); ++i)
	{
		REQUIRE(m[i] == Approx(m90X[i]).margin(1e-6));
	}

	const auto e90Y = TEuler<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(90.0), static_cast<TestType>(0.0));
	const auto m90Y = Math::Rotate<TestType>(static_cast<TestType>(90.0), TVec3<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(1.0), static_cast<TestType>(0.0)));
	m = Math::ToMatrix4(e90Y);
	for (size_t i = 0; i < TMat4<TestType>::Size(); ++i)
	{
		REQUIRE(m[i] == Approx(m90Y[i]).margin(1e-6));
	}

	const auto e90Z = TEuler<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(90.0));
	const auto m90Z = Math::Rotate<TestType>(static_cast<TestType>(90.0), TVec3<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(1.0)));
	m = Math::ToMatrix4(e90Z);
	for (size_t i = 0; i < TMat4<TestType>::Size(); ++i)
	{
		REQUIRE(m[i] == Approx(m90Z[i]).margin(1e-6));
	}
}

TEMPLATE_LIST_TEST_CASE("Math::ToVector4(TVec3)", "[math_to_vector4_tvec3]", FloatTypes)
{
	const auto vec = TVec3<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0));
	auto result = Gadget::Math::ToVector4(vec);
	REQUIRE(result.x == vec.x);
	REQUIRE(result.y == vec.y);
	REQUIRE(result.z == vec.z);
	REQUIRE(result.w == static_cast<TestType>(1.0));

	result = Gadget::Math::ToVector4<TestType>(vec, static_cast<TestType>(4.0));
	REQUIRE(result.x == vec.x);
	REQUIRE(result.y == vec.y);
	REQUIRE(result.z == vec.z);
	REQUIRE(result.w == static_cast<TestType>(4.0));
}

TEMPLATE_LIST_TEST_CASE("Math::Translate", "[math_translate]", FloatTypes)
{
	const auto identity = TMat4<TestType>::Identity();
	const auto m = Math::Translate(TVec3<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0)));
	REQUIRE(m[0] == identity[0]);
	REQUIRE(m[1] == identity[1]);
	REQUIRE(m[2] == identity[2]);
	REQUIRE(m[3] == identity[3]);
	REQUIRE(m[4] == identity[4]);
	REQUIRE(m[5] == identity[5]);
	REQUIRE(m[6] == identity[6]);
	REQUIRE(m[7] == identity[7]);
	REQUIRE(m[8] == identity[8]);
	REQUIRE(m[9] == identity[9]);
	REQUIRE(m[10] == identity[10]);
	REQUIRE(m[11] == identity[11]);
	REQUIRE(m[12] == static_cast<TestType>(1.0));
	REQUIRE(m[13] == static_cast<TestType>(2.0));
	REQUIRE(m[14] == static_cast<TestType>(3.0));
	REQUIRE(m[15] == identity[15]);
}

TEMPLATE_LIST_TEST_CASE("Math::Rotate", "[math_rotate]", FloatTypes)
{
	const auto identity = TMat4<TestType>::Identity();
	const auto noRotate = Math::Rotate<TestType>(static_cast<TestType>(0.0), TVec3<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0)));
	for (size_t i = 0; i < TMat4<TestType>::Size(); ++i)
	{
		REQUIRE(noRotate[i] == identity[i]);
	}

	const auto rotate90X = Math::Rotate<TestType>(static_cast<TestType>(90.0), TVec3<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0)));
	REQUIRE(rotate90X[0] == Approx(identity[0]));
	REQUIRE(rotate90X[1] == identity[1]);
	REQUIRE(rotate90X[2] == identity[2]);
	REQUIRE(rotate90X[3] == identity[3]);
	REQUIRE(rotate90X[4] == identity[4]);
	REQUIRE(rotate90X[5] == Approx(0.0).margin(1e-6));
	REQUIRE(rotate90X[6] == Approx(1.0));
	REQUIRE(rotate90X[7] == identity[7]);
	REQUIRE(rotate90X[8] == identity[8]);
	REQUIRE(rotate90X[9] == Approx(-1.0));
	REQUIRE(rotate90X[10] == Approx(0.0).margin(1e-6));
	REQUIRE(rotate90X[11] == identity[11]);
	REQUIRE(rotate90X[12] == identity[12]);
	REQUIRE(rotate90X[13] == identity[13]);
	REQUIRE(rotate90X[14] == identity[14]);
	REQUIRE(rotate90X[15] == identity[15]);

	const auto rotate90Y = Math::Rotate<TestType>(static_cast<TestType>(90.0), TVec3<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(1.0), static_cast<TestType>(0.0)));
	REQUIRE(rotate90Y[0] == Approx(0.0).margin(1e-6));
	REQUIRE(rotate90Y[1] == identity[1]);
	REQUIRE(rotate90Y[2] == Approx(-1.0));
	REQUIRE(rotate90Y[3] == identity[3]);
	REQUIRE(rotate90Y[4] == identity[4]);
	REQUIRE(rotate90Y[5] == Approx(identity[5]));
	REQUIRE(rotate90Y[6] == Approx(identity[6]));
	REQUIRE(rotate90Y[7] == identity[7]);
	REQUIRE(rotate90Y[8] == Approx(1.0));
	REQUIRE(rotate90Y[9] == Approx(identity[9]));
	REQUIRE(rotate90Y[10] == Approx(0.0).margin(1e-6));
	REQUIRE(rotate90Y[11] == identity[11]);
	REQUIRE(rotate90Y[12] == identity[12]);
	REQUIRE(rotate90Y[13] == identity[13]);
	REQUIRE(rotate90Y[14] == identity[14]);
	REQUIRE(rotate90Y[15] == identity[15]);

	const auto rotate90Z = Math::Rotate<TestType>(static_cast<TestType>(90.0), TVec3<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(1.0)));
	REQUIRE(rotate90Z[0] == Approx(0.0).margin(1e-6));
	REQUIRE(rotate90Z[1] == Approx(1.0));
	REQUIRE(rotate90Z[2] == identity[2]);
	REQUIRE(rotate90Z[3] == identity[3]);
	REQUIRE(rotate90Z[4] == Approx(-1.0));
	REQUIRE(rotate90Z[5] == Approx(0.0).margin(1e-6));
	REQUIRE(rotate90Z[6] == identity[6]);
	REQUIRE(rotate90Z[7] == identity[7]);
	REQUIRE(rotate90Z[8] == identity[8]);
	REQUIRE(rotate90Z[9] == identity[9]);
	REQUIRE(rotate90Z[10] == Approx(identity[10]));
	REQUIRE(rotate90Z[11] == identity[11]);
	REQUIRE(rotate90Z[12] == identity[12]);
	REQUIRE(rotate90Z[13] == identity[13]);
	REQUIRE(rotate90Z[14] == identity[14]);
	REQUIRE(rotate90Z[15] == identity[15]);

	const auto m1 = Math::Rotate<TestType>(static_cast<TestType>(45.0), TVec3<TestType>(static_cast<TestType>(2.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0)));
	const auto m2 = Math::Rotate<TestType>(static_cast<TestType>(45.0), TVec3<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0)));
	for (size_t i = 0; i < TMat4<TestType>::Size(); ++i)
	{
		REQUIRE(m1[i] == Approx(m2[i]));
	}
}

TEMPLATE_LIST_TEST_CASE("Math::Scale", "[math_scale]", FloatTypes)
{
	const auto identity = TMat4<TestType>::Identity();
	const auto m = Math::Scale(TVec3<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0)));
	REQUIRE(m[0] == static_cast<TestType>(1.0));
	REQUIRE(m[1] == identity[1]);
	REQUIRE(m[2] == identity[2]);
	REQUIRE(m[3] == identity[3]);
	REQUIRE(m[4] == identity[4]);
	REQUIRE(m[5] == static_cast<TestType>(2.0));
	REQUIRE(m[6] == identity[6]);
	REQUIRE(m[7] == identity[7]);
	REQUIRE(m[8] == identity[8]);
	REQUIRE(m[9] == identity[9]);
	REQUIRE(m[10] == static_cast<TestType>(3.0));
	REQUIRE(m[11] == identity[11]);
	REQUIRE(m[12] == identity[12]);
	REQUIRE(m[13] == identity[13]);
	REQUIRE(m[14] == identity[14]);
	REQUIRE(m[15] == identity[15]);
}

TEMPLATE_LIST_TEST_CASE("Math::ViewMatrix", "[math_view_matrix]", FloatTypes)
{
	SECTION("Identity view")
	{
		const auto m = Math::ViewMatrix(TVec3<TestType>(), TQuat<TestType>());

		REQUIRE(m[0] == Approx(1.0));
		REQUIRE(m[5] == Approx(1.0));
		REQUIRE(m[10] == Approx(1.0));
		REQUIRE(m[15] == Approx(1.0));

		REQUIRE(m[12] == Approx(0.0));
		REQUIRE(m[13] == Approx(0.0));
		REQUIRE(m[14] == Approx(0.0));
	}

	SECTION("Translation only")
	{
		const auto pos = TVec3<TestType>(static_cast<TestType>(5.0), static_cast<TestType>(10.0), static_cast<TestType>(-3.0));
		const auto m = Math::ViewMatrix(pos, TQuat<TestType>());

		REQUIRE(m[0] == Approx(1.0));
		REQUIRE(m[5] == Approx(1.0));
		REQUIRE(m[10] == Approx(1.0));
		REQUIRE(m[15] == Approx(1.0));

		REQUIRE(m[12] == Approx(-5.0).margin(0.0001));
		REQUIRE(m[13] == Approx(-10.0).margin(0.0001));
		REQUIRE(m[14] == Approx(3.0).margin(0.0001));
	}

	SECTION("Rotation only")
	{
		const auto pos = TVec3<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(0.0));
		const auto rot = Math::ToQuaternion(TEuler<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(90.0), static_cast<TestType>(0.0)));

		const auto m = Math::ViewMatrix(pos, rot);

		REQUIRE(m[0] == Approx(0.0).margin(0.0001));
		REQUIRE(m[1] == Approx(0.0).margin(0.0001));
		REQUIRE(m[2] == Approx(1.0).margin(0.0001));

		REQUIRE(m[4] == Approx(0.0).margin(0.0001));
		REQUIRE(m[5] == Approx(1.0).margin(0.0001));
		REQUIRE(m[6] == Approx(0.0).margin(0.0001));

		REQUIRE(m[8] == Approx(-1.0).margin(0.0001));
		REQUIRE(m[9] == Approx(0.0).margin(0.0001));
		REQUIRE(m[10] == Approx(0.0).margin(0.0001));

		REQUIRE(m[12] == Approx(0.0).margin(0.0001));
		REQUIRE(m[13] == Approx(0.0).margin(0.0001));
		REQUIRE(m[14] == Approx(0.0).margin(0.0001));
	}

	SECTION("Combined rotation and translation")
	{
		const auto pos = TVec3<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(0.0), static_cast<TestType>(5.0));
		const auto rot = Math::ToQuaternion(TEuler<TestType>(static_cast<TestType>(0.0), static_cast<TestType>(180.0), static_cast<TestType>(0.0)));
		const auto m = Math::ViewMatrix(pos, rot);

		REQUIRE(m[0] == Approx(-1.0));
		REQUIRE(m[5] == Approx(1.0));
		REQUIRE(m[10] == Approx(-1.0));

		REQUIRE(m[12] == Approx(0.0).margin(0.0001));
		REQUIRE(m[13] == Approx(0.0).margin(0.0001));
		REQUIRE(m[14] == Approx(5.0).margin(0.0001));
	}
}

TEMPLATE_LIST_TEST_CASE("Math::CalculateBounds", "[math_calculate_bounds]", FloatTypes)
{
	std::vector<TVec2<TestType>> vecs;
	vecs.emplace_back(static_cast<TestType>(1.0), static_cast<TestType>(2.0));
	vecs.emplace_back(static_cast<TestType>(3.0), static_cast<TestType>(4.0));
	vecs.emplace_back(static_cast<TestType>(5.0), static_cast<TestType>(6.0));

	SECTION("Non-const container")
	{
		const auto bounds = Math::CalculateBounds<TestType>(vecs);
		REQUIRE(bounds.min.x == static_cast<TestType>(1.0));
		REQUIRE(bounds.min.y == static_cast<TestType>(2.0));
		REQUIRE(bounds.max.x == static_cast<TestType>(5.0));
		REQUIRE(bounds.max.y == static_cast<TestType>(6.0));
	}

	SECTION("Const container")
	{
		const auto& constVecs = vecs;
		const auto bounds = Math::CalculateBounds<TestType>(constVecs);
		REQUIRE(bounds.min.x == static_cast<TestType>(1.0));
		REQUIRE(bounds.min.y == static_cast<TestType>(2.0));
		REQUIRE(bounds.max.x == static_cast<TestType>(5.0));
		REQUIRE(bounds.max.y == static_cast<TestType>(6.0));
	}
}
