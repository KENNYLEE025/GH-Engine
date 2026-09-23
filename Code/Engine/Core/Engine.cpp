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
	if (config.m_networkSystemConfig.m_isEnabled)	m_networkSystem	= new NetworkSystem(config.m_networkSystemConfig);
	if (config.m_eventsConfig.m_isEnabled)			m_events		= new EventSystem(config.m_eventsConfig);
	if (config.m_windowConfig.m_isEnabled)			m_window		= new Window(config.m_windowConfig);
	if (config.m_renderConfig.m_isEnabled)			m_renderer		= new Renderer(config.m_renderConfig);
	if (config.m_devConsoleConfig.m_isEnabled)		m_console		= new DevConsole(config.m_devConsoleConfig);
	if (config.m_inputConfig.m_isEnabled)			m_input			= new InputSystem(config.m_inputConfig);
	if (config.m_audioConfig.m_isEnabled)			m_audio			= new AudioSystem(config.m_audioConfig);
	if (config.m_jobSystemConfig.m_isEnabled)		m_jobSystem = new JobSystem(config.m_jobSystemConfig);
	if (config.m_imguiConfig.m_isEnabled)			m_imgui			= new ImGuiUtils();

	// Start up all engine subsystems
	if (config.m_networkSystemConfig.m_isEnabled)	m_networkSystem->Startup();
	if (config.m_eventsConfig.m_isEnabled)			m_events->Startup();
	if (config.m_windowConfig.m_isEnabled)			m_window->Startup();
	if (config.m_renderConfig.m_isEnabled)			m_renderer->Startup();
	if (config.m_devConsoleConfig.m_isEnabled)		m_console->Startup();
	if (config.m_inputConfig.m_isEnabled)			m_input->Startup();
	if (config.m_audioConfig.m_isEnabled)			m_audio->Startup();
	if (config.m_jobSystemConfig.m_isEnabled)		m_jobSystem->Startup();
	if (config.m_imguiConfig.m_isEnabled)			m_imgui->Startup(m_window->GetHwnd(), m_renderer);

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
	if (m_jobSystem)		m_jobSystem->Shutdown();
	if (m_audio)			m_audio->Shutdown();
	if (m_input)			m_input->Shutdown();
	if (m_console)			m_console->Shutdown();
	if (m_imgui)			m_imgui->Shutdown();
	if (m_renderer)			m_renderer->Shutdown();
	if (m_window)			m_window->Shutdown();
	if (m_events)			m_events->Shutdown();
	if (m_networkSystem)	m_networkSystem->Shutdown();

	// Destroy all engine subsystems in reverse order (and null it)
	delete m_jobSystem;
	m_jobSystem = nullptr;
	
	delete m_input;
	m_input = nullptr;

	delete m_audio;
	m_audio = nullptr;

	delete m_console;
	m_console = nullptr;

	delete m_imgui;
	m_imgui = nullptr;

	delete m_renderer;
	m_renderer = nullptr;	
	
	delete m_window;
	m_window = nullptr;

	delete m_events;
	m_events = nullptr;

	delete m_networkSystem;
	m_networkSystem = nullptr;
}

//-----------------------------------------------------------------------------------------------
void Engine::BeginFrame()
{	
	Clock::TickSystemClock();

	if (m_networkSystem)	m_networkSystem->BeginFrame();
	if (m_events)			m_events->BeginFrame();
	if (m_window)			m_window->BeginFrame();
	if (m_input)			m_input->BeginFrame();
	if (m_audio)			m_audio->BeginFrame();
	if (m_renderer)			m_renderer->BeginFrame();
	if (m_console)			m_console->BeginFrame();
	if (m_jobSystem)		m_jobSystem->BeginFrame();
	if (m_imgui)			m_imgui->BeginFrame();

	DebugRenderBeginFrame();
}

//-----------------------------------------------------------------------------------------------
void Engine::EndFrame()
{
	DebugRenderEndFrame();

	if (m_imgui)			m_imgui->EndFrame();
	if (m_jobSystem)		m_jobSystem->EndFrame();
	if (m_console)			m_console->EndFrame();
	if (m_audio)			m_audio->EndFrame();
	if (m_input)			m_input->EndFrame();
	if (m_renderer)			m_renderer->EndFrame();
	if (m_window)			m_window->EndFrame();
	if (m_events)			m_events->EndFrame();
	if (m_networkSystem)	m_networkSystem->EndFrame();
}

//-----------------------------------------------------------------------------------------------
bool Engine::IsDevConsoleTakingInput() const
{
	return m_console != nullptr && m_console->GetMode() != HIDDEN;
}

//-----------------------------------------------------------------------------------------------
bool Engine::IsImGuiTakingKeyboardInput() const
{
	if (IsDevConsoleTakingInput())
	{
		return false;
	}

	return m_imgui != nullptr && m_imgui->IsEnabled() && m_imgui->WantsKeyboard();
}

//-----------------------------------------------------------------------------------------------
bool Engine::IsImGuiTakingMouseInput() const
{
	if (IsDevConsoleTakingInput())
	{
		return false;
	}

	return m_imgui != nullptr && m_imgui->IsEnabled() && m_imgui->WantsMouse();
}

//-----------------------------------------------------------------------------------------------
bool Engine::IsGameKeyboardInputAllowed() const
{
	return !IsDevConsoleTakingInput() && !IsImGuiTakingKeyboardInput();
}

//-----------------------------------------------------------------------------------------------
bool Engine::IsGameMouseInputAllowed() const
{
	return !IsDevConsoleTakingInput() && !IsImGuiTakingMouseInput();
}

//-----------------------------------------------------------------------------------------------
bool Engine::ShouldUsePointerCursor() const
{
	if (IsDevConsoleTakingInput())
	{
		return true;
	}

	if (m_imgui != nullptr && m_imgui->IsEnabled() && m_imgui->IsDemoWindowEnabled())
	{
		return true;
	}

	if (IsImGuiTakingMouseInput() || IsImGuiTakingKeyboardInput())
	{
		return true;
	}

	return false;
}