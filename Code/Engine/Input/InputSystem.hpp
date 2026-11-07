#pragma once

#include "Engine/Input/KeyButtonState.hpp"
#include "Engine/Input/XBoxController.hpp"
#include "Engine/Core/EventSystem.hpp"

#define WIN32_LEAN_AND_MEAN		// Always #define this before #including <windows.h>
#include <windows.h>

//-----------------------------------------------------------------------------------------------
extern unsigned char const	KEYCODE_F1;
extern unsigned char const	KEYCODE_F2;
extern unsigned char const	KEYCODE_F3;
extern unsigned char const	KEYCODE_F4;
extern unsigned char const	KEYCODE_F5;
extern unsigned char const	KEYCODE_F6;
extern unsigned char const	KEYCODE_F7;
extern unsigned char const	KEYCODE_F8;
extern unsigned char const	KEYCODE_F9;
extern unsigned char const	KEYCODE_F10;
extern unsigned char const	KEYCODE_F11;
extern unsigned char const	KEYCODE_F12;

extern unsigned char const	KEYCODE_ESC;
extern unsigned char const	KEYCODE_TILDE;

extern unsigned char const	KEYCODE_LEFT_BRACKET;
extern unsigned char const	KEYCODE_RIGHT_BRACKET;

extern unsigned char const	KEYCODE_UPARROW;
extern unsigned char const	KEYCODE_DOWNARROW;
extern unsigned char const	KEYCODE_LEFTARROW;
extern unsigned char const	KEYCODE_RIGHTARROW;

extern unsigned char const	KEYCODE_PAGE_UP;
extern unsigned char const	KEYCODE_PAGE_DOWN;

extern unsigned char const	KEYCODE_LEFT_MOUSE_BUTTON;
extern unsigned char const	KEYCODE_RIGHT_MOUSE_BUTTON;
extern unsigned char const	KEYCODE_MIDDLE_MOUSE_BUTTON;

extern unsigned char const	KEYCODE_PLUS;
extern unsigned char const	KEYCODE_MINUS;
extern unsigned char const	KEYCODE_MULTIPLY;
extern unsigned char const	KEYCODE_DIVIDE;

extern unsigned char const	KEYCODE_RETURN;
extern unsigned char const	KEYCODE_BACK;
extern unsigned char const	KEYCODE_INSERT;
extern unsigned char const	KEYCODE_DELETE;
extern unsigned char const	KEYCODE_HOME;
extern unsigned char const	KEYCODE_END;

extern unsigned char const	KEYCODE_LSHIFT;
extern unsigned char const	KEYCODE_RSHIFT;
extern unsigned char const	KEYCODE_LCONTROL;
extern unsigned char const	KEYCODE_RCONTROL;

extern unsigned char const	KEYCODE_SPACE;
extern unsigned char const	KEYCODE_TAB;

extern unsigned char const KEYCODE_CONTROL;
extern unsigned char const KEYCODE_LCONTROL;
extern unsigned char const KEYCODE_RCONTROL;

extern unsigned char const KEYCODE_ALT;
extern unsigned char const KEYCODE_LALT;
extern unsigned char const KEYCODE_RALT;

extern unsigned char const KEYCODE_LWIN;
extern unsigned char const KEYCODE_RWIN;

//-----------------------------------------------------------------------------------------------
constexpr int				NUM_KEYCODES = 256;
constexpr int				NUM_XBOX_CONTROLLERS = 4;
constexpr int				MOUSE_WHEEL_DELTA = 120;

//-----------------------------------------------------------------------------------------------
struct InputConfig
{
	bool m_isEnabled = true;
};

enum class CursorMode
{
	POINTER,
	FPS,
};

struct CursorState
{
	IntVec2		m_cursorClientDelta;
	IntVec2		m_cursorClientCurrentPosition;
	IntVec2		m_cursorClientPreviousPosition;
	
	CursorMode	m_cursorMode			= CursorMode::POINTER;

	bool	m_isDesiredHidden = false;
	bool	m_hadFocusLastFrame = false;
};

//-----------------------------------------------------------------------------------------------
class InputSystem
{
public:
	InputSystem(InputConfig const& config);
	~InputSystem();

	void Startup();
	void Shutdown();

	void BeginFrame();
	void EndFrame();

	void HandleKeyPressed(unsigned char keyCode);
	void HandleKeyReleased(unsigned char keyCode);

	bool IsKeyDown(unsigned char keyCode) const;
	bool WasKeyJustPressed(unsigned char keyCode) const;
	bool WasKeyJustReleased(unsigned char keyCode) const;

	XBoxController const& GetController(int controllerID);
	
	InputConfig		m_config;
	CursorState		m_cursorState;

	void SetCursorMode(CursorMode cursorMode);
	Vec2 GetCursorClientDelta() const;
	Vec2 GetCursorClientPosition() const;
	Vec2 GetCursorNormalizedPosition() const;

	void HandleMouseWheel(int wheelDelta);
	int GetMouseWheelDelta() const;

public:
	static bool Event_KeyPressed(EventArgs& args);
	static bool Event_KeyReleased(EventArgs& args);

	static bool Cursor_IsCursorVisible();
	static void Cursor_ForceCursorVisible(bool visible);
	static IntVec2 Cursor_GetCursorClientPosition(HWND hwnd);
	static void Cursor_SetCursorClientPosition(HWND hwnd, IntVec2 clientPos);

protected:
	KeyButtonState	m_keyStates[NUM_KEYCODES];
	XBoxController	m_controllers[NUM_XBOX_CONTROLLERS] = {XBoxController(0), XBoxController(1), XBoxController(2), XBoxController(3)};

	int m_mouseWheelDelta = 0;
};