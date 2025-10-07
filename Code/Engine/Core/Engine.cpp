#include "Engine.hpp"

#include "Engine/Input/InputSystem.hpp"
#include "Engine/Audio/AudioSystem.hpp"
#include "Engine/Renderer/Renderer.hpp"

Engine* g_engine = nullptr;

//-----------------------------------------------------------------------------------------------
Engine::Engine()
{
	// Create all engine subsystems
	m_renderer = new Renderer();
	m_input = new InputSystem();
	m_audio = new AudioSystem();

	// Start up all engine subsystems
	m_renderer->Startup();
	m_input->Startup();
	m_audio->Startup();
}

//-----------------------------------------------------------------------------------------------
Engine::~Engine()
{
	// Shutdown all engine subsystems in reverse order
	m_input->Shutdown();
	m_renderer->Shutdown();
	m_audio->Shutdown();

	// Destroy all engine subsystems in reverse order (and null it)
	delete m_input;
	m_input = nullptr;
	
	delete m_renderer;
	m_renderer = nullptr;	

	delete m_audio;
	m_audio = nullptr;
}

//-----------------------------------------------------------------------------------------------
void Engine::BeginFrame()
{	
	m_audio->BeginFrame();
	m_renderer->BeginFrame();
	m_input->BeginFrame();
}

//-----------------------------------------------------------------------------------------------
void Engine::EndFrame()
{
	m_input->EndFrame();
	m_renderer->EndFrame();
	m_audio->EndFrame();
}
