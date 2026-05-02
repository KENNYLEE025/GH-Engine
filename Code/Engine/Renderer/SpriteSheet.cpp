#include "Engine/Renderer/SpriteSheet.hpp"

//-------------------------------------------------------------------------
SpriteSheet::SpriteSheet(Texture& texture, IntVec2 spriteGridLayout)
	: m_texture(texture)
	, m_spriteGridDimensions(spriteGridLayout)
{
	int numSprites = spriteGridLayout.x * spriteGridLayout.y;
	m_spriteDefs.resize(numSprites);

	for (int spriteY = 0; spriteY < spriteGridLayout.y; spriteY++)
	{
		for (int spriteX = 0; spriteX < spriteGridLayout.x; spriteX++)
		{
			// Sampling corrections
			float texelOffset = 128.f;
			float xOffset = 1.f / (m_texture.GetDimensions().x * texelOffset);
			float yOffset = 1.f / (m_texture.GetDimensions().y * texelOffset);
			
			int spriteIndex = spriteX + (spriteY * spriteGridLayout.x);
			SpriteDefinition& spriteDef = m_spriteDefs[spriteIndex];
			spriteDef.m_UVs.m_mins.x = (static_cast<float>(spriteX) / static_cast<float>(spriteGridLayout.x)) + xOffset;
			spriteDef.m_UVs.m_maxs.x = (static_cast<float>(spriteX + 1) / static_cast<float>(spriteGridLayout.x)) - xOffset;
			spriteDef.m_UVs.m_mins.y = (static_cast<float>(spriteGridLayout.y - (spriteY + 1)) / static_cast<float>(spriteGridLayout.y)) + yOffset;
			spriteDef.m_UVs.m_maxs.y = (static_cast<float>(spriteGridLayout.y - spriteY) / static_cast<float>(spriteGridLayout.y)) - yOffset;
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

//-------------------------------------------------------------------------
SpriteDefinition const& SpriteSheet::GetSpriteDefinition(int index) const
{
	return m_spriteDefs[index];
}

//-------------------------------------------------------------------------
int SpriteSheet::GetNumSprites() const
{
	return (int)m_spriteDefs.size();
}

//-------------------------------------------------------------------------
int SpriteSheet::GetSpritesPerRow() const
{
	return m_spriteGridDimensions.x;
}

//-------------------------------------------------------------------------
int SpriteSheet::GetSpritesPerColumn() const
{
	return m_spriteGridDimensions.y;
}

//-------------------------------------------------------------------------
Texture& SpriteSheet::GetTexture() const
{
	return m_texture;
}