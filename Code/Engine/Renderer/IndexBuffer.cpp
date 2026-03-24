#include "Engine/Renderer/IndexBuffer.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include <d3d11.h>

//-----------------------------------------------------------------------------------------------
IndexBuffer::IndexBuffer(ID3D11Device* device, unsigned int size) : m_device(device), m_size(size)
{
	Create();
}

//-----------------------------------------------------------------------------------------------
IndexBuffer::~IndexBuffer()
{
	if (m_buffer) {
		m_buffer->Release();
		m_buffer = nullptr;
	}
}

//-----------------------------------------------------------------------------------------------
void IndexBuffer::Create()
{
	HRESULT hr;
	D3D11_BUFFER_DESC bufferDesc = {};
	bufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	bufferDesc.ByteWidth = m_size;
	bufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
	bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	hr = m_device->CreateBuffer(&bufferDesc, nullptr, &m_buffer);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create index buffer");
	}
}

//-----------------------------------------------------------------------------------------------
void IndexBuffer::Resize(unsigned int newSize)
{
	if (m_buffer) {
		m_buffer->Release();
		m_buffer = nullptr;
	}
	m_size = newSize;
	Create();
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
	return m_size / sizeof(unsigned int);
}