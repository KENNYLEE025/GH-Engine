#pragma once
#include "Engine/Input/KeyButtonState.hpp"

extern unsigned char const KEYCODE_F1;
extern unsigned char const KEYCODE_F2;
extern unsigned char const KEYCODE_F3;
extern unsigned char const KEYCODE_F4;
extern unsigned char const KEYCODE_F5;
extern unsigned char const KEYCODE_F6;
extern unsigned char const KEYCODE_F7;
extern unsigned char const KEYCODE_F8;
extern unsigned char const KEYCODE_F9;
extern unsigned char const KEYCODE_F10;
extern unsigned char const KEYCODE_F11;
extern unsigned char const KEYCODE_ESC;
extern unsigned char const KEYCODE_UPARROW;
extern unsigned char const KEYCODE_DOWNARROW;
extern unsigned char const KEYCODE_LEFTARROW;
extern unsigned char const KEYCODE_RIGHTARROW;

constexpr int NUM_KEYCODES = 256;
constexpr int NUM_XBOX_CONTROLLERS = 4;

class InputSystem
{
public:
	InputSystem();
	~InputSystem();

	void Startup();
	void ShutDown();

	void BeginFrame();
	void EndFrame();

	void HandleKeyPressed(unsigned char keyCode);
	void HandleKeyReleased(unsigned char keyCode);

	bool isKeyDown(unsigned char keyCode) const;
	bool wasKeyJustPressed(unsigned char keyCode) const;
	bool wasKeyJustReleased(unsigned char keyCode) const;

	void OnKeyDown(unsigned char keyCode);
	void OnKeyUp(unsigned char keyCode);

	// XBoxController const& GetController(int controllerIdx) const;
	
public:
	KeyButtonState m_keyStates[NUM_KEYCODES];
	// XBoxController m_controllers[NUM_XBOX_CONTROLLERS];

		
	
};