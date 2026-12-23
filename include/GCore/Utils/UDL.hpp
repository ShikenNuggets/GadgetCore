#pragma once

#include <cstdint>
#include <limits>
#include <stdexcept>

namespace Gadget::MemoryUDLs
{
	namespace Internal
	{
		consteval uint64_t ScaleChecked(uint64_t val, uint64_t multiplier)
		{
			if (val > std::numeric_limits<uint64_t>::max() / multiplier)
			{
				throw std::overflow_error("Value too large for multiplication");
			}

			return val * multiplier;
		}
	}

	consteval uint64_t operator""_kb(unsigned long long val) noexcept
	{
		return Internal::ScaleChecked(val, 1024ULL);
	}

	consteval uint64_t operator ""_mb(unsigned long long val) noexcept
	{
		return Internal::ScaleChecked(val, 1024ULL * 1024ULL);
	}

	consteval uint64_t operator ""_gb(unsigned long long val) noexcept
	{
		return Internal::ScaleChecked(val, 1024ULL * 1024ULL * 1024ULL);
	}
}
