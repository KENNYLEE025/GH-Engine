#include "Engine.hpp"

Engine* g_engine = nullptr;

Renderer* m_renderer;


// #SD1ToDo: UNCOMMENT AFTER EACH SUBSYSTEM IS FUNCTIONAL
Engine::Engine()
{
	//m_renderer = new Renderer();
	//m_renderer->Startup();
}

Engine::~Engine()
{
	
	//if (m_renderer != nullptr)
	//{
	//	delete m_renderer;
	//	m_renderer = nullptr;
	//}
}

void Engine::BeginFrame()
{
	/*
	if (m_renderer != nullptr)
		m_renderer->BeginFrame();
	*/
}
