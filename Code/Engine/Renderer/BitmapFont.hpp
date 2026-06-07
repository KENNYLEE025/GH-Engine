#pragma once
#include "Engine/Core/Vertex.hpp"
#include "Engine/Renderer/Texture.hpp"
#include "Engine/Renderer/SpriteSheet.hpp"

#include <vector>

//------------------------------------------------------------------------------------------------
enum TextBoxMode
{
	SHRINK_TO_FIT,
	OVERRUN,
	NUM_TEXTBOX_MODES
};

//------------------------------------------------------------------------------------------------
class BitmapFont
{
	friend class Renderer; // Only the Renderer can create new BitmapFont objects!

private:
	// No extensions since it can load .xml (Tier 3) or .png (Tier 1)
	BitmapFont(char const* fontFilePathNameWithNoExtension, Texture& fontTexture);	// For now, append ".png"

public:
	// Bind Texture for Drawing
	Texture&	GetTexture();

	// Same for Terrain textures
	void		AddVertsForText2D(std::vector<Vertex>& vertexArray, std::string const& text, Vec2 textMins, float cellHeight, Rgba8 tint = Rgba8::WHITE, float cellAspectScale = 1.f);
	void		AddVertsForTextInBox2D(std::vector<Vertex>& verts, std::string const& text, AABB2 const& box, float cellHeight, Rgba8 tint = Rgba8::WHITE, float cellAspectScale = 1.f, Vec2 alignment = Vec2(.5f, .5f), TextBoxMode mode = TextBoxMode::SHRINK_TO_FIT, int maxGlyphsToDraw = 99999999);
	void		AddVertsForText3DAtOriginXForward(std::vector<Vertex>& verts, float cellHeight, std::string const& text, Rgba8 const& tint = Rgba8::WHITE, float cellAspect = 1.0f, Vec2 const& alignment = Vec2(0.5f, 0.5f), int maxGlyphsToDraw = 999);
	float		GetTextWidth(float cellHeight, std::string const& text, float cellAspectScale = 1.f);
	float		GetGlyphAspect(int glyphUnicode) const; // For now this will always return m_fontDefaultAspect

protected:
	std::string	m_fontFilePathNameWithNoExtension;
	SpriteSheet	m_fontGlyphsSpriteSheet;
	float		m_fontDefaultAspect = 1.0f; // For basic (tier 1) fonts, set this to the aspect of the sprite sheet texture
};
