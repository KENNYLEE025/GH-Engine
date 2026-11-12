#pragma once

#include <string>
#include <vector>

//-----------------------------------------------------------------------------------------------
class FileUtils
{
public:
	static int	FileReadToBuffer(std::vector<uint8_t>& outBuffer, const std::string& fileName);
	static int	FileReadToString(std::string& outString, const std::string& fileName);

	static bool FileExists(const std::string& fileName);
	static int	FileWriteFromBuffer(std::vector<uint8_t>& inBuffer, const std::string& fileName);

	static bool FolderExists(std::string const& folderName);
	static bool CreateFolder(std::string const& folderName);
};