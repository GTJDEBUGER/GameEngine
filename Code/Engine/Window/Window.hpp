#pragma once
#define WIN32_LEAN_AND_MEAN
#include <windows.h>	

//-----------------------------------------------------------------------------------------------
struct Rgba8;
struct Vertex;
struct Vec2;
class Camera;

//-----------------------------------------------------------------------------------------------
struct WindowConfig {
	bool	m_isEnabled = true;
};

//-----------------------------------------------------------------------------------------------
class Window
{
public:
	Window(WindowConfig const& config);
	~Window();

	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();

	WindowConfig m_config;
};