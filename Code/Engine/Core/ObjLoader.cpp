/// THIS WILL BE DEPRECATED IN FUTURE DEVELOPMENTS

#include "Engine/Core/OBJLoader.hpp"
#include "Engine/Core/FileUtils.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/MathUtils.hpp"

#include <cstdlib>
#include <map>

//-----------------------------------------------------------------------------------------------
bool OBJLoader::LoadOBJToVertexArray(std::vector<VertexPCUTBN>& outVerts, std::string const& filename, OBJImportOptions_Legacy const& options)
{
	outVerts.clear();

	std::string objText;
	int numBytesRead = FileUtils::FileReadToString(objText, filename);
	if (numBytesRead <= 0)
	{
		return false;
	}

	std::vector<Vec3> positions;
	std::vector<Vec2> uvs;
	std::vector<Vec3> normals;
	std::vector<OBJFace> faces;
	std::string materialLibName;

	ParseOBJText(objText, positions, uvs, normals, faces, materialLibName);

	if (positions.empty() || faces.empty())
	{
		return false;
	}

	for (OBJFace const& face : faces)
	{
		if (face.m_indices.size() < 3)
		{
			continue;
		}

		// Fan triangulation:
		// quad [0,1,2,3] => triangles (0,1,2) and (0,2,3)
		for (int i = 1; i + 1 < (int)face.m_indices.size(); i++)
		{
			VertexPCUTBN v0 = MakeVertexFromOBJIndex(face.m_indices[0], positions, uvs, normals, options);
			VertexPCUTBN v1 = MakeVertexFromOBJIndex(face.m_indices[i], positions, uvs, normals, options);
			VertexPCUTBN v2 = MakeVertexFromOBJIndex(face.m_indices[i + 1], positions, uvs, normals, options);

			bool missingAnyNormal =
				face.m_indices[0].m_normalIndex < 0 ||
				face.m_indices[i].m_normalIndex < 0 ||
				face.m_indices[i + 1].m_normalIndex < 0;

			if (missingAnyNormal)
			{
				Vec3 edge1 = v1.m_position - v0.m_position;
				Vec3 edge2 = v2.m_position - v0.m_position;
				Vec3 faceNormal = CrossProduct3D(edge1, edge2).GetNormalized();

				v0.m_normal = faceNormal;
				v1.m_normal = faceNormal;
				v2.m_normal = faceNormal;
			}

			if (options.m_reverseWinding)
			{
				outVerts.push_back(v0);
				outVerts.push_back(v2);
				outVerts.push_back(v1);
			}
			else
			{
				outVerts.push_back(v0);
				outVerts.push_back(v1);
				outVerts.push_back(v2);
			}
		}
	}

	return !outVerts.empty();
}

//-----------------------------------------------------------------------------------------------
bool OBJLoader::LoadOBJToModel(OBJModel_Old& outModel, std::string const& filename, OBJImportOptions_Legacy const& options)
{
	outModel.m_submeshes.clear();
	outModel.m_materialLibName.clear();

	std::string objText;
	int numBytesRead = FileUtils::FileReadToString(objText, filename);
	if (numBytesRead <= 0)
	{
		return false;
	}

	std::vector<Vec3> positions;
	std::vector<Vec2> uvs;
	std::vector<Vec3> normals;
	std::vector<OBJFace> faces;

	ParseOBJText(objText, positions, uvs, normals, faces, outModel.m_materialLibName);

	if (positions.empty() || faces.empty())
	{
		return false;
	}

	std::map<std::string, int> submeshIndexByMaterial;

	for (OBJFace const& face : faces)
	{
		if (face.m_indices.size() < 3)
		{
			continue;
		}

		int submeshIndex = -1;
		auto found = submeshIndexByMaterial.find(face.m_materialName);
		if (found == submeshIndexByMaterial.end())
		{
			OBJSubmesh_Old submesh;
			submesh.m_materialName = face.m_materialName;
			outModel.m_submeshes.push_back(submesh);
			submeshIndex = (int)outModel.m_submeshes.size() - 1;
			submeshIndexByMaterial[face.m_materialName] = submeshIndex;
		}
		else
		{
			submeshIndex = found->second;
		}

		std::vector<VertexPCUTBN>& verts = outModel.m_submeshes[submeshIndex].m_verts;

		for (int i = 1; i + 1 < (int)face.m_indices.size(); i++)
		{
			VertexPCUTBN v0 = MakeVertexFromOBJIndex(face.m_indices[0], positions, uvs, normals, options);
			VertexPCUTBN v1 = MakeVertexFromOBJIndex(face.m_indices[i], positions, uvs, normals, options);
			VertexPCUTBN v2 = MakeVertexFromOBJIndex(face.m_indices[i + 1], positions, uvs, normals, options);

			bool missingAnyNormal =
				face.m_indices[0].m_normalIndex < 0 ||
				face.m_indices[i].m_normalIndex < 0 ||
				face.m_indices[i + 1].m_normalIndex < 0;

			if (missingAnyNormal)
			{
				Vec3 edge1 = v1.m_position - v0.m_position;
				Vec3 edge2 = v2.m_position - v0.m_position;
				Vec3 faceNormal = CrossProduct3D(edge1, edge2).GetNormalized();

				v0.m_normal = faceNormal;
				v1.m_normal = faceNormal;
				v2.m_normal = faceNormal;
			}

			// Initialize these too
			v0.m_tangent = Vec3(1.f, 0.f, 0.f);
			v1.m_tangent = Vec3(1.f, 0.f, 0.f);
			v2.m_tangent = Vec3(1.f, 0.f, 0.f);

			v0.m_bitangent = Vec3(0.f, 1.f, 0.f);
			v1.m_bitangent = Vec3(0.f, 1.f, 0.f);
			v2.m_bitangent = Vec3(0.f, 1.f, 0.f);

			if (options.m_reverseWinding)
			{
				verts.push_back(v0);
				verts.push_back(v2);
				verts.push_back(v1);
			}
			else
			{
				verts.push_back(v0);
				verts.push_back(v1);
				verts.push_back(v2);
			}
		}
	}

	return !outModel.m_submeshes.empty();
}

//-----------------------------------------------------------------------------------------------
void OBJLoader::ParseOBJText(std::string const& objText, std::vector<Vec3>& outPositions, std::vector<Vec2>& outUVs, std::vector<Vec3>& outNormals, std::vector<OBJFace>& outFaces, std::string& outMaterialLibName)
{
	outPositions.clear();
	outUVs.clear();
	outNormals.clear();
	outFaces.clear();
	outMaterialLibName.clear();

	Strings lines = SplitStringOnDelimiter(objText, '\n');

	std::string currentMaterialName = "";

	for (std::string line : lines)
	{
		line = TrimWhitespace(line);

		if (line.empty())
		{
			continue;
		}

		if (line[0] == '#')
		{
			continue;
		}

		Strings tokens = SplitLineIntoTokens_Old(line);
		if (tokens.empty())
		{
			continue;
		}

		std::string const& prefix = tokens[0];

		if (prefix == "v")
		{
			if (tokens.size() < 4)
			{
				continue;
			}

			float x = static_cast<float>(atof(tokens[1].c_str()));
			float y = static_cast<float>(atof(tokens[2].c_str()));
			float z = static_cast<float>(atof(tokens[3].c_str()));

			outPositions.push_back(Vec3(x, y, z));
		}
		else if (prefix == "vt")
		{
			if (tokens.size() < 3)
			{
				continue;
			}

			float u = static_cast<float>(atof(tokens[1].c_str()));
			float v = static_cast<float>(atof(tokens[2].c_str()));

			outUVs.push_back(Vec2(u, v));
		}
		else if (prefix == "vn")
		{
			if (tokens.size() < 4)
			{
				continue;
			}

			float x = static_cast<float>(atof(tokens[1].c_str()));
			float y = static_cast<float>(atof(tokens[2].c_str()));
			float z = static_cast<float>(atof(tokens[3].c_str()));

			outNormals.push_back(Vec3(x, y, z));
		}
		else if (prefix == "mtllib")
		{
			if (tokens.size() >= 2)
			{
				outMaterialLibName = tokens[1];
			}
		}
		else if (prefix == "usemtl")
		{
			if (tokens.size() >= 2)
			{
				currentMaterialName = tokens[1];
			}
		}
		else if (prefix == "f")
		{
			if (tokens.size() < 4)
			{
				continue;
			}

			OBJFace face;
			face.m_materialName = currentMaterialName;

			for (size_t tokenIndex = 1; tokenIndex < tokens.size(); ++tokenIndex)
			{
				OBJVertexIndex_Old index;
				if (ParseFaceToken(tokens[tokenIndex], index))
				{
					face.m_indices.push_back(index);
				}
			}

			if (face.m_indices.size() >= 3)
			{
				outFaces.push_back(face);
			}
		}
	}
}

//-----------------------------------------------------------------------------------------------
bool OBJLoader::ParseFaceToken(std::string const& token, OBJVertexIndex_Old& outIndex)
{
	outIndex = OBJVertexIndex_Old();

	Strings parts = SplitStringOnDelimiter(token, '/');

	if (parts.size() >= 1 && !parts[0].empty())
	{
		outIndex.m_positionIndex = atoi(parts[0].c_str()) - 1;
	}

	if (parts.size() >= 2 && !parts[1].empty())
	{
		outIndex.m_uvIndex = atoi(parts[1].c_str()) - 1;
	}

	if (parts.size() >= 3 && !parts[2].empty())
	{
		outIndex.m_normalIndex = atoi(parts[2].c_str()) - 1;
	}

	return outIndex.m_positionIndex >= 0;
}

//-----------------------------------------------------------------------------------------------
VertexPCUTBN OBJLoader::MakeVertexFromOBJIndex(OBJVertexIndex_Old const& index, std::vector<Vec3> const& positions, std::vector<Vec2> const& uvs, std::vector<Vec3> const& normals, OBJImportOptions_Legacy const& options)
{
	VertexPCUTBN vert = {};
	vert.m_position = Vec3::ZERO;
	vert.m_color = Rgba8::WHITE;
	vert.m_uvTexCoords = Vec2::ZERO;
	vert.m_tangent = Vec3(1.f, 0.f, 0.f);
	vert.m_bitangent = Vec3(0.f, 1.f, 0.f);
	vert.m_normal = Vec3(0.f, 0.f, 1.f);

	if (index.m_positionIndex >= 0 && index.m_positionIndex < (int)positions.size())
	{
		vert.m_position = ApplyImportOptionsToPosition(positions[index.m_positionIndex], options);
	}

	if (index.m_uvIndex >= 0 && index.m_uvIndex < (int)uvs.size())
	{
		Vec2 uv = uvs[index.m_uvIndex];
		if (options.m_flipV)
		{
			uv.y = 1.f - uv.y;
		}
		vert.m_uvTexCoords = uv;
	}

	if (index.m_normalIndex >= 0 && index.m_normalIndex < (int)normals.size())
	{
		vert.m_normal = ApplyImportOptionsToNormal(normals[index.m_normalIndex], options).GetNormalized();
	}
	
	return vert;
}

//-----------------------------------------------------------------------------------------------
Vec3 OBJLoader::ApplyImportOptionsToPosition(Vec3 const& position, OBJImportOptions_Legacy const& options)
{
	Vec3 result = position;

	if (options.m_swapYZ)
	{
		float oldY = result.y;
		result.y = result.z;
		result.z = oldY;
	}

	if (options.m_invertX)
	{
		result.x = -result.x;
	}

	result *= options.m_scale;
	return result;
}

//-----------------------------------------------------------------------------------------------
Vec3 OBJLoader::ApplyImportOptionsToNormal(Vec3 const& normal, OBJImportOptions_Legacy const& options)
{
	Vec3 result = normal;

	if (options.m_swapYZ)
	{
		float oldY = result.y;
		result.y = result.z;
		result.z = oldY;
	}

	if (options.m_invertX)
	{
		result.x = -result.x;
	}

	return result;
}

//-----------------------------------------------------------------------------------------------
std::string OBJLoader::TrimWhitespace(std::string const& text)
{
	size_t start = 0;
	while (start < text.size() && (text[start] == ' ' || text[start] == '\t' || text[start] == '\r'))
	{
		++start;
	}

	size_t end = text.size();
	while (end > start && (text[end - 1] == ' ' || text[end - 1] == '\t' || text[end - 1] == '\r'))
	{
		--end;
	}

	return text.substr(start, end - start);
}

//-----------------------------------------------------------------------------------------------
Strings OBJLoader::SplitLineIntoTokens_Old(std::string const& line)
{
	Strings rawTokens = SplitStringOnDelimiter(line, ' ');
	Strings cleanTokens;

	for (std::string const& token : rawTokens)
	{
		if (!token.empty())
		{
			cleanTokens.push_back(token);
		}
	}

	return cleanTokens;
}