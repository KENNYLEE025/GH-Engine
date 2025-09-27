#pragma once
#include "Engine/Input/AnalogJoystick.hpp"
#include "Engine/Input/XBoxButtonID.hpp"
#include "Engine/Input/KeyButtonState.hpp"



class XBoxController
{
	friend class InputSystem;

public:
	XBoxController();
	~XBoxController() = default;

	bool					IsConnected() const;
	int						GetControllerID() const;
	
	AnalogJoystick const& GetLeftJoystick() const;
	AnalogJoystick const& GetRightJoystick() const;

	float					GetLeftTrigger() const;
	float					GetRightTrigger() const;
	

	KeyButtonState const&	GetButton(XBoxButtonID buttonID) const;
	bool					IsButtonDown(XBoxButtonID buttonID) const;
	bool					WasButtonJustPressed(XBoxButtonID buttonID) const;
	bool					WasButtonJustReleased(XBoxButtonID buttonID) const;
	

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
	KeyButtonState		m_buttons[(int)XBoxButtonID::NUM];
	AnalogJoystick		m_leftJoystick;
	AnalogJoystick		m_rightJoystick;
};