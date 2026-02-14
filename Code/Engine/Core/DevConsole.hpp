#pragma once

#include "Engine/Core/EventSystem.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Core/Timer.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Renderer/Renderer.hpp"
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

	Renderer* m_renderer = nullptr;
	Camera* m_camera = nullptr;
	std::string m_fontName = "SquirrelFixedFont";
	float m_fontAspect = 0.7f;
	int m_linesOnScreen = 40;
	int m_maxCommandHistory = 128;
	bool m_startOpen = false;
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
	//DevConsole(DevConsoleConfig const& config);
	DevConsole(DevConsoleConfig const& config, DevConsoleMode mode = DevConsoleMode::HIDDEN);
	~DevConsole();

	void			Startup();
	void			Shutdown();
	void			BeginFrame();
	void			EndFrame();

	void			Execute(std::string const& consoleCommandText);
	void			AddLine(std::string const& text, Rgba8 const& color);
	void			Render(AABB2 const& bounds) const;
	void			Render_OpenFull(AABB2 const& bounds, BitmapFont& font, float fontAspect = 1.f) const;

	void			SetMode(DevConsoleMode mode);
	DevConsoleMode	GetMode() const;

	void			ToggleOpen();
	bool			IsOpen();
	
	// Dev console output
	void			OnEscape();
	void			OnLeftArrow();
	void			OnRightArrow();
	void			OnHome();
	void			OnEnd();
	void			OnDelete();
	void			OnBackspace();
	void			OnHistoryUp();
	void			OnHistoryDown();
	void			ResetInsertionPointBlink();
	void			ExecuteInput();

	AABB2			GetRowBoundsFromTopIndex(AABB2 const& bounds, float lineHeight, int rowIndexFromTop) const;

public:
	static bool		Event_KeyPressed(EventArgs& args);

	// Commands
	static bool		Event_CharInput(EventArgs& args);
	static bool		Command_Clear(EventArgs& args);
	static bool		Command_Help(EventArgs& args);
	static bool		Command_GameSpeed(EventArgs& args);
	static bool		Command_Quit(EventArgs& args);

public:
	static const Rgba8 COLOR_ERROR;
	static const Rgba8 COLOR_WARNING;
	static const Rgba8 COLOR_INFO_MAJOR;
	static const Rgba8 COLOR_INFO_MINOR;
	static const Rgba8 INPUT_TEXT;
	static const Rgba8 INPUT_INSERTION_POINT;

protected:
	double						m_nextBlinkTime = 0.0;

protected:
	DevConsoleConfig			m_config;

	DevConsoleMode				m_mode			= DevConsoleMode::HIDDEN;
	int							m_frameNumber	= 0;

	bool m_isOpen = false;
	std::vector<DevConsoleLine> m_lines;		// Support a max limited number of lines
	std::string m_inputText;

	// Blinking Line
	int m_insertionPointPosition = 0;			
	bool m_insertionPointVisible = true;
	Timer* m_insertionPointBlinkTimer = nullptr;

	std::vector<std::string> m_commandHistory;
	int m_historyIndex = -1;
};