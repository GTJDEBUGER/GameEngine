#include "Engine/Core/Engine.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Game/App.hpp"

Engine* g_engine = nullptr;

//-----------------------------------------------------------------------------------------------
Engine::Engine()
{
	m_renderer = new Renderer();
	m_renderer->Startup();
}

//-----------------------------------------------------------------------------------------------
Engine::~Engine()
{
	m_renderer->Shutdown();
	delete m_renderer;
	m_renderer = nullptr;
}

//-----------------------------------------------------------------------------------------------
void Engine::BeginFrame()
{
	m_renderer->BeginCamera(*g_app->m_camera);
	m_renderer->BeginFrame();
}

//-----------------------------------------------------------------------------------------------
void Engine::EndFrame()
{
	m_renderer->EndFrame();
	g_engine->m_renderer->EndCamera(*g_app->m_camera);
}