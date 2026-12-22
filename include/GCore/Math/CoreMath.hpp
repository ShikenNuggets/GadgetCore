#pragma once

#include <cmath>
#include <cstdint>
#include <limits>
#include <numbers>
#include <type_traits>

namespace Gadget::Math
{
	template<typename T>
	concept FloatLike = std::is_floating_point_v<T> && std::is_convertible_v<T, double>;
	static_assert(FloatLike<float>, "Sanity Check - Built-in float must satisfy the FloatLike concept");
	static_assert(FloatLike<double>, "Sanity Check - Built-in double must satisfy the FloatLike concept");
	// NOLINTBEGIN(google-runtime-float)
	static_assert(FloatLike<long double>, "Sanity Check - Built-in long double must satisfy the FloatLike concept");
	// NOLINTEND(google-runtime-float)

	template <typename T>
	concept Numeric = std::is_arithmetic_v<T> and not std::is_same_v<T, bool> and not std::is_same_v<T, char> and not std::is_same_v<T, wchar_t>;
	static_assert(Numeric<int>, "Sanity Check - int must satisfy the Numeric concept");
	static_assert(Numeric<int8_t>, "Sanity Check - int8_t must satisfy the Numeric concept");
	static_assert(Numeric<uint8_t>, "Sanity Check - uint8_t must satisfy the Numeric concept");
	static_assert(Numeric<uint64_t>, "Sanity Check - uint64_t must satisfy the Numeric concept");
	static_assert(Numeric<float>, "Sanity Check - float must satisfy the Numeric concept");
	static_assert(!Numeric<bool>, "Sanity Check - bool is not numeric");
	static_assert(!Numeric<char>, "Sanity Check - char should not be used as a numeric type");
	static_assert(!Numeric<wchar_t>, "Sanity Check - wchar_t should not be used as a numeric type");

	template <typename T>
	concept IntegerLike = Numeric<T> && std::is_integral_v<T>;
	static_assert(IntegerLike<int>, "Sanity Check - int must satisfy the IntegerLike concept");
	static_assert(!IntegerLike<float>, "Sanity Check - float is not an integer-like type");

#ifdef GADGET_BUILD_USE_DOUBLE_MATH
	using GFloat = double;
#else
	using GFloat = float;
#endif // GADGET_BUILD_USE_DOUBLE_MATH

	static_assert(Numeric<GFloat>, "GFloat must be numeric type");
	static_assert(FloatLike<GFloat>, "GFloat must be a floating point type and implicitly-convertible to double");

	template<FloatLike T>
	static constexpr T TPi = std::numbers::pi_v<T>;
	static constexpr GFloat Pi = TPi<GFloat>;

	template<FloatLike T>
	static constexpr T TNearZero = 1e-5;
	static constexpr GFloat NearZero = TNearZero<GFloat>;

	template<FloatLike T>
	static constexpr T TInfinity = std::numeric_limits<T>::infinity();
	static constexpr GFloat Infinity = TInfinity<GFloat>;

	static constexpr uint64_t LargestPrime = 18'446'744'073'709'551'557ULL; //Largest prime number that can be represented by a 64 bit integer

	template <FloatLike T>
	[[nodiscard]] static inline constexpr bool IsValidNumber(T value)
	{
		return !std::isnan(value) && !std::isinf(value);
	}

	template <FloatLike T>
	[[nodiscard]] static inline constexpr T DegreesToRadians(T angle){ return angle * (TPi<T> / 180.0); }

	template <FloatLike T>
	[[nodiscard]] static inline constexpr T RadiansToDegrees(T angle){ return angle * (180.0 / TPi<T>); }

	template <Numeric T>
	[[nodiscard]] static inline T Sqrt(T value)
	{
		// TODO - constexpr in C++26
		return std::sqrt(value);
	}

	template<FloatLike T>
	[[nodiscard]] static inline constexpr bool IsNearZero(T value_) noexcept{ return value_ <= TNearZero<T> && value_ >= -TNearZero<T>; }

	template <FloatLike T>
	[[nodiscard]] static inline constexpr bool IsNear(T a_, T b_) noexcept{ return IsNearZero(a_ - b_); }

	template <FloatLike T>
	[[nodiscard]] static inline constexpr T SafeDivide(T a_, T b_) noexcept
	{
		if (IsNearZero(b_))
		{
			return 0.0;
		}

		return a_ / b_;
	}

	template <Numeric T>
	[[nodiscard]] static inline constexpr T Abs(T value) noexcept
	{
		if constexpr (std::is_unsigned_v<T>)
		{
			return value;
		}
		else
		{
			return value < static_cast<T>(0) ? static_cast<T>(-value) : value;
		}
	}

	template <FloatLike T>
	[[nodiscard]] static inline constexpr T Dot2D(T aa_, T ab_, T ba_, T bb_) noexcept{ return (aa_ * ba_) + (ab_ * bb_); }

	template <FloatLike T>
	[[nodiscard]] static inline constexpr T Dot3D(T aa_, T ab_, T ac_, T ba_, T bb_, T bc_) noexcept{ return (aa_ * ba_) + (ab_ * bb_) + (ac_ * bc_); }

	template <FloatLike T>
	[[nodiscard]] static inline constexpr T Dot4D(T aa_, T ab_, T ac_, T ad_, T ba_, T bb_, T bc_, T bd_) noexcept{ return (aa_ * ba_) + (ab_ * bb_) + (ac_ * bc_) + (ad_ * bd_); }

	template <Numeric T>
	[[nodiscard]] static inline constexpr T Clamp(T min, T max, T value) noexcept
	{
		try
		{
			if (std::isnan(value))
			{
				return min;
			}
		}
		catch(...)
		{
			return min; // For lack of a better option, treat a thrown exception as min
		}

		if (value < min)
		{
			return min;
		}
		
		if (value > max)
		{
			return max;
		}

		return value;
	}

	template <FloatLike T>
	[[nodiscard]] static inline T SinR(T radians)
	{
		return std::sin(radians); // TODO - constexpr in C++26
	}

	template <FloatLike T>
	[[nodiscard]] static inline T CosR(T radians)
	{
		return std::cos(radians); // TODO - constexpr in C++26
	}

	template <FloatLike T>
	[[nodiscard]] static inline T TanR(T radians)
	{
		return std::tan(radians); // TODO - constexpr in C++26
	}

	template <FloatLike T>
	[[nodiscard]] static inline T Sin(T degrees)
	{
		return SinR(DegreesToRadians(degrees));
	}

	template <FloatLike T>
	[[nodiscard]] static inline T Cos(T degrees)
	{
		return CosR(DegreesToRadians(degrees));
	}

	template <FloatLike T>
	[[nodiscard]] static inline T Tan(T degrees)
	{
		return TanR(DegreesToRadians(degrees));
	}

	template <FloatLike T>
	[[nodiscard]] static inline T AsinR(T sin)
	{
		return std::asin(sin); // TODO - constexpr in C++26
	}

	template <FloatLike T>
	[[nodiscard]] static inline T AcosR(T cos)
	{
		return std::acos(cos); // TODO - constexpr in C++26
	}

	template <FloatLike T>
	[[nodiscard]] static inline T AtanR(T tan)
	{
		return std::atan(tan); // TODO - constexpr in C++26
	}

	template <FloatLike T>
	[[nodiscard]] static inline T Atan2R(T y, T x)
	{
		return std::atan2(y, x); // TODO - constexpr in C++26
	}

	template <FloatLike T>
	[[nodiscard]] static inline T Asin(T sin)
	{
		return RadiansToDegrees(AsinR(sin));
	}

	template <FloatLike T>
	[[nodiscard]] static inline T Acos(T cos)
	{
		return RadiansToDegrees(AcosR(cos));
	}

	template <FloatLike T>
	[[nodiscard]] static inline T Atan(T tan)
	{
		return RadiansToDegrees(AtanR(tan));
	}

	template <FloatLike T>
	[[nodiscard]] static inline T Atan2(T y, T x)
	{
		return RadiansToDegrees(Atan2R(y, x));
	}

	[[nodiscard]] static inline bool IsPrime(uint64_t num)
	{
		if (num <= 1)
		{
			return false;
		}

		if (num == 2)
		{
			return true;
		}

		if (num % 2 == 0)
		{
			return false;
		}

		auto sqrtNum = Sqrt<uint64_t>(num); // TODO - constexpr in C++26
		for (uint64_t i = 3; i <= sqrtNum; i += 2)
		{
			if (num % i == 0)
			{
				return false;
			}
		}

		return true;
	}

	[[nodiscard]] static inline uint64_t NextPrime(uint64_t start)
	{
		if (start >= LargestPrime)
		{
			return 0;
		}

		for (uint64_t i = start + 1; i <= std::numeric_limits<uint64_t>::max(); i++)
		{
			if (IsPrime(i))
			{
				return i;
			}
		}

		return 0;
	}

	template <FloatLike T>
	[[nodiscard]] static inline constexpr bool IsInteger(T value)
	{
		if (!IsValidNumber(value))
		{
			return false;
		}

		return IsNear(std::round(value), value);
	}

	template <FloatLike T>
	[[nodiscard]] static inline constexpr T RemapRange(T value, T oldMin, T oldMax, T newMin, T newMax)
	{
		if (oldMin == oldMax || newMin == newMax)
		{
			return newMin;
		}

		const auto oldRange = (oldMax - oldMin);
		const auto newRange = (newMax - newMin);
		return (((value - oldMin) * newRange) / oldRange) + newMin;
	}

	template <FloatLike T>
	[[nodiscard]] static inline constexpr T Lerp(T a, T b, T t) noexcept{ return a + (t * (b - a)); }

	template <IntegerLike IntT, FloatLike FloatT>
	[[nodiscard]] static inline IntT Quantize(FloatT value) noexcept
	{
		if (!IsValidNumber(value))
		{
			return 0;
		}

		constexpr auto minInt = std::numeric_limits<IntT>::lowest();
		constexpr auto maxInt = std::numeric_limits<IntT>::max();

		constexpr auto minFloat = std::is_signed_v<IntT> ? static_cast<FloatT>(-1.0) : static_cast<FloatT>(0.0);
		constexpr auto maxFloat = static_cast<FloatT>(1.0);

		if (value >= maxFloat)
		{
			return maxInt;
		}
		
		if (value <= minFloat)
		{
			return minInt;
		}

		return static_cast<IntT>(std::round(value * static_cast<FloatT>(maxInt)));
	}

	template <FloatLike FloatT, IntegerLike IntT>
	[[nodiscard]] static inline constexpr FloatT Dequantize(IntT value) noexcept
	{
		constexpr auto minInt = std::numeric_limits<IntT>::lowest();
		constexpr auto maxInt = std::numeric_limits<IntT>::max();

		constexpr auto minFloat = std::is_signed_v<IntT> ? static_cast<FloatT>(-1.0) : static_cast<FloatT>(0.0);
		constexpr auto maxFloat = static_cast<FloatT>(1.0);

		if (value == minInt)
		{
			return minFloat;
		}
		
		if (value == maxInt)
		{
			return maxFloat;
		}

		return static_cast<FloatT>(value) / static_cast<FloatT>(maxInt);
	}
}
