#include "Engine/Core/OBJUtils.hpp"

#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/FileUtils.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/VertexUtils.hpp"

//-----------------------------------------------------------------------------------------------
OBJVertexIndex OBJUtils::GetPolygonalFaceElementType(std::string elementType)
{
	OBJVertexIndex indexes;
	Strings slashSplit = SplitStringOnDelimiter(elementType, '/');

	if (slashSplit.size() >= 1 && !slashSplit[0].empty())
	{
		indexes.m_positionIndex = atoi(slashSplit[0].c_str());
	}

	if (slashSplit.size() >= 2 && !slashSplit[1].empty())
	{
		indexes.m_uvIndex = atoi(slashSplit[1].c_str());
	}

	if (slashSplit.size() >= 3 && !slashSplit[2].empty())
	{
		indexes.m_normalIndex = atoi(slashSplit[2].c_str());
	}

	return indexes;
}

//-----------------------------------------------------------------------------------------------
int OBJUtils::GetConvertedOBJIndexToVectorIndex(int objIndex, int vectorSize)
{
	if (objIndex > 0)
	{
		return objIndex - 1;
	}

	if (objIndex < 0)
	{
		return vectorSize + objIndex;
	}

	return -1;
}

//-----------------------------------------------------------------------------------------------
VertexPCUTBN OBJUtils::GetVertexFromOBJIndexes(OBJVertexIndex const& objIndexes, std::vector<Vec3> const& positions, std::vector<Vec2> const& uvs, std::vector<Vec3> const& normals)
{
	int positionIndex	= GetConvertedOBJIndexToVectorIndex(objIndexes.m_positionIndex, (int)positions.size());
	int uvIndex			= GetConvertedOBJIndexToVectorIndex(objIndexes.m_uvIndex, (int)uvs.size());
	int normalIndex		= GetConvertedOBJIndexToVectorIndex(objIndexes.m_normalIndex, (int)normals.size());

	GUARANTEE_OR_DIE(positionIndex >= 0 && positionIndex < (int)positions.size(), "OBJ face has invalid position index");

	Vec3 position = positions[positionIndex];
	Vec2 uv = Vec2(0.f, 0.f);
	Vec3 normal = Vec3::ZERO;

	if (uvIndex >= 0 && uvIndex < (int)uvs.size())
	{
		uv = uvs[uvIndex];
	}

	if (normalIndex >= 0 && normalIndex < (int)normals.size())
	{
		normal = normals[normalIndex];

		if (normal.GetLengthSquared() > 0.f)
		{
			normal = normal.GetNormalized();
		}
	}

	Vec3 tangent = Vec3::ZERO;
	Vec3 bitangent = Vec3::ZERO;

	return VertexPCUTBN(position, Rgba8::WHITE, uv, tangent, bitangent, normal);
}

//-----------------------------------------------------------------------------------------------
bool OBJUtils::DoVertsHaveNormals(std::vector<VertexPCUTBN> const& verts)
{
	for (VertexPCUTBN const& vert : verts)
	{
		if (vert.m_normal.GetLengthSquared() > 0.f)
		{
			return true;
		}
	}

	return false;
}

//-----------------------------------------------------------------------------------------------
bool OBJUtils::DoVertsHaveUVs(std::vector<VertexPCUTBN> const& verts)
{
	for (VertexPCUTBN const& vert : verts)
	{
		if (vert.m_uvTexCoords != Vec2(0.f, 0.f))
		{
			return true;
		}
	}

	return false;
}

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
	std::vector<int> smoothingGroupPerTriangle;

	int currentSmoothingGroup = 0;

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

		// Vertex Position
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



		// Smoothing Group Args
		else if (command == "s")
		{
			if (rawValues.size() < 2)
			{
				currentSmoothingGroup = 0;
			}
			else if (rawValues[1] == "off" || rawValues[1] == "0")
			{
				currentSmoothingGroup = 0;
			}
			else
			{
				currentSmoothingGroup = atoi(rawValues[1].c_str());
			}
		}

		else if (command == "f")
		{
			int faceDefinitionSize = (int)rawValues.size();
			rawValues.erase(rawValues.begin());
			if (faceDefinitionSize < 4)	continue;

			std::vector<OBJVertexIndex> faceIndexes;

			for (int faceValue = 0; faceValue < (int)rawValues.size(); faceValue++)
			{
				OBJVertexIndex vertexIndex = GetPolygonalFaceElementType(rawValues[faceValue]);
				faceIndexes.push_back(vertexIndex);
			}

			for (int faceValue = 1; faceValue < (int)faceIndexes.size() - 1; faceValue++)
			{
				VertexPCUTBN v0 = GetVertexFromOBJIndexes(faceIndexes[0], positions, uvs, normals);
				VertexPCUTBN v1 = GetVertexFromOBJIndexes(faceIndexes[faceValue], positions, uvs, normals);
				VertexPCUTBN v2 = GetVertexFromOBJIndexes(faceIndexes[faceValue + 1], positions, uvs, normals);

				out_Verts.push_back(v0);
				out_Verts.push_back(v1);
				out_Verts.push_back(v2);

				smoothingGroupPerTriangle.push_back(currentSmoothingGroup);
			}
		}
	
	}
	
	if (out_Verts.empty())
	{
		return false;
	}

	bool objHasNormals = DoVertsHaveNormals(out_Verts);
	bool objHasUVs = DoVertsHaveUVs(out_Verts);

	std::vector<unsigned int> temporaryIndexes;
	temporaryIndexes.reserve(out_Verts.size());

	for (int vertIndex = 0; vertIndex < (int)out_Verts.size(); vertIndex++)
	{
		temporaryIndexes.push_back((unsigned int)vertIndex);
	}

	if (!objHasNormals)
	{
		GenerateNormalsFromSmoothingGroups(out_Verts, temporaryIndexes, smoothingGroupPerTriangle);
	}

	Indexify(out_Verts, out_Indexes);

	if (objHasUVs)
	{
		GenerateTangentsFromUVs(out_Verts, out_Indexes);
	}
	else
	{
		GenerateTangentsArbitrary(out_Verts, out_Indexes);
	}

	return true;
}