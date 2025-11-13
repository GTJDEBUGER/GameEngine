#pragma once
#include <string>

//-----------------------------------------------------------------------------------------------
struct Rgba8;
struct Vertex;
struct Vec2;
class Camera;

//-----------------------------------------------------------------------------------------------
struct WindowConfig {
	bool	    m_isEnabled    = true;
	float		m_clientAspect = (16.f / 9.f);
	std::string m_windowTitle  = "Unnamed SD Application";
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
	Vec2 GetNormalizedMouseUV();

public:
	WindowConfig m_config;
	void*        m_displayDeviceContext = 0;
	void*		 m_windowHandle = 0;

private:
	void CreateOSWindow();
	void RunMessagePump();
};