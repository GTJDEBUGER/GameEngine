#pragma once
#include "Engine/Renderer/Texture.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Renderer/SpriteSheet.hpp"
#include <vector>

//-----------------------------------------------------------------------------------------------
class BitmapFont {
	friend class Renderer;

private:
	BitmapFont(char const* fontFilePathNameWithNoExtension, Texture& fontTexture);

public:
	Texture& GetTexture();
	void AddVertsForText2D(
		std::vector<Vertex>& vertexArray,
		Vec2 textMins,
		float cellHeight,
		std::string const& text,
		Rgba8 tint = Rgba8(255, 255, 255, 255),
		float cellAspectScale=1.f
	);
	float GetTextWidth(float cellHeight, std::string const& text, float cellAspectScale = 1.f);

protected:
	float GetGlyphAspect(int elyphUnicode) const;

protected:
	std::string m_fontFilePathNamWithNoExtension;
	SpriteSheet m_fontGlyphsSpriteSheet;
	float       m_fontDefaultAspect = 1.f;
};