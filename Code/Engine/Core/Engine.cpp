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
	m_console		= new DevConsole(config.m_devConsoleConfig);
	m_input			= new InputSystem(config.m_inputConfig);
	m_audio			= new AudioSystem(config.m_audioConfig);

	// Start up all engine subsystems
	m_events->Startup();
	m_window->Startup();
	m_renderer->Startup();
	m_console->Startup();
	m_input->Startup();
	m_audio->Startup();
}

//-----------------------------------------------------------------------------------------------
Engine::~Engine()
{
	// Shutdown all engine subsystems in reverse order
	m_audio->Shutdown();
	m_input->Shutdown();
	m_console->Shutdown();
	m_renderer->Shutdown();
	m_window->Shutdown();
	m_events->Shutdown();

	// Destroy all engine subsystems in reverse order (and null it)
	delete m_input;
	m_audio = nullptr;

	delete m_audio;
	m_input = nullptr;

	delete m_console;
	m_console = nullptr;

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
	if (m_events)	m_events->BeginFrame();
	if (m_window)	m_window->BeginFrame();
	if (m_renderer) m_renderer->BeginFrame();
	if (m_console)	m_console->BeginFrame();
	if (m_input)	m_input->BeginFrame();
	if (m_audio)	m_audio->BeginFrame();
}

//-----------------------------------------------------------------------------------------------
void Engine::EndFrame()
{
	if (m_events)	m_audio->EndFrame();
	if (m_window)	m_input->EndFrame();
	if (m_renderer) m_console->EndFrame();
	if (m_console)	m_renderer->EndFrame();
	if (m_input)	m_window->EndFrame();
	if (m_audio)	m_events->EndFrame();
}
