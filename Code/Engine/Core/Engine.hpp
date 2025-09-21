#pragma once
class Renderer;
class Engine;
class InputSystem;

extern Engine* g_engine;

//-----------------------------------------------------------------------------------------------
class Engine
{
public:
	Engine();
	~Engine();
	void BeginFrame();
	void EndFrame();

public:
	Renderer* m_renderer = nullptr;
	InputSystem* m_input = nullptr;
};