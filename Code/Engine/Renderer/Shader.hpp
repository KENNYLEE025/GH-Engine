#pragma once

struct ID3D11VertexShader;
struct ID3D11PixelShader;
struct ID3D11InputLayout;

#include <string>

//-----------------------------------------------------------------------------------------------
struct ShaderConfig
{
	std::string m_name;
	std::string m_vertexEntryPoint = "VertexMain";
	std::string m_pixelEntryPoint = "PixelMain";
};

//-----------------------------------------------------------------------------------------------
class Shader
{
	friend class Renderer;

public:
	Shader(const ShaderConfig& config);
	Shader(const Shader& copy) = delete;
	~Shader();

	const std::string& GetName() const;

private:
	ShaderConfig m_config;
	ID3D11VertexShader* m_vertexShader			= nullptr;
	ID3D11PixelShader*	m_pixelShader			= nullptr;
	ID3D11InputLayout*	m_inputLayout			= nullptr;	// We are now using Vertex* instead of Vertex_PCU*
	//ID3D11Buffer* m_vertexBuffer = nullptr;
};