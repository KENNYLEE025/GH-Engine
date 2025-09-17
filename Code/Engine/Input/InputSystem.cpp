#include "Engine/Input/InputSystem.hpp"
#include "Engine/Core/Engine.hpp"
#include "Game/App.hpp"
#include <windows.h>
unsigned char const KEYCODE_F1 = VK_F1;
unsigned char const KEYCODE_F2 = VK_F2;
unsigned char const KEYCODE_F3 = VK_F3;
unsigned char const KEYCODE_F4 = VK_F4;
unsigned char const KEYCODE_F5 = VK_F5;
unsigned char const KEYCODE_F6 = VK_F6;
unsigned char const KEYCODE_F7 = VK_F7;
unsigned char const KEYCODE_F8 = VK_F8;
unsigned char const KEYCODE_F9 = VK_F9;
unsigned char const KEYCODE_F10 = VK_F10;
unsigned char const KEYCODE_F11 = VK_F11;
unsigned char const KEYCODE_ESC = VK_ESCAPE;
unsigned char const KEYCODE_UPARROW = VK_UP;
unsigned char const KEYCODE_DOWNARROW = VK_DOWN;
unsigned char const KEYCODE_LEFTARROW = VK_LEFT;
unsigned char const KEYCODE_RIGHTARROW = VK_RIGHT;

InputSystem::InputSystem()
{

}

InputSystem::~InputSystem()
{

}

void InputSystem::Startup()
{
}

void InputSystem::ShutDown()
{
}

void InputSystem::BeginFrame()
{
	
}

void InputSystem::EndFrame()
{
	// SYSTEM CONTROLS
	if (g_engine->m_input->wasKeyJustPressed('Q'))
	{
		g_app->m_isQuitting = true;
	}
	if (g_engine->m_input->wasKeyJustPressed('P'))
	{
		g_app->m_isPaused = !g_app->m_isPaused;
	}
	if (g_engine->m_input->wasKeyJustPressed('O'))
	{
		g_app->m_isSlowMo = !g_app->m_isSlowMo;
	}
	if (g_engine->m_input->wasKeyJustPressed('L'))
	{
		g_app->m_pauseAfterNextUpdate = true;
	}
	// ToDo: Add ESCAPE to quit to title screen

	// PLAYER CONTROLS
	if (g_engine->m_input->wasKeyJustPressed(' '))
	{
		
	}
}

// Synonym for OnKeyDown
void InputSystem::HandleKeyPressed(unsigned char keyCode)
{
	m_keyStates->keyCurrentlyDown[keyCode] = true;
}

// Synonym for OnKeyUp
void InputSystem::HandleKeyReleased(unsigned char keyCode)
{
	m_keyStates->keyCurrentlyDown[keyCode] = false;
}

bool InputSystem::isKeyDown(unsigned char keyCode) const
{
	return m_keyStates->keyCurrentlyDown[keyCode];
}

bool InputSystem::wasKeyJustPressed(unsigned char keyCode) const
{
	return !m_keyStates->keyCurrentlyDown[keyCode] && m_keyStates->keyDownLastFrame[keyCode];
}

bool InputSystem::wasKeyJustReleased(unsigned char keyCode) const
{
	return m_keyStates->keyCurrentlyDown[keyCode] && !m_keyStates->keyDownLastFrame[keyCode];
}