#pragma once

#include <cstddef>
#include <cstdint>

namespace Gadget::MemoryUDLs
{
	consteval uint64_t operator""_kb(unsigned long long val) noexcept
	{
		return val * 1024ULL;
	}

	consteval uint64_t operator ""_mb(unsigned long long val) noexcept
	{
		return val * 1024ULL * 1024ULL;
	}

	consteval uint64_t operator ""_gb(unsigned long long val) noexcept
	{
		return val * 1024ULL * 1024ULL * 1024ULL;
	}
}
