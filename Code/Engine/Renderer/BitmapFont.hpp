#pragma once
#include "Engine/Renderer/Texture.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Renderer/SpriteSheet.hpp"
#include <vector>

//-----------------------------------------------------------------------------------------------
enum TextBoxMode {
	SHRINK_TO_FIT,
	OVERRUN,
};

//-----------------------------------------------------------------------------------------------
struct GlyphInfo {
	char c;
	Rgba8 color;
};

//-----------------------------------------------------------------------------------------------
class BitmapFont {
	friend class Renderer;

private:
	BitmapFont(char const* fontFilePathNameWithNoExtension, Texture& fontTexture);

public:
	Texture& GetTexture();
	void AddVertsForText2D(
		std::vector<Vertex>& verts,
		Vec2 textMins,
		float cellHeight,
		std::string const& text,
		Rgba8 tint = Rgba8::WHITE,
		float cellAspectScale=1.f
	);
	Rgba8 ParseColorFromBuffer(char const* start, char const* end);
	void AddVertsForTextBox2D(
		std::vector<Vertex>& verts,
		std::string const& text,
		AABB2 const& box,
		float cellHeight,
		Rgba8 tint = Rgba8::WHITE,
		float cellAspectScale = 1.f,
		Vec2 alignment = Vec2(0.5f, 0.5f),
		TextBoxMode mode = SHRINK_TO_FIT,
		int maxGlyphsToDraw = INT32_MAX
	);
	void AddVertsForText3DAtOriginXForward(
		std::vector<Vertex>& verts,
		float cellHeight,
		std::string const& text,
		Rgba8 tint = Rgba8::WHITE,
		float cellAspectScale = 1.f,
		Vec2 alignment = Vec2(0.5f, 0.5f),
		int maxGlyphsToDraw = INT32_MAX
	);
	float GetTextWidth(float cellHeight, std::string const& text, float cellAspectScale = 1.f);

protected:
	float GetGlyphAspect(int elyphUnicode) const;

protected:
	std::string m_fontFilePathNamWithNoExtension;
	SpriteSheet m_fontGlyphsSpriteSheet;
	float       m_fontDefaultAspect = 1.f;
};