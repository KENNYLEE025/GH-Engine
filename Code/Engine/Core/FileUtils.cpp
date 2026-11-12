#include "Engine/Core/FileUtils.hpp"

#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/StringUtils.hpp"

#include <cstdio>
#include <filesystem>
#include <string>

//-----------------------------------------------------------------------------------------------
int FileUtils::FileReadToBuffer(std::vector<uint8_t>& outBuffer, const std::string& fileName)
{
	outBuffer.clear();

	// fopen_s() functionality
	// Parameters: Reference to FILE object, file name, mode (read only, writable, etc)
	FILE* file = nullptr;
	errno_t error = fopen_s(&file, fileName.c_str(), "rb");
	if (error != 0 || file == nullptr)
	{
		return 0;	// Nothing was read
	}

	// fseek() functionality
	// Parameters: stream, offset, origin
	// Stream: Pointer to FILE object
	// Offset: Number of bytes to move the file pointer
	// Origin: Reference point of offset
	//	Can be SEEK_SET: Beginning of file, SEEK_CUR: Current pointer position, SEEK_END: end of file
	fseek(file, 0, SEEK_END);

	// ftell() functionality - Size of file
	long fileSize = ftell(file);
	if (fileSize <= 0)
	{
		return 0;
	}
	
	// fseek() functionality - Go to beginning of the file
	fseek(file, 0, SEEK_SET);

	// fread() functionality - Read from file and store it to buffer
	// Parameters: Buffer, ElementSize, ElementCount, Stream
	// Buffer: A pointer to the buffer where the read data will be stored
	// ElementSize : The size of each element to be read in bytes
	// ElementCount : The number of elements to read
	// Stream : A pointer to a FILE object that specifies the input stream
	outBuffer.resize(static_cast<size_t>(fileSize));
	size_t bytesRead = fread(outBuffer.data(), 1, outBuffer.size(), file);
	
	// fclose() functionality - close 
	fclose(file);

	if (bytesRead != outBuffer.size())
	{
		outBuffer.clear();
		return 0;
	}

	int numBytesRead = static_cast<int>(bytesRead);
	return numBytesRead;
}

//-----------------------------------------------------------------------------------------------
int FileUtils::FileReadToString(std::string& outString, const std::string& fileName)
{
	outString.clear();
	std::vector<uint8_t> buffer;
	
	int numBytesRead = FileReadToBuffer(buffer, fileName);
	if (numBytesRead == 0)
	{
		return 0;
	}
	
	buffer.push_back('\0');	// Must add null terminator to string
	outString.assign(buffer.begin(), buffer.end() - 1);

	return numBytesRead;
}

//-----------------------------------------------------------------------------------------------
bool FileUtils::FileExists(const std::string& fileName)
{
	return std::filesystem::exists(fileName);
}

//-----------------------------------------------------------------------------------------------
bool FileUtils::FolderExists(std::string const& folderName)
{
	return std::filesystem::is_directory(folderName);
}

//-----------------------------------------------------------------------------------------------
bool FileUtils::CreateFolder(std::string const& folderName)
{
	if (!std::filesystem::create_directory(folderName))
	{
		ERROR_RECOVERABLE(Stringf("Could not create folder \"%s\"", folderName.c_str()));
		return false;
;	}

	return true;
}

//-----------------------------------------------------------------------------------------------
int FileUtils::FileWriteFromBuffer(std::vector<uint8_t>& inBuffer, const std::string& fileName)
{
	FILE* file = nullptr;
	errno_t error = fopen_s(&file, fileName.c_str(), "wb");
	if (error != 0 || file == nullptr)	return 0;

	// fwrite() functionality
	// args[0] = buffer
	// args[1] = element size
	// args[2] = element count
	// args[3] = FILE* variable
	
	size_t bytesWritten = fwrite(inBuffer.data(), sizeof(uint8_t), inBuffer.size(), file);
	fclose(file);

	if (bytesWritten != inBuffer.size())	return 0;
	return static_cast<int>(bytesWritten);
}