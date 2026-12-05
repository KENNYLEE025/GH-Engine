#include "Engine/Input/InputSystem.hpp"

#include "Engine/Core/Engine.hpp"
#include "Engine/Math/MathUtils.hpp"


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

unsigned char const KEYCODE_LEFT_BRACKET		= VK_OEM_4; // [ and {
unsigned char const KEYCODE_RIGHT_BRACKET		= VK_OEM_6; // ] and }

unsigned char const KEYCODE_UPARROW				= VK_UP;
unsigned char const KEYCODE_DOWNARROW			= VK_DOWN;
unsigned char const KEYCODE_LEFTARROW			= VK_LEFT;
unsigned char const KEYCODE_RIGHTARROW			= VK_RIGHT;

unsigned char const KEYCODE_PAGE_UP				= VK_NEXT;
unsigned char const KEYCODE_PAGE_DOWN			= VK_PRIOR;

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

unsigned char const KEYCODE_LSHIFT				= VK_SHIFT;
unsigned char const KEYCODE_RSHIFT				= VK_SHIFT;
unsigned char const KEYCODE_CONTROL				= VK_CONTROL;
unsigned char const KEYCODE_LCONTROL			= VK_LCONTROL;
unsigned char const KEYCODE_RCONTROL			= VK_RCONTROL;

unsigned char const KEYCODE_SPACE				= VK_SPACE;
unsigned char const	KEYCODE_TAB					= VK_TAB;

unsigned char const KEYCODE_ALT					= VK_MENU;
unsigned char const KEYCODE_LALT				= VK_LMENU;
unsigned char const KEYCODE_RALT				= VK_RMENU;

unsigned char const KEYCODE_LWIN				= VK_LWIN;
unsigned char const KEYCODE_RWIN				= VK_RWIN;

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
	// Get controllers 
	for (int controllerIndex = 0; controllerIndex < NUM_XBOX_CONTROLLERS; ++controllerIndex)
	{
		m_controllers[controllerIndex].PollNewStatus();
	}

	HWND hwnd = (HWND)g_engine->m_window->GetHwnd();
	bool hasFocus = (::GetActiveWindow() == hwnd);

	// If we lose window focus
	if (!hasFocus)
	{
		m_cursorState.m_cursorClientDelta = IntVec2(0, 0);
		m_cursorState.m_hadFocusLastFrame = false;

		m_cursorState.m_cursorClientPreviousPosition = m_cursorState.m_cursorClientCurrentPosition;
		m_cursorState.m_cursorClientCurrentPosition = Cursor_GetCursorClientPosition(hwnd);
		return;
	}

	// If we just regained focus
	if (!m_cursorState.m_hadFocusLastFrame)
	{
		IntVec2 dimensions = g_engine->m_window->GetClientDimensions();
		IntVec2 center(dimensions.x / 2, dimensions.y / 2);

		if (m_cursorState.m_cursorMode == CursorMode::FPS) Cursor_SetCursorClientPosition(hwnd, center);
		m_cursorState.m_cursorClientCurrentPosition = Cursor_GetCursorClientPosition(hwnd);
		m_cursorState.m_cursorClientPreviousPosition = m_cursorState.m_cursorClientCurrentPosition;
		m_cursorState.m_cursorClientDelta = IntVec2(0, 0);

		m_cursorState.m_hadFocusLastFrame = true;
		return;
	}
	
	// If we are currently in focus
	m_cursorState.m_hadFocusLastFrame = true;

	bool wantsHidden = (m_cursorState.m_cursorMode == CursorMode::FPS);
	bool windowsVisible = Cursor_IsCursorVisible();

	if (wantsHidden && windowsVisible)
	{
		Cursor_ForceCursorVisible(false);
	}
	else if (!wantsHidden && !windowsVisible)
	{
		Cursor_ForceCursorVisible(true);
	}

	m_cursorState.m_cursorClientPreviousPosition = m_cursorState.m_cursorClientCurrentPosition;
	m_cursorState.m_cursorClientCurrentPosition = Cursor_GetCursorClientPosition(hwnd);
	
	// Extract cursor delta; re-center cursor
	if (m_cursorState.m_cursorMode == CursorMode::FPS)
	{
		IntVec2 dimensions = g_engine->m_window->GetClientDimensions();
		IntVec2 center = IntVec2(dimensions.x / 2, dimensions.y / 2);

		m_cursorState.m_cursorClientDelta = m_cursorState.m_cursorClientCurrentPosition - center;

		Cursor_SetCursorClientPosition(hwnd, center);
		m_cursorState.m_cursorClientCurrentPosition = Cursor_GetCursorClientPosition(hwnd);
	}
	else
	{
		m_cursorState.m_cursorClientDelta = IntVec2(0, 0);
	}
}

//-----------------------------------------------------------------------------------------------
void InputSystem::EndFrame()
{
	for (int i = 0; i < NUM_KEYCODES; i++)
	{
		m_keyStates[i].m_wasPressedLastFrame = m_keyStates[i].m_isPressed;
	}

	m_mouseWheelDelta = 0;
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
bool InputSystem::IsKeyDown(unsigned char keyCode) const
{
	return m_keyStates[keyCode].m_isPressed;
}

//-----------------------------------------------------------------------------------------------
bool InputSystem::WasKeyJustPressed(unsigned char keyCode) const
{
	return m_keyStates[keyCode].m_isPressed && !m_keyStates[keyCode].m_wasPressedLastFrame;
}

//-----------------------------------------------------------------------------------------------
bool InputSystem::WasKeyJustReleased(unsigned char keyCode) const
{
	return !m_keyStates[keyCode].m_isPressed && m_keyStates[keyCode].m_wasPressedLastFrame;
}

//-----------------------------------------------------------------------------------------------
XBoxController const& InputSystem::GetController(int controllerID)
{
	return m_controllers[controllerID];
}

void InputSystem::SetCursorMode(CursorMode cursorMode)
{
	if (m_cursorState.m_cursorMode == cursorMode) return;
	m_cursorState.m_cursorMode = cursorMode;
	m_cursorState.m_cursorClientDelta = IntVec2(0, 0);
	if (cursorMode != CursorMode::FPS) return;
	HWND hwnd = (HWND)g_engine->m_window->GetHwnd();
	if (::GetActiveWindow() != hwnd) return;
	IntVec2 dimensions = g_engine->m_window->GetClientDimensions();
	IntVec2 center(dimensions.x / 2, dimensions.y / 2);
	Cursor_SetCursorClientPosition(hwnd, center);
	m_cursorState.m_cursorClientCurrentPosition = Cursor_GetCursorClientPosition(hwnd);
	m_cursorState.m_cursorClientPreviousPosition = m_cursorState.m_cursorClientCurrentPosition;
}

//-----------------------------------------------------------------------------------------------
Vec2 InputSystem::GetCursorClientDelta() const
{
	float cursorClientDeltaX = (float)m_cursorState.m_cursorClientDelta.x;
	float cursorClientDeltaY = (float)m_cursorState.m_cursorClientDelta.y;
	return Vec2(cursorClientDeltaX, cursorClientDeltaY);
}

//-----------------------------------------------------------------------------------------------
Vec2 InputSystem::GetCursorClientPosition() const
{
	float cursorClientPositionX = (float)m_cursorState.m_cursorClientCurrentPosition.x;
	float cursorClientPositionY = (float)m_cursorState.m_cursorClientCurrentPosition.y;
	return Vec2(cursorClientPositionX, cursorClientPositionY);
}

//-----------------------------------------------------------------------------------------------
Vec2 InputSystem::GetCursorNormalizedPosition() const
{
	Vec2 cursorClientPosition = GetCursorClientPosition();
	float clampedWindowX = (float)g_engine->m_window->GetClientDimensions().x;
	float clampedWindowY = (float)g_engine->m_window->GetClientDimensions().y;
	float normalizedX = RangeMapClamped(cursorClientPosition.x, 0.f, clampedWindowX, 0.f, 1.f);
	float normalizedY = RangeMapClamped(cursorClientPosition.y, 0.f, clampedWindowY, 0.f, 1.f);
	return Vec2(normalizedX, normalizedY);
}

//-----------------------------------------------------------------------------------------------
void InputSystem::HandleMouseWheel(int wheelDelta)
{
	m_mouseWheelDelta += wheelDelta / MOUSE_WHEEL_DELTA;
}

//-----------------------------------------------------------------------------------------------
int InputSystem::GetMouseWheelDelta() const
{
	return m_mouseWheelDelta;
}

//-----------------------------------------------------------------------------------------------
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

//-----------------------------------------------------------------------------------------------
bool InputSystem::Cursor_IsCursorVisible()
{
	CURSORINFO cursorInfo;
	cursorInfo.cbSize = sizeof(CURSORINFO);
	if (!::GetCursorInfo(&cursorInfo))
	{
		return true;
	}
	return (cursorInfo.flags & CURSOR_SHOWING) != 0;
}

//-----------------------------------------------------------------------------------------------
void InputSystem::Cursor_ForceCursorVisible(bool visible)
{
	if (visible)
	{
		while (::ShowCursor(TRUE) < 0) {}
	}
	else
	{
		while (::ShowCursor(FALSE) >= 0) {}
	}
}

//-----------------------------------------------------------------------------------------------
IntVec2 InputSystem::Cursor_GetCursorClientPosition(HWND hwnd)
{
	POINT p;
	::GetCursorPos(&p);
	::ScreenToClient(hwnd, &p);
	return IntVec2(p.x, p.y);
}

//-----------------------------------------------------------------------------------------------
void InputSystem::Cursor_SetCursorClientPosition(HWND hwnd, IntVec2 clientPos)
{
	POINT p;
	p.x = clientPos.x;
	p.y = clientPos.y;
	::ClientToScreen(hwnd, &p);
	::SetCursorPos(p.x, p.y);
}