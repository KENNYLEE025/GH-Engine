#pragma once

#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Renderer/SpriteDefinition.hpp"
#include "Engine/Renderer/Texture.hpp"

#include <vector>

//-------------------------------------------------------------------------
class SpriteSheet
{
public:
	SpriteSheet(Texture& texture, IntVec2 spriteGridLayout);
	~SpriteSheet();
	AABB2		GetUVsForSprite(int spriteIndex) const;
	Texture&	GetTexture() const;
	SpriteDefinition const& GetSpriteDefinition(int index) const;

	int GetNumSprites() const;
	int GetSpritesPerRow() const;
	int GetSpritesPerColumn() const;

private:
	Texture&						m_texture;
	std::vector<SpriteDefinition>	m_spriteDefs;
	IntVec2							m_spriteGridDimensions;
};