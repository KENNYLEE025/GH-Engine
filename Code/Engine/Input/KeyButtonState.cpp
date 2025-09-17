//TODO: POLISH UP KEYSTATE.CPP
#include "Engine/Input/KeyButtonState.hpp"
#include "Engine/Input/InputSystem.hpp"

KeyButtonState::KeyButtonState()
{
	for (int keyIndex = 0; keyIndex < NUM_KEYCODES; keyIndex++)
	{
		keyCurrentlyDown[keyIndex] = false;
		keyDownLastFrame[keyIndex] = false;
	}
}

KeyButtonState::KeyButtonState(KeyButtonState const& copyFrom)
{
	for (int keyIndex = 0; keyIndex < NUM_KEYCODES; keyIndex++)
	{
		keyCurrentlyDown[keyIndex] = copyFrom.keyCurrentlyDown[keyIndex];
		keyDownLastFrame[keyIndex] = copyFrom.keyDownLastFrame[keyIndex];
	}
}