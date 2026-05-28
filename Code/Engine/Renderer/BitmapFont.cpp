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
	for (int i = 0; i < (int)text.size(); i++) {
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
Rgba8 BitmapFont::ParseColorFromBuffer(char const* start, char const* end) {
	int colors[3] = { 255, 255, 255 };
	int colorIndex = 0;
	int currentVal = 0;
	bool hasVal = false;

	for (char const* p = start; p < end && colorIndex < 3; ++p) {
		if (*p >= '0' && *p <= '9') {
			currentVal = (currentVal * 10) + (*p - '0');
			hasVal = true;
		}
		else if (*p == ',') {
			colors[colorIndex++] = currentVal;
			currentVal = 0;
			hasVal = false;
		}
	}
	if (hasVal && colorIndex < 3) colors[colorIndex] = currentVal;

	return Rgba8((unsigned char)colors[0], (unsigned char)colors[1], (unsigned char)colors[2]);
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

	std::vector<std::vector<GlyphInfo>> lines;
	lines.push_back(std::vector<GlyphInfo>());

	TextStyle currentStyle;
	currentStyle.color = tint;
	std::vector<TextStyle> styleStack;
	styleStack.push_back(currentStyle);

	for (int i = 0; i < (int)text.size(); ++i) {
		if (text[i] == '\n') {
			lines.push_back(std::vector<GlyphInfo>());
		}
		else if (text[i] == '\t') {
			for (int t = 0; t < 4; ++t) lines.back().push_back({ ' ', currentStyle });
		}
		else if (text[i] == '<') {
			if (strncmp(&text[i], "<style:", 7) == 0) {
				int endPos = (int)text.find('>', i);
				if (endPos != -1) {
					std::string styleContent = text.substr(i + 7, endPos - (i + 7));
					currentStyle = ParseStyleTag(styleContent, currentStyle);
					styleStack.push_back(currentStyle);
					i = endPos;
					continue;
				}
			}
			else if (strncmp(&text[i], "</style>", 8) == 0) {
				if (styleStack.size() > 1) styleStack.pop_back();
				currentStyle = styleStack.back();
				i += 7;
				continue;
			}
			lines.back().push_back({ text[i], currentStyle });
		}
		else {
			lines.back().push_back({ text[i], currentStyle });
		}
	}

	float cellWidth = cellHeight * m_fontDefaultAspect * cellAspectScale;
	float totalTextHeight = (float)lines.size() * cellHeight;
	float maxLineWidth = 0.f;

	for (auto const& line : lines) {
		float w = (float)line.size() * cellWidth;
		if (w > maxLineWidth) maxLineWidth = w;
	}

	float scale = 1.f;
	Vec2 boxDims = box.GetDimensions();
	if (mode == SHRINK_TO_FIT) {
		float scaleX = (maxLineWidth > 0) ? boxDims.x / maxLineWidth : 1.f;
		float scaleY = (totalTextHeight > 0) ? boxDims.y / totalTextHeight : 1.f;
		scale = (scaleX < scaleY) ? scaleX : scaleY;
		if (scale > 1.f) scale = 1.f;
	}

	float scaledLineHeight = cellHeight * scale;
	float scaledCellWidth = cellWidth * scale;

	Vec2 contentSize(maxLineWidth * scale, totalTextHeight * scale);
	float startX = box.m_mins.x + (boxDims.x - contentSize.x) * alignment.x;
	float startY = box.m_mins.y + (boxDims.y - contentSize.y) * alignment.y;

	verts.reserve(verts.size() + (text.size() * 12));

	auto pushQuad = [&verts](Vec2 const& pMin, Vec2 const& pMax, Vec2 const& uvMin, Vec2 const& uvMax, Rgba8 const& color) {
		verts.push_back(Vertex(Vec3(pMin.x, pMin.y, 0.f), color, uvMin));
		verts.push_back(Vertex(Vec3(pMax.x, pMin.y, 0.f), color, Vec2(uvMax.x, uvMin.y)));
		verts.push_back(Vertex(Vec3(pMax.x, pMax.y, 0.f), color, uvMax));

		verts.push_back(Vertex(Vec3(pMin.x, pMin.y, 0.f), color, uvMin));
		verts.push_back(Vertex(Vec3(pMax.x, pMax.y, 0.f), color, uvMax));
		verts.push_back(Vertex(Vec3(pMin.x, pMax.y, 0.f), color, Vec2(uvMin.x, uvMax.y)));
	};

	int glyphsDrawn = 0;
	for (int i = 0; i < (int)lines.size(); ++i) {
		const auto& line = lines[i];
		float lineWidth = (float)line.size() * scaledCellWidth;
		float cursorY = startY + contentSize.y - ((float)(i + 1) * scaledLineHeight);
		float lineStartX = startX + (contentSize.x - lineWidth) * alignment.x;

		float cursorX = lineStartX;
		for (const auto& glyph : line) {
			if (glyph.style.shadow.enabled && glyphsDrawn + (&glyph - &line[0]) < maxGlyphsToDraw) {
				Vec2 uvMin, uvMax;
				m_fontGlyphsSpriteSheet.GetSpriteUVs(uvMin, uvMax, (int)glyph.c);

				Vec2 pMin(cursorX, cursorY);
				Vec2 pMax(cursorX + scaledCellWidth, cursorY + scaledLineHeight);
				Vec2 center = (pMin + pMax) * 0.5f;
				Vec2 halfDims = (pMax - pMin) * 0.5f * glyph.style.shadow.scale;

				Vec2 sMin = center - halfDims + glyph.style.shadow.offset;
				Vec2 sMax = center + halfDims + glyph.style.shadow.offset;

				pushQuad(sMin, sMax, uvMin, uvMax, glyph.style.shadow.color);
			}
			cursorX += scaledCellWidth;
		}

		cursorX = lineStartX;
		for (const auto& glyph : line) {
			if (glyphsDrawn >= maxGlyphsToDraw) return;

			Vec2 uvMin, uvMax;
			m_fontGlyphsSpriteSheet.GetSpriteUVs(uvMin, uvMax, (int)glyph.c);

			Vec2 pMin(cursorX, cursorY);
			Vec2 pMax(cursorX + scaledCellWidth, cursorY + scaledLineHeight);

			pushQuad(pMin, pMax, uvMin, uvMax, glyph.style.color);

			cursorX += scaledCellWidth;
			glyphsDrawn++;
		}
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

//-----------------------------------------------------------------------------------------------
Rgba8 BitmapFont::ParseColorFromStyleString(std::string const& colorStr, Rgba8 const& defaultColor) {
	Rgba8 color = defaultColor;
	color.SetFromText(colorStr.data());
	return color;
}

//-----------------------------------------------------------------------------------------------
TextShadowConfig BitmapFont::ParseShadowFromStyleString(std::string const& shadowStr, TextShadowConfig const& defaultShadowConfig) {
	TextShadowConfig config;

	Strings tokens = SplitStringOnDelimiter(shadowStr, ' ');
	if (tokens.size() >= 1) {
		config.enabled = tokens[0].data()[0] == 't' || tokens[0].data()[0] == 'T';
	}
	if (tokens.size() >= 2) {
		config.offset.SetFromText(tokens[1].data());
	}
	if (tokens.size() >= 3) {
		config.scale = std::stof(tokens[2]);
	}
	if (tokens.size() >=4) {
		config.color = ParseColorFromStyleString(tokens[3], defaultShadowConfig.color);
	}
	return config;
}

//-----------------------------------------------------------------------------------------------
TextStyle BitmapFont::ParseStyleTag(std::string const& styleContent, TextStyle const& baseStyle) {
	TextStyle newStyle = baseStyle;
	Strings properties = SplitStringOnDelimiter(styleContent, ';');

	for (const std::string& prop : properties) {
		size_t equalPos = prop.find('=');
		if (equalPos != std::string::npos) {
			std::string key = prop.substr(0, equalPos);
			std::string value = prop.substr(equalPos + 1);

			if (key == "color") {
				newStyle.color = ParseColorFromStyleString(value, Rgba8::WHITE);
			}
			else if (key == "shadow") {
				newStyle.shadow = ParseShadowFromStyleString(value, TextShadowConfig());
			}
		}
	}
	return newStyle;
}