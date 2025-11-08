#pragma once

struct Rgba8;
struct Vertex;
class Camera;
struct IntVec2;
class Texture;

#include <vector>
#include <stdint.h>

struct RendererConfig
{
	bool m_isEnabled = true;
};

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

public:
	Texture*	CreateOrGetTextureFromFile(char const* fileDataPath);
	Texture*	CreateTextureFromData(char const* name, IntVec2 dimensions, int bytesPerTexel, uint8_t* texelData);

private:
	Texture*	CreateTextureFromFile(char const* fileDataPath);
	Texture*	GetTextureFromFileName(char const* fileDataPath);

	std::vector<Texture*> m_loadedTextures;

public:
	RendererConfig m_config;
};

