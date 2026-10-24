#include "Engine/Renderer/Texture.hpp"

#include "Engine/Renderer/Renderer.hpp"

//-----------------------------------------------------------------------------------------------
Texture::Texture()
	: m_dimensions(0, 0)
	, m_name()
	, m_texture(nullptr)
	, m_shaderResourceView(nullptr)
{
}

//-----------------------------------------------------------------------------------------------
Texture::Texture(IntVec2 dimensions, std::string name)
	: m_dimensions(dimensions)
	, m_name(std::move(name))
	, m_texture(nullptr)
	, m_shaderResourceView(nullptr)
{
}

//-----------------------------------------------------------------------------------------------
Texture::~Texture()
{
	// Release COM objects (do not delete)
	DX_SAFE_RELEASE(m_texture);
	DX_SAFE_RELEASE(m_shaderResourceView);
}

//-----------------------------------------------------------------------------------------------
IntVec2 Texture::GetDimensions() const
{
	return m_dimensions;
}

unsigned int Texture::GetMipLevels() const
{
	return m_mipLevels;
}

//-----------------------------------------------------------------------------------------------
std::string const& Texture::GetImageFilePath() const
{
	return m_name;
}

//-----------------------------------------------------------------------------------------------
ID3D11ShaderResourceView* Texture::GetShaderResourceView() const
{
	return m_shaderResourceView;
}
