#include "Engine.hpp"

#include "Engine/Window/Window.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Audio/AudioSystem.hpp"
#include "Engine/Renderer/Renderer.hpp"

Engine* g_engine = nullptr;

//-----------------------------------------------------------------------------------------------
Engine::Engine()
{
	// Create all engine subsystems
	m_window	= new Window();
	m_renderer	= new Renderer();
	m_input		= new InputSystem();
	m_audio		= new AudioSystem();

	// Start up all engine subsystems
	m_window->Startup();
	m_renderer->Startup();
	m_input->Startup();
	m_audio->Startup();
}

//-----------------------------------------------------------------------------------------------
Engine::~Engine()
{
	// Shutdown all engine subsystems in reverse order
	m_audio->Shutdown();
	m_renderer->Shutdown();
	m_input->Shutdown();
	m_window->Shutdown();

	// Destroy all engine subsystems in reverse order (and null it)
	delete m_input;
	m_audio = nullptr;

	delete m_renderer;
	m_renderer = nullptr;	

	delete m_audio;
	m_input = nullptr;
	
	delete m_window;
	m_window = nullptr;
}

//-----------------------------------------------------------------------------------------------
void Engine::BeginFrame()
{	
	m_window->BeginFrame();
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
	m_window->EndFrame();
}
