#include "Engine/Renderer/IndexBuffer.hpp"

#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"

#include <d3d11.h>

//-----------------------------------------------------------------------------------------------

IndexBuffer::IndexBuffer(unsigned int size)
{
	m_size = size;
}

//-----------------------------------------------------------------------------------------------

IndexBuffer::~IndexBuffer()
{
	if (m_buffer)
	{

	}
}

void IndexBuffer::Create()
{

}

//-----------------------------------------------------------------------------------------------
unsigned int IndexBuffer::GetSize()
{
	return m_size;
}

//-----------------------------------------------------------------------------------------------
unsigned int IndexBuffer::GetStride()
{
	return m_stride;
}

//-----------------------------------------------------------------------------------------------
unsigned int IndexBuffer::GetCount()
{
	if (m_stride == 0.f)
	{
		ERROR_AND_DIE("[IndexBuffer] Stride is equal to zero");
	}
	return m_size / m_stride;
}