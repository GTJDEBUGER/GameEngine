#define WIN32_LEAN_AND_MEAN		
#include <windows.h>
#include <gl/gl.h>
#pragma comment( lib, "opengl32" )

#include "Camera.hpp"
#include "Renderer.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Math/MathUtils.hpp"

HGLRC g_openGLRenderingContext = nullptr;

//-----------------------------------------------------------------------------------------------
Renderer::Renderer()
{
}

//-----------------------------------------------------------------------------------------------
Renderer::~Renderer()
{
}

//-----------------------------------------------------------------------------------------------
void Renderer::Startup()
{
	CreateRenderingContext();
}

//-----------------------------------------------------------------------------------------------
void Renderer::Shutdown()
{
}

//-----------------------------------------------------------------------------------------------
void Renderer::BeginFrame()
{
	ClearScreen(Rgba8(0, 0, 0, 255));
}

//-----------------------------------------------------------------------------------------------
void Renderer::EndFrame()
{
}

//-----------------------------------------------------------------------------------------------
void Renderer::CreateRenderingContext()
{
	// Creates an OpenGL rendering context (RC) and binds it to the current window's device context (DC)
	PIXELFORMATDESCRIPTOR pixelFormatDescriptor;
	memset(&pixelFormatDescriptor, 0, sizeof(pixelFormatDescriptor));
	pixelFormatDescriptor.nSize = sizeof(pixelFormatDescriptor);
	pixelFormatDescriptor.nVersion = 1;
	pixelFormatDescriptor.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
	pixelFormatDescriptor.iPixelType = PFD_TYPE_RGBA;
	pixelFormatDescriptor.cColorBits = 24;
	pixelFormatDescriptor.cDepthBits = 24;
	pixelFormatDescriptor.cAccumBits = 0;
	pixelFormatDescriptor.cStencilBits = 8;

	// Temp code until Window class is created
	HWND windowHandle = GetActiveWindow();
	HDC displayDeviceContext = GetDC(windowHandle);

	// These two OpenGL-like functions (wglCreateContext and wglMakeCurrent) will remain here for now.
	int pixelFormatCode = ChoosePixelFormat(displayDeviceContext, &pixelFormatDescriptor);
	SetPixelFormat(displayDeviceContext, pixelFormatCode, &pixelFormatDescriptor);
	g_openGLRenderingContext = wglCreateContext(displayDeviceContext);
	wglMakeCurrent(displayDeviceContext, g_openGLRenderingContext);

	// #SD1ToDo: move all OpenGL functions (including those below) to Renderer.cpp (only!)
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

//-----------------------------------------------------------------------------------------------
void Renderer::ClearScreen(Rgba8 const& clearColor)
{
	glClearColor(clearColor.r, clearColor.g, clearColor.b, clearColor.a);
	glClear(GL_COLOR_BUFFER_BIT);
}

//-----------------------------------------------------------------------------------------------
void Renderer::BeginCamera(Camera const& camera)
{
	glLoadIdentity();
	Vec2 leftBottom = camera.GetOrthoBottomLeft();
	Vec2 rightTop = camera.GetOrthoTopRight();
	glOrtho(leftBottom.x, rightTop.x, leftBottom.y, rightTop.y, 0.f, 1.f);
}

//-----------------------------------------------------------------------------------------------
void Renderer::EndCamera(Camera const& camera)
{
}

//-----------------------------------------------------------------------------------------------
void Renderer::DrawVertexArray(int numVertexes, Vertex const* vertexes)
{
	glBegin(GL_TRIANGLES);

	for (int i = 0; i < numVertexes; i++) {
		glColor4ub(vertexes[i].m_color.r,
			       vertexes[i].m_color.g,
				   vertexes[i].m_color.b,
				   vertexes[i].m_color.a);
		glTexCoord2f(vertexes[i].m_uvTexCoords.x, 
					 vertexes[i].m_uvTexCoords.y);
		glVertex2f(vertexes[i].m_position.x,
				   vertexes[i].m_position.y);
	}

	glEnd();
}

//-----------------------------------------------------------------------------------------------
void Renderer::DrawLine(Vec2 startPosition, Vec2 endPosition, Rgba8 lineCOlor)
{
	glBegin(GL_LINES);
	glColor4ub(lineCOlor.r, lineCOlor.g, lineCOlor.b, lineCOlor.a);
	glVertex2f(startPosition.x, startPosition.y);
	glVertex2f(endPosition.x, endPosition.y);
	glEnd();
}

//-----------------------------------------------------------------------------------------------
void Renderer::DrawCircle(Vec2 centre, float radius, Rgba8 circleColor)
{
	const int NUM_SEGMENTS = 32;
	const float ANGLE_INCREMENT = 360.f / (float)NUM_SEGMENTS;
	glBegin(GL_LINE_LOOP);
	glColor4ub(circleColor.r, circleColor.g, circleColor.b, circleColor.a);
	for (int i = 0; i < NUM_SEGMENTS; i++) {
		float angleDegrees = i * ANGLE_INCREMENT;
		float x = centre.x + radius * CosDegrees(angleDegrees);
		float y = centre.y + radius * SinDegrees(angleDegrees);
		glVertex2f(x, y);
	}
	glEnd();
}
