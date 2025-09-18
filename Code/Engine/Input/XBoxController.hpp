#pragma once
#include "Engine/Input/AnalogJoystick.hpp"

class XBoxController
{
	friend class InputSystem;

public:
	XBoxController() = default;
	~XBoxController() = default;

	bool IsConnected() const;
	int GetControllerID() const;
	
	AnalogJoystick const& GetLeftJoystick() const;

private:
	void Update();
	void Reset();

	void UpdateJoyStick(AnalogJoystick& out_joystick, short rawX, short rawY);
	void UpdateTrigger(float& out_triggerValue, unsigned char rawValue);
	//void UpdateButton(XboxButtonID buttonID, unsigned short buttonFlags, unsigned short buttonFlag);

private:
	int					m_id							= -1;
	bool 				m_isConnected					= false;
	float				m_leftTrigger					= 0.f;
	float				m_rightTrigger					= 0.f;
	//KeyButtonState		m_buttons[(int)XBoxController::NUM];
	AnalogJoystick		m_leftJoystick;
	AnalogJoystick		m_rightJoystick;
};