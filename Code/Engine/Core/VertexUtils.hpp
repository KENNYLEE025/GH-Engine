#pragma once
#include "Engine/Core/Vertex.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/Mat44.hpp"

#include <vector>

//-------------------------------------------------------------------------
struct AABB2;
struct AABB3;
struct OBB2;
struct OBB3;
struct Plane3;

// Transformation Utilties --------------------------------------------------------------------
void TransformVertexArrayXY3D		(int numVerts, Vertex* verts, float scaleXY, float rotationDegreesAboutZ, Vec2 const& translationXY);
void TransformVertexArray3D			(std::vector<Vertex>& verts, const Mat44& transform);
void TransformVertexArrayXY3D		(int numVerts, VertexPCUTBN* verts, float scaleXY, float rotationDegreesAboutZ, Vec2 const& translationXY);
void TransformVertexArray3D			(std::vector<VertexPCUTBN>& verts, const Mat44& transform);

// 2D Bounds Helper Functions -------------------------------------------------------------------------
AABB2 GetVertexBounds2D			(const std::vector<Vertex>& verts);

void AddVertsForQuad3D(std::vector<Vertex>& verts, const Vec2& bottomLeft, const Vec2& bottomRight, const Vec2& topRight, const Vec2& topLeft, const Rgba8& color, const AABB2& UVs);

// 2D Verts Utilities -------------------------------------------------------------------------
void AddVertsForDisc2D				(std::vector<Vertex>& verts, Vec2 discCenter, float discRadius, Rgba8 color);
void AddVertsForRing2D				(std::vector<Vertex>& verts, Vec2 ringCenter, float ringRadius, float thickness, Rgba8 color);
void AddVertsForAABB2D				(std::vector<Vertex>& verts, AABB2 alignedBox, Rgba8 color, AABB2 uvs = AABB2(0.f, 0.f, 1.f, 1.f));
void AddVertsForOBB2D				(std::vector<Vertex>& verts, OBB2 orientedBox, Rgba8 color);
void AddVertsForCapsule2D			(std::vector<Vertex>& verts, Vec2 boneStart, Vec2 boneEnd, float radius, Rgba8 color);
void AddVertsForTriangle2D			(std::vector<Vertex>& verts, Vec2 ccw0, Vec2 ccw1, Vec2 ccw2, Rgba8 color);
void AddVertsForLineSegment2D		(std::vector<Vertex>& verts, Vec2 start, Vec2 end, float thickness, Rgba8 color);
void AddVertsForSector2D			(std::vector<Vertex>& verts, Vec2 tip, float forwardDegrees, float apertureDegrees, float radius, Rgba8 color);
void AddVertsForInfiniteLine2D		(std::vector<Vertex>& verts, Vec2 pointOnLine, Vec2 anotherPointOnLine, float thickness, Rgba8 color);
void AddVertsForArrow2D				(std::vector<Vertex>& verts, Vec2 const& start, Vec2 const& end, float thickness, float arrowHeadRadius, Rgba8 color);


// 3D Verts Utilities -------------------------------------------------------------------------
void AddVertsForBillboardQuad3D		(std::vector<Vertex>& verts, Vec2 const& size, Vec2 const& pivot, AABB2 const& uvs, Rgba8 const& color);
void AddVertsForQuad3D				(std::vector<Vertex>& verts, const Vec3& bottomLeft, const Vec3& bottomRight, const Vec3& topRight, const Vec3& topLeft, const Rgba8& singleColor = Rgba8::WHITE, const AABB2& UVs = AABB2::ZERO_TO_ONE);
void AddVertsForQuad3D				(std::vector<Vertex>& verts, std::vector<unsigned int>& indexes, const Vec3& bottomLeft, const Vec3& bottomRight, const Vec3& topRight, const Vec3& topLeft, const Rgba8& singleColor = Rgba8::WHITE, const AABB2& UVs = AABB2::ZERO_TO_ONE);
void AddVertsForQuad3D				(std::vector<Vertex>& verts, Vec3 const& bottomLeft, Vec3 const& bottomRight, Vec3 const& topRight, Vec3 const& topLeft, Rgba8 const& color, Vec2 const& uvBottomLeft, Vec2 const& uvBottomRight, Vec2 const& uvTopRight, Vec2 const& uvTopLeft);
void AddVertsForAABB3D				(std::vector<Vertex>& verts, const AABB3& bounds, const Rgba8& colors = Rgba8::WHITE, const AABB2& UVs = AABB2::ZERO_TO_ONE);
void AddVertsForSphere3D			(std::vector<Vertex>& verts, const Vec3& center, float radius, const Rgba8& color = Rgba8::WHITE, const AABB2& UVs = AABB2::ZERO_TO_ONE, int numSlices = 32, int numStacks = 16);
void AddVertsForCylinder3D			(std::vector<Vertex>& verts, const Vec3& start, const Vec3& end, float radius, const Rgba8& color = Rgba8::WHITE, const AABB2& UVs = AABB2::ZERO_TO_ONE, int numSlices = 32);
void AddVertsForCone3D				(std::vector<Vertex>& verts, const Vec3& start, const Vec3& end, float radius, const Rgba8& color = Rgba8::WHITE, const AABB2& UVs = AABB2::ZERO_TO_ONE, int numSlices = 32);
void AddVertsForOBB3D				(std::vector<Vertex>& verts, OBB3 orientedBox, Rgba8 color = Rgba8::WHITE);
void AddVertsForPlane3D				(std::vector<Vertex>& verts, Plane3 const& plane, Rgba8 color = Rgba8::WHITE);
void AddVertsForPlane3D				(std::vector<Vertex>& verts, Plane3 const& plane, float size, Rgba8 color = Rgba8::WHITE);
void AddVertsForPlane3DGrid			(std::vector<Vertex>& verts, Plane3 const& plane, float size, float spacing, float lineRadius, Rgba8 color);							// Default: 100x100
void AddVertsForArrow3D				(std::vector<Vertex>& verts, Vec3 const& start, Vec3 const& end, float radius, Rgba8 const& color = Rgba8::WHITE, int numSlices = 32);


// -----------------------------------------------------------------------------------------------
// 3D Verts Utilities  - VertexPCUTBN Only -------------------------------------------------------
void AddVertsForBillboardQuad3D		(std::vector<VertexPCUTBN>& verts, Vec3 const& p0, Vec3 const& p1, Vec3 const& p2, Vec3 const& p3, Rgba8 const& color, AABB2 const& uvs);
void AddVertsForQuad3D				(std::vector<VertexPCUTBN>& verts, const Vec3& bottomLeft, const Vec3& bottomRight, const Vec3& topRight, const Vec3& topLeft, const Rgba8& singleColor = Rgba8::WHITE, const AABB2& UVs = AABB2::ZERO_TO_ONE);
void AddVertsForQuad3D				(std::vector<VertexPCUTBN>& verts, Vec3 const& bottomLeft, Vec3 const& bottomRight, Vec3 const& topRight, Vec3 const& topLeft, Rgba8 const& color, Vec2 const& uvBottomLeft, Vec2 const& uvBottomRight, Vec2 const& uvTopRight, Vec2 const& uvTopLeft);
void AddVertsForAABB3D				(std::vector<VertexPCUTBN>& verts, const AABB3& bounds, const Rgba8& colors = Rgba8::WHITE, const AABB2& UVs = AABB2::ZERO_TO_ONE);
void AddVertsForSphere3D			(std::vector<VertexPCUTBN>& verts, const Vec3& center, float radius, const Rgba8& color = Rgba8::WHITE, const AABB2& UVs = AABB2::ZERO_TO_ONE, int numSlices = 32, int numStacks = 16);
void AddVertsForCylinder3D			(std::vector<VertexPCUTBN>& verts, const Vec3& start, const Vec3& end, float radius, const Rgba8& color = Rgba8::WHITE, const AABB2& UVs = AABB2::ZERO_TO_ONE, int numSlices = 32);
void AddVertsForCone3D				(std::vector<VertexPCUTBN>& verts, const Vec3& start, const Vec3& end, float radius, const Rgba8& color = Rgba8::WHITE, const AABB2& UVs = AABB2::ZERO_TO_ONE, int numSlices = 32);
void AddVertsForOBB3D				(std::vector<VertexPCUTBN>& verts, OBB3 orientedBox, Rgba8 color = Rgba8::WHITE);
void AddVertsForPlane3D				(std::vector<VertexPCUTBN>& verts, Plane3 const& plane, Rgba8 color = Rgba8::WHITE);
void AddVertsForPlane3D				(std::vector<VertexPCUTBN>& verts, Plane3 const& plane, float size, Rgba8 color = Rgba8::WHITE);
void AddVertsForPlane3DGrid			(std::vector<VertexPCUTBN>& verts, Plane3 const& plane, float size, float spacing, float lineRadius, Rgba8 color = Rgba8::WHITE);							// Default: 100x100
void AddVertsForArrow3D				(std::vector<VertexPCUTBN>& verts, Vec3 const& start, Vec3 const& end, float radius, Rgba8 const& color = Rgba8::WHITE, int numSlices = 32);


// 3D Verts Utilities  - VertexPCUTBN + Indices -------------------------------------------------------
void AddVertsForQuad3D				(std::vector<VertexPCUTBN>& verts, std::vector<unsigned int>& indexes, const Vec3& bottomLeft, const Vec3& bottomRight, const Vec3& topRight, const Vec3& topLeft, const Rgba8& singleColor = Rgba8::WHITE, const AABB2& UVs = AABB2::ZERO_TO_ONE);
void AddVertsForQuad3D				(std::vector<VertexPCUTBN>& verts, std::vector<unsigned int>& indices, Vec3 const& bottomLeft, Vec3 const& bottomRight, Vec3 const& topRight, Vec3 const& topLeft, Rgba8 const& color, Vec2 const& uvBottomLeft, Vec2 const& uvBottomRight, Vec2 const& uvTopRight, Vec2 const& uvTopLeft);
void AddVertsForTriangle3D			(std::vector<VertexPCUTBN>& verts, std::vector<unsigned int>& indices, Vec3 const& p0, Vec3 const& p1, Vec3 const& p2, Rgba8 const& color, Vec2 const& uv0, Vec2 const& uv1, Vec2 const& uv2);
void AddVertsForAABB3D				(std::vector<VertexPCUTBN>& verts, std::vector<unsigned int>& indices, const AABB3& bounds, const Rgba8& colors = Rgba8::WHITE, const AABB2& UVs = AABB2::ZERO_TO_ONE);
void AddVertsForSphere3D			(std::vector<VertexPCUTBN>& verts, std::vector<unsigned int>& indices, const Vec3& center, float radius, const Rgba8& color = Rgba8::WHITE, const AABB2& UVs = AABB2::ZERO_TO_ONE, int numSlices = 32, int numStacks = 16);
void AddVertsForCylinder3D			(std::vector<VertexPCUTBN>& verts, std::vector<unsigned int>& indices, const Vec3& start, const Vec3& end, float radius, const Rgba8& color = Rgba8::WHITE, const AABB2& UVs = AABB2::ZERO_TO_ONE, int numSlices = 32);
void AddVertsForCone3D				(std::vector<VertexPCUTBN>& verts, std::vector<unsigned int>& indices, const Vec3& start, const Vec3& end, float radius, const Rgba8& color = Rgba8::WHITE, const AABB2& UVs = AABB2::ZERO_TO_ONE, int numSlices = 32);
void AddVertsForOBB3D				(std::vector<VertexPCUTBN>& verts, std::vector<unsigned int>& indices, OBB3 orientedBox, Rgba8 color = Rgba8::WHITE);
void AddVertsForArrow3D				(std::vector<VertexPCUTBN>& verts, std::vector<unsigned int>& indices, Vec3 const& start, Vec3 const& end, float radius, Rgba8 const& color = Rgba8::WHITE, int numSlices = 32);


// OBJ Utilities-------------------------------------------------------
void GenerateNormalsPerSurface(std::vector<VertexPCUTBN>& verts);
void GenerateNormalsPerVertex(std::vector<VertexPCUTBN>& verts);
void GenerateNormalsFromSmoothingGroups(std::vector<VertexPCUTBN>& verts, std::vector<unsigned int> const& indexes, std::vector<int> smoothingGroup);
void Indexify(std::vector<VertexPCUTBN>& verts, std::vector<unsigned int>& indexes);
void GenerateTangentsFromUVs(std::vector<VertexPCUTBN>& verts, std::vector<unsigned int>& indexes);
void GenerateTangentsArbitrary(std::vector<VertexPCUTBN>& verts, std::vector<unsigned int>& indexes);

bool IsVertexPCUTBNEqual(VertexPCUTBN compareA, VertexPCUTBN compareB);