#pragma once

struct Rgba8;
struct Vertex;
class Camera;

struct RendererConfig
{
	bool m_isEnabled = true;
};

class Renderer
{
public:
	Renderer(RendererConfig const& config);
	~Renderer();
	
	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();

	void ClearScreen(Rgba8 const& clearColor);
	void BeginCamera(Camera const& camera);
	void EndCamera(Camera const& camera);
	void DrawVertexArray(int numVertexes, Vertex const* vertexes);

private:
	void CreateRenderingContext();
	
public:
	RendererConfig m_config;
};