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
		float framesSinceStart = seconds / frameDuration;
		if (framesSinceStart >= totalFrameCount)
		{
			return m_spriteSheet.GetSpriteDefinition(m_endSpriteIndex);
		}
		int frameIndex = static_cast<int>(seconds / frameDuration);
		int currentFrame = m_startSpriteIndex + frameIndex;
		return m_spriteSheet.GetSpriteDefinition(currentFrame);
	}
	case SpriteAnimPlaybackType::PINGPONG:
	{
		// Get frames going forward and backwards and calculate cycles
		float forward = totalFrameCount;
		float backward = totalFrameCount - 2.f;
		float cycleFrameCount = forward + backward;
		float cycleDuration = cycleFrameCount * frameDuration;

		// Convert frames into cycles
		float timeAtCycle = fmodf(seconds, cycleDuration);
		float cycleFrame = timeAtCycle / frameDuration;
		int currentSpriteIndex = 0;
		if (cycleFrame < forward)
		{
			currentSpriteIndex = m_startSpriteIndex + static_cast<int>(cycleFrame);
		}
		else
		{
			float backwardsCycleFrame = cycleFrame - forward;

			// -1 is there to not repeat the first frame going forward (e.g. 4 3 2 1 0 0 1 2 3)
			currentSpriteIndex = m_endSpriteIndex - 1 - static_cast<int>(backwardsCycleFrame);	
		}
		return m_spriteSheet.GetSpriteDefinition(currentSpriteIndex);
	}
	case SpriteAnimPlaybackType::LOOP:
	{
		float cycleDuration = (totalFrameCount * frameDuration);	// TODO Rename this to a more meaningful variable
		float framesSinceStart = fmodf(seconds, cycleDuration) / frameDuration;

		int frameIndex = static_cast<int>(framesSinceStart);
		int currentFrame = m_startSpriteIndex + frameIndex;
		return m_spriteSheet.GetSpriteDefinition(currentFrame);
	}
	default:
	{
		return m_spriteSheet.GetSpriteDefinition(0);
	}
	}
}