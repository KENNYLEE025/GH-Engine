#include "Engine/Core/Engine.hpp"
#include "Engine/Renderer/DebugRenderer.hpp"

Engine* g_engine = nullptr;

//-----------------------------------------------------------------------------------------------
Engine::Engine(EngineConfig const& config)
	: m_config(config)
	, m_systemClock(Clock::GetSystemClock())
{
	g_engine = this;


	// Create all engine subsystems
	if (config.m_eventsConfig.m_isEnabled)		m_events		= new EventSystem(config.m_eventsConfig);
	if (config.m_windowConfig.m_isEnabled)		m_window		= new Window(config.m_windowConfig);
	if (config.m_renderConfig.m_isEnabled)		m_renderer		= new Renderer(config.m_renderConfig);
	if (config.m_devConsoleConfig.m_isEnabled)	m_console		= new DevConsole(config.m_devConsoleConfig);
	if (config.m_inputConfig.m_isEnabled)		m_input			= new InputSystem(config.m_inputConfig);
	if (config.m_audioConfig.m_isEnabled)		m_audio			= new AudioSystem(config.m_audioConfig);

	// Start up all engine subsystems
	if (config.m_eventsConfig.m_isEnabled)		m_events->Startup();
	if (config.m_windowConfig.m_isEnabled)		m_window->Startup();
	if (config.m_renderConfig.m_isEnabled)		m_renderer->Startup();
	if (config.m_devConsoleConfig.m_isEnabled)	m_console->Startup();
	if (config.m_inputConfig.m_isEnabled)		m_input->Startup();
	if (config.m_audioConfig.m_isEnabled)		m_audio->Startup();

	DebugRenderConfig debugRendererConfig;
	debugRendererConfig.m_renderer = m_renderer;
	debugRendererConfig.m_fontPath = "Data/Fonts/";
	debugRendererConfig.m_fontName = "SquirrelFixedFont";

	DebugRenderSystemStartup(debugRendererConfig);
}

//-----------------------------------------------------------------------------------------------
Engine::~Engine()
{
	// Shutdown all engine subsystems in reverse order
	if (m_audio)	m_audio->Shutdown();
	if (m_input)	m_input->Shutdown();
	if (m_console)	m_console->Shutdown();
	if (m_renderer)	m_renderer->Shutdown();
	if (m_window)	m_window->Shutdown();
	if (m_events)	m_events->Shutdown();

	// Destroy all engine subsystems in reverse order (and null it)
	delete m_input;
	m_input = nullptr;

	delete m_audio;
	m_audio = nullptr;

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
	Clock::TickSystemClock();

	if (m_events)	m_events->BeginFrame();
	if (m_window)	m_window->BeginFrame();
	if (m_renderer) m_renderer->BeginFrame();
	if (m_console)	m_console->BeginFrame();
	if (m_input)	m_input->BeginFrame();
	if (m_audio)	m_audio->BeginFrame();

	DebugRenderBeginFrame();
}

//-----------------------------------------------------------------------------------------------
void Engine::EndFrame()
{
	if (m_events)	m_events->EndFrame();
	if (m_input)	m_input->EndFrame();
	if (m_console)	m_console->EndFrame();
	if (m_renderer)	m_renderer->EndFrame();
	if (m_window)	m_window->EndFrame();
	if (m_audio)	m_audio->EndFrame();

	DebugRenderEndFrame();
}
