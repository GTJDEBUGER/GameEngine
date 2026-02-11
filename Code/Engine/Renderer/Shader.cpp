#include "Engine/Renderer/Shader.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include <d3d11.h>

//-----------------------------------------------------------------------------------------------
Shader::Shader(const ShaderConfig& config) :
	m_config(config) {

}

//-----------------------------------------------------------------------------------------------
Shader::~Shader() {

}

//-----------------------------------------------------------------------------------------------
const std::string& Shader::GetName() const {
	return m_config.m_name;
}