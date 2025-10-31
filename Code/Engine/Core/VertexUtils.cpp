#include "Engine/Core/VertexUtils.hpp"

#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/Vertex.hpp"
#include "ErrorWarningAssert.hpp"
#include "Engine/Math/OBB2.hpp"
#include "Engine/Math/AABB2.hpp"

//-------------------------------------------------------------------------
void TransformVertexArrayXY3D(int numVerts, Vertex* verts, float scaleXY, float rotationDegreesAboutZ, Vec2 const& translationXY)
{
	Vec2 iBasis = Vec2::MakeFromPolarDegrees(rotationDegreesAboutZ, scaleXY);
	Vec2 jBasis = iBasis.GetRotated90Degrees();
	for (int vertIndex = 0; vertIndex < numVerts; ++vertIndex)
	{
		TransformPositionXY3D(verts[vertIndex].m_position, iBasis, jBasis, translationXY);
	}
}

////TODO
////-------------------------------------------------------------------------
//void AddVertsForDisc2D(std::vector<Vertex>& verts, Vec2 discCenter, float discRadius, Rgba8 color)
//{
//  Render 32 triangles
//	ERROR_AND_DIE("Adding Verts for Disc 2D not implemented yet");
//}
//
////TODO
////-------------------------------------------------------------------------
//void AddVertsForRing2D(std::vector<Vertex>& verts, Vec2 ringCenter, float ringRadius, float thickness, Rgba8 color)
//{
//	  Render 32 triangles

//}

//TODO
//-------------------------------------------------------------------------
void AddVertsForAABB2D(std::vector<Vertex>& verts, AABB2 alignedBox, Rgba8 color)
{
	Vec3 bottomLeft(alignedBox.m_mins.x, alignedBox.m_mins.y, 0.f);
	Vec3 bottomRight(alignedBox.m_maxs.x, alignedBox.m_mins.y, 0.f);
	Vec3 topRight(alignedBox.m_maxs.x, alignedBox.m_maxs.y, 0.f);
	Vec3 topLeft(alignedBox.m_mins.x, alignedBox.m_maxs.y, 0.f);

	verts.push_back(Vertex(bottomLeft, color, Vec2(0.f, 0.f)));
	verts.push_back(Vertex(bottomRight, color, Vec2(1.f, 0.f)));
	verts.push_back(Vertex(topRight, color, Vec2(1.f, 1.f)));

	verts.push_back(Vertex(bottomLeft, color, Vec2(0.f, 0.f)));
	verts.push_back(Vertex(topRight, color, Vec2(1.f, 1.f)));
	verts.push_back(Vertex(topLeft, color, Vec2(0.f, 1.f)));
}

////TODO
////-------------------------------------------------------------------------
//void AddVertsForOBB2D(std::vector<Vertex>& verts, OBB2 orientedBox, Rgba8 color)
//{
//
//}

////TODO
////-------------------------------------------------------------------------
//void AddVertsForCapsule2D(std::vector<Vertex>& verts, Vec2 boneStart, Vec2 boneEnd, float radius, Rgba8 color)
//{
//
//}
//
// 
//TODO
//-------------------------------------------------------------------------
void AddVertsForTriangle2D(std::vector<Vertex>& verts, Vec2 ccw0, Vec2 ccw1, Vec2 ccw2, Rgba8 color)
{
	Vec3 posA = Vec3(ccw0.x, ccw0.y, 0.f);
	Vec3 posB = Vec3(ccw1.x, ccw1.y, 0.f);
	Vec3 posC = Vec3(ccw2.x, ccw2.y, 0.f);

	verts.push_back(Vertex(posA, color, Vec2(0.f, 0.f)));
	verts.push_back(Vertex(posB, color, Vec2(1.0f, 0.0f)));
	verts.push_back(Vertex(posC, color, Vec2(1.f, 1.f)));
}

//TODO
//-------------------------------------------------------------------------
void AddVertsForLineSegment2D(std::vector<Vertex>& verts, Vec2 start, Vec2 end, Vec2 thickness, Rgba8 color)
{
	Vec3 startLeft = Vec3(start.x - thickness.x, start.y + thickness.y, 0.f);
	Vec3 startRight = Vec3(start.x - thickness.x, start.y - thickness.y, 0.f);
	Vec3 endLeft = Vec3(start.x + thickness.x, start.y + thickness.y, 0.f);
	Vec3 endRight = Vec3(start.x + thickness.x, start.y - thickness.y, 0.f);

	verts.push_back(Vertex(startLeft, color, Vec2(0.f, 1.f)));
	verts.push_back(Vertex(startRight, color, Vec2(0.f, 0.f)));
	verts.push_back(Vertex(endRight, color, Vec2(1.f, 0.f)));

	verts.push_back(Vertex(startLeft, color, Vec2(0.f, 1.f)));
	verts.push_back(Vertex(endRight, color, Vec2(1.f, 0.f)));
	verts.push_back(Vertex(endLeft, color, Vec2(1.f, 1.f)));
}