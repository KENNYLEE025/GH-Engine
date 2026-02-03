#include "Engine/Renderer/Texture.hpp"

#include "Engine/Renderer/Renderer.hpp"

//-----------------------------------------------------------------------------------------------
Texture::Texture()
{

}

//-----------------------------------------------------------------------------------------------
Texture::Texture(IntVec2 dimensions, std::string name)
{
	m_dimensions = dimensions;
	m_name = name;

}

//-----------------------------------------------------------------------------------------------
Texture::~Texture()
{
	DX_SAFE_RELEASE(m_texture);
	DX_SAFE_RELEASE(m_shaderResourceView);
}

//-----------------------------------------------------------------------------------------------
IntVec2 Texture::GetDimensions() const
{ 
	return m_dimensions; 
}

//-----------------------------------------------------------------------------------------------
std::string const& Texture::GetImageFilePath() const
{ 
	return m_name; 
}