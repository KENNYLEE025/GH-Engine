#include "Engine/Core/DevConsole.hpp"

#include "Engine/Core/Engine.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Core/Timer.hpp"
#include "Engine/Core/EventSystem.hpp"
#include "Engine/Core/EngineCommon.hpp"

//-----------------------------------------------------------------------------------------------
DevConsole::DevConsole(DevConsoleConfig	const& config, DevConsoleMode mode)
	: m_config(config)
{
	m_mode = mode;
}

//-----------------------------------------------------------------------------------------------
DevConsole::~DevConsole()
{
	Shutdown();
	if (m_insertionPointBlinkTimer)
	{
		delete m_insertionPointBlinkTimer;
		m_insertionPointBlinkTimer = nullptr;
	}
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
		g_engine->m_events->SubscribeEventCallbackFunction("help", DevConsole::Command_Help);
		g_engine->m_events->SubscribeEventCallbackFunction("clear", DevConsole::Command_Clear);
		g_engine->m_events->SubscribeEventCallbackFunction("Quit", DevConsole::Command_Quit);
	}
}

//-----------------------------------------------------------------------------------------------
void DevConsole::Shutdown()
{
}

//-----------------------------------------------------------------------------------------------
void DevConsole::BeginFrame()
{
	if (!g_engine || !g_engine->m_input)
	{
		return;
	}

	if (m_insertionPointBlinkTimer && m_insertionPointBlinkTimer->DecrementPeriodIfElapsed())
	{
		m_insertionPointVisible = !m_insertionPointVisible;
	}

	DevConsole* console = g_engine->m_console;

	if (g_engine->m_input->wasKeyJustPressed(KEYCODE_TILDE))
	{
		console->ToggleOpen();
		if (m_mode == HIDDEN)
		{
			OnEscape();
		}
			
		return;
	}
	if (!console->IsOpen())
	{
		return;
	}

	if (g_engine->m_input->wasKeyJustPressed(KEYCODE_RETURN))
	{
		ExecuteInput();
		ResetInsertionPointBlink();
		return;
	}
	if (g_engine->m_input->wasKeyJustPressed(KEYCODE_ESC))
	{
		OnEscape();
		ResetInsertionPointBlink();
		g_engine->m_input->HandleKeyReleased(KEYCODE_ESC);
		return;
	}

	if (g_engine->m_input->wasKeyJustPressed(KEYCODE_LEFTARROW))		
	{ 
		OnLeftArrow();	
		ResetInsertionPointBlink();
	}
	if (g_engine->m_input->wasKeyJustPressed(KEYCODE_RIGHTARROW))		
	{ 
		OnRightArrow();	
		ResetInsertionPointBlink();
	}
	if (g_engine->m_input->wasKeyJustPressed(KEYCODE_HOME))
	{
		OnHome();
		ResetInsertionPointBlink();
	}

	if (g_engine->m_input->wasKeyJustPressed(KEYCODE_END))
	{
		OnEnd();
		ResetInsertionPointBlink();
	}

	if (g_engine->m_input->wasKeyJustPressed(KEYCODE_BACK))
	{
		OnBackspace();
		ResetInsertionPointBlink();
	}
	if (g_engine->m_input->wasKeyJustPressed(KEYCODE_DELETE))
	{
		OnDelete();
		ResetInsertionPointBlink();
	}

	if (g_engine->m_input->wasKeyJustPressed(KEYCODE_UPARROW))
	{
		OnHistoryUp();
		ResetInsertionPointBlink();
	}

	if (g_engine->m_input->wasKeyJustPressed(KEYCODE_DOWNARROW))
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

		Strings tokens = SplitStringOnDelimiter(currentLine, ' ');
		if (tokens.empty())
		{
			continue;
		}

		std::string const eventName = tokens[0];

		EventArgs args;
		for (int argIndex = 1; argIndex < (int)tokens.size(); argIndex++)
		{
			const auto& argumentText = tokens[argIndex];
			auto equalSignIndex = argumentText.find('=');

			if (equalSignIndex != std::string::npos)
			{
				auto keyName = argumentText.substr(0, equalSignIndex);
				auto valueText = argumentText.substr(equalSignIndex + 1);

				args.SetValue(keyName, valueText);
			}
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
	FireEvent("Quit");
	return true;
}

//-----------------------------------------------------------------------------------------------
void DevConsole::Render_OpenFull(AABB2 const& bounds, BitmapFont& font, float fontAspect) const
{
	if (m_mode != OPEN_FULL)
	{
		return;
	}

	// Cursor blinking
	if (m_insertionPointBlinkTimer && m_insertionPointBlinkTimer->DecrementPeriodIfElapsed())
	{
		auto* self = const_cast<DevConsole*>(this);
		self->m_insertionPointVisible = !self->m_insertionPointVisible;
	}

	// Local verts for background, text, and cursor
	std::vector<Vertex> backgroundVerts;
	std::vector<Vertex> textVerts;
	std::vector<Vertex> cursorVerts;

	// Background
	AddVertsForAABB2D(backgroundVerts, bounds, Rgba8(0, 0, 0, 128));

	const int visibleLineCount = (m_config.m_linesOnScreen > 0) ? m_config.m_linesOnScreen : 1;
	const float lineHeight = bounds.GetDimensions().y / (float)visibleLineCount;

	// Will be used to offset the text bounds to prevent from going at the screen
	const float innerBoundsX = 8.f;
	const float innerBoundsY = 2.f;

	// Calculate history lines to draw
	const int maxHistoryRows = visibleLineCount - 1;
	const int totalHistoryLines = (int)m_lines.size();
	int historyLinesToDraw = 0;
	if (maxHistoryRows > 0)
	{
		if (totalHistoryLines < maxHistoryRows)
		{
			historyLinesToDraw = totalHistoryLines;
		}
		else
		{
			historyLinesToDraw = maxHistoryRows;
		}
	}

	const int firstLineIndex = totalHistoryLines - historyLinesToDraw;
	Vec2 centerLeftAlignment(0.f, 0.5f);

	for (int lineIndexCount = 0; lineIndexCount < historyLinesToDraw; lineIndexCount++)
	{
		// Draw history lines (offset by the input text)
		const int currentIndex = firstLineIndex + lineIndexCount;
		DevConsoleLine const& line = m_lines[currentIndex];

		// Oldest goes the top, newest goes above input row
		const int rowIndexFromTop = (visibleLineCount - 2) - (historyLinesToDraw - 1 - lineIndexCount);
		AABB2 rowBounds = GetRowBoundsFromTopIndex(bounds, lineHeight, rowIndexFromTop);
		rowBounds.m_mins.x += innerBoundsX;
		rowBounds.m_maxs.x -= innerBoundsX;
		rowBounds.m_mins.y += innerBoundsY;
		rowBounds.m_maxs.y -= innerBoundsY;
		font.AddVertsForTextInBox2D(textVerts, line.m_text, rowBounds, lineHeight, line.m_textColor, fontAspect, centerLeftAlignment, SHRINK_TO_FIT);
	}
			
	// Draw input box
	const int inputRowIndexFromTop = visibleLineCount - 1;
	AABB2 inputBounds = GetRowBoundsFromTopIndex(bounds, lineHeight, inputRowIndexFromTop);

	AABB2 paddedInputTextBounds = inputBounds;
	paddedInputTextBounds.m_mins.x += innerBoundsX;
	paddedInputTextBounds.m_maxs.x -= innerBoundsX;
	paddedInputTextBounds.m_mins.y += innerBoundsY;
	paddedInputTextBounds.m_maxs.y -= innerBoundsY;

	std::string inputLine = "> " + m_inputText;


	float const boxWidth = paddedInputTextBounds.GetDimensions().x;
	float const boxHeight = paddedInputTextBounds.GetDimensions().y;
	float const fullWidthAtLineHeight = font.GetTextWidth(lineHeight, inputLine, fontAspect);

	float shrinkScale = 1.f;
	if (fullWidthAtLineHeight > boxWidth && fullWidthAtLineHeight > 0.f)
	{
		shrinkScale = boxWidth / fullWidthAtLineHeight;
	}

	float effectiveCellHeight = lineHeight * shrinkScale;

	if (effectiveCellHeight > boxHeight)
	{
		effectiveCellHeight = boxHeight;
	}

	font.AddVertsForTextInBox2D(textVerts, inputLine, paddedInputTextBounds, effectiveCellHeight, INPUT_TEXT, fontAspect, centerLeftAlignment, OVERRUN);

	// Draw cursor box
	if (m_insertionPointVisible)
	{
		int cursorPos = m_insertionPointPosition;
		if (cursorPos < 0) cursorPos = 0;
		if (cursorPos > (int)m_inputText.size()) cursorPos = (int)m_inputText.size();

		std::string const beforeCursor = "> " + m_inputText.substr(0, cursorPos);


		float const beforeCursorWidth = font.GetTextWidth(effectiveCellHeight, beforeCursor, fontAspect);
		float const renderedTextWidth = font.GetTextWidth(effectiveCellHeight, inputLine, fontAspect);

		float const leftoverX = boxWidth - renderedTextWidth;
		float const alignOffsetX = (leftoverX > 0.f) ? (leftoverX * centerLeftAlignment.x) : 0.f;

		float const leftoverY = boxHeight - effectiveCellHeight;
		float const alignOffsetY = (leftoverY > 0.f) ? (leftoverY * centerLeftAlignment.y) : 0.f;

		float const cursorX = paddedInputTextBounds.m_mins.x + alignOffsetX + beforeCursorWidth;
		float const cursorBottom = paddedInputTextBounds.m_mins.y + alignOffsetY;

		float const cursorWidth = 2.f;

		AABB2 cursorBox(Vec2(cursorX, cursorBottom), Vec2(cursorX + cursorWidth, cursorBottom + effectiveCellHeight));

		AddVertsForAABB2D(cursorVerts, cursorBox, INPUT_INSERTION_POINT);
	}

	// Execute draw call
	g_engine->m_renderer->BindTexture(nullptr);
	if (!backgroundVerts.empty())
	{
		g_engine->m_renderer->DrawVertexArray((int)backgroundVerts.size(), backgroundVerts.data());
	}

	if (!textVerts.empty())
	{
		g_engine->m_renderer->BindTexture(&font.GetTexture());
		g_engine->m_renderer->DrawVertexArray((int)textVerts.size(), textVerts.data());
	}

	if (!cursorVerts.empty())
	{
		g_engine->m_renderer->BindTexture(nullptr);
		g_engine->m_renderer->DrawVertexArray((int)cursorVerts.size(), cursorVerts.data());
	}
}

//-----------------------------------------------------------------------------------------------
const Rgba8 DevConsole::COLOR_ERROR = Rgba8::RED;
const Rgba8 DevConsole::COLOR_INFO_MAJOR = Rgba8::CYAN;
const Rgba8 DevConsole::COLOR_INFO_MINOR = Rgba8(0, 127, 127, 255);
const Rgba8 DevConsole::COLOR_WARNING = Rgba8::YELLOW;
const Rgba8 DevConsole::INPUT_INSERTION_POINT = Rgba8::WHITE;
const Rgba8 DevConsole::INPUT_TEXT = Rgba8::WHITE;