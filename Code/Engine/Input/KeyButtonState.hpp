#pragma once

//-----------------------------------------------------------------------------------------------
struct KeyButtonState
{
public:

	bool m_isPressed;
	bool m_wasPressedLastFrame;

public:
	~KeyButtonState() {}
	KeyButtonState();
	KeyButtonState(KeyButtonState const& copyFrom);
};