#include "Engine/Math/Mat44.hpp"
#include "Engine/Math/MathUtils.hpp"

//-----------------------------------------------------------------------------------------------
Mat44::Mat44()
{
	for (int i = 0; i < 16; ++i)
		m_values[i] = (i % 5 == 0) ? 1.0f : 0.0f;
}

//-----------------------------------------------------------------------------------------------
Mat44::Mat44(Vec2 const& iBasis2D, Vec2 const& jBasis2D, Vec2 const& translation2D)
{
	m_values[Ix] = iBasis2D.x;      m_values[Iy] = iBasis2D.y;      m_values[Iz] = 0.f; m_values[Iw] = 0.f;
	m_values[Jx] = jBasis2D.x;      m_values[Jy] = jBasis2D.y;      m_values[Jz] = 0.f; m_values[Jw] = 0.f;
	m_values[Kx] = 0.f;             m_values[Ky] = 0.f;             m_values[Kz] = 1.f; m_values[Kw] = 0.f;
	m_values[Tx] = translation2D.x; m_values[Ty] = translation2D.y; m_values[Tz] = 0.f; m_values[Tw] = 1.f;
}

//-----------------------------------------------------------------------------------------------
Mat44::Mat44(Vec3 const& iBasis3D, Vec3 const& jBasis3D, Vec3 const& kBasis3D, Vec3 const& translation3D)
{
	m_values[Ix] = iBasis3D.x;      m_values[Iy] = iBasis3D.y;      m_values[Iz] = iBasis3D.z;      m_values[Iw] = 0.f;
	m_values[Jx] = jBasis3D.x;      m_values[Jy] = jBasis3D.y;      m_values[Jz] = jBasis3D.z;      m_values[Jw] = 0.f;
	m_values[Kx] = kBasis3D.x;      m_values[Ky] = kBasis3D.y;      m_values[Kz] = kBasis3D.z;      m_values[Kw] = 0.f;
	m_values[Tx] = translation3D.x; m_values[Ty] = translation3D.y; m_values[Tz] = translation3D.z; m_values[Tw] = 1.f;
}

//-----------------------------------------------------------------------------------------------
Mat44::Mat44(Vec4 const& iBasis4D, Vec4 const& jBasis4D, Vec4 const& kBasis4D, Vec4 const& translation4D)
{
	m_values[Ix] = iBasis4D.x;      m_values[Iy] = iBasis4D.y;      m_values[Iz] = iBasis4D.z;      m_values[Iw] = iBasis4D.w;
	m_values[Jx] = jBasis4D.x;      m_values[Jy] = jBasis4D.y;      m_values[Jz] = jBasis4D.z;      m_values[Jw] = jBasis4D.w;
	m_values[Kx] = kBasis4D.x;      m_values[Ky] = kBasis4D.y;      m_values[Kz] = kBasis4D.z;      m_values[Kw] = kBasis4D.w;
	m_values[Tx] = translation4D.x; m_values[Ty] = translation4D.y; m_values[Tz] = translation4D.z; m_values[Tw] = translation4D.w;
}

//-----------------------------------------------------------------------------------------------
Mat44::Mat44(float const* sixteenValuesBasisMajor)
{
	for (int i = 0; i < 16; ++i)
		m_values[i] = sixteenValuesBasisMajor[i];
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeTranslation2D(Vec2 const& translationXY)
{
	Mat44 translationMat;
	translationMat.m_values[Tx] = translationXY.x;
	translationMat.m_values[Ty] = translationXY.y;
	return translationMat;
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeTranslation3D(Vec3 const& translationXYZ)
{
	Mat44 translationMat;
	translationMat.m_values[Tx] = translationXYZ.x;
	translationMat.m_values[Ty] = translationXYZ.y;
	translationMat.m_values[Tz] = translationXYZ.z;
	return translationMat;
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeUniformScale2D(float uniformScaleXY)
{
	Mat44 scaleMat;
	scaleMat.m_values[Ix] = uniformScaleXY;
	scaleMat.m_values[Jy] = uniformScaleXY;
	return scaleMat;
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeUniformScale3D(float uniformScaleXYZ)
{
	Mat44 scaleMat;
	scaleMat.m_values[Ix] = uniformScaleXYZ;
	scaleMat.m_values[Jy] = uniformScaleXYZ;
	scaleMat.m_values[Kz] = uniformScaleXYZ;
	return scaleMat;
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeNonUniformScale2D(Vec2 const& nonUniformScaleXY)
{
	Mat44 scaleMat;
	scaleMat.m_values[Ix] = nonUniformScaleXY.x;
	scaleMat.m_values[Jy] = nonUniformScaleXY.y;
	return scaleMat;
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeNonUniformScale3D(Vec3 const& nonUniformScaleXYZ)
{
	Mat44 scaleMat;
	scaleMat.m_values[Ix] = nonUniformScaleXYZ.x;
	scaleMat.m_values[Jy] = nonUniformScaleXYZ.y;
	scaleMat.m_values[Kz] = nonUniformScaleXYZ.z;
	return scaleMat;
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeZRotationDegrees(float rotationDegreesAboutZ)
{
	float cosTheta = CosDegrees(rotationDegreesAboutZ);
	float sinTheta = SinDegrees(rotationDegreesAboutZ);
	Mat44 rotationMat;
	rotationMat.m_values[Ix] = cosTheta;  rotationMat.m_values[Iy] = sinTheta;
	rotationMat.m_values[Jx] = -sinTheta;  rotationMat.m_values[Jy] = cosTheta;
	return rotationMat;
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeYRotationDegrees(float rotationDegreesAboutY)
{
	float cosTheta = CosDegrees(rotationDegreesAboutY);
	float sinTheta = SinDegrees(rotationDegreesAboutY);
	Mat44 rotationMat;
	rotationMat.m_values[Ix] = cosTheta;   rotationMat.m_values[Iz] = -sinTheta;
	rotationMat.m_values[Kx] = sinTheta;  rotationMat.m_values[Kz] = cosTheta;
	return rotationMat;
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeXRotationDegrees(float rotationDegreesAboutX)
{
	float cosTheta = CosDegrees(rotationDegreesAboutX);
	float sinTheta = SinDegrees(rotationDegreesAboutX);
	Mat44 rotationMat;
	rotationMat.m_values[Jy] = cosTheta;   rotationMat.m_values[Jz] = sinTheta;
	rotationMat.m_values[Ky] = -sinTheta;   rotationMat.m_values[Kz] = cosTheta;
	return rotationMat;
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeRotationDegrees(Vec3 const& rotationAxis, float rotationDegrees)
{
	float cosTheta = CosDegrees(rotationDegrees);
	float sinTheta = SinDegrees(rotationDegrees);
	float oneMinusCosTheta = 1.f - cosTheta;
	Vec3 axis = rotationAxis.GetNormalized();
	float x = axis.x;
	float y = axis.y;
	float z = axis.z;
	Mat44 rotationMat;
	rotationMat.m_values[Ix] = (x * x * oneMinusCosTheta) + cosTheta;
	rotationMat.m_values[Iy] = (x * y * oneMinusCosTheta) + (z * sinTheta);
	rotationMat.m_values[Iz] = (x * z * oneMinusCosTheta) - (y * sinTheta);
	rotationMat.m_values[Jx] = (y * x * oneMinusCosTheta) - (z * sinTheta);
	rotationMat.m_values[Jy] = (y * y * oneMinusCosTheta) + cosTheta;
	rotationMat.m_values[Jz] = (y * z * oneMinusCosTheta) + (x * sinTheta);
	rotationMat.m_values[Kx] = (z * x * oneMinusCosTheta) + (y * sinTheta);
	rotationMat.m_values[Ky] = (z * y * oneMinusCosTheta) - (x * sinTheta);
	rotationMat.m_values[Kz] = (z * z * oneMinusCosTheta) + cosTheta;
	return rotationMat;
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeOrthoProjection(float left, float right, float bottom, float top, float zNear, float zFar)
{
	Mat44 orthoProjMat;
	orthoProjMat.m_values[Ix] = 2.f / (right - left);
	orthoProjMat.m_values[Jy] = 2.f / (top - bottom);
	orthoProjMat.m_values[Kz] = 1.f / (zFar - zNear);
	orthoProjMat.m_values[Tx] = (left + right) / (left - right);
	orthoProjMat.m_values[Ty] = (bottom + top) / (bottom - top);
	orthoProjMat.m_values[Tz] = zNear / (zNear - zFar);
	return orthoProjMat;
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeOrthoProjectionInverse(float left, float right, float bottom, float top, float zNear, float zFar) {
	Mat44 invOrtho;

	invOrtho.m_values[Ix] = (right - left) / 2.f;
	invOrtho.m_values[Jy] = (top - bottom) / 2.f;
	invOrtho.m_values[Kz] = (zFar - zNear);

	invOrtho.m_values[Kw] = 0.f;
	invOrtho.m_values[Tw] = 1.f;


	invOrtho.m_values[Tx] = (left + right) / 2.f;
	invOrtho.m_values[Ty] = (bottom + top) / 2.f;
	invOrtho.m_values[Tz] = zNear;

	return invOrtho;
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakePerspProjection(float fovYDegrees, float aspect, float zNear, float zFar)
{
	Mat44 perspectiveProjMat;
	float c = CosDegrees(fovYDegrees * 0.5f);
	float s = SinDegrees(fovYDegrees * 0.5f);
	float scaleY = c / s;
	float scaleX = scaleY / aspect;

	float scaleZ = zFar / (zFar - zNear);
	float translateZ = (zNear * zFar) / (zNear - zFar);

	perspectiveProjMat.m_values[Ix] = scaleX;
	perspectiveProjMat.m_values[Jy] = scaleY;
	perspectiveProjMat.m_values[Kz] = scaleZ;
	perspectiveProjMat.m_values[Kw] = 1.f;
	perspectiveProjMat.m_values[Tz] = translateZ;
	perspectiveProjMat.m_values[Tw] = 0.f;

	return perspectiveProjMat;
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakePerspProjectionInverse(float fovYDegrees, float aspect, float zNear, float zFar) 
{
	Mat44 invProj;

	float c = CosDegrees(fovYDegrees * 0.5f);
	float s = SinDegrees(fovYDegrees * 0.5f);

	float invScaleY = s / c; 
	float invScaleX = invScaleY * aspect;

	invProj.m_values[Ix] = invScaleX;
	invProj.m_values[Jy] = invScaleY;

	invProj.m_values[Kz] = 0.f;
	invProj.m_values[Kw] = 1.f / (zNear * zFar / (zNear - zFar));

	invProj.m_values[Tz] = 1.f;
	invProj.m_values[Tw] = -(zFar / (zFar - zNear)) / ((zNear * zFar) / (zNear - zFar));

	invProj.m_values[Tz] = 1.f;
	invProj.m_values[Tw] = -(zFar / (zFar - zNear)) * ((zNear - zFar) / (zNear * zFar));

	float transZ = (zNear * zFar) / (zNear - zFar);
	invProj.m_values[Kz] = 0.f;
	invProj.m_values[Kw] = 1.f / transZ;
	invProj.m_values[Tz] = 1.f;
	invProj.m_values[Tw] = -(zFar / (zFar - zNear)) / transZ;

	return invProj;
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeDXRendererMat() {
	return Mat44(
		Vec3(0,0,1),
		Vec3(-1,0,0),
		Vec3(0,1,0),
		Vec3(0,0,0)
	);
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeTransform3D(Vec3 translate, EulerAngles orientation, Vec3 scale)
{
	float cy = CosDegrees(orientation.m_yawDegrees);
	float sy = SinDegrees(orientation.m_yawDegrees);
	float cp = CosDegrees(orientation.m_pitchDegrees);
	float sp = SinDegrees(orientation.m_pitchDegrees);
	float cr = CosDegrees(orientation.m_rollDegrees);
	float sr = SinDegrees(orientation.m_rollDegrees);

	Mat44 transform;

	transform.m_values[Ix] = (cy * cp) * scale.x;
	transform.m_values[Iy] = (sy * cp) * scale.x;
	transform.m_values[Iz] = (-sp) * scale.x;
	transform.m_values[Iw] = 0.f;

	transform.m_values[Jx] = (cy * sp * sr - sy * cr) * scale.y;
	transform.m_values[Jy] = (sy * sp * sr + cy * cr) * scale.y;
	transform.m_values[Jz] = (cp * sr) * scale.y;
	transform.m_values[Jw] = 0.f;

	transform.m_values[Kx] = (cy * sp * cr + sy * sr) * scale.z;
	transform.m_values[Ky] = (sy * sp * cr - cy * sr) * scale.z;
	transform.m_values[Kz] = (cp * cr) * scale.z;
	transform.m_values[Kw] = 0.f;

	transform.m_values[Tx] = translate.x;
	transform.m_values[Ty] = translate.y;
	transform.m_values[Tz] = translate.z;
	transform.m_values[Tw] = 1.f;

	return transform;
}

//-----------------------------------------------------------------------------------------------
Mat44 const Mat44::MakeLookAt(Vec3 const& position, Vec3 const& target, Vec3 const& up)
{
	Vec3 forward = (target - position).GetNormalized();
	Vec3 right = CrossProduct3D(up, forward).GetNormalized();
	Vec3 orthoUp = CrossProduct3D(forward, right);
	Mat44 lookAt;
	lookAt.m_values[Ix] = right.x;   lookAt.m_values[Iy] = right.y;   lookAt.m_values[Iz] = right.z;   lookAt.m_values[Iw] = 0.f;
	lookAt.m_values[Jx] = orthoUp.x; lookAt.m_values[Jy] = orthoUp.y; lookAt.m_values[Jz] = orthoUp.z; lookAt.m_values[Jw] = 0.f;
	lookAt.m_values[Kx] = forward.x; lookAt.m_values[Ky] = forward.y; lookAt.m_values[Kz] = forward.z; lookAt.m_values[Kw] = 0.f;
	lookAt.m_values[Tx] = position.x; lookAt.m_values[Ty] = position.y; lookAt.m_values[Tz] = position.z; lookAt.m_values[Tw] = 1.f;
	return lookAt;
}

//-----------------------------------------------------------------------------------------------
Vec2 const Mat44::TransformVectorQuantity2D(Vec2 const& vectorQuantityXY) const
{
	float x = m_values[Ix] * vectorQuantityXY.x + m_values[Jx] * vectorQuantityXY.y;
	float y = m_values[Iy] * vectorQuantityXY.x + m_values[Jy] * vectorQuantityXY.y;
	return Vec2(x, y);
}

//-----------------------------------------------------------------------------------------------
Vec3 const Mat44::TransformVectorQuantity3D(Vec3 const& vectorQuantityXYZ) const
{
	float x = m_values[Ix] * vectorQuantityXYZ.x + m_values[Jx] * vectorQuantityXYZ.y + m_values[Kx] * vectorQuantityXYZ.z;
	float y = m_values[Iy] * vectorQuantityXYZ.x + m_values[Jy] * vectorQuantityXYZ.y + m_values[Ky] * vectorQuantityXYZ.z;
	float z = m_values[Iz] * vectorQuantityXYZ.x + m_values[Jz] * vectorQuantityXYZ.y + m_values[Kz] * vectorQuantityXYZ.z;
	return Vec3(x, y, z);
}

//-----------------------------------------------------------------------------------------------
Vec2 const Mat44::TransformPosition2D(Vec2 const& positionXY) const
{
	float x = m_values[Ix] * positionXY.x + m_values[Jx] * positionXY.y + m_values[Tx];
	float y = m_values[Iy] * positionXY.x + m_values[Jy] * positionXY.y + m_values[Ty];
	return Vec2(x, y);
}

//-----------------------------------------------------------------------------------------------
Vec3 const Mat44::TransformPosition3D(Vec3 const& positionXYZ) const
{
	float x = m_values[Ix] * positionXYZ.x + m_values[Jx] * positionXYZ.y + m_values[Kx] * positionXYZ.z + m_values[Tx];
	float y = m_values[Iy] * positionXYZ.x + m_values[Jy] * positionXYZ.y + m_values[Ky] * positionXYZ.z + m_values[Ty];
	float z = m_values[Iz] * positionXYZ.x + m_values[Jz] * positionXYZ.y + m_values[Kz] * positionXYZ.z + m_values[Tz];
	return Vec3(x, y, z);
}

//-----------------------------------------------------------------------------------------------
Vec3 const Mat44::TransformDirection3D(Vec3 const& directionXYZ) const
{
	float x = m_values[Ix] * directionXYZ.x + m_values[Jx] * directionXYZ.y + m_values[Kx] * directionXYZ.z;
	float y = m_values[Iy] * directionXYZ.x + m_values[Jy] * directionXYZ.y + m_values[Ky] * directionXYZ.z;
	float z = m_values[Iz] * directionXYZ.x + m_values[Jz] * directionXYZ.y + m_values[Kz] * directionXYZ.z;
	return Vec3(x, y, z);
}

//-----------------------------------------------------------------------------------------------
Vec4 const Mat44::TransformHomogeneous3D(Vec4 const& homogeneousXYZW) const
{
	float x = m_values[Ix] * homogeneousXYZW.x + m_values[Jx] * homogeneousXYZW.y + m_values[Kx] * homogeneousXYZW.z + m_values[Tx] * homogeneousXYZW.w;
	float y = m_values[Iy] * homogeneousXYZW.x + m_values[Jy] * homogeneousXYZW.y + m_values[Ky] * homogeneousXYZW.z + m_values[Ty] * homogeneousXYZW.w;
	float z = m_values[Iz] * homogeneousXYZW.x + m_values[Jz] * homogeneousXYZW.y + m_values[Kz] * homogeneousXYZW.z + m_values[Tz] * homogeneousXYZW.w;
	float w = m_values[Iw] * homogeneousXYZW.x + m_values[Jw] * homogeneousXYZW.y + m_values[Kw] * homogeneousXYZW.z + m_values[Tw] * homogeneousXYZW.w;
	return Vec4(x, y, z, w);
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
	Mat44 inverse;
	inverse.m_values[Ix] = m_values[Ix]; inverse.m_values[Iy] = m_values[Jx]; inverse.m_values[Iz] = m_values[Kx];
	inverse.m_values[Jx] = m_values[Iy]; inverse.m_values[Jy] = m_values[Jy]; inverse.m_values[Jz] = m_values[Ky];
	inverse.m_values[Kx] = m_values[Iz]; inverse.m_values[Ky] = m_values[Jz]; inverse.m_values[Kz] = m_values[Kz];
	inverse.m_values[Tx] = -(inverse.m_values[Ix] * m_values[Tx] + inverse.m_values[Jx] * m_values[Ty] + inverse.m_values[Kx] * m_values[Tz]);
	inverse.m_values[Ty] = -(inverse.m_values[Iy] * m_values[Tx] + inverse.m_values[Jy] * m_values[Ty] + inverse.m_values[Ky] * m_values[Tz]);
	inverse.m_values[Tz] = -(inverse.m_values[Iz] * m_values[Tx] + inverse.m_values[Jz] * m_values[Ty] + inverse.m_values[Kz] * m_values[Tz]);
	return inverse;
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
	m_values[Ix] = iBasis2D.x; m_values[Iy] = iBasis2D.y; m_values[Iz] = 0.f; m_values[Iw] = 0.f;
	m_values[Jx] = jBasis2D.x; m_values[Jy] = jBasis2D.y; m_values[Jz] = 0.f; m_values[Jw] = 0.f;
}

//-----------------------------------------------------------------------------------------------
void Mat44::SetIJT2D(Vec2 const& iBasis2D, Vec2 const& jBasis2D, Vec2 const& translation2D)
{
	SetIJ2D(iBasis2D, jBasis2D);
	SetTranslation2D(translation2D);
}

//-----------------------------------------------------------------------------------------------
void Mat44::SetIJK3D(Vec3 const& iBasis3D, Vec3 const& jBasis3D, Vec3 const& kBasis3D)
{
	m_values[Ix] = iBasis3D.x; m_values[Iy] = iBasis3D.y; m_values[Iz] = iBasis3D.z; m_values[Iw] = 0.f;
	m_values[Jx] = jBasis3D.x; m_values[Jy] = jBasis3D.y; m_values[Jz] = jBasis3D.z; m_values[Jw] = 0.f;
	m_values[Kx] = kBasis3D.x; m_values[Ky] = kBasis3D.y; m_values[Kz] = kBasis3D.z; m_values[Kw] = 0.f;
}

//-----------------------------------------------------------------------------------------------
void Mat44::SetIJKT3D(Vec3 const& iBasis3D, Vec3 const& jBasis3D, Vec3 const& kBasis3D, Vec3 const& translation3D)
{
	SetIJK3D(iBasis3D, jBasis3D, kBasis3D);
	SetTranslation3D(translation3D);
}

//-----------------------------------------------------------------------------------------------
void Mat44::SetIJKT4D(Vec4 const& iBasis4D, Vec4 const& jBasis4D, Vec4 const& kBasis4D, Vec4 const& translation4D)
{
	m_values[Ix] = iBasis4D.x;      m_values[Iy] = iBasis4D.y;      m_values[Iz] = iBasis4D.z;      m_values[Iw] = iBasis4D.w;
	m_values[Jx] = jBasis4D.x;      m_values[Jy] = jBasis4D.y;      m_values[Jz] = jBasis4D.z;      m_values[Jw] = jBasis4D.w;
	m_values[Kx] = kBasis4D.x;      m_values[Ky] = kBasis4D.y;      m_values[Kz] = kBasis4D.z;      m_values[Kw] = kBasis4D.w;
	m_values[Tx] = translation4D.x; m_values[Ty] = translation4D.y; m_values[Tz] = translation4D.z; m_values[Tw] = translation4D.w;
}

//-----------------------------------------------------------------------------------------------
void Mat44::Transpose()
{
	float temp;
	temp = m_values[Iy]; m_values[Iy] = m_values[Jx]; m_values[Jx] = temp;
	temp = m_values[Iz]; m_values[Iz] = m_values[Kx]; m_values[Kx] = temp;
	temp = m_values[Iw]; m_values[Iw] = m_values[Tx]; m_values[Tx] = temp;

	temp = m_values[Jz]; m_values[Jz] = m_values[Ky]; m_values[Ky] = temp;
	temp = m_values[Jw]; m_values[Jw] = m_values[Ty]; m_values[Ty] = temp;
	temp = m_values[Kw]; m_values[Kw] = m_values[Tz]; m_values[Tz] = temp;
}

//-----------------------------------------------------------------------------------------------
void Mat44::Orthonormalize_XFwd_YLeft_ZUp()
{
	Vec3 iBasis3D = GetIBasis3D();
	Vec3 jBasis3D = GetJBasis3D();
	Vec3 kBasis3D = GetKBasis3D();
	iBasis3D = iBasis3D.GetNormalized();
	kBasis3D = (kBasis3D - DotProduct3D(kBasis3D, iBasis3D)*iBasis3D).GetNormalized();
	jBasis3D = (jBasis3D - DotProduct3D(jBasis3D, iBasis3D)*iBasis3D - DotProduct3D(jBasis3D, kBasis3D)*kBasis3D).GetNormalized();
	SetIJK3D(iBasis3D, jBasis3D, kBasis3D);
}

//-----------------------------------------------------------------------------------------------
void Mat44::Append(Mat44 const& appendThis)
{
	Mat44 result;
	for (int row = 0; row < 4; ++row)
	{
		for (int col = 0; col < 4; ++col)
		{
			result.m_values[row * 4 + col] =
				appendThis.m_values[row * 4 + 0] * m_values[0 * 4 + col] +
				appendThis.m_values[row * 4 + 1] * m_values[1 * 4 + col] +
				appendThis.m_values[row * 4 + 2] * m_values[2 * 4 + col] +
				appendThis.m_values[row * 4 + 3] * m_values[3 * 4 + col];
		}
	}
	*this = result;
}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendZRotation(float rotationDegreesAboutZ)
{
	Mat44 rotationMat = MakeZRotationDegrees(rotationDegreesAboutZ);
	Append(rotationMat);
}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendYRotation(float rotationDegreesAboutY)
{
	Mat44 rotationMat = MakeYRotationDegrees(rotationDegreesAboutY);
	Append(rotationMat);
}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendXRotation(float rotationDegreesAboutX)
{
	Mat44 rotationMat = MakeXRotationDegrees(rotationDegreesAboutX);
	Append(rotationMat);
}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendTranslation2D(Vec2 const& translationXY)
{
	Mat44 translationMat = MakeTranslation2D(translationXY);
	Append(translationMat);
}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendTranslation3D(Vec3 const& translationXYZ)
{
	Mat44 translationMat = MakeTranslation3D(translationXYZ);
	Append(translationMat);
}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendScaleUniform2D(float uniformScaleXY)
{
	Mat44 scaleMat = MakeUniformScale2D(uniformScaleXY);
	Append(scaleMat);
}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendScaleUniform3D(float uniformScaleXYZ)
{
	Mat44 scaleMat = MakeUniformScale3D(uniformScaleXYZ);
	Append(scaleMat);
}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendScaleNonUniform2D(Vec2 const& nonUniformScaleXY)
{
	Mat44 scaleMat = MakeNonUniformScale2D(nonUniformScaleXY);
	Append(scaleMat);
}

//-----------------------------------------------------------------------------------------------
void Mat44::AppendScaleNonUniform3D(Vec3 const& nonUniformScaleXYZ)
{
	Mat44 scaleMat = MakeNonUniformScale3D(nonUniformScaleXYZ);
	Append(scaleMat);
}

