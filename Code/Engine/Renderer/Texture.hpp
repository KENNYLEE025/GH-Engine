#pragma once

#include "Engine/Math/IntVec2.hpp"
#include "Engine/Core/Image.hpp"


#include <string>
#include <d3d11.h>

//------------------------------------------------------------------------------------------------
class Texture
{
	friend class Renderer; // Only the Renderer can create new Texture objects!

private:
	Texture();								// can't instantiate directly; must ask Renderer to do it for you
	Texture(IntVec2 dimensions, std::string name);
	Texture(Texture const& copy) = delete;	// No copying allowed!  This represents GPU memory.
	~Texture();

public:
	IntVec2						GetDimensions() const;
	unsigned int				GetMipLevels() const;
	std::string const&			GetImageFilePath() const;

	ID3D11ShaderResourceView*	GetShaderResourceView() const;

protected:
	std::string					m_name;			// Can't be char const* -- store a copy, in case it was temporary
	IntVec2						m_dimensions;
	unsigned int				m_mipLevels = 1;

	ID3D11Texture2D*			m_texture = nullptr;
	ID3D11ShaderResourceView*	m_shaderResourceView = nullptr;

private:
	// #ToDo in SD2: Use #if defined( ENGINE_RENDER_D3D11 ) to do something different for DX11; #else do:
//#if defined(ENGINE_RENDER_D3D11)
	unsigned int		m_textureID = 0xFFFFFFFF;
//#endif


};