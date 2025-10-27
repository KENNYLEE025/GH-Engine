#pragma comment(lib, "opengl32.lib")
#include "Engine/Renderer/Renderer.hpp"

#include "Engine/Core/Vertex.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Math/IntVec2.hpp"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <GL/gl.h>

#include "ThirdParty/stb/stb_image.h"
HGLRC g_openGLRenderingContext = nullptr;

#include <vector>

//-----------------------------------------------------------------------------------------------
Renderer::Renderer(RendererConfig const& config)
	:m_config(config)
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

//-----------------------------------------------------------------------------------------------+-
void Renderer::Shutdown()
{
	
}

//-----------------------------------------------------------------------------------------------
void Renderer::BeginFrame()
{

}

//-----------------------------------------------------------------------------------------------
void Renderer::EndFrame()
{
	// Swap buffers A and B; A being the completed render while B draws the next render for the next frame
	HDC displayDeviceContext = reinterpret_cast<HDC>(g_engine->m_window->m_displayDeviceContext);
	SwapBuffers(displayDeviceContext);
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

	HWND windowHandle = GetActiveWindow();
	HDC displayDeviceContext = GetDC(windowHandle);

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
	glClearColor(clearColor.r / 255.f, clearColor.g / 255.f, clearColor.b / 255.f, clearColor.a / 255.f);
	glClear(GL_COLOR_BUFFER_BIT);
}

//-----------------------------------------------------------------------------------------------
void Renderer::BeginCamera(Camera const& camera)
{
	glLoadIdentity();
	glOrtho(camera.GetOrthoBottomLeft().x, camera.GetOrthoTopRight().x, camera.GetOrthoBottomLeft().y, camera.GetOrthoTopRight().y, 0.0, 1.0);
}

//-----------------------------------------------------------------------------------------------
void Renderer::EndCamera([[maybe_unused]] Camera const& camera)
{

}

//-----------------------------------------------------------------------------------------------
void Renderer::DrawVertexArray(int numVertexes, Vertex const* vertexes)
{
	glBegin(GL_TRIANGLES);
	{
		for (int i = 0; i < numVertexes; i++)
		{
			Vertex const& vert = vertexes[i];
			glColor4ub(vert.m_color.r, vert.m_color.g, vert.m_color.b, vert.m_color.a);	// RGBA color as 4 unsigned bytes
			glTexCoord2f(vert.m_uvTexCoords.x, vert.m_uvTexCoords.y);					// UV texture coordinates as 2 floats
			glVertex2f(vert.m_position.x, vert.m_position.y);						// 3D vertex position as 3 floats
		}
	}
	glEnd();	//GL_TRIANGLES
}

//-----------------------------------------------------------------------------------------------
//void Renderer::BindTexture(Texture* textureOrNull)
//{
//
//}

//TODO
//-----------------------------------------------------------------------------------------------
//Texture* Renderer::CreateOrGetTextureFromFile(char const* fileDataPath)
//{
//
//}
//
////-----------------------------------------------------------------------------------------------
//Texture* Renderer::CreateTextureFromData(char const* name, IntVec2 dimensions, int bytesPerTexel, uint8_t* texelData)
//{
//
//}
//
////-----------------------------------------------------------------------------------------------
//Texture* Renderer::CreateTextureFromFile(char const* fileDataPath)
//{
//
//}
