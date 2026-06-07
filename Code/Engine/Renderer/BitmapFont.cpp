#include "Engine/Renderer/BitmapFont.hpp"

#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Renderer/Texture.hpp"

#include <string>
#include <vector>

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
	if (cellHeight <= 0.f)	return;
	if (maxGlyphsToDraw <= 0) return;

	char newLineChar = '\n';
	std::vector<std::string > lines;
	int startIndex = 0;

	// --- Split strings by new line characters + append last segement if no new line is present
	for (int currentIndex = 0; currentIndex < (int)text.size(); currentIndex++)
	{
		if (text[currentIndex] == newLineChar)
		{
			lines.push_back(text.substr(startIndex, currentIndex - startIndex));
			startIndex = currentIndex + 1;
		}
	}
	if (startIndex <= (int)text.size())
	{
		lines.push_back(text.substr(startIndex, (int)text.size() - startIndex));
	}

	// --- Calculate block size
	float totalHeight = cellHeight * static_cast<float>(lines.size());
	float maxWidth = 0.f;
	std::vector<float> longestLineWidth;
	for (int lineCount = 0; lineCount < (int)lines.size(); lineCount++)
	{
		std::string& line = lines[lineCount];
		float currentLineWidth = GetTextWidth(cellHeight, line, cellAspectScale);
		longestLineWidth.push_back(currentLineWidth);
		if (currentLineWidth > maxWidth)
		{
			maxWidth = currentLineWidth;
		}
	}

	// --- Get text box dimensions
	float textBoxScale = 1.f;
	Vec2 boxDims = box.GetDimensions();
	float boxWidth = boxDims.x;
	float boxHeight = boxDims.y;

	// --- Check mode
	if (mode == SHRINK_TO_FIT)
	{
		float scaleX = 1.f;
		float scaleY = 1.f;
		if (maxWidth > 0.f) 
		{
			scaleX = boxWidth / maxWidth;
		}
		if (totalHeight > 0.f) 
		{
			scaleY = boxHeight / totalHeight;
		}

		if (scaleX > scaleY)
		{
			textBoxScale = scaleY;
		}
		else
		{
			textBoxScale = scaleX;
		}

		textBoxScale = GetClampedZeroToOne(textBoxScale);
	}
	else    // Overrun
	{
		textBoxScale = 1.f;
	}

	float totalScaledHeight = totalHeight * textBoxScale;
	float blockBottomY = box.m_mins.y + (boxHeight - totalScaledHeight) * alignment.y;
	float scaledCellHeight = cellHeight * textBoxScale;
	float currentLineBottomY = blockBottomY + totalScaledHeight - scaledCellHeight;

	int glpyhsLeft = maxGlyphsToDraw;
	for (int lineIndex = 0; lineIndex < (int)lines.size(); lineIndex++)
	{
		if (glpyhsLeft <= 0)
		{
			break;
		}

		std::string currentFullLine = lines[lineIndex];
		int numLineGlpyhs = (int)currentFullLine.size();
		float linePixelWidth = longestLineWidth[lineIndex] * textBoxScale;
		float xLineStart = box.m_mins.x + (boxWidth - linePixelWidth) * alignment.x;
		int drawGlyphCount = 0;
		if (numLineGlpyhs < glpyhsLeft)
		{
			drawGlyphCount = numLineGlpyhs;
		}
		else
		{
			drawGlyphCount = glpyhsLeft;
		}

		if (drawGlyphCount > 0)
		{
			std::string drawText = currentFullLine.substr(0, drawGlyphCount);
			AddVertsForText2D(verts, Vec2(xLineStart, currentLineBottomY), scaledCellHeight, drawText, tint, cellAspectScale);
			glpyhsLeft -= drawGlyphCount;
		}

		currentLineBottomY -= scaledCellHeight;
	}
}

//-----------------------------------------------------------------------------------------------
void BitmapFont::AddVertsForText3DAtOriginXForward(std::vector<Vertex>& verts, float cellHeight, std::string const& text, Rgba8 const& tint, float cellAspect, Vec2 const& alignment, int maxGlyphsToDraw)
{
	if (cellHeight <= 0.f)	return;
	if (maxGlyphsToDraw <= 0) return;

	float totalWidth = 0.f;
	int glyphCount = 0;

	for (int i = 0; i < (int)text.size(); i++)
	{
		if (glyphCount >= maxGlyphsToDraw)		break;

		char character = text[i];
		float glyphAspect = GetGlyphAspect(character);
		float glyphWidth = cellHeight * glyphAspect * cellAspect;
		totalWidth += glyphWidth;
	}
	
	float totalHeight = cellHeight;

	float startX = alignment.x * -totalWidth;
	float startZ = alignment.y * -totalHeight;

	float cursorX = startX;
	int drawnGlyphs = 0;

	for (int textIndex = 0; textIndex < (int)text.size(); textIndex++)
	{
		if (drawnGlyphs >= maxGlyphsToDraw)
			break;

		char character = text[textIndex];

		float glyphAspect = GetGlyphAspect(character);
		float glyphWidth = cellHeight * glyphAspect * cellAspect;

		Vec3 bottomLeft(cursorX, 0.f, startZ);
		Vec3 bottomRight(cursorX + glyphWidth, 0.f, startZ);
		Vec3 topRight(cursorX + glyphWidth, 0.f, startZ + cellHeight);
		Vec3 topLeft(cursorX, 0.f, startZ + cellHeight);

		AABB2 glyphUVs = m_fontGlyphsSpriteSheet.GetUVsForSprite((int)character);

		AddVertsForQuad3D(verts, bottomLeft, bottomRight, topRight, topLeft, tint, glyphUVs);

		cursorX += glyphWidth;
		drawnGlyphs++;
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

//-----------------------------------------------------------------------------------------------
float BitmapFont::GetGlyphAspect(int glyphUnicode) const
{
	int spriteIndex = glyphUnicode; 
	int numSprites = m_fontGlyphsSpriteSheet.GetNumSprites();
	if (spriteIndex < 0 || spriteIndex >= numSprites)
	{
		return m_fontDefaultAspect;
	}

	AABB2 fontUVs = m_fontGlyphsSpriteSheet.GetUVsForSprite(spriteIndex);
	IntVec2 textureDimensions = m_fontGlyphsSpriteSheet.GetTexture().GetDimensions();
	if (textureDimensions.x <= 0 || textureDimensions.y <= 0)
	{
		return m_fontDefaultAspect;
	}

	Vec2 uvSize = fontUVs.GetDimensions();
	float pixelWidth = uvSize.x * static_cast<float>(textureDimensions.x);
	float pixelHeight = uvSize.y * static_cast<float>(textureDimensions.y);
	if (pixelHeight <= 0.f)
	{
		return m_fontDefaultAspect;
	}

	return pixelWidth / pixelHeight;
}