#pragma once

class Engine;
class Renderer;
class InputSystem;

extern Engine* g_engine;

class Engine
{
public:
	Engine();
	~Engine();
	
	void BeginFrame();
	void EndFrame();

public:
	Renderer* m_renderer = nullptr;
	InputSystem* m_input = nullptr;
};