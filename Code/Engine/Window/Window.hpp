#pragma once
#define WIN32_LEAN_AND_MEAN
#include <windows.h>	

struct Rgba8;
struct Vertex;
struct Vec2;
class Camera;

//-----------------------------------------------------------------------------------------------
class Window
{
public:
	Window();
	~Window();

	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();
};