#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/VertexUtils.hpp"

void TransformVertexArrayXY3D(int numVerts, Vertex* verts, float scaleXY, float rotationDegreesAboutZ, Vec2 const& translationXY)
{
	Vec2 iBasis = Vec2::MakeFromPolarDegrees(rotationDegreesAboutZ, scaleXY);
	Vec2 jBasis = iBasis.GetRotated90Degrees();
	for (int vertIndex = 0; vertIndex < numVerts; ++vertIndex)
	{
		TransformPositionXY3D(verts[vertIndex].m_position, iBasis, jBasis, translationXY);
	}
}