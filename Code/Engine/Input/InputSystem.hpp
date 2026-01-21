#pragma once

#include "Engine/Input/KeyButtonState.hpp"
#include "Engine/Input/XBoxController.hpp"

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
extern unsigned char const	KEYCODE_ESC;
extern unsigned char const	KEYCODE_UPARROW;
extern unsigned char const	KEYCODE_DOWNARROW;
extern unsigned char const	KEYCODE_LEFTARROW;
extern unsigned char const	KEYCODE_RIGHTARROW;
extern unsigned char const	KEYCODE_LEFT_MOUSE_BUTTON;
extern unsigned char const	KEYCODE_RIGHT_MOUSE_BUTTON;
extern unsigned char const	KEYCODE_MIDDLE_MOUSE_BUTTON;
extern unsigned char const	KEYCODE_TILDE;
extern unsigned char const	KEYCODE_PLUS;
extern unsigned char const	KEYCODE_MINUS;
extern unsigned char const	KEYCODE_MULTIPLY;
extern unsigned char const	KEYCODE_DIVIDE;

//-----------------------------------------------------------------------------------------------
constexpr int				NUM_KEYCODES = 256;
constexpr int				NUM_XBOX_CONTROLLERS = 4;

//-----------------------------------------------------------------------------------------------
struct InputConfig
{
	bool m_isEnabled = true;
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

	bool isKeyDown(unsigned char keyCode) const;
	bool wasKeyJustPressed(unsigned char keyCode) const;
	bool wasKeyJustReleased(unsigned char keyCode) const;

	XBoxController const& GetController(int controllerID);
	
	InputConfig m_config;

protected:
	KeyButtonState m_keyStates[NUM_KEYCODES];
	XBoxController m_controllers[NUM_XBOX_CONTROLLERS] = {XBoxController(0), XBoxController(1), XBoxController(2), XBoxController(3)};
};