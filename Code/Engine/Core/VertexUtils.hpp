#pragma once

class VertexUtils
{
	void TransformVertexArrayXY3D(int numVerts, Vertex* verts, float scaleXY, float rotationDegreesAboutZ, Vec2 const& translationXY);
};