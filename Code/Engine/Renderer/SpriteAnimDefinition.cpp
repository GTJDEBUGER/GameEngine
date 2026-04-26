#include "Engine/Renderer/SpriteAnimDefinition.hpp"

//-----------------------------------------------------------------------------------------------
SpriteAnimDefinition::SpriteAnimDefinition(
	SpriteSheet const& sheet,
	int startSpriteIndex,
	int endSpriteIndex,
	float framesPerSecond,
	SpriteAnimPlaybackType playbackType)
	: m_spriteSheet(sheet)
	, m_startSpriteIndex(startSpriteIndex)
	, m_endSpriteIndex(endSpriteIndex)
	, m_secondsPerFrame(1.f / framesPerSecond)
	, m_playbackType(playbackType) {
}

//-----------------------------------------------------------------------------------------------
SpriteDefinition const& SpriteAnimDefinition::GetSpriteDefAtTime(float seconds) const {
	int totalFrames = m_endSpriteIndex - m_startSpriteIndex + 1;
	int currentFrame = static_cast<int>(seconds / m_secondsPerFrame);
	switch (m_playbackType) {
	case SpriteAnimPlaybackType::ONCE:
		if (currentFrame >= totalFrames) {
			currentFrame = totalFrames - 1;
		}
		break;
	case SpriteAnimPlaybackType::LOOP:
		currentFrame = currentFrame % totalFrames;
		break;
	case SpriteAnimPlaybackType::PINGPONG:
	{
		int pingPongFrameCount = (totalFrames - 1) * 2;
		currentFrame = currentFrame % pingPongFrameCount;
		if (currentFrame >= totalFrames) {
			currentFrame = pingPongFrameCount - currentFrame;
		}
		break;
	}
	default:
		break;
	}
	int spriteIndex = m_startSpriteIndex + currentFrame;
	return m_spriteSheet.GetSpriteDef(spriteIndex);
}

//-----------------------------------------------------------------------------------------------
SpriteDefinition const& SpriteAnimDefinition::GetSpriteDefAtFraction(float fraction) const {
	int totalFrames = m_endSpriteIndex - m_startSpriteIndex + 1;
	int currentFrame = static_cast<int>(fraction * totalFrames);
	switch (m_playbackType) {
	case SpriteAnimPlaybackType::ONCE:
		if (currentFrame >= totalFrames) {
			currentFrame = totalFrames - 1;
		}
		break;
	case SpriteAnimPlaybackType::LOOP:
		currentFrame = currentFrame % totalFrames;
		break;
	case SpriteAnimPlaybackType::PINGPONG:
	{
		int pingPongFrameCount = (totalFrames - 1) * 2;
		currentFrame = currentFrame % pingPongFrameCount;
		if (currentFrame >= totalFrames) {
			currentFrame = pingPongFrameCount - currentFrame;
		}
		break;
	}
	default:
		break;
	}
	int spriteIndex = m_startSpriteIndex + currentFrame;
	return m_spriteSheet.GetSpriteDef(spriteIndex);
}

//-----------------------------------------------------------------------------------------------
float SpriteAnimDefinition::GetDuration() const {
	int totalFrames = m_endSpriteIndex - m_startSpriteIndex + 1;
	return totalFrames * m_secondsPerFrame;
}