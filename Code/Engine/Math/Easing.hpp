#pragma once

//-----------------------------------------------------------------------------------------------
// Smooth Start
float SmoothStart1(float t);	// t	(Identity)
float SmoothStart2(float t);	// t^2
float SmoothStart3(float t);	// t^3
float SmoothStart4(float t);	// t^4
float SmoothStart5(float t);	// t^5
float SmoothStart6(float t);	// t^6

//-----------------------------------------------------------------------------------------------
// Smooth Stop
float SmoothStop2(float t);		// 1 - (1 - t)^2
float SmoothStop3(float t);		// 1 - (1 - t)^3
float SmoothStop4(float t);		// 1 - (1 - t)^4
float SmoothStop5(float t);		// 1 - (1 - t)^5
float SmoothStop6(float t);		// 1 - (1 - t)^6

//-----------------------------------------------------------------------------------------------
// Smooth SmoothStep
float SmoothStep3(float t);		// 3x^2 - 2x^3
float SmoothStep5(float t);		// 6x^5 - 10x^4 - 10x^3

//-----------------------------------------------------------------------------------------------
// Hesitate
float Hesitate3(float t);
float Hesitate5(float t);

//-----------------------------------------------------------------------------------------------
// Custom Easing functions
float CustomEasingFunctions(float t);