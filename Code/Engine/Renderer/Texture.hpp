#pragma once

#include "Engine/Math/IntVec2.hpp"
#include "Engine/Math/AABB2.hpp"
#include <string>
#include <vector>
//------------------------------------------------------------------------------------------------
class Texture
{
	friend class Renderer; // Only the Renderer can create new Texture objects!

private:
	Texture(); // can't instantiate directly; must ask Renderer to do it for you
	Texture(Texture const& copy) = delete; // No copying allowed!  This represents GPU memory.
	~Texture();

public:
	IntVec2				GetDimensions() const { return m_dimensions; }
	std::string const&	GetImageFilePath() const { return m_name; }

protected:
	std::string			m_name;			// Can't be char const* -- store a copy, in case it was temporary
	IntVec2				m_dimensions;

	// #ToDo in SD2: Use #if defined( ENGINE_RENDER_D3D11 ) to do something different for DX11; #else do:
	unsigned int		m_textureID = 0xFFFFFFFF;
};

struct SpriteDef
{
	AABB2 m_UVs;

};

// TODO -- SpriteSheet.cpp
class SpriteSheet
{
public:
	SpriteSheet(Texture& texture, IntVec2 spriteGridLayout)
	: m_texture(texture)
	{
		int numSprites = spriteGridLayout.x * spriteGridLayout.y;
		m_spriteDefs.resize(numSprites);

		for (int spriteY = 0; spriteY < spriteGridLayout.y; spriteY++)
		{
			for (int spriteX = 0; spriteX < spriteGridLayout.x; spriteX++)
			{
				int spriteIndex = spriteX + (spriteY * spriteGridLayout.x);
				SpriteDef& spriteDef = m_spriteDefs[spriteIndex];
				spriteDef.m_UVs.m_mins.x = static_cast<float>(spriteX) / static_cast<float>(spriteGridLayout.x);
				spriteDef.m_UVs.m_maxs.x = static_cast<float>(spriteX + 1) / static_cast<float>(spriteGridLayout.x);
				spriteDef.m_UVs.m_mins.y = static_cast<float>(spriteGridLayout.y - (spriteY + 1)) / static_cast<float>(spriteGridLayout.y);
				spriteDef.m_UVs.m_maxs.y = static_cast<float>(spriteGridLayout.y - spriteY) / static_cast<float>(spriteGridLayout.y);
			}
		}
	}

	AABB2 GetUVsForSprite(int spriteIndex) const
	{
		return m_spriteDefs[spriteIndex].m_UVs;
	}

	Texture& GetTexture() const
	{
		return m_texture;
	}

private:
	Texture&				m_texture;
	std::vector<SpriteDef>	m_spriteDefs;
};