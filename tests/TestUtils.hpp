#pragma once

#include <atomic>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <format>
#include <fstream>
#include <iterator>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>

#include <GCore/Logger.hpp>

namespace Gadget::TestUtils
{
	struct CapturedLog
	{
		Logger::Severity severity = Logger::Severity::None;
		std::string message;
	};

	struct MoveOnly
	{
		int value = 0;

		explicit MoveOnly(int val = 0) : value(val){}

		~MoveOnly() = default;
		MoveOnly(const MoveOnly&) = delete;
		MoveOnly& operator=(const MoveOnly&) = delete;
		MoveOnly(MoveOnly&& other) noexcept : value(std::exchange(other.value, -1)){}

		MoveOnly& operator=(MoveOnly&& other) noexcept
		{
			if (this != &other)
			{
				value = std::exchange(other.value, -1);
			}
			
			return *this;
		}
	};

	struct Immovable
	{
		int a;
		int b;

		Immovable(int inA, int inB) : a(inA), b(inB){}

		~Immovable() = default;
		Immovable(const Immovable&) = delete;
		Immovable(Immovable&&) = delete;
		Immovable& operator=(const Immovable&) = delete;
		Immovable& operator=(Immovable&&) = delete;
	};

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

	struct ScopedLogSilencer
	{
		ScopedLogSilencer()
		{
			Logger::Init([](Logger::Severity, const std::string&) {});
		}

		~ScopedLogSilencer()
		{
			Logger::Init({});
		}

		ScopedLogSilencer(const ScopedLogSilencer&) = delete;
		ScopedLogSilencer(ScopedLogSilencer&&) = delete;
		ScopedLogSilencer& operator=(const ScopedLogSilencer&) = delete;
		ScopedLogSilencer& operator=(ScopedLogSilencer&&) = delete;
	};

	struct ScopedLogCapture
	{
		std::vector<CapturedLog> logs;

		ScopedLogCapture()
		{
			Logger::Init([this](Logger::Severity severity, std::string message)
			{
				logs.push_back(CapturedLog{ .severity = severity, .message = std::move(message) });
			});
		}

		~ScopedLogCapture()
		{
			Logger::Init({});
		}

		ScopedLogCapture(const ScopedLogCapture&) = delete;
		ScopedLogCapture(ScopedLogCapture&&) = delete;
		ScopedLogCapture& operator=(const ScopedLogCapture&) = delete;
		ScopedLogCapture& operator=(ScopedLogCapture&&) = delete;
	};

	struct ScopedTempDir
	{
		std::filesystem::path path;

		explicit ScopedTempDir(std::string_view prefix = "GadgetCoreTests")
		{
			static std::atomic<uint64_t> counter{ 0 };
			const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
			const auto dirName = std::format("{}_{}_{}", prefix, stamp, counter.fetch_add(1));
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

	inline std::filesystem::path WriteTextFile(const std::filesystem::path& filePath, std::string_view contents)
	{
		std::ofstream out(filePath, std::ios::binary);
		out.write(contents.data(), static_cast<std::streamsize>(contents.size()));
		return filePath;
	}

	inline std::string ReadTextFile(const std::filesystem::path& filePath)
	{
		std::ifstream in(filePath);
		return { std::istreambuf_iterator<char>(in), {} };
	}
}
