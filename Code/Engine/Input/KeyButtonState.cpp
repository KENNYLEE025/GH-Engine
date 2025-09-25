//TODO: POLISH UP KEYSTATE.CPP
#include "Engine/Input/KeyButtonState.hpp"
#include "Engine/Input/InputSystem.hpp"

//-----------------------------------------------------------------------------------------------
KeyButtonState::KeyButtonState()
{
	for (int keyIndex = 0; keyIndex < NUM_KEYCODES; keyIndex++)
	{
		m_isPressed = false;
		m_wasPressedLastFrame= false;
	}
}

//-----------------------------------------------------------------------------------------------
KeyButtonState::KeyButtonState(KeyButtonState const& copyFrom)
{
	for (int keyIndex = 0; keyIndex < NUM_KEYCODES; keyIndex++)
	{
		m_isPressed = copyFrom.m_isPressed;
		m_wasPressedLastFrame = copyFrom.m_wasPressedLastFrame;
	}
}