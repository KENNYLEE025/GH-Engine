#pragma once

#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Renderer/BitmapFont.hpp"

#include <string>
#include <vector>

//-----------------------------------------------------------------------------------------------
enum DevConsoleMode
{
	HIDDEN,
	OPEN_FULL,
	NUM_MODES
};

//-----------------------------------------------------------------------------------------------
struct DevConsoleConfig
{
	bool m_isEnabled = true;
};

//-----------------------------------------------------------------------------------------------
struct DevConsoleLine
{
	std::string m_text;
	Rgba8 m_textColor;
};

//-----------------------------------------------------------------------------------------------
class DevConsole
{
public:
	DevConsole() = default;
	DevConsole(DevConsoleConfig config, DevConsoleMode mode = DevConsoleMode::HIDDEN);
	~DevConsole();

	void			Startup();
	void			Shutdown();
	void			BeginFrame();
	void			EndFrame();

	void			Execute(std::string const& consoleCommandText);
	void			AddLine(std::string const& text, Rgba8 const& color);
	void			Render(AABB2 const& bounds) const;

	void			SetMode(DevConsoleMode mode);
	DevConsoleMode	GetMode() const;
	
public:
	static const Rgba8 COLOR_ERROR;
	static const Rgba8 COLOR_WARNING;
	static const Rgba8 COLOR_INFO_MAJOR;
	static const Rgba8 COLOR_INFO_MINOR;

protected:
	void Render_OpenFull(AABB2 const& bounds, BitmapFont& font, float fontAspect = 1.f) const;

protected:
	DevConsoleConfig			m_config;
	DevConsoleMode				m_mode			= DevConsoleMode::HIDDEN;
	std::vector<DevConsoleLine> m_lines;		// Support a max limited number of lines
	int							m_frameNumber	= 0;
};