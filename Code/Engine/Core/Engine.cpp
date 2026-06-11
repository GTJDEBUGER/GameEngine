#include "Engine/Core/Engine.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Core/Clock.hpp"

Engine* g_engine = nullptr;

//-----------------------------------------------------------------------------------------------
Engine::Engine(EngineConfig const& config)
{
	g_engine = this;

	if(config.m_eventSystemConfig.m_isEnabled) m_eventSystem = new EventSystem(config.m_eventSystemConfig);
	if(config.m_windowConfig.m_isEnabled) m_window = new Window(config.m_windowConfig);
	if(config.m_physicsConfig.m_isEnabled) m_physics = new PhysicsSystem(config.m_physicsConfig);
	if(config.m_rendererConfig.m_isEnabled) m_renderer = new Renderer(config.m_rendererConfig);
	if(config.m_devConsoleConfig.m_isEnabled) m_devConsole = new DevConsole(config.m_devConsoleConfig);
	if(config.m_inputConfig.m_isEnabled) m_input = new InputSystem(config.m_inputConfig);
	if(config.m_audioConfig.m_isEnabled) m_audio = new AudioSystem(config.m_audioConfig);

	if(config.m_eventSystemConfig.m_isEnabled) m_eventSystem->Startup();
	if(config.m_windowConfig.m_isEnabled) m_window->Startup();
	if(config.m_physicsConfig.m_isEnabled) m_physics->Startup();
	if(config.m_rendererConfig.m_isEnabled) m_renderer->Startup();
	if(config.m_devConsoleConfig.m_isEnabled) m_devConsole->Startup();
	if(config.m_inputConfig.m_isEnabled) m_input->Startup();
	if(config.m_audioConfig.m_isEnabled) m_audio->Startup();
}

//-----------------------------------------------------------------------------------------------
Engine::~Engine()
{
	if(m_audio) m_audio->Shutdown();
	if(m_devConsole) m_devConsole->Shutdown();
	if(m_input) m_input->Shutdown();
	if(m_renderer) m_renderer->Shutdown();
	if(m_physics)m_physics->Shutdown();
	if(m_window) m_window->Shutdown();
	if(m_eventSystem) m_eventSystem->Shutdown();

	delete m_audio;
	m_audio = nullptr;

	delete m_devConsole;
	m_devConsole = nullptr;

	delete m_input;
	m_input = nullptr;

	delete m_renderer;
	m_renderer = nullptr;

	delete m_physics;
	m_physics = nullptr;

	delete m_window;
	m_window = nullptr;

	delete m_eventSystem;
	m_eventSystem = nullptr;
}

//-----------------------------------------------------------------------------------------------
void Engine::BeginFrame()
{
	if(m_eventSystem) m_eventSystem->BeginFrame();
	if(m_window) m_window->BeginFrame();
	if(m_physics) m_physics->BeginFrame();
	if(m_renderer) m_renderer->BeginFrame();
	if(m_input) m_input->BeginFrame();
	if(m_devConsole) m_devConsole->BeginFrame();
	if(m_audio) m_audio->BeginFrame();
}

//-----------------------------------------------------------------------------------------------
void Engine::EndFrame()
{
	if(m_eventSystem) m_eventSystem->EndFrame();
	if(m_window) m_window->EndFrame();
	if(m_physics) m_physics->EndFrame();
	if(m_renderer) m_renderer->EndFrame();
	if(m_input) m_input->EndFrame();
	if(m_devConsole) m_devConsole->EndFrame();
	if(m_audio) m_audio->EndFrame();
}