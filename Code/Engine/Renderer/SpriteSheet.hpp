#pragma once

#include "Engine/Renderer/Texture.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Math/AABB2.hpp"
#include <vector>

struct SpriteDefinition
{
	AABB2 m_UVs;
};

class SpriteSheet
{
public:
	SpriteSheet(Texture& texture, IntVec2 spriteGridLayout);
	~SpriteSheet();
	AABB2		GetUVsForSprite(int spriteIndex) const;
	Texture&	GetTexture() const;

private:
	Texture&						m_texture;
	std::vector<SpriteDefinition>	m_spriteDefs;
};