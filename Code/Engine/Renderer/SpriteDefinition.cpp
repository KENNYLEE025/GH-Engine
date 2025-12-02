#include "Engine/Renderer/SpriteDefinition.hpp"

//-------------------------------------------------------------------------
AABB2 SpriteDefinition::GetUVs() const
{
	return m_UVs;
}

//-------------------------------------------------------------------------
SpriteSheet const& SpriteDefinition::GetSpriteSheet() const
{
	return *m_spriteSheet;
}