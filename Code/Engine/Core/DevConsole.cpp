	#include "Engine/Core/DevConsole.hpp"

	#include "Engine/Core/Engine.hpp"
	#include "Engine/Core/VertexUtils.hpp"
	#include "Engine/Core/Timer.hpp"
	#include "Engine/Core/EventSystem.hpp"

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
			m_insertionPointBlinkTimer = new Timer(0.5, nullptr);
			m_insertionPointBlinkTimer->Start();
			m_insertionPointVisible = true;
		}
		if (g_engine && g_engine->m_events)
		{
			g_engine->m_events->SubscribeEventCallbackFunction("CharInput", DevConsole::Event_CharInput);
			g_engine->m_events->SubscribeEventCallbackFunction("help", DevConsole::Command_Help);
			g_engine->m_events->SubscribeEventCallbackFunction("clear", DevConsole::Command_Clear);
			//g_engine->m_events->SubscribeEventCallbackFunction("quit", DevConsole::Quit);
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
		DevConsole* console = g_engine->m_console;

		if (g_engine->m_input->wasKeyJustPressed(KEYCODE_TILDE))
		{
			console->ToggleOpen();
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
			return;
		}

		if (g_engine->m_input->wasKeyJustPressed(KEYCODE_LEFTARROW))		OnLeftArrow();
		if (g_engine->m_input->wasKeyJustPressed(KEYCODE_RIGHTARROW))		OnRightArrow();
		if (g_engine->m_input->wasKeyJustPressed(KEYCODE_HOME))				OnHome();
		if (g_engine->m_input->wasKeyJustPressed(KEYCODE_END))				OnEnd();
		if (g_engine->m_input->wasKeyJustPressed(KEYCODE_BACK))				OnBackspace();
		if (g_engine->m_input->wasKeyJustPressed(KEYCODE_DELETE))			OnDelete();
		if (g_engine->m_input->wasKeyJustPressed(KEYCODE_UPARROW))			OnHistoryUp();
		if (g_engine->m_input->wasKeyJustPressed(KEYCODE_DOWNARROW))		OnHistoryDown();

		ResetInsertionPointBlink();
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
			SetMode(HIDDEN);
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
		m_insertionPointBlinkTimer->Start();
		m_insertionPointVisible = true;
	}

	//-----------------------------------------------------------------------------------------------
	void DevConsole::ExecuteInput()
	{
		if (m_inputText.empty())
		{
			OnEscape();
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

		// Reset input
		m_inputText.clear();
		m_insertionPointPosition = 0;
		m_historyIndex = (int)m_commandHistory.size();

		SetMode(HIDDEN);
	}

	//-----------------------------------------------------------------------------------------------
	bool DevConsole::Event_KeyPressed(EventArgs& args)
	{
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
			charInput = args.GetValue("CharCode", "");
		}
		if (charInput.empty())
		{
			charInput = args.GetValue("Ascii", "");
		}
		if (charInput.empty())
		{
			return false;
		}

		int code = 0;
		try
		{
			code = std::stoi(charInput);
		}
		catch (...)
		{
			return false;
		}
		if (code < 32 || code > 126 || code == 126 || code == 96)
		{
			return false;
		}

		char c = static_cast<char>(code);

		// Insert at insertion point
		if (console->m_insertionPointPosition < 0)
		{
			console->m_insertionPointPosition = 0;
		}
		if (console->m_insertionPointPosition > (int)console->m_inputText.size())
		{
			console->m_insertionPointPosition = (int)console->m_inputText.size();
		}

		console->m_inputText.insert(console->m_inputText.begin() + console->m_insertionPointPosition, c);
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
	bool DevConsole::Command_Clear(EventArgs& args)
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
	void DevConsole::Render_OpenFull(AABB2 const& bounds, BitmapFont& font, float fontAspect) const
	{
		if (m_mode != OPEN_FULL)
		{
			return;
		}

		if (m_insertionPointBlinkTimer && m_insertionPointBlinkTimer->DecrementPeriodIfElapsed())
		{
			const_cast<DevConsole*>(this)->m_insertionPointVisible = !const_cast<DevConsole*>(this)->m_insertionPointVisible;
		}

		// Background rendering
		std::vector<Vertex> debugBackgroundVerts;
		Rgba8 debugBackgroundColor = Rgba8(0, 0, 0, 128);
		AddVertsForAABB2D(debugBackgroundVerts, bounds, debugBackgroundColor);

		float lineHeight = 20.f;
		float boxOffset = 10.f;
		float xBounds = bounds.m_mins.x + boxOffset;
		float yBounds = bounds.m_mins.y + boxOffset;

		std::vector<Vertex> textVerts;

		for (int lineCount = 0; lineCount < (int)m_lines.size(); lineCount++)
		{
			DevConsoleLine const& currentLine = m_lines[m_lines.size() - 1 - lineCount];

			float maxWidth = bounds.m_maxs.x - boxOffset;
			float textWidth = font.GetTextWidth(lineHeight, currentLine.m_text, fontAspect);

			float scale = 1.f;
			if (textWidth > maxWidth)
			{
				scale = maxWidth / textWidth;
			}

			float modifiedCellHeight = lineHeight * scale;
			float verticalOffset = (lineHeight - modifiedCellHeight) * 0.5f;

			font.AddVertsForText2D(textVerts, Vec2(xBounds, yBounds + verticalOffset), modifiedCellHeight, currentLine.m_text, currentLine.m_textColor, fontAspect);

			// Limit to rendering set amount of lines (no overflow for now)
			yBounds += lineHeight;
			if (yBounds < bounds.m_mins.y)
			{
				break;
			}

			if (m_insertionPointVisible)
			{
				std::string beforeCursor = m_inputText.substr(0, m_insertionPointPosition);
				float cursorX = xBounds + font.GetTextWidth(lineHeight, beforeCursor, fontAspect);
				font.AddVertsForText2D(textVerts, Vec2(cursorX, yBounds), lineHeight, "|", INPUT_INSERTION_POINT, fontAspect);
			}
		}

		g_engine->m_renderer->BindTexture(nullptr);
		if (!debugBackgroundVerts.empty())
		{
			g_engine->m_renderer->DrawVertexArray((int)debugBackgroundVerts.size(), debugBackgroundVerts.data());
		}

		if (!textVerts.empty())
		{
			g_engine->m_renderer->BindTexture(&font.GetTexture());
			g_engine->m_renderer->DrawVertexArray((int)textVerts.size(), textVerts.data());
		}
	}

	//-----------------------------------------------------------------------------------------------
	const Rgba8 DevConsole::COLOR_ERROR = Rgba8::RED;
	const Rgba8 DevConsole::COLOR_INFO_MAJOR = Rgba8::GRAY;
	const Rgba8 DevConsole::COLOR_INFO_MINOR = Rgba8(63, 63, 63, 255);
	const Rgba8 DevConsole::COLOR_WARNING = Rgba8::YELLOW;
	const Rgba8 DevConsole::INPUT_INSERTION_POINT = Rgba8::WHITE;
	const Rgba8 DevConsole::INPUT_TEXT = Rgba8::WHITE;