#pragma once

#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec3.hpp"

//-----------------------------------------------------------------------------------------------
struct Vertex
{
public:
	Vec3	m_position;
	Rgba8	m_color;
	Vec2	m_uvTexCoords;

public:
	~Vertex() {}
	Vertex() {}
	Vertex(Vertex const& copyFrom);
	explicit Vertex(Vec3 const& position, Rgba8 const& color, Vec2 const& uvTexCoords);
};