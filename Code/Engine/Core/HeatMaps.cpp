#include "Engine/Core/HeatMaps.hpp"

#include "Engine/Math/AABB2.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/Rgba8.hpp"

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
	int tileIndex = tileCoords.x + (m_dimensions.x * tileCoords.y);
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
float TileHeatMap::GetHeatValue(int index) const
{
	return m_values[index];
}

//-----------------------------------------------------------------------------------------------
IntVec2 TileHeatMap::GetDimensions() const
{
	return m_dimensions;
}

//-----------------------------------------------------------------------------------------------
void TileHeatMap::AddVertsForDebugDraw(std::vector<Vertex>& verts, AABB2 totalBounds, FloatRange valueRange, Rgba8 lowColor, Rgba8 highColor, float specialValue, Rgba8 specialColor)
{
	int tileCount = m_dimensions.x * m_dimensions.y;
	float xLength = totalBounds.m_maxs.x - totalBounds.m_mins.x;
	float yLength = totalBounds.m_maxs.y - totalBounds.m_mins.y;
	float tileWidth = xLength / (float)m_dimensions.x;
	float tileHeight = yLength / (float)m_dimensions.y;

	for (int tileIndex = 0; tileIndex < tileCount; tileIndex++)
	{
		float value = m_values[tileIndex];

		int tileX = tileIndex % m_dimensions.x;
		int tileY = tileIndex / m_dimensions.x;

		Vec2 mins(totalBounds.m_mins.x + tileX * tileWidth, totalBounds.m_mins.y + tileY * tileHeight);
		Vec2 maxs(mins.x + tileWidth, mins.y + tileHeight);
		AABB2 tileQuadCoords(mins, maxs);

		Rgba8 color;

		if (value == specialValue)
		{
			color = specialColor;
		}
		else
		{
			float t = RangeMapClamped(value, valueRange.m_min, valueRange.m_max, 0.f, 1.f);
			color.Interpolate(lowColor, highColor, t);
		}

		AddVertsForAABB2D(verts, tileQuadCoords, color);
	}
}

//-----------------------------------------------------------------------------------------------
void TileHeatMap::PopulateDistanceField(TileHeatMap const& solidMap, IntVec2 const& startCoords)
{
	SetHeatValue(startCoords, 0.f);
	//IntVec2 west(-1, 0);
	//IntVec2 east(1, 0);
	//IntVec2 north(0, 1);
	//IntVec2 south(0, -1);
	bool isNumberMarked = false;
	float maxCost = 9999.f;
	
	int solidMapXLength = solidMap.m_dimensions.x;
	int solidMapYLength = solidMap.m_dimensions.y;
	for (float currentHeatValue = 1.f; currentHeatValue < maxCost; currentHeatValue += 1.f)
	{
		isNumberMarked = false;
		for (int heatMapIndex = 0; heatMapIndex < solidMapXLength * solidMapYLength; heatMapIndex++)
		{

			int xHeat = heatMapIndex % solidMapXLength;
			int yHeat = heatMapIndex / solidMapXLength;
			IntVec2 currentHeatMapCoords = IntVec2(xHeat, yHeat);
			if (currentHeatMapCoords == startCoords)
			{
				continue;
			}

			SetHeatValue(currentHeatMapCoords, maxCost);
		}
	}


}

//RaycastResult2D TileHeatMap::Raycast(Vec2 startPos, Vec2 forwardNormal, float maxLength, TileHeatMap const& heatMap)
//{
//	return RaycastResult2D();
//}
