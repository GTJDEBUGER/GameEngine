#include "Engine/Renderer/Texture3.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include <d3d11_3.h>

//------------------------------------------------------------------------------------------------
Texture3::Texture3() {

}

//------------------------------------------------------------------------------------------------
Texture3::~Texture3() {
	DX_SAFE_RELEASE(m_texture);
	DX_SAFE_RELEASE(m_shaderResourceView);
}