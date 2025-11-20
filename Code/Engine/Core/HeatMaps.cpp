#include "Engine/Core/HeatMaps.hpp"

#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Math/MathUtils.hpp"

//-----------------------------------------------------------------------------------------------
TileHeatMap::TileHeatMap(IntVec2 const& dimensions)
{
	m_dimensions = dimensions;
	m_values = new float[m_dimensions.x * m_dimensions.y];

	for (int i = 0; i < m_dimensions.x * m_dimensions.y; i++)
	{
		m_values[i] = 0;
	}
}

//-----------------------------------------------------------------------------------------------
TileHeatMap::~TileHeatMap()
{
	delete[] m_values;
	m_values = nullptr;
}

//-----------------------------------------------------------------------------------------------
void TileHeatMap::SetAllValues(float value)
{
	int floatSize = m_dimensions.x * m_dimensions.y;
	for (int i = 0; i < floatSize; i++)
	{
		m_values[i] = value;
	}
}

//-----------------------------------------------------------------------------------------------
void TileHeatMap::SetHeatValue(IntVec2 tileCoords, float value)
{
	int tileIndex = tileCoords.x + (m_dimensions.x + tileCoords.y);
	m_values[tileIndex] = value;
}

//-----------------------------------------------------------------------------------------------
void TileHeatMap::SetHeatValue(int tileIndex, float value)
{
	if (tileIndex < 0 || tileIndex >= m_dimensions.x * m_dimensions.y)
	{
		//ERROR_AND_DIE(Stringf("HeatMap: tileIndex: %i, cannot be set to value: %.2f"), tileIndex, value);
	}

	m_values[tileIndex] = value;
}

//-----------------------------------------------------------------------------------------------
IntVec2 TileHeatMap::GetHeatValue(int index) const
{
	int xDimension = index % m_dimensions.x;
	int yDimension = index / m_dimensions.x;
	return IntVec2(xDimension, yDimension);
}

//-----------------------------------------------------------------------------------------------
void TileHeatMap::AddVertsForDebugDraw(std::vector<Vertex>& verts, AABB2 totalBounds, FloatRange valueRange, Rgba8 lowColor, Rgba8 highColor, float specialValue, Rgba8 specialColor)
{
	for (int tileHeatMapIndex = 0; tileHeatMapIndex < m_dimensions.x * m_dimensions.y; tileHeatMapIndex++)
	{
		if (m_values[tileHeatMapIndex] == specialValue)
		{
			AddVertsForAABB2D(verts, totalBounds, specialColor);
			continue;
		}
		float tileValue = RangeMapClamped(m_values[tileHeatMapIndex], 0.f, 1.f, valueRange.m_min, valueRange.m_max);
		//Rgba8 color = Interpolate(lowColor, highColor, Interpolate(valueRange.m_min, valueRange.m_max));
	}
	
}