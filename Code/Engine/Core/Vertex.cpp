#include "Engine/Core/Vertex.hpp"

//-----------------------------------------------------------------------------------------------
Vertex::Vertex( Vertex const& copyFrom )
	: m_position( copyFrom.m_position)
	, m_color( copyFrom.m_color )
	, m_uvTexCoords( copyFrom.m_uvTexCoords )
{
}

//-----------------------------------------------------------------------------------------------
Vertex::Vertex( Vec3 const& position, Rgba8 const& color, Vec2 const& uvTexCoords )
	: m_position( position )
	, m_color( color )
	, m_uvTexCoords( uvTexCoords )
{
}