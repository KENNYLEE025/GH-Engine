#include "Engine/Core/OBJUtils.hpp"

#include "Engine/Core/Engine.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/FileUtils.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Math/MathUtils.hpp"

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

	Vec3 position = ApplyImportOptionsToPosition(positions[positionIndex]);
	Vec2 uv = Vec2(0.f, 0.f);
	Vec3 normal = Vec3::ZERO;

	if (uvIndex >= 0 && uvIndex < (int)uvs.size())
	{
		uv = ApplyImportOptionsToUV(uvs[uvIndex]);
	}

	if (normalIndex >= 0 && normalIndex < (int)normals.size())
	{
		normal = ApplyImportOptionsToNormal(normals[normalIndex]);
	}

	Vec3 tangent = Vec3(1.f, 0.f, 0.f);
	Vec3 bitangent = Vec3(0.f, 1.f, 0.f);

	return VertexPCUTBN(position, Rgba8::WHITE, uv, tangent, bitangent, normal);
}

//-----------------------------------------------------------------------------------------------
bool OBJUtils::DoVertsHaveNormals(std::vector<VertexPCUTBN> const& verts)
{
	if (verts.empty())	return false;

	for (VertexPCUTBN const& vert : verts)
	{
		if (vert.m_normal.GetLengthSquared() <= 0.f)
		{
			return false;
		}
	}

	return true;
}

//-----------------------------------------------------------------------------------------------
Strings OBJUtils::SplitLineIntoTokens(std::string const& line)
{
	std::string normalizedLine = line;

	for (char& currentCharacter : normalizedLine)
	{
		if (currentCharacter == '\t')
		{
			currentCharacter = ' ';
		}
	}

	Strings rawTokens = SplitStringOnDelimiter(normalizedLine, ' ');
	Strings finalTokens;

	for (std::string const& token : rawTokens)
	{
		if (!token.empty())
		{
			finalTokens.push_back(token);
		}
	}

	return finalTokens;
}

//-----------------------------------------------------------------------------------------------
OBJUtils::OBJUtils(OBJImportOptions importOptions)
{
	m_importOptions = importOptions;
}

//-----------------------------------------------------------------------------------------------
bool OBJUtils::LoadOBJMeshFile(std::string filePath, std::vector<VertexPCUTBN>& out_Verts, std::vector<unsigned int>& out_Indexes)
{
	out_Verts.clear();
	out_Indexes.clear();

	m_numMatching = 0;
	m_numReversed = 0;
	m_numUnclear = 0;
	m_numDegenerate = 0;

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

	bool hasParsedFaceVertex = false;
	bool doAllFaceVerticesHaveUVs = true;
	bool doAllFaceVerticesHaveNormals = true;

	Strings strings = SplitStringOnDelimiter(textContent, '\n');
	std::string objName;

	std::string materialLibName;
	std::string currentMaterialName;

	for (std::string currentLine : strings)
	{
		currentLine = TrimWhitespace(currentLine);

		// Empty or commented line
		if (currentLine.empty() || currentLine[0] == '#')		continue;

		// Split whitespace
		Strings rawValues = SplitLineIntoTokens(currentLine);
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

		else if (command == "mtllib")
		{
			if (rawValues.size() >= 2)
			{
				materialLibName = rawValues[1];
			}
		}
		else if (command == "usemtl")
		{
			if (rawValues.size() >= 2)
			{
				currentMaterialName = rawValues[1];
			}
			else
			{
				currentMaterialName.clear();
			}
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
			rawValues.erase(rawValues.begin());
			if (rawValues.size() < 3)	continue;

			std::vector<OBJVertexIndex> faceIndexes;

			for (int faceValue = 0; faceValue < (int)rawValues.size(); faceValue++)
			{
				OBJVertexIndex vertexIndex = GetPolygonalFaceElementType(rawValues[faceValue]);
				hasParsedFaceVertex = true;

				if (vertexIndex.m_uvIndex == 0)		doAllFaceVerticesHaveUVs = false;
				if (vertexIndex.m_normalIndex == 0)	doAllFaceVerticesHaveNormals = false;
				faceIndexes.push_back(vertexIndex);
			}

			for (int faceValue = 1; faceValue < (int)faceIndexes.size() - 1; faceValue++)
			{
				OBJVertexIndex const& index0 = faceIndexes[0];
				OBJVertexIndex const& index1 = faceIndexes[faceValue];
				OBJVertexIndex const& index2 = faceIndexes[faceValue + 1];

				VertexPCUTBN v0 = GetVertexFromOBJIndexes(index0, positions, uvs, normals);
				VertexPCUTBN v1 = GetVertexFromOBJIndexes(index1, positions, uvs, normals);
				VertexPCUTBN v2 = GetVertexFromOBJIndexes(index2, positions, uvs, normals);

				int triangleIndex = (int)out_Verts.size() / 3;
				DebugValidateTriangleWinding(v0, v1, v2, triangleIndex);

				if (m_importOptions.m_reverseWinding)
				{
					out_Verts.push_back(v0);
					out_Verts.push_back(v2);
					out_Verts.push_back(v1);
				}
				else
				{
					out_Verts.push_back(v0);
					out_Verts.push_back(v1);
					out_Verts.push_back(v2);
				}

				smoothingGroupPerTriangle.push_back(currentSmoothingGroup);
			}
		}
	
	}
	
	// Post processing
	if (out_Verts.empty())	return false;

	bool objHasCompleteUVs = hasParsedFaceVertex && doAllFaceVerticesHaveUVs;
	bool objHasCompleteNormals = hasParsedFaceVertex && doAllFaceVerticesHaveNormals;
	FinalizeOBJMesh(out_Verts, out_Indexes, smoothingGroupPerTriangle, objHasCompleteUVs, objHasCompleteNormals);
	g_engine->m_console->AddLine(Stringf("OBJ winding: matching=%i reversed=%i unclear=%i degenerate=%i", m_numMatching, m_numReversed, m_numUnclear, m_numDegenerate), Rgba8::CYAN);
	return true;
}

//-----------------------------------------------------------------------------------------------
bool OBJUtils::LoadOBJModelFile(std::string filePath, OBJModel& out_Model)
{
	out_Model.m_materialLibName.clear();
	out_Model.m_submeshes.clear();

	m_numMatching = 0;
	m_numReversed = 0;
	m_numUnclear = 0;
	m_numDegenerate = 0;

	std::string textContent;
	int numBytesRead = FileUtils::FileReadToString(textContent, filePath);
	if (numBytesRead <= 0)
	{
		ERROR_AND_DIE(Stringf("Cannot load OBJ file path %s", filePath.c_str()));
	}

	std::vector<Vec3> positions;
	std::vector<Vec2> uvs;
	std::vector<Vec3> normals;

	std::vector<std::vector<int>> smoothingGroupsPerSubmesh;
	std::vector<bool> hasParsedFaceVertexPerSubmesh;
	std::vector<bool> doAllFaceVerticesHaveUVsPerSubmesh;
	std::vector<bool> doAllFaceVerticesHaveNormalsPerSubmesh;

	int currentSmoothingGroup = 0;
	std::string currentMaterialName;

	Strings strings = SplitStringOnDelimiter(textContent, '\n');

	for (std::string currentLine : strings)
	{
		currentLine = TrimWhitespace(currentLine);

		if (currentLine.empty() || currentLine[0] == '#')		continue;

		Strings rawValues = SplitLineIntoTokens(currentLine);
		if (rawValues.empty())		continue;

		std::string command = rawValues[0];

		if (command == "v")
		{
			GUARANTEE_OR_DIE(rawValues.size() >= 4, "OBJ vertex position requires three values");

			float x = (float)atof(rawValues[1].c_str());
			float y = (float)atof(rawValues[2].c_str());
			float z = (float)atof(rawValues[3].c_str());

			positions.push_back(Vec3(x, y, z));
		}
		else if (command == "vt")
		{
			GUARANTEE_OR_DIE(rawValues.size() >= 3, "OBJ texture coordinate requires two values");

			float u = (float)atof(rawValues[1].c_str());
			float v = (float)atof(rawValues[2].c_str());

			uvs.push_back(Vec2(u, v));
		}
		else if (command == "vn")
		{
			GUARANTEE_OR_DIE(rawValues.size() >= 4, "OBJ vertex normal requires three values");

			float x = (float)atof(rawValues[1].c_str());
			float y = (float)atof(rawValues[2].c_str());
			float z = (float)atof(rawValues[3].c_str());

			normals.push_back(Vec3(x, y, z));
		}
		else if (command == "mtllib")
		{
			if (rawValues.size() >= 2)
			{
				out_Model.m_materialLibName = rawValues[1];
			}
		}
		else if (command == "usemtl")
		{
			if (rawValues.size() >= 2)
			{
				currentMaterialName = rawValues[1];
			}
			else
			{
				currentMaterialName.clear();
			}
		}
		else if (command == "s")
		{
			if (rawValues.size() < 2 || rawValues[1] == "off" || rawValues[1] == "0")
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
			rawValues.erase(rawValues.begin());
			if (rawValues.size() < 3)		continue;

			OBJSubmesh& submesh = GetOrCreateSubmeshForMaterial(out_Model, currentMaterialName);

			int submeshIndex = -1;

			for (int currentSubmeshIndex = 0; currentSubmeshIndex < (int)out_Model.m_submeshes.size(); currentSubmeshIndex++)
			{
				if (&out_Model.m_submeshes[currentSubmeshIndex] == &submesh)
				{
					submeshIndex = currentSubmeshIndex;
					break;
				}
			}

			GUARANTEE_OR_DIE(submeshIndex >= 0, "OBJ submesh lookup failed");

			while ((int)smoothingGroupsPerSubmesh.size() <= submeshIndex)
			{
				smoothingGroupsPerSubmesh.push_back(std::vector<int>());
				hasParsedFaceVertexPerSubmesh.push_back(false);
				doAllFaceVerticesHaveUVsPerSubmesh.push_back(true);
				doAllFaceVerticesHaveNormalsPerSubmesh.push_back(true);
			}

			std::vector<OBJVertexIndex> faceIndexes;

			for (int faceValue = 0; faceValue < (int)rawValues.size(); faceValue++)
			{
				OBJVertexIndex vertexIndex = GetPolygonalFaceElementType(rawValues[faceValue]);

				hasParsedFaceVertexPerSubmesh[submeshIndex] = true;

				if (vertexIndex.m_uvIndex == 0)
				{
					doAllFaceVerticesHaveUVsPerSubmesh[submeshIndex] = false;
				}

				if (vertexIndex.m_normalIndex == 0)
				{
					doAllFaceVerticesHaveNormalsPerSubmesh[submeshIndex] = false;
				}

				faceIndexes.push_back(vertexIndex);
			}

			for (int faceValue = 1; faceValue < (int)faceIndexes.size() - 1; faceValue++)
			{
				VertexPCUTBN v0 = GetVertexFromOBJIndexes(faceIndexes[0], positions, uvs, normals);
				VertexPCUTBN v1 = GetVertexFromOBJIndexes(faceIndexes[faceValue], positions, uvs, normals);
				VertexPCUTBN v2 = GetVertexFromOBJIndexes(faceIndexes[faceValue + 1], positions, uvs, normals);

				int triangleIndex = (int)submesh.m_verts.size() / 3;
				DebugValidateTriangleWinding(v0, v1, v2, triangleIndex);

				if (m_importOptions.m_reverseWinding)
				{
					submesh.m_verts.push_back(v0);
					submesh.m_verts.push_back(v2);
					submesh.m_verts.push_back(v1);
				}
				else
				{
					submesh.m_verts.push_back(v0);
					submesh.m_verts.push_back(v1);
					submesh.m_verts.push_back(v2);
				}

				smoothingGroupsPerSubmesh[submeshIndex].push_back(currentSmoothingGroup);
			}
		}
	}

	for (int submeshIndex = 0; submeshIndex < (int)out_Model.m_submeshes.size(); submeshIndex++)
	{
		OBJSubmesh& submesh = out_Model.m_submeshes[submeshIndex];

		bool hasCompleteUVs = hasParsedFaceVertexPerSubmesh[submeshIndex] && doAllFaceVerticesHaveUVsPerSubmesh[submeshIndex];
		bool hasCompleteNormals = hasParsedFaceVertexPerSubmesh[submeshIndex] && doAllFaceVerticesHaveNormalsPerSubmesh[submeshIndex];
		FinalizeOBJMesh(submesh.m_verts, submesh.m_indexes, smoothingGroupsPerSubmesh[submeshIndex], hasCompleteUVs, hasCompleteNormals);
	}

	for (OBJSubmesh const& submesh : out_Model.m_submeshes)
	{
		if (!submesh.m_verts.empty())	return true;
	}

	return false;
}

//-----------------------------------------------------------------------------------------------
void OBJUtils::DebugValidateTriangleWinding(VertexPCUTBN const& v0, VertexPCUTBN const& v1, VertexPCUTBN const& v2, int triangleIndex)
{
	Vec3 edge1 = v1.m_position - v0.m_position;
	Vec3 edge2 = v2.m_position - v0.m_position;

	Vec3 geometricNormal = CrossProduct3D(edge1, edge2);
	if (geometricNormal.GetLengthSquared() <= 0.f)
	{
		m_numDegenerate++;
		g_engine->m_console->AddLine(Stringf("OBJ triangle %i is degenerate", triangleIndex), Rgba8::YELLOW);
		return;
	}

	geometricNormal = geometricNormal.GetNormalized();

	Vec3 objNormal = v0.m_normal + v1.m_normal + v2.m_normal;
	if (objNormal.GetLengthSquared() <= 0.f)
	{
		m_numUnclear++;
		return;
	}

	objNormal = objNormal.GetNormalized();
	float dot = DotProduct3D(geometricNormal, objNormal);

	if (dot > 0.25f)
	{
		m_numMatching++;
	}
	else if (dot < -0.25f)
	{
		m_numReversed++;
	}
	else
	{
		m_numUnclear++;
	}
}

//-----------------------------------------------------------------------------------------------
OBJSubmesh& OBJUtils::GetOrCreateSubmeshForMaterial(OBJModel& model, std::string const& materialName)
{
	for (OBJSubmesh& submesh : model.m_submeshes)
	{
		if (submesh.m_materialName == materialName)		return submesh;
	}

	OBJSubmesh newSubmesh;
	newSubmesh.m_materialName = materialName;
	model.m_submeshes.push_back(newSubmesh);
	return model.m_submeshes.back();
}

//-----------------------------------------------------------------------------------------------
void OBJUtils::FinalizeOBJMesh(std::vector<VertexPCUTBN>& verts, std::vector<unsigned int>& indexes, std::vector<int> const& smoothingGroupPerTriangle, bool hasCompleteUVs, bool hasCompleteNormals)
{
	indexes.clear();
	indexes.reserve(verts.size());

	for (int vertIndex = 0; vertIndex < (int)verts.size(); vertIndex++)
	{
		indexes.push_back((unsigned int)vertIndex);
	}

	if (!hasCompleteNormals)
	{
		GenerateNormalsFromSmoothingGroups(verts, indexes, smoothingGroupPerTriangle);
	}

	if (hasCompleteUVs)
	{
		GenerateTangentsFromUVs(verts, indexes);
	}
	else
	{
		GenerateTangentsArbitrary(verts, indexes);
	}
}

//-----------------------------------------------------------------------------------------------
std::string OBJUtils::TrimWhitespace(std::string const& text)
{
	int startIndex = 0;
	while (startIndex < (int)text.size())
	{
		char currentCharacter = text[startIndex];
		if (currentCharacter != ' ' && currentCharacter != '\t' && currentCharacter != '\r')	break;
		startIndex++;
	}

	int endIndex = (int)text.size();
	while (endIndex > startIndex)
	{
		char currentCharacter = text[endIndex - 1];
		if (currentCharacter != ' ' && currentCharacter != '\t' && currentCharacter != '\r')		break;
		endIndex--;
	}

	return text.substr(startIndex, endIndex - startIndex);
}

//-----------------------------------------------------------------------------------------------
Vec3 OBJUtils::ApplyImportOptionsToPosition(Vec3 const& position) const
{
	Vec3 result = position;

	if (m_importOptions.m_swapYZ)
	{
		float oldY = result.y;
		result.y = result.z;
		result.z = oldY;
	}

	if (m_importOptions.m_invertX)
	{
		result.x = -result.x;
	}

	result *= m_importOptions.m_scale;
	return result;
}

//-----------------------------------------------------------------------------------------------
Vec3 OBJUtils::ApplyImportOptionsToNormal(Vec3 const& normal) const
{
	Vec3 result = normal;

	if (m_importOptions.m_swapYZ)
	{
		float oldY = result.y;
		result.y = result.z;
		result.z = oldY;
	}

	if (m_importOptions.m_invertX)
	{
		result.x = -result.x;
	}

	if (result.GetLengthSquared() > 0.f)
	{
		result = result.GetNormalized();
	}

	return result;
}

//-----------------------------------------------------------------------------------------------
Vec2 OBJUtils::ApplyImportOptionsToUV(Vec2 const& uv) const
{
	Vec2 result = uv;

	if (m_importOptions.m_flipV)
	{
		result.y = 1.f - result.y;
	}

	return result;
}