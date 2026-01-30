#include "Engine/Renderer/Camera.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Renderer/Texture.hpp"
#include "Engine/Renderer/BitmapFont.hpp"
#include "Engine/Renderer/Shader.hpp"
#include "Engine/Renderer/VertexBuffer.hpp"
#include "ThirdParty/stb/stb_image.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <dxgi.h>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "d3dcompiler.lib")

#if defined(_DEBUG)
#define ENGINE_DEBUG_RENDER
#endif

#if defined(ENGINE_DEBUG_RENDER)
#include <dxgidebug.h>
#pragma comment(lib, "dxguid.lib")
#endif

#define DX_SAFE_RELEASE

const char* defaultShaderSource = R"(
	struct vs_input_t
	{
		float3 localPosition : POSITION;
		float4 color : COLOR;
		float2 uv : TEXCOORD;
	};

	struct v2p_t{
		float4 position : SV_POSITION;
		float4 color : COLOR;
		float2 uv : TEXCOORD;
	};

	v2p_t VertexMain(vs_input_t input){
		v2p_t v2p;
		v2p.position = float4(input.localPosition, 1);
		v2p.color = input.color;
		v2p.uv = input.uv;
		return v2p;
	}

	float4 PixelMain(v2p_t input) : SV_Target0
	{
		return float4(input.color);
	}
)";

//-----------------------------------------------------------------------------------------------
Renderer::Renderer(RendererConfig const& config)
	:m_config( config )
{
}

//-----------------------------------------------------------------------------------------------
Renderer::~Renderer()
{
}

//-----------------------------------------------------------------------------------------------
void Renderer::Startup()
{
	unsigned int deviceFlags = 0;
#if defined(ENGINE_DEBUG_RENDER)
	deviceFlags |= D3D11_CREATE_DEVICE_DEBUG;
#endif

	//Create debug module
#if defined(ENGINE_DEBUG_RENDER)
	m_dxgiDebugModule = (void*)::LoadLibraryA("dxgidebug.dll");
	if (m_dxgiDebugModule == nullptr) {
		ERROR_AND_DIE("Failed to load dxgidebug.dll");
	}

	typedef HRESULT(WINAPI* GetDebugModuleCB)(REFIID, void**);
	((GetDebugModuleCB)::GetProcAddress((HMODULE)m_dxgiDebugModule, "DXGIGetDebugInterface"))
		(__uuidof(IDXGIDebug), &m_dxgiDebug);

	if (m_dxgiDebug == nullptr) {
		ERROR_AND_DIE("Failed to loaad debug module");
	}
#endif

	//Create device and swap chain
	DXGI_SWAP_CHAIN_DESC swapChainDesc = {};
	swapChainDesc.BufferDesc.Width = g_engine->m_window->GetClientDimensions().x;
	swapChainDesc.BufferDesc.Height = g_engine->m_window->GetClientDimensions().y;
	swapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	swapChainDesc.SampleDesc.Count = 1;
	swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	swapChainDesc.BufferCount = 2;
	swapChainDesc.OutputWindow = static_cast<HWND>(g_engine->m_window->GetHwnd());
	swapChainDesc.Windowed = TRUE;
	swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

	HRESULT hr;
	hr = D3D11CreateDeviceAndSwapChain(
		nullptr,
		D3D_DRIVER_TYPE_HARDWARE,
		nullptr,
		deviceFlags,
		nullptr,
		0,
		D3D11_SDK_VERSION,
		&swapChainDesc,
		&m_swapChain,
		&m_device,
		nullptr,
		&m_deviceContext
	);

	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create D3D 11 device and swapchain");
	}

	//Get back buffer texture
	ID3D11Texture2D* backBuffer;
	hr = m_swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&backBuffer);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to get back buffer from swap chain");
	}

	hr = m_device->CreateRenderTargetView(backBuffer, nullptr, &m_renderTargetView);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create render target view from back buffer");
	}

	backBuffer->Release();

	//Compile and bind default shader
	m_currentShader = CreateShader("Default", defaultShaderSource);
	BindShader(m_currentShader);

	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create input layout");
	}

	//Initial immediate VBO
	m_immediateVBO = CreateVertexBuffer(sizeof(Vertex)*3000, sizeof(Vertex));

	//Set rasterizer state
	D3D11_RASTERIZER_DESC rasterizerDesc = {};
	rasterizerDesc.FillMode = D3D11_FILL_SOLID;
	rasterizerDesc.CullMode = D3D11_CULL_NONE;
	rasterizerDesc.FrontCounterClockwise = false;
	rasterizerDesc.DepthBias = 0;
	rasterizerDesc.DepthBiasClamp = 0.f;
	rasterizerDesc.SlopeScaledDepthBias = 0.f;
	rasterizerDesc.DepthClipEnable = true;
	rasterizerDesc.ScissorEnable = false;
	rasterizerDesc.MultisampleEnable = false;
	rasterizerDesc.AntialiasedLineEnable = true;

	hr = m_device->CreateRasterizerState(&rasterizerDesc, &m_rasterizerState);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create rasterizer state");
	}

	m_deviceContext->RSSetState(m_rasterizerState);
}

//-----------------------------------------------------------------------------------------------
void Renderer::Shutdown()
{
	delete m_immediateVBO;
	m_immediateVBO = nullptr;

	for (int i = 0; i < m_loadedShaders.size(); i++) {
		delete m_loadedShaders[i];
		m_loadedShaders[i] = nullptr;
	}

	m_rasterizerState->Release();
	m_renderTargetView->Release();
	m_swapChain->Release();
	m_deviceContext->Release();
	m_device->Release();

	m_rasterizerState = nullptr;
	m_renderTargetView = nullptr;
	m_swapChain = nullptr;
	m_deviceContext = nullptr;
	m_device = nullptr;

#if defined(ENGINE_DEBUG_RENDER)
	((IDXGIDebug*)m_dxgiDebug)->ReportLiveObjects(
		DXGI_DEBUG_ALL,
		(DXGI_DEBUG_RLO_FLAGS)(DXGI_DEBUG_RLO_DETAIL | DXGI_DEBUG_RLO_IGNORE_INTERNAL)
	);

	((IDXGIDebug*)m_dxgiDebug)->Release();
	m_dxgiDebug = nullptr;

	::FreeLibrary((HMODULE)m_dxgiDebugModule);
	m_dxgiDebugModule = nullptr;
#endif
}

//-----------------------------------------------------------------------------------------------
void Renderer::BeginFrame()
{
	ClearScreen(Rgba8(255, 0, 255, 255));
	m_deviceContext->OMSetRenderTargets(1, &m_renderTargetView, nullptr);
}

//-----------------------------------------------------------------------------------------------
void Renderer::EndFrame()
{
	//Present
	HRESULT hr;
	hr = m_swapChain->Present(0, 0);
	if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET) {
		ERROR_AND_DIE("Device has been lost, application will now terminate.");
	}
}

//-----------------------------------------------------------------------------------------------
void Renderer::ClearScreen(Rgba8 const& clearColor)
{
	//Set render target
	m_deviceContext->OMSetRenderTargets(1, &m_renderTargetView, nullptr);

	//Clear the screen
	float colorAsFloats[4];
	clearColor.GetAsFloats(colorAsFloats);
	m_deviceContext->ClearRenderTargetView(m_renderTargetView, colorAsFloats);
}

//-----------------------------------------------------------------------------------------------
void Renderer::BeginCamera(Camera const& camera)
{
	//glLoadIdentity();
	//Vec2 leftBottom = camera.GetOrthoBottomLeft();
	//Vec2 rightTop = camera.GetOrthoTopRight();
	//glOrtho(leftBottom.x, rightTop.x, leftBottom.y, rightTop.y, 0.f, 1.f);
	//Set viewport
	float viewWidth = camera.GetOrthoBottomRight().x - camera.GetOrthoBottomLeft().x;
	float viewHeight = camera.GetOrthoTopLeft().y - camera.GetOrthoBottomLeft().y;

	D3D11_VIEWPORT viewport = {};
	viewport.TopLeftX = 0.f;
	viewport.TopLeftY = 0.f;
	viewport.Width = viewWidth;
	viewport.Height = viewHeight;
	viewport.MinDepth = 0.f;
	viewport.MaxDepth = 1.f;

	m_deviceContext->RSSetViewports(1, &viewport);
}

//-----------------------------------------------------------------------------------------------
void Renderer::EndCamera([[maybe_unused]] Camera const& camera)
{
}

//-----------------------------------------------------------------------------------------------
void Renderer::DrawVertexArray(int numVertexes, Vertex const* vertexes)
{
	if (numVertexes > 0 && vertexes != nullptr) {
		/*
		glBegin(GL_TRIANGLES);

		for (int i = 0; i < numVertexes; i++) {
			glColor4ub(vertexes[i].m_color.r,
					   vertexes[i].m_color.g,
					   vertexes[i].m_color.b,
					   vertexes[i].m_color.a);
			glTexCoord2f(vertexes[i].m_uvTexCoords.x,
						 vertexes[i].m_uvTexCoords.y);
			glVertex2f(vertexes[i].m_position.x,
					   vertexes[i].m_position.y);
		}

		glEnd();
		*/
	}
}

//-----------------------------------------------------------------------------------------------
void Renderer::DrawVertexArray(std::vector<Vertex> const& verts) {
	DrawVertexArray(static_cast<int>(verts.size()), verts.data());
}

//-----------------------------------------------------------------------------------------------
void Renderer::DrawVertexBuffer(VertexBuffer* vbo, int vertexCount)
{
	BindVertexBuffer(vbo);
	m_deviceContext->Draw(vertexCount, 0);
}

//-----------------------------------------------------------------------------------------------
Texture* Renderer::GetTextureForFileName(char const* imageFilePath) {
	for (int i = 0; i < m_loadedTextures.size(); i++) {
		if (m_loadedTextures[i]->GetImageFilePath()._Equal(imageFilePath)) {
			return m_loadedTextures[i];
		}
	}

	return nullptr;
}

//------------------------------------------------------------------------------------------------
Texture* Renderer::CreateOrGetTextureFromFile(char const* imageFilePath)
{
	// See if we already have this texture previously loaded
	Texture* existingTexture = GetTextureForFileName(imageFilePath); // You need to write this
	if (existingTexture)
	{
		return existingTexture;
	}

	// Never seen this texture before!  Let's load it.
	Texture* newTexture = CreateTextureFromFile(imageFilePath);
	return newTexture;
}


//------------------------------------------------------------------------------------------------
Texture* Renderer::CreateTextureFromFile(char const* imageFilePath)
{
	IntVec2 dimensions = IntVec2(0, 0);		// This will be filled in for us to indicate image width & height
	int bytesPerTexel = 0;					// ...and how many color components the image had (e.g. 3=RGB=24bit, 4=RGBA=32bit)

	// Load (and decompress) the image RGB(A) bytes from a file on disk into a memory buffer (array of bytes)
	stbi_set_flip_vertically_on_load(1); // We prefer uvTexCoords has origin (0,0) at BOTTOM LEFT
	unsigned char* texelData = stbi_load(imageFilePath, &dimensions.x, &dimensions.y, &bytesPerTexel, 0);

	// Check if the load was successful
	GUARANTEE_OR_DIE(texelData, Stringf("Failed to load image \"%s\"", imageFilePath));

	Texture* newTexture = CreateTextureFromData(imageFilePath, dimensions, bytesPerTexel, texelData);

	// Free the raw image texel data now that we've sent a copy of it down to the GPU to be stored in video memory
	stbi_image_free(texelData);

	return newTexture;
}


//------------------------------------------------------------------------------------------------
Texture* Renderer::CreateTextureFromData(char const* name, IntVec2 dimensions, int bytesPerTexel, uint8_t* texelData)
{
	// Check if the load was successful
	GUARANTEE_OR_DIE(texelData, Stringf("CreateTextureFromData failed for \"%s\" - texelData was null!", name));
	GUARANTEE_OR_DIE(bytesPerTexel >= 3 && bytesPerTexel <= 4, Stringf("CreateTextureFromData failed for \"%s\" - unsupported BPP=%i (must be 3 or 4)", name, bytesPerTexel));
	GUARANTEE_OR_DIE(dimensions.x > 0 && dimensions.y > 0, Stringf("CreateTextureFromData failed for \"%s\" - illegal texture dimensions (%i x %i)", name, dimensions.x, dimensions.y));

	Texture* newTexture = new Texture();
	newTexture->m_name = name; // NOTE: m_name must be a std::string, otherwise it may point to temporary data!
	newTexture->m_dimensions = dimensions;

	/*
	// Enable OpenGL texturing
	glEnable(GL_TEXTURE_2D);

	// Tell OpenGL that our pixel data is single-byte aligned
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

	// Ask OpenGL for an unused texName (ID number) to use for this texture
	glGenTextures(1, (GLuint*)&newTexture->m_textureID);

	// Tell OpenGL to bind (set) this as the currently active texture
	glBindTexture(GL_TEXTURE_2D, newTexture->m_textureID);

	// Set texture clamp vs. wrap (repeat) default settings
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT); // GL_CLAMP or GL_REPEAT
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT); // GL_CLAMP or GL_REPEAT

	// Set magnification (texel > pixel) and minification (texel < pixel) filters
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST); // one of: GL_NEAREST, GL_LINEAR
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST); // one of: GL_NEAREST, GL_LINEAR, GL_NEAREST_MIPMAP_NEAREST, GL_NEAREST_MIPMAP_LINEAR, GL_LINEAR_MIPMAP_NEAREST, GL_LINEAR_MIPMAP_LINEAR

	// Pick the appropriate OpenGL format (RGB or RGBA) for this texel data
	GLenum bufferFormat = GL_RGBA; // the format our source pixel data is in; any of: GL_RGB, GL_RGBA, GL_LUMINANCE, GL_LUMINANCE_ALPHA, ...
	if (bytesPerTexel == 3)
	{
		bufferFormat = GL_RGB;
	}
	GLenum internalFormat = bufferFormat; // the format we want the texture to be on the card; technically allows us to translate into a different texture format as we upload to OpenGL

	// Upload the image texel data (raw pixels bytes) to OpenGL under the currently-bound OpenGL texture ID
	glTexImage2D(			// Upload this pixel data to our new OpenGL texture
		GL_TEXTURE_2D,		// Creating this as a 2d texture
		0,					// Which mipmap level to use as the "root" (0 = the highest-quality, full-res image), if mipmaps are enabled
		internalFormat,		// Type of texel format we want OpenGL to use for this texture internally on the video card
		dimensions.x,		// Texel-width of image; for maximum compatibility, use 2^N + 2^B, where N is some integer in the range [3,11], and B is the border thickness [0,1]
		dimensions.y,		// Texel-height of image; for maximum compatibility, use 2^M + 2^B, where M is some integer in the range [3,11], and B is the border thickness [0,1]
		0,					// Border size, in texels (must be 0 or 1, recommend 0)
		bufferFormat,		// Pixel format describing the composition of the pixel data in buffer
		GL_UNSIGNED_BYTE,	// Pixel color components are unsigned bytes (one byte per color channel/component)
		texelData);		// Address of the actual pixel data bytes/buffer in system memory

	m_loadedTextures.push_back(newTexture);
	*/

	return newTexture;
}


//-----------------------------------------------------------------------------------------------
void Renderer::BindTexture(Texture* texture)
{
	if (texture)
	{
		/*
		glEnable(GL_TEXTURE_2D);
		glBindTexture(GL_TEXTURE_2D, texture->m_textureID);
		*/
	}
	else
	{
		//glDisable(GL_TEXTURE_2D);
	}
}

//-----------------------------------------------------------------------------------------------
BitmapFont* Renderer::GetFontForFileName(char const* bitmapFontFilePathWithNoExtension) {
	for (int i = 0; i < m_loadedFonts.size(); i++) {
		if (m_loadedFonts[i]->GetTexture().GetImageFilePath()._Equal(bitmapFontFilePathWithNoExtension)) {
			return m_loadedFonts[i];
		}
	}

	return nullptr;
}

//-----------------------------------------------------------------------------------------------
BitmapFont* Renderer::CreateOrGetBitmapFontFromFile(char const* bitmapFontFilePathWithNoExtension) {
	BitmapFont* existingFont = GetFontForFileName(bitmapFontFilePathWithNoExtension);
	if (existingFont)
	{
		return existingFont;
	}

	BitmapFont* newFont = CreateFontFromFile(bitmapFontFilePathWithNoExtension);
	return newFont;
}

//-----------------------------------------------------------------------------------------------
BitmapFont* Renderer::CreateFontFromFile(char const* bitmapFontFilePathWithNoExtension) {
	Texture* fontTexture = CreateTextureFromFile(bitmapFontFilePathWithNoExtension);
	return new BitmapFont(bitmapFontFilePathWithNoExtension, *fontTexture);
}

//-----------------------------------------------------------------------------------------------
void Renderer::SetBlendMode(BlendMode blendMode)
{
	switch (blendMode)
	{
	case BlendMode::ALPHA:
		//glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		break;
	case BlendMode::ADDITIVE:
		//glBlendFunc(GL_SRC_ALPHA, GL_ONE);
		break;
	default:
		ERROR_AND_DIE(Stringf("Unknown / unsupported blend mode #%i", blendMode));
		break;
	}
}

//-----------------------------------------------------------------------------------------------
Shader* Renderer::CreateShader(char const* shaderName, char const* shaderSource) {
	ShaderConfig config;
	config.m_name = shaderName;
	Shader* newShader = new Shader(config);
	HRESULT hr;

	//Compile vertex shader
	std::vector<unsigned char> vertexByteCode;
	bool success = CompileShaderToByteCode(
		vertexByteCode,
		"VertexShader",
		shaderSource,
		config.m_vertexEntryPoint.c_str(),
		"vs_5_0"
	);
	if (!success) {
		ERROR_AND_DIE("Failed to compile vertex shader");
	}
	//Create vertex shader
	hr = m_device->CreateVertexShader(
		vertexByteCode.data(),
		vertexByteCode.size(),
		nullptr,
		&newShader->m_vertexShader
	);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create vertex shader");
	}
	//Compile pixel shader
	std::vector<unsigned char> pixelByteCode;
	success = CompileShaderToByteCode(
		pixelByteCode,
		"PixelShader",
		shaderSource,
		config.m_pixelEntryPoint.c_str(),
		"ps_5_0"
	);
	if (!success) {
		ERROR_AND_DIE("Failed to compile pixel shader");
	}
	//Create pixel shader
	hr = m_device->CreatePixelShader(
		pixelByteCode.data(),
		pixelByteCode.size(),
		nullptr,
		&newShader->m_pixelShader
	);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create pixel shader");
	}

	m_loadedShaders.push_back(newShader);

	//Create input layout
	D3D11_INPUT_ELEMENT_DESC inputElementDesc[] = {
		{"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
		{"COLOR", 0, DXGI_FORMAT_R8G8B8A8_UNORM, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
		{"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0}
	};

	UINT numElements = ARRAYSIZE(inputElementDesc);
	m_device->CreateInputLayout(
		inputElementDesc,
		numElements,
		vertexByteCode.data(),
		vertexByteCode.size(),
		&newShader->m_inputLayout
	);

	return newShader;
}

//-----------------------------------------------------------------------------------------------
bool Renderer::CompileShaderToByteCode(
	std::vector<unsigned char>& outByteCode,
	char const* name,
	char const* source,
	char const* entryPoint,
	char const* target
) 
{
	HRESULT hr;
	DWORD shaderFlags = D3DCOMPILE_OPTIMIZATION_LEVEL3;
#if defined(ENGINE_DEBUG_RENDER)
	shaderFlags = D3DCOMPILE_DEBUG;
	shaderFlags |= D3DCOMPILE_SKIP_OPTIMIZATION;
	shaderFlags |= D3DCOMPILE_WARNINGS_ARE_ERRORS;
#endif
	ID3DBlob* shaderBlob = NULL;
	ID3DBlob* errorBlob = NULL;

	hr = D3DCompile(
		source,
		strlen(source),
		name,
		nullptr,
		nullptr,
		entryPoint,
		target,
		shaderFlags,
		0,
		&shaderBlob,
		&errorBlob
	);
	if (SUCCEEDED(hr)) {
		outByteCode.resize(shaderBlob->GetBufferSize());
		memcpy(
			outByteCode.data(),
			shaderBlob->GetBufferPointer(),
			shaderBlob->GetBufferSize()
		);

		shaderBlob->Release();
		if (errorBlob != NULL) {
			errorBlob->Release();
		}

		return true;
	}

	if (errorBlob != NULL) {
		DebuggerPrintf((char*)errorBlob->GetBufferPointer());
	}
	return false;
}

//-----------------------------------------------------------------------------------------------
void Renderer::BindShader(Shader* shader) {
	m_deviceContext->IASetInputLayout(shader->m_inputLayout);
	m_deviceContext->VSSetShader(shader->m_vertexShader, nullptr, 0);
	m_deviceContext->PSSetShader(shader->m_pixelShader, nullptr, 0);
}

//-----------------------------------------------------------------------------------------------
VertexBuffer* Renderer::CreateVertexBuffer(unsigned int size, unsigned int stride) {
	return new VertexBuffer(m_device, size, stride);
}

//-----------------------------------------------------------------------------------------------
void Renderer::CopyCPUToGPU(const void* data, unsigned int size, VertexBuffer* vbo) {
	if (size > vbo->GetSize()) {
		vbo->Resize(size);
	}
	HRESULT hr;
	D3D11_MAPPED_SUBRESOURCE resource;
	hr = m_deviceContext->Map(vbo->m_buffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &resource);
	if(!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to map vertex buffer");
	}
	memcpy(resource.pData, data, size);
	m_deviceContext->Unmap(vbo->m_buffer, 0);
}

//-----------------------------------------------------------------------------------------------
void Renderer::BindVertexBuffer(VertexBuffer* vbo) {
	unsigned int offset = 0;
	m_deviceContext->IASetVertexBuffers(0, 1, &vbo->m_buffer, &vbo->m_stride, &offset);
	m_deviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
}