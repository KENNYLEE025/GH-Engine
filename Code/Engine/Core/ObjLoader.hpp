/// THIS WILL BE DEPRECATED IN FUTURE DEVELOPMENTS
#pragma once

#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec3.hpp"

#include <string>
#include <vector>

//-----------------------------------------------------------------------------------------------
struct OBJImportOptions_Legacy
{
	bool m_flipV = true;
	bool m_reverseWinding = false;
	bool m_swapYZ = false;
	bool m_invertX = false;
	float m_scale = 1.f;
};

//-----------------------------------------------------------------------------------------------
struct OBJVertexIndex_Old
{
	int m_positionIndex = -1;
	int m_uvIndex = -1;
	int m_normalIndex = -1;
};

//-----------------------------------------------------------------------------------------------
struct OBJSubmesh_Old
{
	std::string m_materialName;
	std::vector<VertexPCUTBN> m_verts;
};

//-----------------------------------------------------------------------------------------------
struct OBJModel_Old
{
	std::vector<OBJSubmesh_Old> m_submeshes;
	std::string m_materialLibName;
};

//-----------------------------------------------------------------------------------------------
struct OBJFace
{
	std::vector<OBJVertexIndex_Old> m_indices;
	std::string m_materialName;
};

//-----------------------------------------------------------------------------------------------
class OBJLoader
{
public:
	static bool LoadOBJToVertexArray(std::vector<VertexPCUTBN>& outVerts, std::string const& filename, OBJImportOptions_Legacy const& options = OBJImportOptions_Legacy());
	static bool LoadOBJToModel(OBJModel_Old& outModel, std::string const& filename, OBJImportOptions_Legacy const& options = OBJImportOptions_Legacy());

private:
	OBJVertexIndex_Old m_objVertexIndex;

private:
	static void ParseOBJText(std::string const& objText, std::vector<Vec3>& outPositions, std::vector<Vec2>& outUVs, std::vector<Vec3>& outNormals, std::vector<OBJFace>& outFaces, std::string& outMaterialLibName);
	static bool ParseFaceToken(std::string const& token, OBJVertexIndex_Old& outIndex);
	static VertexPCUTBN MakeVertexFromOBJIndex(OBJVertexIndex_Old const& index, std::vector<Vec3> const& positions, std::vector<Vec2> const& uvs, std::vector<Vec3> const& normals, OBJImportOptions_Legacy const& options);

	static Vec3 ApplyImportOptionsToPosition(Vec3 const& position, OBJImportOptions_Legacy const& options);
	static Vec3 ApplyImportOptionsToNormal(Vec3 const& normal, OBJImportOptions_Legacy const& options);

	static std::string TrimWhitespace(std::string const& text);
	static Strings SplitLineIntoTokens_Old(std::string const& line);
};