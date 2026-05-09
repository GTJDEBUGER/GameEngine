#pragma once
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/EulerAngles.hpp"

//-----------------------------------------------------------------------------------------------
struct OBB3
{
public:
	Vec3 m_center;
	Vec3 m_iBasisNormal;
	Vec3 m_jBasisNormal;
	Vec3 m_kBasisNormal;
	Vec3 m_halfDimensions;

public:
	~OBB3() {};
	OBB3() {};
	OBB3(OBB3 const& copyFrom);
	explicit OBB3(Vec3 const& center, Vec3 const& iBiasisNormal, Vec3 const& jBiasisNormal, Vec3 const& halfDimensions);
	explicit OBB3(Vec3 const& center, EulerAngles const& eulerDegrees, Vec3 const& halfDimensions);

	void GetCornerPoints(Vec3* out_fourCornerWorldPositions) const;
	Vec3 const GetLocalPosForWorldPos(Vec3 const& worldPos) const;
	Vec3 const GetWorldPosForLocalPos(Vec3 const& localPos) const;
	void SetOrientationFromEuler(EulerAngles const& eulerDegrees);
};