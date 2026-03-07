#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Vec4.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/Capsule2.hpp"
#include "Engine/Math/LineSegment2.hpp"
#include "Engine/Math/OBB2.hpp"
#include "Engine/Math/Triangle2.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/Mat44.hpp"

#define _USE_MATH_DEFINES
#include <cmath>

//-----------------------------------------------------------------------------------------------
double GetClamped(double value, double minValue, double maxValue) {
	if (value <= maxValue && value >= minValue) {
		return value;
	}
	else if (value > maxValue) {
		return maxValue;
	}
	else {
		return minValue;
	}
}

float GetClamped(float value, float minValue, float maxValue) {
	if (value <= maxValue && value >= minValue) {
		return value;
	}
	else if (value > maxValue) {
		return maxValue;
	}
	else {
		return minValue;
	}
}

int GetClamped(int value, int minValue, int maxValue) {
	if (value <= maxValue && value >= minValue) {
		return value;
	}
	else if (value > maxValue) {
		return maxValue;
	}
	else {
		return minValue;
	}
}

//-----------------------------------------------------------------------------------------------
float GetClampedZeroToOne(float value) {
	return GetClamped(value, 0.f, 1.f);
}

//-----------------------------------------------------------------------------------------------
float Interpolate(float start, float end, float fractionTowardEnd) {
	return start + (end - start) * fractionTowardEnd;
}

Rgba8 Interpolate(Rgba8 start, Rgba8 end, float fractionTowardEnd) {
	return Rgba8(
		static_cast<unsigned char>(Interpolate(start.r, end.r, fractionTowardEnd)),
		static_cast<unsigned char>(Interpolate(start.g, end.g, fractionTowardEnd)),
		static_cast<unsigned char>(Interpolate(start.b, end.b, fractionTowardEnd)),
		static_cast<unsigned char>(Interpolate(start.a, end.a, fractionTowardEnd))
	);
}

Vertex Interpolate(Vertex start, Vertex end, float fractionTowardEnd) {
	return Vertex(Vec3(Interpolate(start.m_position.x, end.m_position.x, fractionTowardEnd),
					   Interpolate(start.m_position.y, end.m_position.y, fractionTowardEnd),
					   Interpolate(start.m_position.z, end.m_position.z, fractionTowardEnd)
					  ),
				  Rgba8(static_cast<unsigned char>(Interpolate(start.m_color.r, end.m_color.r, fractionTowardEnd)),
					  static_cast<unsigned char>(Interpolate(start.m_color.g, end.m_color.g, fractionTowardEnd)),
					  static_cast<unsigned char>(Interpolate(start.m_color.b, end.m_color.b, fractionTowardEnd)),
					  static_cast<unsigned char>(Interpolate(start.m_color.a, end.m_color.a, fractionTowardEnd))
				      ),
				  Vec2(Interpolate(start.m_uvTexCoords.x, end.m_uvTexCoords.x, fractionTowardEnd),
					   Interpolate(start.m_uvTexCoords.y, end.m_uvTexCoords.y, fractionTowardEnd)
					  ));
}

//-----------------------------------------------------------------------------------------------
float GetFractionWithinRange(float value, float rangeStart, float rangeEnd) {
	return (value - rangeStart) / (rangeEnd - rangeStart);
}

//-----------------------------------------------------------------------------------------------
float RangeMap(float inValue, float inStart, float inEnd, float outStart, float outEnd) {
	return Interpolate(outStart,outEnd,GetFractionWithinRange(inValue,inStart, inEnd));
}

//-----------------------------------------------------------------------------------------------
int RoundDownToInt(float value) {
	return static_cast<int>(floorf(value));
}

//-----------------------------------------------------------------------------------------------
float RangeMapClamped(float inValue, float inStart, float inEnd, float outStart, float outEnd){
	return Interpolate(outStart, outEnd, GetClampedZeroToOne(GetFractionWithinRange(inValue, inStart, inEnd)));
}

//-----------------------------------------------------------------------------------------------
float NormalizeByte(unsigned char byteValue) {
	return static_cast<float>(byteValue) / 255.f;
}

//-----------------------------------------------------------------------------------------------
unsigned char DenormalizeByte(float zeroToOne) {
	int result = static_cast<int>(zeroToOne * 256.f);
	return result >= 255 ? 255 : static_cast<unsigned char>(result);
}

//-----------------------------------------------------------------------------------------------
float ConvertDegreesToRadians(float degrees) {
	return degrees * ( static_cast<float>(M_PI) / 180.f);
}

//-----------------------------------------------------------------------------------------------
float ConvertRadiansToDegrees(float radians) {
	return radians * (180.f / static_cast<float>(M_PI));
}

//-----------------------------------------------------------------------------------------------
float CosDegrees(float degrees) {
	return cosf(ConvertDegreesToRadians(degrees));
}

//-----------------------------------------------------------------------------------------------
float SinDegrees(float degrees) {
	return sinf(ConvertDegreesToRadians(degrees));
}

//-----------------------------------------------------------------------------------------------
float Atan2Degrees(float y, float x) {
	return ConvertRadiansToDegrees(atan2f(y, x));
}

//-----------------------------------------------------------------------------------------------
float GetShortestAngularDispDegrees(float startDegrees, float endDegrees) {
	float diff = GetDegreeModulo(GetDegreeModulo(endDegrees) - GetDegreeModulo(startDegrees) + 180.f) - 180.f;
	return diff < -180.f ? diff+360.f : diff;
}

//-----------------------------------------------------------------------------------------------
float GetDegreeModulo(float angle) {
	if (angle < 360.f && angle > -360.f) {
		return angle;
	}

	return angle - static_cast<int>(angle / 360.f) * 360.f;
}

//-----------------------------------------------------------------------------------------------
float GetAngleDegreesBetweenVectors2D(Vec2 const& a, Vec2 const& b) {
	float productOfLengths = a.GetLength() * b.GetLength();
	if (productOfLengths == 0.f) {
		return 0.f;
	}

	return ConvertRadiansToDegrees(
				acosf(
					GetClamped(
						DotProduct2D(a, b) / productOfLengths, 
						-1.f,1.f
						)
					)
	);
}

//-----------------------------------------------------------------------------------------------
float GetTurnedTowardDegrees(float currentDegrees, float goalDegrees, float maxDeltaDegrees) {
	float diff = GetShortestAngularDispDegrees(currentDegrees, goalDegrees);

	if ( (diff < 0 ? -diff : diff) < maxDeltaDegrees) {
		return goalDegrees;
	}
	else {
		if (diff < 0) {
			return currentDegrees - maxDeltaDegrees;
		}
		else {
			return currentDegrees + maxDeltaDegrees;
		}
	}
}

//-----------------------------------------------------------------------------------------------
float DotProduct2D(Vec2 const& a, Vec2 const& b) {
	return a.x * b.x + a.y * b.y;
}

//-----------------------------------------------------------------------------------------------
float DotProduct3D(Vec3 const& a, Vec3 const& b) {
	return a.x * b.x + a.y * b.y + a.z * b.z;
}

//-----------------------------------------------------------------------------------------------
float DotProduct4D(Vec4 const& a, Vec4 const& b) {
	return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

//-----------------------------------------------------------------------------------------------
float CrossProduct2D(Vec2 const& a, Vec2 const& b) {
	return a.x * b.y - a.y * b.x;
}

//-----------------------------------------------------------------------------------------------
Vec3 CrossProduct3D(Vec3 const& a, Vec3 const& b) {
	return Vec3(
		a.y * b.z - a.z * b.y,
		a.z * b.x - a.x * b.z,
		a.x * b.y - a.y * b.x
	);
}

//-----------------------------------------------------------------------------------------------
float GetDistance2D(Vec2 const& positionA, Vec2 const& positionB) {
	return sqrtf(GetDistanceSquared2D(positionA, positionB));
}

//-----------------------------------------------------------------------------------------------
float GetDistanceSquared2D(Vec2 const& positionA, Vec2 const& positionB) {
	float dx = positionB.x - positionA.x;
	float dy = positionB.y - positionA.y;
	return (dx * dx) + (dy * dy);
}

//-----------------------------------------------------------------------------------------------
float GetDistance3D(Vec3 const& positionA, Vec3 const& positionB) {
	return sqrtf(GetDistanceSquared3D(positionA, positionB));
}

//-----------------------------------------------------------------------------------------------
float GetDistanceSquared3D(Vec3 const& positionA, Vec3 const& positionB) {
	float dx = positionB.x - positionA.x;
	float dy = positionB.y - positionA.y;
	float dz = positionB.z - positionA.z;
	return (dx * dx) + (dy * dy) + (dz * dz);
}

//-----------------------------------------------------------------------------------------------
float GetDistanceXY3D(Vec3 const& positionA, Vec3 const& positionB) {
	return sqrtf(GetDistanceXYSquared3D(positionA, positionB));
}

//-----------------------------------------------------------------------------------------------
float GetDistanceXYSquared3D(Vec3 const& positionA, Vec3 const& positionB) {
	float dx = positionB.x - positionA.x;
	float dy = positionB.y - positionA.y;
	return (dx * dx) + (dy * dy);
}

//-----------------------------------------------------------------------------------------------
int GetTaxicabDistance2D(IntVec2 const& pointA, IntVec2 const& pointB) {
	return abs(pointB.x - pointA.x) + abs(pointB.y - pointA.y);
}

//-----------------------------------------------------------------------------------------------
float GetProjectedLength2D(Vec2 const& vectorToProject, Vec2 const& vectorToProjectOnto) {
	return DotProduct2D(vectorToProject, vectorToProjectOnto) / vectorToProjectOnto.GetLength();
}

//-----------------------------------------------------------------------------------------------
Vec2 GetProjectedVector2D(Vec2 const& vectorToProject, Vec2 const& vectorToProjectOnto) {
	return vectorToProjectOnto.GetNormalized() * DotProduct2D(vectorToProject, vectorToProjectOnto) / vectorToProjectOnto.GetLength();
}

//-----------------------------------------------------------------------------------------------
bool DoDiscsOverlap(Vec2 const& centerA, float radiusA, Vec2 const& centerB, float radiusB) {
	float combinedRadii = radiusA + radiusB;
	float combinedRadiiSquared = combinedRadii * combinedRadii;
	float distanceSquared = GetDistanceSquared2D(centerA, centerB);
	return distanceSquared < combinedRadiiSquared;
}

//-----------------------------------------------------------------------------------------------
bool DoSpheresOverlap(Vec3 const& centerA, float radiusA, Vec3 const& centerB, float radiusB) {
	float combinedRadii = radiusA + radiusB;
	float combinedRadiiSquared = combinedRadii * combinedRadii;
	float distanceSquared = GetDistanceSquared3D(centerA, centerB);
	return distanceSquared < combinedRadiiSquared;
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideDisc2D(Vec2 const& point, Vec2 const& disCenter, float discRadius) {
	return GetDistanceSquared2D(point, disCenter) < discRadius*discRadius;
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideAABB2D(Vec2 const& point, AABB2 const& alignedBox) {
	return alignedBox.IsPointInside(point);
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideOBB2D(Vec2 const& point, OBB2 const& orientedBox) {
	Vec2 pointInOBBSpace = orientedBox.GetLocalPosForWorldPos(point);
	AABB2 alignedOBB = AABB2(Vec2(-orientedBox.m_halfDimensions.x, -orientedBox.m_halfDimensions.y), 
							Vec2(orientedBox.m_halfDimensions.x, orientedBox.m_halfDimensions.y));
	return alignedOBB.IsPointInside(pointInOBBSpace);
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideCapsule2D(Vec2 const& point, Capsule2 const& capsule) {
	Vec2 nearestPointOnAxis = GetNearestPointOnLineSegment2D(point, LineSegment2(capsule.m_start, capsule.m_end));
	return (point - nearestPointOnAxis).GetLengthSquared() < capsule.m_radius * capsule.m_radius;
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideTriangle2D(Vec2 const& point, Triangle2 const& triangle) {
	Vec2 side1 = triangle.m_pointsCounterClockwise[1] - triangle.m_pointsCounterClockwise[0];
	Vec2 refDir1 = point - triangle.m_pointsCounterClockwise[0];
	float sign1 = CrossProduct2D(refDir1, side1);
	if (sign1 > 0)
		return false;

	Vec2 side2 = triangle.m_pointsCounterClockwise[2] - triangle.m_pointsCounterClockwise[1];
	Vec2 refDir2 = point - triangle.m_pointsCounterClockwise[1];	
	float sign2 = CrossProduct2D(refDir2, side2);
	if (sign2 > 0)
		return false;

	Vec2 side3 = triangle.m_pointsCounterClockwise[0] - triangle.m_pointsCounterClockwise[2];
	Vec2 refDir3 = point - triangle.m_pointsCounterClockwise[2];
	float sign3 = CrossProduct2D(refDir3, side3);
	if (sign3 > 0)
		return false;

	return true;
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideOrientedSector2D(Vec2 const& point, Vec2 const& sectorTip, float sectorFwdDegress, float sectorApertureDegrees, float sectorRadius) {
	Vec2 pointDir = point - sectorTip;
	if (pointDir.GetLengthSquared() > sectorRadius * sectorRadius) {
		return false;
	}
	return GetAngleDegreesBetweenVectors2D(pointDir, Vec2(CosDegrees(sectorFwdDegress), SinDegrees(sectorFwdDegress))) < sectorApertureDegrees / 2.f;
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideDirectedSector2D(Vec2 const& point, Vec2 const& sectorTip, Vec2 const& sectorFwdNormal, float sectorApertureDegrees, float sectorRadius) {
	Vec2 pointDir = point - sectorTip;
	if (pointDir.GetLengthSquared() > sectorRadius * sectorRadius) {
		return false;
	}
	return GetAngleDegreesBetweenVectors2D(pointDir, sectorFwdNormal) < sectorApertureDegrees / 2.f;
}

//-----------------------------------------------------------------------------------------------
Vec2 GetNearestPointOnDisc2D(Vec2 const& referencePos, Vec2 const& discCenter, float discRadius) {
	if ((referencePos - discCenter).GetLength() < discRadius) {
		return referencePos;
	}
	return discCenter + (referencePos - discCenter).GetNormalized() * discRadius;
}

//-----------------------------------------------------------------------------------------------
Vec2 GetNearestPointOnAABB2D(Vec2 const& referencePos, AABB2 const& alignedBox) {
	return alignedBox.GetNearestPoint(referencePos);
}

//-----------------------------------------------------------------------------------------------
Vec2 GetNearestPointOnOBB2D(Vec2 const& referencePos, OBB2 const& orientedBox) {
	Vec2 pointInOBBSpace = orientedBox.GetLocalPosForWorldPos(referencePos);
	AABB2 alignedOBB = AABB2(- orientedBox.m_halfDimensions,
							 orientedBox.m_halfDimensions);
	return orientedBox.GetWorldPosForLocalPos(alignedOBB.GetNearestPoint(pointInOBBSpace));
}

//-----------------------------------------------------------------------------------------------
Vec2 GetNearestPointOnInfiniteLine2D(Vec2 const& referencePos, Vec2 const& pointOnLine, Vec2 const& anotherPointOnLine) {
	return pointOnLine + GetProjectedVector2D((referencePos - pointOnLine), (anotherPointOnLine - pointOnLine));
}

//-----------------------------------------------------------------------------------------------
Vec2 GetNearestPointOnLineSegment2D(Vec2 const& referencePos, LineSegment2 const& lineSegment) {
	Vec2 startToEnd = lineSegment.m_end - lineSegment.m_start;
	Vec2 startToRef = referencePos - lineSegment.m_start;

	if (DotProduct2D(startToEnd, startToRef) < 0)
		return lineSegment.m_start;

	Vec2 endToRef = referencePos - lineSegment.m_end;
	if (DotProduct2D(-startToEnd, endToRef) < 0)
		return lineSegment.m_end;

	return GetNearestPointOnInfiniteLine2D(referencePos, lineSegment.m_start, lineSegment.m_end);
}

//-----------------------------------------------------------------------------------------------
Vec2 GetNearestPointOnCapsule2D(Vec2 const& referencePos, Capsule2 const& capsule) {
	Vec2 nearestPointOnAxis = GetNearestPointOnLineSegment2D(referencePos, LineSegment2(capsule.m_start, capsule.m_end));
	if ((referencePos - nearestPointOnAxis).GetLengthSquared() < capsule.m_radius * capsule.m_radius)
		return referencePos;
	return nearestPointOnAxis + (referencePos - nearestPointOnAxis).GetNormalized() * capsule.m_radius;
}

//-----------------------------------------------------------------------------------------------
Vec2 GetNearestPointOnTriangle2D(Vec2 const& referencePos, Triangle2 const& triangle) {
	Vec2 side1 = triangle.m_pointsCounterClockwise[1] - triangle.m_pointsCounterClockwise[0];
	Vec2 refDir1 = referencePos - triangle.m_pointsCounterClockwise[0];
	Vec2 side2 = triangle.m_pointsCounterClockwise[2] - triangle.m_pointsCounterClockwise[1];
	Vec2 refDir2 = referencePos - triangle.m_pointsCounterClockwise[1];
	Vec2 side3 = triangle.m_pointsCounterClockwise[0] - triangle.m_pointsCounterClockwise[2];
	Vec2 refDir3 = referencePos - triangle.m_pointsCounterClockwise[2];

	float sign1 = CrossProduct2D(refDir1, side1);
	float sign2 = CrossProduct2D(refDir2, side2);
	float sign3 = CrossProduct2D(refDir3, side3);

	if (sign1 < 0 && sign2 < 0 && sign3 < 0)
		return referencePos;
	if (sign1 > 0 && sign2 < 0 && sign3 > 0)
		return triangle.m_pointsCounterClockwise[0];
	if (sign1 > 0 && sign2<0 && sign3<0)
		return GetNearestPointOnLineSegment2D(referencePos, LineSegment2(triangle.m_pointsCounterClockwise[0], triangle.m_pointsCounterClockwise[1]));
	if (sign1 > 0 && sign2 > 0 && sign3 < 0)
		return triangle.m_pointsCounterClockwise[1];
	if (sign1 < 0 && sign2 > 0 && sign3 < 0)
		return GetNearestPointOnLineSegment2D(referencePos, LineSegment2(triangle.m_pointsCounterClockwise[1], triangle.m_pointsCounterClockwise[2]));
	if (sign1 < 0 && sign2 > 0 && sign3 > 0)
		return triangle.m_pointsCounterClockwise[2];
	if (sign1 < 0 && sign2 < 0 && sign3 > 0)
		return GetNearestPointOnLineSegment2D(referencePos, LineSegment2(triangle.m_pointsCounterClockwise[2], triangle.m_pointsCounterClockwise[0]));
	return referencePos;
}

//-----------------------------------------------------------------------------------------------
bool PushDiscOutOfFixedPoint2D(Vec2& mobileDiscCenter, float discRadius, Vec2 const& fixedPoint) {
	if (!IsPointInsideDisc2D(fixedPoint, mobileDiscCenter, discRadius)) {
		return false;
	}

	Vec2 outOfPoint = mobileDiscCenter - fixedPoint;
	float diff = discRadius - outOfPoint.GetLength();
	mobileDiscCenter += outOfPoint.GetNormalized() * diff;
	return true;
}

//-----------------------------------------------------------------------------------------------
bool PushDiscOutOfFixedDisc2D(Vec2& mobileDiscCenter, float discRadius, Vec2 const& fixedDiscCenter, float fixedDiscRadius) {
	Vec2 outOfDisc = mobileDiscCenter - fixedDiscCenter;
	float distance = outOfDisc.GetLength();

	if (distance > discRadius + fixedDiscRadius) {
		return false;
	}
	float diff = discRadius + fixedDiscRadius - distance;
	mobileDiscCenter += outOfDisc.GetNormalized() * diff;

	return true;
}

//-----------------------------------------------------------------------------------------------
bool PushDiscsOutOfEachOther2D(Vec2& aCenter, float aRadius, Vec2& bCenter, float bRadius) {
	Vec2 aTob = bCenter - aCenter;
	Vec2 bToa = aCenter - bCenter;
	float abDistance = aTob.GetLength();

	if (abDistance > aRadius + bRadius) {
		return false;
	}
	float diff = (aRadius + bRadius - abDistance)/2.f;
	aCenter += bToa.GetNormalized() * diff;
	bCenter += aTob.GetNormalized() * diff;

	return true;
}

//-----------------------------------------------------------------------------------------------
bool PushDiscOutOfFixedAABB2D(Vec2& mobileDiscCenter, float discRadius, AABB2 const& fixedBox) {
	Vec2 nearestPoint = fixedBox.GetNearestPoint(mobileDiscCenter);
	if ((nearestPoint - mobileDiscCenter).GetLengthSquared() > discRadius * discRadius) {
		return false;
	}
	if (nearestPoint != mobileDiscCenter) {
		Vec2 dirToDisc = mobileDiscCenter - nearestPoint;
		mobileDiscCenter = nearestPoint + dirToDisc.GetNormalized() * discRadius;
		return true;
	}

	float leftDist = std::abs(mobileDiscCenter.x - fixedBox.m_mins.x);
	float rightDist = std::abs(fixedBox.m_maxs.x - mobileDiscCenter.x);
	float bottomDist = std::abs(mobileDiscCenter.y - fixedBox.m_mins.y);
	float topDist = std::abs(fixedBox.m_maxs.y - mobileDiscCenter.y);
	float minDist = leftDist;
	Vec2 pushDir = Vec2(-1.f, 0.f);
	if (rightDist < minDist) {
		minDist = rightDist;
		pushDir = Vec2(1.f, 0.f);
	}
	if (bottomDist < minDist) {
		minDist = bottomDist;
		pushDir = Vec2(0.f, -1.f);
	}
	if (topDist < minDist) {
		minDist = topDist;
		pushDir = Vec2(0.f, 1.f);
	}
	mobileDiscCenter += pushDir * (minDist + discRadius);
	return true;
}

//-----------------------------------------------------------------------------------------------
RaycastResult2D RaycastVsDisc2D(Vec2 startPos, Vec2 fwdNormal, float maxDist, Vec2 discCenter, float discRadius) {
	RaycastResult2D result;

	Vec2 toDisc = discCenter - startPos;
	float normalProject = DotProduct2D(toDisc, fwdNormal.GetRotatedBy90Degrees());
	if (fabs(normalProject) >= discRadius) {
		return result;
	}
	float fwdProject = DotProduct2D(toDisc, fwdNormal);
	if (fwdProject >= maxDist + discRadius) {
		return result;
	}
	if (fwdProject < -discRadius) {
		return result;
	}	
	if (IsPointInsideDisc2D(startPos, discCenter, discRadius)) {
		result.m_didImpact = true;
		result.m_impactDist = 0.f;
		result.m_impactPos = startPos;
		result.m_impactNormal = -fwdNormal;
		result.m_rayStartPos = startPos;
		result.m_rayFwdNormal = fwdNormal;
		result.m_rayMaxLength = maxDist;
		return result;
	}
	float crossDis = discRadius * discRadius - normalProject * normalProject;
	if (crossDis <= 0) {
		return result;
	}
	crossDis = sqrtf(crossDis);
	if (crossDis >= fwdProject) {
		return result;
	}
	if (fwdProject - crossDis >= maxDist) {
		return result;
	}


	result.m_didImpact = true;
	result.m_impactDist = fwdProject - crossDis;
	result.m_impactPos = startPos + fwdNormal * result.m_impactDist;
	result.m_impactNormal = (result.m_impactPos - discCenter).GetNormalized();
	result.m_rayStartPos = startPos;
	result.m_rayFwdNormal = fwdNormal;
	result.m_rayMaxLength = maxDist;
	return result;
}

//-----------------------------------------------------------------------------------------------
RaycastResult2D RaycastVsLineSegment2D(Vec2 startPos, Vec2 fwdNormal, float maxDist, LineSegment2 const& lineSegment) {
	RaycastResult2D result;

	Vec2 endPos = startPos + fwdNormal * maxDist;

	float rayMinX = startPos.x > endPos.x ? endPos.x : startPos.x;
	float rayMaxX = startPos.x > endPos.x ? startPos.x : endPos.x;
	float rayMinY = startPos.y > endPos.y ? endPos.y : startPos.y;
	float rayMaxY = startPos.y > endPos.y ? startPos.y : endPos.y;

	float segMinX = lineSegment.m_start.x > lineSegment.m_end.x ? lineSegment.m_end.x : lineSegment.m_start.x;
	float segMaxX = lineSegment.m_start.x > lineSegment.m_end.x ? lineSegment.m_start.x : lineSegment.m_end.x;
	float segMinY = lineSegment.m_start.y > lineSegment.m_end.y ? lineSegment.m_end.y : lineSegment.m_start.y;
	float segMaxY = lineSegment.m_start.y > lineSegment.m_end.y ? lineSegment.m_start.y : lineSegment.m_end.y;

	if (rayMaxX < segMinX || rayMinX > segMaxX || rayMaxY < segMinY || rayMinY > segMaxY) {
		return result;
	}

	Vec2 r = fwdNormal * maxDist;
	Vec2 s = lineSegment.m_end - lineSegment.m_start;
	Vec2 qp = lineSegment.m_start - startPos;

	float rxs = r.x * s.y - r.y * s.x;

	if (std::abs(rxs) < 1e-7f) {
		return result;
	}

	float t = (qp.x * s.y - qp.y * s.x) / rxs;
	if (t < 0.f || t > 1.f) {
		return result;
	}

	float u = (qp.x * r.y - qp.y * r.x) / rxs;
	if (u < 0.f || u > 1.f) {
		return result;
	}

	result.m_didImpact = true;
	result.m_impactDist = t * maxDist;
	result.m_impactPos = startPos + fwdNormal * result.m_impactDist;

	Vec2 normal(-s.y, s.x);
	if (DotProduct2D(normal, fwdNormal) > 0) {
		normal *= -1.f;
	}
	result.m_impactNormal = normal.GetNormalized();
	result.m_rayStartPos = startPos;
	result.m_rayFwdNormal = fwdNormal;
	result.m_rayMaxLength = maxDist;

	return result;
}

//-----------------------------------------------------------------------------------------------
RaycastResult2D RaycastVsAABB2D(Vec2 startPos, Vec2 fwdNormal, float maxDist, AABB2 const& aabb) {
	RaycastResult2D result;

	float invDirX = 1.0f / fwdNormal.x;
	float invDirY = 1.0f / fwdNormal.y;

	float tx1 = (aabb.m_mins.x - startPos.x) * invDirX;
	float tx2 = (aabb.m_maxs.x - startPos.x) * invDirX;
	float txMin = (tx1 < tx2) ? tx1 : tx2;
	float txMax = (tx1 < tx2) ? tx2 : tx1;

	float ty1 = (aabb.m_mins.y - startPos.y) * invDirY;
	float ty2 = (aabb.m_maxs.y - startPos.y) * invDirY;
	float tyMin = (ty1 < ty2) ? ty1 : ty2;
	float tyMax = (ty1 < ty2) ? ty2 : ty1;

	float tNear = (txMin > tyMin) ? txMin : tyMin;
	float tFar = (txMax < tyMax) ? txMax : tyMax;

	if (tNear > tFar || tFar < 0.f || tNear > maxDist) {
		return result;
	}

	if (tNear < 0.f) {
		result.m_didImpact = true;
		result.m_impactDist = 0.f;
		result.m_impactPos = startPos;
		result.m_impactNormal = -fwdNormal;
		result.m_rayStartPos = startPos;
		result.m_rayFwdNormal = fwdNormal;
		result.m_rayMaxLength = maxDist;
		return result;
	}

	result.m_didImpact = true;
	result.m_impactDist = tNear;
	result.m_impactPos.x = startPos.x + fwdNormal.x * tNear;
	result.m_impactPos.y = startPos.y + fwdNormal.y * tNear;

	if (tNear == txMin) {
		result.m_impactNormal = (invDirX > 0.f) ? Vec2{ -1.f, 0.f } : Vec2{ 1.f, 0.f };
	}
	else {
		result.m_impactNormal = (invDirY > 0.f) ? Vec2{ 0.f, -1.f } : Vec2{ 0.f, 1.f };
	}

	result.m_rayStartPos = startPos;
	result.m_rayFwdNormal = fwdNormal;
	result.m_rayMaxLength = maxDist;

	return result;
}

//-----------------------------------------------------------------------------------------------
void TransformPosition2D(Vec2& posToTransform, float uniformScale, float rotationDegrees, Vec2 const& translation) {
	posToTransform.x *= uniformScale;
	posToTransform.y *= uniformScale;

	float cosTheta = CosDegrees(rotationDegrees);
	float sinTheta = SinDegrees(rotationDegrees);
	float rotatedX = (posToTransform.x * cosTheta) - (posToTransform.y * sinTheta);
	float rotatedY = (posToTransform.x * sinTheta) + (posToTransform.y * cosTheta);
	posToTransform.x = rotatedX;
	posToTransform.y = rotatedY;

	posToTransform.x += translation.x;
	posToTransform.y += translation.y;
}

//-----------------------------------------------------------------------------------------------
void TransformPositionXY3D(Vec3& posToTransform, float xyScale, float zRotationDegrees, Vec2 const& xyTranslation) {
	posToTransform.x *= xyScale;
	posToTransform.y *= xyScale;

	float cosTheta = CosDegrees(zRotationDegrees);
	float sinTheta = SinDegrees(zRotationDegrees);
	float rotatedX = (posToTransform.x * cosTheta) - (posToTransform.y * sinTheta);
	float rotatedY = (posToTransform.x * sinTheta) + (posToTransform.y * cosTheta);
	posToTransform.x = rotatedX;
	posToTransform.y = rotatedY;

	posToTransform.x += xyTranslation.x;
	posToTransform.y += xyTranslation.y;
}

//-----------------------------------------------------------------------------------------------
void TransformPosition2D(Vec2& posToTransform, Vec2 const& iBasis, Vec2 const& jBasis, Vec2 const& translation) {
	float newX = iBasis.x * posToTransform.x + jBasis.x * posToTransform.y + translation.x;
	float newY = iBasis.y * posToTransform.x + jBasis.y * posToTransform.y + translation.y;
	posToTransform.x = newX;
	posToTransform.y = newY;
}

//-----------------------------------------------------------------------------------------------
void TransformPositionXY3D(Vec3& posToTransform, Vec2 const& iBasis, Vec2 const& jBasis, Vec2 const& translation) {
	float newX = iBasis.x * posToTransform.x + jBasis.x * posToTransform.y + translation.x;
	float newY = iBasis.y * posToTransform.x + jBasis.y * posToTransform.y + translation.y;
	posToTransform.x = newX;
	posToTransform.y = newY;
}

//-----------------------------------------------------------------------------------------------
void ReverseTransformPosition2D(Vec2& posToTransform, Vec2 const& iBasis, Vec2 const& jBasis, Vec2 const& translation) {
	posToTransform += translation;
	float newX = iBasis.x * posToTransform.x + jBasis.x * posToTransform.y;
	float newY = iBasis.y * posToTransform.x + jBasis.y * posToTransform.y;
	posToTransform.x = newX;
	posToTransform.y = newY;
}

Mat44 GetBillboardTransform(BillboardType billboardType, Mat44 const& targetTransform, Vec3 const& billboardPosition, Vec2 const& billboardScale) {
	Mat44 billboardTransform;
	billboardTransform.SetTranslation3D(billboardPosition);

	if (billboardType == BillboardType::WORLD_UP_FACING) {
		Vec3 targetRight = targetTransform.GetIBasis3D().GetNormalized();
		Vec3 billboardForward = CrossProduct3D(Vec3(0.f, 0.f, 1.f), targetRight).GetNormalized();
		billboardTransform.SetIJK3D(-targetRight,  -billboardForward, Vec3(0.f, 0.f, 1.f));
	}
	else if (billboardType == BillboardType::WORLD_UP_OPPOSING) {
		Vec3 targetRight = targetTransform.GetIBasis3D().GetNormalized();
		Vec3 billboardForward = CrossProduct3D(Vec3(0.f, 0.f, 1.f), targetRight).GetNormalized();
		billboardTransform.SetIJK3D(targetRight, billboardForward, Vec3(0.f, 0.f, 1.f));
	}
	else if (billboardType == BillboardType::FULL_FACING) {
		Vec3 targetRight = targetTransform.GetIBasis3D().GetNormalized();
		Vec3 targetUp = targetTransform.GetJBasis3D().GetNormalized();
		Vec3 billboardForward = CrossProduct3D(targetUp, targetRight).GetNormalized();
		billboardTransform.SetIJK3D(-targetRight, -targetUp, -billboardForward);
	}
	else if (billboardType == BillboardType::FULL_OPPOSING) {
		Vec3 targetRight = targetTransform.GetIBasis3D().GetNormalized();
		Vec3 targetUp = targetTransform.GetJBasis3D().GetNormalized();
		Vec3 billboardForward = CrossProduct3D(targetUp, targetRight).GetNormalized();
		billboardTransform.SetIJK3D(targetRight, targetUp, -billboardForward);
	}

	billboardTransform.AppendScaleNonUniform3D(Vec3(0.f, billboardScale.x, billboardScale.y));

	return billboardTransform;
}