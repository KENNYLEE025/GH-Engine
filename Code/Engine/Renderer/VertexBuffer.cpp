#include "Engine/Renderer/VertexBuffer.hpp"

#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"

#include <d3d11.h>



//-----------------------------------------------------------------------------------------------
VertexBuffer::VertexBuffer(ID3D11Device* device, unsigned int size, unsigned int stride)
{
	m_device = device;
	m_size = size;
	m_stride = stride;
	
	Create();
}

//-----------------------------------------------------------------------------------------------
VertexBuffer::~VertexBuffer()
{	
#if defined(ENGINE_DEBUG_RENDER)
	if (m_buffer)
	{
		DebuggerPrintf("Releasing VertexBuffer: %s\n", m_debugName.c_str());
	}
#endif

	if (m_buffer)
	{
		m_buffer->Release();
		m_buffer = nullptr;
	}
}

//-----------------------------------------------------------------------------------------------
void VertexBuffer::Create()
{
	if (!m_device)
	{
		// OPENGL fallback
		m_cpuBuffer.resize(m_size);
		return;
	}
	if (m_buffer)
	{
		m_buffer->Release();
		m_buffer = nullptr;
	}

	if (m_size == 0 || m_stride == 0)
	{
		ERROR_AND_DIE("Size and stride is 0 upon creation");
	}

	D3D11_BUFFER_DESC bufferDesc = {};
	bufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	bufferDesc.ByteWidth = static_cast<UINT>(m_size);
	bufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	HRESULT hr = m_device->CreateBuffer(&bufferDesc, nullptr, &m_buffer);
	if (!SUCCEEDED(hr) || !m_buffer)
	{
		ERROR_AND_DIE("Could not create vertex buffer.");
	}
}

//-----------------------------------------------------------------------------------------------
void VertexBuffer::Resize(unsigned int size)
{
	DX_SAFE_RELEASE(m_buffer);

	m_size = size;
	Create();
}

//-----------------------------------------------------------------------------------------------
unsigned int VertexBuffer::GetSize()
{
	return m_size;
}

//-----------------------------------------------------------------------------------------------
unsigned int VertexBuffer::GetStride()
{
	return m_stride;
}

//-----------------------------------------------------------------------------------------------
unsigned int VertexBuffer::GetCount()
{
	if (m_stride == 0)
	{
		ERROR_AND_DIE("Stride is equal to zero");
	}
	return m_size / m_stride;
}
