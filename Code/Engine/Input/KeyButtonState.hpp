#pragma once

struct KeyButtonState
{
public:

	bool keyCurrentlyDown[256];
	bool keyDownLastFrame[256];

public:
	~KeyButtonState() {}
	KeyButtonState();
	KeyButtonState(KeyButtonState const& copyFrom);
};