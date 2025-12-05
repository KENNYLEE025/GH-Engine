#include "Engine/Core/Engine.hpp"

Engine* g_engine = nullptr;

//-----------------------------------------------------------------------------------------------
Engine::Engine(EngineConfig const& config)
	: m_config(config)
{
	g_engine = this;

	// Create all engine subsystems
	m_events		= new EventSystem(config.m_eventsConfig);
	m_window		= new Window(config.m_windowConfig);
	m_renderer		= new Renderer(config.m_renderConfig);
	m_devConsole	= new DevConsole(config.m_devConsoleConfig);
	m_input			= new InputSystem(config.m_inputConfig);
	m_audio			= new AudioSystem(config.m_audioConfig);

	// Start up all engine subsystems
	m_events->Startup();
	m_window->Startup();
	m_renderer->Startup();
	m_devConsole->Startup();
	m_input->Startup();
	m_audio->Startup();
}

//-----------------------------------------------------------------------------------------------
Engine::~Engine()
{
	// Shutdown all engine subsystems in reverse order
	m_audio->Shutdown();
	m_input->Shutdown();
	m_devConsole->Shutdown();
	m_renderer->Shutdown();
	m_window->Shutdown();
	m_events->Shutdown();

	// Destroy all engine subsystems in reverse order (and null it)
	delete m_input;
	m_audio = nullptr;

	delete m_audio;
	m_input = nullptr;

	delete m_devConsole;
	m_devConsole = nullptr;

	delete m_renderer;
	m_renderer = nullptr;	
	
	delete m_window;
	m_window = nullptr;

	delete m_events;
	m_events = nullptr;
}

//-----------------------------------------------------------------------------------------------
void Engine::BeginFrame()
{	
	m_events->BeginFrame();
	m_window->BeginFrame();
	m_renderer->BeginFrame();
	m_devConsole->BeginFrame();
	m_input->BeginFrame();
	m_audio->BeginFrame();
}

//-----------------------------------------------------------------------------------------------
void Engine::EndFrame()
{
	m_audio->EndFrame();
	m_input->EndFrame();
	m_devConsole->EndFrame();
	m_renderer->EndFrame();
	m_window->EndFrame();
	m_events->EndFrame();
}
