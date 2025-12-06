#pragma once
#include "Engine/Core/Vertex.hpp"
#include "Engine/Math/AABB2.hpp"
#include <vector>

//-------------------------------------------------------------------------
struct AABB2;
struct OBB2;

//-------------------------------------------------------------------------
void TransformVertexArrayXY3D(int numVerts, Vertex* verts, float scaleXY, float rotationDegreesAboutZ, Vec2 const& translationXY);

//-------------------------------------------------------------------------
void AddVertsForDisc2D(std::vector<Vertex>& verts, Vec2 discCenter, float discRadius, Rgba8 color);
void AddVertsForRing2D(std::vector<Vertex>& verts, Vec2 ringCenter, float ringRadius, float thickness, Rgba8 color);
void AddVertsForAABB2D(std::vector<Vertex>& verts, AABB2 alignedBox, Rgba8 color, AABB2 uvs = AABB2(0.f, 0.f, 1.f, 1.f));
void AddVertsForOBB2D(std::vector<Vertex>& verts, OBB2 orientedBox, Rgba8 color);
void AddVertsForCapsule2D(std::vector<Vertex>& verts, Vec2 boneStart, Vec2 boneEnd, float radius, Rgba8 color);
void AddVertsForTriangle2D(std::vector<Vertex>& verts, Vec2 ccw0, Vec2 ccw1, Vec2 ccw2, Rgba8 color);
void AddVertsForLineSegment2D(std::vector<Vertex>& verts, Vec2 start, Vec2 end, float thickness, Rgba8 color);
void AddVertsForSector2D(std::vector<Vertex>& verts, Vec2 tip, float forwardDegrees, float apertureDegrees, float radius, Rgba8 color);
void AddVertsForInfiniteLine2D(std::vector<Vertex>& verts, Vec2 pointOnLine, Vec2 anotherPointOnLine, float thickness, Rgba8 color);
void AddVertsForArrow2D(std::vector<Vertex>& verts, Vec2 const& start, Vec2 const& end, float thickness, float arrowHeadRadius, Rgba8 color);