#pragma once
#include "Engine/Core/Vertex.hpp"

class VertexUtils
{
	void TransformVertexArrayXY3D(int numVerts, Vertex* verts, float scaleXY, float rotationDegreesAboutZ, Vec2 const& translationXY);
};