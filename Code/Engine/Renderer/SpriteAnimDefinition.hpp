#pragma once
#include "Engine/Renderer/SpriteSheet.hpp"
#include "Engine/Renderer/SpriteDefinition.hpp"

//-----------------------------------------------------------------------------------------------
enum class SpriteAnimPlaybackType {
	ONCE,
	LOOP,
	PINGPONG
};

//-----------------------------------------------------------------------------------------------
class SpriteAnimDefinition {
public:
	SpriteAnimDefinition(
		SpriteSheet const& sheet,
		int startSpriteIndex,
		int endSpriteIndex,
		float framesPerSecond,
		SpriteAnimPlaybackType playbackType = SpriteAnimPlaybackType::LOOP
	);
	SpriteDefinition const& GetSpriteDefAtTime(float seconds) const;
	SpriteDefinition const& GetSpriteDefAtFraction(float fraction) const;
	float GetDuration() const;

private:
	SpriteSheet const&     m_spriteSheet;
	int                    m_startSpriteIndex = -1;
	int                    m_endSpriteIndex = -1;
	float                  m_secondsPerFrame = 1.f;
	SpriteAnimPlaybackType m_playbackType = SpriteAnimPlaybackType::LOOP;
};