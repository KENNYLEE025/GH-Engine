#include "Engine.hpp"
#include "../Renderer/Renderer.hpp"

Engine* g_engine = nullptr;


// #SD1ToDo: UNCOMMENT AFTER EACH SUBSYSTEM IS FUNCTIONAL
Engine::Engine()
{
	m_renderer = new Renderer();
	m_renderer->Startup();
}

Engine::~Engine()
{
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
