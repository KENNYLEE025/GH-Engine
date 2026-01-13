#pragma once

#include "Engine/Math/IntVec2.hpp"

#include "Engine/Core/Vertex.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/FloatRange.hpp"

#include <vector>

constexpr float SOLID_TILE = 999999.f;
constexpr float MAX_NON_SOLID_TILE = 100000.f;

//------------------------------------------------------------------------------------------------
class TileHeatMap
{
public:
	TileHeatMap(IntVec2 const& dimensions);
	~TileHeatMap();

	void		SetAllValues(float values);
	void		SetHeatValue(IntVec2 tileCoords, float value);
	void		SetHeatValue(int tileIndex, float value);
	float		GetHeatValue(int index) const;
	IntVec2		GetDimensions() const;
	bool		IsTileInBounds(IntVec2 coords);

	// Helper functions for index to tile conversions
	int			GetIndexFromCoords(IntVec2 tileIndex);
	IntVec2		GetCoordsFromIndex(int index);

	int			GetHeatMapMaxNonSolidValue() const;
	
	void		PopulateDistanceField(TileHeatMap const& solidMap, IntVec2 const& startCoords);
	void		PopulateDistanceField(TileHeatMap const& solidMap, std::vector<IntVec2> const& startCoords);

	void		AddVertsForDebugDraw(std::vector<Vertex>& verts, AABB2 totalBounds, FloatRange valueRange = FloatRange(0.f, 1.f), Rgba8 lowColor = Rgba8(0, 0, 0, 100), Rgba8 highColor = Rgba8(255, 255, 255, 100), float specialValue = SOLID_TILE, Rgba8 specialColor = Rgba8(255, 0, 255));

protected:
	IntVec2				m_dimensions		= IntVec2::ZERO;
	float*				m_values			= nullptr;
	int					m_maxNonSolidValue	= 0;
};