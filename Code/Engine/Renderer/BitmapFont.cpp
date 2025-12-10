#include "Engine/Renderer/BitmapFont.hpp"
#include "Engine/Renderer/SpriteDefinition.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Core/StringUtils.hpp"
#include "Engine/Math/MathUtils.hpp"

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
void BitmapFont::AddVertsForTextBox2D(
	std::vector<Vertex>& verts,
	std::string const& text,
	AABB2 const& box,
	float cellHeight,
	Rgba8 tint,
	float cellAspectScale,
	Vec2 alignment,
	TextBoxMode mode,
	int maxGlyphsToDraw) {
	Strings textLines = SplitStringOnDelimiter(text, '\n');
	
	float cellWidth = cellHeight * m_fontDefaultAspect * cellAspectScale;
	float totalTextHeight = cellHeight * textLines.size();
	float totalTextWidth = 0.f;
	for (int i = 0; i < textLines.size(); i++) {
		float lineWidth = textLines[i].size() * cellWidth;
		if (lineWidth > totalTextWidth) {
			totalTextWidth = lineWidth;
		}
	}

	float scale = 1.f;
	if (mode == SHRINK_TO_FIT) {
		float scaleX = box.GetDimensions().x / totalTextWidth;
		float scaleY = box.GetDimensions().y / totalTextHeight;
		scale = scaleX < scaleY ? scaleX : scaleY;
	}

	Vec2 boxDimensions = box.GetDimensions();
	Vec2 scaledTextDimensions = Vec2(totalTextWidth * scale, totalTextHeight * scale);
	float scaledCenterXstart = Interpolate(box.m_mins.x + scaledTextDimensions.x * 0.5f, box.m_maxs.x - scaledTextDimensions.x*0.5f, alignment.x);
	float scaledCenterYstart = Interpolate(box.m_mins.y + scaledTextDimensions.y * 0.5f, box.m_maxs.y - scaledTextDimensions.y * 0.5f, alignment.y);

	int glyphsDrawn = 0;
	float cursorY = scaledCenterYstart + scaledTextDimensions.y*0.5f - cellHeight*scale;
	for (int lineIndex = static_cast<int>(textLines.size()) - 1; lineIndex > -1; lineIndex--) {
		float cursorX = Interpolate(
			scaledCenterXstart - scaledTextDimensions.x*0.5f,
			scaledCenterXstart + scaledTextDimensions.x*0.5f - textLines[lineIndex].size() * cellWidth * scale, alignment.x
		);
		for (int charIndex = 0; charIndex < textLines[lineIndex].size(); charIndex++) {
			if (glyphsDrawn >= maxGlyphsToDraw) {
				return;
			}
			Vec2 newCharacterPosMin = Vec2(cursorX, cursorY);
			Vec2 newCharacterPosMax = newCharacterPosMin + Vec2(cellWidth * scale, cellHeight * scale);
			Vec2 newCharacterUVMin;
			Vec2 newCharacterUVMax;
			m_fontGlyphsSpriteSheet.GetSpriteUVs(newCharacterUVMin, newCharacterUVMax, static_cast<int>(textLines[lineIndex][charIndex]));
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
			verts.push_back(leftDown);
			verts.push_back(leftTop);
			verts.push_back(rightTop);
			verts.push_back(leftDown);
			verts.push_back(rightTop);
			verts.push_back(rightDown);
			cursorX += cellWidth * scale;
			glyphsDrawn++;
		}
		cursorY -= cellHeight * scale;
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