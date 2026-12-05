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
static const int NUM_LINES_ON_SCREEN = 40;
static const int MAX_COMMAND_HISTORY = 128;

static const Vec2 LEFT_ALIGNED = Vec2(0, 0.5f);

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
	int m_linesOnScreen = NUM_LINES_ON_SCREEN;
	int m_maxCommandHistory = MAX_COMMAND_HISTORY;
	bool m_startOpen = false;

	bool m_canShowTimestamp = false;
	bool m_showFrameNumber = true;
};

//-----------------------------------------------------------------------------------------------
struct OpenFullLayout
{
	int m_visibleLineCount = NUM_LINES_ON_SCREEN;
	float m_lineHeight = 0.f;

	float m_innerBoundsX = 8.f;
	float m_innerBoundsY = 2.f;

	Vec2 m_alignment = LEFT_ALIGNED;
};

//-----------------------------------------------------------------------------------------------
struct InputRenderInfo
{
	AABB2 m_paddedTextBounds;
	std::string inputLine;

	float m_boxWidth = 0.f;
	float m_boxHeight = 0.f;
	float m_effectiveCellHeight = 0.f;

	Vec2 m_alignment = LEFT_ALIGNED;
};

//-----------------------------------------------------------------------------------------------
struct DevConsoleLine
{
	std::string m_text;
	Rgba8 m_textColor;

	std::string m_timestamp;
	int m_frameNumber = 0;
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


	// Dev console configs
	void			SetMode(DevConsoleMode mode);
	DevConsoleMode	GetMode() const;

	// Dev console render
	void			Render_OpenFull(AABB2 const& bounds, BitmapFont& font, float fontAspect = 1.f) const;
	OpenFullLayout	ComputeOpenFullLayout(AABB2 const& bounds) const;
	void			BuildHistoryTextVerts(std::vector<Vertex>& textVerts, AABB2 const& bounds, BitmapFont& font, float fontAspect, OpenFullLayout const& layout) const;
	InputRenderInfo BuildInputTextVerts(std::vector<Vertex>& inputTextVerts, AABB2 const& bounds, BitmapFont& font, float fontAspect, OpenFullLayout const& layout) const;
	void			BuildCursorVerts(std::vector<Vertex>& cursorVerts, BitmapFont& font, float fontAspect, InputRenderInfo const& inputInfo) const;
	void			DrawOpenFull(std::vector<Vertex> const& backgroundVerts, std::vector<Vertex> const& textVerts, std::vector<Vertex> const& cursorVerts, BitmapFont& font) const;
	
	// Dev console events
	void			ToggleOpen();
	bool			IsOpen();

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

	void			SubmitCommand(std::string const& commandText);
	void			ExecuteInput();

	Strings			SplitStringsForMultipleValuesFromArgs(std::string commandText);
	
	AABB2			GetRowBoundsFromTopIndex(AABB2 const& bounds, float lineHeight, int rowIndexFromTop) const;

	std::string		GetCurrentTimestamp() const;
	std::string		GetFormattedLine(DevConsoleLine const& line) const;


	std::vector<DevConsoleLine> const&	GetLines() const;
	std::vector<std::string> const& GetCommandHistory() const;
	int									GetFrameNumber() const;

public:
	static			AABB2 GetPaddedBounds(AABB2 bounds, float padX, float padY);

	static bool		Event_KeyPressed(EventArgs& args);
	static bool		Event_CharInput(EventArgs& args);

	// Commands
	static bool		Command_Clear(EventArgs& args);
	static bool		Command_Help(EventArgs& args);
	static bool		Command_GameSpeed(EventArgs& args);
	static bool		Command_Quit(EventArgs& args);
	static bool		Command_Echo(EventArgs& args);

public:
	static const Rgba8 COLOR_ERROR;
	static const Rgba8 COLOR_WARNING;
	static const Rgba8 COLOR_INFO_MAJOR;
	static const Rgba8 COLOR_INFO_MINOR;
	static const Rgba8 INPUT_TEXT;
	static const Rgba8 INPUT_INSERTION_POINT;

protected:

	DevConsoleConfig			m_config;

	DevConsoleMode				m_mode						= DevConsoleMode::HIDDEN;
	double						m_nextBlinkTime				= 0.0;
	int							m_frameNumber				= 0;

	bool						m_isOpen = false;
	std::vector<DevConsoleLine> m_lines;		// Support a max limited number of lines
	std::string					m_inputText;

	// Blinking Line
	int							m_insertionPointPosition	= 0;			
	bool						m_insertionPointVisible		= true;
	Timer*						m_insertionPointBlinkTimer	= nullptr;

	std::vector<std::string>	m_commandHistory;
	int							m_historyIndex				= -1;
};