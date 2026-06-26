#pragma once

#include "Engine/Core/Vertex.hpp"

#include <string>
#include <vector>

//-----------------------------------------------------------------------------------------------
class OBJUtils
{
public:	
	static bool LoadOBJMeshFile(std::string filePath, std::vector<VertexPCUTBN>& out_Verts, std::vector<unsigned int>& out_Indexes);

};