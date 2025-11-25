#include "Engine/Renderer/BitmapFont.hpp"
#include "Engine/Renderer/Texture.hpp"
#include "Engine/Core/VertexUtils.hpp"

//-----------------------------------------------------------------------------------------------
BitmapFont::BitmapFont(char const* fontFilePathNameWithNoExtension, Texture& fontTexture)
	: m_fontFilePathNameWithNoExtension(fontFilePathNameWithNoExtension)
	, m_fontGlyphsSpriteSheet(fontTexture, IntVec2(16, 16))
{

}

//-----------------------------------------------------------------------------------------------
Texture& BitmapFont::GetTexture()
{
	return m_fontGlyphsSpriteSheet.GetTexture();
}

//-----------------------------------------------------------------------------------------------
void BitmapFont::AddVertsForText2D(std::vector<Vertex>& vertexArray, Vec2 textMins, float cellHeight, std::string const& text, Rgba8 tint, float cellAspectScale)
{
	Vec2 currentDrawPosition = textMins;
	for (char character : text)
	{
		// Get maxs
		float glyphAspect = GetGlyphAspect(character);
		float glyphWidth = cellHeight * glyphAspect * cellAspectScale;
		
		Vec2 mins = currentDrawPosition;
		Vec2 maxs = currentDrawPosition + Vec2(glyphWidth, cellHeight);
		AABB2 characterBox = AABB2(mins, maxs);
		AABB2 boxUVs = m_fontGlyphsSpriteSheet.GetUVsForSprite(character);
		AddVertsForAABB2D(vertexArray, characterBox, tint, boxUVs);
		currentDrawPosition.x += glyphWidth;
	}
}

//-----------------------------------------------------------------------------------------------
float BitmapFont::GetTextWidth(float cellHeight, std::string const& text, float cellAspectScale)
{
	float textWidth = 0.f;
	for (char character : text)
	{
		textWidth += cellHeight * GetGlyphAspect(character) * cellAspectScale;
	}
	return textWidth;
}

//TODO: Add glyphUnicode functionality
//-----------------------------------------------------------------------------------------------
float BitmapFont::GetGlyphAspect(int glyphUnicode) const
{
	int glpyh = glyphUnicode;
	glpyh;
	return m_fontDefaultAspect;
}
