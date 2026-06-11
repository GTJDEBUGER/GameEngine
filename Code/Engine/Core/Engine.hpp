#pragma once
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Audio/AudioSystem.hpp"
#include "Engine/Window/Window.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Core/DevConsole.hpp"
#include "Engine/Core/EventSystem.hpp"
#include "Engine/Physics/PhysicsSystem.hpp"

class Engine;

extern Engine* g_engine;

//-----------------------------------------------------------------------------------------------
struct EngineConfig {
	EventSystemConfig    m_eventSystemConfig;
	WindowConfig         m_windowConfig;
	PhysicsConfig        m_physicsConfig;
	RendererConfig       m_rendererConfig;
	DevConsoleConfig     m_devConsoleConfig;
	InputConfig          m_inputConfig;
	AudioConfig          m_audioConfig;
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
	EventSystem*   m_eventSystem = nullptr;
	Window*        m_window      = nullptr;
	PhysicsSystem* m_physics     = nullptr;
	Renderer*      m_renderer    = nullptr;
	DevConsole*    m_devConsole  = nullptr;
	InputSystem*   m_input       = nullptr;
	AudioSystem*   m_audio       = nullptr;
}; 