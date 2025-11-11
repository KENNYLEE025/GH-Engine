#pragma once
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Renderer/Texture.hpp"

class SpriteSheet;

class SpriteDefinition
{
	friend class SpriteSheet;

public:
	SpriteDefinition() = default;
	AABB2 GetUVs() const;
	SpriteSheet const& GetSpriteSheet() const;

protected:
	SpriteSheet const* m_spriteSheet = nullptr;
	int m_spriteSheetIndex = -1;

public:
	AABB2 m_UVs;
};