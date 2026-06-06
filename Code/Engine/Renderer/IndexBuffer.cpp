#include "Engine/Renderer/IndexBuffer.hpp"

#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"

#include <d3d11.h>

//-----------------------------------------------------------------------------------------------

IndexBuffer::IndexBuffer(ID3D11Device* device, unsigned int size)
{
	m_device = device;
	m_size = size;
}

//-----------------------------------------------------------------------------------------------
IndexBuffer::~IndexBuffer()
{
#if defined(ENGINE_DEBUG_RENDER)
	if (m_buffer)
	{
		DebuggerPrintf("Releasing IndexBuffer: %s\n", m_debugName.c_str());
	}
#endif
	if (m_buffer)
	{
		m_buffer->Release();
		m_buffer = nullptr;
	}
}

//-----------------------------------------------------------------------------------------------
void IndexBuffer::Create()
{
	if (!m_device)
	{
		// OPENGL fallback
		m_cpuIndex.resize(m_size / sizeof(unsigned int));
		return;
	}

	if (m_buffer)
	{
		m_buffer->Release();
		m_buffer = nullptr;
	}

	if (m_size == 0)
	{
		ERROR_AND_DIE("IndexBuffer size is 0");
	}

	D3D11_BUFFER_DESC bufferDesc = {};
	bufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	bufferDesc.ByteWidth = static_cast<UINT>(m_size);
	bufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
	bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	HRESULT hr = m_device->CreateBuffer(&bufferDesc, nullptr, &m_buffer);
	if (!SUCCEEDED(hr) || !m_buffer)
	{
		ERROR_AND_DIE("Could not create index buffer.");
	}
}

//-----------------------------------------------------------------------------------------------
unsigned int IndexBuffer::GetSize()
{
	return m_size;
}

//-----------------------------------------------------------------------------------------------
unsigned int IndexBuffer::GetStride()
{
	return sizeof(unsigned int);
}

//-----------------------------------------------------------------------------------------------
unsigned int IndexBuffer::GetCount()
{
	unsigned int stride = GetStride();

	if (stride == 0)
	{
		ERROR_AND_DIE("IndexBuffer stride is zero");
	}

	return m_size / stride;
}