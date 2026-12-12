#include <atomic>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <format>
#include <fstream>
#include <string>
#include <system_error>

#include <catch2/catch_all.hpp>

#include <GCore/FileSystem.hpp>

using namespace Gadget;

namespace
{
	struct ScopedTempDir
	{
		std::filesystem::path path;

		ScopedTempDir()
		{
			static std::atomic<uint64_t> counter{ 0 };
			const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
			const auto dirName = std::format("GadgetCore_FileSystemTests_{}_{}", stamp, counter.fetch_add(1));
			path = std::filesystem::temp_directory_path() / dirName;
			std::filesystem::create_directories(path);
		}

		~ScopedTempDir()
		{
			try
			{
				std::error_code ec;
				std::filesystem::remove_all(path, ec);
			}
			catch (...) // NOLINT(bugprone-empty-catch)
			{
			}
		}

		ScopedTempDir(const ScopedTempDir&) = delete;
		ScopedTempDir(ScopedTempDir&&) = delete;
		ScopedTempDir& operator=(const ScopedTempDir&) = delete;
		ScopedTempDir& operator=(ScopedTempDir&&) = delete;
	};
}

TEST_CASE("FileSystem::FileExists", "[filesystem_file_exists]")
{
	const ScopedTempDir temp;

	SECTION("Returns false for missing paths, empty paths, and directories")
	{
		REQUIRE_FALSE(FileSystem::FileExists({}));
		REQUIRE_FALSE(FileSystem::FileExists(temp.path / "missing.txt"));
		REQUIRE_FALSE(FileSystem::FileExists(temp.path));
	}

	SECTION("Returns true for an existing regular file")
	{
		const auto file = temp.path / "present.txt";
		{
			std::ofstream out(file);
			out << "ok";
		}

		REQUIRE(FileSystem::FileExists(file));
	}
}

TEST_CASE("FileSystem::DirExists", "[filesystem_dir_exists]")
{
	const ScopedTempDir temp;

	SECTION("Returns false for missing paths, empty paths, and regular files")
	{
		const auto file = temp.path / "file.txt";
		{
			std::ofstream out(file);
			out << "ok";
		}

		REQUIRE_FALSE(FileSystem::DirExists({}));
		REQUIRE_FALSE(FileSystem::DirExists(temp.path / "missing_dir"));
		REQUIRE_FALSE(FileSystem::DirExists(file));
	}

	SECTION("Returns true for an existing directory")
	{
		REQUIRE(FileSystem::DirExists(temp.path));
	}
}

TEST_CASE("FileSystem::CreateDirectory", "[filesystem_create_directory]")
{
	const ScopedTempDir temp;

	SECTION("Creates a single directory")
	{
		const auto dir = temp.path / "single";
		REQUIRE(FileSystem::CreateDirectory(dir) == ErrorCode::OK);
		REQUIRE(FileSystem::DirExists(dir));
	}

	SECTION("Creates nested missing parent directories")
	{
		const auto nested = temp.path / "a" / "b" / "c";
		REQUIRE(FileSystem::CreateDirectory(nested) == ErrorCode::OK);
		REQUIRE(FileSystem::DirExists(nested));
	}

	SECTION("Is a no-op for empty or already-existing directories")
	{
		REQUIRE(FileSystem::CreateDirectory({}) == ErrorCode::OK);
		REQUIRE(FileSystem::CreateDirectory(temp.path) == ErrorCode::OK);
	}

	SECTION("Returns FileIO when blocked by an existing file")
	{
		const auto blockingFile = temp.path / "file.txt";
		{
			std::ofstream out(blockingFile);
			out << "data";
		}

		REQUIRE(FileSystem::CreateDirectory(blockingFile) == ErrorCode::FileIO);
		REQUIRE(FileSystem::CreateDirectory(blockingFile / "child") == ErrorCode::FileIO);
	}
}

TEST_CASE("FileSystem::CreateFile", "[filesystem]")
{
	const ScopedTempDir temp;

	SECTION("Creates a file in an existing directory")
	{
		const auto file = temp.path / "top.txt";
		REQUIRE(FileSystem::CreateFile(file) == ErrorCode::OK);
		REQUIRE(FileSystem::FileExists(file));
	}

	SECTION("Creates missing nested parent directories for the file")
	{
		const auto nestedFile = temp.path / "nested" / "sub" / "file.txt";
		REQUIRE(FileSystem::CreateFile(nestedFile) == ErrorCode::OK);
		REQUIRE(FileSystem::DirExists(temp.path / "nested" / "sub"));
		REQUIRE(FileSystem::FileExists(nestedFile));
	}

	SECTION("Leaves existing file contents untouched")
	{
		const auto file = temp.path / "existing.txt";
		{
			std::ofstream out(file);
			out << "keep me";
		}

		REQUIRE(FileSystem::CreateFile(file) == ErrorCode::OK);

		std::ifstream in(file);
		std::string contents;
		std::getline(in, contents);
		REQUIRE(contents == "keep me");
	}

	SECTION("Returns FileIO for empty paths or existing directories")
	{
		const auto dir = temp.path / "subdir";
		REQUIRE(FileSystem::CreateDirectory(dir) == ErrorCode::OK);
		REQUIRE(FileSystem::CreateFile(dir) == ErrorCode::FileIO);
		REQUIRE_FALSE(FileSystem::FileExists(dir));
		REQUIRE(FileSystem::CreateFile({}) == ErrorCode::FileIO);
	}
}
