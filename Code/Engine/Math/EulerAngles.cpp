#include "Engine/Math/EulerAngles.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/StringUtils.hpp"

//-----------------------------------------------------------------------------------------------
EulerAngles::EulerAngles(float yawDegrees, float pitchDegrees, float rollDegrees)
	: m_yawDegrees(yawDegrees)
	, m_pitchDegrees(pitchDegrees)
	, m_rollDegrees(rollDegrees)
{
}

//-----------------------------------------------------------------------------------------------
Vec3 EulerAngles::GetForwardDir_IFwd_JLeft_KUp() const
{
	float cosYaw = CosDegrees(m_yawDegrees);
	float sinYaw = SinDegrees(m_yawDegrees);
	float cosPitch = CosDegrees(m_pitchDegrees);
	float sinPitch = SinDegrees(m_pitchDegrees);
	return Vec3(
		cosYaw * cosPitch,
		sinYaw * cosPitch,
		-sinPitch
	);
}

//-----------------------------------------------------------------------------------------------
Vec3 EulerAngles::GetLeftDir_IFwd_JLeft_KUp() const
{
	float cosYaw = CosDegrees(m_yawDegrees);
	float sinYaw = SinDegrees(m_yawDegrees);
	float cosPitch = CosDegrees(m_pitchDegrees);
	float sinPitch = SinDegrees(m_pitchDegrees);
	float cosRoll = CosDegrees(m_rollDegrees);
	float sinRoll = SinDegrees(m_rollDegrees);
	return Vec3(
		cosYaw * sinPitch * sinRoll - sinYaw * cosRoll,
		sinYaw * sinPitch * sinRoll + cosYaw * cosRoll,
		cosPitch * sinRoll
	);
}

//-----------------------------------------------------------------------------------------------
Vec3 EulerAngles::GetUpDir_IFwd_JLeft_KUp() const
{
	float cosYaw = CosDegrees(m_yawDegrees);
	float sinYaw = SinDegrees(m_yawDegrees);
	float cosPitch = CosDegrees(m_pitchDegrees);
	float sinPitch = SinDegrees(m_pitchDegrees);
	float cosRoll = CosDegrees(m_rollDegrees);
	float sinRoll = SinDegrees(m_rollDegrees);
	return Vec3(
		cosYaw * sinPitch * cosRoll + sinYaw * sinRoll,
		sinYaw * sinPitch * cosRoll - cosYaw * sinRoll,
		cosPitch * cosRoll
	);
}

//-----------------------------------------------------------------------------------------------
void EulerAngles::GetAsVectors_IFwd_JLeft_KUp(Vec3& out_forwardIBasis, Vec3& out_leftJBasis, Vec3& out_upKBasis) const
{
	float cosYaw = CosDegrees(m_yawDegrees);
	float sinYaw = SinDegrees(m_yawDegrees);
	float cosPitch = CosDegrees(m_pitchDegrees);
	float sinPitch = SinDegrees(m_pitchDegrees);
	float cosRoll = CosDegrees(m_rollDegrees);
	float sinRoll = SinDegrees(m_rollDegrees);

	out_forwardIBasis = Vec3(
		cosYaw * cosPitch,
		sinYaw * cosPitch,
		-sinPitch
	);
	out_leftJBasis = Vec3(
		cosYaw * sinPitch * sinRoll - sinYaw * cosRoll,
		sinYaw * sinPitch * sinRoll + cosYaw * cosRoll,
		cosPitch * sinRoll
	);
	out_upKBasis = Vec3(
		cosYaw * sinPitch * cosRoll + sinYaw * sinRoll,
		sinYaw * sinPitch * cosRoll - cosYaw * sinRoll,
		cosPitch * cosRoll
	);
}

//-----------------------------------------------------------------------------------------------
Mat44 EulerAngles::GetAsMatrix_IFwd_JLeft_KUp() const
{
	Vec3 iBiasis;
	Vec3 jBiasis;
	Vec3 kBiasis;
	GetAsVectors_IFwd_JLeft_KUp(iBiasis, jBiasis, kBiasis);
	return Mat44(iBiasis, jBiasis, kBiasis, Vec3());
}

//-----------------------------------------------------------------------------------------------
void EulerAngles::SetFromText(char const* text)
{
	Strings splitedStrings = SplitStringOnDelimiter(text, ',');
	if (splitedStrings.size() == 3) {
		m_yawDegrees = static_cast<float>(std::atof(splitedStrings[0].data()));
		m_pitchDegrees = static_cast<float>(std::atof(splitedStrings[1].data()));
		m_rollDegrees = static_cast<float>(std::atof(splitedStrings[2].data()));
	}
}

//-----------------------------------------------------------------------------------------------
EulerAngles const EulerAngles::operator + (EulerAngles const& anglesToAdd) const
{
	return EulerAngles(m_yawDegrees + anglesToAdd.m_yawDegrees, m_pitchDegrees + anglesToAdd.m_pitchDegrees, m_rollDegrees + anglesToAdd.m_rollDegrees);
}

//-----------------------------------------------------------------------------------------------
void EulerAngles::operator += (EulerAngles const& anglesToAdd)
{
	m_yawDegrees += anglesToAdd.m_yawDegrees;
	m_pitchDegrees += anglesToAdd.m_pitchDegrees;
	m_rollDegrees += anglesToAdd.m_rollDegrees;
}

//-----------------------------------------------------------------------------------------------
EulerAngles const EulerAngles::operator *(float uniformScale) const {
	return EulerAngles(m_yawDegrees*uniformScale, m_pitchDegrees*uniformScale, m_rollDegrees*uniformScale);
}

//-----------------------------------------------------------------------------------------------
EulerAngles const Interpolate(EulerAngles const& from, EulerAngles const& to, float lerpFraction)
{
	float shortestYawDisp = GetShortestAngularDispDegrees(from.m_yawDegrees, to.m_yawDegrees);
	return EulerAngles(
		from.m_yawDegrees + shortestYawDisp*lerpFraction,
		from.m_pitchDegrees + (to.m_pitchDegrees - from.m_pitchDegrees) * lerpFraction,
		from.m_rollDegrees + (to.m_rollDegrees - from.m_rollDegrees) * lerpFraction
	);
}

//-----------------------------------------------------------------------------------------------
EulerAngles const EulerAngles::MakeLookDirectionEulerAngles(Vec3 const& lookDirection)
{
	float yawDegrees = Atan2Degrees(lookDirection.y, lookDirection.x);
	float pitchDegrees = Atan2Degrees(-lookDirection.z, Vec2(lookDirection.x, lookDirection.y).GetLength());
	return EulerAngles(yawDegrees, pitchDegrees, 0.f);
}