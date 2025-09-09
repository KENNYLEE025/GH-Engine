#pragma once

struct Rgba8;
struct Vertex;
class Camera;

class Renderer
{
public:
	Renderer();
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
	Renderer* m_renderer = nullptr;
};