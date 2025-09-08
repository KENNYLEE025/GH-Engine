
#pragma comment(lib, "opengl32.lib")
#include "Renderer.hpp"
 // Add this include at the top of the file if not already present	
#include <windows.h>
#include <GL/gl.h>
#include "Engine/Core/Vertex.hpp"

HGLRC g_openGLRenderingContext = nullptr;

Renderer::Renderer()
{

}

Renderer::~Renderer()
{

}

void Renderer::Startup()
{
	CreateRenderingContext(); // Will now be a Renderer function

}

void Renderer::Shutdown()
{
	
}

void Renderer::BeginFrame()
{

}

void Renderer::EndFrame()
{

}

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

	// #SD1ToDo: move all OpenGL functions (including those below) to Renderer.cpp (only!)
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void Renderer::ClearScreen(Rgba8 const& clearColor)
{

	//glClearColor();
	//glClear()
}

void Renderer::BeginCamera(Camera const& camera)
{
	//glLoadIdentity();
	//glOrtho();
}

void Renderer::EndCamera(Camera const& camera)
{

}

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