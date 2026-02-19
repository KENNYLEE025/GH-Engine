#include "Engine/Math/Mat44.hpp"

#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
//-----------------------------------------------------------------------------------------------
// A 4x4 Homogeneous 2D/3D transformation matrix, stored basis-major in memory (Ix, Iy, Iz, Iw, Jx, Jy...).
// Note: we specifically DO NOT provide an operator* overload, since doing so would require a
// decision to commit the Mat44 to only work correctly with EITHER column-major or row-major style 
// style notation. They demand two different ways of writing operator*, and in order to implement an operator*, 
// we are forced to make a notational commitment. This is certainly ambiguous to the reader and, at the very least, 
// potentially confusing. Instead, we prefer to use method names, such as "Append", which are more neutral 
// (e.g. multiply a new matrix "on the right in column- notation / on the left in row-notation".

//-----------------------------------------------------------------------------------------------
Mat44::Mat44()
{
	for (int matIndex = 0; matIndex < 16; matIndex++)
	{
		m_values[matIndex] = 0.f;
	}

	// Set identity value to 1.f
	m_values[Ix] = 1.f;
	m_values[Jy] = 1.f;
	m_values[Kz] = 1.f;
	m_values[Tw] = 1.f;
}

//-----------------------------------------------------------------------------------------------
Mat44::Mat44(Vec2 const& iBasis2D, Vec2 const& jBasis2D, Vec2 const& translation2D)
{
	m_values[Ix] = iBasis2D.x;
	m_values[Iy] = iBasis2D.y;
	m_values[Iz] = 0.f;
	m_values[Iw] = 0.f;

	m_values[Jx] = jBasis2D.x;
	m_values[Jy] = jBasis2D.y;
	m_values[Jz] = 0.f;
	m_values[Jw] = 0.f;

	m_values[Kx] = 0.f;
	m_values[Ky] = 0.f;
	m_values[Kz] = 1.f;
	m_values[Kw] = 0.f;

	m_values[Tx] = translation2D.x;
	m_values[Ty] = translation2D.y;
	m_values[Tz] = 0.f;
	m_values[Tw] = 1.f;
}

//-----------------------------------------------------------------------------------------------
Mat44::Mat44(Vec3 const& iBasis3D, Vec3 const& jBasis3D, Vec3 const& kBasis3D, Vec3 const& translation3D)
{
	m_values[Ix] = iBasis3D.x;
	m_values[Iy] = iBasis3D.y;
	m_values[Iz] = iBasis3D.z;
	m_values[Iw] = 0.f;


	m_values[Jx] = jBasis3D.x;
	m_values[Jy] = jBasis3D.y;
	m_values[Jz] = jBasis3D.z;
	m_values[Jw] = 0.f;

	m_values[Kx] = kBasis3D.x;
	m_values[Ky] = kBasis3D.y;
	m_values[Kz] = kBasis3D.z;
	m_values[Kw] = 0.f;

	m_values[Tx] = translation3D.x;
	m_values[Ty] = translation3D.y;
	m_values[Tz] = translation3D.z;
	m_values[Tw] = 1.f;
}

//-----------------------------------------------------------------------------------------------
Mat44::Mat44(Vec4 const& iBasis4D, Vec4 const& jBasis4D, Vec4 const& kBasis4D, Vec4 const& translation4D)
{
	m_values[Ix] = iBasis4D.x;
	m_values[Iy] = iBasis4D.y;
	m_values[Iz] = iBasis4D.z;
	m_values[Iw] = iBasis4D.w;

	m_values[Jx] = jBasis4D.x;
	m_values[Jy] = jBasis4D.y;
	m_values[Jz] = jBasis4D.z;
	m_values[Jw] = jBasis4D.w;

	m_values[Kx] = kBasis4D.x;
	m_values[Ky] = kBasis4D.y;
	m_values[Kz] = kBasis4D.z;
	m_values[Kw] = kBasis4D.w;

	m_values[Tx] = translation4D.x;
	m_values[Ty] = translation4D.y;
	m_values[Tz] = translation4D.z;
	m_values[Tw] = translation4D.w;
}

//-----------------------------------------------------------------------------------------------
Mat44::Mat44(float const* sixteenValuesBasisMajor)
{
	for (int value = 0; value < 16; value++)
	{
		m_values[value] = sixteenValuesBasisMajor[value];
	}
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeTranslation2D(Vec2 const& translationXY)
{
	Mat44 result;
	result.m_values[Tx] = translationXY.x;
	result.m_values[Ty] = translationXY.y;
	return result;
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeTranslation3D(Vec3 const& translationXYZ)
{
	Mat44 result;
	result.m_values[Tx] = translationXYZ.x;
	result.m_values[Ty] = translationXYZ.y;
	result.m_values[Tz] = translationXYZ.z;
	return result;
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeUniformScale2D(float uniformScaleXY)
{
	Mat44 result;
	result.m_values[Ix] *= uniformScaleXY;
	result.m_values[Jy] *= uniformScaleXY;
	return result;
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeUniformScale3D(float uniformScaleXYZ)
{
	Mat44 result;
	result.m_values[Ix] *= uniformScaleXYZ;
	result.m_values[Jy] *= uniformScaleXYZ;
	result.m_values[Kz] *= uniformScaleXYZ;
	return result;
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeNonUniformScale2D(Vec2 const& nonUniformScaleXY)
{
	Mat44 result;
	result.m_values[Ix] *= nonUniformScaleXY.x;
	result.m_values[Jy] *= nonUniformScaleXY.y;
	return result;
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeNonUniformScale3D(Vec3 const& nonUniformScaleXYZ)
{
	Mat44 result;
	result.m_values[Ix] *= nonUniformScaleXYZ.x;
	result.m_values[Jy] *= nonUniformScaleXYZ.y;
	result.m_values[Kz] *= nonUniformScaleXYZ.z;
	return result;
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeZRotationDegrees(float rotationDegreesAboutZ)
{
	float c = CosDegrees(rotationDegreesAboutZ);
	float s = SinDegrees(rotationDegreesAboutZ);

	Mat44 result;
	result.m_values[Ix] = c;
	result.m_values[Jx] = -s;
	result.m_values[Iy] = s;
	result.m_values[Jy] = c;
	return result;
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeYRotationDegrees(float rotationDegreesAboutY)
{
	float c = CosDegrees(rotationDegreesAboutY);
	float s = SinDegrees(rotationDegreesAboutY);

	Mat44 result;
	result.m_values[Ix] = c;
	result.m_values[Kx] = s;
	result.m_values[Iz] = -s;
	result.m_values[Kz] = c;
	return result;
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeXRotationDegrees(float rotationDegreesAboutX)
{
	float c = CosDegrees(rotationDegreesAboutX);
	float s = SinDegrees(rotationDegreesAboutX);

	Mat44 result;
	result.m_values[Jy] = c;
	result.m_values[Ky] = -s;
	result.m_values[Jz] = s;
	result.m_values[Kz] = c;
	return result;
}


//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeOrthoProjection(float left, float right, float bottom, float top, float zNear, float zFar)
{
	Mat44 orthoProjection;
	orthoProjection.m_values[Ix] = 2.f / (right - left);
	orthoProjection.m_values[Jy] = 2.f / (top - bottom);
	orthoProjection.m_values[Kz] = 1.f / (zFar - zNear);

	orthoProjection.m_values[Tx] = -(right + left) / (right - left);
	orthoProjection.m_values[Ty] = -(top + bottom) / (top - bottom);
	orthoProjection.m_values[Tz] = -(zNear) / (zFar - zNear);

	return orthoProjection;
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakePerspectiveProjection(float fovYDegrees, float aspect, float zNear, float zFar)
{
	Mat44 perspective;

	float c = CosDegrees(fovYDegrees * 0.5f);
	float s = SinDegrees(fovYDegrees * 0.5f);
	float scaleY = c / s;
	float scaleX = scaleY / aspect;

	float scaleZ = zFar / (zFar - zNear);
	float translateZ = (zNear * zFar) / (zNear - zFar);

	perspective.m_values[Ix] = scaleX;
	perspective.m_values[Jy] = scaleY;
	perspective.m_values[Kz] = scaleZ;
	perspective.m_values[Kw] = 1.f;
	perspective.m_values[Tz] = translateZ;
	perspective.m_values[Tw] = 0.f;
	return perspective;
}

//-----------------------------------------------------------------------------------------------
Vec2 const Mat44::TransformVectorQuantity2D(Vec2 const& vectorQuantityXY) const
{
	Vec2 result;
	result.x = (m_values[Ix] * vectorQuantityXY.x) + (m_values[Jx] * vectorQuantityXY.y);
	result.y = (m_values[Iy] * vectorQuantityXY.x) + (m_values[Jy] * vectorQuantityXY.y);
	return result;
}

//-----------------------------------------------------------------------------------------------
Vec3 const Mat44::TransformVectorQuantity3D(Vec3 const& vectorQuantityXYZ) const
{
	Vec3 result;
	result.x = (m_values[Ix] * vectorQuantityXYZ.x) + (m_values[Jx] * vectorQuantityXYZ.y) + (m_values[Kx] * vectorQuantityXYZ.z);
	result.y = (m_values[Iy] * vectorQuantityXYZ.x) + (m_values[Jy] * vectorQuantityXYZ.y) + (m_values[Ky] * vectorQuantityXYZ.z);
	result.z = (m_values[Iz] * vectorQuantityXYZ.x) + (m_values[Jz] * vectorQuantityXYZ.y) + (m_values[Kz] * vectorQuantityXYZ.z);
	return result;
}

//-----------------------------------------------------------------------------------------------
Vec2 const Mat44::TransformPosition2D(Vec2 const& positionXY) const
{
	Vec2 result;
	result.x = (m_values[Ix] * positionXY.x) + (m_values[Jx] * positionXY.y) + m_values[Tx];
	result.y = (m_values[Iy] * positionXY.x) + (m_values[Jy] * positionXY.y) + m_values[Ty];
	return result;
}

//-----------------------------------------------------------------------------------------------
Vec3 const Mat44::TransformPosition3D(Vec3 const& position3D) const
{
	Vec3 result;
	result.x = (m_values[Ix] * position3D.x) + (m_values[Jx] * position3D.y) + (m_values[Kx] * position3D.z) + m_values[Tx];
	result.y = (m_values[Iy] * position3D.x) + (m_values[Jy] * position3D.y) + (m_values[Ky] * position3D.z) + m_values[Ty];
	result.z = (m_values[Iz] * position3D.x) + (m_values[Jz] * position3D.y) + (m_values[Kz] * position3D.z) + m_values[Tz];
	return result;
}

//-----------------------------------------------------------------------------------------------
Vec4 const Mat44::TransformHomogeneous3D(Vec4 const& homogeneousPoint3D) const
{
	Vec4 result;
	result.x = (m_values[Ix] * homogeneousPoint3D.x) + (m_values[Jx] * homogeneousPoint3D.y) + (m_values[Kx] * homogeneousPoint3D.z) + (m_values[Tx] * homogeneousPoint3D.w);
	result.y = (m_values[Iy] * homogeneousPoint3D.x) + (m_values[Jy] * homogeneousPoint3D.y) + (m_values[Ky] * homogeneousPoint3D.z) + (m_values[Ty] * homogeneousPoint3D.w);
	result.z = (m_values[Iz] * homogeneousPoint3D.x) + (m_values[Jz] * homogeneousPoint3D.y) + (m_values[Kz] * homogeneousPoint3D.z) + (m_values[Tz] * homogeneousPoint3D.w);
	result.w = (m_values[Iw] * homogeneousPoint3D.x) + (m_values[Jw] * homogeneousPoint3D.y) + (m_values[Kw] * homogeneousPoint3D.z) + (m_values[Tw] * homogeneousPoint3D.w);
	return result;
}

//-----------------------------------------------------------------------------------------------
float* Mat44::GetAsFloatArray()
{
	return m_values;
}

//-----------------------------------------------------------------------------------------------
float const* Mat44::GetAsFloatArray() const
{
	return m_values;
}

//-----------------------------------------------------------------------------------------------
Vec2 const Mat44::GetIBasis2D() const
{
	return Vec2(m_values[Ix], m_values[Iy]);
}

//-----------------------------------------------------------------------------------------------
Vec2 const Mat44::GetJBasis2D() const
{
	return Vec2(m_values[Jx], m_values[Jy]);
}

//-----------------------------------------------------------------------------------------------
Vec2 const Mat44::GetTranslation2D() const
{
	return Vec2(m_values[Tx], m_values[Ty]);
}

//-----------------------------------------------------------------------------------------------
Vec3 const Mat44::GetIBasis3D() const
{
	return Vec3(m_values[Ix], m_values[Iy], m_values[Iz]);
}

//-----------------------------------------------------------------------------------------------
Vec3 const Mat44::GetJBasis3D() const
{
	return Vec3(m_values[Jx], m_values[Jy], m_values[Jz]);
}

//-----------------------------------------------------------------------------------------------
Vec3 const Mat44::GetKBasis3D() const
{
	return Vec3(m_values[Kx], m_values[Ky], m_values[Kz]);
}

//-----------------------------------------------------------------------------------------------
Vec3 const Mat44::GetTranslation3D() const
{
	return Vec3(m_values[Tx], m_values[Ty], m_values[Tz]);
}

//-----------------------------------------------------------------------------------------------
Vec4 const Mat44::GetIBasis4D() const
{
	return Vec4(m_values[Ix], m_values[Iy], m_values[Iz], m_values[Iw]);
}

//-----------------------------------------------------------------------------------------------
Vec4 const Mat44::GetJBasis4D() const
{
	return Vec4(m_values[Jx], m_values[Jy], m_values[Jz], m_values[Jw]);
}

//-----------------------------------------------------------------------------------------------
Vec4 const Mat44::GetKBasis4D() const
{
	return Vec4(m_values[Kx], m_values[Ky], m_values[Kz], m_values[Kw]);
}

//-----------------------------------------------------------------------------------------------
Vec4 const Mat44::GetTranslation4D() const
{
	return Vec4(m_values[Tx], m_values[Ty], m_values[Tz], m_values[Tw]);
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::GetOrthonormalInverse() const
{
	if (m_values[Iw] != 0.f || m_values[Jw] != 0.f || m_values[Kw] != 0.f || m_values[Tw] != 1.f)
	{
		ERROR_AND_DIE("Cannot get normal inverse");
	}

	Vec3 i = GetIBasis3D();
	Vec3 j = GetJBasis3D();
	Vec3 k = GetKBasis3D();
	Vec3 t = GetTranslation3D();

	Vec3 inverseI = Vec3(i.x, j.x, k.x);
	Vec3 inverseJ = Vec3(i.y, j.y, k.y);
	Vec3 inverseK = Vec3(i.z, j.z, k.z);

	Vec3 inverseT;
	inverseT.x = -DotProduct3D(t, i);
	inverseT.y = -DotProduct3D(t, j);
	inverseT.z = -DotProduct3D(t, k);

	return Mat44(inverseI, inverseJ, inverseK, inverseT);
}

//-----------------------------------------------------------------------------------------------
void Mat44::SetTranslation2D(Vec2 const& translationXY)
{
	m_values[Tx] = translationXY.x;
	m_values[Ty] = translationXY.y;
	m_values[Tz] = 0.f;
	m_values[Tw] = 1.f;
}

//-----------------------------------------------------------------------------------------------
void Mat44::SetTranslation3D(Vec3 const& translationXYZ)
{
	m_values[Tx] = translationXYZ.x;
	m_values[Ty] = translationXYZ.y;
	m_values[Tz] = translationXYZ.z;
	m_values[Tw] = 1.f;
}

//-----------------------------------------------------------------------------------------------
void Mat44::SetIJ2D(Vec2 const& iBasis2D, Vec2 const& jBasis2D)
{
	m_values[Ix] = iBasis2D.x;
	m_values[Iy] = iBasis2D.y;
	m_values[Iz] = 0.f;
	m_values[Iw] = 0.f;

	m_values[Jx] = jBasis2D.x;
	m_values[Jy] = jBasis2D.y;
	m_values[Jz] = 0.f;
	m_values[Jw] = 0.f;
}

//-----------------------------------------------------------------------------------------------
void Mat44::SetIJT2D(Vec2 const& iBasis2D, Vec2 const& jBasis2D, Vec2 const& translationXY)
{
	m_values[Ix] = iBasis2D.x;
	m_values[Iy] = iBasis2D.y;
	m_values[Iz] = 0.f;
	m_values[Iw] = 0.f;

	m_values[Jx] = jBasis2D.x;
	m_values[Jy] = jBasis2D.y;
	m_values[Jz] = 0.f;
	m_values[Jw] = 0.f;

	m_values[Tx] = translationXY.x;
	m_values[Ty] = translationXY.y;
	m_values[Tz] = 0.f;
	m_values[Tw] = 1.f;
}

//-----------------------------------------------------------------------------------------------
void Mat44::SetIJK3D(Vec3 const& iBasis3D, Vec3 const& jBasis3D, Vec3 const& kBasis3D)
{
	m_values[Ix] = iBasis3D.x;
	m_values[Iy] = iBasis3D.y;
	m_values[Iz] = iBasis3D.z;
	m_values[Iw] = 0.f;

	m_values[Jx] = jBasis3D.x;
	m_values[Jy] = jBasis3D.y;
	m_values[Jz] = jBasis3D.z;
	m_values[Jw] = 0.f;

	m_values[Kx] = kBasis3D.x;
	m_values[Ky] = kBasis3D.y;
	m_values[Kz] = kBasis3D.z;
	m_values[Kw] = 0.f;
}

//-----------------------------------------------------------------------------------------------
void Mat44::SetIJKT3D(Vec3 const& iBasis3D, Vec3 const& jBasis3D, Vec3 const& kBasis3D, Vec3 const& translationXYZ)
{
	m_values[Ix] = iBasis3D.x;
	m_values[Iy] = iBasis3D.y;
	m_values[Iz] = iBasis3D.z;
	m_values[Iw] = 0.f;

	m_values[Jx] = jBasis3D.x;
	m_values[Jy] = jBasis3D.y;
	m_values[Jz] = jBasis3D.z;
	m_values[Jw] = 0.f;

	m_values[Kx] = kBasis3D.x;
	m_values[Ky] = kBasis3D.y;
	m_values[Kz] = kBasis3D.z;
	m_values[Kw] = 0.f;

	m_values[Tx] = translationXYZ.x;
	m_values[Ty] = translationXYZ.y;
	m_values[Tz] = translationXYZ.z;
	m_values[Tw] = 1.f;
}

//-----------------------------------------------------------------------------------------------
void Mat44::SetIJKT4D(Vec4 const& iBasis4D, Vec4 const& jBasis4D, Vec4 const& kBasis4D, Vec4 const& translation4D)
{
	m_values[Ix] = iBasis4D.x;
	m_values[Iy] = iBasis4D.y;
	m_values[Iz] = iBasis4D.z;
	m_values[Iw] = iBasis4D.w;

	m_values[Jx] = jBasis4D.x;
	m_values[Jy] = jBasis4D.y;
	m_values[Jz] = jBasis4D.z;
	m_values[Jw] = jBasis4D.w;

	m_values[Kx] = kBasis4D.x;
	m_values[Ky] = kBasis4D.y;
	m_values[Kz] = kBasis4D.z;
	m_values[Kw] = kBasis4D.w;

	m_values[Tx] = translation4D.x;
	m_values[Ty] = translation4D.y;
	m_values[Tz] = translation4D.z;
	m_values[Tw] = translation4D.w;
}

//-----------------------------------------------------------------------------------------------
void Mat44::Transpose()
{
	float originalMatrixValues[16];

	for (int matrixIndex = 0; matrixIndex < 16; matrixIndex++)
	{
		originalMatrixValues[matrixIndex] = m_values[matrixIndex];
	}

	for (int row = 0; row < 4; row++)
	{
		for (int col = 0; col < 4; col++)
		{
			m_values[col * 4 + row] = originalMatrixValues[row * 4 + col];
		}
	}
}

//-----------------------------------------------------------------------------------------------
void Mat44::Orthonormalize_XFwd_YLeft_ZUp()
{
	Vec3 i = GetIBasis3D(); 
	Vec3 j = GetJBasis3D(); 

	i = i.GetNormalized();

	j = j - (DotProduct3D(j, i) * i);
	j = j.GetNormalized();

	// 3) k is perpendicular to both (right-handed): k = i x j
	Vec3 k = CrossProduct3D(i, j);
	k = k.GetNormalized(); // usually already unit, but safe

	// Keep translation
	Vec3 t = GetTranslation3D();
	SetIJKT3D(i, j, k, t);
}

//-----------------------------------------------------------------------------------------------
void Mat44::Append(Mat44 const& appendThis)
{
	// Make a local copy of the current matrix so we can compute result = original * appendThis
	float originalMatrix[16];

	for (int i = 0; i < 16; ++i)
	{
		originalMatrix[i] = m_values[i];
	}

	// Store the old values of the original matrix to a temporary float variable
	float oldIx = originalMatrix[Ix];
	float oldIy = originalMatrix[Iy]; 
	float oldIz = originalMatrix[Iz]; 
	float oldIw = originalMatrix[Iw];

	float oldJx = originalMatrix[Jx]; 
	float oldJy = originalMatrix[Jy]; 
	float oldJz = originalMatrix[Jz]; 
	float oldJw = originalMatrix[Jw];
	
	float oldKx = originalMatrix[Kx]; 
	float oldKy = originalMatrix[Ky]; 
	float oldKz = originalMatrix[Kz]; 
	float oldKw = originalMatrix[Kw];
	
	float oldTx = originalMatrix[Tx]; 
	float oldTy = originalMatrix[Ty];	
	float oldTz = originalMatrix[Tz]; 
	float oldTw = originalMatrix[Tw];

	// I
	m_values[Ix] = oldIx * appendThis.m_values[Ix] + oldJx * appendThis.m_values[Iy] + oldKx * appendThis.m_values[Iz] + oldTx * appendThis.m_values[Iw];
	m_values[Iy] = oldIy * appendThis.m_values[Ix] + oldJy * appendThis.m_values[Iy] + oldKy * appendThis.m_values[Iz] + oldTy * appendThis.m_values[Iw];
	m_values[Iz] = oldIz * appendThis.m_values[Ix] + oldJz * appendThis.m_values[Iy] + oldKz * appendThis.m_values[Iz] + oldTz * appendThis.m_values[Iw];
	m_values[Iw] = oldIw * appendThis.m_values[Ix] + oldJw * appendThis.m_values[Iy] + oldKw * appendThis.m_values[Iz] + oldTw * appendThis.m_values[Iw];

	// J
	m_values[Jx] = oldIx * appendThis.m_values[Jx] + oldJx * appendThis.m_values[Jy] + oldKx * appendThis.m_values[Jz] + oldTx * appendThis.m_values[Jw];
	m_values[Jy] = oldIy * appendThis.m_values[Jx] + oldJy * appendThis.m_values[Jy] + oldKy * appendThis.m_values[Jz] + oldTy * appendThis.m_values[Jw];
	m_values[Jz] = oldIz * appendThis.m_values[Jx] + oldJz * appendThis.m_values[Jy] + oldKz * appendThis.m_values[Jz] + oldTz * appendThis.m_values[Jw];
	m_values[Jw] = oldIw * appendThis.m_values[Jx] + oldJw * appendThis.m_values[Jy] + oldKw * appendThis.m_values[Jz] + oldTw * appendThis.m_values[Jw];
																														 
	// K		   									 								   									 
	m_values[Kx] = oldIx * appendThis.m_values[Kx] + oldJx * appendThis.m_values[Ky] + oldKx * appendThis.m_values[Kz] + oldTx * appendThis.m_values[Kw];
	m_values[Ky] = oldIy * appendThis.m_values[Kx] + oldJy * appendThis.m_values[Ky] + oldKy * appendThis.m_values[Kz] + oldTy * appendThis.m_values[Kw];
	m_values[Kz] = oldIz * appendThis.m_values[Kx] + oldJz * appendThis.m_values[Ky] + oldKz * appendThis.m_values[Kz] + oldTz * appendThis.m_values[Kw];
	m_values[Kw] = oldIw * appendThis.m_values[Kx] + oldJw * appendThis.m_values[Ky] + oldKw * appendThis.m_values[Kz] + oldTw * appendThis.m_values[Kw];
																					   									 
	// T 		   																	   									 
	m_values[Tx] = oldIx * appendThis.m_values[Tx] + oldJx * appendThis.m_values[Ty] + oldKx * appendThis.m_values[Tz] + oldTx * appendThis.m_values[Tw];
	m_values[Ty] = oldIy * appendThis.m_values[Tx] + oldJy * appendThis.m_values[Ty] + oldKy * appendThis.m_values[Tz] + oldTy * appendThis.m_values[Tw];
	m_values[Tz] = oldIz * appendThis.m_values[Tx] + oldJz * appendThis.m_values[Ty] + oldKz * appendThis.m_values[Tz] + oldTz * appendThis.m_values[Tw];
	m_values[Tw] = oldIw * appendThis.m_values[Tx] + oldJw * appendThis.m_values[Ty] + oldKw * appendThis.m_values[Tz] + oldTw * appendThis.m_values[Tw];

}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendZRotation(float degreesRotationAboutZ)
{
	this->Append(MakeZRotationDegrees(degreesRotationAboutZ));
}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendYRotation(float degreesRotationAboutY)
{
	this->Append(MakeYRotationDegrees(degreesRotationAboutY));
}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendXRotation(float degreesRotationAboutX)
{
	this->Append(MakeXRotationDegrees(degreesRotationAboutX));
}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendTranslation2D(Vec2 const& translationXY)
{
	this->Append(MakeTranslation2D(translationXY));
}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendTranslation3D(Vec3 const& translationXYZ)
{
	this->Append(MakeTranslation3D(translationXYZ));
}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendScaleUniform2D(float uniformScaleXY)
{
	this->Append(MakeUniformScale2D(uniformScaleXY));
}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendScaleUniform3D(float uniformScaleXYZ)
{
	this->Append(MakeUniformScale3D(uniformScaleXYZ));
}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendScaleNonUniform2D(Vec2 const& nonUniformScaleXY)
{
	this->Append(MakeNonUniformScale2D(nonUniformScaleXY));
}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendScaleNonUniform3D(Vec3 const& nonUniformScaleXYZ)
{
	this->Append(MakeNonUniformScale3D(nonUniformScaleXYZ));
}