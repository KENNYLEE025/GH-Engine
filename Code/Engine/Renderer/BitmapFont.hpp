#pragma once
#include "Engine/Renderer/Texture.hpp"
#include "Engine/Renderer/SpriteSheet.hpp"
#include "Engine/Core/Vertex.hpp"

#include <vector>

//------------------------------------------------------------------------------------------------
class BitmapFont
{
	friend class Renderer; // Only the Renderer can create new BitmapFont objects!

private:
	// No extensions since it can load .xml (Tier 3) or .png (Tier 1)
	BitmapFont(char const* fontFilePathNameWithNoExtension, Texture& fontTexture);	// For now, append ".png"

public:
	// Bind Texture for Drawing
	Texture& GetTexture();

	// Same for Terrain textures
	void AddVertsForText2D(std::vector<Vertex>& vertexArray, Vec2 textMins, float cellHeight, std::string const& text, Rgba8 tint = Rgba8::WHITE, float cellAspectScale = 1.f);
	// textMins = bottom left
	// default to one for square aspect scale

	float GetTextWidth(float cellHeight, std::string const& text, float cellAspectScale = 1.f);

protected:
	float GetGlyphAspect(int glyphUnicode) const; // For now this will always return m_fontDefaultAspect

protected:
	Texture&	m_texture;
	std::string	m_fontFilePathNameWithNoExtension;
	SpriteSheet	m_fontGlyphsSpriteSheet;
	float		m_fontDefaultAspect = 1.0f; // For basic (tier 1) fonts, set this to the aspect of the sprite sheet texture
};
