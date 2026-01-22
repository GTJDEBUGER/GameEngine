#include "Engine/Core/Engine.hpp"
#include "Engine/Renderer/Camera.hpp"

Engine* g_engine = nullptr;

//-----------------------------------------------------------------------------------------------
Engine::Engine(EngineConfig const& config)
{
	g_engine = this;

	m_eventSystem = new EventSystem(config.m_eventSystemConfig);
	m_window = new Window(config.m_windowConfig);
	m_devConsole = new DevConsole(config.m_devConsoleConfig);
	m_renderer = new Renderer(config.m_rendererConfig);
	m_input = new InputSystem(config.m_inputConfig);
	m_audio = new AudioSystem(config.m_audioConfig);

	m_eventSystem->Startup();
	m_window->Startup();
	m_devConsole->Startup();
	m_renderer->Startup();
	m_input->Startup();
	m_audio->Startup();
}

//-----------------------------------------------------------------------------------------------
Engine::~Engine()
{
	m_audio->Shutdown();
	m_input->Shutdown();
	m_renderer->Shutdown();
	m_devConsole->Shutdown();
	m_window->Shutdown();
	m_eventSystem->Shutdown();

	delete m_audio;
	m_audio = nullptr;

	delete m_input;
	m_input = nullptr;

	delete m_renderer;
	m_renderer = nullptr;

	delete m_devConsole;
	m_devConsole = nullptr;

	delete m_window;
	m_window = nullptr;

	delete m_eventSystem;
	m_eventSystem = nullptr;
}

//-----------------------------------------------------------------------------------------------
void Engine::BeginFrame()
{
	m_eventSystem->BeginFrame();
	m_window->BeginFrame();
	m_devConsole->BeginFrame();
	m_renderer->BeginFrame();
	m_input->BeginFrame();
	m_audio->BeginFrame();
}

//-----------------------------------------------------------------------------------------------
void Engine::EndFrame()
{
	m_eventSystem->EndFrame();
	m_window->EndFrame();
	m_devConsole->EndFrame();
	//m_renderer->EndFrame();
	m_input->EndFrame();
	m_audio->EndFrame();
}