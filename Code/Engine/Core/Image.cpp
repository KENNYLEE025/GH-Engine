#include "Engine/Core/Image.hpp"

#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/StringUtils.hpp"

#define STB_IMAGE_IMPLEMENTATION // Exactly one .CPP (this Image.cpp) should #define this before #including stb_image.h
#include "ThirdParty/stb/stb_image.h"

Image::Image()
{
}

//-----------------------------------------------------------------------------------------------
Image::Image(char const* imageFilePath)
{
	int numComponents = 0;
	unsigned char* imageDataBytes = stbi_load(imageFilePath, &m_dimensions.x, &m_dimensions.y, &numComponents, 0);

	GUARANTEE_OR_DIE(imageDataBytes != nullptr, Stringf("Failed to load image: %s", imageFilePath));
	GUARANTEE_OR_DIE(numComponents == 3 || numComponents == 4, Stringf("Cannot load image from file %s; has %i components; we only support 3 or 4", imageFilePath, numComponents));

	int numTexels = m_dimensions.x * m_dimensions.y;
	m_texelsArray.resize(numTexels);

	for (int texelIndex = 0; texelIndex < numTexels; texelIndex++)
	{
		Rgba8& currentTexel = m_texelsArray[texelIndex];
		currentTexel.r = imageDataBytes[(texelIndex * numComponents) + 0];
		currentTexel.g = imageDataBytes[(texelIndex * numComponents) + 1];
		currentTexel.b = imageDataBytes[(texelIndex * numComponents) + 2];
		if (numComponents == 3)
		{
			currentTexel.a = 255;
		}
		else
		{
			currentTexel.a = imageDataBytes[(texelIndex * numComponents) + 3];
		}
	}
	m_imageFilePath = imageFilePath;
	stbi_image_free(imageDataBytes);
}

//-----------------------------------------------------------------------------------------------
Image::Image(IntVec2 size, Rgba8 color)
{
	m_dimensions = size;
	if (!m_texelsArray.empty())
	{
		m_texelsArray.clear();
	}

	int totalSize = size.x * size.y;
	m_texelsArray.resize(totalSize);
	for (int pixel = 0; pixel < (totalSize); pixel++)
	{
		m_texelsArray[pixel] = color;
	}
}

//-----------------------------------------------------------------------------------------------
Image::~Image()
{
}

//-----------------------------------------------------------------------------------------------
Rgba8 Image::GetTexelColor(IntVec2 texelCoords) const
{
	int texelIndex = texelCoords.y * m_dimensions.x + texelCoords.x;
	return m_texelsArray[texelIndex];
}

//-----------------------------------------------------------------------------------------------
void Image::SetTexelColor(IntVec2 const& texelCoords, Rgba8 const& newColor)
{
	int texelIndex = texelCoords.y * m_dimensions.x + texelCoords.x;
	m_texelsArray[texelIndex] = newColor;
}

//-----------------------------------------------------------------------------------------------
const void* Image::GetRawData() const
{
	if (m_texelsArray.empty())
	{
		return nullptr;
	}
 	return m_texelsArray.data();
}

//-----------------------------------------------------------------------------------------------
IntVec2 Image::GetDimensions() const
{
	return IntVec2(m_dimensions.x, m_dimensions.y);	
}

//-----------------------------------------------------------------------------------------------
char const* Image::GetImageFilePath() const
{
	return m_imageFilePath.c_str();
}