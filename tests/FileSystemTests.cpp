#include <atomic>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <format>
#include <fstream>
#include <iterator>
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

	std::string ReadStreamContents(const std::filesystem::path& filePath)
	{
		std::ifstream in(filePath);
		return { std::istreambuf_iterator<char>(in), {} };
	}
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

	SECTION("Handles paths with a trailing directory separator")
	{
		const auto trailing = temp.path / "trailing" / "sub" / "";
		REQUIRE(FileSystem::CreateDirectory(trailing) == ErrorCode::OK);
		REQUIRE(FileSystem::DirExists(temp.path / "trailing" / "sub"));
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

TEST_CASE("FileSystem::WriteToFile", "[filesystem_write_to_file]")
{
	const ScopedTempDir temp;

	SECTION("Append creates missing nested file and appends without adding a newline")
	{
		const auto file = temp.path / "logs" / "append.txt";
		REQUIRE(FileSystem::WriteToFile(file, "hello") == ErrorCode::OK);
		REQUIRE(FileSystem::WriteToFile(file, " world", FileSystem::WriteType::Append) == ErrorCode::OK);
		REQUIRE(ReadStreamContents(file) == "hello world");
	}

	SECTION("AppendNewLine appends content followed by a newline")
	{
		const auto file = temp.path / "logs" / "lines.txt";
		REQUIRE(FileSystem::WriteToFile(file, "first", FileSystem::WriteType::AppendNewLine) == ErrorCode::OK);
		REQUIRE(FileSystem::WriteToFile(file, "second", FileSystem::WriteType::AppendNewLine) == ErrorCode::OK);
		REQUIRE(ReadStreamContents(file) == "first\nsecond\n");
	}

	SECTION("Clear erases all existing contents before writing new content")
	{
		const auto file = temp.path / "clear.txt";
		REQUIRE(FileSystem::WriteToFile(file, "the quick brown fox", FileSystem::WriteType::Overwrite) == ErrorCode::OK);
		REQUIRE(FileSystem::WriteToFile(file, "the rapid", FileSystem::WriteType::Clear) == ErrorCode::OK);
		REQUIRE(ReadStreamContents(file) == "the rapid");

		REQUIRE(FileSystem::WriteToFile(file, "", FileSystem::WriteType::Clear) == ErrorCode::OK);
		REQUIRE(ReadStreamContents(file).empty());
	}

	SECTION("Overwrite writes from the start without truncating trailing existing contents")
	{
		const auto file = temp.path / "overwrite.txt";
		REQUIRE(FileSystem::WriteToFile(file, "the quick brown fox", FileSystem::WriteType::Clear) == ErrorCode::OK);
		REQUIRE(FileSystem::WriteToFile(file, "the rapid", FileSystem::WriteType::Overwrite) == ErrorCode::OK);
		REQUIRE(ReadStreamContents(file) == "the rapid brown fox");

		REQUIRE(FileSystem::WriteToFile(file, "the rapid brown fox jumped", FileSystem::WriteType::Overwrite) == ErrorCode::OK);
		REQUIRE(ReadStreamContents(file) == "the rapid brown fox jumped");
	}

	SECTION("Overwrite creates a new file cleanly when it does not exist yet")
	{
		const auto file = temp.path / "new_overwrite.txt";
		REQUIRE(FileSystem::WriteToFile(file, "fresh", FileSystem::WriteType::Overwrite) == ErrorCode::OK);
		REQUIRE(ReadStreamContents(file) == "fresh");
	}

	SECTION("Returns FileIO for empty paths or existing directories")
	{
		REQUIRE(FileSystem::WriteToFile({}, "x") == ErrorCode::FileIO);
		REQUIRE(FileSystem::WriteToFile(temp.path, "x") == ErrorCode::FileIO);
	}
}

TEST_CASE("FileSystem::ReadFileToString", "[filesystem_read_file_to_string]")
{
	const ScopedTempDir temp;

	SECTION("Reads an empty file as an empty string")
	{
		const auto file = temp.path / "empty.txt";
		REQUIRE(FileSystem::CreateFile(file) == ErrorCode::OK);

		const auto result = FileSystem::ReadFileToString(file);
		REQUIRE(result.has_value());
		REQUIRE(result.value().empty());
	}

	SECTION("Does not append a trailing newline when the file does not end with one")
	{
		const auto file = temp.path / "no_trailing_newline.txt";
		REQUIRE(FileSystem::WriteToFile(file, "alpha\nbeta", FileSystem::WriteType::Clear) == ErrorCode::OK);

		const auto result = FileSystem::ReadFileToString(file);
		REQUIRE(result.has_value());
		REQUIRE(result.value() == "alpha\nbeta");
	}

	SECTION("Preserves a trailing newline when the file actually ends with one")
	{
		const auto file = temp.path / "trailing_newline.txt";
		REQUIRE(FileSystem::WriteToFile(file, "alpha\nbeta\n", FileSystem::WriteType::Clear) == ErrorCode::OK);

		const auto result = FileSystem::ReadFileToString(file);
		REQUIRE(result.has_value());
		REQUIRE(result.value() == "alpha\nbeta\n");
	}

	SECTION("Preserves trailing empty lines accurately")
	{
		const auto file = temp.path / "blank_end.txt";
		REQUIRE(FileSystem::WriteToFile(file, "alpha\n\n", FileSystem::WriteType::Clear) == ErrorCode::OK);

		const auto result = FileSystem::ReadFileToString(file);
		REQUIRE(result.has_value());
		REQUIRE(result.value() == "alpha\n\n");
	}

	SECTION("Returns FileIO for missing files, empty paths, and directories")
	{
		const auto missing = FileSystem::ReadFileToString(temp.path / "missing.txt");
		REQUIRE_FALSE(missing.has_value());
		REQUIRE(missing.error() == ErrorCode::FileIO);

		const auto empty = FileSystem::ReadFileToString({});
		REQUIRE_FALSE(empty.has_value());
		REQUIRE(empty.error() == ErrorCode::FileIO);

		const auto dir = FileSystem::ReadFileToString(temp.path);
		REQUIRE_FALSE(dir.has_value());
		REQUIRE(dir.error() == ErrorCode::FileIO);
	}
}
