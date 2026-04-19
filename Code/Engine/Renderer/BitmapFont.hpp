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
struct TextShadowConfig {
	bool enabled = false;
	Vec2 offset = Vec2(1.5f, -0.75f);
	float scale = 1.1f;
	Rgba8 color = Rgba8(50, 50, 50, 128);
};

struct TextStyle {
	Rgba8 color = Rgba8::WHITE;
	TextShadowConfig shadow;
};

struct GlyphInfo {
	char c;
	TextStyle style;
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
	Rgba8 ParseColorFromStyleString(std::string const& colorStr, Rgba8 const& defaultColor);
	TextShadowConfig ParseShadowFromStyleString(std::string const& shadowStr, TextShadowConfig const& defaultShadowConfig);
	TextStyle ParseStyleTag(std::string const& styleContent, TextStyle const& baseStyle);

protected:
	std::string m_fontFilePathNamWithNoExtension;
	SpriteSheet m_fontGlyphsSpriteSheet;
	float       m_fontDefaultAspect = 1.f;
};