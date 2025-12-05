#include "Engine/Core/DevConsole.hpp"


//-----------------------------------------------------------------------------------------------
DevConsole::DevConsole(DevConsoleConfig	config, DevConsoleMode mode)
	: m_config(config)
{
	m_mode = mode;
}

//-----------------------------------------------------------------------------------------------
DevConsole::~DevConsole()
{

}

//-----------------------------------------------------------------------------------------------
void DevConsole::Startup()
{

}

//-----------------------------------------------------------------------------------------------
void DevConsole::Shutdown()
{

}

//-----------------------------------------------------------------------------------------------
void DevConsole::BeginFrame()
{

}

//-----------------------------------------------------------------------------------------------
void DevConsole::EndFrame()
{

}

//-----------------------------------------------------------------------------------------------
void DevConsole::Execute(std::string const& consoleCommandText)
{
	consoleCommandText;
}

//-----------------------------------------------------------------------------------------------
void DevConsole::AddLine(Rgba8 const& color, std::string const& text)
{
	text;
	color;
}

//-----------------------------------------------------------------------------------------------
void DevConsole::Render(AABB2 const& bounds) const
{
	Rgba8 consoleBackgroundColor = Rgba8(0, 0, 0, 127);
	bounds;
	// Set console to max screen size
}

//-----------------------------------------------------------------------------------------------
void DevConsole::Render_OpenFull(AABB2 const& bounds, BitmapFont& font, float fontAspect) const
{
	bounds;
	font;
	fontAspect;
}

