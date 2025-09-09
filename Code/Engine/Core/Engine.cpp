#include "Engine.hpp"
#include "../Renderer/Renderer.hpp"

Engine* g_engine = nullptr;

Engine::Engine()
{
	// Create all engine subsystems
	m_renderer = new Renderer();

	// Start up all engine subsystems
	m_renderer->Startup();
}

Engine::~Engine()
{
	// Shutdown all engine subsystems in reverse order
	m_renderer->Shutdown();

	// Destroy all engine subsystems in reverse order (and null it)
	delete m_renderer;
	m_renderer = nullptr;	
}

void Engine::BeginFrame()
{	
	m_renderer->BeginFrame();	
}

void Engine::EndFrame()
{
	m_renderer->EndFrame();
}
