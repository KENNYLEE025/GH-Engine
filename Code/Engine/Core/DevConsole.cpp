#include "Engine/Core/DevConsole.hpp"

#include "Engine/Core/Engine.hpp"
#include "Engine/Core/VertexUtils.hpp"

//-----------------------------------------------------------------------------------------------
DevConsole::DevConsole(DevConsoleConfig	const& config, DevConsoleMode mode)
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
	BitmapFont& font = *g_engine->m_renderer->CreateOrGetBitmapFont("Data/Fonts/SquirrelFixedFont");
	Render_OpenFull(bounds, font, 1.f);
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
	m_isOpen = !m_isOpen;
}

//-----------------------------------------------------------------------------------------------
bool DevConsole::IsOpen()
{
	return m_isOpen;
}

//-----------------------------------------------------------------------------------------------
bool DevConsole::Event_CharInput(EventArgs& args)
{
	return false;
}

//-----------------------------------------------------------------------------------------------
bool DevConsole::Command_Clear(EventArgs& args)
{
	return false;
}

//-----------------------------------------------------------------------------------------------
bool DevConsole::Command_Help(EventArgs& args)
{
	std::vector<std::string> commandList = g_engine->m_events->GetRegisteredEvents();
	g_engine->m_console->AddLine("Available commands:", g_engine->m_console->COLOR_INFO_MAJOR);
	return false;
}

//-----------------------------------------------------------------------------------------------
void DevConsole::Render_OpenFull(AABB2 const& bounds, BitmapFont& font, float fontAspect) const
{
	if (m_mode != OPEN_FULL)
	{
		return;
	}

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