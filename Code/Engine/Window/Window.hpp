#pragma once

#include "Engine/Math/Vec2.hpp"

#include <string>

//-----------------------------------------------------------------------------------------------
struct WindowConfig
{
	bool m_isEnabled = true;
	float m_clientAspect = 2.0f;						// Use 16.0f,9.0f for FullHD
	std::string m_windowTitle = "Unnamed Application";	// ...becomes ??? (Change this per project!)

};

//-----------------------------------------------------------------------------------------------
class Window
{
public:
	Window(WindowConfig const& config);
	~Window();
	
	Vec2 GetNormalizedMouseUV() const;

	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();

private:
	void CreateOSWindow();
	void RunMessagePump();
	
public:
	WindowConfig m_config;
	void* m_displayDeviceContext = 0;
	void* m_windowHandle = 0;
};