#define _USE_MATH_DEFINES
#include <math.h>
#include <iostream>

#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Math/AABB2.hpp"

//-----------------------------------------------------------------------------------------------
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
	return ConvertRadiansToDegrees(acosf(DotProduct2D(a, b) / (a.GetLength() * b.GetLength())));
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
	return distanceSquared <= combinedRadiiSquared;
}

//-----------------------------------------------------------------------------------------------
bool DoSpheresOverlap(Vec3 const& centerA, float radiusA, Vec3 const& centerB, float radiusB) {
	float combinedRadii = radiusA + radiusB;
	float combinedRadiiSquared = combinedRadii * combinedRadii;
	float distanceSquared = GetDistanceSquared3D(centerA, centerB);
	return distanceSquared <= combinedRadiiSquared;
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideDisc2D(Vec2 const& point, Vec2 const& disCenter, float discRadius) {
	return GetDistanceSquared2D(point, disCenter) < discRadius*discRadius;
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
	Vec2 aTob = bCenter-aCenter;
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

	Vec2 boxCenter = fixedBox.GetCenter();
	Vec2 dirToDisc = (mobileDiscCenter - boxCenter).GetNormalized();
	dirToDisc.x = GetClamped(dirToDisc.x, fixedBox.m_mins.x, fixedBox.m_maxs.x);
	dirToDisc.y = GetClamped(dirToDisc.y, fixedBox.m_mins.y,fixedBox.m_maxs.y);
	mobileDiscCenter = boxCenter + dirToDisc + dirToDisc.GetNormalized() * discRadius;

	return true;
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
void TransformVertexArrayXY3D(int numVerts, Vertex* verts, float uniformScaleXY, float rotationDegreesAboutZ, Vec2 const& translationXY) {
	for (int i = 0; i < numVerts; i++) {
		TransformPositionXY3D(verts[i].m_position, uniformScaleXY, rotationDegreesAboutZ, translationXY);
	}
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