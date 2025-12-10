#pragma once

#define WIN32_LEAN_AND_MEAN
#include <windows.h>	
#include <vector>

//-----------------------------------------------------------------------------------------------
struct Rgba8;
struct Vertex;
struct Vec2;
struct IntVec2;
class Camera;
class Texture;
class BitmapFont;

//-----------------------------------------------------------------------------------------------
enum class BlendMode {
	ALPHA,
	ADDITIVE
};

struct RendererConfig {
	bool m_isEnabled = true;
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

	void CreateRenderingContext();
	void ClearScreen(Rgba8 const& clearColor);
	void BeginCamera(Camera const& camera);
	void EndCamera(Camera const& camera);
	void DrawVertexArray(int numVertexes, Vertex const* vertexes);
	void DrawVertexArray(std::vector<Vertex> const& verts);

	Texture* GetTextureForFileName(char const* imageFilePath);
	Texture* CreateOrGetTextureFromFile(char const* imageFilePath);
	Texture* CreateTextureFromFile(char const* imageFilePath);
	Texture* CreateTextureFromData(char const* name, IntVec2 dimensions, int bytesPerTexel, uint8_t* texelData);
	void BindTexture(Texture* texture);
	BitmapFont* GetFontForFileName(char const* bitmapFontFilePathWithNoExtension);
	BitmapFont* CreateOrGetBitmapFontFromFile(char const* bitmapFontFilePathWithNoExtension);
	BitmapFont* CreateFontFromFile(char const* bitmapFontFilePathWithNoExtension);
	void SetBlendMode(BlendMode blendMode);

public:
	RendererConfig m_config;
	std::vector<Texture*> m_loadedTextures;
	std::vector<BitmapFont*> m_loadedFonts;
};