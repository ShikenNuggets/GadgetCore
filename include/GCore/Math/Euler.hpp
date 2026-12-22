#pragma once

#include "CoreMath.hpp"
#include "Vector.hpp"

namespace Gadget
{
	template <Math::FloatLike T>
	struct TEuler
	{
		T x, y, z;

		explicit constexpr TEuler(T x_ = 0.0, T y_ = 0.0, T z_ = 0.0) noexcept : x(x_), y(y_), z(z_){}
		explicit TEuler(const TVec3<T>& v) noexcept : x(v.x), y(v.y), z(v.z){}

		[[nodiscard]] inline constexpr TEuler operator+(const TEuler& e) const noexcept{ return TEuler(x + e.x, y + e.y, z + e.z); }
		[[nodiscard]] inline constexpr TEuler operator-(const TEuler& e) const noexcept{ return TEuler(x - e.x, y - e.y, z - e.z); }
		[[nodiscard]] inline constexpr TEuler operator*(T value) const noexcept{ return TEuler(x * value, y * value, z * value); }

		inline constexpr TEuler& operator+=(const TEuler& v) noexcept
		{
			*this = *this + v;
			return *this;
		}

		inline constexpr TEuler& operator-=(const TEuler& v) noexcept
		{
			*this = *this - v;
			return *this;
		}

		inline constexpr TEuler& operator*=(T value) noexcept
		{
			*this = *this * value;
			return *this;
		}

		[[nodiscard]] inline friend constexpr TEuler operator*(T value, const TEuler& e) noexcept{ return e * value; }

		[[nodiscard]] static inline constexpr TEuler Lerp(const TEuler& a, const TEuler& b, T t){ return a + t * (b - a); }

		[[nodiscard]] inline constexpr bool IsValid() const{ return Math::IsValidNumber(x) && Math::IsValidNumber(y) && Math::IsValidNumber(z); }
	};

	using Euler = TEuler<Math::GFloat>;
	using EulerF = TEuler<float>;
	using EulerD = TEuler<double>;
}
