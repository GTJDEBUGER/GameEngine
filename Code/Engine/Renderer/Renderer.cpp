#include "Engine/Renderer/Camera.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/Vertex_TBN.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Renderer/Texture.hpp"
#include "Engine/Renderer/BitmapFont.hpp"
#include "Engine/Renderer/Shader.hpp"
#include "Engine/Renderer/VertexBuffer.hpp"
#include "Engine/Renderer/IndexBuffer.hpp"
#include "Engine/Core/FileUtils.hpp"
#include "Engine/Renderer/DefaultShader.hpp"
#include "Engine/Renderer/ConstantBuffer.hpp"
#include "Engine/Core/Image.hpp"
#include "Engine/Renderer/Texture3D.hpp"
#include "ThirdParty/stb/stb_image.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <dxgi.h>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "d3dcompiler.lib")

#if defined(ENGINE_DEBUG_RENDER)
#include <dxgidebug.h>
#pragma comment(lib, "dxguid.lib")
#endif

#if defined(OPAQUE)
#undef OPAQUE
#endif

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
	m_defaultPostProcessShader = CreateShader("DefaultPostProcess", defaultPostProcessShaderSource);
	m_currentShader = CreateShader("Default", defaultShaderSource);
	m_defaultShader = m_currentShader;
	BindShader(m_currentShader);

	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create input layout");
	}

	//Create screen quad VBO
	Vertex screenQuadVertices[] = {
		Vertex(Vec3(-1.f, -1.f, 0.f), Rgba8::WHITE, Vec2(0.f, 1.f)),
		Vertex(Vec3(1.f, 1.f, 0.f),   Rgba8::WHITE, Vec2(1.f, 0.f)),
		Vertex(Vec3(1.f, -1.f, 0.f),  Rgba8::WHITE, Vec2(1.f, 1.f)),
		Vertex(Vec3(-1.f, -1.f, 0.f), Rgba8::WHITE, Vec2(0.f, 1.f)),
		Vertex(Vec3(-1.f, 1.f, 0.f),  Rgba8::WHITE, Vec2(0.f, 0.f)),
		Vertex(Vec3(1.f, 1.f, 0.f),   Rgba8::WHITE, Vec2(1.f, 0.f)) 
	};
	m_screenQuadVBO = CreateVertexBuffer(6, sizeof(Vertex));
	CopyCPUToGPU(screenQuadVertices, sizeof(screenQuadVertices), m_screenQuadVBO);

	//Initial immediate VBO
	m_immediateUnlitVBO = CreateVertexBuffer(1, sizeof(Vertex));
	m_immediateUnlitIBO = CreateIndexBuffer(1);
	m_immediateLitVBO = CreateVertexBuffer(1, sizeof(Vertex_TBN));
	m_immediateLitIBO = CreateIndexBuffer(1);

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
	rasterizerDesc.MultisampleEnable = true;
	rasterizerDesc.AntialiasedLineEnable = true;

	hr = m_device->CreateRasterizerState(&rasterizerDesc, &m_rasterizerStates[(int)RasterizerMode::SOLID_CULL_NONE]);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create SOLID_CULL_NONE rasterizer state");
	}

	rasterizerDesc.CullMode = D3D11_CULL_BACK;
	hr = m_device->CreateRasterizerState(&rasterizerDesc, &m_rasterizerStates[(int)RasterizerMode::SOLID_CULL_BACK]);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create SOLID_CULL_BACK rasterizer state");
	}

	rasterizerDesc.CullMode = D3D11_CULL_FRONT;
	hr = m_device->CreateRasterizerState(&rasterizerDesc, &m_rasterizerStates[(int)RasterizerMode::SOLID_CULL_FRONT]);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create SOLID_CULL_FRONT rasterizer state");
	}

	rasterizerDesc.FillMode = D3D11_FILL_WIREFRAME;
	rasterizerDesc.CullMode = D3D11_CULL_NONE;
	hr = m_device->CreateRasterizerState(&rasterizerDesc, &m_rasterizerStates[(int)RasterizerMode::WIREFRAME_CULL_NONE]);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create WIREFRAME_CULL_NONE rasterizer state");
	}

	rasterizerDesc.CullMode = D3D11_CULL_BACK;
	hr = m_device->CreateRasterizerState(&rasterizerDesc, &m_rasterizerStates[(int)RasterizerMode::WIREFRAME_CULL_BACK]);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create WIREFRAME_CULL_BACK rasterizer state");
	}

	rasterizerDesc.DepthClipEnable = false;
	rasterizerDesc.FillMode = D3D11_FILL_SOLID;

	rasterizerDesc.CullMode = D3D11_CULL_FRONT;
	hr = m_device->CreateRasterizerState(&rasterizerDesc, &m_rasterizerStates[(int)RasterizerMode::SOLID_CULL_FRONT_ZFAIL]);

	rasterizerDesc.CullMode = D3D11_CULL_BACK;
	hr = m_device->CreateRasterizerState(&rasterizerDesc, &m_rasterizerStates[(int)RasterizerMode::SOLID_CULL_BACK_ZFAIL]);

	SetRasterizerMode(m_desiredRasterizerMode);

	//Constant buffers
	m_gameCBO = CreateConstantBuffer(sizeof(GameConstants));
	m_lightCBO = CreateConstantBuffer(sizeof(LightConstants));
	m_cameraCBO = CreateConstantBuffer(sizeof(CameraConstants));
	m_modelCBO = CreateConstantBuffer(sizeof(ModelConstants));
	m_postProcessingCBO = CreateConstantBuffer(sizeof(PostProcessingConstants));
	m_waveCBO = CreateConstantBuffer(sizeof(WaveConstants));

	//Set each blend mode states
	D3D11_BLEND_DESC blendDesc = {};
	blendDesc.RenderTarget[0].BlendEnable = TRUE;
	blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_ONE;
	blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_ZERO;
	blendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
	blendDesc.RenderTarget[0].SrcBlendAlpha = blendDesc.RenderTarget[0].SrcBlend;
	blendDesc.RenderTarget[0].DestBlendAlpha = blendDesc.RenderTarget[0].DestBlend;
	blendDesc.RenderTarget[0].BlendOpAlpha = blendDesc.RenderTarget[0].BlendOp;
	blendDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
	hr = m_device->CreateBlendState(
		&blendDesc,
		&m_blendStates[(int)(BlendMode::OPAQUE)]
	);
	if(!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create OPAQUE blend state");
	}

	blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
	blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
	hr = m_device->CreateBlendState(
		&blendDesc,
		&m_blendStates[(int)(BlendMode::ALPHA)]
	);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create ALPHA blend state");
	}

	blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_ONE;
	blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_ONE;
	hr = m_device->CreateBlendState(
		&blendDesc,
		&m_blendStates[(int)(BlendMode::ADDITIVE)]
	);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create ADDITIVE blend state");
	}

	blendDesc.RenderTarget[0].BlendEnable = FALSE;
	blendDesc.RenderTarget[0].RenderTargetWriteMask = 0;
	hr = m_device->CreateBlendState(
		&blendDesc,
		&m_blendStates[(int)(BlendMode::COLOR_DISABLE)]
	);

	SetBlendMode(m_desiredBlendMode);

	//Create default texture
	Image defaultWhiteImage(IntVec2(2, 2), Rgba8(255, 255, 255, 255));
	m_defaultWhiteTexture = CreateTextureFromImage(defaultWhiteImage);
	Image defaultBlackImage(IntVec2(2, 2), Rgba8(0, 0, 0, 255));
	m_defaultBlackTexture = CreateTextureFromImage(defaultBlackImage);
	BindTexture(m_defaultWhiteTexture);


	//Set each sampler state
	D3D11_SAMPLER_DESC samplerDesc = {};
	samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
	samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
	samplerDesc.MaxAnisotropy = 0;
	samplerDesc.MinLOD = 0;
	samplerDesc.MaxLOD = 0;
	hr = m_device->CreateSamplerState(&samplerDesc, &m_samplerStates[(int)(SamplerMode::POINT_CLAMP)]);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create POINT_CLAMP sampler state");
	}


	samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
	hr = m_device->CreateSamplerState(&samplerDesc, &m_samplerStates[(int)(SamplerMode::BILINEAR_CLAMP)]);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create BILINEAR_CLAMP sampler state");
	}

	samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
	samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
	samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
	hr = m_device->CreateSamplerState(&samplerDesc, &m_samplerStates[(int)(SamplerMode::BILINEAR_WRAP)]);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create BILINEAR_WRAP sampler state");
	}

	samplerDesc.Filter = D3D11_FILTER_ANISOTROPIC;
	samplerDesc.MaxAnisotropy = 8;
	samplerDesc.MinLOD = 0;
	samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;
	hr = m_device->CreateSamplerState(&samplerDesc, &m_samplerStates[(int)(SamplerMode::ANISOTROPIC_WARP)]);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create ANISOTROPIC_WARP sampler state");
	}

	samplerDesc.Filter = D3D11_FILTER_MIN_MAG_POINT_MIP_LINEAR;
	samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.MinLOD = 0;
	samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;
	hr = m_device->CreateSamplerState(&samplerDesc, &m_samplerStates[(int)(SamplerMode::POINT_CLAMP_MIP_LINEAR)]);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create POINT_MIP_LINEAR sampler state");
	}

	samplerDesc.Filter = D3D11_FILTER_COMPARISON_MIN_MAG_MIP_LINEAR;
	samplerDesc.ComparisonFunc = D3D11_COMPARISON_LESS_EQUAL;
	samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_BORDER;
	samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_BORDER;
	samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_BORDER;
	samplerDesc.BorderColor[0] = 1.0f;
	samplerDesc.BorderColor[1] = 1.0f;
	samplerDesc.BorderColor[2] = 1.0f;
	samplerDesc.BorderColor[3] = 1.0f;
	hr = m_device->CreateSamplerState(&samplerDesc, &m_samplerStates[(int)(SamplerMode::SHADOWMAP)]);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create SHADOWMAP sampler state");
	}

	for (int i = 0; i < (int)SamplerSlot::COUNT; i++) {
		m_desiredSamplerMode[(SamplerSlot)i] = SamplerMode::POINT_CLAMP;
	}

	//Create depth stencil texture and view
	D3D11_TEXTURE2D_DESC depthTextureDesc = {};
	depthTextureDesc.Width = g_engine->m_window->GetClientDimensions().x;
	depthTextureDesc.Height = g_engine->m_window->GetClientDimensions().y;
	depthTextureDesc.MipLevels = 1;
	depthTextureDesc.ArraySize = 1;
	depthTextureDesc.Usage = D3D11_USAGE_DEFAULT;
	depthTextureDesc.Format = DXGI_FORMAT_R24G8_TYPELESS;
	depthTextureDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL | D3D11_BIND_SHADER_RESOURCE;
	depthTextureDesc.SampleDesc.Count = m_config.m_msaaLevel;

	hr = m_device->CreateTexture2D(&depthTextureDesc, nullptr, &m_depthStencilTexture);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create depth stencil texture");
	}

	D3D11_DEPTH_STENCIL_VIEW_DESC dsvDesc = {};
	dsvDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
	dsvDesc.ViewDimension = (m_config.m_msaaLevel > 1) ? D3D11_DSV_DIMENSION_TEXTURE2DMS : D3D11_DSV_DIMENSION_TEXTURE2D;
	hr = m_device->CreateDepthStencilView(m_depthStencilTexture, &dsvDesc, &m_depthStencilDSV);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create depth stencil view");
	}

	D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
	srvDesc.Format = DXGI_FORMAT_R24_UNORM_X8_TYPELESS;
	srvDesc.ViewDimension = (m_config.m_msaaLevel > 1) ? D3D11_SRV_DIMENSION_TEXTURE2DMS : D3D11_SRV_DIMENSION_TEXTURE2D;
	srvDesc.Texture2D.MipLevels = 1;
	hr = m_device->CreateShaderResourceView(m_depthStencilTexture, &srvDesc, &m_depthStencilSRV);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create depth stencil shader resource view");
	}

	srvDesc.Format = DXGI_FORMAT_X24_TYPELESS_G8_UINT;
	srvDesc.ViewDimension = (m_config.m_msaaLevel > 1) ? D3D11_SRV_DIMENSION_TEXTURE2DMS : D3D11_SRV_DIMENSION_TEXTURE2D;
	srvDesc.Texture2D.MipLevels = 1;
	hr = m_device->CreateShaderResourceView(m_depthStencilTexture, &srvDesc, &m_writableDepthStencilSRV);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create stencil shader resource view");
	}

	//Create resolved depth texture and view for post processing use
	D3D11_TEXTURE2D_DESC resolvedDepthDesc = {};
	resolvedDepthDesc.Width = g_engine->m_window->GetClientDimensions().x;
	resolvedDepthDesc.Height = g_engine->m_window->GetClientDimensions().y;
	resolvedDepthDesc.MipLevels = 1;
	resolvedDepthDesc.ArraySize = 1;
	resolvedDepthDesc.Format = DXGI_FORMAT_R32_FLOAT;
	resolvedDepthDesc.SampleDesc.Count = 1;
	resolvedDepthDesc.Usage = D3D11_USAGE_DEFAULT;
	resolvedDepthDesc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;

	hr = m_device->CreateTexture2D(&resolvedDepthDesc, nullptr, &m_resolvedDepthTexture);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create resolved depth texture");
	}
	hr = m_device->CreateRenderTargetView(m_resolvedDepthTexture, nullptr, &m_resolvedDepthRTV);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create resolved depth RTV");
	}
	hr = m_device->CreateShaderResourceView(m_resolvedDepthTexture, nullptr, &m_resolvedDepthSRV);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create resolved depth SRV");
	}

	m_depthResolveShader = CreateShader("DepthResolve", depthResolveShaderSource);

	//Create depth stencil states
	D3D11_DEPTH_STENCIL_DESC depthStencilDesc = {};
	hr = m_device->CreateDepthStencilState(&depthStencilDesc, &m_depthStencilStates[(int)DepthMode::DISABLED]);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create depth stencil state: DISABLE");
	}
	depthStencilDesc.DepthEnable = true;
	depthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
	depthStencilDesc.DepthFunc = D3D11_COMPARISON_ALWAYS;
	hr = m_device->CreateDepthStencilState(&depthStencilDesc, &m_depthStencilStates[(int)DepthMode::READ_ONLY_ALWAYS]);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create depth stencil state: READ_ONLY_ALWAYS");
	}

	depthStencilDesc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
	hr = m_device->CreateDepthStencilState(&depthStencilDesc, &m_depthStencilStates[(int)DepthMode::READ_ONLY_LESS_EQUAL]);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create depth stencil state: READ_ONLY_LESS_EQUAL");
	}

	depthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
	hr = m_device->CreateDepthStencilState(&depthStencilDesc, &m_depthStencilStates[(int)DepthMode::READ_WRITE_LESS_EQUAL]);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create depth stencil state: READ_WRITE_LESS_EQUAL");
	}

	depthStencilDesc.StencilReadMask = 0xFF;
	depthStencilDesc.StencilWriteMask = 0xFF;

	depthStencilDesc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
	depthStencilDesc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
	depthStencilDesc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
	depthStencilDesc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;

	depthStencilDesc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
	depthStencilDesc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
	depthStencilDesc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
	depthStencilDesc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;

	depthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
	depthStencilDesc.DepthFunc = D3D11_COMPARISON_LESS;
	depthStencilDesc.StencilEnable = true;

	depthStencilDesc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_INCR;
	m_device->CreateDepthStencilState(&depthStencilDesc, &m_depthStencilStates[(int)DepthMode::Z_FAIL_INCREMENT]);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create depth stencil state: Z_FAIL_INCREMENT");
	}

	depthStencilDesc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
	depthStencilDesc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_DECR;
	m_device->CreateDepthStencilState(&depthStencilDesc, &m_depthStencilStates[(int)DepthMode::Z_FAIL_DECREMENT]);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create depth stencil state: Z_FAIL_DECREMENT");
	}


	SetDepthMode(m_desiredDepthMode);

	//Create MSAA render target texture and view
	D3D11_TEXTURE2D_DESC msaaDesc = {};
	msaaDesc.Width = g_engine->m_window->GetClientDimensions().x;
	msaaDesc.Height = g_engine->m_window->GetClientDimensions().y;
	msaaDesc.MipLevels = 1;
	msaaDesc.ArraySize = 1;
	msaaDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	msaaDesc.SampleDesc.Count = m_config.m_msaaLevel;      //4x MSAA
	msaaDesc.SampleDesc.Quality = 0;
	msaaDesc.Usage = D3D11_USAGE_DEFAULT;
	msaaDesc.BindFlags = D3D11_BIND_RENDER_TARGET;

	hr = m_device->CreateTexture2D(&msaaDesc, nullptr, &m_msaaRenderTargetTexture);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create msaa render target texture");
	}
	hr = m_device->CreateRenderTargetView(m_msaaRenderTargetTexture, nullptr, &m_msaaRTV);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create msaa render target view");
	}

	//Create MSAA Normal render target texture and view
	D3D11_TEXTURE2D_DESC msaaNormalDesc = {};
	msaaNormalDesc.Width = g_engine->m_window->GetClientDimensions().x;
	msaaNormalDesc.Height = g_engine->m_window->GetClientDimensions().y;
	msaaNormalDesc.MipLevels = 1;
	msaaNormalDesc.ArraySize = 1;
	msaaNormalDesc.Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
	msaaNormalDesc.SampleDesc.Count = m_config.m_msaaLevel;
	msaaNormalDesc.SampleDesc.Quality = 0;
	msaaNormalDesc.Usage = D3D11_USAGE_DEFAULT;
	msaaNormalDesc.BindFlags = D3D11_BIND_RENDER_TARGET;

	hr = m_device->CreateTexture2D(&msaaNormalDesc, nullptr, &m_msaaNormalTexture);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create msaa normal texture");
	}
	hr = m_device->CreateRenderTargetView(m_msaaNormalTexture, nullptr, &m_msaaNormalRTV);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create msaa normal render target view");
	}

	//Create shadow map render target texture and view
	D3D11_TEXTURE2D_DESC shadowDesc = {};
	shadowDesc.Width = 2048;
	shadowDesc.Height = 2048;
	shadowDesc.MipLevels = 1;
	shadowDesc.ArraySize = 1;
	shadowDesc.Format = DXGI_FORMAT_R32_TYPELESS;
	shadowDesc.SampleDesc.Count = 1;
	shadowDesc.Usage = D3D11_USAGE_DEFAULT;
	shadowDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL | D3D11_BIND_SHADER_RESOURCE;

	hr = m_device->CreateTexture2D(&shadowDesc, nullptr, &m_sunShadowMapTexture);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create sun shadow map texture");
	}

	dsvDesc.Format = DXGI_FORMAT_D32_FLOAT;
	dsvDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
	hr = m_device->CreateDepthStencilView(m_sunShadowMapTexture, &dsvDesc, &m_sunShadowMapDSV);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create sun shadow map depth stencil view");
	}


	srvDesc.Format = DXGI_FORMAT_R32_FLOAT;
	srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
	srvDesc.Texture2D.MipLevels = 1;
	hr = m_device->CreateShaderResourceView(m_sunShadowMapTexture, &srvDesc, &m_sunShadowMapSRV);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create sun shadow map shader resource view");
	}

	//Create dummy normal texture and view (used when rendering objects without normals to the normal buffer)
	D3D11_TEXTURE2D_DESC dummyDesc = {};
	dummyDesc.Width = g_engine->m_window->GetClientDimensions().x;
	dummyDesc.Height = g_engine->m_window->GetClientDimensions().y;
	dummyDesc.MipLevels = 1;
	dummyDesc.ArraySize = 1;
	dummyDesc.Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
	dummyDesc.SampleDesc.Count = 1; 
	dummyDesc.Usage = D3D11_USAGE_DEFAULT;
	dummyDesc.BindFlags = D3D11_BIND_RENDER_TARGET;

	m_device->CreateTexture2D(&dummyDesc, nullptr, &m_dummyNormalTexture);
	m_device->CreateRenderTargetView(m_dummyNormalTexture, nullptr, &m_dummyNormalRTV);

	//Create Ping-Pong Textures and views for post-processing
	IntVec2 clientDims = g_engine->m_window->GetClientDimensions();

	D3D11_TEXTURE2D_DESC ppDesc = {};
	ppDesc.Width = clientDims.x;
	ppDesc.Height = clientDims.y;
	ppDesc.MipLevels = 1;
	ppDesc.ArraySize = 1;
	ppDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	ppDesc.SampleDesc.Count = 1;
	ppDesc.Usage = D3D11_USAGE_DEFAULT;
	ppDesc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;

	hr = m_device->CreateTexture2D(&ppDesc, nullptr, &m_originalSceneTexture);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create original scene texture");
	}
	hr = m_device->CreateShaderResourceView(m_originalSceneTexture, nullptr, &m_originalSceneSRV);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create original scene shader resource view");
	}

	D3D11_TEXTURE2D_DESC normalDesc = {};
	normalDesc.Width = clientDims.x;
	normalDesc.Height = clientDims.y;
	normalDesc.MipLevels = 1;
	normalDesc.ArraySize = 1;
	normalDesc.Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
	normalDesc.SampleDesc.Count = 1;
	normalDesc.Usage = D3D11_USAGE_DEFAULT;
	normalDesc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;

	hr = m_device->CreateTexture2D(&normalDesc, nullptr, &m_originalSceneNormal);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create original scene normal texture");
	}
	hr = m_device->CreateShaderResourceView(m_originalSceneNormal, nullptr, &m_originalSceneNormalSRV);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create original scene normal shader resource view");
	}

	for (int i = 0; i < 2; ++i) {
		hr = m_device->CreateTexture2D(&ppDesc, nullptr, &m_pingPongTextures[i]);
		if (!SUCCEEDED(hr)) ERROR_AND_DIE(Stringf("Failed to create #%d ping-pong texture", i));

		hr = m_device->CreateRenderTargetView(m_pingPongTextures[i], nullptr, &m_pingPongRTVs[i]);
		if (!SUCCEEDED(hr)) ERROR_AND_DIE(Stringf("Failed to create #%d ping-pong render target view", i));

		hr = m_device->CreateShaderResourceView(m_pingPongTextures[i], nullptr, &m_pingPongSRVs[i]);
		if (!SUCCEEDED(hr)) ERROR_AND_DIE(Stringf("Failed to create #%d ping-pong shader resource view", i));
	}
}

//-----------------------------------------------------------------------------------------------
void Renderer::Shutdown()
{
	//Remove ping-pong render target textures, views, and SRVs
	DX_SAFE_RELEASE(m_originalSceneTexture);
	m_originalSceneTexture = nullptr;
	DX_SAFE_RELEASE(m_originalSceneSRV);
	m_originalSceneSRV = nullptr;
	DX_SAFE_RELEASE(m_originalSceneNormal);
	m_originalSceneNormal = nullptr;
	DX_SAFE_RELEASE(m_originalSceneNormalSRV);
	m_originalSceneNormalSRV = nullptr;
	for (int i = 0; i < 2; ++i) {
		DX_SAFE_RELEASE(m_pingPongTextures[i]);
		m_pingPongTextures[i] = nullptr;
		DX_SAFE_RELEASE(m_pingPongRTVs[i]);
		m_pingPongRTVs[i] = nullptr;
		DX_SAFE_RELEASE(m_pingPongSRVs[i]);
		m_pingPongSRVs[i] = nullptr;
	}

	//Remove shadow map render target texture, view, and SRV
	DX_SAFE_RELEASE(m_sunShadowMapTexture);
	m_sunShadowMapTexture = nullptr;
	DX_SAFE_RELEASE(m_sunShadowMapDSV);
	m_sunShadowMapDSV = nullptr;
	DX_SAFE_RELEASE(m_sunShadowMapSRV);
	m_sunShadowMapSRV = nullptr;

	//Remove dummy normal texture and view
	DX_SAFE_RELEASE(m_dummyNormalTexture);
	m_dummyNormalTexture = nullptr;
	DX_SAFE_RELEASE(m_dummyNormalRTV);
	m_dummyNormalRTV = nullptr;

	//Remove MSAA normal render target texture and view
	DX_SAFE_RELEASE(m_msaaNormalTexture);
	m_msaaNormalTexture = nullptr;
	DX_SAFE_RELEASE(m_msaaNormalRTV);
	m_msaaNormalRTV = nullptr;

	//Remove MSAA render target texture and view
	DX_SAFE_RELEASE(m_msaaRenderTargetTexture);
	m_msaaRenderTargetTexture = nullptr;
	DX_SAFE_RELEASE(m_msaaRTV);
	m_msaaRTV = nullptr;

	//Remove depth texture and view
	DX_SAFE_RELEASE(m_depthStencilTexture);
	m_depthStencilTexture = nullptr;
	DX_SAFE_RELEASE(m_depthStencilDSV);
	m_depthStencilDSV = nullptr;
	DX_SAFE_RELEASE(m_depthStencilSRV);
	m_depthStencilSRV = nullptr;
	DX_SAFE_RELEASE(m_writableDepthStencilSRV);
	m_writableDepthStencilSRV = nullptr;

	//Remove depth resolve texture and view
	DX_SAFE_RELEASE(m_resolvedDepthTexture);
	m_resolvedDepthTexture = nullptr;
	DX_SAFE_RELEASE(m_resolvedDepthSRV);
	m_resolvedDepthSRV = nullptr;
	DX_SAFE_RELEASE(m_resolvedDepthRTV);
	m_resolvedDepthRTV = nullptr;


	// Unbind and flush GPU state first so context doesn't hold references
	if (m_deviceContext) {
		m_deviceContext->ClearState();
		m_deviceContext->Flush();
	}

	// Release blend states
	for (int i = 0; i < (int)BlendMode::COUNT; i++) {
		DX_SAFE_RELEASE(m_blendStates[i]);
		m_blendStates[i] = nullptr;
	}
	m_blendState = nullptr;

	// Release sampler states
	for (int i = 0; i < (int)SamplerMode::COUNT; i++) {
		DX_SAFE_RELEASE(m_samplerStates[i]);
		m_samplerStates[i] = nullptr;
	}

	// Release rasterizer state
	for (int i = 0; i < (int)RasterizerMode::COUNT; i++) {
		DX_SAFE_RELEASE(m_rasterizerStates[i]);
		m_rasterizerStates[i] = nullptr;
	}
	m_rasterizerState = nullptr;

	//Release depth stencil state
	for (int i = 0; i < (int)DepthMode::COUNT; i++) {
		DX_SAFE_RELEASE(m_depthStencilStates[i]);
		m_depthStencilStates[i] = nullptr;
	}
	m_depthStencilState = nullptr;

	// Release render target view
	DX_SAFE_RELEASE(m_renderTargetView);

	// Release textures (and their SRVs)
	bool defaultWhiteTextureWasInList = false;
	bool defaultBlackTextureWasInList = false;
	for (Texture* tex : m_loadedTextures) {
		if (tex) {
			if (tex == m_defaultWhiteTexture) {
				defaultWhiteTextureWasInList = true;
			}
			if (tex == m_defaultBlackTexture) {
				defaultBlackTextureWasInList = true;
			}
			DX_SAFE_RELEASE(tex->m_shaderResourceView);
			DX_SAFE_RELEASE(tex->m_texture);
			delete tex;
		}
	}
	m_loadedTextures.clear();
	for (Texture3D* tex : m_loadedTexture3Ds) {
		if (tex) {
			DX_SAFE_RELEASE(tex->m_shaderResourceView);
			DX_SAFE_RELEASE(tex->m_texture);
			delete tex;
		}
	}
	m_loadedTexture3Ds.clear();

	// If default texture wasn't part of the list, release it now.
	// If it was in the list, it has already been deleted above — avoid double-delete.
	if (m_defaultWhiteTexture && !defaultWhiteTextureWasInList) {
		DX_SAFE_RELEASE(m_defaultWhiteTexture->m_shaderResourceView);
		DX_SAFE_RELEASE(m_defaultWhiteTexture->m_texture);
		delete m_defaultWhiteTexture;
	}
	m_defaultWhiteTexture = nullptr;

	if (m_defaultBlackTexture && !defaultBlackTextureWasInList) {
		DX_SAFE_RELEASE(m_defaultBlackTexture->m_shaderResourceView);
		DX_SAFE_RELEASE(m_defaultBlackTexture->m_texture);
		delete m_defaultBlackTexture;
	}
	m_defaultBlackTexture = nullptr;

	// Release shaders (vertex/pixel/input layout) and delete Shader wrappers
	for (Shader* sh : m_loadedShaders) {
		if (sh) {
			DX_SAFE_RELEASE(sh->m_inputLayout);
			DX_SAFE_RELEASE(sh->m_vertexShader);
			DX_SAFE_RELEASE(sh->m_pixelShader);
			delete sh;
		}
	}
	m_loadedShaders.clear();
	m_currentShader = nullptr;
	m_defaultPostProcessShader = nullptr;
	m_defaultShader = nullptr;

	// Release constant buffers
	if (m_gameCBO) {
		DX_SAFE_RELEASE(m_gameCBO->m_buffer);
		delete m_gameCBO;
		m_gameCBO = nullptr;
	}
	if (m_lightCBO) {
		DX_SAFE_RELEASE(m_lightCBO->m_buffer);
		delete m_lightCBO;
		m_lightCBO = nullptr;
	}
	if (m_cameraCBO) {
		DX_SAFE_RELEASE(m_cameraCBO->m_buffer);
		delete m_cameraCBO;
		m_cameraCBO = nullptr;
	}
	if (m_modelCBO) {
		DX_SAFE_RELEASE(m_modelCBO->m_buffer);
		delete m_modelCBO;
		m_modelCBO = nullptr;
	}
	if (m_postProcessingCBO) {
		DX_SAFE_RELEASE(m_postProcessingCBO->m_buffer);
		delete m_postProcessingCBO;
		m_postProcessingCBO = nullptr;
	}
	if (m_waveCBO) {
		DX_SAFE_RELEASE(m_waveCBO->m_buffer);
		delete m_waveCBO;
		m_waveCBO = nullptr;
	}

	// Delete immediate vertex buffer (assumes VertexBuffer destructor releases its ID3D11Buffer)
	delete m_immediateUnlitVBO;
	m_immediateUnlitVBO = nullptr;

	delete m_immediateUnlitIBO;
	m_immediateUnlitIBO = nullptr;

	delete m_immediateLitVBO;
	m_immediateLitVBO = nullptr;

	delete m_immediateLitIBO;
	m_immediateLitIBO = nullptr;

	// Delete screen quad vertex buffer
	delete m_screenQuadVBO;
	m_screenQuadVBO = nullptr;

	// Release fonts (which likely wrap textures/sprites)
	for (BitmapFont* f : m_loadedFonts) {
		delete f;
	}
	m_loadedFonts.clear();

	// Release other D3D objects
	DX_SAFE_RELEASE(m_swapChain);

	// Release device context then device
	DX_SAFE_RELEASE(m_deviceContext);
	DX_SAFE_RELEASE(m_device);

#if defined(ENGINE_DEBUG_RENDER)
	// Report remaining live objects (should be none if release succeeded)
	if (m_dxgiDebug) {
		((IDXGIDebug*)m_dxgiDebug)->ReportLiveObjects(
			DXGI_DEBUG_ALL,
			(DXGI_DEBUG_RLO_FLAGS)(DXGI_DEBUG_RLO_DETAIL | DXGI_DEBUG_RLO_IGNORE_INTERNAL)
		);

		((IDXGIDebug*)m_dxgiDebug)->Release();
		m_dxgiDebug = nullptr;
	}

	if (m_dxgiDebugModule) {
		::FreeLibrary((HMODULE)m_dxgiDebugModule);
		m_dxgiDebugModule = nullptr;
	}
#endif
}

//-----------------------------------------------------------------------------------------------
void Renderer::BeginFrame()
{
	ClearScreen(Rgba8(255, 0, 255, 255));
	ID3D11RenderTargetView* rtvs[] = { m_msaaRTV, m_msaaNormalRTV };
	m_deviceContext->OMSetRenderTargets(2, rtvs, m_depthStencilDSV);
}

//-----------------------------------------------------------------------------------------------
void Renderer::EndFrame()
{
	HRESULT hr;
	//Present
	hr = m_swapChain->Present(0, 0); //1-> V-sync
	if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET) {
		ERROR_AND_DIE("Device has been lost, application will now terminate.");
	}
}

//-----------------------------------------------------------------------------------------------
void Renderer::ClearScreen(Rgba8 const& clearColor)
{
	ID3D11RenderTargetView* rtvs[] = { m_msaaRTV, m_msaaNormalRTV };
	m_deviceContext->OMSetRenderTargets(2, rtvs, m_depthStencilDSV);

	float colorAsFloats[4];
	clearColor.GetAsFloats(colorAsFloats);
	m_deviceContext->ClearRenderTargetView(m_msaaRTV, colorAsFloats);

	float clearNormal[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
	m_deviceContext->ClearRenderTargetView(m_msaaNormalRTV, clearNormal);

	m_deviceContext->ClearDepthStencilView(m_depthStencilDSV, D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.f, 0);

	ResolveSceneToBackBuffer();
}

//-----------------------------------------------------------------------------------------------
void Renderer::BeginShadowCamera(Camera const& shadowCamera) {
	ID3D11ShaderResourceView* nullSRV = nullptr;
	m_deviceContext->PSSetShaderResources((UINT)TextureSlot::SHADOWMAP, 1, &nullSRV);

	D3D11_VIEWPORT viewport = {};
	viewport.TopLeftX = 0.f;
	viewport.TopLeftY = 0.f;
	viewport.Width = 2048.f;
	viewport.Height = 2048.f;
	viewport.MinDepth = 0.f;
	viewport.MaxDepth = 1.f;

	m_deviceContext->OMSetRenderTargets(0, nullptr, m_sunShadowMapDSV);
	m_deviceContext->ClearDepthStencilView(m_sunShadowMapDSV, D3D11_CLEAR_DEPTH, 1.0f, 0);
	m_deviceContext->RSSetViewports(1, &viewport);

	Vec2 screenDims((float)g_engine->m_window->GetClientDimensions().x, (float)g_engine->m_window->GetClientDimensions().y);
	AABB2 vp = shadowCamera.GetViewPort();
	Vec4 vpBoundsUV(vp.m_mins.x / screenDims.x, vp.m_mins.y / screenDims.y, vp.m_maxs.x / screenDims.x, vp.m_maxs.y / screenDims.y);

	CameraConstants cameraConstants;
	cameraConstants.WorldToCameraTransform = shadowCamera.GetWorldToCameraTransform();
	cameraConstants.CameraToRendererTransform = shadowCamera.GetCameraToRendererTransform();
	cameraConstants.RendererToClipTransform = shadowCamera.GetRendererToClipTransform();
	cameraConstants.CameraWorldPosition = shadowCamera.GetPosition();
	cameraConstants.ViewportBoundsUV = vpBoundsUV;

	CopyCPUToGPU(&cameraConstants, sizeof(CameraConstants), m_cameraCBO);
	BindConstantBuffer(cameraConstantsSlot, m_cameraCBO);

	SetModelConstants(Mat44(), Rgba8::WHITE);
}

//-----------------------------------------------------------------------------------------------
void Renderer::EndShadowCamera([[maybe_unused]] Camera const& shadowCamera) {
}

//-----------------------------------------------------------------------------------------------
void Renderer::BeginCamera(Camera const& camera, bool isUICamera)
{
	//glLoadIdentity();
	//Vec2 leftBottom = camera.GetOrthoBottomLeft();
	//Vec2 rightTop = camera.GetOrthoTopRight();
	//glOrtho(leftBottom.x, rightTop.x, leftBottom.y, rightTop.y, 0.f, 1.f);

	if (isUICamera) {
		ID3D11RenderTargetView* rtvs[] = { m_renderTargetView, m_dummyNormalRTV };
		m_deviceContext->OMSetRenderTargets(2, rtvs, nullptr);
	}
	else {
		ID3D11RenderTargetView* rtvs[] = { m_msaaRTV, m_msaaNormalRTV };
		m_deviceContext->OMSetRenderTargets(2, rtvs, m_depthStencilDSV);
	}
	//Set viewport
	AABB2 cameraViewPort = camera.GetViewPort();
	D3D11_VIEWPORT viewport = {};
	viewport.TopLeftX = cameraViewPort.m_mins.x;
	viewport.TopLeftY = cameraViewPort.m_mins.y;
	viewport.Width = cameraViewPort.GetDimensions().x;
	viewport.Height = cameraViewPort.GetDimensions().y;
	viewport.MinDepth = 0.f;
	viewport.MaxDepth = 1.f;

	m_deviceContext->RSSetViewports(1, &viewport);

	Vec2 screenDims((float)g_engine->m_window->GetClientDimensions().x, (float)g_engine->m_window->GetClientDimensions().y);
	AABB2 vp = camera.GetViewPort();
	Vec4 vpBoundsUV(vp.m_mins.x / screenDims.x, vp.m_mins.y / screenDims.y, vp.m_maxs.x / screenDims.x, vp.m_maxs.y / screenDims.y);

	CameraConstants cameraConstants;
	if (camera.GetCameraMode() == CameraMode::PERSPERCTIVE) {
		SetRasterizerMode(RasterizerMode::SOLID_CULL_BACK);
		cameraConstants.WorldToCameraTransform = camera.GetWorldToCameraTransform();
		cameraConstants.CameraToRendererTransform = camera.GetCameraToRendererTransform();
	}
	else if (camera.GetCameraMode() == CameraMode::ORTHOGRAPHIC) {
		SetRasterizerMode(RasterizerMode::SOLID_CULL_NONE);
	}
	cameraConstants.RendererToClipTransform = camera.GetRendererToClipTransform();
	cameraConstants.CameraWorldPosition = camera.GetPosition();
	cameraConstants.ViewportBoundsUV = vpBoundsUV;
	cameraConstants.CameraNear = camera.GetPerspNear();
	cameraConstants.CameraFar = camera.GetPerspFar();

	CopyCPUToGPU(&cameraConstants, sizeof(CameraConstants), m_cameraCBO);
	BindConstantBuffer(cameraConstantsSlot, m_cameraCBO);

	SetModelConstants(Mat44(), Rgba8::WHITE);
}

//-----------------------------------------------------------------------------------------------
void Renderer::EndCamera([[maybe_unused]] Camera const& camera, bool isEndRenderScene)
{
	if (isEndRenderScene) {
		ResolveSceneToBackBuffer();
	}
}

//-----------------------------------------------------------------------------------------------
/*OpenGl version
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
void Renderer::DrawVertexArray(int numVertexes, Vertex const* vertexes, int numIndexes, unsigned int const* indexes, Shader* shader, bool bindVertex, bool bindPixel)
{
	BindShader(shader, bindVertex, bindPixel);
	
	if (numVertexes > 0 && vertexes != nullptr && indexes == nullptr) {
		CopyCPUToGPU(
			vertexes,
			numVertexes*sizeof(Vertex),
			m_immediateUnlitVBO
		);
		BindVertexBuffer(m_immediateUnlitVBO);
		DrawVertexBuffer(m_immediateUnlitVBO, numVertexes);
	}
	else if (numVertexes > 0 && vertexes != nullptr && numIndexes > 0 && indexes != nullptr) {
		CopyCPUToGPU(
			vertexes,
			numVertexes * sizeof(Vertex),
			m_immediateUnlitVBO
		);
		BindVertexBuffer(m_immediateUnlitVBO);
		CopyCPUToGPU(
			indexes,
			numIndexes * sizeof(unsigned int),
			m_immediateUnlitIBO
		);
		BindIndexBuffer(m_immediateUnlitIBO);
		DrawIndexedVertexBuffer(
			m_immediateUnlitVBO,
			m_immediateUnlitIBO,
			numIndexes
		);
	}
}

//-----------------------------------------------------------------------------------------------
void Renderer::DrawVertexArray(int numVertexes, Vertex_TBN const* vertexes, int numIndexes, unsigned int const* indexes, Shader* shader, bool bindVertex, bool bindPixel) {
	BindShader(shader, bindVertex, bindPixel);
	if (numVertexes > 0 && vertexes != nullptr && indexes == nullptr) {
		CopyCPUToGPU(
			vertexes,
			numVertexes * sizeof(Vertex_TBN),
			m_immediateLitVBO
		);
		BindVertexBuffer(m_immediateLitVBO);
		DrawVertexBuffer(m_immediateLitVBO, numVertexes);
	}
	else if (numVertexes > 0 && vertexes != nullptr && numIndexes > 0 && indexes != nullptr) {
		CopyCPUToGPU(
			vertexes,
			numVertexes * sizeof(Vertex_TBN),
			m_immediateLitVBO
		);
		BindVertexBuffer(m_immediateLitVBO);
		CopyCPUToGPU(
			indexes,
			numIndexes * sizeof(unsigned int),
			m_immediateLitIBO
		);
		BindIndexBuffer(m_immediateLitIBO);
		DrawIndexedVertexBuffer(
			m_immediateLitVBO,
			m_immediateLitIBO,
			numIndexes
		);
	}
}

//-----------------------------------------------------------------------------------------------
void Renderer::DrawVertexArray(std::vector<Vertex> const& verts, Shader* shader, bool bindVertex, bool bindPixel) {
	DrawVertexArray(static_cast<int>(verts.size()), verts.data(), 0, nullptr, shader, bindVertex, bindPixel);
}

//-----------------------------------------------------------------------------------------------
void Renderer::DrawVertexArray(std::vector<Vertex> const& verts, std::vector<unsigned int> const& indexes, Shader* shader, bool bindVertex, bool bindPixel) {
	DrawVertexArray(static_cast<int>(verts.size()), verts.data(), static_cast<int>(indexes.size()), indexes.data(), shader, bindVertex, bindPixel);
}

//-----------------------------------------------------------------------------------------------
void Renderer::DrawVertexArray(std::vector<Vertex_TBN> const& verts, Shader* shader, bool bindVertex, bool bindPixel) {
	DrawVertexArray(static_cast<int>(verts.size()), verts.data(), 0, nullptr, shader, bindVertex, bindPixel);
}

//-----------------------------------------------------------------------------------------------
void Renderer::DrawVertexArray(std::vector<Vertex_TBN> const& verts, std::vector<unsigned int> const& indexes, Shader* shader, bool bindVertex, bool bindPixel) {
	DrawVertexArray(static_cast<int>(verts.size()), verts.data(), static_cast<int>(indexes.size()), indexes.data(), shader, bindVertex, bindPixel);
}

//-----------------------------------------------------------------------------------------------
void Renderer::DrawVertexBuffer(VertexBuffer* vbo, int vertexCount)
{
	SetStatesIfChanged();

	BindVertexBuffer(vbo);
	m_deviceContext->Draw(vertexCount, 0);
}

//-----------------------------------------------------------------------------------------------
void Renderer::DrawIndexedVertexBuffer(VertexBuffer* vbo, IndexBuffer* ibo, unsigned int indexCount)
{
	SetStatesIfChanged();
	BindVertexBuffer(vbo);
	BindIndexBuffer(ibo);
	m_deviceContext->DrawIndexed(indexCount, 0, 0);
}

//-----------------------------------------------------------------------------------------------
Texture* Renderer::GetTextureForFileName(char const* imageFilePath) {
	for (int i = 0; i < (int)m_loadedTextures.size(); i++) {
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
Texture* Renderer::CreateTextureFromImage(Image const& image) {
	Texture* newTexture = new Texture();
	newTexture->m_name = image.GetImageFilePath();
	newTexture->m_dimensions = image.GetDimentions();

	/*OpenGL version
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
	*/

	//DX11 version
	D3D11_TEXTURE2D_DESC textureDesc = {};
	textureDesc.Width = image.GetDimentions().x;
	textureDesc.Height = image.GetDimentions().y;
	textureDesc.MipLevels = 0;
	textureDesc.ArraySize = 1;
	textureDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	textureDesc.SampleDesc.Count = 1;
	textureDesc.Usage = D3D11_USAGE_DEFAULT;
	textureDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET;;
	textureDesc.CPUAccessFlags = 0;
	textureDesc.MiscFlags = D3D11_RESOURCE_MISC_GENERATE_MIPS;

	HRESULT hr = m_device->CreateTexture2D(&textureDesc, nullptr, &newTexture->m_texture);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE(Stringf("Failed to create texture for mipmaps at %s", image.GetImageFilePath().c_str()));
	}
	m_deviceContext->UpdateSubresource(
		newTexture->m_texture,
		0, // write to level 0 mipmap
		nullptr,
		image.GetRawData(),
		image.GetDimentions().x * sizeof(Rgba8),
		0
	);

	D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
	srvDesc.Format = textureDesc.Format;
	srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
	srvDesc.Texture2D.MostDetailedMip = 0;
	srvDesc.Texture2D.MipLevels = (UINT) - 1;

	hr = m_device->CreateShaderResourceView(newTexture->m_texture, &srvDesc, &newTexture->m_shaderResourceView);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE(Stringf("Failed to create SRV for %s", image.GetImageFilePath().c_str()));
	}
	
	//Auto-generate mipmaps
	m_deviceContext->GenerateMips(newTexture->m_shaderResourceView);

	m_loadedTextures.push_back(newTexture);
	return newTexture;
}

//------------------------------------------------------------------------------------------------
Texture* Renderer::CreateTextureFromFile(char const* imageFilePath)
{
	Image image(imageFilePath);
	return CreateTextureFromImage(image);
}


//-----------------------------------------------------------------------------------------------
void Renderer::BindTexture(Texture* texture, TextureSlot slot)
{
	if (texture)
	{
		/* OpenGL version
		glEnable(GL_TEXTURE_2D);
		glBindTexture(GL_TEXTURE_2D, texture->m_textureID);
		*/
		switch (slot) {
		case TextureSlot::DIFFUSE_SCREEN:
			m_deviceContext->PSSetShaderResources(0, 1, &texture->m_shaderResourceView);
			break;
		case TextureSlot::NORMAL_ORIGINALSCREEN:
			m_deviceContext->PSSetShaderResources(1, 1, &texture->m_shaderResourceView);
			break;
		case TextureSlot::AO_SCREENDEPTH:
			m_deviceContext->PSSetShaderResources(2, 1, &texture->m_shaderResourceView);
			break;
		case TextureSlot::PARALLAX_SCREENNORMAL:
			m_deviceContext->PSSetShaderResources(3, 1, &texture->m_shaderResourceView);
			break;
		case TextureSlot::ROUGHNESS_SCREENDEPTHSTENCIL:
			m_deviceContext->PSSetShaderResources(4, 1, &texture->m_shaderResourceView);
			break;
		case TextureSlot::METALLIC:
			m_deviceContext->PSSetShaderResources(5, 1, &texture->m_shaderResourceView);
			break;
		case TextureSlot::SHADOWMAP:
			m_deviceContext->PSSetShaderResources(6, 1, &m_sunShadowMapSRV);
			break;
		case TextureSlot::EMISSIVE:
			m_deviceContext->PSSetShaderResources(7, 1, &texture->m_shaderResourceView);
			break;
		default:
			ERROR_AND_DIE(Stringf("Unknown / unsupported texture slot #%i", slot));
			break;
		}
	}
	else
	{
		//glDisable(GL_TEXTURE_2D);
		switch (slot) {
		case TextureSlot::DIFFUSE_SCREEN:
			m_deviceContext->PSSetShaderResources(0, 1, &m_defaultWhiteTexture->m_shaderResourceView);
			break;										
		case TextureSlot::NORMAL_ORIGINALSCREEN:						
			m_deviceContext->PSSetShaderResources(1, 1, &m_defaultWhiteTexture->m_shaderResourceView);
			break;										
		case TextureSlot::AO_SCREENDEPTH:							
			m_deviceContext->PSSetShaderResources(2, 1, &m_defaultWhiteTexture->m_shaderResourceView);
			break;
		case TextureSlot::PARALLAX_SCREENNORMAL:					
			m_deviceContext->PSSetShaderResources(3, 1, &m_defaultBlackTexture->m_shaderResourceView);
			break;
		case TextureSlot::ROUGHNESS_SCREENDEPTHSTENCIL:					
			m_deviceContext->PSSetShaderResources(4, 1, &m_defaultBlackTexture->m_shaderResourceView);
			break;
		case TextureSlot::METALLIC:						
			m_deviceContext->PSSetShaderResources(5, 1, &m_defaultBlackTexture->m_shaderResourceView);
			break;
		case TextureSlot::SHADOWMAP:
			m_deviceContext->PSSetShaderResources(6, 1, &m_sunShadowMapSRV);
			break;
		case TextureSlot::EMISSIVE:
			m_deviceContext->PSSetShaderResources(7, 1, &m_defaultBlackTexture->m_shaderResourceView);
			break;
		default:
			ERROR_AND_DIE(Stringf("Unknown / unsupported texture slot #%i", slot));
			break;
		}
	}
}

//-----------------------------------------------------------------------------------------------
Texture3D* Renderer::CreateTexture3DFromData(char const* name, int width, int height, int depth, const void* data)
{
	for (int i = 0; i < (int)m_loadedTexture3Ds.size(); i++) {
		if (m_loadedTexture3Ds[i]->m_name._Equal(name)) {
			return m_loadedTexture3Ds[i];
		}
	}

	Texture3D* newTexture = new Texture3D();
	newTexture->m_name = name;
	newTexture->m_dimensions = IntVec3(width, height, depth);

	D3D11_TEXTURE3D_DESC desc = {};
	desc.Width = width;
	desc.Height = height;
	desc.Depth = depth;
	desc.MipLevels = 1;
	desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	desc.Usage = D3D11_USAGE_DEFAULT;
	desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
	desc.CPUAccessFlags = 0;
	desc.MiscFlags = 0;

	D3D11_SUBRESOURCE_DATA initData = {};
	initData.pSysMem = data;
	initData.SysMemPitch = width * 4 * sizeof(unsigned char);
	initData.SysMemSlicePitch = width * height * 4 * sizeof(unsigned char);

	HRESULT hr = m_device->CreateTexture3D(&desc, &initData, &newTexture->m_texture);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create 3D Texture!");
	}

	D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
	srvDesc.Format = desc.Format;
	srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE3D;
	srvDesc.Texture3D.MostDetailedMip = 0;
	srvDesc.Texture3D.MipLevels = 1;

	hr = m_device->CreateShaderResourceView(newTexture->m_texture, &srvDesc, &newTexture->m_shaderResourceView);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create SRV for 3D Texture!");
	}

	m_loadedTexture3Ds.push_back(newTexture);

	return newTexture;
}

//-----------------------------------------------------------------------------------------------
void Renderer::BindTexture3D(Texture3D* texture, TextureSlot slot)
{
	m_deviceContext->PSSetShaderResources((UINT)slot, 1, &texture->m_shaderResourceView);
}

//-----------------------------------------------------------------------------------------------
BitmapFont* Renderer::GetFontForFileName(char const* bitmapFontFilePathWithNoExtension) {
	for (int i = 0; i < (int)m_loadedFonts.size(); i++) {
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
	/*OpenGL version
	switch (blendMode)
	{
	case BlendMode::OPAQUE:
		glBlendFunc(GL_ONE, GL_ZERO);
		break;
	case BlendMode::ALPHA:
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		break;
	case BlendMode::ADDITIVE:
		glBlendFunc(GL_SRC_ALPHA, GL_ONE);
		break;
	default:
		ERROR_AND_DIE(Stringf("Unknown / unsupported blend mode #%i", blendMode));
		break;
	}*/

	m_desiredBlendMode = blendMode;
}

Shader* Renderer::CreateShader(char const* shaderName, VertexType vertexType) {
	std::string shaderPath = "Data/Shaders/";
	shaderPath.append(shaderName);
	shaderPath.append(".hlsl");
	std::string shaderSource; 
	FileReadToString(shaderSource, shaderPath);
	return CreateShader(shaderName, shaderSource.data(), vertexType);
}

//-----------------------------------------------------------------------------------------------
Shader* Renderer::CreateShader(char const* shaderName, char const* shaderSource, VertexType vertexType) {
	for (int i = 0; i < (int)m_loadedShaders.size(); i++) {
		if (m_loadedShaders[i]->GetName()._Equal(shaderName)) {
			return m_loadedShaders[i];
		}
	}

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

	//Create input layout
	if (vertexType == VertexType::PCU) {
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
	}
	else if (vertexType == VertexType::PCUTBN) {
		D3D11_INPUT_ELEMENT_DESC inputElementDesc[] = {
			{"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
			{"COLOR", 0, DXGI_FORMAT_R8G8B8A8_UNORM, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
			{"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
			{"TANGENT", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
			{"BITANGENT", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0},
			{"NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0}
		};
		UINT numElements = ARRAYSIZE(inputElementDesc);
		m_device->CreateInputLayout(
			inputElementDesc,
			numElements,
			vertexByteCode.data(),
			vertexByteCode.size(),
			&newShader->m_inputLayout
		);
	}
	else {
		ERROR_AND_DIE("Invalid vertex type");
	}

	m_loadedShaders.push_back(newShader);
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
void Renderer::BindShader(Shader* shader, bool bindVertex, bool bindPixel) {
	Shader* shaderToBind = shader;
	if(shaderToBind == nullptr) {
		shaderToBind = m_defaultShader;
	}
	m_deviceContext->IASetInputLayout(shaderToBind->m_inputLayout);
	if (bindVertex) {
		m_deviceContext->VSSetShader(shaderToBind->m_vertexShader, nullptr, 0);
	}
	else {
		m_deviceContext->VSSetShader(nullptr, nullptr, 0);
	}

	if (bindPixel) {
		m_deviceContext->PSSetShader(shaderToBind->m_pixelShader, nullptr, 0);
	}
	else {
		m_deviceContext->PSSetShader(nullptr, nullptr, 0);
	}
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

//-----------------------------------------------------------------------------------------------
IndexBuffer* Renderer::CreateIndexBuffer(unsigned int size) {
	return new IndexBuffer(m_device, size);
}

//-----------------------------------------------------------------------------------------------
void Renderer::CopyCPUToGPU(const void* data, unsigned int size, IndexBuffer* ibo) {
	if (size > ibo->GetSize()) {
		ibo->Resize(size);
	}
	HRESULT hr;
	D3D11_MAPPED_SUBRESOURCE resource;
	hr = m_deviceContext->Map(ibo->m_buffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &resource);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to map index buffer");
	}
	memcpy(resource.pData, data, size);
	m_deviceContext->Unmap(ibo->m_buffer, 0);
}

//-----------------------------------------------------------------------------------------------
void Renderer::BindIndexBuffer(IndexBuffer* ibo) {
	m_deviceContext->IASetIndexBuffer(ibo->m_buffer, DXGI_FORMAT_R32_UINT, 0);
	m_deviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
}

//-----------------------------------------------------------------------------------------------
ConstantBuffer* Renderer::CreateConstantBuffer(size_t size) {
	ConstantBuffer* newBuffer = new ConstantBuffer(size);
	HRESULT hr;
	D3D11_BUFFER_DESC bufferDesc = {};
	bufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	bufferDesc.ByteWidth = (UINT)size;
	bufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	hr = m_device->CreateBuffer(&bufferDesc, nullptr, &newBuffer->m_buffer);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to create constant buffer");
	}

	return newBuffer;
}

//-----------------------------------------------------------------------------------------------
void Renderer::CopyCPUToGPU(const void* data, unsigned int size, ConstantBuffer* cbo) {
	if (size > cbo->m_size) {
		ERROR_AND_DIE("Constant buffer size exceeded");
	}
	HRESULT hr;
	D3D11_MAPPED_SUBRESOURCE resource;
	hr = m_deviceContext->Map(cbo->m_buffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &resource);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to map constant buffer");
	}
	memcpy(resource.pData, data, size);
	m_deviceContext->Unmap(cbo->m_buffer, 0);
}

//-----------------------------------------------------------------------------------------------
void Renderer::BindConstantBuffer(unsigned int slot, ConstantBuffer* cbo) {
	m_deviceContext->VSSetConstantBuffers(slot, 1, &cbo->m_buffer);
	m_deviceContext->PSSetConstantBuffers(slot, 1, &cbo->m_buffer);
}

//-----------------------------------------------------------------------------------------------
void Renderer::SetStatesIfChanged()
{
	// Blend state
	ID3D11BlendState* desiredBlendState = m_blendStates[(int)m_desiredBlendMode];
	if (m_blendState != desiredBlendState) {
		float blendFactor[4] = { 0.f, 0.f, 0.f, 0.f };
		UINT sampleMask = 0xffffffff;
		m_deviceContext->OMSetBlendState(desiredBlendState, blendFactor, sampleMask);
		m_blendState = desiredBlendState;
	}

	// Sampler state
	for (int i = 0; i < (int)SamplerSlot::COUNT; i++) {
		ID3D11SamplerState* desiredSamplerState = m_samplerStates[(int)m_desiredSamplerMode[(SamplerSlot)i]];
		if (m_samplerState[(SamplerSlot)i] != desiredSamplerState) {
			m_deviceContext->PSSetSamplers(i, 1, &desiredSamplerState);
			m_samplerState[(SamplerSlot)i] = desiredSamplerState;
		}
	}

	//Rasterizer state
	ID3D11RasterizerState* desiredRasterizerState = m_rasterizerStates[(int)m_desiredRasterizerMode];
	if (m_rasterizerState != desiredRasterizerState) {
		m_deviceContext->RSSetState(desiredRasterizerState);
		m_rasterizerState = desiredRasterizerState;
	}

	//Depth mode
	ID3D11DepthStencilState* desiredDepthState = m_depthStencilStates[(int)m_desiredDepthMode];
	if (m_depthStencilState != desiredDepthState) {
		m_deviceContext->OMSetDepthStencilState(desiredDepthState, 0); //not sure if 0 is working
		m_depthStencilState = desiredDepthState;
	}
}

//-----------------------------------------------------------------------------------------------
void Renderer::SetSamplerMode(SamplerMode samplerMode, SamplerSlot sampleSlot)
{
	m_desiredSamplerMode[sampleSlot] = samplerMode;
}

//-----------------------------------------------------------------------------------------------
void Renderer::SetRasterizerMode(RasterizerMode rasterizerMode) {
	m_desiredRasterizerMode = rasterizerMode;
}

//-----------------------------------------------------------------------------------------------
void Renderer::SetDepthMode(DepthMode depthMode) {
	m_desiredDepthMode = depthMode;
}

//-----------------------------------------------------------------------------------------------
void Renderer::SetModelConstants(
	const Mat44& modelToWorldTransform,
	const Rgba8& modelColor) {

	float modelColorAsFloats[4];
	modelColor.GetAsFloats(modelColorAsFloats);
	ModelConstants modelConstants = { 
		modelToWorldTransform, 
		{
			modelColorAsFloats[0],
			modelColorAsFloats[1],
			modelColorAsFloats[2],
			modelColorAsFloats[3],
		}
	};
	CopyCPUToGPU(&modelConstants, sizeof(ModelConstants), m_modelCBO);
	BindConstantBuffer(modelConstantsSlot, m_modelCBO);
}

//-----------------------------------------------------------------------------------------------
void Renderer::SetGameConstants(
	float gameRunTime, 
	float isStencilPass,
	float weatherCoverage,
	float weatherDensity,
	float weatherAbsorption,
	float weatherDarkness,
	float weatherCloudMinHeight,
	float weatherCloudMaxHeight,
	const Vec2& stormCenter,
	float stormRadius,
	float stormTwistStrength,
	float stormFunnelDepth,
	float stormEyeRadius
) {
	GameConstants gameConstants = { 
		gameRunTime,
		isStencilPass,
		weatherCoverage,
		weatherDensity,
		weatherAbsorption,
		weatherDarkness,
		weatherCloudMinHeight,
		weatherCloudMaxHeight,
		stormCenter,
		stormRadius,
		stormTwistStrength,
		stormFunnelDepth,
		stormEyeRadius
	};
	CopyCPUToGPU(&gameConstants, sizeof(GameConstants), m_gameCBO);
	BindConstantBuffer(gameConstantsSlot, m_gameCBO);
}

//-----------------------------------------------------------------------------------------------
void Renderer::SetLightConstants(
	const Vec3& sunDirection, 
	float sunIntensity, 
	float ambientIntensity,
	const Mat44& sunViewProjMatrix,
	unsigned int numPointLights,
	const PointLight* pointLights) {
	if (numPointLights > MAX_POINT_LIGHTS) {
		numPointLights = MAX_POINT_LIGHTS;
	}
	LightConstants lightConstants = {
		sunDirection,
		sunIntensity,
		ambientIntensity,
		{0,0,0},
		sunViewProjMatrix,
		numPointLights,
		{0,0,0},
		{}
	};
	if (numPointLights > 0) {
		for (unsigned int i = 0; i < numPointLights; i++) {
			lightConstants.PointLights[i] = pointLights[i];
		}
	}
	CopyCPUToGPU(&lightConstants, sizeof(LightConstants), m_lightCBO);
	BindConstantBuffer(lightConstantsSlot, m_lightCBO);
}

//-----------------------------------------------------------------------------------------------
void Renderer::SetPostProcessingConstants(
	const Mat44& screenProjectionMatrix,
	const Mat44& inverseScreenProjectionMatrix,
	const Mat44& worldToRendererTransform,
	const Vec4* ssaoSamples,
	const Vec2& ssaoNoiseScale,
	float ssaoRadius,
	float ssaoBias,
	const Vec2& screenResolution,
	Rgba8 const& vignetteColor,
	float vignetteIntensity,
	float vignetteSmoothness,
	float vignetteRoundness,
	float vignettePixelized
) {
	float vignetteColorAsFloats[4];
	vignetteColor.GetAsFloats(vignetteColorAsFloats);

	PostProcessingConstants postProcessingConstants = {};
	postProcessingConstants.ScreenProjectionMatrix = screenProjectionMatrix;
	postProcessingConstants.InverseScreenProjectionMatrix = inverseScreenProjectionMatrix;
	postProcessingConstants.WorldToRendererTransform = worldToRendererTransform;

	for (int i = 0; i < 64; i++) {
		postProcessingConstants.SSDO_Samples[i] = ssaoSamples[i];
	}

	postProcessingConstants.SSDO_NoiseScale = ssaoNoiseScale;
	postProcessingConstants.SSDO_Radius = ssaoRadius;
	postProcessingConstants.SSDO_Bias = ssaoBias;
	postProcessingConstants.ScreenResolution = screenResolution;

	postProcessingConstants.VignetteColor[0] = vignetteColorAsFloats[0];
	postProcessingConstants.VignetteColor[1] = vignetteColorAsFloats[1];
	postProcessingConstants.VignetteColor[2] = vignetteColorAsFloats[2];
	postProcessingConstants.VignetteColor[3] = vignetteColorAsFloats[3];

	postProcessingConstants.VignetteIntensity = vignetteIntensity;
	postProcessingConstants.VignetteSmoothness = vignetteSmoothness;
	postProcessingConstants.VignetteRoundness = vignetteRoundness;
	postProcessingConstants.VignettePixelized = vignettePixelized;

	CopyCPUToGPU(&postProcessingConstants, sizeof(PostProcessingConstants), m_postProcessingCBO);
	BindConstantBuffer(postProcessingConstantsSlot, m_postProcessingCBO);
}

//-----------------------------------------------------------------------------------------------
void Renderer::SetWaveConstants(
	unsigned int numWaves, const Vec4* dirK_Speed_Phase, const Vec4* steepness_A_Dx_Dy,
	unsigned int numSpirals, const Vec4* spirals_Center_Radius_Intensity) {
	WaveConstants waveConstants = {};
	for(unsigned int i = 0; i < (MAX_WAVES > numWaves ? numWaves : MAX_WAVES); i++) {
		waveConstants.Waves_DirK_Speed_Phase[i][0] = dirK_Speed_Phase[i].x;
		waveConstants.Waves_DirK_Speed_Phase[i][1] = dirK_Speed_Phase[i].y;
		waveConstants.Waves_DirK_Speed_Phase[i][2] = dirK_Speed_Phase[i].z;
		waveConstants.Waves_DirK_Speed_Phase[i][3] = dirK_Speed_Phase[i].w;

		waveConstants.Waves_Steep_A_Dx_Dy[i][0] = steepness_A_Dx_Dy[i].x;
		waveConstants.Waves_Steep_A_Dx_Dy[i][1] = steepness_A_Dx_Dy[i].y;
		waveConstants.Waves_Steep_A_Dx_Dy[i][2] = steepness_A_Dx_Dy[i].z;
		waveConstants.Waves_Steep_A_Dx_Dy[i][3] = steepness_A_Dx_Dy[i].w;
	}

	for (unsigned int i = 0; i < (MAX_SPIRALS > numSpirals ? numSpirals : MAX_SPIRALS); i++) {
		waveConstants.Spirals_Center_Radius_Intensity[i][0] = spirals_Center_Radius_Intensity[i].x;
		waveConstants.Spirals_Center_Radius_Intensity[i][1] = spirals_Center_Radius_Intensity[i].y;
		waveConstants.Spirals_Center_Radius_Intensity[i][2] = spirals_Center_Radius_Intensity[i].z;
		waveConstants.Spirals_Center_Radius_Intensity[i][3] = spirals_Center_Radius_Intensity[i].w;
	}

	CopyCPUToGPU(&waveConstants, sizeof(WaveConstants), m_waveCBO);
	BindConstantBuffer(waveConstantsSlot, m_waveCBO);
}

//-----------------------------------------------------------------------------------------------
void Renderer::ResolveCurScene(AABB2 const& viewport)
{
	m_deviceContext->ResolveSubresource(
		m_originalSceneTexture, 0,
		m_msaaRenderTargetTexture, 0,
		DXGI_FORMAT_R8G8B8A8_UNORM
	);

	m_deviceContext->ResolveSubresource(
		m_originalSceneNormal, 0,
		m_msaaNormalTexture, 0,
		DXGI_FORMAT_R16G16B16A16_FLOAT
	);

	BlendMode prevBlendMode = m_desiredBlendMode;
	DepthMode prevDepthMode = m_desiredDepthMode;

	SetBlendMode(BlendMode::OPAQUE);
	SetDepthMode(DepthMode::DISABLED);
	SetStatesIfChanged();

	m_deviceContext->OMSetRenderTargets(1, &m_resolvedDepthRTV, nullptr);

	BindShader(m_depthResolveShader);
	m_deviceContext->PSSetShaderResources(2, 1, &m_depthStencilSRV);

	D3D11_VIEWPORT ppViewport = {};
	ppViewport.TopLeftX = viewport.m_mins.x;
	ppViewport.TopLeftY = viewport.m_mins.y;
	ppViewport.Width = viewport.GetDimensions().x;
	ppViewport.Height = viewport.GetDimensions().y;
	ppViewport.MinDepth = 0.f;
	ppViewport.MaxDepth = 1.f;
	m_deviceContext->RSSetViewports(1, &ppViewport);

	Vec2 screenDims((float)g_engine->m_window->GetClientDimensions().x, (float)g_engine->m_window->GetClientDimensions().y);
	Vec2 uvMin(viewport.m_mins.x / screenDims.x, viewport.m_mins.y / screenDims.y);
	Vec2 uvMax(viewport.m_maxs.x / screenDims.x, viewport.m_maxs.y / screenDims.y);

	Vertex screenQuadVertices[] = {
		Vertex(Vec3(-1.f, -1.f, 0.f), Rgba8::WHITE, Vec2(uvMin.x, uvMax.y)),
		Vertex(Vec3(1.f, 1.f, 0.f),   Rgba8::WHITE, Vec2(uvMax.x, uvMin.y)),
		Vertex(Vec3(1.f, -1.f, 0.f),  Rgba8::WHITE, Vec2(uvMax.x, uvMax.y)),
		Vertex(Vec3(-1.f, -1.f, 0.f), Rgba8::WHITE, Vec2(uvMin.x, uvMax.y)),
		Vertex(Vec3(-1.f, 1.f, 0.f),  Rgba8::WHITE, Vec2(uvMin.x, uvMin.y)),
		Vertex(Vec3(1.f, 1.f, 0.f),   Rgba8::WHITE, Vec2(uvMax.x, uvMin.y))
	};

	CopyCPUToGPU(screenQuadVertices, sizeof(screenQuadVertices), m_screenQuadVBO);
	BindVertexBuffer(m_screenQuadVBO);
	m_deviceContext->Draw(6, 0);

	ID3D11ShaderResourceView* nullSRV = nullptr;
	m_deviceContext->PSSetShaderResources(2, 1, &nullSRV);

	ID3D11RenderTargetView* rtvs[] = { m_msaaRTV, m_msaaNormalRTV };
	m_deviceContext->OMSetRenderTargets(2, rtvs, m_depthStencilDSV);

	SetBlendMode(prevBlendMode);
	SetDepthMode(prevDepthMode);
	SetStatesIfChanged();
}

//-----------------------------------------------------------------------------------------------
void Renderer::BindResolvedSceneTextures(TextureSlot colorSlot, TextureSlot normalSlot, TextureSlot depthSlot)
{
	if (colorSlot != TextureSlot::COUNT) {
		m_deviceContext->PSSetShaderResources((UINT)colorSlot, 1, &m_originalSceneSRV);
	}

	if (normalSlot != TextureSlot::COUNT) {
		m_deviceContext->PSSetShaderResources((UINT)normalSlot, 1, &m_originalSceneNormalSRV);
	}

	if (depthSlot != TextureSlot::COUNT) {
		m_deviceContext->PSSetShaderResources((UINT)depthSlot, 1, &m_resolvedDepthSRV);
	}
}

//-----------------------------------------------------------------------------------------------
void Renderer::UnbindResolvedSceneTextures(TextureSlot colorSlot, TextureSlot normalSlot, TextureSlot depthSlot)
{
	ID3D11ShaderResourceView* nullSRV = nullptr;
	if (colorSlot != TextureSlot::COUNT) {
		m_deviceContext->PSSetShaderResources((UINT)colorSlot, 1, &nullSRV);
	}
	if (normalSlot != TextureSlot::COUNT) {
		m_deviceContext->PSSetShaderResources((UINT)normalSlot, 1, &nullSRV);
	}
	if (depthSlot != TextureSlot::COUNT) {
		m_deviceContext->PSSetShaderResources((UINT)depthSlot, 1, &nullSRV);
	}
}

//-----------------------------------------------------------------------------------------------
void Renderer::ResolveSceneToPostProcessing(AABB2 const& viewport)
{
	g_engine->m_renderer->SetBlendMode(BlendMode::OPAQUE);
	SetStatesIfChanged();

	m_deviceContext->ResolveSubresource(
		m_originalSceneTexture, 0,
		m_msaaRenderTargetTexture, 0,
		DXGI_FORMAT_R8G8B8A8_UNORM
	);
	m_deviceContext->ResolveSubresource(
		m_originalSceneNormal, 0,
		m_msaaNormalTexture, 0,
		DXGI_FORMAT_R16G16B16A16_FLOAT
	);
	m_deviceContext->ResolveSubresource(
		m_pingPongTextures[0], 0,
		m_msaaRenderTargetTexture, 0,
		DXGI_FORMAT_R8G8B8A8_UNORM
	);


	m_deviceContext->OMSetRenderTargets(1, &m_resolvedDepthRTV, nullptr);

	BindShader(m_depthResolveShader);
	m_deviceContext->PSSetShaderResources(2, 1, &m_depthStencilSRV);

	D3D11_VIEWPORT ppViewport = {};
	ppViewport.TopLeftX = viewport.m_mins.x;
	ppViewport.TopLeftY = viewport.m_mins.y;
	ppViewport.Width = viewport.GetDimensions().x;
	ppViewport.Height = viewport.GetDimensions().y;
	ppViewport.MinDepth = 0.f;
	ppViewport.MaxDepth = 1.f;
	m_deviceContext->RSSetViewports(1, &ppViewport);

	SetStatesIfChanged(); 
	
	Vec2 screenDims((float)g_engine->m_window->GetClientDimensions().x, (float)g_engine->m_window->GetClientDimensions().y);
	Vec2 uvMin(viewport.m_mins.x / screenDims.x, viewport.m_mins.y / screenDims.y);
	Vec2 uvMax(viewport.m_maxs.x / screenDims.x, viewport.m_maxs.y / screenDims.y);

	Vertex screenQuadVertices[] = {
		Vertex(Vec3(-1.f, -1.f, 0.f), Rgba8::WHITE, Vec2(uvMin.x, uvMax.y)),
		Vertex(Vec3(1.f, 1.f, 0.f),   Rgba8::WHITE, Vec2(uvMax.x, uvMin.y)),
		Vertex(Vec3(1.f, -1.f, 0.f),  Rgba8::WHITE, Vec2(uvMax.x, uvMax.y)),
		Vertex(Vec3(-1.f, -1.f, 0.f), Rgba8::WHITE, Vec2(uvMin.x, uvMax.y)),
		Vertex(Vec3(-1.f, 1.f, 0.f),  Rgba8::WHITE, Vec2(uvMin.x, uvMin.y)),
		Vertex(Vec3(1.f, 1.f, 0.f),   Rgba8::WHITE, Vec2(uvMax.x, uvMin.y))
	};

	CopyCPUToGPU(screenQuadVertices, sizeof(screenQuadVertices), m_screenQuadVBO);
	BindVertexBuffer(m_screenQuadVBO);
	m_deviceContext->Draw(6, 0);

	ID3D11ShaderResourceView* nullSRV = nullptr;
	m_deviceContext->PSSetShaderResources(2, 1, &nullSRV);

	m_currentOutputIndex = 1;
}

//-----------------------------------------------------------------------------------------------
void Renderer::ResolveSceneToBackBuffer() {
	HRESULT hr;
	ID3D11Texture2D* backBuffer = nullptr;
	hr = m_swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&backBuffer);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to get back buffer from swap chain");
	}
	m_deviceContext->ResolveSubresource(
		backBuffer, 0,
		m_msaaRenderTargetTexture, 0,
		DXGI_FORMAT_R8G8B8A8_UNORM
	);

	backBuffer->Release();
}

//-----------------------------------------------------------------------------------------------
void Renderer::CopyCurPPResultToOriginal()
{
	int inputIndex = 1 - m_currentOutputIndex;
	m_deviceContext->CopyResource(m_originalSceneTexture, m_pingPongTextures[inputIndex]);
}

//-----------------------------------------------------------------------------------------------
void Renderer::RenderPostProcessing(AABB2 const& viewport, Shader* postEffectShader, SamplerMode samplerMode) {
	int inputIndex = 1 - m_currentOutputIndex;
	int outputIndex = m_currentOutputIndex;

	m_deviceContext->OMSetRenderTargets(1, &m_pingPongRTVs[outputIndex], nullptr);
	SetSamplerMode(samplerMode);

	BindShader(postEffectShader);

	m_deviceContext->PSSetShaderResources((UINT)TextureSlot::DIFFUSE_SCREEN, 1, &m_pingPongSRVs[inputIndex]);
	m_deviceContext->PSSetShaderResources((UINT)TextureSlot::NORMAL_ORIGINALSCREEN, 1, &m_originalSceneSRV);
	m_deviceContext->PSSetShaderResources((UINT)TextureSlot::AO_SCREENDEPTH, 1, &m_resolvedDepthSRV);
	m_deviceContext->PSSetShaderResources((UINT)TextureSlot::PARALLAX_SCREENNORMAL, 1, &m_originalSceneNormalSRV);
	m_deviceContext->PSSetShaderResources((UINT)TextureSlot::ROUGHNESS_SCREENDEPTHSTENCIL, 1, &m_writableDepthStencilSRV);

	D3D11_VIEWPORT ppViewport = {};
	ppViewport.TopLeftX = viewport.m_mins.x;
	ppViewport.TopLeftY = viewport.m_mins.y;
	ppViewport.Width = viewport.GetDimensions().x;
	ppViewport.Height = viewport.GetDimensions().y;
	ppViewport.MinDepth = 0.f;
	ppViewport.MaxDepth = 1.f;
	m_deviceContext->RSSetViewports(1, &ppViewport);

	SetStatesIfChanged();
	Vec2 screenDims((float)g_engine->m_window->GetClientDimensions().x, (float)g_engine->m_window->GetClientDimensions().y);
	Vec2 uvMin(viewport.m_mins.x / screenDims.x, viewport.m_mins.y / screenDims.y);
	Vec2 uvMax(viewport.m_maxs.x / screenDims.x, viewport.m_maxs.y / screenDims.y);

	Vertex screenQuadVertices[] = {
		Vertex(Vec3(-1.f, -1.f, 0.f), Rgba8::WHITE, Vec2(uvMin.x, uvMax.y)),
		Vertex(Vec3(1.f, 1.f, 0.f),   Rgba8::WHITE, Vec2(uvMax.x, uvMin.y)),
		Vertex(Vec3(1.f, -1.f, 0.f),  Rgba8::WHITE, Vec2(uvMax.x, uvMax.y)),
		Vertex(Vec3(-1.f, -1.f, 0.f), Rgba8::WHITE, Vec2(uvMin.x, uvMax.y)),
		Vertex(Vec3(-1.f, 1.f, 0.f),  Rgba8::WHITE, Vec2(uvMin.x, uvMin.y)),
		Vertex(Vec3(1.f, 1.f, 0.f),   Rgba8::WHITE, Vec2(uvMax.x, uvMin.y))
	};

	CopyCPUToGPU(screenQuadVertices, sizeof(screenQuadVertices), m_screenQuadVBO);
	BindVertexBuffer(m_screenQuadVBO);
	m_deviceContext->Draw(6, 0);

	ID3D11ShaderResourceView* nullSRV = nullptr;
	m_deviceContext->PSSetShaderResources(0, 1, &nullSRV);
	m_deviceContext->PSSetShaderResources(1, 1, &nullSRV);
	m_deviceContext->PSSetShaderResources(2, 1, &nullSRV);
	m_deviceContext->PSSetShaderResources(3, 1, &nullSRV);
	m_deviceContext->PSSetShaderResources(4, 1, &nullSRV);

	m_currentOutputIndex = inputIndex;
}

//-----------------------------------------------------------------------------------------------
void Renderer::RenderPostProcessingToBackBuffer(AABB2 const& viewport) {
	HRESULT hr;
	ID3D11Texture2D* backBuffer = nullptr;
	hr = m_swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&backBuffer);
	if (!SUCCEEDED(hr)) {
		ERROR_AND_DIE("Failed to get back buffer");
	}
	ID3D11RenderTargetView* backBufferRTV = nullptr;
	m_device->CreateRenderTargetView(backBuffer, nullptr, &backBufferRTV);

	m_deviceContext->OMSetRenderTargets(1, &backBufferRTV, nullptr);

	int finalInputIndex = 1 - m_currentOutputIndex;

	BindShader(m_defaultPostProcessShader);
	m_deviceContext->PSSetShaderResources(0, 1, &m_pingPongSRVs[finalInputIndex]);
	m_deviceContext->PSSetShaderResources(1, 1, &m_originalSceneSRV);

	D3D11_VIEWPORT ppViewport = {};
	ppViewport.TopLeftX = viewport.m_mins.x;
	ppViewport.TopLeftY = viewport.m_mins.y;
	ppViewport.Width = viewport.GetDimensions().x;
	ppViewport.Height = viewport.GetDimensions().y;
	ppViewport.MinDepth = 0.f;
	ppViewport.MaxDepth = 1.f;
	m_deviceContext->RSSetViewports(1, &ppViewport);

	SetStatesIfChanged();
	Vec2 screenDims((float)g_engine->m_window->GetClientDimensions().x, (float)g_engine->m_window->GetClientDimensions().y);
	Vec2 uvMin(viewport.m_mins.x / screenDims.x, viewport.m_mins.y / screenDims.y);
	Vec2 uvMax(viewport.m_maxs.x / screenDims.x, viewport.m_maxs.y / screenDims.y);

	Vertex screenQuadVertices[] = {
		Vertex(Vec3(-1.f, -1.f, 0.f), Rgba8::WHITE, Vec2(uvMin.x, uvMax.y)),
		Vertex(Vec3(1.f, 1.f, 0.f),   Rgba8::WHITE, Vec2(uvMax.x, uvMin.y)),
		Vertex(Vec3(1.f, -1.f, 0.f),  Rgba8::WHITE, Vec2(uvMax.x, uvMax.y)),
		Vertex(Vec3(-1.f, -1.f, 0.f), Rgba8::WHITE, Vec2(uvMin.x, uvMax.y)),
		Vertex(Vec3(-1.f, 1.f, 0.f),  Rgba8::WHITE, Vec2(uvMin.x, uvMin.y)),
		Vertex(Vec3(1.f, 1.f, 0.f),   Rgba8::WHITE, Vec2(uvMax.x, uvMin.y))
	};

	CopyCPUToGPU(screenQuadVertices, sizeof(screenQuadVertices), m_screenQuadVBO);
	BindVertexBuffer(m_screenQuadVBO);
	m_deviceContext->Draw(6, 0);

	ID3D11ShaderResourceView* nullSRV = nullptr;
	m_deviceContext->PSSetShaderResources(0, 1, &nullSRV);
	m_deviceContext->PSSetShaderResources(1, 1, &nullSRV);
	backBufferRTV->Release();
	backBuffer->Release();
}

//-----------------------------------------------------------------------------------------------
void Renderer::WriteBackPPResultToScene()
{
	ID3D11RenderTargetView* rtvs[] = { m_msaaRTV, m_msaaNormalRTV };
	m_deviceContext->OMSetRenderTargets(2, rtvs, m_depthStencilDSV);

	SetDepthMode(DepthMode::DISABLED);
	SetBlendMode(BlendMode::OPAQUE);
	SetSamplerMode(SamplerMode::POINT_CLAMP);

	int finalInputIndex = 1 - m_currentOutputIndex;
	BindShader(m_defaultPostProcessShader);
	m_deviceContext->PSSetShaderResources(0, 1, &m_pingPongSRVs[finalInputIndex]);

	SetStatesIfChanged();
	BindVertexBuffer(m_screenQuadVBO);
	m_deviceContext->Draw(6, 0);

	ID3D11ShaderResourceView* nullSRV = nullptr;
	m_deviceContext->PSSetShaderResources(0, 1, &nullSRV);

	SetDepthMode(DepthMode::READ_WRITE_LESS_EQUAL);
}