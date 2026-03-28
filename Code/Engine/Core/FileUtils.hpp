#pragma once

#include <string>
#include <vector>

//-----------------------------------------------------------------------------------------------
class FileUtils
{
public:
	static int FileReadToBuffer(std::vector<uint8_t>& outBuffer, const std::string& fileName);
	static int FileReadToString(std::string& outString, const std::string& fileName);
};