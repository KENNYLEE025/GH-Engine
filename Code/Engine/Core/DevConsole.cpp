#include "Engine/Core/DevConsole.hpp"

#include "Engine/Core/Engine.hpp"
#include "Engine/NetworkSystem/NetworkSystem.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Core/Timer.hpp"
#include "Engine/Core/EventSystem.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/Mat44.hpp"

#include <chrono>
#include <iomanip>
#include <sstream>

//-----------------------------------------------------------------------------------------------
DevConsole::DevConsole(DevConsoleConfig	const& config, DevConsoleMode mode)
	: m_config(config)
	, m_mode(mode)
{
}

//-----------------------------------------------------------------------------------------------
DevConsole::~DevConsole()
{
	Shutdown();
}

//-----------------------------------------------------------------------------------------------
void DevConsole::Startup()
{
	if (!m_insertionPointBlinkTimer)
	{
		m_insertionPointBlinkTimer = new Timer(0.5, &g_engine->m_systemClock);
		m_insertionPointBlinkTimer->Start();
		m_insertionPointVisible = true;
	}
	if (g_engine && g_engine->m_events)
	{
		g_engine->m_events->SubscribeEventCallbackFunction("CharInput", DevConsole::Event_CharInput);
		g_engine->m_events->SubscribeEventCallbackFunction("echo", DevConsole::Command_Echo);
		g_engine->m_events->SubscribeEventCallbackFunction("help", DevConsole::Command_Help);
		g_engine->m_events->SubscribeEventCallbackFunction("clear", DevConsole::Command_Clear);
		g_engine->m_events->SubscribeEventCallbackFunction("quit", DevConsole::Command_Quit);
	}
}

//-----------------------------------------------------------------------------------------------
void DevConsole::Shutdown()
{
	if (m_insertionPointBlinkTimer)
	{
		delete m_insertionPointBlinkTimer;
		m_insertionPointBlinkTimer = nullptr;
	}
}

//-----------------------------------------------------------------------------------------------
void DevConsole::BeginFrame()
{
	m_frameNumber++;

	if (!g_engine || !g_engine->m_input)	return;

	if (m_insertionPointBlinkTimer && m_insertionPointBlinkTimer->DecrementPeriodIfElapsed())
	{
		m_insertionPointVisible = !m_insertionPointVisible;
	}

	DevConsole* console = g_engine->m_console;

	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_TILDE))
	{
		console->ToggleOpen();
		if (m_mode == HIDDEN)
		{
			m_isOpen = false;
		}
		return;
	}

	if (!console->IsOpen())	return;

	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_RETURN))
	{
		ExecuteInput();
		ResetInsertionPointBlink();
		return;
	}
	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_ESC))
	{
		OnEscape();
		ResetInsertionPointBlink();
		g_engine->m_input->HandleKeyReleased(KEYCODE_ESC);
		return;
	}

	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_LEFTARROW))		
	{ 
		OnLeftArrow();	
		ResetInsertionPointBlink();
	}
	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_RIGHTARROW))		
	{ 
		OnRightArrow();	
		ResetInsertionPointBlink();
	}
	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_HOME))
	{
		OnHome();
		ResetInsertionPointBlink();
	}

	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_END))
	{
		OnEnd();
		ResetInsertionPointBlink();
	}

	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_BACK))
	{
		OnBackspace();
		ResetInsertionPointBlink();
	}
	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_DELETE))
	{
		OnDelete();
		ResetInsertionPointBlink();
	}

	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_UPARROW))
	{
		OnHistoryUp();
		ResetInsertionPointBlink();
	}

	if (g_engine->m_input->WasKeyJustPressed(KEYCODE_DOWNARROW))
	{
		OnHistoryDown();
		ResetInsertionPointBlink();
	}
}

//-----------------------------------------------------------------------------------------------
void DevConsole::EndFrame()
{
}

//-----------------------------------------------------------------------------------------------
void DevConsole::Execute(std::string const& consoleCommandText)
{
	Strings lines = SplitStringOnDelimiter(consoleCommandText, '\n');

	for (int lineIndex = 0; lineIndex < (int)lines.size(); lineIndex++)
	{
		std::string const& currentLine = lines[lineIndex];

		if (currentLine.empty())
		{
			continue;
		}

		Strings tokens = SplitStringsForMultipleValuesFromArgs(currentLine);

		if (tokens.empty())
		{
			continue;
		}

		std::string const eventName = tokens[0];

		if (!_stricmp(eventName.c_str(), "RemoteCmd"))
		{
			if (g_engine && g_engine->m_networkSystem)
			{
				g_engine->m_networkSystem->SendRemoteCommand_Console(currentLine);
			}
			else
			{
				g_engine->m_console->AddLine("Remote Command Failed: Network System does not exist", DevConsole::COLOR_ERROR);
			}

			continue;
		}

		EventArgs args;

		for (int argIndex = 1; argIndex < (int)tokens.size(); argIndex++)
		{
			std::string const& argumentText = tokens[argIndex];
			size_t equalSignIndex = argumentText.find('=');

			if (equalSignIndex == std::string::npos)
			{
				continue;
			}

			std::string keyName = argumentText.substr(0, equalSignIndex);
			std::string valueText = argumentText.substr(equalSignIndex + 1);

			args.SetValue(keyName, valueText);
		}

		if (g_engine && g_engine->m_events)
		{
			g_engine->m_events->FireEvent(eventName, args);
		}
	}
}

//-----------------------------------------------------------------------------------------------
void DevConsole::AddLine(std::string const& text, Rgba8 const& color)
{
	DevConsoleLine line;
	line.m_text = text;
	line.m_textColor = color;

	line.m_timestamp = GetCurrentTimestamp();
	line.m_frameNumber = m_frameNumber;
	
	m_lines.push_back(line);
}

//-----------------------------------------------------------------------------------------------
void DevConsole::Render(AABB2 const& bounds) const
{
	if (m_mode != OPEN_FULL)
	{
		return;
	}

	if (m_config.m_camera)
	{
		g_engine->m_renderer->BeginCamera(*m_config.m_camera);
	}

	BitmapFont& font = *g_engine->m_renderer->CreateOrGetBitmapFont("Data/Fonts/SquirrelFixedFont");
	Render_OpenFull(bounds, font, 1.f);

	if (m_config.m_camera)
	{
		g_engine->m_renderer->EndCamera(*m_config.m_camera);
	}
}

//-----------------------------------------------------------------------------------------------
void DevConsole::SetMode(DevConsoleMode mode)
{
	m_mode = mode;
}

//-----------------------------------------------------------------------------------------------
DevConsoleMode DevConsole::GetMode() const
{
	return m_mode;
}

//-----------------------------------------------------------------------------------------------
void DevConsole::ToggleOpen()
{
	if (m_mode == HIDDEN)
	{
		SetMode(OPEN_FULL);
		m_isOpen = true;
	}
	else
	{
		SetMode(HIDDEN);
		m_isOpen = false;
	}

	ResetInsertionPointBlink();
}

//-----------------------------------------------------------------------------------------------
bool DevConsole::IsOpen()
{
	return m_isOpen;
}

//-----------------------------------------------------------------------------------------------
void DevConsole::OnEscape()
{
	if (!m_inputText.empty())
	{
		m_inputText.clear();
		m_insertionPointPosition = 0;
	}
	else
	{
		ToggleOpen();
	}
}

//-----------------------------------------------------------------------------------------------
void DevConsole::OnLeftArrow()
{
	if (m_insertionPointPosition > 0)
	{
		m_insertionPointPosition--;
	}
}

//-----------------------------------------------------------------------------------------------
void DevConsole::OnRightArrow()
{
	if (m_insertionPointPosition < (int)m_inputText.size())
	{
		m_insertionPointPosition++;
	}
}

//-----------------------------------------------------------------------------------------------
void DevConsole::OnHome()
{
	m_insertionPointPosition = 0;
}

//-----------------------------------------------------------------------------------------------
void DevConsole::OnEnd()
{
	m_insertionPointPosition = (int)m_inputText.size();
}

//-----------------------------------------------------------------------------------------------
void DevConsole::OnDelete()
{
	if (m_insertionPointPosition < (int)m_inputText.size())
	{
		m_inputText.erase(m_insertionPointPosition, 1);
	}
}

//-----------------------------------------------------------------------------------------------
void DevConsole::OnBackspace()
{
	if (m_insertionPointPosition > 0)
	{
		m_inputText.erase(m_insertionPointPosition - 1, 1);
		m_insertionPointPosition--;
	}
}

//-----------------------------------------------------------------------------------------------
void DevConsole::OnHistoryUp()
{
	if (m_commandHistory.empty())
		return;

	if (m_historyIndex > 0)
	{
		m_historyIndex--;
	}

	m_inputText = m_commandHistory[m_historyIndex];
	m_insertionPointPosition = (int)m_inputText.size();
}

//-----------------------------------------------------------------------------------------------
void DevConsole::OnHistoryDown()
{
	if (m_commandHistory.empty())
		return;

	if (m_historyIndex < (int)m_commandHistory.size() - 1)
	{
		m_historyIndex++;
		m_inputText = m_commandHistory[m_historyIndex];
	}
	else
	{
		m_historyIndex = (int)m_commandHistory.size();
		m_inputText.clear();
	}

	m_insertionPointPosition = (int)m_inputText.size();
}

//-----------------------------------------------------------------------------------------------
void DevConsole::ResetInsertionPointBlink()
{
	m_insertionPointVisible = true;

	if (m_insertionPointBlinkTimer)
	{
		m_insertionPointBlinkTimer->Start();
	}
}

//-----------------------------------------------------------------------------------------------
void DevConsole::SubmitCommand(std::string const& commandText)
{
	if (commandText.empty())
	{
		return;
	}

	AddLine("> " + commandText, COLOR_INFO_MINOR);

	Execute(commandText);

	m_commandHistory.push_back(commandText);

	if ((int)m_commandHistory.size() > m_config.m_maxCommandHistory)
	{
		m_commandHistory.erase(m_commandHistory.begin());
	}

	m_historyIndex = (int)m_commandHistory.size();
}

//-----------------------------------------------------------------------------------------------
void DevConsole::ExecuteInput()
{
	if (m_inputText.empty())
	{
		ToggleOpen();
		return;
	}

	// Echo command
	AddLine("> " + m_inputText, COLOR_INFO_MINOR);

	// Execute
	Execute(m_inputText);

	// Store command to history
	m_commandHistory.push_back(m_inputText);
	if ((int)m_commandHistory.size() > m_config.m_maxCommandHistory)
	{
		m_commandHistory.erase(m_commandHistory.begin());
	}

	m_historyIndex = (int)m_commandHistory.size();
	m_inputText.clear();
	m_insertionPointPosition = 0;
}

//-----------------------------------------------------------------------------------------------
AABB2 DevConsole::GetRowBoundsFromTopIndex(AABB2 const& bounds, float lineHeight, int rowIndexFromTop) const
{
	float const rowTopY = bounds.m_maxs.y - (float)rowIndexFromTop * lineHeight;
	float const rowBottomY = rowTopY - lineHeight;

	AABB2 result = AABB2(Vec2(bounds.m_mins.x, rowBottomY), Vec2(bounds.m_maxs.x, rowTopY));
	return result;
}

//-----------------------------------------------------------------------------------------------
Strings DevConsole::SplitStringsForMultipleValuesFromArgs(std::string commandText)
{
	Strings tokens;
	std::string currentToken;
	bool isInsideQuotes = false;

	for (int characterIndex = 0; characterIndex < (int)commandText.size(); characterIndex++)
	{
		char currentCharacter = commandText[characterIndex];

		if (currentCharacter == '"')
		{
			isInsideQuotes = !isInsideQuotes;
			continue;
		}

		if (currentCharacter == ' ' && !isInsideQuotes)
		{
			if (!currentToken.empty())
			{
				tokens.push_back(currentToken);
				currentToken.clear();
			}

			continue;
		}

		currentToken.push_back(currentCharacter);
	}

	if (!currentToken.empty())
	{
		tokens.push_back(currentToken);
	}

	return tokens;
}

//-----------------------------------------------------------------------------------------------
AABB2 DevConsole::GetPaddedBounds(AABB2 bounds, float padX, float padY)
{
	bounds.m_mins.x += padX;
	bounds.m_maxs.x -= padX;
	bounds.m_mins.y += padY;
	bounds.m_maxs.y -= padY;
	return bounds;
}

//-----------------------------------------------------------------------------------------------
bool DevConsole::Event_KeyPressed(EventArgs& args)
{
	args;

	if (!g_engine || !g_engine->m_console)
	{
		return false;
	}
	return true;
}

//-----------------------------------------------------------------------------------------------
bool DevConsole::Event_CharInput(EventArgs& args)
{
	if (!g_engine || !g_engine->m_console)
	{
		return false;
	}
	
	DevConsole* console = g_engine->m_console;
	if (!console->IsOpen())
	{
		return false;
	}

	std::string charInput = args.GetValue("Char", "");
	if (charInput.empty())
	{
		return false;
	}

	unsigned char character = (unsigned char)charInput[0];
	if (character < 32 || character > 126)
	{
		return false;

	}
	if (character == '`' || character == '~')
	{
		return false;
	}

	// Insert at insertion point
	if (console->m_insertionPointPosition < 0)
	{
		console->m_insertionPointPosition = 0;
	}
	if (console->m_insertionPointPosition > (int)console->m_inputText.size())
	{
		console->m_insertionPointPosition = (int)console->m_inputText.size();
	}

	console->m_inputText.insert(console->m_inputText.begin() + console->m_insertionPointPosition, (char)character);
	console->m_insertionPointPosition++;

	// Reset blink timer
	if (console->m_insertionPointBlinkTimer)
	{
		console->m_insertionPointBlinkTimer->Start();
		console->m_insertionPointVisible = true;
	}
	return true;
}

//-----------------------------------------------------------------------------------------------
bool DevConsole::Command_Clear([[maybe_unused]] EventArgs& args)
{

	if (g_engine && g_engine->m_console)
	{
		g_engine->m_console->m_lines.clear();
	}
	return true;
}

//-----------------------------------------------------------------------------------------------
bool DevConsole::Command_Help(EventArgs& args)
{
	UNUSED(args);

	if (!g_engine || !g_engine->m_console || !g_engine->m_events)
	{
		return false;
	}

	DevConsole* console = g_engine->m_console;
	console->AddLine("Available commands:", g_engine->m_console->COLOR_INFO_MAJOR);
	std::vector<std::string> commandList = g_engine->m_events->GetRegisteredEvents();
	for (auto const& command : commandList)
	{
		console->AddLine(command, DevConsole::COLOR_INFO_MINOR);
	}
	return true;

}

//-----------------------------------------------------------------------------------------------
bool DevConsole::Command_GameSpeed(EventArgs& args)
{
	if (!args.HasKey("value"))
	{
		g_engine->m_console->AddLine("Incorrect usage: gamespeed value=<number>", DevConsole::COLOR_ERROR);
		g_engine->m_console->AddLine("Example: gamespeed value=2", DevConsole::COLOR_INFO_MAJOR);
		return true;
	}

	float gameSpeed = args.GetValue("value", 1.f);
	g_engine->m_systemClock.SetTimeScale((double)gameSpeed);
	g_engine->m_console->AddLine(Stringf("Game speed set to %.3f", gameSpeed), DevConsole::COLOR_INFO_MAJOR);
	return true;
}

//-----------------------------------------------------------------------------------------------
bool DevConsole::Command_Quit(EventArgs& args)
{
	UNUSED(args);
	return false;
}

//-----------------------------------------------------------------------------------------------
bool DevConsole::Command_Echo(EventArgs& args)
{
	std::string stringToEcho = "";
	if (args.HasKey("text"))
	{
		stringToEcho = args.GetValue("text", "");
	}

	bool isRemote = args.GetValue("remote", false);

	if (isRemote)
	{
		g_engine->m_console->AddLine(Stringf("[remote] %s", stringToEcho.c_str()), DevConsole::COLOR_INFO_MAJOR);
	}
	else
	{
		g_engine->m_console->AddLine(Stringf("[local] %s", stringToEcho.c_str()), DevConsole::COLOR_INFO_MAJOR);
	}

	return true;
}

//-----------------------------------------------------------------------------------------------
void DevConsole::Render_OpenFull(AABB2 const& bounds, BitmapFont& font, float fontAspect) const
{
	if (m_mode != OPEN_FULL)
	{
		return;
	}

	if (m_insertionPointBlinkTimer && m_insertionPointBlinkTimer->DecrementPeriodIfElapsed())
	{
		auto* self = const_cast<DevConsole*>(this);
		self->m_insertionPointVisible = !self->m_insertionPointVisible;
	}

	std::vector<Vertex> backgroundVerts;
	std::vector<Vertex> textVerts;
	std::vector<Vertex> cursorVerts;

	OpenFullLayout layout = ComputeOpenFullLayout(bounds);

	// Translucent screen
	Rgba8 boundsColor = Rgba8(0, 0, 0, 128);
	AddVertsForAABB2D(backgroundVerts, bounds, boundsColor);

	// Dev Console Text History
	BuildHistoryTextVerts(textVerts, bounds, font, fontAspect, layout);
	InputRenderInfo inputInfo = BuildInputTextVerts(textVerts, bounds, font, fontAspect, layout);
	
	// Cursor
	BuildCursorVerts(cursorVerts, font, fontAspect, inputInfo);

	// Execute draw call
	DrawOpenFull(backgroundVerts, textVerts, cursorVerts, font);
}

//-----------------------------------------------------------------------------------------------
OpenFullLayout DevConsole::ComputeOpenFullLayout(AABB2 const& bounds) const
{
	OpenFullLayout layout;
	layout.m_visibleLineCount = (m_config.m_linesOnScreen > 0) ? m_config.m_linesOnScreen : 1;

	Vec2 const dims = bounds.GetDimensions();
	layout.m_lineHeight = dims.y / (float)layout.m_visibleLineCount;

	layout.m_innerBoundsX = 8.f;
	layout.m_innerBoundsY = 2.f;

	return layout;
}

//-----------------------------------------------------------------------------------------------
void DevConsole::BuildHistoryTextVerts(std::vector<Vertex>& textVerts, AABB2 const& bounds, BitmapFont& font, float fontAspect, OpenFullLayout const& layout) const
{
	// Calculate history lines to draw
	const int maxHistoryRows = layout.m_visibleLineCount - 1;
	const int totalHistoryLines = (int)m_lines.size();

	int historyLinesToDraw = 0;
	if (maxHistoryRows > 0)
	{
		historyLinesToDraw = (totalHistoryLines < maxHistoryRows) ? totalHistoryLines : maxHistoryRows;
	}

	const int firstLineIndex = totalHistoryLines - historyLinesToDraw;

	// Start drawing line text
	for (int lineIndexCount = 0; lineIndexCount < historyLinesToDraw; lineIndexCount++)
	{
		const int currentIndex = firstLineIndex + lineIndexCount;
		DevConsoleLine const& line = m_lines[currentIndex];

		// Oldest goes at the top, newest sits above the input row.
		const int rowIndexFromTop = (layout.m_visibleLineCount - 2) - (historyLinesToDraw - 1 - lineIndexCount);

		AABB2 rowBounds = GetRowBoundsFromTopIndex(bounds, layout.m_lineHeight, rowIndexFromTop);
		rowBounds = GetPaddedBounds(rowBounds, layout.m_innerBoundsX, layout.m_innerBoundsY);
		
		std::string formattedText = GetFormattedLine(line);
		font.AddVertsForTextInBox2D(textVerts, formattedText, rowBounds, layout.m_lineHeight, line.m_textColor, fontAspect, layout.m_alignment, SHRINK_TO_FIT);
	}
}

//-----------------------------------------------------------------------------------------------
InputRenderInfo DevConsole::BuildInputTextVerts(std::vector<Vertex>& inputTextVerts, AABB2 const& bounds, BitmapFont& font, float fontAspect, OpenFullLayout const& layout) const
{
	InputRenderInfo info;
	info.m_alignment = layout.m_alignment;

	// Input row is the last visible row
	const int inputRowIndexFromTop = layout.m_visibleLineCount - 1;
	AABB2 inputBounds = GetRowBoundsFromTopIndex(bounds, layout.m_lineHeight, inputRowIndexFromTop);

	info.m_paddedTextBounds = GetPaddedBounds(inputBounds, layout.m_innerBoundsX, layout.m_innerBoundsY);
	info.inputLine = "> " + m_inputText;

	info.m_boxWidth = info.m_paddedTextBounds.GetDimensions().x;
	info.m_boxHeight = info.m_paddedTextBounds.GetDimensions().y;

	float const fullWidthAtLineHeight = font.GetTextWidth(layout.m_lineHeight, info.inputLine, fontAspect);

	float shrinkScale = 1.f;
	if (fullWidthAtLineHeight > info.m_boxWidth && fullWidthAtLineHeight > 0.f)
	{
		shrinkScale = info.m_boxWidth / fullWidthAtLineHeight;
	}

	info.m_effectiveCellHeight = layout.m_lineHeight * shrinkScale;
	if (info.m_effectiveCellHeight > info.m_boxHeight)
	{
		info.m_effectiveCellHeight = info.m_boxHeight;
	}

	font.AddVertsForTextInBox2D(inputTextVerts, info.inputLine, info.m_paddedTextBounds, info.m_effectiveCellHeight, INPUT_TEXT, fontAspect, info.m_alignment, OVERRUN);
	return info;
}

//-----------------------------------------------------------------------------------------------
void DevConsole::BuildCursorVerts(std::vector<Vertex>& cursorVerts, BitmapFont& font, float fontAspect, InputRenderInfo const& inputInfo) const
{
	if (!m_insertionPointVisible)
	{
		return;
	}

	int cursorPos = GetClamped(m_insertionPointPosition, 0, (int)m_inputText.size());

	std::string const beforeCursor = "> " + m_inputText.substr(0, cursorPos);

	float const beforeCursorWidth = font.GetTextWidth(inputInfo.m_effectiveCellHeight, beforeCursor, fontAspect);
	float const renderedTextWidth = font.GetTextWidth(inputInfo.m_effectiveCellHeight, inputInfo.inputLine, fontAspect);

	float const leftoverX = inputInfo.m_boxWidth - renderedTextWidth;
	float const alignOffsetX = (leftoverX > 0.f) ? (leftoverX * inputInfo.m_alignment.x) : 0.f;

	float const leftoverY = inputInfo.m_boxHeight - inputInfo.m_effectiveCellHeight;
	float const alignOffsetY = (leftoverY > 0.f) ? (leftoverY * inputInfo.m_alignment.y) : 0.f;

	float const cursorX = inputInfo.m_paddedTextBounds.m_mins.x + alignOffsetX + beforeCursorWidth;
	float const cursorBottom = inputInfo.m_paddedTextBounds.m_mins.y + alignOffsetY;

	float const cursorWidth = 2.f;
	AABB2 cursorBox(Vec2(cursorX, cursorBottom), Vec2(cursorX + cursorWidth, cursorBottom + inputInfo.m_effectiveCellHeight));

	AddVertsForAABB2D(cursorVerts, cursorBox, INPUT_INSERTION_POINT);
}

//-----------------------------------------------------------------------------------------------
void DevConsole::DrawOpenFull(std::vector<Vertex> const& backgroundVerts, std::vector<Vertex> const& textVerts, std::vector<Vertex> const& cursorVerts, BitmapFont& font) const
{
	BlendMode prevBlend = g_engine->m_renderer->m_desiredBlendMode;
	DepthMode prevDepth = g_engine->m_renderer->m_desiredDepthMode;

	g_engine->m_renderer->SetBlendMode(BlendMode::ALPHA);
	g_engine->m_renderer->m_desiredDepthMode = DepthMode::DISABLED;

	g_engine->m_renderer->SetModelConstants(Mat44(), Rgba8::WHITE);

	g_engine->m_renderer->BindTexture(nullptr);
	if (!backgroundVerts.empty())
	{
		g_engine->m_renderer->DrawVertexArray((int)backgroundVerts.size(), backgroundVerts.data());
	}

	// Text (font texture)
	g_engine->m_renderer->BindTexture(nullptr);
	if (!textVerts.empty())
	{
		g_engine->m_renderer->BindTexture(&font.GetTexture());
		g_engine->m_renderer->DrawVertexArray((int)textVerts.size(), textVerts.data());
	}

	// Cursor (no texture)
	g_engine->m_renderer->BindTexture(nullptr);
	if (!cursorVerts.empty())
	{
		g_engine->m_renderer->BindTexture(nullptr);
		g_engine->m_renderer->DrawVertexArray((int)cursorVerts.size(), cursorVerts.data());
	}

	g_engine->m_renderer->SetBlendMode(prevBlend);
	g_engine->m_renderer->m_desiredDepthMode = prevDepth;
}

//-----------------------------------------------------------------------------------------------
std::string DevConsole::GetCurrentTimestamp() const
{
	std::chrono::system_clock::time_point currentTime = std::chrono::system_clock::now();
	std::time_t currentTimeT = std::chrono::system_clock::to_time_t(currentTime);

	std::tm localTime = {};
	localtime_s(&localTime, &currentTimeT);

	std::ostringstream formattedTime;
	formattedTime << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S");

	return formattedTime.str();
}

//-----------------------------------------------------------------------------------------------
std::string DevConsole::GetFormattedLine(DevConsoleLine const& line) const
{
	std::string formattedText;

	if (m_config.m_canShowTimestamp)
	{
		formattedText += "[" + line.m_timestamp + "] ";
	}

	if (m_config.m_showFrameNumber)
	{
		formattedText += Stringf("[Frame %i] ", line.m_frameNumber);
	}

	formattedText += line.m_text;
	return formattedText;
}

//-----------------------------------------------------------------------------------------------
std::vector<DevConsoleLine> const& DevConsole::GetLines() const
{
	return m_lines;
}

//-----------------------------------------------------------------------------------------------
int DevConsole::GetFrameNumber() const
{
	return m_frameNumber;
}

//-----------------------------------------------------------------------------------------------
const Rgba8 DevConsole::COLOR_ERROR = Rgba8::RED;
const Rgba8 DevConsole::COLOR_INFO_MAJOR = Rgba8::CYAN;
const Rgba8 DevConsole::COLOR_INFO_MINOR = Rgba8::LIME;
const Rgba8 DevConsole::COLOR_WARNING = Rgba8::YELLOW;
const Rgba8 DevConsole::INPUT_INSERTION_POINT = Rgba8::WHITE;
const Rgba8 DevConsole::INPUT_TEXT = Rgba8::WHITE;
//-------------------------------------------------------------------------
std::vector<std::string> const& DevConsole::GetCommandHistory() const
{
	return m_commandHistory;
}
