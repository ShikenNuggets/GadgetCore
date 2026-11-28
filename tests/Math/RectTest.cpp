#include <tuple>

#include <catch2/catch_all.hpp>

#include "GCore/Math/Rect.hpp"

using namespace Gadget;
using Catch::Approx;

using FloatTypes = std::tuple<float, double, long double, Gadget::Math::GFloat>;

TEMPLATE_LIST_TEST_CASE("TRect::TRect", "[trect_constructor]", FloatTypes)
{
	const auto rect = TRect<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0));
	REQUIRE(rect.min.x == static_cast<TestType>(1.0));
	REQUIRE(rect.min.y == static_cast<TestType>(2.0));
	REQUIRE(rect.max.x == static_cast<TestType>(3.0));
	REQUIRE(rect.max.y == static_cast<TestType>(4.0));
}

TEMPLATE_LIST_TEST_CASE("TRect::AddBounds", "[trect_add_bounds]", FloatTypes)
{
	TRect<TestType> rect;
	REQUIRE(!rect.IsValid());

	rect.AddBounds(static_cast<TestType>(-2.0), static_cast<TestType>(-4.0));
	rect.AddBounds(static_cast<TestType>(6.0), static_cast<TestType>(8.0));
	REQUIRE(rect.min.x == static_cast<TestType>(-2.0));
	REQUIRE(rect.min.y == static_cast<TestType>(-4.0));
	REQUIRE(rect.max.x == static_cast<TestType>(6.0));
	REQUIRE(rect.max.y == static_cast<TestType>(8.0));
}

TEMPLATE_LIST_TEST_CASE("TRect::GetSize", "[trect_get_size]", FloatTypes)
{
	const auto rect = TRect<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0));
	REQUIRE(rect.GetSize().x == Approx(2.0));
	REQUIRE(rect.GetSize().y == Approx(2.0));

	const auto negRect = TRect<TestType>(static_cast<TestType>(5.0), static_cast<TestType>(4.0), static_cast<TestType>(2.0), static_cast<TestType>(0.0));
	REQUIRE(negRect.GetSize().x == Approx(-3.0));
	REQUIRE(negRect.GetSize().y == Approx(-4.0));
}

TEMPLATE_LIST_TEST_CASE("TRect::GetWidth", "[trect_get_width]", FloatTypes)
{
	const auto rect = TRect<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0));
	REQUIRE(rect.GetSize().x == rect.GetWidth());
}

TEMPLATE_LIST_TEST_CASE("TRect::GetHeight", "[trect_get_height]", FloatTypes)
{
	const auto rect = TRect<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0));
	REQUIRE(rect.GetSize().y == rect.GetHeight());
}

TEMPLATE_LIST_TEST_CASE("TRect::Intersects", "[trect_intersects]", FloatTypes)
{
	const auto rect = TRect<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0), static_cast<TestType>(3.0), static_cast<TestType>(4.0));
	REQUIRE(!rect.Intersects(static_cast<TestType>(0.0), static_cast<TestType>(0.0)));
	REQUIRE(rect.Intersects(static_cast<TestType>(1.5), static_cast<TestType>(3.5)));
	REQUIRE(!rect.Intersects(static_cast<TestType>(2.1), static_cast<TestType>(4.1)));
}

TEMPLATE_LIST_TEST_CASE("TRect::IsValid", "[trect_is_valid]", FloatTypes)
{
	const auto validVec = TVec2<TestType>(static_cast<TestType>(1.0), static_cast<TestType>(2.0));
	const auto invalidVec = TVec2<TestType>(Math::TInfinity<TestType>, static_cast<TestType>(0.0));

	TRect<TestType> rect;
	REQUIRE(!rect.IsValid());

	rect.min = validVec;
	rect.max = validVec;
	REQUIRE(rect.IsValid());

	// Just min invalid
	rect.min = invalidVec;
	REQUIRE(!rect.IsValid());

	// Both invalid
	rect.max = invalidVec;
	REQUIRE(!rect.IsValid());

	// Just max invalid
	rect.min = validVec;
	REQUIRE(!rect.IsValid());
}
