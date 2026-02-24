#pragma once
#include <string>

//-----------------------------------------------------------------------------------------------
struct Rgba8;
struct Vertex;
struct Vec2;
struct IntVec2;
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
	void* GetHwnd() const;
	IntVec2 GetClientDimensions() const;
	std::string GetClipboardText() const;

public:
	WindowConfig m_config;
	void*        m_displayDeviceContext = 0;
	void*		 m_windowHandle = 0;
	bool         m_isWindowFocus = true;

private:
	void CreateOSWindow();
	void RunMessagePump();
};