#include "Engine/Renderer/SpriteSheet.hpp"

//-------------------------------------------------------------------------
SpriteSheet::SpriteSheet(Texture& texture, IntVec2 spriteGridLayout)
	: m_texture(texture)
{
	int numSprites = spriteGridLayout.x * spriteGridLayout.y;
	m_spriteDefs.resize(numSprites);

	for (int spriteY = 0; spriteY < spriteGridLayout.y; spriteY++)
	{
		for (int spriteX = 0; spriteX < spriteGridLayout.x; spriteX++)
		{
			int spriteIndex = spriteX + (spriteY * spriteGridLayout.x);
			SpriteDefinition& spriteDef = m_spriteDefs[spriteIndex];
			spriteDef.m_UVs.m_mins.x = static_cast<float>(spriteX) / static_cast<float>(spriteGridLayout.x);
			spriteDef.m_UVs.m_maxs.x = static_cast<float>(spriteX + 1) / static_cast<float>(spriteGridLayout.x);
			spriteDef.m_UVs.m_mins.y = static_cast<float>(spriteGridLayout.y - (spriteY + 1)) / static_cast<float>(spriteGridLayout.y);
			spriteDef.m_UVs.m_maxs.y = static_cast<float>(spriteGridLayout.y - spriteY) / static_cast<float>(spriteGridLayout.y);
			spriteDef.m_spriteSheetIndex = spriteIndex;
			spriteDef.m_spriteSheet = this;
		}
	}
}

//-------------------------------------------------------------------------
SpriteSheet::~SpriteSheet()
{

}

//-------------------------------------------------------------------------
AABB2 SpriteSheet::GetUVsForSprite(int spriteIndex) const
{
	return m_spriteDefs[spriteIndex].m_UVs;
}

SpriteDefinition const& SpriteSheet::GetSpriteDefinition(int index)
{
	return m_spriteDefs[index];
}

//-------------------------------------------------------------------------
Texture& SpriteSheet::GetTexture() const
{
	return m_texture;
}