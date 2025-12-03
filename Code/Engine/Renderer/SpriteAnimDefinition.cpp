#include "Engine/Renderer/SpriteAnimDefinition.hpp"
#include "Engine/Renderer/SpriteSheet.hpp"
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
//SpriteDefinition const& SpriteAnimDefinition::GetSpriteDefAtTime(float seconds) const
//{
//	if (m_startSpriteIndex < 0 || m_endSpriteIndex < m_startSpriteIndex)
//	{
//		return m_spriteSheet.GetSpriteDefinition(0);
//	}
//
//	if (seconds < 0.f)
//	{
//		seconds = 0.f;
//	}
//
//	int totalFrames = m_endSpriteIndex - m_startSpriteIndex;
//	
//}