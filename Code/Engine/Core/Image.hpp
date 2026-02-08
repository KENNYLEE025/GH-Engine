#pragma once

#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/IntVec2.hpp"

#include <vector>
#include <string>

//-----------------------------------------------------------------------------------------------
class Image
{
	friend class Renderer;
public:
	Image();
	Image(char const* imageFilePath);
	Image(IntVec2 size, Rgba8 color);	
	~Image();

	IntVec2				GetDimensions() const;
	char const*			GetImageFilePath() const;
	Rgba8				GetTexelColor(IntVec2 texelCoords) const;
	void				SetTexelColor(IntVec2 const& texelCoords, Rgba8 const& newColor);
	const void*			GetRawData() const;

private:
	std::string			m_imageFilePath;
	IntVec2				m_dimensions;
	std::vector<Rgba8>	m_texelsArray;
};