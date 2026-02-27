#pragma once
#include "Engine/Math/Vec2.hpp"

//-----------------------------------------------------------------------------------------------
struct AABB2 
{
public:
	Vec2 m_mins;
	Vec2 m_maxs;

public:
	static const AABB2 ZERO_TO_ONE;

public:
	AABB2() {}
	~AABB2() {}
	
	AABB2(AABB2 const& copyFrom);

	explicit	AABB2(float minX, float minY, float maxX, float maxY);
	explicit	AABB2(const Vec2& mins, const Vec2& maxs);

	// Accessors (const methods)
	bool		IsPointInside(const Vec2& point) const;
	Vec2 const	GetCenter() const;
	Vec2 const	GetDimensions() const;
	Vec2 const	GetNearestPoint(Vec2 const& referencePoisitoin) const;
	Vec2 const	GetPointAtUV(Vec2 const& uv) const;
	Vec2 const	GetUVForPoint(Vec2 const& point) const;

	// Mutators (non-const methods)
	void		Translate(Vec2 const& translatonToApply);
	void		SetCenter(Vec2 const& newCenter);
	void		SetDimensions(Vec2 const& newDimensions);
	void		StretchToIncludePoint(Vec2 const& point);
};