#pragma once
#define WIN32_LEAN_AND_MEAN
#include <windows.h>	

struct Rgba8;
struct Vertex;
struct Vec2;
class Camera;

//-----------------------------------------------------------------------------------------------
class Renderer
{
public:
	Renderer();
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
	void DrawLine(Vec2 startPosition, Vec2 endPosition, Rgba8 lineCOlor);
	void DrawCircle(Vec2 centre, float radius, Rgba8 circleColor);

};