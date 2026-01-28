#pragma once

#include "Game/EngineBuildPreferences.hpp"

#include <map>
#include <string>
#include <vector>

struct ID3D11RasterizerState;
struct ID3D11RenderTargetView;
struct ID3D11Device;
struct ID3D11DeviceContext;
struct IDXGISwapChain;

#define WIN32_LEAN_AND_MEAN

#define DX_SAFE_RELEASE

//------------------------------------------------------------------------------------------------
struct Rgba8;
struct Vertex;
class Camera;
struct IntVec2;
class Texture;
class BitmapFont;

//------------------------------------------------------------------------------------------------
enum class BlendMode
{
	ALPHA,
	ADDITIVE,
};

//------------------------------------------------------------------------------------------------
struct RendererConfig
{
	bool m_isEnabled = true;
};

//------------------------------------------------------------------------------------------------
class Renderer
{
public:
	Renderer(RendererConfig const& config);
	~Renderer();
	
	void		Startup();
	void		Shutdown();
	void		BeginFrame();
	void		EndFrame();

	void		CreateRenderingContext();
	void		ClearScreen(Rgba8 const& clearColor);
	void		BeginCamera(Camera const& camera);
	void		EndCamera(Camera const& camera);

	void		DrawVertexArray(int numVertexes, Vertex const* vertexes);
	void		BindTexture(Texture* textureOrNull);

	void		SetBlendMode(BlendMode blendMode);

public:
	Texture*	CreateOrGetTextureFromFile(char const* fileDataPath);
	BitmapFont* CreateOrGetBitmapFont(char const* imageFilePathWithoutExtension);

	ID3D11RasterizerState*	m_rastersizerState = nullptr;
	ID3D11RenderTargetView* m_renderTargetView = nullptr;
	ID3D11Device*			m_device = nullptr;
	ID3D11DeviceContext*	m_deviceContext = nullptr;
	IDXGISwapChain*			m_swapChain = nullptr;
	
	// TODO: DECLARE ELSEWHERE
	// ID3D11VertexShader* m_vertexShader = nullptr;
	// ID3D11PixelShader* m_pixelShader = nullptr;
	// ID3D11InputLayout* m_inputLayoutForVertex = nullptr;	// We are now using Vertex* instead of Vertex_PCU*
	// ID3D11Buffer* m_vertexBuffer = nullptr;

private:
	Texture*	CreateTextureFromData(char const* name, IntVec2 dimensions, int bytesPerTexel, uint8_t* texelData);
	Texture*	CreateTextureFromFile(char const* fileDataPath);
	Texture*	GetTextureFromFileName(char const* fileDataPath);
	
	BitmapFont* CreateBitmapFont(char const* fontFilePathWithoutExtension);

	std::vector<Texture*> m_loadedTextures;
	std::map<std::string, BitmapFont*> m_loadedFonts;

public:
	RendererConfig m_config;
};