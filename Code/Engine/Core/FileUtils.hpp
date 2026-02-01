#pragma once

#include <string>
#include <vector>

//-----------------------------------------------------------------------------------------------
class FileUtils
{
public:
	int FileReadToBuffer(std::vector<uint8_t>& outBuffer, const std::string& fileName);
	int FileReadToString(std::string& outString, const std::string& fileName);
};