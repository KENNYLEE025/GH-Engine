#include "Engine/Renderer/Shader.hpp"

#include "Engine/Renderer/Renderer.hpp"

#include <d3d11.h>


//-----------------------------------------------------------------------------------------------
Shader::Shader(const ShaderConfig& config)
{
	m_config = config;
}

//-----------------------------------------------------------------------------------------------
Shader::~Shader()
{
	if (m_vertexShader)	m_vertexShader->Release();
	if (m_pixelShader)	m_pixelShader->Release();
	if (m_inputLayout)	m_inputLayout->Release();
}

//-----------------------------------------------------------------------------------------------
const std::string& Shader::GetName() const
{
	return m_config.m_name;
}
