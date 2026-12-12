#include "FileSystem.hpp"

#include <fstream>
#include <iterator>

#include "GCore/Assert.hpp"

using namespace Gadget;

ErrorCode FileSystem::CreateDirectory(const std::filesystem::path& dirPath_) noexcept
{
	if (dirPath_.empty() || DirExists(dirPath_))
	{
		return ErrorCode::OK;
	}

	if (FileExists(dirPath_))
	{
		return ErrorCode::FileIO;
	}

	try
	{
		std::error_code err;
		std::filesystem::create_directories(dirPath_, err);
		return (!err && DirExists(dirPath_)) ? ErrorCode::OK : ErrorCode::FileIO;
	}
	catch(const std::bad_alloc&)
	{
		return ErrorCode::OutOfMemory;
	}
	catch(...)
	{
		return ErrorCode::FileIO;
	}
}

ErrorCode FileSystem::CreateFile(const std::filesystem::path& filePath_) noexcept
{
	if (filePath_.empty() || DirExists(filePath_))
	{
		return ErrorCode::FileIO;
	}

	try
	{
		if (FileExists(filePath_))
		{
			return ErrorCode::OK;
		}

		std::filesystem::path dirPath = filePath_;
		dirPath.remove_filename();
		const auto err = CreateDirectory(dirPath);
		if (err != ErrorCode::OK)
		{
			return err;
		}

		std::fstream filestream(filePath_, std::ios::out | std::ios_base::trunc);
		if (!filestream.is_open())
		{
			return ErrorCode::FileIO;
		}

		filestream.flush();
		filestream.close();
		if (!filestream)
		{
			return ErrorCode::FileIO;
		}

		return ErrorCode::OK;
	}
	catch (const std::bad_alloc&)
	{
		return ErrorCode::OutOfMemory;
	}
	catch (...)
	{
		return ErrorCode::FileIO;
	}
}

ErrorCode FileSystem::ReadFileLines(const std::filesystem::path& filePath_, std::vector<std::string>& outBuffer_)
{
	if (!FileExists(filePath_))
	{
		return ErrorCode::FileIO;
	}

	std::fstream fileStream;
	fileStream.open(filePath_, std::ios::in);
	if (!fileStream.is_open())
	{
		return ErrorCode::FileIO;
	}

	std::string line;
	while(std::getline(fileStream, line))
	{
		outBuffer_.push_back(std::move(line));
	}

	if (fileStream.bad())
	{
		return ErrorCode::FileIO;
	}

	return ErrorCode::OK;
}

std::expected<std::vector<std::string>, ErrorCode> FileSystem::ReadFileLines(const std::filesystem::path& filePath_)
{
	std::vector<std::string> buffer;
	const auto result = ReadFileLines(filePath_, buffer);
	if (result != ErrorCode::OK)
	{
		return std::unexpected(result);
	}

	return buffer;
}

std::expected<std::string, ErrorCode> FileSystem::ReadFileToString(const std::filesystem::path& filePath)
{
	if (!FileExists(filePath))
	{
		return std::unexpected(ErrorCode::FileIO);
	}

	std::ifstream fileStream(filePath, std::ios::in);
	if (!fileStream.is_open())
	{
		return std::unexpected(ErrorCode::FileIO);
	}

	std::error_code err;
	const auto fileSize = std::filesystem::file_size(filePath, err);
	std::string outStr;
	
	if (!err && fileSize > 0)
	{
		outStr.resize(static_cast<size_t>(fileSize));
		fileStream.read(outStr.data(), static_cast<std::streamsize>(fileSize));
		outStr.resize(static_cast<size_t>(fileStream.gcount()));
	}
	else
	{
		outStr.assign(std::istreambuf_iterator<char>(fileStream), {});
	}

	if (fileStream.bad())
	{
		return std::unexpected(ErrorCode::FileIO);
	}

	return outStr;
}

std::expected<std::vector<uint8_t>, ErrorCode> FileSystem::ReadFileRaw(const std::filesystem::path& filePath)
{
	if (!FileExists(filePath))
	{
		return std::unexpected(ErrorCode::FileIO);
	}

	auto fileStream = std::ifstream(filePath, std::ios::binary);
	if (!fileStream.is_open())
	{
		return std::unexpected(ErrorCode::FileIO);
	}

	std::error_code err{};
	auto fileSize = std::filesystem::file_size(filePath, err);
	if (err)
	{
		return std::unexpected(ErrorCode::FileIO);
	}

	std::vector<uint8_t> rawData;
	rawData.reserve(static_cast<size_t>(fileSize));
	rawData.assign(std::istreambuf_iterator<char>(fileStream), {});

	if (fileStream.bad())
	{
		return std::unexpected(ErrorCode::FileIO);
	}

	return rawData;
}

ErrorCode FileSystem::WriteToFile(const std::filesystem::path& filePath_, const std::string& content_, WriteType writeType_)
{
	auto err = CreateFile(filePath_);
	if (err != ErrorCode::OK)
	{
		return err;
	}

	std::fstream filestream;

	switch (writeType_)
	{
		case WriteType::Append: [[fallthrough]];
		case WriteType::AppendNewLine:
			filestream.open(filePath_, std::fstream::out | std::fstream::app);
			break;
		case WriteType::Clear:
			filestream.open(filePath_, std::ios::out | std::ios_base::trunc);
			break;
		case WriteType::Overwrite:
			filestream.open(filePath_, std::ios::in | std::ios::out);
			break;
		default:
			GADGET_ASSERT(false, "Unhandled WriteType {} in FileSystem::WriteToFile", static_cast<uint8_t>(writeType_));
			return ErrorCode::InvalidArgs;
	}

	if (!filestream.is_open())
	{
		return ErrorCode::FileIO;
	}

	filestream << content_;

	if (writeType_ == WriteType::AppendNewLine)
	{
		filestream << "\n";
	}

	filestream.close();

	if (!filestream)
	{
		return ErrorCode::FileIO;
	}

	return ErrorCode::OK;
}
