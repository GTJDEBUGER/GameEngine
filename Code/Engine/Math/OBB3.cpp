#include "Engine/Math/OBB3.hpp"
#include "Engine/Math/MathUtils.hpp"

//-----------------------------------------------------------------------------------------------
OBB3::OBB3(OBB3 const& copyFrom) :
	m_center(copyFrom.m_center),
	m_iBasisNormal(copyFrom.m_iBasisNormal),
	m_jBasisNormal(copyFrom.m_jBasisNormal),
	m_halfDimensions(copyFrom.m_halfDimensions) {
	m_kBasisNormal = CrossProduct3D(m_iBasisNormal, m_jBasisNormal);
}

//-----------------------------------------------------------------------------------------------
OBB3::OBB3(Vec3 const& center, Vec3 const& iBasisNormal, Vec3 const& jBasisNormal, Vec3 const& halfDimensions) :
	m_center(center),
	m_iBasisNormal(iBasisNormal),
	m_jBasisNormal(jBasisNormal),
	m_halfDimensions(halfDimensions) {
	m_kBasisNormal = CrossProduct3D(m_iBasisNormal, m_jBasisNormal);
}

//-----------------------------------------------------------------------------------------------
OBB3::OBB3(Vec3 const& center, EulerAngles const& eulerDegrees, Vec3 const& halfDimensions) :
	m_center(center),
	m_halfDimensions(halfDimensions) {
	SetOrientationFromEuler(eulerDegrees);
}

//-----------------------------------------------------------------------------------------------
void OBB3::GetCornerPoints(Vec3* out_eightCornerWorldPositions) const {
	out_eightCornerWorldPositions[0] = GetWorldPosForLocalPos(Vec3(m_halfDimensions.x, m_halfDimensions.y, m_halfDimensions.z));
	out_eightCornerWorldPositions[1] = GetWorldPosForLocalPos(Vec3(m_halfDimensions.x, m_halfDimensions.y, -m_halfDimensions.z));
	out_eightCornerWorldPositions[2] = GetWorldPosForLocalPos(Vec3(m_halfDimensions.x, -m_halfDimensions.y, -m_halfDimensions.z));
	out_eightCornerWorldPositions[3] = GetWorldPosForLocalPos(Vec3(m_halfDimensions.x, -m_halfDimensions.y, m_halfDimensions.z));
	out_eightCornerWorldPositions[4] = GetWorldPosForLocalPos(Vec3(-m_halfDimensions.x, m_halfDimensions.y, m_halfDimensions.z));
	out_eightCornerWorldPositions[5] = GetWorldPosForLocalPos(Vec3(-m_halfDimensions.x, m_halfDimensions.y, -m_halfDimensions.z));
	out_eightCornerWorldPositions[6] = GetWorldPosForLocalPos(Vec3(-m_halfDimensions.x, -m_halfDimensions.y, -m_halfDimensions.z));
	out_eightCornerWorldPositions[7] = GetWorldPosForLocalPos(Vec3(-m_halfDimensions.x, -m_halfDimensions.y, m_halfDimensions.z));
}

//-----------------------------------------------------------------------------------------------
Vec3 const OBB3::GetLocalPosForWorldPos(Vec3 const& worldPos) const {
	Vec3 displacement = worldPos - m_center;

	return Vec3(
		DotProduct3D(displacement, m_iBasisNormal),
		DotProduct3D(displacement, m_jBasisNormal),
		DotProduct3D(displacement, m_kBasisNormal)
	);
}

//-----------------------------------------------------------------------------------------------
Vec3 const OBB3::GetWorldPosForLocalPos(Vec3 const& localPos) const {
	Vec3 returnVal = m_center;
	returnVal += m_iBasisNormal * localPos.x;
	returnVal += m_jBasisNormal * localPos.y;
	returnVal += m_kBasisNormal * localPos.z;
	return returnVal;
}

//-----------------------------------------------------------------------------------------------
void OBB3::SetOrientationFromEuler(EulerAngles const& eulerDegrees) {
	float cy = CosDegrees(eulerDegrees.m_yawDegrees);
	float sy = SinDegrees(eulerDegrees.m_yawDegrees);
	float cp = CosDegrees(eulerDegrees.m_pitchDegrees);
	float sp = SinDegrees(eulerDegrees.m_pitchDegrees);
	float cr = CosDegrees(eulerDegrees.m_rollDegrees);
	float sr = SinDegrees(eulerDegrees.m_rollDegrees);

	m_iBasisNormal = Vec3(
		cy * cp,
		sy * cp,
		sp
	);

	m_jBasisNormal = Vec3(
		-sy * cr + cy * sp * sr,
		cy * cr + sy * sp * sr,
		-cp * sr
	);

	m_kBasisNormal = CrossProduct3D(m_iBasisNormal, m_jBasisNormal);
}