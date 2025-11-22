#pragma once

#include "Engine/Math/IntVec2.hpp"
#include "Engine/Core/Rgba8.hpp"

#include <vector>
#include <string>
class Image
{
public:
	Image(char const* imageFilePath);
	Rgba8			GetColorAtTexel(IntVec2 texelCoords) const;
	IntVec2			GetDimensions() const;
	char const*		GetFilePath() const;
	void			SetTexelColor(IntVec2 const& texelCoords, Rgba8 const& newColor);


private:
	IntVec2				m_dimensions;
	std::vector<Rgba8>	m_texelsArray;
	std::string			m_imageFilePath;
};