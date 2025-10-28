#include "Engine/Math/OBB2.hpp"
#include "Engine/Math/MathUtils.hpp"

//-----------------------------------------------------------------------------------------------
OBB2::OBB2(OBB2 const& copyFrom) :
	m_center(copyFrom.m_center),
	m_iBasisNormal(copyFrom.m_iBasisNormal),
	m_halfDimensions(copyFrom.m_halfDimensions) {
}

//-----------------------------------------------------------------------------------------------
OBB2::OBB2(Vec2 const& center, Vec2 const& iBasisNormal, Vec2 const& halfDimensions) :
	m_center(center),
	m_iBasisNormal(iBasisNormal),
	m_halfDimensions(halfDimensions){
}

//-----------------------------------------------------------------------------------------------
void OBB2::GetCornerPoints(Vec2* out_fourCornerWorldPositions) const {
	out_fourCornerWorldPositions[0] = Vec2(m_halfDimensions.x, m_halfDimensions.y);
	out_fourCornerWorldPositions[1] = Vec2(m_halfDimensions.x, -m_halfDimensions.y);
	out_fourCornerWorldPositions[2] = Vec2(-m_halfDimensions.x, -m_halfDimensions.y);
	out_fourCornerWorldPositions[3] = Vec2(-m_halfDimensions.x, m_halfDimensions.y);
	TransformPosition2D(out_fourCornerWorldPositions[0], m_iBasisNormal, m_iBasisNormal.GetRotatedBy90Degrees(), m_center);
	TransformPosition2D(out_fourCornerWorldPositions[1], m_iBasisNormal, m_iBasisNormal.GetRotatedBy90Degrees(), m_center);
	TransformPosition2D(out_fourCornerWorldPositions[2], m_iBasisNormal, m_iBasisNormal.GetRotatedBy90Degrees(), m_center);
	TransformPosition2D(out_fourCornerWorldPositions[3], m_iBasisNormal, m_iBasisNormal.GetRotatedBy90Degrees(), m_center);
}

//-----------------------------------------------------------------------------------------------
Vec2 const OBB2::GetLocalPosForWorldPos(Vec2 const& worldPos) const {
	Vec2 returnVal = worldPos;
	Vec2 iReverseBiasis = Vec2::MakeFromPolarDegrees(-m_iBasisNormal.GetOrientationDegrees());
	ReverseTransformPosition2D(returnVal, iReverseBiasis, iReverseBiasis.GetRotatedBy90Degrees(), -m_center);
	return returnVal;
}

//-----------------------------------------------------------------------------------------------
Vec2 const OBB2::GetWorldPosForLocalPos(Vec2 const& localPos) const {
	Vec2 returnVal = localPos;
	TransformPosition2D(returnVal, m_iBasisNormal, m_iBasisNormal.GetRotatedBy90Degrees(), m_center);
	return returnVal;
}

//-----------------------------------------------------------------------------------------------
void OBB2::RotateAboutCenter(float rotationDeltaDegrees) {
	m_iBasisNormal.RotateDegrees(rotationDeltaDegrees);
}