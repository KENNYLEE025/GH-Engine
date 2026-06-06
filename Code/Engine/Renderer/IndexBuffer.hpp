#pragma once

#include <string>
#include <vector>

//-----------------------------------------------------------------------------------------------
struct ID3D11Buffer;
struct ID3D11Device;

//-----------------------------------------------------------------------------------------------
class IndexBuffer
{
	friend class Renderer;

public:
	IndexBuffer(ID3D11Device* device, unsigned int size);
	IndexBuffer(const IndexBuffer& copy) = delete;
	virtual ~IndexBuffer();

	void Create();
	
	unsigned int GetSize();
	unsigned int GetStride();
	unsigned int GetCount();

private:
	ID3D11Device* m_device = nullptr;
	ID3D11Buffer* m_buffer = nullptr;
	unsigned int m_size = 0;

	std::vector<unsigned int> m_cpuIndex;

	std::string m_debugName;

};