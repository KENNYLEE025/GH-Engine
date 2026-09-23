#pragma once

#include "Engine/Audio/AudioSystem.hpp"
#include "Engine/Core/Clock.hpp"
#include "Engine/Core/DevConsole.hpp"
#include "Engine/Core/EventSystem.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/JobSystem/JobSystem.hpp"
#include "Engine/NetworkSystem/NetworkSystem.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Tools/ImGuiUtils.hpp"
#include "Engine/Window/Window.hpp"

//-----------------------------------------------------------------------------------------------
class Engine;
class Window;
class Renderer;
class InputSystem;
class AudioSystem;
class EventSystem;
class DevConsole;
class NetworkSystem;
class JobSystem;
class ImGuiUtils;

//-----------------------------------------------------------------------------------------------
extern Engine* g_engine;

//-----------------------------------------------------------------------------------------------
struct EngineConfig
{
	AudioConfig				m_audioConfig;
	DevConsoleConfig		m_devConsoleConfig;
	EventConfig				m_eventsConfig;
	InputConfig				m_inputConfig;
	RendererConfig			m_renderConfig;
	WindowConfig			m_windowConfig;
	ImGuiConfig				m_imguiConfig;
	NetworkSystemConfig		m_networkSystemConfig;
	JobSystemConfig			m_jobSystemConfig;
};

//-----------------------------------------------------------------------------------------------
class Engine
{
public:
	Engine(EngineConfig const& config);
	~Engine();
	
	void			BeginFrame();
	void			EndFrame();

	bool			IsDevConsoleTakingInput() const;
	bool			IsImGuiTakingKeyboardInput() const;
	bool			IsImGuiTakingMouseInput() const;
	bool			IsGameKeyboardInputAllowed() const;
	bool			IsGameMouseInputAllowed() const;
	bool			ShouldUsePointerCursor() const;

public:
	Window*			m_window		= nullptr;
	Renderer*		m_renderer		= nullptr;
	InputSystem*	m_input			= nullptr;
	AudioSystem*	m_audio			= nullptr;
	EventSystem*	m_events		= nullptr;
	DevConsole*		m_console		= nullptr;
	ImGuiUtils*		m_imgui			= nullptr;
	NetworkSystem*  m_networkSystem = nullptr;
	JobSystem*		m_jobSystem		= nullptr;

	Clock&			m_systemClock;

public:
	EngineConfig	m_config;
};