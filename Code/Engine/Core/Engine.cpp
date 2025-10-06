#include "Engine/Core/Engine.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Audio/AudioSystem.hpp"

Engine* g_engine = nullptr;

//-----------------------------------------------------------------------------------------------
Engine::Engine()
{
	m_renderer = new Renderer();
	m_input = new InputSystem();
	m_audio = new AudioSystem();

	m_renderer->Startup();
	m_input->Startup();
	m_audio->Startup();
}

//-----------------------------------------------------------------------------------------------
Engine::~Engine()
{
	m_audio->Shutdown();
	delete m_audio;
	m_audio = nullptr;

	m_input->Shutdown();
	delete m_input;
	m_input = nullptr;

	m_renderer->Shutdown();
	delete m_renderer;
	m_renderer = nullptr;
}

//-----------------------------------------------------------------------------------------------
void Engine::BeginFrame()
{
	m_renderer->BeginFrame();
	m_input->BeginFrame();
	m_audio->BeginFrame();
}

//-----------------------------------------------------------------------------------------------
void Engine::EndFrame()
{
	m_input->EndFrame();
	m_renderer->EndFrame();
	m_audio->EndFrame();
}