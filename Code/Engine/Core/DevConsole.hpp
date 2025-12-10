#pragma once
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Renderer/BitmapFont.hpp"
#include <string>

//-----------------------------------------------------------------------------------------------
struct DevConsoleConfig {
	bool m_isEnabled = true;
};

enum class DevConsoleLineType {
	INFO_DEBUG,
	INFO_WARNING,
	INFO_ERROR,
	INFO_COMMAND
};

struct DevConsoleLine {
public:
	DevConsoleLineType infoType;
	std::string        text;
	std::string        timestamp;
	Rgba8              color = Rgba8(255,255,255,255);

public:
	DevConsoleLine(DevConsoleLineType const& type, std::string const& text);
};

enum class DevConsoleMode {
	HIDDEN,
	OPEN_FULL,
	OPEN_FULL_INPUT,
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

	void AddLine(DevConsoleLineType const& type, std::string const& text);
	void Render(AABB2 const& bounds, BitmapFont& font) const;
	void Excute(std::string const& consoleCommandText);
	void ResetInputBuffer();
	void InputToBuffer(char const& inputChar);
	void RemoveFromInputBuffer();
	void ExcuteInputBuffer();
	DevConsoleMode GetMode() const;
	void SetMode(DevConsoleMode mode);
	void ToggleMode(DevConsoleMode mode);

	static const Rgba8 INFO_ERROR;
	static const Rgba8 INFO_WARNING;
	static const Rgba8 INFO_DEBUG;
	static const Rgba8 INFO_COMMAND;
	
protected:
	void Render_OpenFull(AABB2 const& bounds, BitmapFont& font, float fontAspect = 1.f) const;
	void Render_OpenFullInput(AABB2 const& bounds, BitmapFont& font, float fontAspect = 1.f) const;

protected:
	DevConsoleConfig               m_config;
	DevConsoleMode                 m_mode = DevConsoleMode::HIDDEN;
	std::vector<DevConsoleLine>    m_lines;
	int                            m_curFrameNumber = 0;
	int                            m_totalFrames = 2;
	float                          m_secondsPerFrame = 0.5f;

	int                            m_startLineIndex = 0;
	int                            m_endLineIndex = 0;
	int                            m_maxRenderLines = 33;
	std::string                    m_inputBuffer;
};