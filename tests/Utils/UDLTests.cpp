#include <cstdint>
#include <limits>
#include <type_traits>

#include <catch2/catch_all.hpp>

#include "GCore/Utils/UDL.hpp"

using namespace Gadget::MemoryUDLs;

TEST_CASE("MemoryUDLs::kb", "[memory_udls_kb]")
{
	static_assert(std::is_same_v<decltype(1_kb), uint64_t>);
	static_assert(0_kb == 0ULL);
	static_assert(1_kb == 1024ULL);
	static_assert(18014398509481983ULL == std::numeric_limits<uint64_t>::max() / 1024ULL);
	static_assert(18014398509481983_kb == 18014398509481983ULL * 1024ULL);

	REQUIRE(0_kb == 0ULL);
	REQUIRE(1_kb == 1024ULL);
	REQUIRE(2_kb == 2048ULL);
	REQUIRE(4_kb == 4096ULL);
	REQUIRE(8_kb == 8192ULL);
	REQUIRE(16_kb == 16384ULL);
	REQUIRE(18014398509481983_kb == 18014398509481983ULL * 1024ULL);
}

TEST_CASE("MemoryUDLs::mb", "[memory_udls_mb]")
{
	static_assert(std::is_same_v<decltype(1_mb), uint64_t>);
	static_assert(0_mb == 0ULL);
	static_assert(1_mb == 1024ULL * 1024ULL);
	static_assert(17592186044415ULL == std::numeric_limits<uint64_t>::max() / (1024ULL * 1024ULL));
	static_assert(17592186044415_mb == 17592186044415ULL * 1024ULL * 1024ULL);

	REQUIRE(0_mb == 0ULL);
	REQUIRE(1_mb == 1024ULL * 1024ULL);
	REQUIRE(2_mb == 2ULL * 1024ULL * 1024ULL);
	REQUIRE(4_mb == 4ULL * 1024ULL * 1024ULL);
	REQUIRE(8_mb == 8ULL * 1024ULL * 1024ULL);
	REQUIRE(16_mb == 16ULL * 1024ULL * 1024ULL);
	REQUIRE(17592186044415_mb == 17592186044415ULL * 1024ULL * 1024ULL);
}

TEST_CASE("MemoryUDLs::gb", "[memory_udls_gb]")
{
	static_assert(std::is_same_v<decltype(1_gb), uint64_t>);
	static_assert(0_gb == 0ULL);
	static_assert(1_gb == 1024ULL * 1024ULL * 1024ULL);
	static_assert(4_gb == 4ULL * 1024ULL * 1024ULL * 1024ULL);
	static_assert(17179869183ULL == std::numeric_limits<uint64_t>::max() / (1024ULL * 1024ULL * 1024ULL));
	static_assert(17179869183_gb == 17179869183ULL * 1024ULL * 1024ULL * 1024ULL);

	REQUIRE(0_gb == 0ULL);
	REQUIRE(1_gb == 1024ULL * 1024ULL * 1024ULL);
	REQUIRE(2_gb == 2ULL * 1024ULL * 1024ULL * 1024ULL);
	REQUIRE(4_gb == 4ULL * 1024ULL * 1024ULL * 1024ULL);
	REQUIRE(8_gb == 8ULL * 1024ULL * 1024ULL * 1024ULL);
	REQUIRE(16_gb == 16ULL * 1024ULL * 1024ULL * 1024ULL);
	REQUIRE(17179869183_gb == 17179869183ULL * 1024ULL * 1024ULL * 1024ULL);
}
