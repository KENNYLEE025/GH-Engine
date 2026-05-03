#define WIN_32_LEAN_AND_MEAN
#include <Windows.h>

#pragma comment( lib, "xinput9_1_0" )
#include <Xinput.h> 

#include "Engine/Input/XBoxButtonID.hpp"
#include "Engine/Input/XBoxController.hpp"

//-----------------------------------------------------------------------------------------------
XBoxController::XBoxController(int contollerID)
	: m_controllerID(contollerID)
{
}

//-----------------------------------------------------------------------------------------------
bool XBoxController::IsConnected() const
{
	return m_isConnected;
}

//-----------------------------------------------------------------------------------------------
int XBoxController::GetControllerID() const
{
	return m_controllerID;
}

//-----------------------------------------------------------------------------------------------
AnalogJoystick const& XBoxController::GetLeftJoystick() const
{
	return m_leftJoystick;
}

//-----------------------------------------------------------------------------------------------
AnalogJoystick const& XBoxController::GetRightJoystick() const
{
	return m_rightJoystick;
}

//-----------------------------------------------------------------------------------------------
float XBoxController::GetLeftTrigger() const
{
	return m_leftTrigger;
}

//-----------------------------------------------------------------------------------------------
float XBoxController::GetRightTrigger() const
{
	return m_rightTrigger;
}

//-----------------------------------------------------------------------------------------------
KeyButtonState const& XBoxController::GetButton(XBoxButtonID buttonID) const
{
	return m_buttons[(int)buttonID];
}

//-----------------------------------------------------------------------------------------------
bool XBoxController::IsButtonDown(XBoxButtonID buttonID) const
{
	return m_buttons[(int)buttonID].m_isPressed;
}

//-----------------------------------------------------------------------------------------------
bool XBoxController::WasButtonJustPressed(XBoxButtonID buttonID) const
{
	return (m_buttons[(int)buttonID].m_isPressed && !m_buttons[(int)buttonID].m_wasPressedLastFrame);
}

//-----------------------------------------------------------------------------------------------
bool XBoxController::WasButtonJustReleased(XBoxButtonID buttonID) const
{
	return (!m_buttons[(int)buttonID].m_isPressed && m_buttons[(int)buttonID].m_wasPressedLastFrame);
}

//-----------------------------------------------------------------------------------------------
void XBoxController::HandleButtonPressed(XBoxButtonID buttonID)
{
	m_buttons[(int)buttonID].m_isPressed = true;
}

//-----------------------------------------------------------------------------------------------
void XBoxController::HandleButtonReleased(XBoxButtonID buttonID)
{
	m_buttons[(int)buttonID].m_isPressed = false;
}

//-----------------------------------------------------------------------------------------------
void XBoxController::PollNewStatus()
{
	XINPUT_STATE xboxControllerState;
	DWORD result = XInputGetState(m_controllerID, &xboxControllerState);

	m_isConnected = (result == ERROR_SUCCESS);

	for (int buttonIndex = 0; buttonIndex < (int)NUM; buttonIndex++)
	{
		m_buttons[buttonIndex].m_wasPressedLastFrame = m_buttons[buttonIndex].m_isPressed;
	}

	if (m_isConnected)
	{
		WORD wButtons = xboxControllerState.Gamepad.wButtons;

		m_buttons[XBOX_BUTTON_A].m_isPressed = (wButtons & XINPUT_GAMEPAD_A) != 0;
		m_buttons[XBOX_BUTTON_B].m_isPressed = (wButtons & XINPUT_GAMEPAD_B) != 0;
		m_buttons[XBOX_BUTTON_X].m_isPressed = (wButtons & XINPUT_GAMEPAD_X) != 0;
		m_buttons[XBOX_BUTTON_Y].m_isPressed = (wButtons & XINPUT_GAMEPAD_Y) != 0;
		m_buttons[XBOX_BUTTON_LB].m_isPressed = (wButtons & XINPUT_GAMEPAD_LEFT_SHOULDER) != 0;
		m_buttons[XBOX_BUTTON_RB].m_isPressed = (wButtons & XINPUT_GAMEPAD_RIGHT_SHOULDER) != 0;
		m_buttons[XBOX_BUTTON_BACK].m_isPressed = (wButtons & XINPUT_GAMEPAD_BACK) != 0;
		m_buttons[XBOX_BUTTON_START].m_isPressed = (wButtons & XINPUT_GAMEPAD_START) != 0;
		m_buttons[XBOX_BUTTON_L3].m_isPressed = (wButtons & XINPUT_GAMEPAD_LEFT_THUMB) != 0;
		m_buttons[XBOX_BUTTON_R3].m_isPressed = (wButtons & XINPUT_GAMEPAD_RIGHT_THUMB) != 0;
		m_buttons[XBOX_BUTTON_UP].m_isPressed = (wButtons & XINPUT_GAMEPAD_DPAD_UP) != 0;
		m_buttons[XBOX_BUTTON_DOWN].m_isPressed = (wButtons & XINPUT_GAMEPAD_DPAD_DOWN) != 0;
		m_buttons[XBOX_BUTTON_LEFT].m_isPressed = (wButtons & XINPUT_GAMEPAD_DPAD_LEFT) != 0;
		m_buttons[XBOX_BUTTON_RIGHT].m_isPressed = (wButtons & XINPUT_GAMEPAD_DPAD_RIGHT) != 0;

		UpdateTrigger(m_leftTrigger, xboxControllerState.Gamepad.bLeftTrigger);
		UpdateTrigger(m_rightTrigger, xboxControllerState.Gamepad.bRightTrigger);
		UpdateJoyStick(m_leftJoystick, xboxControllerState.Gamepad.sThumbLX, xboxControllerState.Gamepad.sThumbLY);
		UpdateJoyStick(m_rightJoystick, xboxControllerState.Gamepad.sThumbRX, xboxControllerState.Gamepad.sThumbRY);
	}
	else
	{
		Reset();
	}
}

//-----------------------------------------------------------------------------------------------
void XBoxController::Reset()
{
	m_leftTrigger = 0.f;
	m_rightTrigger = 0.f;
	for (int buttonIndex = 0; buttonIndex < (int)NUM; buttonIndex++)
	{
		m_buttons[buttonIndex].m_isPressed = false;
		m_buttons[buttonIndex].m_wasPressedLastFrame = false;
	}
	m_leftJoystick.Reset();
	m_rightJoystick.Reset();
}

//-----------------------------------------------------------------------------------------------
void XBoxController::UpdateJoyStick(AnalogJoystick& out_joystick, short rawX, short rawY)
{
	float normalizedX = static_cast<float>(rawX) / 32767.f;
	float normalizedY = static_cast<float>(rawY) / 32767.f;

	out_joystick.UpdatePosition(normalizedX, normalizedY);
}

//-----------------------------------------------------------------------------------------------
void XBoxController::UpdateTrigger(float& out_triggerValue, unsigned char rawValue)
{
	out_triggerValue = static_cast<float>(rawValue) / 255.f;
}

//-----------------------------------------------------------------------------------------------
void XBoxController::UpdateButton(XBoxButtonID buttonID, unsigned short buttonFlags, unsigned short buttonFlag)
{
	WORD wButtons = buttonFlags;
	m_buttons[(int)buttonID].m_isPressed = (wButtons & buttonFlag) != 0;
}