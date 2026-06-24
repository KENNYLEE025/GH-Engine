#include "Engine/Math/BezierUtils.hpp"

#include "Engine/Math/MathUtils.hpp"

float ComputeCubicBezier1D(float A, float B, float C, float D, float t)
{
	float Q = Interpolate(A, B, t);			// t in terms of A and B
	float R = Interpolate(B, C, t);			// t in terms of B and C
	float S = Interpolate(C, D, t);			// t in terms of C and D

	float E = Interpolate(Q, R, t);			// t in terms of Q and R
	float F = Interpolate(R, S, t);			// t in terms of R and S

	float result = Interpolate(E, F, t);	// t in terms of E and F
	return result;
}

float ComputeQuinticBezier1D(float A, float B, float C, float D, float E, float F, float t)
{
	float G = Interpolate(A, B, t);			// t in terms of A and B
	float H = Interpolate(B, C, t);			// t in terms of B and C
	float I = Interpolate(C, D, t);			// t in terms of C and D
	float J = Interpolate(D, E, t);			// t in terms of D and E
	float K = Interpolate(E, F, t);			// t in terms of E and F

	float L = Interpolate(G, H, t);			// t in terms of G and H
	float M = Interpolate(H, I, t);			// t in terms of H and I
	float N = Interpolate(I, J, t);			// t in terms of I and J
	float O = Interpolate(J, K, t);			// t in terms of J and K

	float X = Interpolate(L, M, t);			// t in terms L of and M
	float Y = Interpolate(M, N, t);			// t in terms M of and N
	float Z = Interpolate(N, O, t);			// t in terms N of and O

	float Q = Interpolate(X, Y, t);			// t in terms of X and Y
	float R = Interpolate(Y, Z, t);			// t in terms of Y and Z

	float result = Interpolate(Q, R, t);	// t in terms of Q and R
	return result;
}