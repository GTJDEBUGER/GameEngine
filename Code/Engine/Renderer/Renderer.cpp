#include "Engine/Renderer/Camera.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"

#define WIN32_LEAN_AND_MEAN		
#include <windows.h>
#include <gl/gl.h>
#pragma comment( lib, "opengl32" )

HGLRC g_openGLRenderingContext = nullptr;

//-----------------------------------------------------------------------------------------------
Renderer::Renderer(RendererConfig const& config)
	:m_config( config )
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
	// "Present" the back buffer by swapping the front (visible) and back (working) screen buffers
	HDC displayDeviceContext = reinterpret_cast<HDC>(g_engine->m_window->m_displayDeviceContext);
	SwapBuffers(displayDeviceContext); // Note: call this only once at the very end of each frame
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

	GUARANTEE_OR_DIE(g_engine, "No Engine instance!");
	GUARANTEE_OR_DIE(g_engine->m_window, "No Window instance!");
	GUARANTEE_OR_DIE(g_engine->m_window->m_windowHandle, "No HWND!");
	HWND windowHandle = reinterpret_cast<HWND>(g_engine->m_window->m_windowHandle);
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
void Renderer::EndCamera([[maybe_unused]] Camera const& camera)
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
