#pragma once
#define WIN32_LEAN_AND_MEAN
#include <windows.h>	

//-----------------------------------------------------------------------------------------------
struct Rgba8;
struct Vertex;
struct Vec2;
class Camera;

//-----------------------------------------------------------------------------------------------
struct RendererConfig {
	bool m_isEnabled = true;
};

//-----------------------------------------------------------------------------------------------
class Renderer
{
public:
	Renderer(RendererConfig const& config);
	~Renderer();

	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();

	void CreateRenderingContext();
	void ClearScreen(Rgba8 const& clearColor);
	void BeginCamera(Camera const& camera);
	void EndCamera(Camera const& camera);
	void DrawVertexArray(int numVertexes, Vertex const* vertexes);

	RendererConfig m_config;
};