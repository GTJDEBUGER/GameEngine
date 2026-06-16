#include "Engine/Math/Quaternion.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/MathUtils.hpp"
#include <cmath>

//-----------------------------------------------------------------------------------------------
Quaternion::Quaternion(Quaternion const& copyFrom) :
	i(copyFrom.i),
	j(copyFrom.j),
	k(copyFrom.k),
	w(copyFrom.w)
{
}

//-----------------------------------------------------------------------------------------------
Quaternion::Quaternion(float initialI, float initialJ, float initialK, float initialW) :
	i(initialI),
	j(initialJ),
	k(initialK),
	w(initialW)
{
}

//-----------------------------------------------------------------------------------------------
Quaternion::Quaternion(EulerAngles const& eulerAnglesForm)
{
	i = SinDegrees(eulerAnglesForm.m_yawDegrees * 0.5f) * CosDegrees(eulerAnglesForm.m_pitchDegrees * 0.5f) * CosDegrees(eulerAnglesForm.m_rollDegrees * 0.5f) -
		CosDegrees(eulerAnglesForm.m_yawDegrees * 0.5f) * SinDegrees(eulerAnglesForm.m_pitchDegrees * 0.5f) * SinDegrees(eulerAnglesForm.m_rollDegrees * 0.5f);
	j = CosDegrees(eulerAnglesForm.m_yawDegrees * 0.5f) * SinDegrees(eulerAnglesForm.m_pitchDegrees * 0.5f) * CosDegrees(eulerAnglesForm.m_rollDegrees * 0.5f) +
		SinDegrees(eulerAnglesForm.m_yawDegrees * 0.5f) * CosDegrees(eulerAnglesForm.m_pitchDegrees * 0.5f) * SinDegrees(eulerAnglesForm.m_rollDegrees * 0.5f);
	k = CosDegrees(eulerAnglesForm.m_yawDegrees * 0.5f) * CosDegrees(eulerAnglesForm.m_pitchDegrees * 0.5f) * SinDegrees(eulerAnglesForm.m_rollDegrees * 0.5f) -
		SinDegrees(eulerAnglesForm.m_yawDegrees * 0.5f) * SinDegrees(eulerAnglesForm.m_pitchDegrees * 0.5f) * CosDegrees(eulerAnglesForm.m_rollDegrees * 0.5f);
	w = CosDegrees(eulerAnglesForm.m_yawDegrees * 0.5f) * CosDegrees(eulerAnglesForm.m_pitchDegrees * 0.5f) * CosDegrees(eulerAnglesForm.m_rollDegrees * 0.5f) +
		SinDegrees(eulerAnglesForm.m_yawDegrees * 0.5f) * SinDegrees(eulerAnglesForm.m_pitchDegrees * 0.5f) * SinDegrees(eulerAnglesForm.m_rollDegrees * 0.5f);
}

//-----------------------------------------------------------------------------------------------
Quaternion::Quaternion(Vec3 const& axis, float orientation)
{
	i = axis.x * SinDegrees(orientation * 0.5f);
	j = axis.y * SinDegrees(orientation * 0.5f);
	k = axis.z * SinDegrees(orientation * 0.5f);
	w = CosDegrees(orientation * 0.5f);
}

//-----------------------------------------------------------------------------------------------
float Quaternion::GetLength() const
{
	return sqrtf(i * i + j * j + k * k + w * w);
}

//-----------------------------------------------------------------------------------------------
Quaternion const Quaternion::GetNormalized() const
{
	float length = GetLength();
	if (length == 0.f) return Quaternion(0.f, 0.f, 0.f, 1.f);
	return Quaternion(i / length, j / length, k / length, w / length);
}

//-----------------------------------------------------------------------------------------------
void Quaternion::Normalize()
{
	float length = GetLength();
	if (length == 0.f) {
		i = 0.f;
		j = 0.f;
		k = 0.f;
		w = 1.f;
	}
	else {
		i /= length;
		j /= length;
		k /= length;
		w /= length;
	}
}

//-----------------------------------------------------------------------------------------------
void Quaternion::AddScaledVector(Vec3 const& vectorToScaleAndAdd, float scale)
{
	float scaledI = vectorToScaleAndAdd.x * scale;
	float scaledJ = vectorToScaleAndAdd.y * scale;
	float scaledK = vectorToScaleAndAdd.z * scale;
	Quaternion scaledVectorQuat(scaledI, scaledJ, scaledK, 0.f);
	Quaternion resultQuat = scaledVectorQuat * (*this);
	i += resultQuat.i * 0.5f;
	j += resultQuat.j * 0.5f;
	k += resultQuat.k * 0.5f;
	w += resultQuat.w * 0.5f;
}

//-----------------------------------------------------------------------------------------------
EulerAngles Quaternion::GetAsEulerAngles() const
{
	EulerAngles result;
	result.m_yawDegrees = Atan2Degrees(2.f * (i * j + k * w), 1.f - 2.f * (j * j + k * k));
	result.m_pitchDegrees = AsinDegrees(2.f * (i * k - w * j));
	result.m_rollDegrees = Atan2Degrees(2.f * (i * w + j * k), 1.f - 2.f * (k * k + w * w));
	return result;
}

//-----------------------------------------------------------------------------------------------
bool Quaternion::operator==(Quaternion const& compare) const
{
	return (i == compare.i) && (j == compare.j) && (k == compare.k) && (w == compare.w);
}

//-----------------------------------------------------------------------------------------------
bool Quaternion::operator!=(Quaternion const& compare) const
{
	return !(*this == compare);
}

//-----------------------------------------------------------------------------------------------
void Quaternion::operator=(Quaternion const& copyFrom)
{
	i = copyFrom.i;
	j = copyFrom.j;
	k = copyFrom.k;
	w = copyFrom.w;
}

//-----------------------------------------------------------------------------------------------
Quaternion const Quaternion::operator*(Quaternion const& quaternionToMultiply) const
{
	Quaternion result;
	result.i = w * quaternionToMultiply.i + i * quaternionToMultiply.w + j * quaternionToMultiply.k - k * quaternionToMultiply.j;
	result.j = w * quaternionToMultiply.j - i * quaternionToMultiply.k + j * quaternionToMultiply.w + k * quaternionToMultiply.i;
	result.k = w * quaternionToMultiply.k + i * quaternionToMultiply.j - j * quaternionToMultiply.i + k * quaternionToMultiply.w;
	result.w = w * quaternionToMultiply.w - i * quaternionToMultiply.i - j * quaternionToMultiply.j - k * quaternionToMultiply.k;
	return result;
}

//-----------------------------------------------------------------------------------------------
Quaternion const Quaternion::operator*(float uniformScale) const
{
	return Quaternion(i * uniformScale, j * uniformScale, k * uniformScale, w * uniformScale);
}

//-----------------------------------------------------------------------------------------------
Quaternion const Quaternion::operator/(float uniformScale) const
{
	return Quaternion(i / uniformScale, j / uniformScale, k / uniformScale, w / uniformScale);
}

//-----------------------------------------------------------------------------------------------
Quaternion const Quaternion::operator+(Quaternion const& quaternionToAdd) const
{
	return Quaternion(i + quaternionToAdd.i, j + quaternionToAdd.j, k + quaternionToAdd.k, w + quaternionToAdd.w);
}

//-----------------------------------------------------------------------------------------------
Quaternion const Quaternion::operator-(Quaternion const& quaternionToSubtract) const
{
	return Quaternion(i - quaternionToSubtract.i, j - quaternionToSubtract.j, k - quaternionToSubtract.k, w - quaternionToSubtract.w);
}