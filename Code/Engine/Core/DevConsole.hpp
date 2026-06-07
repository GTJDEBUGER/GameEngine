#pragma once
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Renderer/BitmapFont.hpp"
#include <string>

//-----------------------------------------------------------------------------------------------
class Renderer;
class Camera;
class Timer;
class NamedStrings;

//-----------------------------------------------------------------------------------------------
struct DevConsoleConfig {
	bool m_isEnabled = true;
	Camera* m_camera = nullptr; //Must have a valid camera
	float m_fontAspect = 0.7f;
	int m_lineOnScreen = 50;
	int m_maxCommandHistory = 128;
	bool m_startOpen = false;
	std::string m_fontName = "SquirrelFixedFont";
	float m_fontSize = 16.f;
};

enum class DevConsoleLineType {
	INFO_MESSAGE,
	INFO_DEBUG,
	INFO_WARNING,
	INFO_ERROR,
	INFO_COMMAND,
	INFO_ASSCII_ART
};

struct DevConsoleLine {
public:
	DevConsoleLineType m_infoType;
	std::string        m_text;
	std::string        m_timestamp;
	Rgba8              m_color = Rgba8(255,255,255,255);

public:
	DevConsoleLine(DevConsoleLineType const& type, std::string const& text);
};

//-----------------------------------------------------------------------------------------------
class DevConsole {
public:
	DevConsole(DevConsoleConfig const& config);
	~DevConsole();
	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();

	bool Excute(std::string const& consoleCommandText);
	void AddLine(DevConsoleLineType const& type, std::string const& text);
	void Render(AABB2 const& bounds) const;
	void ToggleOpen();
	bool IsOpen() const;

	static bool DevConsole_HandleKeyPressed(NamedStrings& args);
	static bool DevConsole_HandleCharInput(NamedStrings& args);
	static bool DevConsole_HandlePaste(NamedStrings& args);
	static bool Command_Clear(NamedStrings& args);
	static bool Command_Help(NamedStrings& args);

public:
	static const Rgba8 INFO_ERROR_COLOR;
	static const Rgba8 INFO_WARNING_COLOR;
	static const Rgba8 INFO_DEBUG_COLOR;
	static const Rgba8 INFO_COMMAND_COLOR;

protected:
	DevConsoleConfig               m_config;
	bool                           m_isOpen = false;
	std::vector<DevConsoleLine>    m_lines;

	int                            m_startLineIndex = 0;
	int                            m_endLineIndex = 0;
	std::string                    m_inputText;
	int                            m_insertionPointPosition = 0;
	bool                           m_insertionPointVisible = true;
	Timer*                         m_insertionPointBlinkTimer = nullptr;
	std::vector<std::string>       m_commandHistory;
	int                            m_commandHistoryIndex = 0;
};