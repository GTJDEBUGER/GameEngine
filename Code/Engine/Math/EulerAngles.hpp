#pragma once

struct Vec3;
struct Mat44;

//-----------------------------------------------------------------------------------------------
struct EulerAngles {
public:
	EulerAngles() = default;
	EulerAngles(float yawDegrees, float pitchDegrees, float rollDegrees);
	Vec3  GetForwardDir_IFwd_JLeft_KUp() const;
	Vec3  GetLeftDir_IFwd_JLeft_KUp() const;
	Vec3  GetUpDir_IFwd_JLeft_KUp() const;
	void  GetAsVectors_IFwd_JLeft_KUp(Vec3& out_forwardIBasis, Vec3& out_leftJBasis, Vec3& out_upKBasis) const;
	Mat44 GetAsMatrix_IFwd_JLeft_KUp() const;
	void  SetFromText(char const* text);

	EulerAngles const operator + (EulerAngles const& anglesToAdd) const;
	void operator += (EulerAngles const& anglesToAdd);
	EulerAngles const operator *(float uniformScale) const;
	friend EulerAngles const Interpolate(EulerAngles const& from, EulerAngles const& to, float lerpFraction);
	
	static EulerAngles const MakeLookDirectionEulerAngles(Vec3 const& lookDIrection);

public:
	float m_yawDegrees = 0.f;
	float m_pitchDegrees = 0.f;
	float m_rollDegrees = 0.f;
};