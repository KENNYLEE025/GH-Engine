#pragma once

#include <vector>
#include <map>
#include <string>

#include <stdint.h>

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

