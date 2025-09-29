#include "Engine.hpp"

#include "Engine/Input/InputSystem.hpp"
#include "Engine/Renderer/Renderer.hpp"
Engine* g_engine = nullptr;

//-----------------------------------------------------------------------------------------------
Engine::Engine()
{
	// Create all engine subsystems
	m_renderer = new Renderer();
	m_input = new InputSystem();

	// Start up all engine subsystems
	m_renderer->Startup();
	m_input->Startup();
}

//-----------------------------------------------------------------------------------------------
Engine::~Engine()
{
	// Shutdown all engine subsystems in reverse order
	m_input->Shutdown();
	m_renderer->Shutdown();
	
	// Destroy all engine subsystems in reverse order (and null it)
	delete m_input;
	m_input = nullptr;
	
	delete m_renderer;
	m_renderer = nullptr;	
}

//-----------------------------------------------------------------------------------------------
void Engine::BeginFrame()
{	
	m_renderer->BeginFrame();
	m_input->BeginFrame();
}

//-----------------------------------------------------------------------------------------------
void Engine::EndFrame()
{
	m_input->EndFrame();
	m_renderer->EndFrame();
}
