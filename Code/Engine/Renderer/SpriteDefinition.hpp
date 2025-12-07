#pragma once
#include "Engine/Math/AABB2.hpp"

//------------------------------------------------------------------------------------------------
class SpriteSheet;

//------------------------------------------------------------------------------------------------
class SpriteDefinition
{
	friend class SpriteSheet;

public:
	SpriteDefinition() = default;
	AABB2 GetUVs() const;

protected:
	SpriteSheet const* m_spriteSheet = nullptr;
	int m_spriteSheetIndex = -1;

public:
	AABB2 m_UVs;
};