#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string>

#include <catch2/catch_all.hpp>

#include <GCore/Logger.hpp>
#include <GCore/Random.hpp>

using namespace Gadget;

namespace
{
	struct ScopedLoggerReset
	{
		ScopedLoggerReset() = default;

		~ScopedLoggerReset()
		{
			Logger::Init({});
		}

		ScopedLoggerReset(const ScopedLoggerReset&) = delete;
		ScopedLoggerReset(ScopedLoggerReset&&) = delete;
		ScopedLoggerReset& operator=(const ScopedLoggerReset&) = delete;
		ScopedLoggerReset& operator=(ScopedLoggerReset&&) = delete;
	};

	template <typename T>
	void VerifyIntegralRange(T minVal, T maxVal)
	{
		Random::Engine engineA(42);
		Random::Engine engineB(42);

		for (size_t i = 0; i < 64; ++i)
		{
			const T a = engineA.Range(minVal, maxVal);
			const T b = engineB.Range(minVal, maxVal);
			REQUIRE(a == b);
			REQUIRE(a >= minVal);
			REQUIRE(a <= maxVal);
		}

		Random::Engine singleEngine(42);
		REQUIRE(singleEngine.Range(minVal, minVal) == minVal);
		REQUIRE(singleEngine.Range(maxVal, maxVal) == maxVal);
	}

	template <typename T>
	void VerifyFloatingRange(T minVal, T maxVal)
	{
		Random::Engine engineA(42);
		Random::Engine engineB(42);

		for (size_t i = 0; i < 64; ++i)
		{
			const T a = engineA.Range(minVal, maxVal);
			const T b = engineB.Range(minVal, maxVal);
			REQUIRE(std::isfinite(a));
			REQUIRE(a == b);
			REQUIRE(a >= minVal);
			REQUIRE(a <= maxVal);
		}

		Random::Engine singleEngine(42);
		REQUIRE(singleEngine.Range(minVal, minVal) == minVal);
		REQUIRE(singleEngine.Range(maxVal, maxVal) == maxVal);
	}
}

template <typename T, size_t Size = 100>
[[nodiscard]]
static inline std::array<T, Size> CreateArrayOfRandomValues(Gadget::Random::SeedT seed, T min, T max)
{
	auto engine = Random::Engine(seed);

	auto out = std::array<T, Size>();
	for (auto& v : out)
	{
		v = engine.Range(min, max);
	}

	return out;
}

TEST_CASE("RandomEngine::Range<int>", "[random_engine_range<int>]")
{
	const auto seedZero_1 = CreateArrayOfRandomValues<int>(0, 1, 100);
	const auto seedZero_2 = CreateArrayOfRandomValues<int>(0, 1, 100);

	static_assert(seedZero_1.size() == seedZero_2.size());
	for (size_t i = 0; i < seedZero_1.size(); i++)
	{
		INFO("i = " << i);
		REQUIRE(seedZero_1.at(i) == seedZero_2.at(i)); // Two engines with the same deterministic seed should product the same result
		REQUIRE(seedZero_1.at(i) >= 1);
		REQUIRE(seedZero_1.at(i) <= 100);
	}

	for (Random::SeedT seed = 1; seed < 1024; seed++)
	{
		const auto seedN_1 = CreateArrayOfRandomValues<int>(seed, 1, 100);

		size_t differenceCount = 0;
		static_assert(seedZero_1.size() == seedN_1.size());
		for (size_t j = 0; j < seedN_1.size(); j++)
		{
			if (seedZero_1.at(j) != seedN_1.at(j))
			{
				differenceCount++;
			}
		}

		INFO("Seed " << seed);
		REQUIRE(differenceCount / static_cast<double>(seedN_1.size()) >= 0.9);
	}
}

TEST_CASE("RandomEngine::Range<float>", "[random_engine_range<float>]")
{
	const auto seedZero_1 = CreateArrayOfRandomValues<float>(0, 0.0f, 1.0f);
	const auto seedZero_2 = CreateArrayOfRandomValues<float>(0, 0.0f, 1.0f);

	static_assert(seedZero_1.size() == seedZero_2.size());
	for (size_t i = 0; i < seedZero_1.size(); i++)
	{
		INFO("i = " << i);
		REQUIRE(seedZero_1.at(i) == Catch::Approx(seedZero_2.at(i))); // Two engines with the same deterministic seed should product the same result
		REQUIRE(seedZero_1.at(i) >= 0.0f);
		REQUIRE(seedZero_1.at(i) <= 1.0f);
	}

	for (Random::SeedT seed = 1; seed < 1024; seed++)
	{
		const auto seedN_1 = CreateArrayOfRandomValues<float>(seed, 0.0f, 1.0f);

		size_t differenceCount = 0;
		static_assert(seedZero_1.size() == seedN_1.size());
		for (size_t j = 0; j < seedN_1.size(); j++)
		{
			if (seedZero_1.at(j) != Catch::Approx(seedN_1.at(j)))
			{
				differenceCount++;
			}
		}

		INFO("Seed " << seed);
		REQUIRE(differenceCount / static_cast<double>(seedN_1.size()) >= 0.9);
	}
}

TEST_CASE("Random::Engine::Range integral types", "[random_engine_range_integral_types]")
{
	SECTION("Supports small, character, and fixed-width 8-bit integer types")
	{
		VerifyIntegralRange<char>('a', 'z');
		VerifyIntegralRange<signed char>(-10, 10);
		VerifyIntegralRange<unsigned char>(0, 255);
		VerifyIntegralRange<int8_t>(std::numeric_limits<int8_t>::min(), std::numeric_limits<int8_t>::max());
		VerifyIntegralRange<uint8_t>(0, std::numeric_limits<uint8_t>::max());
		VerifyIntegralRange<wchar_t>(L'A', L'Z');
		VerifyIntegralRange<char8_t>(u8'a', u8'z');
		VerifyIntegralRange<char16_t>(u'A', u'Z');
		VerifyIntegralRange<char32_t>(U'A', U'Z');
	}

	SECTION("Supports all standard integer types including full-width ranges")
	{
		VerifyIntegralRange<int16_t>(-100, 100);
		VerifyIntegralRange<uint16_t>(0, std::numeric_limits<uint16_t>::max());
		VerifyIntegralRange<int32_t>(-1000, 1000);
		VerifyIntegralRange<uint32_t>(0, std::numeric_limits<uint32_t>::max());
		VerifyIntegralRange<int64_t>(-1000L, 1000L);
		VerifyIntegralRange<uint64_t>(0UL, std::numeric_limits<uint64_t>::max());
	}

	SECTION("Supports bool including fixed and coin-flip ranges")
	{
		Random::Engine engine(123);
		REQUIRE_FALSE(engine.Range(false, false));
		REQUIRE(engine.Range(true, true));

		bool sawFalse = false;
		bool sawTrue = false;
		for (size_t i = 0; i < 64; ++i)
		{
			const bool value = engine.Range(false, true);
			sawFalse = sawFalse || !value;
			sawTrue = sawTrue || value;
		}

		REQUIRE(sawFalse);
		REQUIRE(sawTrue);
	}

#ifdef GADGET_BUILD_NO_ASSERT
	SECTION("Throws when min > max if assertions log and throw")
	{
		const ScopedLoggerReset loggerReset;
		Logger::Init([](Logger::Severity, const std::string&) {});

		Random::Engine engine(0);
		REQUIRE_THROWS_AS(engine.Range(10, 5), std::runtime_error);
		REQUIRE_THROWS_AS(engine.Range(true, false), std::runtime_error);
	}
#endif
}

TEST_CASE("Random::Engine::Range floating-point types", "[random_engine_range_floating_types]")
{
	SECTION("Supports float, double, and long double including min == max")
	{
		VerifyFloatingRange<float>(-10.0f, 10.0f);
		VerifyFloatingRange<float>(0.0f, 1.0f);
		VerifyFloatingRange<double>(-100.0, 100.0);
		VerifyFloatingRange<long double>(-100.0L, 100.0L);
	}

	SECTION("Handles max == numeric_limits::max() without overflowing to infinity")
	{
		Random::Engine engine(7);
		const float maxFloat = std::numeric_limits<float>::max();
		const float sample = engine.Range(maxFloat * 0.5f, maxFloat);
		REQUIRE(std::isfinite(sample));
		REQUIRE(sample >= maxFloat * 0.5f);
		REQUIRE(sample <= maxFloat);
	}

#ifdef GADGET_BUILD_NO_ASSERT
	SECTION("Throws when min > max if assertions log and throw")
	{
		const ScopedLoggerReset loggerReset;
		Logger::Init([](Logger::Severity, const std::string&) {});

		Random::Engine engine(0);
		REQUIRE_THROWS_AS(engine.Range(1.0f, 0.0f), std::runtime_error);
		REQUIRE_THROWS_AS(engine.Range(2.0, -2.0), std::runtime_error);
	}
#endif
}

TEST_CASE("Random::TrueRandomValue", "[random_true_random_value]")
{
	const auto first = Random::TrueRandomValue();
	bool sawDifferent = false;
	for (size_t i = 0; i < 8; ++i)
	{
		if (Random::TrueRandomValue() != first)
		{
			sawDifferent = true;
			break;
		}
	}

	REQUIRE(sawDifferent);
}

TEST_CASE("Random::TrueRandomValue64", "[random_true_random_value_64]")
{
	const auto first = Random::TrueRandomValue64();
	bool sawDifferent = false;
	for (size_t i = 0; i < 8; ++i)
	{
		if (Random::TrueRandomValue64() != first)
		{
			sawDifferent = true;
			break;
		}
	}

	REQUIRE(sawDifferent);
}
