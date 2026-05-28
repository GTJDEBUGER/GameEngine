#include "Engine/Core/DevConsole.hpp"
#include "Engine/Core/Time.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/EventSystem.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Core/NamedStrings.hpp"
#include "Engine/Core/Timer.hpp"
#include "Engine/Window/Window.hpp"

//-----------------------------------------------------------------------------------------------
const Rgba8 DevConsole::INFO_ERROR_COLOR = Rgba8(255, 0, 0, 255);
const Rgba8 DevConsole::INFO_WARNING_COLOR = Rgba8(255, 255, 0, 255);
const Rgba8 DevConsole::INFO_DEBUG_COLOR = Rgba8(0, 255, 0, 255);
const Rgba8 DevConsole::INFO_COMMAND_COLOR = Rgba8(255, 128, 0, 255);

//-----------------------------------------------------------------------------------------------
DevConsoleLine::DevConsoleLine(DevConsoleLineType const& type, std::string const& text)
	: m_infoType(type)
	, m_text(text)
{
	m_timestamp = GetCurrentTimeStringHMSMS();
	switch (type)
	{
	case DevConsoleLineType::INFO_MESSAGE:
		m_color = Rgba8(255, 255, 255, 255);
		break;
	case DevConsoleLineType::INFO_DEBUG:
		m_color = DevConsole::INFO_DEBUG_COLOR;
		break;
	case DevConsoleLineType::INFO_WARNING:
		m_color = DevConsole::INFO_WARNING_COLOR;
		break;
	case DevConsoleLineType::INFO_ERROR:
		m_color = DevConsole::INFO_ERROR_COLOR;
		break;
	case DevConsoleLineType::INFO_COMMAND:
		m_color = DevConsole::INFO_COMMAND_COLOR;
		break;
	default:
		m_color = DevConsole::INFO_DEBUG_COLOR;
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
	SubscribeEventCallbackFunction("KeyPressed", &DevConsole_HandleKeyPressed);
	SubscribeEventCallbackFunction("CharInput", &DevConsole_HandleCharInput);
	SubscribeEventCallbackFunction("ClipboardPaste", &DevConsole_HandlePaste);
	SubscribeEventCallbackFunction("clear", &Command_Clear, "Clear Dev-console lines on screen.", true);
	SubscribeEventCallbackFunction("help", &Command_Help, "Show all registered command", true);

	AddLine(DevConsoleLineType::INFO_MESSAGE, "Dev Console Initialize...");

	if (m_config.m_startOpen) {
		m_isOpen = true;
	}

	m_insertionPointBlinkTimer = new Timer(0.5f);
}

//-----------------------------------------------------------------------------------------------
void DevConsole::Shutdown()
{
}

//-----------------------------------------------------------------------------------------------
void DevConsole::BeginFrame()
{
	if (m_insertionPointBlinkTimer->DecrementPeriodIfElapsed()) {
		m_insertionPointVisible = !m_insertionPointVisible;
	}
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
	if (m_endLineIndex - m_startLineIndex + 1 > m_config.m_lineOnScreen) {
		m_startLineIndex++;
	}
}

//-----------------------------------------------------------------------------------------------
void DevConsole::Render(AABB2 const& bounds) const
{
	if (!IsOpen()) {
		return;
	}

	g_engine->m_renderer->BeginCamera(*m_config.m_camera, true);

	std::string fontpath = "Data/Fonts/" + m_config.m_fontName + ".png";
	BitmapFont* font = g_engine->m_renderer->CreateOrGetBitmapFontFromFile(fontpath.data());

	//Draw background
	std::vector<Vertex> backgroundVerts;
	AddVertexsForAABB2D(backgroundVerts, bounds, Rgba8(0, 0, 0, 128));
	AddVertexsForAABB2D(backgroundVerts, AABB2(Vec2(0,0), Vec2(bounds.m_maxs.x, 24.f)), Rgba8(0, 0, 0, 128));

	g_engine->m_renderer->SetBlendMode(BlendMode::ALPHA);
	g_engine->m_renderer->BindTexture(nullptr);
	g_engine->m_renderer->DrawVertexArray(static_cast<int>(backgroundVerts.size()), backgroundVerts.data());

	std::vector<Vertex> debugInfoVerts;

	//Draw input text
	font->AddVertsForTextBox2D(
		debugInfoVerts,
		m_inputText,
		AABB2(bounds.m_mins + Vec2(0, 0),
			bounds.m_mins + Vec2(bounds.GetDimensions().x, 24.f)
		),
		24.f,
		Rgba8(255, 255, 255, 255),
		m_config.m_fontAspect,
		Vec2(0.f, 0.5f),
		TextBoxMode::SHRINK_TO_FIT
	);

	//Draw insertion point
	std::string insertionText;

	if (m_insertionPointPosition == 0 && m_insertionPointVisible) {
		insertionText.push_back('|');
	}
	for (int i = 0; i < (int)m_inputText.size(); i++) {
		insertionText.push_back(' ');
		if(i == m_insertionPointPosition - 1 && m_insertionPointVisible) {
			insertionText.push_back('|');
		}
	}

	font->AddVertsForTextBox2D(
		debugInfoVerts,
		insertionText,
		AABB2(bounds.m_mins + Vec2(-8.f, 0.f),
			bounds.m_mins + Vec2(bounds.GetDimensions().x-8.f, 24.f)
		),
		24.f,
		Rgba8(200, 200, 200, 200),
		m_config.m_fontAspect,
		Vec2(0.f, 0.f),
		TextBoxMode::SHRINK_TO_FIT
	);

	//Draw existing lines
	if (m_lines.size() == 0) {
		g_engine->m_renderer->BindTexture(&font->GetTexture());
		g_engine->m_renderer->DrawVertexArray(static_cast<int>(debugInfoVerts.size()), debugInfoVerts.data());
		return;
	}

	int curDrawLine = 0;
	for (int lineIndex = m_endLineIndex; lineIndex >= m_startLineIndex; lineIndex--) {
		std::string inforType = "UNKNOWN";
		switch (m_lines[lineIndex].m_infoType)
		{
		case DevConsoleLineType::INFO_MESSAGE:
			inforType = "MESSAGE";
			break;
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
		insertionText = Stringf("[%s][%s] %s\n", inforType.data(), m_lines[lineIndex].m_timestamp.data(), m_lines[lineIndex].m_text.data());
		font->AddVertsForTextBox2D(
			debugInfoVerts,
			insertionText,
			AABB2(bounds.m_mins + Vec2(0, (curDrawLine + 1) * 24.f),
				bounds.m_mins + Vec2(bounds.GetDimensions().x, (curDrawLine + 2) * 24.f)
			),
			24.f,
			m_lines[lineIndex].m_color,
			m_config.m_fontAspect,
			Vec2(0.f, 0.5f),
			TextBoxMode::SHRINK_TO_FIT
		);
		curDrawLine++;
	}
	g_engine->m_renderer->BindTexture(&font->GetTexture());
	g_engine->m_renderer->DrawVertexArray(static_cast<int>(debugInfoVerts.size()), debugInfoVerts.data());

	g_engine->m_renderer->EndCamera(*m_config.m_camera);
}

//-----------------------------------------------------------------------------------------------
bool DevConsole::Excute(std::string const& consoleCommandText) {
	g_engine->m_devConsole->AddLine(DevConsoleLineType::INFO_COMMAND, consoleCommandText);
	Strings splitedCommand = SplitStringOnDelimiter(consoleCommandText, ' ');
	if (splitedCommand.empty()) {
		AddLine(DevConsoleLineType::INFO_ERROR, Stringf("Send empty command! -> \"%s\"", consoleCommandText.data()));
		return false;
	}

	bool eventFound = false;
	for (auto iter : g_engine->m_eventSystem->GetAllEventSubscriptions()) {
		if (splitedCommand[0] == iter.first && g_engine->m_eventSystem->IsEventRegistedAsCommand(iter.first)) {
			eventFound = true;
			if (splitedCommand.size() == 1) {
				AddLine(DevConsoleLineType::INFO_MESSAGE, Stringf("Call command -> \"%s\"", splitedCommand[0].data()));
				g_engine->m_eventSystem->FireEvent(splitedCommand[0]);
			}
			else {
				AddLine(DevConsoleLineType::INFO_MESSAGE, Stringf("Call command -> \"%s\" with parameter...", splitedCommand[0].data()));
				EventArgs args;
				Strings parameterPair;
				bool invalidParameterFound = false;
				for (int i = 1; i < (int)splitedCommand.size(); i++) {
					parameterPair = SplitStringOnDelimiter(splitedCommand[i], '=');
					if (parameterPair.size() != 2) {
						AddLine(DevConsoleLineType::INFO_ERROR, Stringf("Invalid parameter format! -> \"%s\"", splitedCommand[i].data()));
						invalidParameterFound = true;
						continue;
					}
					args.SetValue(parameterPair[0].data(), parameterPair[1].data());
					AddLine(DevConsoleLineType::INFO_MESSAGE, Stringf("\t%s -> %s", parameterPair[0].data(), parameterPair[1].data()));
				}
				if (invalidParameterFound) {
					AddLine(DevConsoleLineType::INFO_ERROR, Stringf("Command \"%s\" failed due to invalid parameter format!", splitedCommand[0].data()));
					return false;
				}
				g_engine->m_eventSystem->FireEvent(splitedCommand[0], args);
			}
			break;
		}
	}
	if (!eventFound) {
		AddLine(DevConsoleLineType::INFO_ERROR, Stringf("Invalid command! -> \"%s\"", splitedCommand[0].data()));
		return false;
	}
	return true;
}

//-----------------------------------------------------------------------------------------------
void DevConsole::ToggleOpen()
{
	m_isOpen = !m_isOpen;
}

//-----------------------------------------------------------------------------------------------
bool DevConsole::IsOpen() const
{
	return m_isOpen;
}

//-----------------------------------------------------------------------------------------------
bool DevConsole::DevConsole_HandleKeyPressed([[maybe_unused]] NamedStrings& args)
{
	if (!g_engine->m_devConsole->IsOpen()) {
		return false;
	}

	unsigned char keyCode = static_cast<unsigned char>(args.GetValue("KeyCode", 0));
	if (keyCode == KEYCODE_ENTER) {
		if (!g_engine->m_devConsole->m_inputText.empty()) {
			if (g_engine->m_devConsole->Excute(g_engine->m_devConsole->m_inputText)) {
				g_engine->m_devConsole->m_commandHistory.push_back(g_engine->m_devConsole->m_inputText);
				if ((int)g_engine->m_devConsole->m_commandHistory.size() > g_engine->m_devConsole->m_config.m_maxCommandHistory) {
					g_engine->m_devConsole->m_commandHistory.erase(g_engine->m_devConsole->m_commandHistory.begin());
				}
				g_engine->m_devConsole->m_commandHistoryIndex = static_cast<int>(g_engine->m_devConsole->m_commandHistory.size());
			}
			g_engine->m_devConsole->m_inputText = "";
		}
		else {
			g_engine->m_devConsole->AddLine(DevConsoleLineType::INFO_ERROR, "Send empty command!");
		}

		g_engine->m_devConsole->m_commandHistoryIndex = static_cast<int>(g_engine->m_devConsole->m_commandHistory.size());
		g_engine->m_devConsole->m_insertionPointPosition = 0;
		g_engine->m_devConsole->m_insertionPointVisible = true;
	}
	else if (keyCode == KEYCODE_BACKSPACEE) {
		if ((int)g_engine->m_devConsole->m_inputText.size() >= g_engine->m_devConsole->m_insertionPointPosition && 
			g_engine->m_devConsole->m_insertionPointPosition > 0) {
			g_engine->m_devConsole->m_inputText.erase(g_engine->m_devConsole->m_inputText.begin() + g_engine->m_devConsole->m_insertionPointPosition -1);
			g_engine->m_devConsole->m_insertionPointPosition = std::max(0, g_engine->m_devConsole->m_insertionPointPosition - 1);
			g_engine->m_devConsole->m_insertionPointVisible = true;
		}
	}
	else if (keyCode == KEYCODE_DELETE) {
		if ((int)g_engine->m_devConsole->m_inputText.size() > g_engine->m_devConsole->m_insertionPointPosition &&
			g_engine->m_devConsole->m_insertionPointPosition >= 0) {
			g_engine->m_devConsole->m_inputText.erase(g_engine->m_devConsole->m_inputText.begin() + g_engine->m_devConsole->m_insertionPointPosition);
			g_engine->m_devConsole->m_insertionPointVisible = true;
		}
	}
	else if (keyCode == KEYCODE_LEFTARROW) {
		g_engine->m_devConsole->m_insertionPointPosition = std::max(0, g_engine->m_devConsole->m_insertionPointPosition - 1);
		g_engine->m_devConsole->m_insertionPointVisible = true;
	}
	else if (keyCode == KEYCODE_RIGHTARROW) {
		g_engine->m_devConsole->m_insertionPointPosition = std::min(static_cast<int>(g_engine->m_devConsole->m_inputText.size()), g_engine->m_devConsole->m_insertionPointPosition + 1);
		g_engine->m_devConsole->m_insertionPointVisible = true;
	}
	else if(keyCode == KEYCODE_HOME) {
		g_engine->m_devConsole->m_insertionPointPosition = 0;
		g_engine->m_devConsole->m_insertionPointVisible = true;
	}
	else if (keyCode == KEYCODE_END) {
		g_engine->m_devConsole->m_insertionPointPosition = static_cast<int>(g_engine->m_devConsole->m_inputText.size());
		g_engine->m_devConsole->m_insertionPointVisible = true;
	}
	else if (keyCode == KEYCODE_UPARROW) {
		if (!g_engine->m_devConsole->m_commandHistory.empty() && 
			g_engine->m_devConsole->m_commandHistoryIndex > 0 &&
			g_engine->m_devConsole->m_commandHistoryIndex <= (int)g_engine->m_devConsole->m_commandHistory.size()) {
			g_engine->m_devConsole->m_commandHistoryIndex--;
			g_engine->m_devConsole->m_inputText = g_engine->m_devConsole->m_commandHistory[g_engine->m_devConsole->m_commandHistoryIndex];
			g_engine->m_devConsole->m_insertionPointPosition = static_cast<int>(g_engine->m_devConsole->m_inputText.size());
			g_engine->m_devConsole->m_insertionPointVisible = true;
		}
	}
	else if (keyCode == KEYCODE_DOWNARROW) {
		if (!g_engine->m_devConsole->m_commandHistory.empty() &&
			g_engine->m_devConsole->m_commandHistoryIndex >= 0 &&
			g_engine->m_devConsole->m_commandHistoryIndex < (int)g_engine->m_devConsole->m_commandHistory.size() - 1) {
			g_engine->m_devConsole->m_commandHistoryIndex++;
			g_engine->m_devConsole->m_inputText = g_engine->m_devConsole->m_commandHistory[g_engine->m_devConsole->m_commandHistoryIndex];
			g_engine->m_devConsole->m_insertionPointPosition = static_cast<int>(g_engine->m_devConsole->m_inputText.size());
			g_engine->m_devConsole->m_insertionPointVisible = true;
		}
	}
	else if (keyCode == KEYCODE_TILDE) {
		g_engine->m_devConsole->ToggleOpen();
	}
	else if (keyCode == KEYCODE_ESC) {
		if (!g_engine->m_devConsole->m_inputText.empty()) {
			g_engine->m_devConsole->m_commandHistoryIndex = static_cast<int>(g_engine->m_devConsole->m_commandHistory.size());
			g_engine->m_devConsole->m_inputText = "";
			g_engine->m_devConsole->m_insertionPointPosition = 0;
			g_engine->m_devConsole->m_insertionPointVisible = true;
		}
		else {
			g_engine->m_devConsole->ToggleOpen();
		}
	}

	return true;
}

//-----------------------------------------------------------------------------------------------
bool DevConsole::DevConsole_HandleCharInput([[maybe_unused]] NamedStrings& args)
{
	if (!g_engine->m_devConsole->IsOpen()) {
		return false;
	}

	unsigned char charCode = static_cast<unsigned char>(args.GetValue("CharCode", 0));
	if (charCode >= 32 && charCode <= 126) {
		for(int i=0; i <= g_engine->m_devConsole->m_insertionPointPosition; i++) {
			if (i == g_engine->m_devConsole->m_insertionPointPosition) {
				g_engine->m_devConsole->m_inputText.insert(g_engine->m_devConsole->m_inputText.begin() + i, charCode);
				break;
			}
		}
		g_engine->m_devConsole->m_insertionPointPosition++;
		g_engine->m_devConsole->m_insertionPointVisible = true;
	}
	return true;
}

//-----------------------------------------------------------------------------------------------
bool DevConsole::DevConsole_HandlePaste([[maybe_unused]] NamedStrings& args)
{
	if (!g_engine->m_devConsole->IsOpen()) {
		return false;
	}

	std::string clipboardText = g_engine->m_window->GetClipboardText();
	for (char charCode : clipboardText) {
		if (charCode >= 32 && charCode <= 126) {
			for (int i = 0; i <= g_engine->m_devConsole->m_insertionPointPosition; i++) {
				if (i == g_engine->m_devConsole->m_insertionPointPosition) {
					g_engine->m_devConsole->m_inputText.insert(g_engine->m_devConsole->m_inputText.begin() + i, charCode);
					break;
				}
			}
			g_engine->m_devConsole->m_insertionPointPosition++;
			g_engine->m_devConsole->m_insertionPointVisible = true;
		}
	}
	return true;
}

//-----------------------------------------------------------------------------------------------
bool DevConsole::Command_Clear([[maybe_unused]] NamedStrings& args)
{
	if (!g_engine->m_devConsole->IsOpen()) {
		return false;
	}

	g_engine->m_devConsole->m_lines.clear();
	g_engine->m_devConsole->m_startLineIndex = 0;
	g_engine->m_devConsole->m_endLineIndex = 0;
	return false;
}

//-----------------------------------------------------------------------------------------------
bool DevConsole::Command_Help([[maybe_unused]] NamedStrings& args)
{
	auto& eventSystem = *g_engine->m_eventSystem;
	auto& devConsole = *g_engine->m_devConsole;
	const auto& allSubscriptions = eventSystem.GetAllEventSubscriptions();

	size_t maxCommandLength = 0;
	for (const auto& [eventName, subscribers] : allSubscriptions) {
		if (eventSystem.IsEventRegistedAsCommand(eventName)) {
			maxCommandLength = std::max(maxCommandLength, eventName.length());
		}
	}

	devConsole.AddLine(DevConsoleLineType::INFO_MESSAGE, "Available commands:");

	for (const auto& [eventName, subscribers] : allSubscriptions) {
		if (!eventSystem.IsEventRegistedAsCommand(eventName)) {
			continue;
		}
		std::string formattedLine = "-" + eventName + "-";
		for (size_t i = eventName.length(); i < maxCommandLength; i++) {
			formattedLine+=" ";
		}
		formattedLine += "\t" + eventSystem.GetEventDescribe(eventName);

		devConsole.AddLine(DevConsoleLineType::INFO_MESSAGE, formattedLine);
	}

	return true;
}