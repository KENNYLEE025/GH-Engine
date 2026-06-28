#pragma once

#include "Engine/Core/Vertex.hpp"

#include <string>
#include <vector>

// -----------------------------------------------------------------------------------------------
struct OBJVertexIndex
{
	int m_positionIndex = -1;
	int m_uvIndex = -1;
	int m_normalIndex = -1;
};

//-----------------------------------------------------------------------------------------------
class OBJUtils
{
public:	
	static bool LoadOBJMeshFile(std::string filePath, std::vector<VertexPCUTBN>& out_Verts, std::vector<unsigned int>& out_Indexes);

private:
	static OBJVertexIndex GetPolygonalFaceElementType(std::string elementType);
	static int GetConvertedOBJIndexToVectorIndex(int objIndex, int vectorSize);
	static bool DoVertsHaveUVs(std::vector<VertexPCUTBN> const& verts);
	static VertexPCUTBN GetVertexFromOBJIndexes(OBJVertexIndex const& objIndexes, std::vector<Vec3> const& positions, std::vector<Vec2> const& uvs, std::vector<Vec3> const& normals);
	static bool DoVertsHaveNormals(std::vector<VertexPCUTBN> const& verts);
};