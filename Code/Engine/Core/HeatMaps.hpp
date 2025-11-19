#pragma once

#include "Engine/Math/IntVec2.hpp"

#include "Engine/Core/Vertex.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/FloatRange.hpp"
#include <vector>
class TileHeatMap
{
public:
	TileHeatMap(IntVec2 const& dimensions);
	~TileHeatMap();

	void SetAllValues(float values);
	void SetHeatValue(IntVec2 tileCoords, float value);
	void SetHeatValue(int tileIndex, float value);
	IntVec2 GetHeatValue(int index) const;

	void AddVertsForDebugDraw(std::vector<Vertex>& verts, AABB2 totalBounds, FloatRange valueRange, Rgba8 lowColor, Rgba8 highColor, float specialValue, Rgba8 specialColor);
	
protected:
	IntVec2 m_dimensions;
	float* m_values;

};