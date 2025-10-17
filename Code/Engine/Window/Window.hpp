#pragma once
struct WindowConfig
{
	bool m_isEnabled = true;
};

class Window
{
public:
	Window(WindowConfig const& config);
	~Window();
	
	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();

public:
	WindowConfig m_config;
};