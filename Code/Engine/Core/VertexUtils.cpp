#include "Engine/Core/VertexUtils.hpp"

#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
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

//-------------------------------------------------------------------------
void AddVertsForDisc2D(std::vector<Vertex>& verts, Vec2 discCenter, float discRadius, Rgba8 color)
{
	int numTris = 32;
	float degreesPerSide = 360.f / numTris;
	Vec3 centerPos(discCenter.x, discCenter.y, 0.f);

	for (int sideNum = 0; sideNum < numTris; sideNum++)
	{
		float startDegrees = degreesPerSide * static_cast<float>(sideNum);
		float endDegrees = degreesPerSide * static_cast<float>(sideNum + 1);
		float cosStart = CosDegrees(startDegrees);
		float sinStart = SinDegrees(startDegrees);
		float cosEnd = CosDegrees(endDegrees);
		float sinEnd = SinDegrees(endDegrees);

		Vec3 startPos(discCenter.x + discRadius * cosStart, discCenter.y + discRadius * sinStart, 0.f);
		Vec3 endPos(discCenter.x + discRadius * cosEnd, discCenter.y + discRadius * sinEnd, 0.f);

		verts.push_back(Vertex(centerPos, color, Vec2(0.f, 0.f)));
		verts.push_back(Vertex(startPos, color, Vec2(1.f, 0.f)));
		verts.push_back(Vertex(endPos, color, Vec2(0.f, 1.f)));
	}
}

//-------------------------------------------------------------------------
void AddVertsForRing2D(std::vector<Vertex>& verts, Vec2 ringCenter, float ringRadius, float thickness, Rgba8 color)
{
	  //Render 32 triangles
	int numSides = 32;
	float degreesPerSide = 360.f / numSides;

	float halfThickness = thickness * 0.5f;
	float innerRadius = ringRadius - halfThickness;
	float outerRadius = ringRadius + halfThickness;

	for (int sideNum = 0; sideNum < numSides; sideNum++)
	{
		float startDegrees = degreesPerSide * static_cast<float>(sideNum);
		float endDegrees = degreesPerSide * static_cast<float>(sideNum + 1);
		float cosStart = CosDegrees(startDegrees);
		float sinStart = SinDegrees(startDegrees);
		float cosEnd = CosDegrees(endDegrees);
		float sinEnd = SinDegrees(endDegrees);

		// Compute the inner and outer positions
		Vec3 innerStartPos(ringCenter.x + innerRadius * cosStart, ringCenter.y + innerRadius * sinStart, 0.f);
		Vec3 outerStartPos(ringCenter.x + outerRadius * cosStart, ringCenter.y + outerRadius * sinStart, 0.f);
		Vec3 innerEndPos(ringCenter.x + innerRadius * cosEnd, ringCenter.y + innerRadius * sinEnd, 0.f);
		Vec3 outerEndPos(ringCenter.x + outerRadius * cosEnd, ringCenter.y + outerRadius * sinEnd, 0.f);

		// Add verts to vector
		verts.push_back(Vertex(innerStartPos, color, Vec2(0.f, 0.f)));
		verts.push_back(Vertex(outerStartPos, color, Vec2(1.f, 0.f)));
		verts.push_back(Vertex(innerEndPos, color, Vec2(0.f, 1.f)));

		verts.push_back(Vertex(innerEndPos, color, Vec2(0.f, 1.f)));
		verts.push_back(Vertex(outerStartPos, color, Vec2(1.f, 0.f)));
		verts.push_back(Vertex(outerEndPos, color, Vec2(1.f, 1.f)));
	}
}

//-------------------------------------------------------------------------
void AddVertsForAABB2D(std::vector<Vertex>& verts, AABB2 alignedBox, Rgba8 color, AABB2 uvs)
{
	Vec3 bottomLeft(alignedBox.m_mins.x, alignedBox.m_mins.y, 0.f);
	Vec3 bottomRight(alignedBox.m_maxs.x, alignedBox.m_mins.y, 0.f);
	Vec3 topRight(alignedBox.m_maxs.x, alignedBox.m_maxs.y, 0.f);
	Vec3 topLeft(alignedBox.m_mins.x, alignedBox.m_maxs.y, 0.f);

	verts.push_back(Vertex(bottomLeft, color, Vec2(uvs.m_mins.x, uvs.m_mins.y)));
	verts.push_back(Vertex(bottomRight, color, Vec2(uvs.m_maxs.x, uvs.m_mins.y)));
	verts.push_back(Vertex(topRight, color, Vec2(uvs.m_maxs.x, uvs.m_maxs.y)));

	verts.push_back(Vertex(bottomLeft, color, Vec2(uvs.m_mins.x, uvs.m_mins.y)));
	verts.push_back(Vertex(topRight, color, Vec2(uvs.m_maxs.x, uvs.m_maxs.y)));
	verts.push_back(Vertex(topLeft, color, Vec2(uvs.m_mins.x, uvs.m_maxs.y)));
}

//-------------------------------------------------------------------------
void AddVertsForOBB2D(std::vector<Vertex>& verts, OBB2 orientedBox, Rgba8 color)
{
	// Convert to local space
	Vec2 center = orientedBox.m_center;
	Vec2 iBasis = orientedBox.m_iBasisNormal * orientedBox.m_halfDimensions.x;
	Vec2 jBasis = orientedBox.m_iBasisNormal.GetRotated90Degrees() * orientedBox.m_halfDimensions.y;

	Vec3 bottomLeft(center.x + (-iBasis.x - jBasis.x), center.y + (-iBasis.y - jBasis.y), 0.f);
	Vec3 bottomRight(center.x + (iBasis.x - jBasis.x), center.y + (iBasis.y - jBasis.y), 0.f);
	Vec3 topLeft(center.x + (-iBasis.x + jBasis.x), center.y + (-iBasis.y + jBasis.y), 0.f);
	Vec3 topRight(center.x + (iBasis.x + jBasis.x), center.y + (iBasis.y + jBasis.y), 0.f);

	verts.push_back(Vertex(bottomLeft, color, Vec2(0.f, 0.f)));
	verts.push_back(Vertex(bottomRight, color, Vec2(1.f, 0.f)));
	verts.push_back(Vertex(topRight, color, Vec2(1.f, 1.f)));

	verts.push_back(Vertex(bottomLeft, color, Vec2(0.f, 0.f)));
	verts.push_back(Vertex(topRight, color, Vec2(1.f, 1.f)));
	verts.push_back(Vertex(topLeft, color, Vec2(0.f, 1.f)));
}

//-------------------------------------------------------------------------
void AddVertsForCapsule2D(std::vector<Vertex>& verts, Vec2 boneStart, Vec2 boneEnd, float radius, Rgba8 color)
{
	AddVertsForLineSegment2D(verts, boneStart, boneEnd, radius, color);
	
	Vec2 direction = (boneEnd - boneStart).GetNormalized();
	float forwardDegrees = Atan2Degrees(direction.y, direction.x);

	AddVertsForSector2D(verts, boneEnd, forwardDegrees, 180.f, radius, color);
	AddVertsForSector2D(verts, boneStart, forwardDegrees + 180.f, 180.f, radius, color);
}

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

//-------------------------------------------------------------------------
void AddVertsForLineSegment2D(std::vector<Vertex>& verts, Vec2 start, Vec2 end, float thickness, Rgba8 color)
{

	Vec2 forward = (end - start).GetNormalized();
	Vec2 left = forward.GetRotated90Degrees();

	Vec2 startLeftPos = start + left * thickness;
	Vec2 startRightPos = start - left * thickness;
	Vec2 endLeftPos = end + left * thickness;
	Vec2 endRightPos = end - left * thickness;
	
	Vec3 startLeftVert = Vec3(startLeftPos.x, startLeftPos.y, 0.f);
	Vec3 startRightVert = Vec3(startRightPos.x, startRightPos.y, 0.f);
	Vec3 endLeftVert = Vec3(endLeftPos.x, endLeftPos.y, 0.f);
	Vec3 endRightVert = Vec3(endRightPos.x, endRightPos.y, 0.f);

	verts.push_back(Vertex(startLeftVert, color, Vec2(0.f, 1.f)));
	verts.push_back(Vertex(startRightVert, color, Vec2(0.f, 0.f)));
	verts.push_back(Vertex(endRightVert, color, Vec2(1.f, 0.f)));

	verts.push_back(Vertex(startLeftVert, color, Vec2(0.f, 1.f)));
	verts.push_back(Vertex(endRightVert, color, Vec2(1.f, 0.f)));
	verts.push_back(Vertex(endLeftVert, color, Vec2(1.f, 1.f)));
}

//-------------------------------------------------------------------------
void AddVertsForInfiniteLine2D(std::vector<Vertex>& verts, Vec2 pointOnLine, Vec2 anotherPointOnLine, float thickness, Rgba8 color)
{
	Vec2 direction = (anotherPointOnLine - pointOnLine).GetNormalized();
	float scale = 10000.f;
	Vec2 start = pointOnLine - direction * scale;
	Vec2 end = pointOnLine + direction * scale;
	AddVertsForLineSegment2D(verts, start, end, thickness, color);
}

//-------------------------------------------------------------------------
void AddVertsForArrow2D(std::vector<Vertex>& verts, Vec2 const& start, Vec2 const& end, float thickness, float arrowHeadRadius, Rgba8 color)
{
	Vec2 forward = (end - start).GetNormalized();
	Vec2 left(-1.f * forward.y, forward.x);
	Vec2 leftWingDisplacement = (left - forward).GetNormalized() * arrowHeadRadius;
	Vec2 rightWingDisplacement = ((-1.f * left) - forward).GetNormalized() * arrowHeadRadius;
	Vec2 leftWingTipPosition = end + leftWingDisplacement;
	Vec2 rightWingTipPosition = end + rightWingDisplacement; 

	AddVertsForLineSegment2D(verts, start, end, thickness, color);
	AddVertsForLineSegment2D(verts, leftWingTipPosition, end, thickness, color);
	AddVertsForLineSegment2D(verts, rightWingTipPosition, end, thickness, color);
}

//-------------------------------------------------------------------------
void AddVertsForSector2D(std::vector<Vertex>& verts, Vec2 tip, float forwardDegrees, float apertureDegrees, float radius, Rgba8 color)
{
	int numSides = 16;
	float halfAperture = apertureDegrees * 0.5f;
	float degreesPerSide = apertureDegrees / static_cast<float>(numSides);

	for (int sideNum = 0; sideNum < numSides; sideNum++)
	{
		float startDegrees = forwardDegrees - halfAperture + degreesPerSide * static_cast<float>(sideNum);
		float endDegrees = forwardDegrees - halfAperture + degreesPerSide * static_cast<float>(sideNum + 1);

		float cosStart = CosDegrees(startDegrees);
		float sinStart = SinDegrees(startDegrees);
		float cosEnd = CosDegrees(endDegrees);
		float sinEnd = SinDegrees(endDegrees);

		Vec3 tipPos(tip.x, tip.y, 0.f);
		Vec3 startPos(tip.x + (radius * cosStart), tip.y + (radius * sinStart), 0.f);
		Vec3 endPos(tip.x + (radius * cosEnd), tip.y + (radius * sinEnd), 0.f);

		verts.push_back(Vertex(tipPos, color, Vec2(0.f, 0.f)));
		verts.push_back(Vertex(startPos, color, Vec2(1.f, 0.f)));
		verts.push_back(Vertex(endPos, color, Vec2(0.f, 1.f)));
	}
}