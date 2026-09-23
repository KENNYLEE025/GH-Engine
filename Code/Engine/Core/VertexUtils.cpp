#include "VertexUtils.hpp"
#include "Engine/Core/VertexUtils.hpp"

#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/AABB3.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/OBB2.hpp"
#include "Engine/Math/OBB3.hpp"
#include "Engine/Math/Plane3.hpp"
#include "Engine/Math/Vec3.hpp"

//--------------------------------------------------------------------------------------------------------------------------------------------------
void TransformVertexArrayXY3D(int numVerts, Vertex* verts, float scaleXY, float rotationDegreesAboutZ, Vec2 const& translationXY)
{
	Vec2 iBasis = Vec2::MakeFromPolarDegrees(rotationDegreesAboutZ, scaleXY);
	Vec2 jBasis = iBasis.GetRotated90Degrees();
	for (int vertIndex = 0; vertIndex < numVerts; vertIndex++)
	{
		TransformPositionXY3D(verts[vertIndex].m_position, iBasis, jBasis, translationXY);
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void TransformVertexArray3D(std::vector<Vertex>& verts, const Mat44& transform)
{
	for (int vertIndex = 0; vertIndex < (int)verts.size(); vertIndex++)
	{
		verts[vertIndex].m_position = transform.TransformPosition3D(verts[vertIndex].m_position);
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void TransformVertexArrayXY3D(int numVerts, VertexPCUTBN* verts, float scaleXY, float rotationDegreesAboutZ, Vec2 const& translationXY)
{
	Vec2 iBasis = Vec2::MakeFromPolarDegrees(rotationDegreesAboutZ, scaleXY);
	Vec2 jBasis = iBasis.GetRotated90Degrees();
	for (int vertIndex = 0; vertIndex < numVerts; vertIndex++)
	{
		TransformPositionXY3D(verts[vertIndex].m_position, iBasis, jBasis, translationXY);
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void TransformVertexArray3D(std::vector<VertexPCUTBN>& verts, const Mat44& transform)
{
	for (int vertIndex = 0; vertIndex < (int)verts.size(); vertIndex++)
	{
		verts[vertIndex].m_position = transform.TransformPosition3D(verts[vertIndex].m_position);
	
		verts[vertIndex].m_tangent = transform.TransformVectorQuantity3D(verts[vertIndex].m_tangent).GetNormalized();
		verts[vertIndex].m_bitangent = transform.TransformVectorQuantity3D(verts[vertIndex].m_bitangent).GetNormalized();
		verts[vertIndex].m_normal = transform.TransformVectorQuantity3D(verts[vertIndex].m_normal).GetNormalized();
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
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

//--------------------------------------------------------------------------------------------------------------------------------------------------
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

//--------------------------------------------------------------------------------------------------------------------------------------------------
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

//--------------------------------------------------------------------------------------------------------------------------------------------------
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

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForCapsule2D(std::vector<Vertex>& verts, Vec2 boneStart, Vec2 boneEnd, float radius, Rgba8 color)
{
	AddVertsForLineSegment2D(verts, boneStart, boneEnd, radius, color);
	
	Vec2 direction = (boneEnd - boneStart).GetNormalized();
	float forwardDegrees = Atan2Degrees(direction.y, direction.x);

	AddVertsForSector2D(verts, boneEnd, forwardDegrees, 180.f, radius, color);
	AddVertsForSector2D(verts, boneStart, forwardDegrees + 180.f, 180.f, radius, color);
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForTriangle2D(std::vector<Vertex>& verts, Vec2 ccw0, Vec2 ccw1, Vec2 ccw2, Rgba8 color)
{
	Vec3 posA = Vec3(ccw0.x, ccw0.y, 0.f);
	Vec3 posB = Vec3(ccw1.x, ccw1.y, 0.f);
	Vec3 posC = Vec3(ccw2.x, ccw2.y, 0.f);

	verts.push_back(Vertex(posA, color, Vec2(0.f, 0.f)));
	verts.push_back(Vertex(posB, color, Vec2(1.0f, 0.0f)));
	verts.push_back(Vertex(posC, color, Vec2(1.f, 1.f)));
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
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

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForInfiniteLine2D(std::vector<Vertex>& verts, Vec2 pointOnLine, Vec2 anotherPointOnLine, float thickness, Rgba8 color)
{
	Vec2 direction = (anotherPointOnLine - pointOnLine).GetNormalized();
	float scale = 10000.f;
	Vec2 start = pointOnLine - direction * scale;
	Vec2 end = pointOnLine + direction * scale;
	AddVertsForLineSegment2D(verts, start, end, thickness, color);
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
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

//--------------------------------------------------------------------------------------------------------------------------------------------------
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

//--------------------------------------------------------------------------------------------------------------------------------------------------
AABB2 GetVertexBounds2D(const std::vector<Vertex>& verts)
{
	if (verts.empty())
	{
		return AABB2(Vec2(0.f, 0.f), Vec2(0.f, 0.f));
	}

	float minX = verts[0].m_position.x;
	float minY = verts[0].m_position.y;
	float maxX = verts[0].m_position.x;
	float maxY = verts[0].m_position.y;

	for (int i = 1; i < (int)verts.size(); ++i)
	{
		float x = verts[i].m_position.x;
		float y = verts[i].m_position.y;

		if (x < minX)
		{
			minX = x;
		}
		if (y < minY)
		{
			minY = y;
		}
		if (x > maxX)
		{
			maxX = x;
		}
		if (y > maxY)
		{
			maxY = y;
		}
	}

	return AABB2(Vec2(minX, minY), Vec2(maxX, maxY));
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForQuad3D(std::vector<Vertex>& verts, const Vec2& bottomLeft, const Vec2& bottomRight, const Vec2& topRight, const Vec2& topLeft, const Rgba8& color, const AABB2& UVs)
{
	// verts.push_back(Vertex(topLeft, color, Vec2(UVs.m_mins.x, UVs.m_maxs.y));
	// verts.push_back(Vertex(bottomLeft, color, Vec2(UVs.m_mins.x, UVs.m_mins.y));
	// verts.push_back(Vertex(bottomRight, color, Vec2(UVs.m_maxs.x, UVs.m_mins.y));
	// 
	// verts.push_back(Vertex(topRight, color, Vec2(UVs.m_maxs.x, UVs.m_maxs.y));
	// verts.push_back(Vertex(topLeft, color, Vec2(UVs.m_mins.x, UVs.m_maxs.y));
	// verts.push_back(Vertex(bottomRight, color, Vec2(UVs.m_maxs.x, UVs.m_mins.y));
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForQuad3D(std::vector<Vertex>& verts, const Vec3& bottomLeft, const Vec3& bottomRight, const Vec3& topRight, const Vec3& topLeft, const Rgba8& color, const AABB2& UVs)
{
	verts.push_back(Vertex(topLeft, color, Vec2(UVs.m_mins.x, UVs.m_maxs.y)));
	verts.push_back(Vertex(bottomLeft, color, Vec2(UVs.m_mins.x, UVs.m_mins.y)));
	verts.push_back(Vertex(bottomRight, color, Vec2(UVs.m_maxs.x, UVs.m_mins.y)));

	verts.push_back(Vertex(topRight, color, Vec2(UVs.m_maxs.x, UVs.m_maxs.y)));
	verts.push_back(Vertex(topLeft, color, Vec2(UVs.m_mins.x, UVs.m_maxs.y)));
	verts.push_back(Vertex(bottomRight, color, Vec2(UVs.m_maxs.x, UVs.m_mins.y)));
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForQuad3D(std::vector<Vertex>& verts, std::vector<unsigned int>& indexes, const Vec3& bottomLeft, const Vec3& bottomRight, const Vec3& topRight, const Vec3& topLeft, const Rgba8& color, const AABB2& UVs)
{
	indexes;

	verts.push_back(Vertex(topLeft, color, Vec2(UVs.m_mins.x, UVs.m_maxs.y)));
	verts.push_back(Vertex(bottomLeft, color, Vec2(UVs.m_mins.x, UVs.m_mins.y)));
	verts.push_back(Vertex(bottomRight, color, Vec2(UVs.m_maxs.x, UVs.m_mins.y)));

	verts.push_back(Vertex(topRight, color, Vec2(UVs.m_maxs.x, UVs.m_maxs.y)));
	verts.push_back(Vertex(topLeft, color, Vec2(UVs.m_mins.x, UVs.m_maxs.y)));
	verts.push_back(Vertex(bottomRight, color, Vec2(UVs.m_maxs.x, UVs.m_mins.y)));
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForSphere3D(std::vector<Vertex>& verts, const Vec3& center, float radius, const Rgba8& color, [[maybe_unused]] const AABB2& UVs, int numSlices, int numStacks)
{
	if (numSlices < 3 || numStacks < 2 || radius <= 0.f)
	{
		return;
	}

	float degreesPerStack = 180.f / (float)numStacks;
	float degreesPerSlice = 360.f / (float)numSlices;

	for (int stackIndex = 0; stackIndex < numStacks; stackIndex++)
	{
		for (int sliceIndex = 0; sliceIndex < numSlices; sliceIndex++)
		{
			float pitchBottom = stackIndex * degreesPerStack;
			float pitchTop = (stackIndex + 1) * degreesPerStack;
			float yawLeft = sliceIndex * degreesPerSlice;
			float yawRight = (sliceIndex + 1) * degreesPerSlice;

			Vec3 bottomLeft = center + Vec3::MakeFromPolarDegrees(pitchBottom, yawLeft, radius);
			Vec3 bottomRight = center + Vec3::MakeFromPolarDegrees(pitchBottom, yawRight, radius);
			Vec3 topRight = center + Vec3::MakeFromPolarDegrees(pitchTop, yawRight, radius);
			Vec3 topLeft = center + Vec3::MakeFromPolarDegrees(pitchTop, yawLeft, radius);
			
			
			float bottomV = 1.f - (float)stackIndex / (float)numStacks;
			float topV = 1.f - (float)(stackIndex + 1) / (float)numStacks;
			float leftU = (float)sliceIndex / (float)numSlices;
			float rightU = (float)(sliceIndex + 1) / (float)numSlices;

			verts.push_back(Vertex(bottomLeft, color, Vec2(leftU, bottomV)));
			verts.push_back(Vertex(topRight, color, Vec2(rightU, topV)));
			verts.push_back(Vertex(bottomRight, color, Vec2(rightU, bottomV)));

			verts.push_back(Vertex(bottomLeft, color, Vec2(leftU, bottomV)));
			verts.push_back(Vertex(topLeft, color, Vec2(leftU, topV)));
			verts.push_back(Vertex(topRight, color, Vec2(rightU, topV)));
		}
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForCylinder3D(std::vector<Vertex>& verts, const Vec3& start, const Vec3& end, float radius, const Rgba8& color, const AABB2& UVs, int numSlices)
{
	if (numSlices < 3 || radius <= 0.f)		return;

	Vec3 axis = end - start;
	float height = axis.GetLength();

	if (height <= 0.f)	return;

	Vec3 I = axis / height;

	// Reference axis to determine if I is nearly parallel to the world Z-axis
	Vec3 referenceAxis;
	if (fabsf(I.z) < 0.999f)
	{
		referenceAxis = Vec3(0.f, 0.f, 1.f);	
	}
	else
	{
		referenceAxis = Vec3(0.f, 1.f, 0.f);
	}

	Vec3 J = CrossProduct3D(referenceAxis, I).GetNormalized();
	Vec3 K = CrossProduct3D(I, J);

	Vec3 bottomCenter = start;
	Vec3 topCenter = end; 

	float degreesPerSlice = 360.f / (float)numSlices;

	for (int sliceCount = 0; sliceCount < numSlices; sliceCount++)
	{
		float theta0 = degreesPerSlice * (float)sliceCount;
		float theta1 = degreesPerSlice * (float)(sliceCount + 1);

		float cos0 = CosDegrees(theta0);
		float sin0 = SinDegrees(theta0);
		float cos1 = CosDegrees(theta1);
		float sin1 = SinDegrees(theta1);

		Vec3 left = (J * (radius * CosDegrees(theta0))) + (K * (radius * SinDegrees(theta0)));
		Vec3 right = (J * (radius * CosDegrees(theta1))) + (K * (radius * SinDegrees(theta1)));

		Vec3 bottomLeft = bottomCenter + left;
		Vec3 bottomRight = bottomCenter + right;
		Vec3 topLeft = topCenter + left;
		Vec3 topRight = topCenter + right;

		// Cap UVs: radial mapping into [0,1]
		Vec2 centerUV = Vec2(0.5f * (UVs.m_mins.x + UVs.m_maxs.x), 0.5f * (UVs.m_mins.y + UVs.m_maxs.y));
		Vec2 bottomLeftUV(RangeMapClamped(cos0, -1.f, 1.f, UVs.m_mins.x, UVs.m_maxs.x), RangeMapClamped(-sin0, -1.f, 1.f, UVs.m_mins.y, UVs.m_maxs.y));
		Vec2 bottomRightUV(RangeMapClamped(cos1, -1.f, 1.f, UVs.m_mins.x, UVs.m_maxs.x), RangeMapClamped(-sin1, -1.f, 1.f, UVs.m_mins.y, UVs.m_maxs.y));
		Vec2 topLeftUV(RangeMapClamped(cos0, -1.f, 1.f, UVs.m_mins.x, UVs.m_maxs.x), RangeMapClamped(sin0, -1.f, 1.f, UVs.m_mins.y, UVs.m_maxs.y));
		Vec2 topRightUV(RangeMapClamped(cos1, -1.f, 1.f, UVs.m_mins.x, UVs.m_maxs.x), RangeMapClamped(sin1, -1.f, 1.f, UVs.m_mins.y, UVs.m_maxs.y));

		// Side UVs: wrap once around the cylinder
		float u0 = RangeMapClamped((float)sliceCount, 0.f, (float)numSlices, UVs.m_mins.x, UVs.m_maxs.x);
		float u1 = RangeMapClamped((float)(sliceCount + 1), 0.f, (float)numSlices, UVs.m_mins.x, UVs.m_maxs.x);

		float vBottom = UVs.m_mins.y;
		float vTop = UVs.m_maxs.y;

		// --- Bottom cylinder cap
		verts.push_back(Vertex(bottomCenter, color, centerUV));
		verts.push_back(Vertex(bottomRight, color, bottomRightUV));
		verts.push_back(Vertex(bottomLeft, color, bottomLeftUV));

		// --- Cylinder sides 
		verts.push_back(Vertex(bottomLeft, color, Vec2(u0, vBottom)));
		verts.push_back(Vertex(bottomRight, color, Vec2(u1, vBottom)));
		verts.push_back(Vertex(topRight, color, Vec2(u1, vTop)));

		verts.push_back(Vertex(bottomLeft, color, Vec2(u0, vBottom)));
		verts.push_back(Vertex(topRight, color, Vec2(u1, vTop)));
		verts.push_back(Vertex(topLeft, color, Vec2(u0, vTop)));

		// --- Top cylinder cap
		verts.push_back(Vertex(topCenter, color, centerUV));
		verts.push_back(Vertex(topLeft, color, topLeftUV));
		verts.push_back(Vertex(topRight, color, topRightUV));
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForCone3D(std::vector<Vertex>& verts, const Vec3& start, const Vec3& end, float radius, const Rgba8& color, const AABB2& UVs, int numSlices)
{
	if (radius <= 0.f || numSlices < 3)	return;

	Vec3 axis = end - start;
	float height = axis.GetLength();

	Vec3 I = axis / height;
	
	Vec3 referenceAxis;
	if (fabsf(I.z) < 0.999f)
	{
		referenceAxis = Vec3(0.f, 0.f, 1.f);
	}
	else
	{
		referenceAxis = Vec3(0.f, 1.f, 0.f);
	}

	Vec3 J = CrossProduct3D(referenceAxis, I).GetNormalized();
	Vec3 K = CrossProduct3D(I, J);

	Vec3 bottomCenter = start;
	Vec3 tip = end;

	float degreesPerSlice = 360.f / (float)numSlices;

	for (int i = 0; i < numSlices; i++)
	{
		float theta0 = degreesPerSlice * (float)i;
		float theta1 = degreesPerSlice * (float)(i + 1);

		Vec3 left = (J * (radius * CosDegrees(theta0))) + (K * (radius * SinDegrees(theta0)));
		Vec3 right = (J * (radius * CosDegrees(theta1))) + (K * (radius * SinDegrees(theta1)));

		Vec3 bottomLeft = bottomCenter + left;
		Vec3 bottomRight = bottomCenter + right;

		// Base cap (triangle fan)
		verts.push_back(Vertex(bottomCenter, color, Vec2(UVs.m_mins.x, UVs.m_mins.y)));
		verts.push_back(Vertex(bottomRight, color, Vec2(UVs.m_maxs.x, UVs.m_mins.y)));
		verts.push_back(Vertex(bottomLeft, color, Vec2(UVs.m_mins.x, UVs.m_mins.y)));

		// Side triangle (connect base edge to tip)
		// Winding chosen to generally face outward for a right-handed basis
		verts.push_back(Vertex(tip, color, Vec2(UVs.m_mins.x, UVs.m_maxs.y)));
		verts.push_back(Vertex(bottomLeft, color, Vec2(UVs.m_mins.x, UVs.m_mins.y)));
		verts.push_back(Vertex(bottomRight, color, Vec2(UVs.m_maxs.x, UVs.m_mins.y)));
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForOBB3D(std::vector<Vertex>& verts, OBB3 orientedBox, Rgba8 color)
{
	Vec3 center = orientedBox.m_center;
	Vec3 iBasis = orientedBox.m_iBasisNormal * orientedBox.m_halfDimensions.x;
	Vec3 jBasis = orientedBox.m_jBasisNormal * orientedBox.m_halfDimensions.y;
	Vec3 kBasis = orientedBox.m_kBasisNormal * orientedBox.m_halfDimensions.z;

	Vec3 c000 = center - iBasis - jBasis - kBasis;		// (-I, -J, -K)
	Vec3 c001 = center - iBasis - jBasis + kBasis;		// (-I, -J, +K)
	Vec3 c010 = center - iBasis + jBasis - kBasis;		// (-I, +J, -K)
	Vec3 c011 = center - iBasis + jBasis + kBasis;		// (-I, +J, +K)

	Vec3 c100 = center + iBasis - jBasis - kBasis;		// (+I, -J, -K)
	Vec3 c101 = center + iBasis - jBasis + kBasis;		// (+I, -J, +K)
	Vec3 c110 = center + iBasis + jBasis - kBasis;		// (+I, +J, -K)
	Vec3 c111 = center + iBasis + jBasis + kBasis;		// (+I, +J, +K)

	Vec2 uvBottomLeft(0.f, 0.f);
	Vec2 uvBottomRight(1.f, 0.f);
	Vec2 uvTopRight(1.f, 1.f);
	Vec2 uvTopLeft(0.f, 1.f);

	// +I face
	AddVertsForQuad3D(verts, c101, c100, c110, c111, color, uvTopLeft, uvBottomLeft, uvBottomRight, uvTopRight);

	// -I face
	AddVertsForQuad3D(verts, c011, c010, c000, c001, color, uvTopLeft, uvBottomLeft, uvBottomRight, uvTopRight);

	// +J face
	AddVertsForQuad3D(verts, c111, c110, c010, c011, color, uvTopLeft, uvBottomLeft, uvBottomRight, uvTopRight);

	// -J face
	AddVertsForQuad3D(verts, c001, c000, c100, c101, color, uvTopLeft, uvBottomLeft, uvBottomRight, uvTopRight);

	// +K face
	AddVertsForQuad3D(verts, c011, c001, c101, c111, color, uvTopRight, uvTopLeft, uvBottomLeft, uvBottomRight);

	// -K face
	AddVertsForQuad3D(verts, c000, c010, c110, c100, color, uvBottomLeft, uvBottomRight, uvTopRight, uvTopLeft);
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForPlane3D(std::vector<Vertex>& verts, Plane3 const& plane, Rgba8 color)
{
	AddVertsForPlane3D(verts, plane, 100.f, color);
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForPlane3D(std::vector<Vertex>& verts, Plane3 const& plane, float size, Rgba8 color)
{
	Vec3 normal = plane.m_normal.GetNormalized();
	Vec3 planeCenter = normal * plane.m_distanceFromOriginAlongNormal;

	Vec3 referenceAxis = Vec3(0.f, 0.f, 1.f);

	if (fabsf(DotProduct3D(normal, referenceAxis)) > 0.99f)
	{
		referenceAxis = Vec3(0.f, 1.f, 0.f);
	}

	Vec3 iBasis = CrossProduct3D(referenceAxis, normal).GetNormalized();
	Vec3 jBasis = CrossProduct3D(normal, iBasis).GetNormalized();

	float halfSize = size * 0.5f;

	Vec3 bottomLeft = planeCenter - (iBasis * halfSize) - (jBasis * halfSize);
	Vec3 bottomRight = planeCenter + (iBasis * halfSize) - (jBasis * halfSize);
	Vec3 topRight = planeCenter + (iBasis * halfSize) + (jBasis * halfSize);
	Vec3 topLeft = planeCenter - (iBasis * halfSize) + (jBasis * halfSize);

	AddVertsForQuad3D(verts, bottomLeft, bottomRight, topRight, topLeft, color);
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForPlane3DGrid(std::vector<Vertex>& verts, Plane3 const& plane, float size, float spacing, float lineRadius, Rgba8 color)
{
	if (size <= 0.f)
	{
		return;
	}

	if (spacing <= 0.f)
	{
		return;
	}

	if (lineRadius <= 0.f)
	{
		return;
	}

	Vec3 normal = plane.m_normal.GetNormalized();
	Vec3 planeCenter = normal * plane.m_distanceFromOriginAlongNormal;

	Vec3 referenceAxis = Vec3(0.f, 0.f, 1.f);

	if (fabsf(DotProduct3D(normal, referenceAxis)) > 0.99f)
	{
		referenceAxis = Vec3(0.f, 1.f, 0.f);
	}

	Vec3 iBasis = CrossProduct3D(referenceAxis, normal).GetNormalized();
	Vec3 jBasis = CrossProduct3D(normal, iBasis).GetNormalized();

	float halfSize = size * 0.5f;
	int numSteps = RoundDownToInt(halfSize / spacing);

	for (int lineIndex = -numSteps; lineIndex <= numSteps; lineIndex++)
	{
		float offset = (float)lineIndex * spacing;

		Vec3 iLineStart = planeCenter - (iBasis * halfSize) + (jBasis * offset);
		Vec3 iLineEnd = planeCenter + (iBasis * halfSize) + (jBasis * offset);

		AddVertsForCylinder3D(verts, iLineStart, iLineEnd, lineRadius, color, AABB2::ZERO_TO_ONE, 6);

		Vec3 jLineStart = planeCenter - (jBasis * halfSize) + (iBasis * offset);
		Vec3 jLineEnd = planeCenter + (jBasis * halfSize) + (iBasis * offset);

		AddVertsForCylinder3D(verts, jLineStart, jLineEnd, lineRadius, color, AABB2::ZERO_TO_ONE, 6);
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForArrow3D(std::vector<Vertex>& verts, Vec3 const& start, Vec3 const& end, float radius, Rgba8 const& color, int numSlices)
{
	Vec3 axis = end - start;
	float length = axis.GetLength();
	Vec3 direction = axis.GetNormalized();
	
	float arrowheadOffset = 0.25;
	float radiusScaleFactor = 0.25;
	float headLength = length * arrowheadOffset;
	float stemLength = length - headLength;

	Vec3 stemEnd = start + (direction * stemLength);
	AddVertsForCylinder3D(verts, start, stemEnd, radius * radiusScaleFactor, color, AABB2::ZERO_TO_ONE, numSlices);
	AddVertsForCone3D(verts, stemEnd, end, radius, color, AABB2::ZERO_TO_ONE, numSlices);
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForAABB3D(std::vector<Vertex>& verts, const AABB3& bounds, const Rgba8& singleColor, const AABB2& UVs)
{
	Vec3 c000(bounds.m_mins.x, bounds.m_mins.y, bounds.m_mins.z);		// bottom-left-near   (-X, -Y, -Z)	A
	Vec3 c001(bounds.m_mins.x, bounds.m_mins.y, bounds.m_maxs.z);		// bottom-left-far    (-X, -Y, +Z)	B
	Vec3 c010(bounds.m_mins.x, bounds.m_maxs.y, bounds.m_mins.z);		// top-left-near      (-X, +Y, -Z)	C
	Vec3 c011(bounds.m_mins.x, bounds.m_maxs.y, bounds.m_maxs.z);		// top-left-far       (-X, +Y, +Z)	D

	Vec3 c100(bounds.m_maxs.x, bounds.m_mins.y, bounds.m_mins.z);		// bottom-right-near  (+X, -Y, -Z)	E
	Vec3 c101(bounds.m_maxs.x, bounds.m_mins.y, bounds.m_maxs.z);		// bottom-right-far   (+X, -Y, +Z)	F
	Vec3 c110(bounds.m_maxs.x, bounds.m_maxs.y, bounds.m_mins.z);		// top-right-near     (+X, +Y, -Z)	G
	Vec3 c111(bounds.m_maxs.x, bounds.m_maxs.y, bounds.m_maxs.z);		// top-right-far      (+X, +Y, +Z)	H

	Vec2 uvBottomLeft(UVs.m_mins.x, UVs.m_mins.y);
	Vec2 uvBottomRight(UVs.m_maxs.x, UVs.m_mins.y);
	Vec2 uvTopRight(UVs.m_maxs.x, UVs.m_maxs.y);
	Vec2 uvTopLeft(UVs.m_mins.x, UVs.m_maxs.y);

	// +X
	AddVertsForQuad3D(verts, c101, c100, c110, c111, singleColor, uvTopLeft, uvBottomLeft, uvBottomRight, uvTopRight);

	// -X
	AddVertsForQuad3D(verts, c011, c010, c000, c001, singleColor, uvTopLeft, uvBottomLeft, uvBottomRight, uvTopRight);

	// Y+
	AddVertsForQuad3D(verts, c111, c110, c010, c011, singleColor, uvTopLeft, uvBottomLeft, uvBottomRight, uvTopRight);

	// Y-
	AddVertsForQuad3D(verts, c001, c000, c100, c101, singleColor, uvTopLeft, uvBottomLeft, uvBottomRight, uvTopRight);

	// Z+
	AddVertsForQuad3D(verts, c011, c001, c101, c111, singleColor, uvTopRight, uvTopLeft, uvBottomLeft, uvBottomRight);

	// Z-
	AddVertsForQuad3D(verts, c000, c010, c110, c100, singleColor, uvBottomLeft, uvBottomRight, uvTopRight, uvTopLeft);
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForQuad3D(std::vector<Vertex>& verts, Vec3 const& bottomLeft, Vec3 const& bottomRight, Vec3 const& topRight, Vec3 const& topLeft, Rgba8 const& color, Vec2 const& uvBottomLeft, Vec2 const& uvBottomRight, Vec2 const& uvTopRight, Vec2 const& uvTopLeft)
{
	verts.push_back(Vertex(topLeft,     color, uvTopLeft));
	verts.push_back(Vertex(bottomLeft,  color, uvBottomLeft));
	verts.push_back(Vertex(bottomRight, color, uvBottomRight));

	verts.push_back(Vertex(topRight,    color, uvTopRight));
	verts.push_back(Vertex(topLeft,     color, uvTopLeft));
	verts.push_back(Vertex(bottomRight, color, uvBottomRight));
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForAABB3D(std::vector<Vertex>& verts, const AABB3& bounds, std::vector<Rgba8>& colors, const AABB2& UVs)
{
	Vec3 c000(bounds.m_mins.x, bounds.m_mins.y, bounds.m_mins.z);		// bottom-left-near   (-X, -Y, -Z)	A
	Vec3 c001(bounds.m_mins.x, bounds.m_mins.y, bounds.m_maxs.z);		// bottom-left-far    (-X, -Y, +Z)	B
	Vec3 c010(bounds.m_mins.x, bounds.m_maxs.y, bounds.m_mins.z);		// top-left-near      (-X, +Y, -Z)	C
	Vec3 c011(bounds.m_mins.x, bounds.m_maxs.y, bounds.m_maxs.z);		// top-left-far       (-X, +Y, +Z)	D

	Vec3 c100(bounds.m_maxs.x, bounds.m_mins.y, bounds.m_mins.z);		// bottom-right-near  (+X, -Y, -Z)	E
	Vec3 c101(bounds.m_maxs.x, bounds.m_mins.y, bounds.m_maxs.z);		// bottom-right-far   (+X, -Y, +Z)	F
	Vec3 c110(bounds.m_maxs.x, bounds.m_maxs.y, bounds.m_mins.z);		// top-right-near     (+X, +Y, -Z)	G
	Vec3 c111(bounds.m_maxs.x, bounds.m_maxs.y, bounds.m_maxs.z);		// top-right-far      (+X, +Y, +Z)	H

	AddVertsForQuad3D(verts, c101, c100, c110, c111, colors[0], UVs);	// FEGH  Right face   (+X)  (X = maxX)
	AddVertsForQuad3D(verts, c011, c010, c000, c001, colors[1], UVs);	// DCAB  Left face    (-X)  (X = minX)
	AddVertsForQuad3D(verts, c111, c110, c010, c011, colors[2], UVs);	// HGCD  Top face     (+Y)  (Y = maxY)
	AddVertsForQuad3D(verts, c001, c000, c100, c101, colors[3], UVs);	// BAEF  Bottom face  (-Y)  (Y = minY)
	AddVertsForQuad3D(verts, c011, c001, c101, c111, colors[4], UVs);	// DBFH  Front face   (+Z)  (Z = maxZ)
	AddVertsForQuad3D(verts, c000, c010, c110, c100, colors[5], UVs);	// ACGE  Back face    (-Z)  (Z = minZ)

}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForBillboardQuad3D(std::vector<Vertex>& verts, Vec2 const& size, Vec2 const& pivot, AABB2 const& uvs,Rgba8 const& color)
{
	float left = -pivot.x * size.x;
	float right = left + size.x;
	float bottom = -pivot.y * size.y;
	float top = bottom + size.y;

	Vec3 bl(0.f, left, bottom);
	Vec3 br(0.f, right, bottom);
	Vec3 tr(0.f, right, top);
	Vec3 tl(0.f, left, top);

	AddVertsForQuad3D(verts, bl, br, tr, tl, color, uvs);
}
#pragma endregion VertexPCU

#pragma region VertexPCUTBN

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForQuad3D(std::vector<VertexPCUTBN>& verts, const Vec3& bottomLeft, const Vec3& bottomRight, const Vec3& topRight, const Vec3& topLeft, const Rgba8& color, const AABB2& UVs)
{
	Vec3 tangent = Vec3::ZERO;
	Vec3 biTangent = Vec3::ZERO;
	Vec3 normal = Vec3::ZERO;

	// verts.push_back(VertexPCUTBN(topLeft, color, Vec2(UVs.m_mins.x, UVs.m_maxs.y), tangent, biTangent, normal));
	// verts.push_back(VertexPCUTBN(bottomLeft, color, Vec2(UVs.m_mins.x, UVs.m_mins.y), tangent, biTangent, normal));
	// verts.push_back(VertexPCUTBN(bottomRight, color, Vec2(UVs.m_maxs.x, UVs.m_mins.y), tangent, biTangent, normal));
	// 
	// verts.push_back(VertexPCUTBN(topRight, color, Vec2(UVs.m_maxs.x, UVs.m_maxs.y), tangent, biTangent, normal));
	// verts.push_back(VertexPCUTBN(topLeft, color, Vec2(UVs.m_mins.x, UVs.m_maxs.y), tangent, biTangent, normal));
	// verts.push_back(VertexPCUTBN(bottomRight, color, Vec2(UVs.m_maxs.x, UVs.m_mins.y), tangent, biTangent, normal));
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForQuad3D(std::vector<VertexPCUTBN>& verts, std::vector<unsigned int>& indexes, const Vec3& bottomLeft, const Vec3& bottomRight, const Vec3& topRight, const Vec3& topLeft, const Rgba8& color, const AABB2& UVs)
{
	indexes;

	Vec3 tangent = Vec3::ZERO;
	Vec3 biTangent = Vec3::ZERO;
	Vec3 normal = Vec3::ZERO;

	verts.push_back(VertexPCUTBN(topLeft, color, Vec2(UVs.m_mins.x, UVs.m_maxs.y), tangent, biTangent, normal));
	verts.push_back(VertexPCUTBN(bottomLeft, color, Vec2(UVs.m_mins.x, UVs.m_mins.y), tangent, biTangent, normal));
	verts.push_back(VertexPCUTBN(bottomRight, color, Vec2(UVs.m_maxs.x, UVs.m_mins.y), tangent, biTangent, normal));

	verts.push_back(VertexPCUTBN(topRight, color, Vec2(UVs.m_maxs.x, UVs.m_maxs.y), tangent, biTangent, normal));
	verts.push_back(VertexPCUTBN(topLeft, color, Vec2(UVs.m_mins.x, UVs.m_maxs.y), tangent, biTangent, normal));
	verts.push_back(VertexPCUTBN(bottomRight, color, Vec2(UVs.m_maxs.x, UVs.m_mins.y), tangent, biTangent, normal));
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForQuad3D(std::vector<VertexPCUTBN>& verts, Vec3 const& bottomLeft, Vec3 const& bottomRight, Vec3 const& topRight, Vec3 const& topLeft, Rgba8 const& color, Vec2 const& uvBottomLeft, Vec2 const& uvBottomRight, Vec2 const& uvTopRight, Vec2 const& uvTopLeft)
{
	Vec3 tangent = Vec3::ZERO;
	Vec3 biTangent = Vec3::ZERO;
	Vec3 normal = Vec3::ZERO;

	verts.push_back(VertexPCUTBN(topLeft, color, uvTopLeft, tangent, biTangent, normal));
	verts.push_back(VertexPCUTBN(bottomLeft, color, uvBottomLeft, tangent, biTangent, normal));
	verts.push_back(VertexPCUTBN(bottomRight, color, uvBottomRight, tangent, biTangent, normal));

	verts.push_back(VertexPCUTBN(topRight, color, uvTopRight, tangent, biTangent, normal));
	verts.push_back(VertexPCUTBN(topLeft, color, uvTopLeft, tangent, biTangent, normal));
	verts.push_back(VertexPCUTBN(bottomRight, color, uvBottomRight, tangent, biTangent, normal));
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForSphere3D(std::vector<VertexPCUTBN>& verts, const Vec3& center, float radius, const Rgba8& color, [[maybe_unused]] const AABB2& UVs, int numSlices, int numStacks)
{
	if (numSlices < 3 || numStacks < 2 || radius <= 0.f)
	{
		return;
	}

	Vec3 tangent = Vec3::ZERO;
	Vec3 biTangent = Vec3::ZERO;
	Vec3 normal = Vec3::ZERO;

	float degreesPerStack = 180.f / (float)numStacks;
	float degreesPerSlice = 360.f / (float)numSlices;

	for (int stackIndex = 0; stackIndex < numStacks; stackIndex++)
	{
		for (int sliceIndex = 0; sliceIndex < numSlices; sliceIndex++)
		{
			float pitchBottom = stackIndex * degreesPerStack;
			float pitchTop = (stackIndex + 1) * degreesPerStack;
			float yawLeft = sliceIndex * degreesPerSlice;
			float yawRight = (sliceIndex + 1) * degreesPerSlice;

			Vec3 bottomLeft = center + Vec3::MakeFromPolarDegrees(pitchBottom, yawLeft, radius);
			Vec3 bottomRight = center + Vec3::MakeFromPolarDegrees(pitchBottom, yawRight, radius);
			Vec3 topRight = center + Vec3::MakeFromPolarDegrees(pitchTop, yawRight, radius);
			Vec3 topLeft = center + Vec3::MakeFromPolarDegrees(pitchTop, yawLeft, radius);

			float bottomV = 1.f - (float)stackIndex / (float)numStacks;
			float topV = 1.f - (float)(stackIndex + 1) / (float)numStacks;
			float leftU = (float)sliceIndex / (float)numSlices;
			float rightU = (float)(sliceIndex + 1) / (float)numSlices;

			verts.push_back(VertexPCUTBN(bottomLeft, color, Vec2(leftU, bottomV), tangent, biTangent, normal));
			verts.push_back(VertexPCUTBN(topRight, color, Vec2(rightU, topV), tangent, biTangent, normal));
			verts.push_back(VertexPCUTBN(bottomRight, color, Vec2(rightU, bottomV), tangent, biTangent, normal));

			verts.push_back(VertexPCUTBN(bottomLeft, color, Vec2(leftU, bottomV), tangent, biTangent, normal));
			verts.push_back(VertexPCUTBN(topLeft, color, Vec2(leftU, topV), tangent, biTangent, normal));
			verts.push_back(VertexPCUTBN(topRight, color, Vec2(rightU, topV), tangent, biTangent, normal));
		}
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForCylinder3D(std::vector<VertexPCUTBN>& verts, const Vec3& start, const Vec3& end, float radius, const Rgba8& color, const AABB2& UVs, int numSlices)
{
	if (numSlices < 3 || radius <= 0.f)
	{
		return;
	}

	Vec3 axis = end - start;
	float height = axis.GetLength();

	if (height <= 0.f)
	{
		return;
	}

	Vec3 I = axis / height;

	Vec3 referenceAxis;
	if (fabsf(I.z) < 0.999f)
	{
		referenceAxis = Vec3(0.f, 0.f, 1.f);
	}
	else
	{
		referenceAxis = Vec3(0.f, 1.f, 0.f);
	}

	Vec3 J = CrossProduct3D(referenceAxis, I).GetNormalized();
	Vec3 K = CrossProduct3D(I, J);

	Vec3 bottomCenter = start;
	Vec3 topCenter = end;

	float degreesPerSlice = 360.f / (float)numSlices;

	Vec3 tangent = Vec3::ZERO;
	Vec3 biTangent = Vec3::ZERO;
	Vec3 normal = Vec3::ZERO;

	for (int sliceCount = 0; sliceCount < numSlices; sliceCount++)
	{
		float theta0 = degreesPerSlice * (float)sliceCount;
		float theta1 = degreesPerSlice * (float)(sliceCount + 1);

		float cos0 = CosDegrees(theta0);
		float sin0 = SinDegrees(theta0);
		float cos1 = CosDegrees(theta1);
		float sin1 = SinDegrees(theta1);

		Vec3 left = (J * (radius * CosDegrees(theta0))) + (K * (radius * SinDegrees(theta0)));
		Vec3 right = (J * (radius * CosDegrees(theta1))) + (K * (radius * SinDegrees(theta1)));

		Vec3 bottomLeft = bottomCenter + left;
		Vec3 bottomRight = bottomCenter + right;
		Vec3 topLeft = topCenter + left;
		Vec3 topRight = topCenter + right;

		Vec2 centerUV = Vec2(0.5f * (UVs.m_mins.x + UVs.m_maxs.x), 0.5f * (UVs.m_mins.y + UVs.m_maxs.y));
		Vec2 bottomLeftUV(RangeMapClamped(cos0, -1.f, 1.f, UVs.m_mins.x, UVs.m_maxs.x), RangeMapClamped(-sin0, -1.f, 1.f, UVs.m_mins.y, UVs.m_maxs.y));
		Vec2 bottomRightUV(RangeMapClamped(cos1, -1.f, 1.f, UVs.m_mins.x, UVs.m_maxs.x), RangeMapClamped(-sin1, -1.f, 1.f, UVs.m_mins.y, UVs.m_maxs.y));
		Vec2 topLeftUV(RangeMapClamped(cos0, -1.f, 1.f, UVs.m_mins.x, UVs.m_maxs.x), RangeMapClamped(sin0, -1.f, 1.f, UVs.m_mins.y, UVs.m_maxs.y));
		Vec2 topRightUV(RangeMapClamped(cos1, -1.f, 1.f, UVs.m_mins.x, UVs.m_maxs.x), RangeMapClamped(sin1, -1.f, 1.f, UVs.m_mins.y, UVs.m_maxs.y));

		float u0 = RangeMapClamped((float)sliceCount, 0.f, (float)numSlices, UVs.m_mins.x, UVs.m_maxs.x);
		float u1 = RangeMapClamped((float)(sliceCount + 1), 0.f, (float)numSlices, UVs.m_mins.x, UVs.m_maxs.x);

		float vBottom = UVs.m_mins.y;
		float vTop = UVs.m_maxs.y;

		verts.push_back(VertexPCUTBN(bottomCenter, color, centerUV, tangent, biTangent, normal));
		verts.push_back(VertexPCUTBN(bottomRight, color, bottomRightUV, tangent, biTangent, normal));
		verts.push_back(VertexPCUTBN(bottomLeft, color, bottomLeftUV, tangent, biTangent, normal));

		verts.push_back(VertexPCUTBN(bottomLeft, color, Vec2(u0, vBottom), tangent, biTangent, normal));
		verts.push_back(VertexPCUTBN(bottomRight, color, Vec2(u1, vBottom), tangent, biTangent, normal));
		verts.push_back(VertexPCUTBN(topRight, color, Vec2(u1, vTop), tangent, biTangent, normal));

		verts.push_back(VertexPCUTBN(bottomLeft, color, Vec2(u0, vBottom), tangent, biTangent, normal));
		verts.push_back(VertexPCUTBN(topRight, color, Vec2(u1, vTop), tangent, biTangent, normal));
		verts.push_back(VertexPCUTBN(topLeft, color, Vec2(u0, vTop), tangent, biTangent, normal));

		verts.push_back(VertexPCUTBN(topCenter, color, centerUV, tangent, biTangent, normal));
		verts.push_back(VertexPCUTBN(topLeft, color, topLeftUV, tangent, biTangent, normal));
		verts.push_back(VertexPCUTBN(topRight, color, topRightUV, tangent, biTangent, normal));
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForCone3D(std::vector<VertexPCUTBN>& verts, const Vec3& start, const Vec3& end, float radius, const Rgba8& color, const AABB2& UVs, int numSlices)
{
	if (radius <= 0.f || numSlices < 3)
	{
		return;
	}

	Vec3 axis = end - start;
	float height = axis.GetLength();

	if (height <= 0.f)
	{
		return;
	}

	Vec3 I = axis / height;

	Vec3 referenceAxis;
	if (fabsf(I.z) < 0.999f)
	{
		referenceAxis = Vec3(0.f, 0.f, 1.f);
	}
	else
	{
		referenceAxis = Vec3(0.f, 1.f, 0.f);
	}

	Vec3 J = CrossProduct3D(referenceAxis, I).GetNormalized();
	Vec3 K = CrossProduct3D(I, J);

	Vec3 bottomCenter = start;
	Vec3 tip = end;

	float degreesPerSlice = 360.f / (float)numSlices;

	Vec3 tangent = Vec3::ZERO;
	Vec3 biTangent = Vec3::ZERO;
	Vec3 normal = Vec3::ZERO;

	for (int i = 0; i < numSlices; i++)
	{
		float theta0 = degreesPerSlice * (float)i;
		float theta1 = degreesPerSlice * (float)(i + 1);

		Vec3 left = (J * (radius * CosDegrees(theta0))) + (K * (radius * SinDegrees(theta0)));
		Vec3 right = (J * (radius * CosDegrees(theta1))) + (K * (radius * SinDegrees(theta1)));

		Vec3 bottomLeft = bottomCenter + left;
		Vec3 bottomRight = bottomCenter + right;

		verts.push_back(VertexPCUTBN(bottomCenter, color, Vec2(UVs.m_mins.x, UVs.m_mins.y), tangent, biTangent, normal));
		verts.push_back(VertexPCUTBN(bottomRight, color, Vec2(UVs.m_maxs.x, UVs.m_mins.y), tangent, biTangent, normal));
		verts.push_back(VertexPCUTBN(bottomLeft, color, Vec2(UVs.m_mins.x, UVs.m_mins.y), tangent, biTangent, normal));

		verts.push_back(VertexPCUTBN(tip, color, Vec2(UVs.m_mins.x, UVs.m_maxs.y), tangent, biTangent, normal));
		verts.push_back(VertexPCUTBN(bottomLeft, color, Vec2(UVs.m_mins.x, UVs.m_mins.y), tangent, biTangent, normal));
		verts.push_back(VertexPCUTBN(bottomRight, color, Vec2(UVs.m_maxs.x, UVs.m_mins.y), tangent, biTangent, normal));
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForOBB3D(std::vector<VertexPCUTBN>& verts, OBB3 orientedBox, Rgba8 color)
{
	Vec3 center = orientedBox.m_center;
	Vec3 iBasis = orientedBox.m_iBasisNormal * orientedBox.m_halfDimensions.x;
	Vec3 jBasis = orientedBox.m_jBasisNormal * orientedBox.m_halfDimensions.y;
	Vec3 kBasis = orientedBox.m_kBasisNormal * orientedBox.m_halfDimensions.z;

	Vec3 c000 = center - iBasis - jBasis - kBasis;
	Vec3 c001 = center - iBasis - jBasis + kBasis;
	Vec3 c010 = center - iBasis + jBasis - kBasis;
	Vec3 c011 = center - iBasis + jBasis + kBasis;

	Vec3 c100 = center + iBasis - jBasis - kBasis;
	Vec3 c101 = center + iBasis - jBasis + kBasis;
	Vec3 c110 = center + iBasis + jBasis - kBasis;
	Vec3 c111 = center + iBasis + jBasis + kBasis;

	Vec2 uvBottomLeft(0.f, 0.f);
	Vec2 uvBottomRight(1.f, 0.f);
	Vec2 uvTopRight(1.f, 1.f);
	Vec2 uvTopLeft(0.f, 1.f);

	AddVertsForQuad3D(verts, c101, c100, c110, c111, color, uvTopLeft, uvBottomLeft, uvBottomRight, uvTopRight);
	AddVertsForQuad3D(verts, c011, c010, c000, c001, color, uvTopLeft, uvBottomLeft, uvBottomRight, uvTopRight);
	AddVertsForQuad3D(verts, c111, c110, c010, c011, color, uvTopLeft, uvBottomLeft, uvBottomRight, uvTopRight);
	AddVertsForQuad3D(verts, c001, c000, c100, c101, color, uvTopLeft, uvBottomLeft, uvBottomRight, uvTopRight);
	AddVertsForQuad3D(verts, c011, c001, c101, c111, color, uvTopRight, uvTopLeft, uvBottomLeft, uvBottomRight);
	AddVertsForQuad3D(verts, c000, c010, c110, c100, color, uvBottomLeft, uvBottomRight, uvTopRight, uvTopLeft);
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForPlane3D(std::vector<VertexPCUTBN>& verts, Plane3 const& plane, Rgba8 color)
{
	AddVertsForPlane3D(verts, plane, 100.f, color);
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForPlane3D(std::vector<VertexPCUTBN>& verts, Plane3 const& plane, float size, Rgba8 color)
{
	Vec3 normal = plane.m_normal.GetNormalized();
	Vec3 planeCenter = normal * plane.m_distanceFromOriginAlongNormal;

	Vec3 referenceAxis = Vec3(0.f, 0.f, 1.f);

	if (fabsf(DotProduct3D(normal, referenceAxis)) > 0.99f)
	{
		referenceAxis = Vec3(0.f, 1.f, 0.f);
	}

	Vec3 iBasis = CrossProduct3D(referenceAxis, normal).GetNormalized();
	Vec3 jBasis = CrossProduct3D(normal, iBasis).GetNormalized();

	float halfSize = size * 0.5f;

	Vec3 bottomLeft = planeCenter - (iBasis * halfSize) - (jBasis * halfSize);
	Vec3 bottomRight = planeCenter + (iBasis * halfSize) - (jBasis * halfSize);
	Vec3 topRight = planeCenter + (iBasis * halfSize) + (jBasis * halfSize);
	Vec3 topLeft = planeCenter - (iBasis * halfSize) + (jBasis * halfSize);

	AddVertsForQuad3D(verts, bottomLeft, bottomRight, topRight, topLeft, color);
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForPlane3DGrid(std::vector<VertexPCUTBN>& verts, Plane3 const& plane, float size, float spacing, float lineRadius, Rgba8 color)
{
	if (size <= 0.f)
	{
		return;
	}

	if (spacing <= 0.f)
	{
		return;
	}

	if (lineRadius <= 0.f)
	{
		return;
	}

	Vec3 normal = plane.m_normal.GetNormalized();
	Vec3 planeCenter = normal * plane.m_distanceFromOriginAlongNormal;

	Vec3 referenceAxis = Vec3(0.f, 0.f, 1.f);

	if (fabsf(DotProduct3D(normal, referenceAxis)) > 0.99f)
	{
		referenceAxis = Vec3(0.f, 1.f, 0.f);
	}

	Vec3 iBasis = CrossProduct3D(referenceAxis, normal).GetNormalized();
	Vec3 jBasis = CrossProduct3D(normal, iBasis).GetNormalized();

	float halfSize = size * 0.5f;
	int numSteps = RoundDownToInt(halfSize / spacing);

	for (int lineIndex = -numSteps; lineIndex <= numSteps; lineIndex++)
	{
		float offset = (float)lineIndex * spacing;

		Vec3 iLineStart = planeCenter - (iBasis * halfSize) + (jBasis * offset);
		Vec3 iLineEnd = planeCenter + (iBasis * halfSize) + (jBasis * offset);

		AddVertsForCylinder3D(verts, iLineStart, iLineEnd, lineRadius, color, AABB2::ZERO_TO_ONE, 6);

		Vec3 jLineStart = planeCenter - (jBasis * halfSize) + (iBasis * offset);
		Vec3 jLineEnd = planeCenter + (jBasis * halfSize) + (iBasis * offset);

		AddVertsForCylinder3D(verts, jLineStart, jLineEnd, lineRadius, color, AABB2::ZERO_TO_ONE, 6);
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForArrow3D(std::vector<VertexPCUTBN>& verts, Vec3 const& start, Vec3 const& end, float radius, Rgba8 const& color, int numSlices)
{
	Vec3 axis = end - start;
	float length = axis.GetLength();

	if (length <= 0.f)
	{
		return;
	}

	Vec3 direction = axis.GetNormalized();

	float arrowheadOffset = 0.25f;
	float radiusScaleFactor = 0.25f;
	float headLength = length * arrowheadOffset;
	float stemLength = length - headLength;

	Vec3 stemEnd = start + (direction * stemLength);
	AddVertsForCylinder3D(verts, start, stemEnd, radius * radiusScaleFactor, color, AABB2::ZERO_TO_ONE, numSlices);
	AddVertsForCone3D(verts, stemEnd, end, radius, color, AABB2::ZERO_TO_ONE, numSlices);
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForTriangle3D(std::vector<VertexPCUTBN>& verts, std::vector<unsigned int>& indices, Vec3 const& p0, Vec3 const& p1, Vec3 const& p2, Rgba8 const& color, Vec2 const& uv0, Vec2 const& uv1, Vec2 const& uv2)
{
	unsigned int startIndex = (unsigned int)verts.size();

	Vec3 edge01 = p1 - p0;
	Vec3 edge02 = p2 - p0;

	Vec3 normal = CrossProduct3D(edge01, edge02).GetNormalized();
	Vec3 tangent = edge01.GetNormalized();
	Vec3 bitangent = CrossProduct3D(normal, tangent).GetNormalized();

	verts.push_back(VertexPCUTBN(p0, color, uv0, tangent, bitangent, normal));
	verts.push_back(VertexPCUTBN(p1, color, uv1, tangent, bitangent, normal));
	verts.push_back(VertexPCUTBN(p2, color, uv2, tangent, bitangent, normal));

	indices.push_back(startIndex + 0);
	indices.push_back(startIndex + 1);
	indices.push_back(startIndex + 2);
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForQuad3D(std::vector<VertexPCUTBN>& verts, std::vector<unsigned int>& indices, Vec3 const& bottomLeft, Vec3 const& bottomRight, Vec3 const& topRight, Vec3 const& topLeft, Rgba8 const& color, Vec2 const& uvBottomLeft, Vec2 const& uvBottomRight, Vec2 const& uvTopRight, Vec2 const& uvTopLeft)
{
	unsigned int startIndex = (unsigned int)verts.size();

	Vec3 edgeRight = bottomRight - bottomLeft;
	Vec3 edgeUp = topLeft - bottomLeft;

	Vec3 normal = CrossProduct3D(edgeRight, edgeUp).GetNormalized();
	Vec3 tangent = edgeRight.GetNormalized();
	Vec3 bitangent = CrossProduct3D(normal, tangent).GetNormalized();

	verts.push_back(VertexPCUTBN(bottomLeft, color, uvBottomLeft, tangent, bitangent, normal));
	verts.push_back(VertexPCUTBN(bottomRight, color, uvBottomRight, tangent, bitangent, normal));
	verts.push_back(VertexPCUTBN(topRight, color, uvTopRight, tangent, bitangent, normal));
	verts.push_back(VertexPCUTBN(topLeft, color, uvTopLeft, tangent, bitangent, normal));

	indices.push_back(startIndex + 0);
	indices.push_back(startIndex + 1);
	indices.push_back(startIndex + 2);

	indices.push_back(startIndex + 0);
	indices.push_back(startIndex + 2);
	indices.push_back(startIndex + 3);
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForAABB3D(std::vector<VertexPCUTBN>& verts, std::vector<unsigned int>& indices, const AABB3& bounds, const Rgba8& color, const AABB2& UVs)
{
	Vec3 c000(bounds.m_mins.x, bounds.m_mins.y, bounds.m_mins.z);
	Vec3 c001(bounds.m_mins.x, bounds.m_mins.y, bounds.m_maxs.z);
	Vec3 c010(bounds.m_mins.x, bounds.m_maxs.y, bounds.m_mins.z);
	Vec3 c011(bounds.m_mins.x, bounds.m_maxs.y, bounds.m_maxs.z);

	Vec3 c100(bounds.m_maxs.x, bounds.m_mins.y, bounds.m_mins.z);
	Vec3 c101(bounds.m_maxs.x, bounds.m_mins.y, bounds.m_maxs.z);
	Vec3 c110(bounds.m_maxs.x, bounds.m_maxs.y, bounds.m_mins.z);
	Vec3 c111(bounds.m_maxs.x, bounds.m_maxs.y, bounds.m_maxs.z);

	Vec2 uvBottomLeft = Vec2(UVs.m_mins.x, UVs.m_mins.y);
	Vec2 uvBottomRight = Vec2(UVs.m_maxs.x, UVs.m_mins.y);
	Vec2 uvTopRight = Vec2(UVs.m_maxs.x, UVs.m_maxs.y);
	Vec2 uvTopLeft = Vec2(UVs.m_mins.x, UVs.m_maxs.y);

	// +X face
	AddVertsForQuad3D(verts, indices, c100, c110, c111, c101, color, uvBottomLeft, uvBottomRight, uvTopRight, uvTopLeft);

	// -X face
	AddVertsForQuad3D(verts, indices, c010, c000, c001, c011, color, uvBottomLeft, uvBottomRight, uvTopRight, uvTopLeft);

	// +Y face
	AddVertsForQuad3D(verts, indices, c110, c010, c011, c111, color, uvBottomLeft, uvBottomRight, uvTopRight, uvTopLeft);

	// -Y face
	AddVertsForQuad3D(verts, indices, c000, c100, c101, c001, color, uvBottomLeft, uvBottomRight, uvTopRight, uvTopLeft);

	// +Z face
	AddVertsForQuad3D(verts, indices, c001, c101, c111, c011, color, uvBottomLeft, uvBottomRight, uvTopRight, uvTopLeft);

	// -Z face
	AddVertsForQuad3D(verts, indices, c000, c010, c110, c100, color, uvBottomLeft, uvBottomRight, uvTopRight, uvTopLeft);
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForSphere3D(std::vector<VertexPCUTBN>& verts, std::vector<unsigned int>& indices, const Vec3& center, float radius, const Rgba8& color, const AABB2& UVs, int numSlices, int numStacks)
{
	if (numSlices < 3 || numStacks < 2 || radius <= 0.f)	return;

	float degreesPerStack = 180.f / (float)numStacks;
	float degreesPerSlice = 360.f / (float)numSlices;

	for (int stackIndex = 0; stackIndex < numStacks; stackIndex++)
	{
		for (int sliceIndex = 0; sliceIndex < numSlices; sliceIndex++)
		{
			// --- Calculate quad face for sphere based on pitch and yaw
			float pitchBottom = stackIndex * degreesPerStack;
			float pitchTop = (stackIndex + 1) * degreesPerStack;
			float yawLeft = sliceIndex * degreesPerSlice;
			float yawRight = (sliceIndex + 1) * degreesPerSlice;

			// --- Convert to world-space positions as four corners
			Vec3 bottomLeft = center + Vec3::MakeFromPolarDegrees(pitchBottom, yawLeft, radius);
			Vec3 bottomRight = center + Vec3::MakeFromPolarDegrees(pitchBottom, yawRight, radius);
			Vec3 topRight = center + Vec3::MakeFromPolarDegrees(pitchTop, yawRight, radius);
			Vec3 topLeft = center + Vec3::MakeFromPolarDegrees(pitchTop, yawLeft, radius);

			// --- Calculate UVs for quad face (Clamp to return to original starting index for slice and stacks if current is last (wrap-around check))
			float leftU = RangeMapClamped((float)sliceIndex, 0.f, (float)numSlices, UVs.m_mins.x, UVs.m_maxs.x);
			float rightU = RangeMapClamped((float)(sliceIndex + 1), 0.f, (float)numSlices, UVs.m_mins.x, UVs.m_maxs.x);
			float bottomV = RangeMapClamped((float)stackIndex, 0.f, (float)numStacks, UVs.m_maxs.y, UVs.m_mins.y);
			float topV = RangeMapClamped((float)(stackIndex + 1), 0.f, (float)numStacks, UVs.m_maxs.y, UVs.m_mins.y);

			// --- Store the calculated UV's to variable
			Vec2 bottomLeftUV = Vec2(leftU, bottomV);
			Vec2 bottomRightUV = Vec2(rightU, bottomV);
			Vec2 topRightUV = Vec2(rightU, topV);
			Vec2 topLeftUV = Vec2(leftU, topV);

			// --- Calculate normals for ALL corners (The normalized vector pointing from center to corner)
			Vec3 bottomLeftNormal = (bottomLeft - center).GetNormalized();
			Vec3 bottomRightNormal = (bottomRight - center).GetNormalized();
			Vec3 topRightNormal = (topRight - center).GetNormalized();
			Vec3 topLeftNormal = (topLeft - center).GetNormalized();

			// --- Use worldUp as axis to rotate when moving horizontally around the sphere
			Vec3 worldUp = Vec3(0.f, 0.f, 1.f);

			// --- Calculate tangent for ALL corners (Normalized perpendicular to worldUp and normal vector)
			Vec3 bottomLeftTangent = CrossProduct3D(worldUp, bottomLeftNormal).GetNormalized();
			Vec3 bottomRightTangent = CrossProduct3D(worldUp, bottomRightNormal).GetNormalized();
			Vec3 topRightTangent = CrossProduct3D(worldUp, topRightNormal).GetNormalized();
			Vec3 topLeftTangent = CrossProduct3D(worldUp, topLeftNormal).GetNormalized();

			// --- Handle the pole case (tangents cannot be zero). Default it to world positive X direction (1, 0, 0)
			if (bottomLeftTangent == Vec3::ZERO) bottomLeftTangent = Vec3(1.f, 0.f, 0.f);
			if (bottomRightTangent == Vec3::ZERO) bottomRightTangent = Vec3(1.f, 0.f, 0.f);
			if (topRightTangent == Vec3::ZERO) topRightTangent = Vec3(1.f, 0.f, 0.f);
			if (topLeftTangent == Vec3::ZERO) topLeftTangent = Vec3(1.f, 0.f, 0.f);

			// --- Calculate bitangent for ALL corners (Cross product of Normal and Tangent IN THIS ORDER)
			Vec3 bottomLeftBitangent = CrossProduct3D(bottomLeftNormal, bottomLeftTangent).GetNormalized();
			Vec3 bottomRightBitangent = CrossProduct3D(bottomRightNormal, bottomRightTangent).GetNormalized();
			Vec3 topRightBitangent = CrossProduct3D(topRightNormal, topRightTangent).GetNormalized();
			Vec3 topLeftBitangent = CrossProduct3D(topLeftNormal, topLeftTangent).GetNormalized();

			if (stackIndex == 0)	// Beginning stack
			{
				unsigned int index = (unsigned int)verts.size();

				verts.push_back(VertexPCUTBN(bottomLeft, color, bottomLeftUV, bottomLeftTangent, bottomLeftBitangent, bottomLeftNormal));
				verts.push_back(VertexPCUTBN(topLeft, color, topLeftUV, topLeftTangent, topLeftBitangent, topLeftNormal));
				verts.push_back(VertexPCUTBN(topRight, color, topRightUV, topRightTangent, topRightBitangent, topRightNormal));

				indices.push_back(index + 0);
				indices.push_back(index + 1);
				indices.push_back(index + 2);
			}
			else if (stackIndex == numStacks - 1)	// End of stack
			{
				unsigned int index = (unsigned int)verts.size();

				verts.push_back(VertexPCUTBN(bottomLeft, color, bottomLeftUV, bottomLeftTangent, bottomLeftBitangent, bottomLeftNormal));
				verts.push_back(VertexPCUTBN(topLeft, color, topLeftUV, topLeftTangent, topLeftBitangent, topLeftNormal));
				verts.push_back(VertexPCUTBN(bottomRight, color, bottomRightUV, bottomRightTangent, bottomRightBitangent, bottomRightNormal));

				indices.push_back(index + 0);
				indices.push_back(index + 1);
				indices.push_back(index + 2);
			}
			else		// Middle of stack
			{
				unsigned int index = (unsigned int)verts.size();

				verts.push_back(VertexPCUTBN(bottomLeft, color, bottomLeftUV, bottomLeftTangent, bottomLeftBitangent, bottomLeftNormal));
				verts.push_back(VertexPCUTBN(topRight, color, topRightUV, topRightTangent, topRightBitangent, topRightNormal));
				verts.push_back(VertexPCUTBN(bottomRight, color, bottomRightUV, bottomRightTangent, bottomRightBitangent, bottomRightNormal));

				verts.push_back(VertexPCUTBN(bottomLeft, color, bottomLeftUV, bottomLeftTangent, bottomLeftBitangent, bottomLeftNormal));
				verts.push_back(VertexPCUTBN(topLeft, color, topLeftUV, topLeftTangent, topLeftBitangent, topLeftNormal));
				verts.push_back(VertexPCUTBN(topRight, color, topRightUV, topRightTangent, topRightBitangent, topRightNormal));

				indices.push_back(index + 0);
				indices.push_back(index + 1);
				indices.push_back(index + 2);

				indices.push_back(index + 3);
				indices.push_back(index + 4);
				indices.push_back(index + 5);
			}
		}
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForCylinder3D(std::vector<VertexPCUTBN>& verts, std::vector<unsigned int>& indices, const Vec3& start, const Vec3& end, float radius, const Rgba8& color, const AABB2& UVs, int numSlices)
{
	if (numSlices < 3 || radius <= 0.f)		return;

	Vec3 cylinderRelativeAxis = end - start;
	float height = cylinderRelativeAxis.GetLength();

	if (height <= 0.f)	return;

	Vec3 I = cylinderRelativeAxis / height;

	// --- Pick a reference axis that is not parallel to I
	//			If the cylinder is not almost vertical, use world +Z as the reference.
	//			If the cylinder is almost vertical, use world +Y instead.
	Vec3 referenceAxis;
	if (fabsf(I.z) < 0.999f)
	{
		referenceAxis = Vec3(0.f, 0.f, 1.f);
	}
	else
	{
		referenceAxis = Vec3(0.f, 1.f, 0.f);
	}

	// I = along the cylinder axis
	// J = one sideways direction around the circular cross-section
	// K = the other sideways direction around the circular cross-section
	Vec3 J = CrossProduct3D(referenceAxis, I).GetNormalized();
	Vec3 K = CrossProduct3D(I, J).GetNormalized();

	Vec3 bottomCenter = start;
	Vec3 topCenter = end;

	float degreesPerSlice = 360.f / (float)numSlices;

	Vec2 centerUV = Vec2(0.5f * (UVs.m_mins.x + UVs.m_maxs.x), 0.5f * (UVs.m_mins.y + UVs.m_maxs.y));

	for (int sliceCount = 0; sliceCount < numSlices; sliceCount++)
	{
		// --- Calculate angular range for this slice
		float theta0 = degreesPerSlice * (float)sliceCount;
		float theta1 = degreesPerSlice * (float)(sliceCount + 1);

		float cos0 = CosDegrees(theta0);
		float sin0 = SinDegrees(theta0);
		float cos1 = CosDegrees(theta1);
		float sin1 = SinDegrees(theta1);

		// --- Convert angle around the cylinder into radial offsets
		Vec3 left = (J * (radius * cos0)) + (K * (radius * sin0));
		Vec3 right = (J * (radius * cos1)) + (K * (radius * sin1));

		// Build the four side-surface positions for this slice
		Vec3 bottomLeft = bottomCenter + left;
		Vec3 bottomRight = bottomCenter + right;
		Vec3 topLeft = topCenter + left;
		Vec3 topRight = topCenter + right;

		// --- Calculate smooth side normals. (Because left and right are radial offsets from the cylinder axis, normalizing them gives the correct outward side normals)
		Vec3 leftNormal = left.GetNormalized();
		Vec3 rightNormal = right.GetNormalized();

		// Side surface TBN:
		// U goes around the cylinder, so tangent must wrap around the cylinder.
		// V goes up the cylinder, so bitangent follows the cylinder axis.
		Vec3 leftTangent = CrossProduct3D(I, leftNormal).GetNormalized();
		Vec3 rightTangent = CrossProduct3D(I, rightNormal).GetNormalized();

		// --- The bitangent for the side follows the cylinder axis.
		Vec3 sideBitangent = I;

		// --- Fallback tangent (Similar to spheres but use J this time if there's a degenerate case)
		if (leftTangent == Vec3::ZERO)
		{
			leftTangent = J;
		}

		if (rightTangent == Vec3::ZERO)
		{
			rightTangent = J;
		}

		// --- Calculate side UVs.
		float uLeft = RangeMapClamped((float)sliceCount, 0.f, (float)numSlices, UVs.m_mins.x, UVs.m_maxs.x);
		float uRight = RangeMapClamped((float)(sliceCount + 1), 0.f, (float)numSlices, UVs.m_mins.x, UVs.m_maxs.x);
		float vBottom = UVs.m_mins.y;
		float vTop = UVs.m_maxs.y;

		Vec2 sideBottomLeftUV = Vec2(uLeft, vBottom);
		Vec2 sideBottomRightUV = Vec2(uRight, vBottom);
		Vec2 sideTopLeftUV = Vec2(uLeft, vTop);
		Vec2 sideTopRightUV = Vec2(uRight, vTop);

		// --- Calculate cap UVs.
		Vec2 bottomLeftUV(RangeMapClamped(cos0, -1.f, 1.f, UVs.m_mins.x, UVs.m_maxs.x), RangeMapClamped(-sin0, -1.f, 1.f, UVs.m_mins.y, UVs.m_maxs.y));
		Vec2 bottomRightUV(RangeMapClamped(cos1, -1.f, 1.f, UVs.m_mins.x, UVs.m_maxs.x), RangeMapClamped(-sin1, -1.f, 1.f, UVs.m_mins.y, UVs.m_maxs.y));
		Vec2 topLeftUV(RangeMapClamped(cos0, -1.f, 1.f, UVs.m_mins.x, UVs.m_maxs.x), RangeMapClamped(sin0, -1.f, 1.f, UVs.m_mins.y, UVs.m_maxs.y));
		Vec2 topRightUV(RangeMapClamped(cos1, -1.f, 1.f, UVs.m_mins.x, UVs.m_maxs.x), RangeMapClamped(sin1, -1.f, 1.f, UVs.m_mins.y, UVs.m_maxs.y));

		// Calculate cap tangents, bitangents, and normals.
		Vec3 bottomNormal = -I;
		Vec3 topNormal = I;
		Vec3 capTangent = J;
		Vec3 bottomBitangent = CrossProduct3D(bottomNormal, capTangent).GetNormalized();
		Vec3 topBitangent = CrossProduct3D(topNormal, capTangent).GetNormalized();

		unsigned int index = (unsigned int)verts.size();

		// --- Smooth cylinder side
		verts.push_back(VertexPCUTBN(bottomLeft, color, sideBottomLeftUV, leftTangent, sideBitangent, leftNormal));
		verts.push_back(VertexPCUTBN(bottomRight, color, sideBottomRightUV, rightTangent, sideBitangent, rightNormal));
		verts.push_back(VertexPCUTBN(topRight, color, sideTopRightUV, rightTangent, sideBitangent, rightNormal));

		verts.push_back(VertexPCUTBN(bottomLeft, color, sideBottomLeftUV, leftTangent, sideBitangent, leftNormal));
		verts.push_back(VertexPCUTBN(topRight, color, sideTopRightUV, rightTangent, sideBitangent, rightNormal));
		verts.push_back(VertexPCUTBN(topLeft, color, sideTopLeftUV, leftTangent, sideBitangent, leftNormal));

		// --- Flat bottom cap
		verts.push_back(VertexPCUTBN(bottomCenter, color, centerUV, capTangent, bottomBitangent, bottomNormal));
		verts.push_back(VertexPCUTBN(bottomRight, color, bottomRightUV, capTangent, bottomBitangent, bottomNormal));
		verts.push_back(VertexPCUTBN(bottomLeft, color, bottomLeftUV, capTangent, bottomBitangent, bottomNormal));

		// --- Flat top cap
		verts.push_back(VertexPCUTBN(topCenter, color, centerUV, capTangent, topBitangent, topNormal));
		verts.push_back(VertexPCUTBN(topLeft, color, topLeftUV, capTangent, topBitangent, topNormal));
		verts.push_back(VertexPCUTBN(topRight, color, topRightUV, capTangent, topBitangent, topNormal));

		for (unsigned int localIndex = 0; localIndex < 12; localIndex++)
		{
			indices.push_back(index + localIndex);
		}
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForCone3D(std::vector<VertexPCUTBN>& verts, std::vector<unsigned int>& indices, const Vec3& start, const Vec3& end, float radius, const Rgba8& color, const AABB2& UVs, int numSlices)
{
	if (radius <= 0.f || numSlices < 3)
	{
		return;
	}

	Vec3 axis = end - start;
	float height = axis.GetLength();

	if (height <= 0.f)
	{
		return;
	}

	Vec3 I = axis / height;

	Vec3 referenceAxis;
	if (fabsf(I.z) < 0.999f)
	{
		referenceAxis = Vec3(0.f, 0.f, 1.f);
	}
	else
	{
		referenceAxis = Vec3(0.f, 1.f, 0.f);
	}

	Vec3 J = CrossProduct3D(referenceAxis, I).GetNormalized();
	Vec3 K = CrossProduct3D(I, J).GetNormalized();

	Vec3 bottomCenter = start;
	Vec3 tip = end;

	float degreesPerSlice = 360.f / (float)numSlices;

	Vec2 centerUV = Vec2(0.5f * (UVs.m_mins.x + UVs.m_maxs.x), 0.5f * (UVs.m_mins.y + UVs.m_maxs.y));
	Vec2 tipUV = Vec2(0.5f * (UVs.m_mins.x + UVs.m_maxs.x), UVs.m_maxs.y);

	for (int i = 0; i < numSlices; i++)
	{
		float theta0 = degreesPerSlice * (float)i;
		float theta1 = degreesPerSlice * (float)(i + 1);

		float cos0 = CosDegrees(theta0);
		float sin0 = SinDegrees(theta0);
		float cos1 = CosDegrees(theta1);
		float sin1 = SinDegrees(theta1);

		Vec3 left = (J * (radius * cos0)) + (K * (radius * sin0));
		Vec3 right = (J * (radius * cos1)) + (K * (radius * sin1));

		Vec3 bottomLeft = bottomCenter + left;
		Vec3 bottomRight = bottomCenter + right;

		Vec2 bottomLeftUV(RangeMapClamped(cos0, -1.f, 1.f, UVs.m_mins.x, UVs.m_maxs.x), RangeMapClamped(-sin0, -1.f, 1.f, UVs.m_mins.y, UVs.m_maxs.y));
		Vec2 bottomRightUV(RangeMapClamped(cos1, -1.f, 1.f, UVs.m_mins.x, UVs.m_maxs.x), RangeMapClamped(-sin1, -1.f, 1.f, UVs.m_mins.y, UVs.m_maxs.y));

		// Bottom cap
		AddVertsForTriangle3D(verts, indices, bottomCenter, bottomRight, bottomLeft, color, centerUV, bottomRightUV, bottomLeftUV);

		// Cone side
		AddVertsForTriangle3D(verts, indices, tip, bottomLeft, bottomRight, color, tipUV, bottomLeftUV, bottomRightUV);
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForOBB3D(std::vector<VertexPCUTBN>& verts, std::vector<unsigned int>& indices, OBB3 orientedBox, Rgba8 color)
{
	Vec3 center = orientedBox.m_center;
	Vec3 iBasis = orientedBox.m_iBasisNormal * orientedBox.m_halfDimensions.x;
	Vec3 jBasis = orientedBox.m_jBasisNormal * orientedBox.m_halfDimensions.y;
	Vec3 kBasis = orientedBox.m_kBasisNormal * orientedBox.m_halfDimensions.z;

	Vec3 c000 = center - iBasis - jBasis - kBasis;
	Vec3 c001 = center - iBasis - jBasis + kBasis;
	Vec3 c010 = center - iBasis + jBasis - kBasis;
	Vec3 c011 = center - iBasis + jBasis + kBasis;

	Vec3 c100 = center + iBasis - jBasis - kBasis;
	Vec3 c101 = center + iBasis - jBasis + kBasis;
	Vec3 c110 = center + iBasis + jBasis - kBasis;
	Vec3 c111 = center + iBasis + jBasis + kBasis;

	Vec2 uvBottomLeft(0.f, 0.f);
	Vec2 uvBottomRight(1.f, 0.f);
	Vec2 uvTopRight(1.f, 1.f);
	Vec2 uvTopLeft(0.f, 1.f);

	// +I face
	AddVertsForQuad3D(verts, indices, c101, c100, c110, c111, color, uvBottomLeft, uvBottomRight, uvTopRight, uvTopLeft);

	// -I face
	AddVertsForQuad3D(verts, indices, c011, c010, c000, c001, color, uvBottomLeft, uvBottomRight, uvTopRight, uvTopLeft);

	// +J face
	AddVertsForQuad3D(verts, indices, c111, c110, c010, c011, color, uvBottomLeft, uvBottomRight, uvTopRight, uvTopLeft);

	// -J face
	AddVertsForQuad3D(verts, indices, c001, c000, c100, c101, color, uvBottomLeft, uvBottomRight, uvTopRight, uvTopLeft);

	// +K face
	AddVertsForQuad3D(verts, indices, c001, c101, c111, c011, color, uvBottomLeft, uvBottomRight, uvTopRight, uvTopLeft);

	// -K face
	AddVertsForQuad3D(verts, indices, c000, c010, c110, c100, color, uvBottomLeft, uvBottomRight, uvTopRight, uvTopLeft);
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForArrow3D(std::vector<VertexPCUTBN>& verts, std::vector<unsigned int>& indices, Vec3 const& start, Vec3 const& end, float radius, Rgba8 const& color, int numSlices)
{
	Vec3 axis = end - start;
	float length = axis.GetLength();

	if (length <= 0.f)
	{
		return;
	}

	Vec3 direction = axis.GetNormalized();

	float arrowheadOffset = 0.25f;
	float radiusScaleFactor = 0.25f;
	float headLength = length * arrowheadOffset;
	float stemLength = length - headLength;

	Vec3 stemEnd = start + (direction * stemLength);
	AddVertsForCylinder3D(verts, indices, start, stemEnd, radius * radiusScaleFactor, color, AABB2::ZERO_TO_ONE, numSlices);
	AddVertsForCone3D(verts, indices, stemEnd, end, radius, color, AABB2::ZERO_TO_ONE, numSlices);
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForAABB3D(std::vector<VertexPCUTBN>& verts, const AABB3& bounds, const Rgba8& singleColor, const AABB2& UVs)
{
	Vec3 c000(bounds.m_mins.x, bounds.m_mins.y, bounds.m_mins.z);
	Vec3 c001(bounds.m_mins.x, bounds.m_mins.y, bounds.m_maxs.z);
	Vec3 c010(bounds.m_mins.x, bounds.m_maxs.y, bounds.m_mins.z);
	Vec3 c011(bounds.m_mins.x, bounds.m_maxs.y, bounds.m_maxs.z);

	Vec3 c100(bounds.m_maxs.x, bounds.m_mins.y, bounds.m_mins.z);
	Vec3 c101(bounds.m_maxs.x, bounds.m_mins.y, bounds.m_maxs.z);
	Vec3 c110(bounds.m_maxs.x, bounds.m_maxs.y, bounds.m_mins.z);
	Vec3 c111(bounds.m_maxs.x, bounds.m_maxs.y, bounds.m_maxs.z);

	Vec2 uvBottomLeft(UVs.m_mins.x, UVs.m_mins.y);
	Vec2 uvBottomRight(UVs.m_maxs.x, UVs.m_mins.y);
	Vec2 uvTopRight(UVs.m_maxs.x, UVs.m_maxs.y);
	Vec2 uvTopLeft(UVs.m_mins.x, UVs.m_maxs.y);

	AddVertsForQuad3D(verts, c101, c100, c110, c111, singleColor, uvTopLeft, uvBottomLeft, uvBottomRight, uvTopRight);
	AddVertsForQuad3D(verts, c011, c010, c000, c001, singleColor, uvTopLeft, uvBottomLeft, uvBottomRight, uvTopRight);
	AddVertsForQuad3D(verts, c111, c110, c010, c011, singleColor, uvTopLeft, uvBottomLeft, uvBottomRight, uvTopRight);
	AddVertsForQuad3D(verts, c001, c000, c100, c101, singleColor, uvTopLeft, uvBottomLeft, uvBottomRight, uvTopRight);
	AddVertsForQuad3D(verts, c011, c001, c101, c111, singleColor, uvTopRight, uvTopLeft, uvBottomLeft, uvBottomRight);
	AddVertsForQuad3D(verts, c000, c010, c110, c100, singleColor, uvBottomLeft, uvBottomRight, uvTopRight, uvTopLeft);
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForAABB3D(std::vector<VertexPCUTBN>& verts, const AABB3& bounds, std::vector<Rgba8>& colors, const AABB2& UVs)
{
	Vec3 c000(bounds.m_mins.x, bounds.m_mins.y, bounds.m_mins.z);
	Vec3 c001(bounds.m_mins.x, bounds.m_mins.y, bounds.m_maxs.z);
	Vec3 c010(bounds.m_mins.x, bounds.m_maxs.y, bounds.m_mins.z);
	Vec3 c011(bounds.m_mins.x, bounds.m_maxs.y, bounds.m_maxs.z);

	Vec3 c100(bounds.m_maxs.x, bounds.m_mins.y, bounds.m_mins.z);
	Vec3 c101(bounds.m_maxs.x, bounds.m_mins.y, bounds.m_maxs.z);
	Vec3 c110(bounds.m_maxs.x, bounds.m_maxs.y, bounds.m_mins.z);
	Vec3 c111(bounds.m_maxs.x, bounds.m_maxs.y, bounds.m_maxs.z);

	AddVertsForQuad3D(verts, c101, c100, c110, c111, colors[0], UVs);
	AddVertsForQuad3D(verts, c011, c010, c000, c001, colors[1], UVs);
	AddVertsForQuad3D(verts, c111, c110, c010, c011, colors[2], UVs);
	AddVertsForQuad3D(verts, c001, c000, c100, c101, colors[3], UVs);
	AddVertsForQuad3D(verts, c011, c001, c101, c111, colors[4], UVs);
	AddVertsForQuad3D(verts, c000, c010, c110, c100, colors[5], UVs);
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForBillboardQuad3D(std::vector<VertexPCUTBN>& verts, Vec2 const& size, Vec2 const& pivot, AABB2 const& uvs, Rgba8 const& color)
{
	float left = -pivot.x * size.x;
	float right = left + size.x;
	float bottom = -pivot.y * size.y;
	float top = bottom + size.y;

	Vec3 bottomLeft(0.f, left, bottom);
	Vec3 bottomRight(0.f, right, bottom);
	Vec3 topRight(0.f, right, top);
	Vec3 topLeft(0.f, left, top);

	AddVertsForBillboardQuad3D(verts, bottomLeft, bottomRight, topRight, topLeft, color, uvs);
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void AddVertsForBillboardQuad3D(std::vector<VertexPCUTBN>& verts, Vec3 const& bottomLeft, Vec3 const& bottomRight, Vec3 const& topRight, Vec3 const& topLeft, Rgba8 const& color, AABB2 const& uvs)
{
	Vec3 tangent = Vec3::ZERO;
	Vec3 biTangent = Vec3::ZERO;
	Vec3 normal = Vec3::ZERO;

	Vec2 uvBottomLeft = Vec2(uvs.m_mins.x, uvs.m_maxs.y);
	Vec2 uvBottomRight = Vec2(uvs.m_maxs.x, uvs.m_maxs.y);
	Vec2 uvTopRight = Vec2(uvs.m_maxs.x, uvs.m_mins.y);
	Vec2 uvTopLeft = Vec2(uvs.m_mins.x, uvs.m_mins.y);

	verts.push_back(VertexPCUTBN(topLeft, color, uvTopLeft, tangent, biTangent, normal));
	verts.push_back(VertexPCUTBN(bottomLeft, color, uvBottomLeft, tangent, biTangent, normal));
	verts.push_back(VertexPCUTBN(bottomRight, color, uvBottomRight, tangent, biTangent, normal));

	verts.push_back(VertexPCUTBN(topRight, color, uvTopRight, tangent, biTangent, normal));
	verts.push_back(VertexPCUTBN(topLeft, color, uvTopLeft, tangent, biTangent, normal));
	verts.push_back(VertexPCUTBN(bottomRight, color, uvBottomRight, tangent, biTangent, normal));
}

#pragma endregion VertexPCUTBN

//--------------------------------------------------------------------------------------------------------------------------------------------------
void GenerateNormalsPerSurface(std::vector<VertexPCUTBN>& verts)
{
	if (verts.empty())	return;
	GUARANTEE_OR_DIE((verts.size() % 3) == 0, "GenerateNormalsPerSurface requires triangle-list verts");

	for (int vertIndex = 0; vertIndex < (int)verts.size(); vertIndex += 3)
	{
		VertexPCUTBN& v0 = verts[vertIndex + 0];
		VertexPCUTBN& v1 = verts[vertIndex + 1];
		VertexPCUTBN& v2 = verts[vertIndex + 2];

		Vec3 edge01 = v1.m_position - v0.m_position;
		Vec3 edge02 = v2.m_position - v0.m_position;

		Vec3 surfaceNormal = CrossProduct3D(edge01, edge02);
		if (surfaceNormal.GetLengthSquared() > 0.f)
		{
			surfaceNormal = surfaceNormal.GetNormalized();
		}
		else
		{
			surfaceNormal = Vec3(0.f, 0.f, 1.f);
		}

		v0.m_normal = surfaceNormal;
		v1.m_normal = surfaceNormal;
		v2.m_normal = surfaceNormal;
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void GenerateNormalsPerVertex(std::vector<VertexPCUTBN>& verts)
{
	if (verts.empty())	return;
	GUARANTEE_OR_DIE((verts.size() % 3) == 0, "GenerateNormalsPerSurface requires triangle-list verts");

	for (VertexPCUTBN& vert : verts)
	{
		vert.m_normal = Vec3::ZERO;
	}

	for (int vertIndex = 0; vertIndex < (int)verts.size(); vertIndex += 3)
	{
		VertexPCUTBN& v0 = verts[vertIndex + 0];
		VertexPCUTBN& v1 = verts[vertIndex + 1];
		VertexPCUTBN& v2 = verts[vertIndex + 2];

		Vec3 edge01 = v1.m_position - v0.m_position;
		Vec3 edge02 = v2.m_position - v0.m_position;

		Vec3 surfaceNormal = CrossProduct3D(edge01, edge02);
		if (surfaceNormal.GetLengthSquared() > 0.f)
		{
			surfaceNormal = surfaceNormal.GetNormalized();
		}
		else
		{
			continue;
		}

		for (VertexPCUTBN& vert : verts)
		{
			if (AreVectorsAlmostEqual(vert.m_position, v0.m_position) || AreVectorsAlmostEqual(vert.m_position, v1.m_position) || AreVectorsAlmostEqual(vert.m_position, v2.m_position))
			{
				vert.m_normal += surfaceNormal;
			}
		}
	}

	for (VertexPCUTBN& vert : verts)
	{
		if (vert.m_normal.GetLengthSquared() > 0.f)
		{
			vert.m_normal = vert.m_normal.GetNormalized();
		}
		else
		{
			vert.m_normal = Vec3(0.f, 0.f, 1.f);
		}
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void GenerateNormalsFromSmoothingGroups(std::vector<VertexPCUTBN>& verts, std::vector<unsigned int> const& indexes, std::vector<int> smoothingGroup)
{
	if (verts.empty())	return;
	if (indexes.empty())	return;

	GUARANTEE_OR_DIE((verts.size() % 3) == 0, "GenerateNormalsPerSurface requires triangle-list verts");
	GUARANTEE_OR_DIE(indexes.size() / 3 == smoothingGroup.size(), "Smoothing group count must match triangle count");

	for (VertexPCUTBN& vert : verts)
	{
		vert.m_normal = Vec3::ZERO;
	}

	int triangleCount = (int)indexes.size() / 3;

	for (int triangleIndex = 0; triangleIndex < triangleCount; triangleIndex++)
	{
		int indexStart = triangleIndex * 3;

		unsigned int i0 = indexes[indexStart + 0];
		unsigned int i1 = indexes[indexStart + 1];
		unsigned int i2 = indexes[indexStart + 2];

		GUARANTEE_OR_DIE(i0 < verts.size(), "GenerateNormalsFromSmoothingGroups index out of range");
		GUARANTEE_OR_DIE(i1 < verts.size(), "GenerateNormalsFromSmoothingGroups index out of range");
		GUARANTEE_OR_DIE(i2 < verts.size(), "GenerateNormalsFromSmoothingGroups index out of range");

		VertexPCUTBN& v0 = verts[i0];
		VertexPCUTBN& v1 = verts[i1];
		VertexPCUTBN& v2 = verts[i2];

		Vec3 edge01 = v1.m_position - v0.m_position;
		Vec3 edge02 = v2.m_position - v0.m_position;

		Vec3 surfaceNormal = CrossProduct3D(edge01, edge02);

		if (surfaceNormal.GetLengthSquared() <= 0.f)
		{
			continue;
		}

		surfaceNormal = surfaceNormal.GetNormalized();

		int currentSmoothingGroup = smoothingGroup[triangleIndex];

		if (currentSmoothingGroup == 0)
		{
			// Smoothing off: this triangle should be flat shaded.
			v0.m_normal = surfaceNormal;
			v1.m_normal = surfaceNormal;
			v2.m_normal = surfaceNormal;
		}
		else
		{
			// Smoothing on: accumulate surface normals.
			v0.m_normal += surfaceNormal;
			v1.m_normal += surfaceNormal;
			v2.m_normal += surfaceNormal;
		}
	}

	for (VertexPCUTBN& vert : verts)
	{
		if (vert.m_normal.GetLengthSquared() > 0.f)
		{
			vert.m_normal = vert.m_normal.GetNormalized();
		}
		else
		{
			vert.m_normal = Vec3(0.f, 0.f, 1.f);
		}
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void Indexify(std::vector<VertexPCUTBN>& verts, std::vector<unsigned int>& indexes)
{
	std::vector<VertexPCUTBN> uniqueVerts;
	std::vector<unsigned int> newIndexes;

	uniqueVerts.reserve(verts.size());
	newIndexes.reserve(verts.size());

	for (int vertIndex = 0; vertIndex < (int)verts.size(); vertIndex++)
	{
		VertexPCUTBN const& currentVert = verts[vertIndex];

		bool didFindExistingVert = false;
		unsigned int existingVertIndex = 0;

		for (int uniqueVertIndex = 0; uniqueVertIndex < (int)uniqueVerts.size(); uniqueVertIndex++)
		{
			if (IsVertexPCUTBNEqual(currentVert, uniqueVerts[uniqueVertIndex]))
			{
				didFindExistingVert = true;
				existingVertIndex = (unsigned int)uniqueVertIndex;
				break;
			}
		}

		if (didFindExistingVert)
		{
			newIndexes.push_back(existingVertIndex);
		}
		else
		{
			unsigned int newVertIndex = (unsigned int)uniqueVerts.size();
			uniqueVerts.push_back(currentVert);
			newIndexes.push_back(newVertIndex);
		}
	}

	verts = uniqueVerts;
	indexes = newIndexes;
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void GenerateTangentsFromUVs(std::vector<VertexPCUTBN>& verts, std::vector<unsigned int>& indexes)
{
	if (verts.empty())		return;
	if (indexes.empty())	return;
	GUARANTEE_OR_DIE((indexes.size() % 3) == 0, "GenerateNormalsPerSurface requires triangle-list verts");

	for (VertexPCUTBN vert : verts)
	{
		vert.m_tangent = Vec3::ZERO;
		vert.m_bitangent = Vec3::ZERO;
	}

	for (int index = 0; index < (int)indexes.size(); index += 3)
	{
		unsigned int i0	= indexes[index + 0];
		unsigned int i1	= indexes[index + 1];
		unsigned int i2 = indexes[index + 2];

		VertexPCUTBN& v0 = verts[i0];
		VertexPCUTBN& v1 = verts[i1];
		VertexPCUTBN& v2 = verts[i2];

		Vec3 edge01 = v1.m_position - v0.m_position;
		Vec3 edge02 = v2.m_position - v0.m_position;

		Vec2 uv01 = v1.m_uvTexCoords - v0.m_uvTexCoords;
		Vec2 uv02 = v2.m_uvTexCoords - v0.m_uvTexCoords;

		float determinant = uv01.x * uv02.y - uv02.x - uv01.y;

		Vec3 tangent   = Vec3::ZERO;
		Vec3 bitangent = Vec3::ZERO;

		if (AbsValue(determinant) < EPSILON)
		{
			Vec3 normal = v0.m_normal;

			if (normal.GetLengthSquared() <= 0.f)
			{
				normal = Vec3(0.f, 0.f, 1.f);
			}
			else
			{
				normal = normal.GetNormalized();
			}

			Vec3 referenceAxis = Vec3(0.f, 0.f, 1.f);
			if (AbsValue(DotProduct3D(normal, referenceAxis) > 1.f - EPSILON))
			{
				referenceAxis = Vec3(0.f, 1.f, 0.f);
			}
			tangent = CrossProduct3D(referenceAxis, normal);
			tangent = tangent.GetNormalized();

			bitangent = CrossProduct3D(normal, tangent);
			bitangent = bitangent.GetNormalized();
		}
		else
		{
			float inverseDeterminant = 1.f / determinant;

			tangent = inverseDeterminant * ((uv02.y * edge01) - (uv01.y * edge02));
			bitangent = inverseDeterminant * ((-uv02.x * edge01) + (uv01.x * edge02));

			if (tangent.GetLengthSquared() > 0.f)
			{
				tangent = tangent.GetNormalized();
			}

			if (bitangent.GetLengthSquared() > 0.f)
			{
				bitangent = bitangent.GetNormalized();
			}
		}

		v0.m_tangent += tangent;
		v1.m_tangent += tangent;
		v2.m_tangent += tangent;

		v0.m_bitangent += bitangent;
		v1.m_bitangent += bitangent;
		v2.m_bitangent += bitangent;
	}

	for (VertexPCUTBN& vert : verts)
	{
		Vec3 normal = vert.m_normal;

		if (normal.GetLengthSquared() <= 0.f)
		{
			normal = Vec3(0.f, 0.f, 1.f);
		}
		else
		{
			normal = normal.GetNormalized();
		}

		Vec3 tangent = vert.m_tangent;

		if (tangent.GetLengthSquared() <= 0.f)
		{
			Vec3 referenceAxis = Vec3(0.f, 0.f, 1.f);

			if (AbsValue(DotProduct3D(normal, referenceAxis)) > 0.999f)
			{
				referenceAxis = Vec3(0.f, 1.f, 0.f);
			}

			tangent = CrossProduct3D(referenceAxis, normal);
		}

		// Gram-Schmidt orthogonalize tangent against normal.
		tangent = tangent - (DotProduct3D(tangent, normal) * normal);

		if (tangent.GetLengthSquared() > 0.f)
		{
			tangent = tangent.GetNormalized();
		}
		else
		{
			tangent = Vec3(1.f, 0.f, 0.f);
		}

		Vec3 bitangent = CrossProduct3D(normal, tangent);

		if (bitangent.GetLengthSquared() > 0.f)
		{
			bitangent = bitangent.GetNormalized();
		}
		else
		{
			bitangent = Vec3(0.f, 1.f, 0.f);
		}

		vert.m_normal = normal;
		vert.m_tangent = tangent;
		vert.m_bitangent = bitangent;
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
void GenerateTangentsArbitrary(std::vector<VertexPCUTBN>& verts, std::vector<unsigned int>& indexes)
{
	UNUSED(indexes); // TODO: Refactor to not include indexes
	for (VertexPCUTBN& vert : verts)
	{
		Vec3 normal = vert.m_normal;

		if (normal.GetLengthSquared() <= 0.f)
		{
			normal = Vec3(0.f, 0.f, 1.f);
		}
		else
		{
			normal = normal.GetNormalized();
		}

		Vec3 referenceAxis = Vec3(0.f, 0.f, 1.f);

		if (AbsValue(DotProduct3D(normal, referenceAxis)) > 0.999f)
		{
			referenceAxis = Vec3(0.f, 1.f, 0.f);
		}

		Vec3 tangent = CrossProduct3D(referenceAxis, normal);

		if (tangent.GetLengthSquared() > 0.f)
		{
			tangent = tangent.GetNormalized();
		}
		else
		{
			tangent = Vec3(1.f, 0.f, 0.f);
		}

		Vec3 bitangent = CrossProduct3D(normal, tangent);

		if (bitangent.GetLengthSquared() > 0.f)
		{
			bitangent = bitangent.GetNormalized();
		}
		else
		{
			bitangent = Vec3(0.f, 1.f, 0.f);
		}

		vert.m_normal = normal;
		vert.m_tangent = tangent;
		vert.m_bitangent = bitangent;
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------------
bool IsVertexPCUTBNEqual(VertexPCUTBN compareA, VertexPCUTBN compareB)
{
	return (AreVectorsAlmostEqual(compareA.m_position, compareB.m_position)
		&& AreColorsEqual(compareA.m_color, compareB.m_color)
		&& AreVectorsAlmostEqual(compareA.m_uvTexCoords, compareB.m_uvTexCoords)
		&& AreVectorsAlmostEqual(compareA.m_tangent, compareB.m_tangent)
		&& AreVectorsAlmostEqual(compareA.m_bitangent, compareB.m_bitangent)
		&& AreVectorsAlmostEqual(compareA.m_normal, compareB.m_normal));
}