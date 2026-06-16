#include "Engine/Math/Mat33.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Quaternion.hpp"
#include "Engine/Math/MathUtils.hpp"
#include <cmath>

//-----------------------------------------------------------------------------------------------
Mat33::Mat33()
{
	for (int i = 0; i < 9; ++i)
		m_values[i] = (i % 4 == 0) ? 1.0f : 0.0f;
}

//-----------------------------------------------------------------------------------------------
Mat33::Mat33(Vec3 const& iBasis, Vec3 const& jBasis, Vec3 const& kBasis)
{
	m_values[Ix] = iBasis.x; m_values[Iy] = iBasis.y; m_values[Iz] = iBasis.z;
	m_values[Jx] = jBasis.x; m_values[Jy] = jBasis.y; m_values[Jz] = jBasis.z;
	m_values[Kx] = kBasis.x; m_values[Ky] = kBasis.y; m_values[Kz] = kBasis.z;
}

//-----------------------------------------------------------------------------------------------
Mat33::Mat33(float const* nineValuesBasisMajor)
{
	for (int i = 0; i < 9; ++i)
		m_values[i] = nineValuesBasisMajor[i];
}

//-----------------------------------------------------------------------------------------------
Mat33 const Mat33::MakeOrientation(Quaternion const& q)
{
	Mat33 orientationMat;
	float x2 = q.i + q.i;
	float y2 = q.j + q.j;
	float z2 = q.k + q.k;
	float wx2 = q.w * x2;
	float wy2 = q.w * y2;
	float wz2 = q.w * z2;
	float xx2 = q.i * x2;
	float xy2 = q.i * y2;
	float xz2 = q.i * z2;
	float yy2 = q.j * y2;
	float yz2 = q.j * z2;
	float zz2 = q.k * z2;
	orientationMat.m_values[Ix] = 1.0f - (yy2 + zz2);
	orientationMat.m_values[Iy] = xy2 + wz2;
	orientationMat.m_values[Iz] = xz2 - wy2;
	orientationMat.m_values[Jx] = xy2 - wz2;
	orientationMat.m_values[Jy] = 1.0f - (xx2 + zz2);
	orientationMat.m_values[Jz] = yz2 + wx2;
	orientationMat.m_values[Kx] = xz2 + wy2;
	orientationMat.m_values[Ky] = yz2 - wx2;
	orientationMat.m_values[Kz] = 1.0f - (xx2 + yy2);
	return orientationMat;
}

//-----------------------------------------------------------------------------------------------
Mat33 const Mat33::MakeSkewSymmetric(Vec3 const& vector)
{
	Mat33 skewSymmetricMat;
	skewSymmetricMat.m_values[Ix] = 0.f;         skewSymmetricMat.m_values[Iy] = -vector.z; skewSymmetricMat.m_values[Iz] = vector.y;
	skewSymmetricMat.m_values[Jx] = vector.z; skewSymmetricMat.m_values[Jy] = 0.f;         skewSymmetricMat.m_values[Jz] = -vector.x;
	skewSymmetricMat.m_values[Kx] = -vector.y; skewSymmetricMat.m_values[Ky] = vector.x; skewSymmetricMat.m_values[Kz] = 0.f;
	return skewSymmetricMat;
}

//-----------------------------------------------------------------------------------------------
void Mat33::Append(Mat33 const& appendThis)
{
	Mat33 result;
	for (int row = 0; row < 3; ++row)
	{
		for (int col = 0; col < 3; ++col)
		{
			result.m_values[row * 3 + col] =
				appendThis.m_values[row * 3 + 0] * m_values[0 * 3 + col] +
				appendThis.m_values[row * 3 + 1] * m_values[1 * 3 + col] +
				appendThis.m_values[row * 3 + 2] * m_values[2 * 3 + col];
		}
	}
	*this = result;
}

//-----------------------------------------------------------------------------------------------
void Mat33::ScaleUniform(float uniformScale)
{
	m_values[Ix] *= uniformScale; m_values[Iy] *= uniformScale; m_values[Iz] *= uniformScale;
	m_values[Jx] *= uniformScale; m_values[Jy] *= uniformScale; m_values[Jz] *= uniformScale;
	m_values[Kx] *= uniformScale; m_values[Ky] *= uniformScale; m_values[Kz] *= uniformScale;
}

//-----------------------------------------------------------------------------------------------
void Mat33::Invert()
{
	Mat33 inverse;
	float determinant =
		m_values[Ix] * (m_values[Jy] * m_values[Kz] - m_values[Jz] * m_values[Ky]) -
		m_values[Iy] * (m_values[Jx] * m_values[Kz] - m_values[Jz] * m_values[Kx]) +
		m_values[Iz] * (m_values[Jx] * m_values[Ky] - m_values[Jy] * m_values[Kx]);
	if (determinant != 0.f)
	{
		float invDet = 1.f / determinant;
		inverse.m_values[Ix] = (m_values[Jy] * m_values[Kz] - m_values[Jz] * m_values[Ky]) * invDet;
		inverse.m_values[Iy] = (m_values[Iz] * m_values[Ky] - m_values[Iy] * m_values[Kz]) * invDet;
		inverse.m_values[Iz] = (m_values[Iy] * m_values[Jz] - m_values[Iz] * m_values[Jy]) * invDet;
		inverse.m_values[Jx] = (m_values[Jz] * m_values[Kx] - m_values[Jx] * m_values[Kz]) * invDet;
		inverse.m_values[Jy] = (m_values[Ix] * m_values[Kz] - m_values[Iz] * m_values[Kx]) * invDet;
		inverse.m_values[Jz] = (m_values[Iz] * m_values[Jx] - m_values[Ix] * m_values[Jz]) * invDet;
		inverse.m_values[Kx] = (m_values[Jx] * m_values[Ky] - m_values[Jy] * m_values[Kx]) * invDet;
		inverse.m_values[Ky] = (m_values[Iy] * m_values[Kx] - m_values[Ix] * m_values[Ky]) * invDet;
		inverse.m_values[Kz] = (m_values[Ix] * m_values[Jy] - m_values[Iy] * m_values[Jx]) * invDet;
		*this = inverse;
	}
	else
	{
		for (int i = 0; i < 9; ++i)
			m_values[i] = 0.f;
	}
}

//-----------------------------------------------------------------------------------------------
void Mat33::Transpose()
{
	float temp;
	temp = m_values[Iy]; m_values[Iy] = m_values[Jx]; m_values[Jx] = temp;
	temp = m_values[Iz]; m_values[Iz] = m_values[Kx]; m_values[Kx] = temp;
	temp = m_values[Jz]; m_values[Jz] = m_values[Ky]; m_values[Ky] = temp;
}

//-----------------------------------------------------------------------------------------------
Vec3 const Mat33::TransformVectorQuantity3D(Vec3 const& vectorQuantityXYZ) const
{
	return Vec3(
		vectorQuantityXYZ.x * m_values[Ix] + vectorQuantityXYZ.y * m_values[Jx] + vectorQuantityXYZ.z * m_values[Kx],
		vectorQuantityXYZ.x * m_values[Iy] + vectorQuantityXYZ.y * m_values[Jy] + vectorQuantityXYZ.z * m_values[Ky],
		vectorQuantityXYZ.x * m_values[Iz] + vectorQuantityXYZ.y * m_values[Jz] + vectorQuantityXYZ.z * m_values[Kz]
	);
}

//-----------------------------------------------------------------------------------------------
Mat33 const Mat33::GetInverse() const
{
	Mat33 inverse = *this;
	inverse.Invert();
	return inverse;
}

//-----------------------------------------------------------------------------------------------
Mat33 const Mat33::GetTranspose() const
{
	Mat33 transpose = *this;
	transpose.Transpose();
	return transpose;
}