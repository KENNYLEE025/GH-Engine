#include "Engine/Renderer/SpriteAnimDefinition.hpp"

//------------------------------------------------------------------------------------------------
SpriteAnimDefinition::SpriteAnimDefinition(SpriteSheet const& sheet, int startSpriteIndex, int endSpriteIndex, float framesPerSecond, SpriteAnimPlaybackType playbackType)
	: m_spriteSheet(sheet)
{
	m_startSpriteIndex = startSpriteIndex;
	m_endSpriteIndex = endSpriteIndex;
	m_framesPerSecond = framesPerSecond;
	m_playbackType = playbackType;
	
}

//------------------------------------------------------------------------------------------------
SpriteDefinition const& SpriteAnimDefinition::GetSpriteDefAtTime(float seconds) const
{
	if (m_startSpriteIndex < 0 || m_endSpriteIndex < m_startSpriteIndex)
	{
		return m_spriteSheet.GetSpriteDefinition(0);
	}

	if (seconds < 0.f)
	{
		seconds = 0.f;
		return m_spriteSheet.GetSpriteDefinition(0);
	}

	if (m_framesPerSecond <= 0)
	{
		return m_spriteSheet.GetSpriteDefinition(0);
	}	
		
	float frameDuration = 1.f / m_framesPerSecond;
	float totalFrameCount = m_endSpriteIndex - m_startSpriteIndex + 1.f;

	switch (m_playbackType)
	{
	case SpriteAnimPlaybackType::ONCE:
	{
		float framesSinceStart = totalFrameCount * seconds;
		if (framesSinceStart > totalFrameCount)
		{
			return m_spriteSheet.GetSpriteDefinition(m_endSpriteIndex);
		}
		int frameIndex = static_cast<int>(seconds / frameDuration);
		int currentFrame = m_startSpriteIndex + frameIndex;
		return m_spriteSheet.GetSpriteDefinition(currentFrame);
	}
	case SpriteAnimPlaybackType::PINGPONG:
	{
		break;
	}
	case SpriteAnimPlaybackType::LOOP:
	{
		break;
	}
	default: return m_spriteSheet.GetSpriteDefinition(0);
	}
}