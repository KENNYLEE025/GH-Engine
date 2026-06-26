#include "Engine/Core/OBJUtils.hpp"

#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/FileUtils.hpp"
#include "Engine/Core/StringUtils.hpp"

//-----------------------------------------------------------------------------------------------
bool OBJUtils::LoadOBJMeshFile(std::string filePath, std::vector<VertexPCUTBN>& out_Verts, std::vector<unsigned int>& out_Indexes)
{
	std::string textContent;
	int numBytesRead = FileUtils::FileReadToString(textContent, filePath);
	if (numBytesRead <= 0)
	{
		ERROR_AND_DIE(Stringf("Cannot load OBJ file path %s", filePath.c_str()));
	}

	std::vector<Vec3> positions;
	std::vector<Vec2> uvs;
	std::vector<Vec3> normals;

	Strings strings = SplitStringOnDelimiter(textContent, '\n');
	std::string objName;
	for (std::string currentLine : strings)
	{
		// Empty or commented line
		if (currentLine.empty() || currentLine[0] == '#')		continue;
		Strings removeReturnCarriageReturnText = SplitStringOnDelimiter(currentLine, '\r');

		// Split whitespace
		Strings rawValues = SplitStringOnDelimiter(removeReturnCarriageReturnText[0], ' ');
		if (rawValues.empty())		continue;

		// First character command
		std::string command = rawValues[0];
		
		// Name of obj
		if (command == "o")
		{
			GUARANTEE_OR_DIE((int)rawValues.size() == 2, "Title must have 1 name");
			objName = rawValues[1];
		}

		else if (command == "v")
		{
			GUARANTEE_OR_DIE(rawValues.size() >= 4, Stringf("Invalid v: %s, %s, %s", rawValues[1].c_str(), rawValues[2].c_str(), rawValues[3].c_str()));
			float x = (float)atof(rawValues[1].c_str());
			float y = (float)atof(rawValues[2].c_str());
			float z = (float)atof(rawValues[3].c_str());
			Vec3 position = Vec3(x, y, z);
			positions.push_back(position);
		}
		
		// UV Coordinate Args
		else if (command == "vt")
		{
			GUARANTEE_OR_DIE(rawValues.size() >= 3, Stringf("Invalid vt: %s, %s", rawValues[1].c_str(), rawValues[2].c_str()));
			float x = (float)atof(rawValues[1].c_str());
			float y = (float)atof(rawValues[2].c_str());
			Vec2 uv = Vec2(x, y);
			uvs.push_back(uv);
		}

		// Vertex Normals Args
		else if (command == "vn")
		{
			GUARANTEE_OR_DIE(rawValues.size() >= 4, Stringf("Invalid v: %s, %s, %s", rawValues[1].c_str(), rawValues[2].c_str(), rawValues[3].c_str()));
			float x = (float)atof(rawValues[1].c_str());
			float y = (float)atof(rawValues[2].c_str());
			float z = (float)atof(rawValues[3].c_str());
			Vec3 normal = Vec3(x, y, z);
			normals.push_back(normal);
		}

		else if (command == "f")
		{
			int faceDefinitionSize = (int)rawValues.size();
			rawValues.erase(rawValues.begin());
			if (faceDefinitionSize < 3)	continue;

			for (int faceValue = 1; faceValue < faceDefinitionSize - 2 ; faceValue++)
			{
				Strings slashSplitter = SplitStringOnDelimiter(rawValues[faceValue], '\r');
				if (slashSplitter.size() == 1)
				{

				}
			}
		}
	
	}
	return true;
}

//-----------------------------------------------------------------------------------------------
//void ObjUtils::GetPolygonalFaceElementType()