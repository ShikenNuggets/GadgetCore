#include <cmath>
#include <limits>

#include <catch2/catch_all.hpp>

#include <GCore/Graphics/Color.hpp>

using namespace Gadget;
using Catch::Approx;

TEST_CASE("Color::Color", "[color_constructor]")
{
	const auto color = Color(0.3f, 0.6f, 0.9f, 1.2f);
	REQUIRE(color.r == 0.3f);
	REQUIRE(color.g == 0.6f);
	REQUIRE(color.b == 0.9f);
	REQUIRE(color.a == 1.0f);
}

TEST_CASE("Color::operator+(Color)", "[color_operator_+_color]")
{
	SECTION("Component-wise addition")
	{
		const auto color = Color(0.1f, 0.2f, 0.3f, 0.2f) + Color(0.2f, 0.3f, 0.4f, 0.3f);
		REQUIRE(color.r == Approx(0.3f));
		REQUIRE(color.g == Approx(0.5f));
		REQUIRE(color.b == Approx(0.7f));
		REQUIRE(color.a == Approx(0.5f));
	}

	SECTION("Clamps alpha to 1.0f")
	{
		const auto color = Color(0.1f, 0.2f, 0.3f, 0.8f) + Color(0.2f, 0.3f, 0.4f, 0.5f);
		REQUIRE(color.r == Approx(0.3f));
		REQUIRE(color.g == Approx(0.5f));
		REQUIRE(color.b == Approx(0.7f));
		REQUIRE(color.a == Approx(1.0f));
	}
}

TEST_CASE("Color::operator*(float)", "[color_operator_*_float]")
{
	const auto color = Color(1.0, 0.5, 0.25, 0.6) * 0.5;
	REQUIRE(color.r == Approx(0.5));
	REQUIRE(color.g == Approx(0.25));
	REQUIRE(color.b == Approx(0.125));
	REQUIRE(color.a == Approx(0.3));

	const auto color2 = 0.5 * Color(1.0, 0.5, 0.25, 0.6);
	REQUIRE(color2.r == Approx(color.r));
	REQUIRE(color2.g == Approx(color.g));
	REQUIRE(color2.b == Approx(color.b));
	REQUIRE(color2.a == Approx(color.a));
}

TEST_CASE("Color::operator*(Vector4)", "[color_operator_*_vector4]")
{
	const auto color = Color(1.0, 0.5, 0.25, 0.6) * Vector4(0.5, 0.5, 0.5, 0.5);
	REQUIRE(color.r == Approx(0.5));
	REQUIRE(color.g == Approx(0.25));
	REQUIRE(color.b == Approx(0.125));
	REQUIRE(color.a == Approx(0.3));
}

TEST_CASE("Color::operator==", "[color_operator_==]")
{
	const auto color = Color(0.001f, 0.002f, 0.003f, 0.004f);
	REQUIRE(color == color);
	const auto other = Color(0.001f, 0.002f, 0.003f, 0.005f);
	REQUIRE(color != other);
}

TEST_CASE("Color::operator+=(Color)", "[color_operator_+=_color_]")
{
	const auto baseCase = Color(0.1, 0.2, 0.3, 1.0) + Color(0.2, 0.3, 0.4, 1.0);
	
	auto color = Color(0.1, 0.2, 0.3, 1.0);
	color += Color(0.2, 0.3, 0.4, 1.0);

	REQUIRE(color.r == Approx(baseCase.r));
	REQUIRE(color.g == Approx(baseCase.g));
	REQUIRE(color.b == Approx(baseCase.b));
	REQUIRE(color.a == Approx(baseCase.a));
}

TEST_CASE("Color::operator*=(Vector4)", "[color_operator_*=_vector4]")
{
	const auto baseCase = Color(1.0, 0.5, 0.25, 0.6) * Vector4(0.5, 0.5, 0.5, 0.5);;

	auto color = Color(1.0, 0.5, 0.25, 0.6);
	color *= Vector4(0.5, 0.5, 0.5, 0.5);

	REQUIRE(color.r == Approx(baseCase.r));
	REQUIRE(color.g == Approx(baseCase.g));
	REQUIRE(color.b == Approx(baseCase.b));
	REQUIRE(color.a == Approx(baseCase.a));
}

TEST_CASE("Color::ToSRGBValue", "[color_to_srgb_value]")
{
	SECTION("Negative and zero clamping")
	{
		REQUIRE(Color::ToSRGBValue(-0.5f) == 0.0f);
		REQUIRE(Color::ToSRGBValue(-0.0f) == 0.0f);
		REQUIRE(Color::ToSRGBValue(0.0f) == 0.0f);
	}

	SECTION("Linear dark segment")
	{
		REQUIRE(Color::ToSRGBValue(0.001f) == Approx(0.0129200f));
		REQUIRE(Color::ToSRGBValue(0.003f) == Approx(0.0387600f));
	}

	SECTION("Gamma curve segment")
	{
		REQUIRE(Color::ToSRGBValue(0.5f) == Approx(0.7353570f));
		REQUIRE(Color::ToSRGBValue(1.0f) == Approx(1.0f));
	}

	SECTION("HDR values pass through unclamped")
	{
		REQUIRE(Color::ToSRGBValue(2.0f) == Approx(1.3532560f));
	}

	SECTION("NaN propagation")
	{
		REQUIRE(std::isnan(Color::ToSRGBValue(std::numeric_limits<float>::quiet_NaN())));
	}
}

TEST_CASE("Color::ToLinearValue", "[color_to_linear_value]")
{
	SECTION("Negative and zero clamping")
	{
		REQUIRE(Color::ToLinearValue(-0.5f) == 0.0f);
		REQUIRE(Color::ToLinearValue(-0.0f) == 0.0f);
		REQUIRE(Color::ToLinearValue(0.0f) == 0.0f);
	}

	SECTION("Linear dark segment")
	{
		REQUIRE(Color::ToLinearValue(0.02f) == Approx(0.0015480f));
		REQUIRE(Color::ToLinearValue(0.04f) == Approx(0.0030960f));
	}

	SECTION("Gamma curve segment")
	{
		REQUIRE(Color::ToLinearValue(0.5f) == Approx(0.2140411f));
		REQUIRE(Color::ToLinearValue(1.0f) == Approx(1.0f));
	}

	SECTION("HDR values pass through unclamped")
	{
		REQUIRE(Color::ToLinearValue(2.0f) == Approx(4.9538458f));
	}

	SECTION("NaN propagation")
	{
		REQUIRE(std::isnan(Color::ToLinearValue(std::numeric_limits<float>::quiet_NaN())));
	}
}

TEST_CASE("Color::ToLinear", "[color_to_linear]")
{
	SECTION("Reference values and round-trip")
	{
		const auto color = Color(0.3f, 0.6f, 0.9f, 1.0f);
		const auto linear = color.ToLinear();
		REQUIRE(linear.r == Approx(0.0732390f));
		REQUIRE(linear.g == Approx(0.3185468f));
		REQUIRE(linear.b == Approx(0.7874123f));
		REQUIRE(linear.a == Approx(1.0f));

		const auto srgb = linear.ToSRGB();
		REQUIRE(srgb.r == Approx(color.r));
		REQUIRE(srgb.g == Approx(color.g));
		REQUIRE(srgb.b == Approx(color.b));
		REQUIRE(srgb.a == Approx(color.a));
	}

	SECTION("Linear dark segment and boundaries")
	{
		const auto dark = Color(0.0f, 0.02f, 1.0f, 0.5f).ToLinear();
		REQUIRE(dark.r == 0.0f);
		REQUIRE(dark.g == Approx(0.0015480f));
		REQUIRE(dark.b == Approx(1.0f));
		REQUIRE(dark.a == Approx(0.5f));
	}
}

TEST_CASE("Color::ToSRGB", "[color_to_srgb]")
{
	SECTION("Reference values and round-trip")
	{
		const auto color = Color(0.3f, 0.6f, 0.9f, 1.0f);
		const auto srgb = color.ToSRGB();
		REQUIRE(srgb.r == Approx(0.5838315f));
		REQUIRE(srgb.g == Approx(0.7977377f));
		REQUIRE(srgb.b == Approx(0.9546872f));
		REQUIRE(srgb.a == Approx(1.0f));

		const auto linear = srgb.ToLinear();
		REQUIRE(linear.r == Approx(color.r));
		REQUIRE(linear.g == Approx(color.g));
		REQUIRE(linear.b == Approx(color.b));
		REQUIRE(linear.a == Approx(color.a));
	}

	SECTION("Linear dark segment and boundaries")
	{
		const auto dark = Color(0.0f, 0.001f, 1.0f, 0.5f).ToSRGB();
		REQUIRE(dark.r == 0.0f);
		REQUIRE(dark.g == Approx(0.0129200f));
		REQUIRE(dark.b == Approx(1.0f));
		REQUIRE(dark.a == Approx(0.5f));
	}
}

TEST_CASE("Color::IsValid", "[color_is_valid]")
{
	auto color = Color(0.3f, 0.6f, 0.9f, 1.0f);
	REQUIRE(color.IsValid());

	color.r = Math::TInfinity<float>;
	REQUIRE(!color.IsValid());
}

TEST_CASE("Color::AsArray", "[color_as_array]")
{
	const auto color = Color(0.3f, 0.6f, 0.9f, 1.0f);
	const auto array = color.AsArray();
	REQUIRE(color.r == array[0]);
	REQUIRE(color.g == array[1]);
	REQUIRE(color.b == array[2]);
	REQUIRE(color.a == array[3]);
}
