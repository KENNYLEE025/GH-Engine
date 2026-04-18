#include "Engine/Math/Easing.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/BezierUtils.hpp"

float SmoothStart1(float t)
{
	return t;
}

//-----------------------------------------------------------------------------------------------
float SmoothStart2(float t)
{
	return t * t;
}

//-----------------------------------------------------------------------------------------------
float SmoothStart3(float t)
{
	return t * t * t;
}

//-----------------------------------------------------------------------------------------------
float SmoothStart4(float t)
{
	return t * t * t * t;
}

//-----------------------------------------------------------------------------------------------
float SmoothStart5(float t)
{
	return t * t * t * t * t;
}

//-----------------------------------------------------------------------------------------------
float SmoothStart6(float t)
{
	return t * t * t * t * t * t;
}

//-----------------------------------------------------------------------------------------------
float SmoothStop2(float t)
{
	return 1.f - ((1.f - t) * (1.f - t));
}

//-----------------------------------------------------------------------------------------------
float SmoothStop3(float t)
{
	return 1.f - ((1.f - t) * (1.f - t) * (1.f - t));
}

//-----------------------------------------------------------------------------------------------
float SmoothStop4(float t)
{
	return 1.f - ((1.f - t) * (1.f - t) * (1.f - t) * (1.f - t));
}

//-----------------------------------------------------------------------------------------------
float SmoothStop5(float t)
{
	return 1.f - ((1.f - t) * (1.f - t) * (1.f - t) * (1.f - t) * (1.f - t));
}

//-----------------------------------------------------------------------------------------------
float SmoothStop6(float t)
{
	return 1.f - ((1.f - t) * (1.f - t) * (1.f - t) * (1.f - t) * (1.f - t) - (1.f - t));
}

//-----------------------------------------------------------------------------------------------
float SmoothStep3(float t)
{
	// return ComputeCubicBezier1D(0.f, 0.f, 1.f, 1.f, t)
	// return Interpolate(SmoothStart2(t), SmoothStop2(t), t)
	return 3.f * (t * t) - 2.f * (t * t * t);
}

//-----------------------------------------------------------------------------------------------
float SmoothStep5(float t)
{
	// return ComputeQuinticBezier1D(0.f, 0.f, 0.f, 1.f, 1.f, 1.f, t);
	return 6.f * (t * t * t * t * t) - 15.f * (t * t * t * t) + 10.f * (t * t * t);
}

//-----------------------------------------------------------------------------------------------
float Hesitate3(float t)
{
	return ComputeCubicBezier1D(0.f, 1.f, 0.f, 1.f, t);
}

//-----------------------------------------------------------------------------------------------
float Hesitate5(float t)
{
	return ComputeQuinticBezier1D(0.f, 1.f, 0.f, 1.f, 0.f, 1.f, t);
}

float CustomEasingFunctions(float t)
{
	return t;
}
