#include "Engine/Renderer/VertexBuffer.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include <d3d11.h>

//-----------------------------------------------------------------------------------------------
VertexBuffer::VertexBuffer(ID3D11Device* device, unsigned int size, unsigned int stride)
	:m_device(device)
	,m_size(size)
	,m_stride(stride)
{
	Create();
}

//-----------------------------------------------------------------------------------------------
VertexBuffer::~VertexBuffer()
{
	if (m_buffer) {
		m_buffer->Release();
		m_buffer = nullptr;
	}
}

//-----------------------------------------------------------------------------------------------
void VertexBuffer::Create()
{
	HRESULT hr;
	D3D11_BUFFER_DESC vertexBufferDesc = {};
	vertexBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	vertexBufferDesc.ByteWidth = m_size;
	vertexBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	vertexBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	hr = m_device->CreateBuffer(&vertexBufferDesc, nullptr, &m_buffer);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create vertex buffer");
	}
}

//-----------------------------------------------------------------------------------------------
void VertexBuffer::Resize(unsigned int newSize)
{
	if (m_buffer) {
		m_buffer->Release();
		m_buffer = nullptr;
	}
	m_size = newSize;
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
	if (m_stride == 0) {
		ERROR_AND_DIE("0 vertex buffer stride is not allowed");
	}
	return m_size / m_stride;
}