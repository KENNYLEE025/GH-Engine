#include "Engine/Core/Vertex.hpp"

Vertex::Vertex( Vertex const& copyFrom )
	: m_pos( copyFrom.m_pos )
	, m_color( copyFrom.m_color )
	, m_uvTexCoords( copyFrom.m_uvTexCoords )
{
}

Vertex::Vertex( Vec3 const& position, Rgba8 const& color, Vec2 const& uvTexCoords )
	: m_pos( position )
	, m_color( color )
	, m_uvTexCoords( uvTexCoords )
{
}

