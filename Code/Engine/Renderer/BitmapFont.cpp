#include "Engine/Renderer/BitmapFont.hpp"
#include "Engine/Renderer/Texture.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"

#include <vector>
#include <string>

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
void BitmapFont::AddVertsForTextInBox2D(std::vector<Vertex>& verts, std::string const& text, AABB2 const& box, float cellHeight, Rgba8 tint, float cellAspectScale, Vec2 alignment, TextBoxMode mode, int maxGlyphsToDraw)
{
	char newLine = '\n';
	std::vector<std::string > modifiedStrings;
	int newLineStartIndex = 0;
	int currentStringIndex = 0;

	// --- Split strings by new line characters
	while (currentStringIndex < (int)text.size())
	{
		if (text[newLineStartIndex] == '\n')
		{
			modifiedStrings.push_back(text.substr(newLineStartIndex, currentStringIndex - newLineStartIndex));
			newLineStartIndex = currentStringIndex + 1;
		}
		currentStringIndex++;
	}
	if (currentStringIndex <= (int)text.size())
	{
		modifiedStrings.push_back(text.substr(newLineStartIndex, currentStringIndex - newLineStartIndex));
	}

	// --- Calculate block size
	float totalHeight = cellHeight * static_cast<float>(modifiedStrings.size());
	float maxWidth = 0.f;
	std::vector<float> longestLineWidth;
	for (int lineCount = 0; lineCount < (int)modifiedStrings.size(); lineCount++)
	{
		std::string& line = modifiedStrings[lineCount];
		float currentLineWidth = static_cast<float>(line.size()) * cellHeight * cellAspectScale;
		longestLineWidth.push_back(currentLineWidth);
		if (currentLineWidth > maxWidth)
		{
			maxWidth = currentLineWidth;
		}
	}

	float textBoxScale = 1.f;
	if (mode == SHRINK_TO_FIT)
	{

	}
	else if (mode == OVERRUN)
	{

	}
	else
	{
		ERROR_AND_DIE("Cannot add verts for text in box 2D with specified mode");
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
