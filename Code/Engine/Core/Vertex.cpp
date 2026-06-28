#include "Engine/Core/Vertex.hpp"
#include "Engine/Math/MathUtils.hpp"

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

//-----------------------------------------------------------------------------------------------
VertexPCUTBN::VertexPCUTBN(VertexPCUTBN const& copyFrom)
	: m_position(copyFrom.m_position)
	, m_color(copyFrom.m_color)
	, m_uvTexCoords(copyFrom.m_uvTexCoords)
	, m_tangent(copyFrom.m_tangent)
	, m_bitangent(copyFrom.m_bitangent)
	, m_normal(copyFrom.m_normal)
{
}

//-----------------------------------------------------------------------------------------------
VertexPCUTBN::VertexPCUTBN(Vec3 const& position, Rgba8 const& color, Vec2 const& uvTexCoords, Vec3 const& tangent, Vec3 const& bitangent, Vec3 const& normal)
	: m_position( position )
	, m_color( color )
	, m_uvTexCoords (uvTexCoords ) 
	, m_tangent( tangent )
	, m_bitangent (bitangent)
	, m_normal( normal )
{
}

//-----------------------------------------------------------------------------------------------
VertexPCUTBN::VertexPCUTBN(float px, float py, float pz, unsigned char r, unsigned char g, unsigned char b, unsigned char a, float u, float v, float tx, float ty, float tz, float bx, float by, float bz, float nx, float ny, float nz)
	: m_position(px, py, pz)
	, m_color(r, g, b, a)
	, m_uvTexCoords(u, v)
	, m_tangent(tx, ty, tz)
	, m_bitangent(bx, by, bz)
	, m_normal(nx, ny, nz)
{
}