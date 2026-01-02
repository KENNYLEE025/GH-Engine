#include "Engine/Core/TileHeatMap.hpp"

#include "Engine/Core/Rgba8.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/IntVec2.hpp"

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
			color = lowColor.Interpolate(lowColor, highColor, t);
		}

		AddVertsForAABB2D(verts, tileQuadCoords, color);
	}
}

//-----------------------------------------------------------------------------------------------
void TileHeatMap::PopulateDistanceField(TileHeatMap const& solidMap, IntVec2 const& startCoords)
{
	// First set all values to max value
	float maxCost = 9999.f;
	
	int totalTiles = m_dimensions.x * m_dimensions.y;

	for (int i = 0; i < totalTiles; i++)
	{
		m_values[i] = maxCost;
	}

	// Start index validation
	int startIndex = GetIndexFromCoords(startCoords);
	if (startIndex < 0 || startIndex >= totalTiles)
	{
		return;
	}

	m_values[startIndex] = 0.f;

	IntVec2 cardinalDirection[4] = { IntVec2(-1, 0), IntVec2(1, 0), IntVec2(0, 1), IntVec2(0, -1) };

	for (float currentHeat = 1.f; currentHeat < maxCost; currentHeat += 1.f)
	{
		bool isHeatValueMarked = false;

		for (int tileIndex = 0; tileIndex < totalTiles; ++tileIndex)
		{
			if (m_values[tileIndex] != (currentHeat - 1.f))
			{
				continue;
			}

			int tileX = tileIndex % m_dimensions.x;
			int tileY = tileIndex / m_dimensions.x;
			IntVec2 currentPos = IntVec2(tileX, tileY);

			for (int direction = 0; direction < 4; direction++)
			{
				IntVec2 adjacentCoords = currentPos + cardinalDirection[direction];

				if (!IsTileInBounds(adjacentCoords))
				{
					continue;
				}

				int nbIndex = adjacentCoords.x + (m_dimensions.x * adjacentCoords.y);
				if (nbIndex < 0 || nbIndex >= totalTiles)
				{
					continue;
				}

				if (solidMap.m_values[nbIndex] != 0.f)
				{
					continue;
				}

				if (m_values[nbIndex] > currentHeat)
				{
					m_values[nbIndex] = currentHeat;
					isHeatValueMarked = true;
				}
			}
		}
		
		if (!isHeatValueMarked)
		{
			break;
		}
	}
}

//-----------------------------------------------------------------------------------------------
void TileHeatMap::PopulateDistanceField(TileHeatMap const& solidMap, std::vector<IntVec2> const& startCoords)
{
	// --- Initialize dimensions + set all values to zero --- 
	float const maxCost = 9999.f;
	int totalTiles = m_dimensions.x * m_dimensions.y;

	for (int i = 0; i < totalTiles; ++i)
	{
		m_values[i] = maxCost;
	}

	// --- Setup current and next start tiles --- 
	std::vector<IntVec2> currentProcessingTile;
	std::vector<IntVec2> nextProcessingTile;

	currentProcessingTile.reserve(totalTiles);
	nextProcessingTile.reserve(totalTiles);

	// --- Populate current start tiles --- 
	for (IntVec2 const& tilePosition : startCoords)
	{
		if (!IsTileInBounds(tilePosition))
		{
			continue;
		}

		int index = GetIndexFromCoords(tilePosition);
		m_values[index] = 0.f;
		currentProcessingTile.push_back(tilePosition);
	}

	// --- Setup direction and cost for tile processing
	IntVec2 cardinalDirections[4] = {IntVec2(-1, 0), IntVec2(1, 0), IntVec2(0, 1), IntVec2(0, -1)};
	float currentCost = 0.f;

	// --- Process adjacent tiles ---
	while (!currentProcessingTile.empty())
	{
		nextProcessingTile.clear();
		for (IntVec2 const& currentTileToProcess : currentProcessingTile)
		{
			for (IntVec2 direction : cardinalDirections)
			{
				// Case I : Check for out of bounds
				IntVec2 adjacentTile = currentTileToProcess + direction;
				if (!IsTileInBounds(adjacentTile))
				{
					continue;
				}

				// Case II : Check for solid tiles
				int nextIndex = GetIndexFromCoords(adjacentTile);
				if (solidMap.m_values[nextIndex] != 0.f)
				{
					continue;
				}

				// Case III : Check if the adjacent tile's value is less than the new cost
				float newCost = currentCost + 1.f;
				if (m_values[nextIndex] <= newCost)
				{
					continue;
				}

				// If all cases above do not apply, process tile
				m_values[nextIndex] = newCost;
				nextProcessingTile.push_back(adjacentTile);
			}
		}

		currentProcessingTile.swap(nextProcessingTile);
		currentCost += 1.f;
		m_maxNonSolidValue = (int)currentCost;
	}
}

//-----------------------------------------------------------------------------------------------
int TileHeatMap::GetHeatMapMaxNonSolidValue() const
{
	return m_maxNonSolidValue;
}

//-----------------------------------------------------------------------------------------------
bool TileHeatMap::IsTileInBounds(IntVec2 coords)
{
	return (coords.x < 0 || coords.x >= coords.x || coords.y < 0 || coords.y >= coords.y);
}

//-----------------------------------------------------------------------------------------------
int TileHeatMap::GetIndexFromCoords(IntVec2 tileIndex)
{
	return tileIndex.x + tileIndex.y * m_dimensions.x;
}

//-----------------------------------------------------------------------------------------------
IntVec2 TileHeatMap::GetCoordsFromIndex(int index)
{
	int x = index % m_dimensions.x;
	int y = index / m_dimensions.x;
	return IntVec2(x, y);
}