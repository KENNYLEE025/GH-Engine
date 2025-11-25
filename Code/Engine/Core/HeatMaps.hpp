#pragma once

#include "Engine/Math/IntVec2.hpp"

#include "Engine/Core/Vertex.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/FloatRange.hpp"
#include "Engine/Math/MathUtils.hpp"

#include <vector>
class TileHeatMap
{
public:
	TileHeatMap(IntVec2 const& dimensions);
	~TileHeatMap();

	void SetAllValues(float values);
	void SetHeatValue(IntVec2 tileCoords, float value);
	void SetHeatValue(int tileIndex, float value);
	float GetHeatValue(int index) const;
	IntVec2 GetDimensions() const;
	
	void AddVertsForDebugDraw(std::vector<Vertex>& verts, AABB2 totalBounds, FloatRange valueRange = FloatRange(0.f, 1.f), Rgba8 lowColor = Rgba8(0, 0, 0, 100), Rgba8 highColor = Rgba8(255, 255, 255, 100), float specialValue = 999999.f, Rgba8 specialColor = Rgba8(255, 0, 255));
	void PopulateDistanceField(TileHeatMap const& solidMap, IntVec2 const& startCoords);
	// RaycastResult2D Raycast(Vec2 startPos, Vec2 forwardNormal, float maxLength, TileHeatMap const& heatMap);

protected:
	IntVec2				m_dimensions = IntVec2::ZERO;
	float*				m_values = nullptr;
};