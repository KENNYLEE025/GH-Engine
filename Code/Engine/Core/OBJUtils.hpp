#pragma once

#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/Vertex.hpp"

#include <string>
#include <vector>

// -----------------------------------------------------------------------------------------------
struct OBJImportOptions
{
	bool m_flipV = true;
	bool m_reverseWinding = false;
	bool m_swapYZ = false;
	bool m_invertX = false;
	bool m_splitByMaterial = false;
	float m_scale = 1.f;
};

// -----------------------------------------------------------------------------------------------
struct OBJVertexIndex
{
	int m_positionIndex = -1;
	int m_uvIndex = -1;
	int m_normalIndex = -1;
};

// -----------------------------------------------------------------------------------------------
struct OBJSubmesh
{
	std::string m_materialName;
	std::vector<VertexPCUTBN> m_verts;
	std::vector<unsigned int> m_indexes;
};

// -----------------------------------------------------------------------------------------------
struct OBJModel
{
	std::string m_materialLibName;
	std::vector<OBJSubmesh> m_submeshes;
};

//-----------------------------------------------------------------------------------------------
class OBJUtils
{
public:
	OBJUtils() = default;
	OBJUtils(OBJImportOptions importOptions);

public:	
	bool			LoadOBJMeshFile(std::string filePath, std::vector<VertexPCUTBN>& out_Verts, std::vector<unsigned int>& out_Indexes);
	bool			LoadOBJModelFile(std::string filePath, OBJModel& out_Model);

private:
	OBJVertexIndex	GetPolygonalFaceElementType(std::string elementType);
	int				GetConvertedOBJIndexToVectorIndex(int objIndex, int vectorSize);
	VertexPCUTBN	GetVertexFromOBJIndexes(OBJVertexIndex const& objIndexes, std::vector<Vec3> const& positions, std::vector<Vec2> const& uvs, std::vector<Vec3> const& normals);
	bool			DoVertsHaveNormals(std::vector<VertexPCUTBN> const& verts);
	Strings			SplitLineIntoTokens(std::string const& line);
	void			DebugValidateTriangleWinding(VertexPCUTBN const& v0, VertexPCUTBN const& v1, VertexPCUTBN const& v2, int triangleIndex);

	OBJSubmesh&		GetOrCreateSubmeshForMaterial(OBJModel& model, std::string const& materialName);
	void			FinalizeOBJMesh(std::vector<VertexPCUTBN>& verts, std::vector<unsigned int>& indexes, std::vector<int> const& smoothingGroupPerTriangle, bool hasCompleteUVs, bool hasCompleteNormals);
	std::string		TrimWhitespace(std::string const& text);
	
	Vec3 ApplyImportOptionsToPosition(Vec3 const& position) const;
	Vec3 ApplyImportOptionsToNormal(Vec3 const& normal) const;
	Vec2 ApplyImportOptionsToUV(Vec2 const& uv) const;

private:
	 OBJImportOptions m_importOptions;

	 int m_numMatching = 0;
	 int m_numReversed = 0;
	 int m_numUnclear = 0;
	 int m_numDegenerate = 0;
};