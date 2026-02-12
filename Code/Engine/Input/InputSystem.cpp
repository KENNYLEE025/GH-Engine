#include "Engine/Input/InputSystem.hpp"
#include "Engine/Core/Engine.hpp"
#define WIN32_LEAN_AND_MEAN		// Always #define this before #including <windows.h>
#include <windows.h>

//-----------------------------------------------------------------------------------------------
unsigned char const KEYCODE_F1					= VK_F1;
unsigned char const KEYCODE_F2					= VK_F2;
unsigned char const KEYCODE_F3					= VK_F3;
unsigned char const KEYCODE_F4					= VK_F4;
unsigned char const KEYCODE_F5					= VK_F5;
unsigned char const KEYCODE_F6					= VK_F6;
unsigned char const KEYCODE_F7					= VK_F7;
unsigned char const KEYCODE_F8					= VK_F8;
unsigned char const KEYCODE_F9					= VK_F9;
unsigned char const KEYCODE_F10					= VK_F10;
unsigned char const KEYCODE_F11					= VK_F11;
unsigned char const KEYCODE_F12					= VK_F12;

unsigned char const KEYCODE_ESC					= VK_ESCAPE;
unsigned char const KEYCODE_TILDE				= 0xC0;

unsigned char const KEYCODE_UPARROW				= VK_UP;
unsigned char const KEYCODE_DOWNARROW			= VK_DOWN;
unsigned char const KEYCODE_LEFTARROW			= VK_LEFT;
unsigned char const KEYCODE_RIGHTARROW			= VK_RIGHT;

unsigned char const KEYCODE_LEFT_MOUSE_BUTTON	= VK_LBUTTON;
unsigned char const KEYCODE_RIGHT_MOUSE_BUTTON	= VK_RBUTTON;
unsigned char const KEYCODE_MIDDLE_MOUSE_BUTTON = VK_MBUTTON;

unsigned char const KEYCODE_PLUS				= VK_ADD;
unsigned char const KEYCODE_MINUS				= VK_SUBTRACT;
unsigned char const	KEYCODE_MULTIPLY			= VK_MULTIPLY;
unsigned char const KEYCODE_DIVIDE				= VK_DIVIDE;

unsigned char const	KEYCODE_RETURN				= VK_RETURN;
unsigned char const	KEYCODE_BACK				= VK_BACK;
unsigned char const	KEYCODE_INSERT				= VK_INSERT;
unsigned char const	KEYCODE_DELETE				= VK_DELETE;
unsigned char const	KEYCODE_HOME				= VK_HOME;
unsigned char const	KEYCODE_END					= VK_END;

//-----------------------------------------------------------------------------------------------
InputSystem::InputSystem(InputConfig const& config)
	:m_config(config)
{
	for (int controllerIndex = 0; controllerIndex < NUM_XBOX_CONTROLLERS; controllerIndex++)
	{
		m_controllers[controllerIndex].m_controllerID = controllerIndex;
	}
}

//-----------------------------------------------------------------------------------------------
InputSystem::~InputSystem()
{

}

//-----------------------------------------------------------------------------------------------
void InputSystem::Startup()
{
	g_engine->m_events->SubscribeEventCallbackFunction("KeyPressed", InputSystem::Event_KeyPressed);
	g_engine->m_events->SubscribeEventCallbackFunction("KeyReleased", InputSystem::Event_KeyReleased);
}

//-----------------------------------------------------------------------------------------------
void InputSystem::Shutdown()
{

}

//-----------------------------------------------------------------------------------------------
void InputSystem::BeginFrame()
{
	for (int controllerIndex = 0; controllerIndex < NUM_XBOX_CONTROLLERS; ++controllerIndex)
	{
		m_controllers[controllerIndex].PollNewStatus();
	}
}

//-----------------------------------------------------------------------------------------------
void InputSystem::EndFrame()
{
	for (int i = 0; i < NUM_KEYCODES; i++)
	{
		m_keyStates[i].m_wasPressedLastFrame = m_keyStates[i].m_isPressed;
	}
}

//-----------------------------------------------------------------------------------------------
void InputSystem::HandleKeyPressed(unsigned char keyCode)
{
	m_keyStates[keyCode].m_isPressed = true;
}

//-----------------------------------------------------------------------------------------------
void InputSystem::HandleKeyReleased(unsigned char keyCode)
{
	m_keyStates[keyCode].m_isPressed = false;
}

//-----------------------------------------------------------------------------------------------
bool InputSystem::isKeyDown(unsigned char keyCode) const
{
	return m_keyStates[keyCode].m_isPressed;
}

//-----------------------------------------------------------------------------------------------
bool InputSystem::wasKeyJustPressed(unsigned char keyCode) const
{
	return m_keyStates[keyCode].m_isPressed && !m_keyStates[keyCode].m_wasPressedLastFrame;
}

//-----------------------------------------------------------------------------------------------
bool InputSystem::wasKeyJustReleased(unsigned char keyCode) const
{
	return !m_keyStates[keyCode].m_isPressed && m_keyStates[keyCode].m_wasPressedLastFrame;
}

//-----------------------------------------------------------------------------------------------
XBoxController const& InputSystem::GetController(int controllerID)
{
	return m_controllers[controllerID];
}

bool InputSystem::Event_KeyPressed(EventArgs& args)
{
	if (!g_engine || !g_engine->m_input)
	{
		return false;
	}

	unsigned char keyCode = (unsigned char)args.GetValue("KeyCode", -1);
	g_engine->m_input->HandleKeyPressed(keyCode);
	return false;
}
//-----------------------------------------------------------------------------------------------
bool InputSystem::Event_KeyReleased(EventArgs& args)
{
	if (!g_engine || !g_engine->m_input)
	{
		return false;
	}

	unsigned char keyCode = (unsigned char)args.GetValue("KeyCode", -1);
	g_engine->m_input->HandleKeyReleased(keyCode);
	return false;
}
