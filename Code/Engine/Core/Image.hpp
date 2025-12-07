#pragma once

#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/IntVec2.hpp"

#include <vector>
#include <string>

//-----------------------------------------------------------------------------------------------
class Image
{
public:
	Image(char const* imageFilePath);
	IntVec2			GetDimensions() const;
	char const*		GetImageFilePath() const;
	Rgba8			GetTexelColor(IntVec2 texelCoords) const;
	void			SetTexelColor(IntVec2 const& texelCoords, Rgba8 const& newColor);

private:
	IntVec2				m_dimensions;
	std::vector<Rgba8>	m_texelsArray;
	std::string			m_imageFilePath;
};