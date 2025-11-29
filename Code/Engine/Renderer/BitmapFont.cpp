#include "Engine/Renderer/BitmapFont.hpp"
#include "Engine/Renderer/SpriteDefinition.hpp"

//-----------------------------------------------------------------------------------------------
BitmapFont::BitmapFont(char const* fontFilePathNameWithNoExtension, Texture& fontTexture) :
	m_fontFilePathNamWithNoExtension(fontFilePathNameWithNoExtension),
	m_fontGlyphsSpriteSheet(fontTexture, IntVec2(16,16))
{
}

//-----------------------------------------------------------------------------------------------
Texture& BitmapFont::GetTexture() {
	return m_fontGlyphsSpriteSheet.GetTexture();
}

//-----------------------------------------------------------------------------------------------
void BitmapFont::AddVertsForText2D(std::vector<Vertex>& vertexArray, Vec2 textMins, float cellHeight, std::string const& text, Rgba8 tint, float cellAspectScale) {
	for (int i = 0; i < text.size(); i++) {
		Vec2 newCharacterPosMin = textMins + Vec2(cellHeight * m_fontDefaultAspect * cellAspectScale * i,0);
		Vec2 newCharacterPosMax = newCharacterPosMin + Vec2(cellHeight * m_fontDefaultAspect * cellAspectScale, cellHeight*cellAspectScale);
		Vec2 newCharacterUVMin;
		Vec2 newCharacterUVMax;
		m_fontGlyphsSpriteSheet.GetSpriteUVs(newCharacterUVMin, newCharacterUVMax, static_cast<int>(text[i]));

		Vertex leftDown(
			newCharacterPosMin.GetVec3(),
			tint,
			newCharacterUVMin
		);
		Vertex leftTop(
			Vec3(newCharacterPosMin.x, newCharacterPosMax.y, 0),
			tint,
			Vec2(newCharacterUVMin.x, newCharacterUVMax.y)
		);
		Vertex rightTop(
			newCharacterPosMax.GetVec3(),
			tint,
			newCharacterUVMax
		);
		Vertex rightDown(
			Vec3(newCharacterPosMax.x, newCharacterPosMin.y, 0),
			tint,
			Vec2(newCharacterUVMax.x, newCharacterUVMin.y)
		);

		vertexArray.push_back(leftDown);
		vertexArray.push_back(leftTop);
		vertexArray.push_back(rightTop);

		vertexArray.push_back(leftDown);
		vertexArray.push_back(rightTop);
		vertexArray.push_back(rightDown);
	}
}

//-----------------------------------------------------------------------------------------------
float BitmapFont::GetTextWidth(float cellHeight, std::string const& text, float cellAspectScale) {
	return text.size() * cellHeight * m_fontDefaultAspect * cellAspectScale;
}

//-----------------------------------------------------------------------------------------------
float BitmapFont::GetGlyphAspect(int elyphUnicode) const {
	return m_fontGlyphsSpriteSheet.GetSpriteDef(elyphUnicode).GetAspect();
}