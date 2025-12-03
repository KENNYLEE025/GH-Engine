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

}