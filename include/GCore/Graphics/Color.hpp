#pragma once

#include <array>
#include <cmath>

#include "GCore/Math/CoreMath.hpp"
#include "GCore/Math/Vector.hpp"

namespace Gadget
{
	struct Color
	{
		float r, g, b, a;

		constexpr Color(float r_, float g_, float b_, float a_ = 1.0f) noexcept :
			r(Math::Clamp(0.0f, 1.0f, r_)),
			g(Math::Clamp(0.0f, 1.0f, g_)),
			b(Math::Clamp(0.0f, 1.0f, b_)),
			a(Math::Clamp(0.0f, 1.0f, a_))
		{}

		[[nodiscard]] inline constexpr auto operator+(const Color& c) const noexcept{ return Color(r + c.r, g + c.g, b + c.b, a + c.a); }
		[[nodiscard]] inline constexpr auto operator*(float v) const noexcept{ return Color(r * v, g * v, b * v, a * v); }
		[[nodiscard]] inline constexpr auto operator*(const Vector4& v) const noexcept{ return Color(r * static_cast<float>(v.x), g * static_cast<float>(v.y), b * static_cast<float>(v.z), a * static_cast<float>(v.w)); }
		[[nodiscard]] inline constexpr bool operator==(const Color& c) const noexcept{ return Math::IsNear(r, c.r) && Math::IsNear(g, c.g) && Math::IsNear(b, c.b) && Math::IsNear(a, c.a); }

		inline constexpr Color& operator+=(const Color& c) noexcept
		{
			*this = *this + c;
			return *this;
		}

		inline constexpr Color& operator*=(float v) noexcept
		{
			*this = *this * v;
			return *this;
		}
		
		inline constexpr Color& operator*=(const Vector4& v) noexcept
		{
			*this = *this * v;
			return *this;
		}

		[[nodiscard]] friend inline constexpr Color operator*(float s, const Color& c){ return c * s; }

		[[nodiscard]] static inline float ToSRGBValue(float linearValue)
		{
			if (linearValue <= 0.0f)
			{
				return 0.0f;
			}

			if (linearValue < 0.00313066844250063f)
			{
				return linearValue * 12.92f;
			}

			return 1.055f * (std::pow(linearValue, 1.0f / 2.4f)) - 0.055f; // TODO: pow is constexpr in C++26
		}

		[[nodiscard]] static inline float ToLinearValue(float srgbValue)
		{
			if (srgbValue <= 0.0f)
			{
				return 0.0f;
			}

			if (srgbValue < 0.0404482362771082f)
			{
				return srgbValue / 12.92f;
			}

			return std::pow(((srgbValue + 0.055f) / 1.055f), 2.4f); // TODO: pow is constexpr in C++26
		}

		[[nodiscard]] inline auto ToSRGB() const
		{
			return Color(ToSRGBValue(r), ToSRGBValue(g), ToSRGBValue(b), a);
		}

		[[nodiscard]] inline auto ToLinear() const
		{
			return Color(ToLinearValue(r), ToLinearValue(g), ToLinearValue(b), a);
		}

		[[nodiscard]] static inline constexpr auto Black()		{ return Color(0.0f, 0.0f, 0.0f, 1.0f); }
		[[nodiscard]] static inline constexpr auto White()		{ return Color(1.0f, 1.0f, 1.0f, 1.0f); }
		[[nodiscard]] static inline constexpr auto Red()		{ return Color(1.0f, 0.0f, 0.0f, 1.0f); }
		[[nodiscard]] static inline constexpr auto Green()		{ return Color(0.0f, 1.0f, 0.0f, 1.0f); }
		[[nodiscard]] static inline constexpr auto Blue()		{ return Color(0.0f, 0.0f, 1.0f, 1.0f); }
		[[nodiscard]] static inline constexpr auto Yellow()		{ return Color(1.0f, 1.0f, 0.0f, 1.0f); }
		[[nodiscard]] static inline constexpr auto Orange()		{ return Color(1.0f, 0.5f, 0.0f, 1.0f); }
		[[nodiscard]] static inline constexpr auto Purple()		{ return Color(0.4f, 0.0f, 0.8f, 1.0f); }
		[[nodiscard]] static inline constexpr auto Pink()		{ return Color(1.0f, 0.0f, 1.0f, 1.0f); }
		[[nodiscard]] static inline constexpr auto Brown()		{ return Color(0.4f, 0.2f, 0.0f, 1.0f); }
		[[nodiscard]] static inline constexpr auto Gray()		{ return Color(0.5f, 0.5f, 0.5f, 1.0f); }
		[[nodiscard]] static inline constexpr auto DarkGray()	{ return Color(0.1f, 0.1f, 0.1f, 1.0f); }

		[[nodiscard]] inline bool IsValid() const
		{
			return Math::IsValidNumber(r) && Math::IsValidNumber(g) && Math::IsValidNumber(b) && Math::IsValidNumber(a);
		}

		[[nodiscard]] inline std::array<float, 4> AsArray() const{ return { r, g, b, a }; }
	};
}
