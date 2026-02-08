#include "Engine/Renderer/ConstantBuffer.hpp"
#include <d3d11.h>

//-----------------------------------------------------------------------------------------------
ConstantBuffer::ConstantBuffer(size_t size)
{
	m_size = size;
}

//-----------------------------------------------------------------------------------------------
ConstantBuffer::~ConstantBuffer()
{
	if (m_buffer)
	{
		m_buffer->Release();
		m_buffer = nullptr;
	}
}
