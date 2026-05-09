#include "Engine/Renderer/Texture3D.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include <d3d11_3.h>

//------------------------------------------------------------------------------------------------
Texture3D::Texture3D() {

}

//------------------------------------------------------------------------------------------------
Texture3D::~Texture3D() {
	DX_SAFE_RELEASE(m_texture);
	DX_SAFE_RELEASE(m_shaderResourceView);
}