#pragma once

#include "Game/EngineBuildPreferences.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Core/Rgba8.hpp"
#include <vector>

#define DX_SAFE_RELEASE(x) do { if((x) != nullptr) { (x)->Release(); (x) = nullptr; } } while(0)

//-----------------------------------------------------------------------------------------------
struct Rgba8;
struct Vertex;
struct Vec2;
struct IntVec2;
struct Mat44;
struct ID3D11RasterizerState;
struct ID3D11RenderTargetView;
struct ID3D11Device;
struct ID3D11DeviceContext;
struct IDXGISwapChain;
struct ID3D11InputLayout;
struct ID3D11BlendState;
struct ID3D11SamplerState;
struct ID3D11DepthStencilState;
struct ID3D11DepthStencilView;
struct ID3D11Texture2D;
class Camera;
class Texture;
class BitmapFont;
class Shader;
class VertexBuffer;
class ConstantBuffer;
class Image;

//-----------------------------------------------------------------------------------------------
enum class BlendMode {
	OPAQUE,
	ALPHA,
	ADDITIVE,
	COUNT
};

enum class SamplerMode {
	POINT_CLAMP,
	BILINEAR_WRAP,
	COUNT
};

enum class RasterizerMode {
	SOLID_CULL_NONE,
	SOLID_CULL_BACK,
	WIREFRAME_CULL_NONE,
	WIREFRAME_CULL_BACK,
	COUNT
};

enum class DepthMode {
	DISABLED,
	READ_ONLY_ALWAYS,
	READ_ONLY_LESS_EQUAL,
	READ_WRITE_LESS_EQUAL,
	COUNT
};

struct RendererConfig {
	bool m_isEnabled = true;
	int m_msaaLevel = 8;
};

//-----------------------------------------------------------------------------------------------
class Renderer
{
public:
	Renderer(RendererConfig const& config);
	~Renderer();

	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();

	void ClearScreen(Rgba8 const& clearColor);
	void BeginCamera(Camera const& camera);
	void EndCamera(Camera const& camera);
	void DrawVertexArray(int numVertexes, Vertex const* vertexes);
	void DrawVertexArray(std::vector<Vertex> const& verts);
	void DrawVertexBuffer(VertexBuffer* vbo, int vertexCount);

	Texture* GetTextureForFileName(char const* imageFilePath);
	Texture* CreateOrGetTextureFromFile(char const* imageFilePath);
	Texture* CreateTextureFromImage(Image const& image);
	Texture* CreateTextureFromFile(char const* imageFilePath);
	void BindTexture(Texture* texture);
	BitmapFont* GetFontForFileName(char const* bitmapFontFilePathWithNoExtension);
	BitmapFont* CreateOrGetBitmapFontFromFile(char const* bitmapFontFilePathWithNoExtension);
	BitmapFont* CreateFontFromFile(char const* bitmapFontFilePathWithNoExtension);
	

	Shader* CreateShader(char const* shaderName);
	Shader* CreateShader(char const* shaderName, char const* shaderSource);
	bool CompileShaderToByteCode(
		std::vector<unsigned char>& outByteCode,
		char const* name,
		char const* source,
		char const* entryPoint,
		char const* target
	);
	void BindShader(Shader* shader);

	VertexBuffer* CreateVertexBuffer(unsigned int size, unsigned int stride);
	void CopyCPUToGPU(const void* data, unsigned int size, VertexBuffer* vbo);
	void BindVertexBuffer(VertexBuffer* vbo);

	ConstantBuffer* CreateConstantBuffer(size_t size);
	void CopyCPUToGPU(const void* data, unsigned int size, ConstantBuffer* cbo);
	void BindConstantBuffer(unsigned int slot, ConstantBuffer* cbo);

	void SetStatesIfChanged();
	void SetBlendMode(BlendMode blendMode);
	void SetSamplerMode(SamplerMode samplerMode);
	void SetRasterizerMode(RasterizerMode rasterizerMode);
	void SetDepthMode(DepthMode depthMode);
	void SetModelConstants(
		const Mat44& modelToWorldTransform = Mat44(),
		const Rgba8& modelColor = Rgba8::WHITE
	);

public:
	RendererConfig m_config;
	std::vector<Texture*> m_loadedTextures;
	std::vector<BitmapFont*> m_loadedFonts;
	VertexBuffer* m_immediateVBO = nullptr;
	ConstantBuffer* m_cameraCBO = nullptr;
	ConstantBuffer* m_modelCBO = nullptr;

protected:
	ID3D11RenderTargetView* m_renderTargetView = nullptr;
	ID3D11Device* m_device = nullptr;
	ID3D11DeviceContext* m_deviceContext = nullptr;
	IDXGISwapChain* m_swapChain = nullptr;

#if defined(ENGINE_DEBUG_RENDER)
	void* m_dxgiDebug = nullptr;
	void* m_dxgiDebugModule = nullptr;
#endif

	std::vector<Shader*> m_loadedShaders;
	Shader* m_currentShader = nullptr;
	Shader* m_defaultShader = nullptr;

	ID3D11BlendState* m_blendState = nullptr;
	BlendMode m_desiredBlendMode = BlendMode::ALPHA;
	ID3D11BlendState* m_blendStates[(int)(BlendMode::COUNT)] = {};
	
	Texture* m_defaultTexture = nullptr;
	ID3D11SamplerState* m_samplerState = nullptr;
	SamplerMode m_desiredSamplerMode = SamplerMode::POINT_CLAMP;
	ID3D11SamplerState* m_samplerStates[(int)(SamplerMode::COUNT)] = {};

	ID3D11RasterizerState* m_rasterizerState = nullptr;
	RasterizerMode m_desiredRasterizerMode = RasterizerMode::SOLID_CULL_BACK;
	ID3D11RasterizerState* m_rasterizerStates[(int)(RasterizerMode::COUNT)] = {};

	ID3D11Texture2D* m_depthStencilTexture = nullptr;
	ID3D11DepthStencilView* m_depthStencilDSV = nullptr;
	ID3D11DepthStencilState* m_depthStencilState = nullptr;
	DepthMode m_desiredDepthMode = DepthMode::READ_WRITE_LESS_EQUAL;
	ID3D11DepthStencilState* m_depthStencilStates[(int)(DepthMode::COUNT)] = {};

	ID3D11Texture2D* m_msaaRenderTargetTexture = nullptr;
	ID3D11RenderTargetView* m_msaaRenderTargetView = nullptr;
};