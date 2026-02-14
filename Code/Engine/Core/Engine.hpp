#pragma once
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Audio/AudioSystem.hpp"
#include "Engine/Window/Window.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Core/DevConsole.hpp"
#include "Engine/Core/EventSystem.hpp"

class Engine;

extern Engine* g_engine;

//-----------------------------------------------------------------------------------------------
struct EngineConfig {
	EventSystemConfig    m_eventSystemConfig;
	AudioConfig          m_audioConfig;
	InputConfig          m_inputConfig;
	RendererConfig       m_rendererConfig;
	WindowConfig         m_windowConfig;
	DevConsoleConfig     m_devConsoleConfig;
};

//-----------------------------------------------------------------------------------------------
class Engine
{
public:
	Engine(EngineConfig const& config);
	~Engine();
	void BeginFrame();
	void EndFrame();

public:
	EventSystem* m_eventSystem = nullptr;
	Window*      m_window      = nullptr;
	Renderer*    m_renderer    = nullptr;
	InputSystem* m_input       = nullptr;
	DevConsole*  m_devConsole  = nullptr;
	AudioSystem* m_audio       = nullptr;
}; 