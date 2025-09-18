#pragma once

class XBoxController
{
public:
	XBoxController();
	~XBoxController();

	bool IsConnected() const;
	int GetControllerID() const;
	
};