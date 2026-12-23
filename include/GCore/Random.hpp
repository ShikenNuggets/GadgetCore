#pragma once

#include <algorithm>
#include <concepts>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <random>
#include <span>
#include <type_traits>

#include "Assert.hpp"

namespace Gadget::Random
{
	using SeedT = std::random_device::result_type;
	using Seed64T = uint64_t;

	void FillTrueRandomBytes(std::span<std::byte> out) noexcept;

	// Can be very slow
	// Intended to be used as a seed for a pseudorandom engine
	// Falls back to a time-based seed if hardware entropy fails or is not supported
	SeedT TrueRandomValue() noexcept;

	// Even slower than TrueRandomValue
	// Intended to be used as a seed for a pseudorandom engine
	// Falls back to a time-based seed if hardware entropy fails or is not supported
	Seed64T TrueRandomValue64() noexcept;

	std::mt19937 CreateSeededEngine();

	class Engine
	{
	public:
		Engine() : internalEngine(CreateSeededEngine()){}
		explicit Engine(SeedT seed) : internalEngine(seed){}

		// This looks complicated but basically use 32 bit int where possible and 64 bit where necessary
		template <std::integral T>
		using UniformIntDistT = std::conditional_t<
			std::is_signed_v<T>,
			std::conditional_t<sizeof(T) <= sizeof(int32_t), int32_t, int64_t>,
			std::conditional_t<sizeof(T) <= sizeof(uint32_t), uint32_t, uint64_t>
		>;

		// min and max are both inclusive
		template <std::integral T>
		inline T Range(T min, T max)
		{
			GADGET_ASSERT(min <= max, "Random::Engine::Range min must be <= max");

			if constexpr (std::same_as<std::remove_cv_t<T>, bool>)
			{
				return (min == max) ? min : std::bernoulli_distribution(0.5)(internalEngine);
			}
			else
			{
				using DistT = UniformIntDistT<T>;
				static_assert(sizeof(T) <= sizeof(DistT), "Integral type is wider than supported distribution types"); // Sanity check

				auto distribution = std::uniform_int_distribution<DistT>(static_cast<DistT>(min), static_cast<DistT>(max));
				return static_cast<T>(distribution(internalEngine));
			}
		}

		// min and max are both inclusive
		template <std::floating_point T>
		inline T Range(T min, T max)
		{			
			GADGET_ASSERT(min <= max, "Random::Engine::Range min must be <= max");

			if (min == max)
			{
				return min;
			}

			const T upper = std::nextafter(max, std::numeric_limits<T>::max());
			auto distribution = std::uniform_real_distribution<T>(min, upper);
			return std::min(distribution(internalEngine), max);
		}

	private:
		std::mt19937 internalEngine;
	};
}
