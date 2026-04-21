#include "Engine/Math/CubicHermiteSpline2.hpp"
#include "Engine/Math/CubicHermiteCurve2.hpp"
#include "Engine/Math/MathUtils.hpp"

//-----------------------------------------------------------------------------------------------
CubicHermiteSpline2::CubicHermiteSpline2(std::vector<Vec2> const& positions) {
	m_positions = positions;
	int n = (int)positions.size();
	if (n < 2) return;

	m_velocities.resize(n);

	for (int i = 0; i < n; i++) {
		if (i == 0 || i == n - 1) {
			m_velocities[i] = Vec2(0.f, 0.f);
		}
		else {
			m_velocities[i] = (m_positions[i + 1] - m_positions[i - 1]) * 0.5f;
		}
	}

	for (int i = 0; i < n - 1; i++) {
		m_segments.push_back( new CubicHermiteCurve2(m_positions[i], m_velocities[i], m_positions[i + 1], m_velocities[i + 1]));
	}
}

//-----------------------------------------------------------------------------------------------
CubicHermiteSpline2::CubicHermiteSpline2(std::vector<Vec2> const& positions, std::vector<Vec2> const& velocities) {
	m_positions = positions;
	m_velocities = velocities;
	int n = (int)positions.size();
	if (n < 2 || (int)velocities.size() != n) return;
	for (int i = 0; i < n - 1; i++) {
		m_segments.push_back(new CubicHermiteCurve2(m_positions[i], m_velocities[i], m_positions[i + 1], m_velocities[i + 1]));
	}
}

//-----------------------------------------------------------------------------------------------
CubicHermiteSpline2::~CubicHermiteSpline2() {
	for (CubicHermiteCurve2* segment : m_segments) {
		delete segment;
	}
	m_segments.clear();
}

//-----------------------------------------------------------------------------------------------
Vec2 CubicHermiteSpline2::EvaluateAtParametric(float paramatricZeroToOne) const {
	if (m_segments.empty()) return Vec2(0.f, 0.f);
	float t = GetClampedZeroToOne(paramatricZeroToOne) * (float)m_segments.size();
	int segmentIndex = (int)t;
	float segmentT = t - segmentIndex;
	if (segmentIndex >= (int)m_segments.size()) {
		segmentIndex = (int)m_segments.size() - 1;
		segmentT = 1.f;
	}
	return m_segments[segmentIndex]->EvaluateAtParametric(segmentT);
}

//-----------------------------------------------------------------------------------------------
float CubicHermiteSpline2::GetApproximateLength(int numSubdivisions) const {
	float length = 0.f;
	for (CubicHermiteCurve2* segment : m_segments) {
		length += segment->GetApproximateLength(numSubdivisions);
	}
	return length;
}

//-----------------------------------------------------------------------------------------------
Vec2 CubicHermiteSpline2::EvaluateAtApproximateDistance(float distanceAlongCurve, int numSubdivisions) const {
	float totalLength = GetApproximateLength(numSubdivisions);
	float clampedDistance = GetClamped(distanceAlongCurve, 0.f, totalLength);
	float accumulatedLength = 0.f;
	for (CubicHermiteCurve2* segment : m_segments) {
		float segmentLength = segment->GetApproximateLength(numSubdivisions);
		if (accumulatedLength + segmentLength >= clampedDistance) {
			float remainingDistance = clampedDistance - accumulatedLength;
			return segment->EvaluateAtApproximateDistance(remainingDistance, numSubdivisions);
		}
		accumulatedLength += segmentLength;
	}
	return m_segments.back()->EvaluateAtParametric(1.f);
}