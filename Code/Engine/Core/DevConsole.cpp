#include "Engine/Core/DevConsole.hpp"
#include "Engine/Core/Time.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/EventSystem.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Core/VertexUtils.hpp"

//-----------------------------------------------------------------------------------------------
const Rgba8 DevConsole::INFO_ERROR = Rgba8(255, 0, 0, 255);
const Rgba8 DevConsole::INFO_WARNING = Rgba8(255, 255, 0, 255);
const Rgba8 DevConsole::INFO_DEBUG = Rgba8(0, 255, 0, 255);
const Rgba8 DevConsole::INFO_COMMAND = Rgba8(255, 128, 0, 255);

//-----------------------------------------------------------------------------------------------
DevConsoleLine::DevConsoleLine(DevConsoleLineType const& type, std::string const& text)
	: infoType(type)
	, text(text)
{
	timestamp = GetCurrentTimeStringHMSMS();
	switch (type)
	{
	case DevConsoleLineType::INFO_DEBUG:
		color = DevConsole::INFO_DEBUG;
		break;
	case DevConsoleLineType::INFO_WARNING:
		color = DevConsole::INFO_WARNING;
		break;
	case DevConsoleLineType::INFO_ERROR:
		color = DevConsole::INFO_ERROR;
		break;
	case DevConsoleLineType::INFO_COMMAND:
		color = DevConsole::INFO_COMMAND;
		break;
	default:
		color = DevConsole::INFO_DEBUG;
		break;
	}
}

//-----------------------------------------------------------------------------------------------
DevConsole::DevConsole(DevConsoleConfig const& config)
	:m_config( config )
{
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
	m_curFrameNumber = static_cast<int>(static_cast<float>(GetCurrentTimeSeconds()) / m_secondsPerFrame) % m_totalFrames;
}

//-----------------------------------------------------------------------------------------------
void DevConsole::EndFrame()
{
}

//-----------------------------------------------------------------------------------------------
void DevConsole::AddLine(DevConsoleLineType const& type, std::string const& text)
{
	m_lines.push_back(DevConsoleLine(type, text));
	m_endLineIndex = static_cast<int>(m_lines.size()) - 1;
	if (m_endLineIndex - m_startLineIndex + 1 > m_maxRenderLines) {
		m_startLineIndex++;
	}
}

//-----------------------------------------------------------------------------------------------
void DevConsole::Render(AABB2 const& bounds, BitmapFont& font) const
{
	switch (m_mode)
	{
	case DevConsoleMode::HIDDEN:
		break;
	case DevConsoleMode::OPEN_FULL:
		Render_OpenFull(bounds, font);
		break;
	case DevConsoleMode::OPEN_FULL_INPUT:
		Render_OpenFullInput(bounds, font);
		break;
	default:
		break;
	}
}

//-----------------------------------------------------------------------------------------------
void DevConsole::Excute(std::string const& consoleCommandText) {
	Strings splitedCommand = SplitStringOnDelimiter(consoleCommandText, ' ');
	if (splitedCommand.empty()) {
		AddLine(DevConsoleLineType::INFO_ERROR, Stringf("Invalid command! -> \"%s\"", consoleCommandText.data()));
		return;
	}

	if (splitedCommand[0] == "help") {
		AddLine(DevConsoleLineType::INFO_COMMAND, "Available commands:");
		AddLine(DevConsoleLineType::INFO_COMMAND, "\thelp:\tShow this help message");
		for(auto iter : g_engine->m_eventSystem->GetAllEventSubscriptions()) {
			AddLine(DevConsoleLineType::INFO_COMMAND, Stringf("\t%s:\tFire event with this name", iter.first.data()));
		}
	}
	else
	{
		bool eventFound = false;
		for (auto iter : g_engine->m_eventSystem->GetAllEventSubscriptions()) {
			if (splitedCommand[0] == iter.first) {
				eventFound = true;
				if (splitedCommand.size() == 1) {
					AddLine(DevConsoleLineType::INFO_COMMAND, Stringf("Fire event -> \"%s\"", splitedCommand[0].data()));
					g_engine->m_eventSystem->FireEvent(splitedCommand[0]);
				}
				else {
					AddLine(DevConsoleLineType::INFO_COMMAND, Stringf("Fire event -> \"%s\" with parameter...", splitedCommand[0].data()));
					EventArgs args;
					Strings parameterPair;
					bool invalidParameterFound = false;
					for (int i = 1; i < splitedCommand.size(); i++) {
						parameterPair = SplitStringOnDelimiter(splitedCommand[i], '=');
						if (parameterPair.size() != 2) {
							AddLine(DevConsoleLineType::INFO_ERROR, Stringf("Invalid parameter format! -> \"%s\"", splitedCommand[i].data()));
							invalidParameterFound = true;
							continue;
						}
						args.SetValue(parameterPair[0].data(), parameterPair[1].data());
						AddLine(DevConsoleLineType::INFO_COMMAND, Stringf("\t%s -> %s", parameterPair[0].data(), parameterPair[1].data()));
					}
					if (invalidParameterFound) {
						AddLine(DevConsoleLineType::INFO_ERROR, Stringf("Event \"%s\" not fired due to invalid parameter format!", splitedCommand[0].data()));
						return;
					}
					g_engine->m_eventSystem->FireEvent(splitedCommand[0], args);
				}
				break;
			}
		}
		if (!eventFound) {
			AddLine(DevConsoleLineType::INFO_ERROR, Stringf("Invalid command! -> \"%s\"", m_inputBuffer.data()));
		}
	}
}

//-----------------------------------------------------------------------------------------------
void DevConsole::InputToBuffer(char const& inputChar)
{
	m_inputBuffer += inputChar;
}

//-----------------------------------------------------------------------------------------------
void DevConsole::RemoveFromInputBuffer()
{
	if (m_inputBuffer.size() > 0) {
		m_inputBuffer.pop_back();
	}
}

//-----------------------------------------------------------------------------------------------
void DevConsole::ExcuteInputBuffer()
{
	Excute(m_inputBuffer);
	m_inputBuffer = "";
}

//-----------------------------------------------------------------------------------------------
void DevConsole::ResetInputBuffer()
{
	m_inputBuffer = "";
}

//-----------------------------------------------------------------------------------------------
DevConsoleMode DevConsole::GetMode() const
{
	return m_mode;
}

//-----------------------------------------------------------------------------------------------
void DevConsole::SetMode(DevConsoleMode mode)
{
	m_mode = mode;
}

//-----------------------------------------------------------------------------------------------
void DevConsole::ToggleMode(DevConsoleMode mode)
{
	if (m_mode == mode) {
		m_mode = DevConsoleMode::HIDDEN;
	}
	else {
		m_mode = mode;
	}
}

//-----------------------------------------------------------------------------------------------
void DevConsole::Render_OpenFull(AABB2 const& bounds, BitmapFont& font, float fontAspect) const
{
	std::vector<Vertex> backgroundVerts;
	AddVertexsForAABB2D(backgroundVerts, bounds, Rgba8(0, 0, 0, 128));
	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray(static_cast<int>(backgroundVerts.size()), backgroundVerts.data());

	std::vector<Vertex> debugInfoVerts;
	std::string consoleLineText;

	m_curFrameNumber == 0 ? consoleLineText = "_" : consoleLineText = "";
	font.AddVertsForTextBox2D(
		debugInfoVerts,
		consoleLineText,
		AABB2(bounds.m_mins + Vec2(0, 0),
			bounds.m_mins + Vec2(bounds.GetDimensions().x, 24.f)
		),
		24.f,
		Rgba8(100,100,100,255),
		fontAspect,
		Vec2(0.f, 0.5f),
		TextBoxMode::SHRINK_TO_FIT
	);

	if (m_lines.size() == 0) {
		g_engine->m_renderer->BindTexture(&font.GetTexture());
		g_engine->m_renderer->DrawVertexArray(static_cast<int>(debugInfoVerts.size()), debugInfoVerts.data());
		return;
	}

	int curDrawLine = 0;
	for (int lineIndex = m_endLineIndex; lineIndex >= m_startLineIndex; lineIndex--) {
		std::string inforType = "DEBUG";
		switch (m_lines[lineIndex].infoType)
		{
		case DevConsoleLineType::INFO_DEBUG:
			inforType = "DEBUG";
			break;
		case DevConsoleLineType::INFO_WARNING:
			inforType = "WARNING";
			break;
		case DevConsoleLineType::INFO_ERROR:
			inforType = "ERROR";
			break;
		case DevConsoleLineType::INFO_COMMAND:
			inforType = "COMMAND";
			break;
		default:
			break;
		}
		consoleLineText = Stringf("[%s][%s] %s\n", inforType.data(), m_lines[lineIndex].timestamp.data(), m_lines[lineIndex].text.data());
		font.AddVertsForTextBox2D(
			debugInfoVerts,
			consoleLineText,
			AABB2(bounds.m_mins + Vec2(0, (curDrawLine+1) * 24.f),
				bounds.m_mins + Vec2(bounds.GetDimensions().x, (curDrawLine + 2) * 24.f)
			),
			24.f,
			m_lines[lineIndex].color,
			fontAspect,
			Vec2(0.f, 0.5f),
			TextBoxMode::SHRINK_TO_FIT
		);
		curDrawLine++;
	}
	g_engine->m_renderer->BindTexture(&font.GetTexture());
	g_engine->m_renderer->DrawVertexArray(static_cast<int>(debugInfoVerts.size()), debugInfoVerts.data());
}

//-----------------------------------------------------------------------------------------------
void DevConsole::Render_OpenFullInput(AABB2 const& bounds, BitmapFont& font, float fontAspect) const
{
	std::vector<Vertex> backgroundVerts;
	AddVertexsForAABB2D(backgroundVerts, bounds, Rgba8(0, 0, 0, 128));
	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray(static_cast<int>(backgroundVerts.size()), backgroundVerts.data());

	std::vector<Vertex> debugInfoVerts;
	std::string consoleLineText;
	consoleLineText = m_inputBuffer;
	m_curFrameNumber == 0 ? consoleLineText += "_" : consoleLineText += "";
	font.AddVertsForTextBox2D(
		debugInfoVerts,
		consoleLineText,
		AABB2(bounds.m_mins + Vec2(0, 0),
			bounds.m_mins + Vec2(bounds.GetDimensions().x, 24.f)
		),
		24.f,
		Rgba8(255, 255, 255, 255),
		fontAspect,
		Vec2(0.f, 0.5f),
		TextBoxMode::SHRINK_TO_FIT
	);

	if (m_lines.size() == 0) {
		g_engine->m_renderer->BindTexture(&font.GetTexture());
		g_engine->m_renderer->DrawVertexArray(static_cast<int>(debugInfoVerts.size()), debugInfoVerts.data());
		return;
	}

	int curDrawLine = 0;
	for (int lineIndex = m_endLineIndex; lineIndex >= m_startLineIndex; lineIndex--) {
		std::string inforType = "DEBUG";
		switch (m_lines[lineIndex].infoType)
		{
		case DevConsoleLineType::INFO_DEBUG:
			inforType = "DEBUG";
			break;
		case DevConsoleLineType::INFO_WARNING:
			inforType = "WARNING";
			break;
		case DevConsoleLineType::INFO_ERROR:
			inforType = "ERROR";
			break;
		case DevConsoleLineType::INFO_COMMAND:
			inforType = "COMMAND";
			break;
		default:
			break;
		}
		consoleLineText = Stringf("[%s][%s] %s\n", inforType.data(), m_lines[lineIndex].timestamp.data(), m_lines[lineIndex].text.data());
		font.AddVertsForTextBox2D(
			debugInfoVerts,
			consoleLineText,
			AABB2(bounds.m_mins + Vec2(0, (curDrawLine + 1) * 24.f),
				bounds.m_mins + Vec2(bounds.GetDimensions().x, (curDrawLine + 2) * 24.f)
			),
			24.f,
			m_lines[lineIndex].color,
			fontAspect,
			Vec2(0.f, 0.5f),
			TextBoxMode::SHRINK_TO_FIT
		);
		curDrawLine++;
	}
	g_engine->m_renderer->BindTexture(&font.GetTexture());
	g_engine->m_renderer->DrawVertexArray(static_cast<int>(debugInfoVerts.size()), debugInfoVerts.data());
}