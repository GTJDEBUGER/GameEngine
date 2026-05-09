#pragma once

#include "Game/EngineBuildPreferences.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/Vec4.hpp"
#include <vector>
#include <map>

#define DX_SAFE_RELEASE(x) do { if((x) != nullptr) { (x)->Release(); (x) = nullptr; } } while(0)

//-----------------------------------------------------------------------------------------------
struct Rgba8;
struct Vertex;
struct Vertex_TBN;
struct Vec2;
struct IntVec2;
struct IntVec3;
struct AABB2;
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
struct ID3D11ShaderResourceView;
class Camera;
class Texture;
class Texture3D;
class BitmapFont;
class Shader;
class VertexBuffer;
class IndexBuffer;
class ConstantBuffer;
class Image;

//-----------------------------------------------------------------------------------------------
//should be here?
struct GameConstants
{
	float GameRunTime;
	float IsStencilPass;

	float WeatherCoverage;			// currentCoverage (Sunny 0.45, Storm 0.2)
	float WeatherDensity;			// Density6.0 (Sunny 6.0, Storm 12.0)
	float WeatherAbsorption;		// PrimaryLightDecay 2.0 (Sunny 2.0, Storm 5.0)
	float WeatherDarkness;			// AO 0.4 (Sunny 0.4, Storm 0.1)
	float WeatherCloudMinHeight;	// cloudMinHeight (Sunny 5000.0, Storm 3000.0)
	float WeatherCloudMaxHeight;	// cloudMaxHeight (Sunny 15000.0, Storm 20000.0)

	Vec2  StormCenter;          // XY
	float StormRadius;          // Radius (15000.0)
	float StormTwistStrength;   // Intensity (3.0 - 6.0)
	float StormFunnelDepth;     // Deep (4000.0)
	float StormEyeRadius;       // EyeRadius (3000.0)
	float padding[2];
};
static const int gameConstantsSlot = 0;

struct PointLight {
	Vec3 Position;
	float Radius;

	float Color[4];

	float Intensity;
	bool  Volumetric;
	float padding[2];
};
static const unsigned int MAX_POINT_LIGHTS = 256;
struct LightConstants
{
	Vec3         SunDirection; 
	float        SunIntensity;  

	float        AmbientIntensity;  
	float        padding1[3];          

	Mat44        SunViewProjMatrix; 

	unsigned int NumPointLights;     
	float        padding2[3];           

	PointLight   PointLights[MAX_POINT_LIGHTS];
};
static const int lightConstantsSlot = 1;

struct CameraConstants
{
	Mat44 WorldToCameraTransform;
	Mat44 CameraToRendererTransform;
	Mat44 RendererToClipTransform;
	Vec3 CameraWorldPosition;
	float padding;
	Vec4 ViewportBoundsUV;
	float CameraNear;
	float CameraFar;
	float padding2[2];
};
static const int cameraConstantsSlot = 2;

struct ModelConstants
{
	Mat44 ModelToWorldTransform;
	float ModelColor[4];
};
static const int modelConstantsSlot = 3;

struct PostProcessingConstants
{
	//For SSAO
	Mat44 ScreenProjectionMatrix;
	Mat44 InverseScreenProjectionMatrix;
	Mat44 WorldToRendererTransform;
	Vec4  SSDO_Samples[64];
	Vec2  SSDO_NoiseScale;
	float SSDO_Radius;
	float SSDO_Bias;

	//For SSGI
	Vec2 ScreenResolution;
	float padding[2]; //slot size have to be multiple of 16 bytes

	//For Screen Vignette
	float VignetteColor[4];
	float VignetteIntensity;
	float VignetteSmoothness;
	float VignetteRoundness;
	float VignettePixelized;
};
static const int postProcessingConstantsSlot = 4;

static const unsigned int MAX_WAVES = 16;
static const unsigned int MAX_SPIRALS = 16;
struct WaveConstants
{
	// x = d.x * k
	// y = d.y * k
	// z = angular speed
	// w = phaseOffset 
	float Waves_DirK_Speed_Phase[MAX_WAVES][4];

	// x = steepness
	// y = amplitude
	// z = d.x (original X)
	// w = d.y (original Y)
	float Waves_Steep_A_Dx_Dy[MAX_WAVES][4];

	// x = center.x
	// y = center.y
	// z = radius
	// w = intensity
	float Spirals_Center_Radius_Intensity[MAX_SPIRALS][4];
};
static const int waveConstantsSlot = 5;

struct RendererConfig {
	bool m_isEnabled = true;
	int m_msaaLevel = 8;
};

//-----------------------------------------------------------------------------------------------
enum class BlendMode {
	OPAQUE,
	ALPHA,
	ADDITIVE,
	COLOR_DISABLE,
	COUNT
};

enum class SamplerMode {
	POINT_CLAMP,
	BILINEAR_CLAMP,
	BILINEAR_WRAP,
	ANISOTROPIC_WARP,
	POINT_CLAMP_MIP_LINEAR,
	SHADOWMAP,
	COUNT
};

enum class RasterizerMode {
	SOLID_CULL_NONE,
	SOLID_CULL_BACK,
	SOLID_CULL_FRONT,
	WIREFRAME_CULL_NONE,
	WIREFRAME_CULL_BACK,
	SOLID_CULL_FRONT_ZFAIL,
	SOLID_CULL_BACK_ZFAIL,
	COUNT
};

enum class DepthMode {
	DISABLED,
	READ_ONLY_ALWAYS,
	READ_ONLY_LESS_EQUAL,
	READ_WRITE_LESS_EQUAL,
	Z_FAIL_INCREMENT,
	Z_FAIL_DECREMENT,
	COUNT
};

enum class VertexType {
	PCU,
	PCUTBN,
	COUNT
};

enum class TextureSlot {
	DIFFUSE_SCREEN, 
	NORMAL_ORIGINALSCREEN,
	AO_SCREENDEPTH,
	PARALLAX_SCREENNORMAL,
	ROUGHNESS_SCREENDEPTHSTENCIL,
	METALLIC,
	SHADOWMAP,
	EMISSIVE,
	COUNT
};

enum class SamplerSlot{
	SLOT0,
	SLOT1,
	SLOT2,
	COUNT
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
	void BeginShadowCamera(Camera const& shadowCamera);
	void EndShadowCamera(Camera const& shadowCamera);
	void BeginCamera(Camera const& camera, bool isUICamera=false);
	void EndCamera(Camera const& camera, bool isEndRenderScene=false);
	void DrawVertexArray(int numVertexes, Vertex const* vertexes, int numIndexes=0, unsigned int const* indexes = nullptr, 
						Shader* shader = nullptr, bool bindVertex = true, bool bindPixel = true);
	void DrawVertexArray(int numVertexes, Vertex_TBN const* vertexes, int numIndexes = 0, unsigned int const* indexes = nullptr, 
						Shader* shader=nullptr, bool bindVertex = true, bool bindPixel = true);
	void DrawVertexArray(std::vector<Vertex> const& verts, 
						Shader* shader = nullptr, bool bindVertex = true, bool bindPixel = true);
	void DrawVertexArray(std::vector<Vertex> const& verts, std::vector<unsigned int> const& indexes, 
						Shader* shader = nullptr, bool bindVertex = true, bool bindPixel = true);
	void DrawVertexArray(std::vector<Vertex_TBN> const& verts, 
						Shader* shader = nullptr, bool bindVertex = true, bool bindPixel = true);
	void DrawVertexArray(std::vector<Vertex_TBN> const& verts, std::vector<unsigned int> const& indexes, 
						Shader* shader = nullptr, bool bindVertex = true, bool bindPixel = true);
	void DrawVertexBuffer(VertexBuffer* vbo, int vertexCount);
	void DrawIndexedVertexBuffer(VertexBuffer* vbo, IndexBuffer* ibo,unsigned int indexCount);

	Texture* GetTextureForFileName(char const* imageFilePath);
	Texture* CreateOrGetTextureFromFile(char const* imageFilePath);
	Texture* CreateTextureFromImage(Image const& image);
	Texture* CreateTextureFromFile(char const* imageFilePath);
	void BindTexture(Texture* texture, TextureSlot slot = TextureSlot::DIFFUSE_SCREEN);
	Texture3D* CreateTexture3DFromData(char const* name, int width, int height, int depth, const void* data);
	void BindTexture3D(Texture3D* texture, TextureSlot slot = TextureSlot::DIFFUSE_SCREEN);
	BitmapFont* GetFontForFileName(char const* bitmapFontFilePathWithNoExtension);
	BitmapFont* CreateOrGetBitmapFontFromFile(char const* bitmapFontFilePathWithNoExtension);
	BitmapFont* CreateFontFromFile(char const* bitmapFontFilePathWithNoExtension);
	

	Shader* CreateShader(char const* shaderName, VertexType vertexType = VertexType::PCU);
	Shader* CreateShader(char const* shaderName, char const* shaderSource, VertexType vertexType = VertexType::PCU);
	bool CompileShaderToByteCode(
		std::vector<unsigned char>& outByteCode,
		char const* name,
		char const* source,
		char const* entryPoint,
		char const* target
	);
	void BindShader(Shader* shader, bool bindVertex=true, bool bindPixel=true);

	VertexBuffer* CreateVertexBuffer(unsigned int size, unsigned int stride);
	void CopyCPUToGPU(const void* data, unsigned int size, VertexBuffer* vbo);
	void BindVertexBuffer(VertexBuffer* vbo);

	IndexBuffer* CreateIndexBuffer(unsigned int size);
	void CopyCPUToGPU(const void* data, unsigned int size, IndexBuffer* ibo);
	void BindIndexBuffer(IndexBuffer* ibo);

	ConstantBuffer* CreateConstantBuffer(size_t size);
	void CopyCPUToGPU(const void* data, unsigned int size, ConstantBuffer* cbo);
	void BindConstantBuffer(unsigned int slot, ConstantBuffer* cbo);

	void SetStatesIfChanged();
	void SetBlendMode(BlendMode blendMode);
	void SetSamplerMode(SamplerMode samplerMode, SamplerSlot sampleSlot = SamplerSlot::SLOT0);
	void SetRasterizerMode(RasterizerMode rasterizerMode);
	void SetDepthMode(DepthMode depthMode);
	void SetModelConstants(
		const Mat44& modelToWorldTransform = Mat44(),
		const Rgba8& modelColor = Rgba8::WHITE
	);

	void SetGameConstants(
		float gameRunTime, 
		float isStencilPass = 0.f,
		float weatherCoverage = 0.45f,
		float weatherDensity = 6.f,
		float weatherAbsorption = 2.f,
		float weatherDarkness = 0.4f,
		float weatherCloudMinHeight = 5000.f,
		float weatherCloudMaxHeight = 15000.f,
		const Vec2& stormCenter = Vec2(0.f, 0.f),
		float stormRadius = 15000.f,
		float stormTwistStrength = 3.f,
		float stormFunnelDepth = 4000.f,
		float stormEyeRadius = 3000.f
	);
	void SetLightConstants(
		const Vec3& sunDirection = Vec3(0.f, 0.f, -1.f),
		float sunIntensity = 0.85f,
		float ambientIntensity = 0.35f,
		const Mat44& sunViewProjMatrix = Mat44(),
		unsigned int numPointLights = 0,
		const PointLight* pointLights = nullptr
	);
	void SetPostProcessingConstants(
		const Mat44& screenProjectionMatrix = Mat44(),
		const Mat44& inverseScreenProjectionMatrix = Mat44(),
		const Mat44& worldToRendererTransform = Mat44(),

		const Vec4* ssaoSamples = nullptr,
		const Vec2& ssaoNoiseScale = Vec2(0.f, 0.f),
		float ssaoRadius = 0.f,
		float ssaoBias = 0.f,

		const Vec2& screenResolution = Vec2(1600, 800),

		Rgba8 const& vignetteColor = Rgba8::BLACK,
		float vignetteIntensity = 0.f,
		float vignetteSmoothness = 1.f,
		float vignetteRoundness = 1.f,
		float vignettePixelized = 0.f
	);
	void SetWaveConstants(
		unsigned int numWaves = 0,
		const Vec4* dirK_Speed_Phase = nullptr,
		const Vec4* steepness_A_Dx_Dy = nullptr,
		unsigned int numSpirals = 0,
		const Vec4* spirals_Center_Radius_Intensity = nullptr
	);

	void ResolveCurScene(AABB2 const& viewport);
	void BindResolvedSceneTextures(TextureSlot colorSlot, TextureSlot normalSlot, TextureSlot depthSlot);
	void UnbindResolvedSceneTextures(TextureSlot colorSlot, TextureSlot normalSlot, TextureSlot depthSlot);
	void ResolveSceneToPostProcessing(AABB2 const& viewport);
	void ResolveSceneToBackBuffer();
	void CopyCurPPResultToOriginal();
	void RenderPostProcessing(AABB2 const& viewport, Shader* postEffectShader, SamplerMode sampleMode = SamplerMode::POINT_CLAMP);
	void RenderPostProcessingToBackBuffer(AABB2 const& viewport);
	void WriteBackPPResultToScene();

public:
	RendererConfig m_config;
	std::vector<Texture*> m_loadedTextures;
	std::vector<Texture3D*> m_loadedTexture3Ds;
	std::vector<BitmapFont*> m_loadedFonts;
	VertexBuffer* m_screenQuadVBO = nullptr;
	VertexBuffer* m_immediateUnlitVBO = nullptr;
	IndexBuffer* m_immediateUnlitIBO = nullptr;
	VertexBuffer* m_immediateLitVBO = nullptr;
	IndexBuffer* m_immediateLitIBO = nullptr;
	ConstantBuffer* m_gameCBO = nullptr;
	ConstantBuffer* m_lightCBO = nullptr;
	ConstantBuffer* m_cameraCBO = nullptr;
	ConstantBuffer* m_modelCBO = nullptr;
	ConstantBuffer* m_postProcessingCBO = nullptr;
	ConstantBuffer* m_waveCBO = nullptr;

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
	Shader* m_defaultPostProcessShader = nullptr;
	Shader* m_currentShader = nullptr;
	Shader* m_defaultShader = nullptr;

	ID3D11BlendState* m_blendState = nullptr;
	BlendMode m_desiredBlendMode = BlendMode::ALPHA;
	ID3D11BlendState* m_blendStates[(int)(BlendMode::COUNT)] = {};
	
	Texture* m_defaultWhiteTexture = nullptr;
	Texture* m_defaultBlackTexture = nullptr;
	std::map<SamplerSlot, ID3D11SamplerState*> m_samplerState;
	std::map <SamplerSlot, SamplerMode> m_desiredSamplerMode;
	ID3D11SamplerState* m_samplerStates[(int)(SamplerMode::COUNT)] = {};

	ID3D11RasterizerState* m_rasterizerState = nullptr;
	RasterizerMode m_desiredRasterizerMode = RasterizerMode::SOLID_CULL_BACK;
	ID3D11RasterizerState* m_rasterizerStates[(int)(RasterizerMode::COUNT)] = {};

	ID3D11Texture2D* m_depthStencilTexture                                  = nullptr;
	ID3D11DepthStencilView* m_depthStencilDSV                               = nullptr;
	ID3D11ShaderResourceView* m_depthStencilSRV                             = nullptr;
	ID3D11ShaderResourceView* m_writableDepthStencilSRV                     = nullptr;
	ID3D11Texture2D* m_resolvedDepthTexture                                 = nullptr;
	ID3D11RenderTargetView* m_resolvedDepthRTV                              = nullptr;
	ID3D11ShaderResourceView* m_resolvedDepthSRV                            = nullptr;
	Shader* m_depthResolveShader                                            = nullptr;

	ID3D11DepthStencilState* m_depthStencilState                            = nullptr;
	DepthMode m_desiredDepthMode = DepthMode::READ_WRITE_LESS_EQUAL;
	ID3D11DepthStencilState* m_depthStencilStates[(int)(DepthMode::COUNT)]  = {};

	ID3D11Texture2D* m_msaaRenderTargetTexture                              = nullptr;
	ID3D11RenderTargetView* m_msaaRTV                                       = nullptr;
	ID3D11Texture2D* m_msaaNormalTexture                                    = nullptr;
	ID3D11RenderTargetView* m_msaaNormalRTV                                 = nullptr;

	ID3D11Texture2D* m_sunShadowMapTexture                                  = nullptr;
	ID3D11DepthStencilView* m_sunShadowMapDSV                               = nullptr;
	ID3D11ShaderResourceView* m_sunShadowMapSRV                             = nullptr;
	
	ID3D11Texture2D* m_dummyNormalTexture                                   = nullptr;
	ID3D11RenderTargetView* m_dummyNormalRTV                                = nullptr;

	ID3D11Texture2D* m_originalSceneTexture                                 = nullptr;
	ID3D11ShaderResourceView* m_originalSceneSRV                            = nullptr;
	ID3D11Texture2D* m_originalSceneNormal                                  = nullptr;
	ID3D11ShaderResourceView* m_originalSceneNormalSRV                      = nullptr;
	ID3D11Texture2D* m_pingPongTextures[2]                                  = { nullptr, nullptr };
	ID3D11RenderTargetView* m_pingPongRTVs[2]                               = { nullptr, nullptr };
	ID3D11ShaderResourceView* m_pingPongSRVs[2]                             = { nullptr, nullptr };
	int m_currentOutputIndex                                                = 0;
};