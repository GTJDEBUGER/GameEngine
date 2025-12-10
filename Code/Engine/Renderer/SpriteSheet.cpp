#include "Engine/Renderer/SpriteSheet.hpp"
#include "Engine/Renderer/Texture.hpp"
#include "Engine/Renderer/SpriteDefinition.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"

//-----------------------------------------------------------------------------------------------
SpriteSheet::SpriteSheet(Texture& texture, IntVec2 const& simplerGridLayout)
	: m_texture(texture) {
	int spriteCountX = simplerGridLayout.x;
	int spriteCountY = simplerGridLayout.y;
	int totalSprites = spriteCountX * spriteCountY;
	
	float uCorrection = 1.f / (128.f * texture.GetDimensions().x);
	float vCorrection = 1.f / (128.f * texture.GetDimensions().y);
	for (int spriteIndex = totalSprites - 1; spriteIndex > -1; spriteIndex--) {
		int spriteX = spriteCountX - 1 - spriteIndex % spriteCountX;
		int spriteY = spriteIndex / spriteCountX;
		Vec2 uvAtMins = Vec2((float)spriteX / (float)spriteCountX + uCorrection, (float)spriteY / (float)spriteCountY + vCorrection);
		Vec2 uvAtMaxs = Vec2((float)(spriteX + 1) / (float)spriteCountX - uCorrection, (float)(spriteY + 1) / (float)spriteCountY - vCorrection);
		SpriteDefinition newSpriteDef(*this, spriteIndex, uvAtMins, uvAtMaxs);
		m_spriteDefs.push_back(newSpriteDef);
	}
}

//-----------------------------------------------------------------------------------------------
Texture& SpriteSheet::GetTexture() const {
	return m_texture;
}

//-----------------------------------------------------------------------------------------------
int SpriteSheet::GetNumSprites() const {
	return static_cast<int>(m_spriteDefs.size());
}

//-----------------------------------------------------------------------------------------------
SpriteDefinition const& SpriteSheet::GetSpriteDef(int spriteIndex) const {
	GUARANTEE_OR_DIE(spriteIndex >= 0 && spriteIndex < GetNumSprites(), "spriteIndex out of range");
	return m_spriteDefs[spriteIndex];
}

//-----------------------------------------------------------------------------------------------
void SpriteSheet::GetSpriteUVs(Vec2& out_uvAtMins, Vec2& out_uvAtMaxs, int spriteIndex) const {
	GUARANTEE_OR_DIE(spriteIndex >= 0 && spriteIndex < GetNumSprites(), "spriteIndex out of range");
	m_spriteDefs[spriteIndex].GetUvs(out_uvAtMins, out_uvAtMaxs);
}

//-----------------------------------------------------------------------------------------------
AABB2 SpriteSheet::GetSpriteUVs(int spriteIndex) const {
	GUARANTEE_OR_DIE(spriteIndex >= 0 && spriteIndex < GetNumSprites(), "spriteIndex out of range");
	return m_spriteDefs[spriteIndex].GetUvs();
}