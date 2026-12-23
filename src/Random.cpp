#include "Random.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <exception>
#include <span>

#include "Logger.hpp"

using namespace Gadget;

void Random::FillTrueRandomBytes(std::span<std::byte> out) noexcept
{
	if (out.empty())
	{
		return;
	}

	auto copyBytesToSpan = [&out](std::span<const std::byte> src) noexcept
	{
		const size_t bytesToCopy = std::min(src.size(), out.size());
		std::ranges::copy(src.first(bytesToCopy), out.begin());
		out = out.subspan(bytesToCopy);
	};

#ifdef GADGET_PLATFORM_SUPPORTS_RANDOM_DEVICE
	try
	{
		std::random_device rd;
		while (!out.empty())
		{
			const auto randomValue = rd();
			copyBytesToSpan(std::as_bytes(std::span(&randomValue, 1)));
		}

		return;
	}
	catch (const std::exception& e)
	{
		GADGET_LOG_ERROR("std::random_device failed to fill true random bytes. Error: {}", e.what());
	}
#endif //GADGET_PLATFORM_SUPPORTS_RANDOM_DEVICE

	auto seed = static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count());
	if (out.size() < sizeof(seed))
	{
		seed ^= (seed >> 32); // Mix the seed to reduce correlation between bytes
	}

	while (!out.empty())
	{
		copyBytesToSpan(std::as_bytes(std::span(&seed, 1)));
		seed += 0x9E3779B97F4A7C15ULL; // Golden ratio constant to change the seed for the next iteration
	}
}

Random::SeedT Random::TrueRandomValue() noexcept
{
	Random::SeedT value{};
	FillTrueRandomBytes(std::as_writable_bytes(std::span(&value, 1)));
	return value;
}

Random::Seed64T Random::TrueRandomValue64() noexcept
{
	Random::Seed64T value{};
	FillTrueRandomBytes(std::as_writable_bytes(std::span(&value, 1)));
	return value;
}

std::mt19937 Random::CreateSeededEngine()
{
	std::array<Random::SeedT, 8> seedData{};
	Random::FillTrueRandomBytes(std::as_writable_bytes(std::span(seedData)));
	auto seedSeq = std::seed_seq(seedData.begin(), seedData.end());
	return std::mt19937(seedSeq);
}
