#include "Engine/Renderer/ConstantBuffer.hpp"

//-----------------------------------------------------------------------------------------------
ConstantBuffer::ConstantBuffer(size_t size)
{
	m_size = size;
}

//-----------------------------------------------------------------------------------------------
ConstantBuffer::~ConstantBuffer()
{
	m_buffer->Release();
	m_buffer = nullptr;
}
