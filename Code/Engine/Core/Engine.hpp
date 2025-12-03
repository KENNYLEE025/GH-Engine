#pragma once

#include "Engine/Audio/AudioSystem.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Window/Window.hpp"
#include "Engine/Core/EventSystem.hpp"

class Engine;
class Window;
class Renderer;
class InputSystem;
class AudioSystem;
class EventSystem;

extern Engine* g_engine;

struct EngineConfig
{
	AudioConfig		m_audioConfig;
	EventConfig		m_eventsConfig;
	InputConfig		m_inputConfig;
	RendererConfig	m_renderConfig;
	WindowConfig	m_windowConfig;
};

class Engine
{
public:
	Engine(EngineConfig const& config);
	~Engine();
	
	void			BeginFrame();
	void			EndFrame();

public:
	Window*			m_window		= nullptr;
	Renderer*		m_renderer		= nullptr;
	InputSystem*	m_input			= nullptr;
	AudioSystem*	m_audio			= nullptr;
	EventSystem*	m_events		= nullptr;

public:
	EngineConfig	m_config;
};