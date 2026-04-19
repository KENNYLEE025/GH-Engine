#include "Engine/Math/Easing.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/BezierUtils.hpp"

//-----------------------------------------------------------------------------------------------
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
	float inverseT = (1 - t);
	float inverseT2 = inverseT * inverseT;
	return 1.f - inverseT2;
}

//-----------------------------------------------------------------------------------------------
float SmoothStop3(float t)
{
	float inverseT = (1 - t);
	float inverseT2 = inverseT * inverseT;
	return 1.f - (inverseT2 * inverseT);
}

//-----------------------------------------------------------------------------------------------
float SmoothStop4(float t)
{
	float inverseT = (1 - t);
	float inverseT2 = inverseT * inverseT;
	float inverseT4 = inverseT2 * inverseT2;
	return 1.f - inverseT4;
}

//-----------------------------------------------------------------------------------------------
float SmoothStop5(float t)
{
	float inverseT = (1 - t);
	float inverseT2 = inverseT * inverseT;
	float inverseT4 = inverseT2 * inverseT2;
	return 1.f - (inverseT4 * inverseT);
}

//-----------------------------------------------------------------------------------------------
float SmoothStop6(float t)
{
	float inverseT = (1 - t);
	float inverseT2 = inverseT * inverseT;
	float inverseT4 = inverseT2 * inverseT2;
	return 1.f - (inverseT4 * inverseT2);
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
	// 6x^5 - 15x^4 + 10x^3
	return 6.f * (t * t * t * t * t) - 15.f * (t * t * t * t) + 10.f * (t * t * t);
}

//-----------------------------------------------------------------------------------------------
float Hesitate3(float t)
{
	// B3​(t) = ((1 - t)^3)A + 3 * (((1−t)^2) * t)B + (3(1−t) * t^2)C + (t^3)D
	// return 3.f*t - 6.f*t*t + 4.f*t*t*t;
	return ComputeCubicBezier1D(0.f, 1.f, 0.f, 1.f, t);
}

//-----------------------------------------------------------------------------------------------
float Hesitate5(float t)
{
	//B5​(t) = ((1 − t)^5)A + (5(1 − t)^4 * t)B + (10(1 − t)^3 * t^2)C + (10(1 − t)^2 * t^3)D + (5(1 − t) * t^4)E+ (t^5)F
	//return  5.f*t - 20.f*t2 + 40.f*t3 - 40.f*t4 + 16.f*t5;
	return ComputeQuinticBezier1D(0.f, 1.f, 0.f, 1.f, 0.f, 1.f, t);
}

//-----------------------------------------------------------------------------------------------
float CustomEasingFunctions(float t)
{
	return t + 0.2f * SinDegrees(10.f * t) * (1.f - t);
}
