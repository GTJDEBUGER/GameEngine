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
void BitmapFont::AddVertsForText2D(std::vector<Vertex>& verts, Vec2 textMins, float cellHeight, std::string const& text, Rgba8 tint, float cellAspectScale) {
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

		verts.push_back(leftDown);
		verts.push_back(leftTop);
		verts.push_back(rightTop);

		verts.push_back(leftDown);
		verts.push_back(rightTop);
		verts.push_back(rightDown);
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

	std::string processedText = "";
	const int tabSize = 4;
	for (int i = 0; i < text.size(); i++) {
		if (text[i] == '\t') {
			processedText.append(tabSize, ' ');
		}
		else {
			processedText += text[i];
		}
	}

	Strings textLines = SplitStringOnDelimiter(processedText, '\n');

	float cellWidth = cellHeight * m_fontDefaultAspect * cellAspectScale;
	float totalTextHeight = (float)textLines.size() * cellHeight;
	float totalTextWidth = 0.f;

	for (int i = 0; i < textLines.size(); i++) {
		float lineWidth = (float)textLines[i].size() * cellWidth;
		if (lineWidth > totalTextWidth) {
			totalTextWidth = lineWidth;
		}
	}

	float scale = 1.f;
	if (mode == SHRINK_TO_FIT) {
		float scaleX = box.GetDimensions().x / (totalTextWidth > 0 ? totalTextWidth : 1.f);
		float scaleY = box.GetDimensions().y / (totalTextHeight > 0 ? totalTextHeight : 1.f);
		scale = (scaleX < scaleY) ? scaleX : scaleY;
	}

	Vec2 scaledTextDimensions = Vec2(totalTextWidth * scale, totalTextHeight * scale);
	float scaledCenterXstart = Interpolate(box.m_mins.x + scaledTextDimensions.x * 0.5f, box.m_maxs.x - scaledTextDimensions.x * 0.5f, alignment.x);
	float scaledCenterYstart = Interpolate(box.m_mins.y + scaledTextDimensions.y * 0.5f, box.m_maxs.y - scaledTextDimensions.y * 0.5f, alignment.y);

	int glyphsDrawn = 0;
	float cursorY = scaledCenterYstart + scaledTextDimensions.y * 0.5f - cellHeight * scale;

	for (int lineIndex = (int)textLines.size() - 1; lineIndex >= 0; lineIndex--) {
		std::string const& line = textLines[lineIndex];

		float lineWidth = (float)line.size() * cellWidth * scale;
		float lineStartX = (scaledCenterXstart - scaledTextDimensions.x * 0.5f) + (scaledTextDimensions.x - lineWidth) * alignment.x;

		float cursorX = lineStartX;

		for (int charIndex = 0; charIndex < line.size(); charIndex++) {
			if (glyphsDrawn >= maxGlyphsToDraw) {
				return;
			}

			char c = line[charIndex];
			Vec2 posMin(cursorX, cursorY);
			Vec2 posMax = posMin + Vec2(cellWidth * scale, cellHeight * scale);

			Vec2 uvMin, uvMax;
			m_fontGlyphsSpriteSheet.GetSpriteUVs(uvMin, uvMax, static_cast<int>(c));

			verts.push_back(Vertex(Vec3(posMin.x, posMin.y, 0.f), tint, uvMin));
			verts.push_back(Vertex(Vec3(posMin.x, posMax.y, 0.f), tint, Vec2(uvMin.x, uvMax.y)));
			verts.push_back(Vertex(Vec3(posMax.x, posMax.y, 0.f), tint, uvMax));

			verts.push_back(Vertex(Vec3(posMin.x, posMin.y, 0.f), tint, uvMin));
			verts.push_back(Vertex(Vec3(posMax.x, posMax.y, 0.f), tint, uvMax));
			verts.push_back(Vertex(Vec3(posMax.x, posMin.y, 0.f), tint, Vec2(uvMax.x, uvMin.y)));

			cursorX += cellWidth * scale;
			glyphsDrawn++;
		}
		cursorY -= cellHeight * scale;
	}
}

//-----------------------------------------------------------------------------------------------
void BitmapFont::AddVertsForText3DAtOriginXForward(
	std::vector<Vertex>& verts,
	float cellHeight,
	std::string const& text,
	Rgba8 tint,
	float cellAspectScale,
	Vec2 alignment,
	int maxGlyphsToDraw) {

	std::string processedText = "";
	const int tabSize = 4;
	for (int i = 0; i < (int)text.size(); i++) {
		if (text[i] == '\t') processedText.append(tabSize, ' ');
		else processedText += text[i];
	}

	Strings textLines = SplitStringOnDelimiter(processedText, '\n');
	float cellWidth = cellHeight * m_fontDefaultAspect * cellAspectScale;
	float totalTextHeight = (float)textLines.size() * cellHeight;
	float maxLineWidth = 0.f;

	for (const std::string& line : textLines) {
		float lineWidth = (float)line.size() * cellWidth;
		if (lineWidth > maxLineWidth) maxLineWidth = lineWidth;
	}

	float startY = (maxLineWidth * alignment.x);
	float startZ = -(totalTextHeight * (1.0f - alignment.y));
	int glyphsDrawn = 0;
	float cursorZ = startZ + totalTextHeight - cellHeight;

	for (int lineIndex = 0; lineIndex < (int)textLines.size(); ++lineIndex) {
		const std::string& line = textLines[lineIndex];
		float lineWidth = (float)line.size() * cellWidth;
		float lineStartY = startY - (maxLineWidth - lineWidth) * alignment.x;

		for (int charIndex = 0; charIndex < (int)line.size(); ++charIndex) {
			if (maxGlyphsToDraw >= 0 && glyphsDrawn >= maxGlyphsToDraw) return;

			char c = line[charIndex];
			Vec2 uvMin, uvMax;
			m_fontGlyphsSpriteSheet.GetSpriteUVs(uvMin, uvMax, static_cast<int>(c));

			float f_yLeft = lineStartY - (charIndex * cellWidth);
			float f_yRight = f_yLeft - cellWidth;
			float zBottom = cursorZ;
			float zTop = cursorZ + cellHeight;

			verts.push_back(Vertex(Vec3(0.f, f_yLeft, zBottom), tint, Vec2(uvMin.x, uvMin.y)));
			verts.push_back(Vertex(Vec3(0.f, f_yRight, zTop), tint, Vec2(uvMax.x, uvMax.y)));
			verts.push_back(Vertex(Vec3(0.f, f_yRight, zBottom), tint, Vec2(uvMax.x, uvMin.y)));

			verts.push_back(Vertex(Vec3(0.f, f_yLeft, zBottom), tint, Vec2(uvMin.x, uvMin.y)));
			verts.push_back(Vertex(Vec3(0.f, f_yLeft, zTop), tint, Vec2(uvMin.x, uvMax.y)));
			verts.push_back(Vertex(Vec3(0.f, f_yRight, zTop), tint, Vec2(uvMax.x, uvMax.y)));

			float backLineLeftY = lineStartY - lineWidth;
			float b_yLeft = backLineLeftY + (charIndex * cellWidth);
			float b_yRight = b_yLeft + cellWidth;

			verts.push_back(Vertex(Vec3(0.f, b_yLeft, zBottom), tint, Vec2(uvMin.x, uvMin.y)));
			verts.push_back(Vertex(Vec3(0.f, b_yLeft, zTop), tint, Vec2(uvMin.x, uvMax.y)));
			verts.push_back(Vertex(Vec3(0.f, b_yRight, zTop), tint, Vec2(uvMax.x, uvMax.y)));

			verts.push_back(Vertex(Vec3(0.f, b_yLeft, zBottom), tint, Vec2(uvMin.x, uvMin.y)));
			verts.push_back(Vertex(Vec3(0.f, b_yRight, zTop), tint, Vec2(uvMax.x, uvMax.y)));
			verts.push_back(Vertex(Vec3(0.f, b_yRight, zBottom), tint, Vec2(uvMax.x, uvMin.y)));

			glyphsDrawn++;
		}
		cursorZ -= cellHeight;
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