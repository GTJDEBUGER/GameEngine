#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/Vec4.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/Capsule2.hpp"
#include "Engine/Math/LineSegment2.hpp"
#include "Engine/Math/OBB2.hpp"
#include "Engine/Math/OBB3.hpp"
#include "Engine/Math/Plane3.hpp"
#include "Engine/Math/Triangle2.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Math/AABB3.hpp"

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

Vec3 GetClamped(Vec3 const& value, float minValue, float maxValue) {
	float length = value.GetLength();
	if (length == 0) {
		return value;
	}

	if (length <= maxValue && length >= minValue) {
		return value;
	}
	else if (length > maxValue) {
		return value / length * maxValue;
	}
	else {
		return value / length * minValue;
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

Vec2 Interpolate(Vec2 start, Vec2 end, float fractionTowardEnd) {
	return Vec2(Interpolate(start.x, end.x, fractionTowardEnd),
				Interpolate(start.y, end.y, fractionTowardEnd));
}

Vec3 Interpolate(Vec3 start, Vec3 end, float fractionTowardEnd) {
	return Vec3(Interpolate(start.x, end.x, fractionTowardEnd),
				Interpolate(start.y, end.y, fractionTowardEnd),
				Interpolate(start.z, end.z, fractionTowardEnd));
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
float AsinDegrees(float value) {
	return ConvertRadiansToDegrees(asinf(value));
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
float GetAngleDegreesBetweenVectors3D(Vec3 const& a, Vec3 const& b) {
	float productOfLengths = a.GetLength() * b.GetLength();
	if (productOfLengths == 0.f) {
		return 0.f;
	}
	return ConvertRadiansToDegrees(
				acosf(
					GetClamped(
						DotProduct3D(a, b) / productOfLengths, 
						-1.f,1.f
						)
					)
	);
}

//-----------------------------------------------------------------------------------------------
float GetTurnedTowardDegrees(float currentDegrees, float goalDegrees, float maxDeltaDegrees) {
	if (maxDeltaDegrees < 0.f) {
		return goalDegrees;
	}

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
bool DoAABBsOverlap3D(AABB3 const& aabbA, AABB3 const& aabbB) {
	if (aabbA.m_mins.x > aabbB.m_maxs.x || aabbA.m_maxs.x < aabbB.m_mins.x) {
		return false;
	}
	if (aabbA.m_mins.y > aabbB.m_maxs.y || aabbA.m_maxs.y < aabbB.m_mins.y) {
		return false;
	}
	if (aabbA.m_mins.z > aabbB.m_maxs.z || aabbA.m_maxs.z < aabbB.m_mins.z) {
		return false;
	}
	return true;
}

//-----------------------------------------------------------------------------------------------
bool DoSpheresOverlap3D(Vec3 const& centerA, float radiusA, Vec3 const& centerB, float radiusB) {
	float combinedRadii = radiusA + radiusB;
	float combinedRadiiSquared = combinedRadii * combinedRadii;
	float distanceSquared = GetDistanceSquared3D(centerA, centerB);
	return distanceSquared < combinedRadiiSquared;
}

//-----------------------------------------------------------------------------------------------
bool DoZCylinderOverlap3D(
	Vec2 const& cylinder1CenterXY, float cylinder1Radius, FloatRange cylinder1MinMaxZ,
	Vec2 const& cylinder2CenterXY, float cylinder2Radius, FloatRange cylinder2MinMaxZ) {
	if (!cylinder1MinMaxZ.IsOverlappingWith(cylinder2MinMaxZ)) {
		return false;
	}
	float distanceSq = (cylinder1CenterXY - cylinder2CenterXY).GetLengthSquared();

	float radiusSum = cylinder1Radius + cylinder2Radius;
	float radiusSumSq = radiusSum * radiusSum;

	return distanceSq <= radiusSumSq;
}

//-----------------------------------------------------------------------------------------------
bool DoSphereAndAABBOverlap3D(Vec3 const& sphereCenter, float sphereRadius, AABB3 const& aabb) {
	float squaredDistance = 0.0f;

	if (sphereCenter.x < aabb.m_mins.x) {
		float d = sphereCenter.x - aabb.m_mins.x;
		squaredDistance += d * d;
	}
	else if (sphereCenter.x > aabb.m_maxs.x) {
		float d = sphereCenter.x - aabb.m_maxs.x;
		squaredDistance += d * d;
	}

	if (sphereCenter.y < aabb.m_mins.y) {
		float d = sphereCenter.y - aabb.m_mins.y;
		squaredDistance += d * d;
	}
	else if (sphereCenter.y > aabb.m_maxs.y) {
		float d = sphereCenter.y - aabb.m_maxs.y;
		squaredDistance += d * d;
	}

	if (sphereCenter.z < aabb.m_mins.z) {
		float d = sphereCenter.z - aabb.m_mins.z;
		squaredDistance += d * d;
	}
	else if (sphereCenter.z > aabb.m_maxs.z) {
		float d = sphereCenter.z - aabb.m_maxs.z;
		squaredDistance += d * d;
	}

	return squaredDistance <= (sphereRadius * sphereRadius);
}

//-----------------------------------------------------------------------------------------------
bool DoZCylinderAndAABBOverlap3D(Vec2 const& cylinderCenterXY, float cylinderRadius, FloatRange cylinderMinMaxZ, AABB3 const& aabb) {
	if (!cylinderMinMaxZ.IsOverlappingWith(FloatRange(aabb.m_mins.z, aabb.m_maxs.z))) {
		return false;
	}
	AABB2 aabbXY(
		Vec2(aabb.m_mins.x, aabb.m_mins.y),
		Vec2(aabb.m_maxs.x, aabb.m_maxs.y)
	);
	Vec2 closestPointOnAABB = GetNearestPointOnAABB2D(cylinderCenterXY, aabbXY);
	float distanceSq = (closestPointOnAABB - cylinderCenterXY).GetLengthSquared();

	return distanceSq <= (cylinderRadius * cylinderRadius);
}

//-----------------------------------------------------------------------------------------------
bool DoZCylinderAndSphereOverlap3D(Vec2 const& cylinderCenterXY, float cylinderRadius, FloatRange cylinderMinMaxZ, Vec3 const& sphereCenter, float sphereRadius) {
	float totalRadius = cylinderRadius + sphereRadius;
	float totalRadiusSq = totalRadius * totalRadius;

	float closestZ = sphereCenter.z;
	if (closestZ < cylinderMinMaxZ.m_min) closestZ = cylinderMinMaxZ.m_min;
	else if (closestZ > cylinderMinMaxZ.m_max) closestZ = cylinderMinMaxZ.m_max;

	float dz = sphereCenter.z - closestZ;
	float dx = sphereCenter.x - cylinderCenterXY.x;
	float dy = sphereCenter.y - cylinderCenterXY.y;

	float distanceSq = (dx * dx) + (dy * dy) + (dz * dz);

	return distanceSq <= totalRadiusSq;
}

//-----------------------------------------------------------------------------------------------
bool DoSphereAndOBBOverlap3D(Vec3 const& sphereCenter, float sphereRadius, OBB3 const& orientedBox) {
	Vec3 nearestPointOnOBB = GetNearestPointOnOBB3D(sphereCenter, orientedBox);
	return GetDistanceSquared3D(sphereCenter, nearestPointOnOBB) <= (sphereRadius * sphereRadius);
}

//-----------------------------------------------------------------------------------------------
bool DoSphereAndPlaneOverlap3D(Vec3 const& sphereCenter, float sphereRadius, Plane3 const& plane) {
	float distanceToCenter = plane.GetDistanceToPoint(sphereCenter);
	return std::abs(distanceToCenter) <= sphereRadius;
}

//-----------------------------------------------------------------------------------------------
bool DoAABBAndPlaneOverlap3D(AABB3 const& aabb, Plane3 const& plane) {
	Vec3 center = (aabb.m_maxs + aabb.m_mins) * 0.5f;
	Vec3 halfExtents = (aabb.m_maxs - aabb.m_mins) * 0.5f;

	float projectedRadius = halfExtents.x * std::abs(plane.m_normal.x) +
		halfExtents.y * std::abs(plane.m_normal.y) +
		halfExtents.z * std::abs(plane.m_normal.z);

	float distanceToCenter = plane.GetDistanceToPoint(center);

	return std::abs(distanceToCenter) <= projectedRadius;
}

//-----------------------------------------------------------------------------------------------
bool DoOBBAndPlaneOverlap3D(OBB3 const& orientedBox, Plane3 const& plane) {
	float projectedRadius =
		orientedBox.m_halfDimensions.x * std::abs(DotProduct3D(orientedBox.m_iBasisNormal, plane.m_normal)) +
		orientedBox.m_halfDimensions.y * std::abs(DotProduct3D(orientedBox.m_jBasisNormal, plane.m_normal)) +
		orientedBox.m_halfDimensions.z * std::abs(DotProduct3D(orientedBox.m_kBasisNormal, plane.m_normal));

	float distanceToCenter = plane.GetDistanceToPoint(orientedBox.m_center);

	return std::abs(distanceToCenter) <= projectedRadius;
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
bool IsPointInsideAABB3D(Vec3 const& point, AABB3 const& alignedBox) {
	return alignedBox.IsPointInside(point);
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideSphere3D(Vec3 const& point, Vec3 const& sphereCenter, float sphereRadius) {
	return GetDistanceSquared3D(point, sphereCenter) < sphereRadius * sphereRadius;
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideCylinderZ3D(Vec3 const& point, Vec2 const& cylinderCenterXY, float cylinderRadius, FloatRange cylinderMinMaxZ) {
	if (point.z < cylinderMinMaxZ.m_min || point.z > cylinderMinMaxZ.m_max) {
		return false;
	}
	return IsPointInsideDisc2D(Vec2(point.x, point.y), cylinderCenterXY, cylinderRadius);
}

//-----------------------------------------------------------------------------------------------
bool IsPointInsideOBB3D(Vec3 const& point, OBB3 const& orientedBox) {
	Vec3 displacement = point - orientedBox.m_center;

	float localX = DotProduct3D(displacement, orientedBox.m_iBasisNormal);
	if (localX > orientedBox.m_halfDimensions.x || localX < -orientedBox.m_halfDimensions.x) {
		return false;
	}

	float localY = DotProduct3D(displacement, orientedBox.m_jBasisNormal);
	if (localY > orientedBox.m_halfDimensions.y || localY < -orientedBox.m_halfDimensions.y) {
		return false;
	}

	float localZ = DotProduct3D(displacement, orientedBox.m_kBasisNormal);
	if (localZ > orientedBox.m_halfDimensions.z || localZ < -orientedBox.m_halfDimensions.z) {
		return false;
	}

	return true;
}

//-----------------------------------------------------------------------------------------------
bool IsPointInFrontOfPlane3D(Vec3 const& point, Plane3 const& plane) {
	return plane.GetDistanceToPoint(point) > 0.f;
}

//-----------------------------------------------------------------------------------------------
Vec2 GetNearestPointOnDisc2D(Vec2 const& referencePos, Vec2 const& discCenter, float discRadius) {
	float distanceSq = GetDistanceSquared2D(referencePos, discCenter);
	if (distanceSq < discRadius * discRadius) {
		return referencePos;
	}
	Vec2 normalizedDir = (referencePos - discCenter) / sqrtf(distanceSq);
	return discCenter + normalizedDir * discRadius;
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
Vec3 GetNearestPointOnAABB3D(Vec3 const& referencePos, AABB3 const& alignedBox) {
	return alignedBox.GetNearestPoint(referencePos);
}

//-----------------------------------------------------------------------------------------------
Vec3 GetNearestPointOnSphere3D(Vec3 const& referencePos, Vec3 const& sphereCenter, float sphereRadius) {
	float distanceSq = GetDistanceSquared3D(referencePos, sphereCenter);
	if (distanceSq < sphereRadius * sphereRadius) {
		return referencePos;
	}

	return sphereCenter + (referencePos - sphereCenter).GetNormalized() * sphereRadius;
}

//-----------------------------------------------------------------------------------------------
Vec3 GetNearestPointOnCylinderZ3D(Vec3 const& referencePos, Vec2 const& cylinderCenterXY, float cylinderRadius, FloatRange cylinderMinMaxZ) {
	float nearestZ = referencePos.z;
	if (nearestZ < cylinderMinMaxZ.m_min) {
		nearestZ = cylinderMinMaxZ.m_min;
	}
	else if (nearestZ > cylinderMinMaxZ.m_max) {
		nearestZ = cylinderMinMaxZ.m_max;
	}

	float dx = referencePos.x - cylinderCenterXY.x;
	float dy = referencePos.y - cylinderCenterXY.y;
	float distSq = dx * dx + dy * dy;

	if (distSq <= cylinderRadius * cylinderRadius) {
		return Vec3(referencePos.x, referencePos.y, nearestZ);
	}

	float dist = sqrtf(distSq);
	float scale = cylinderRadius / dist;

	float nearestX = cylinderCenterXY.x + dx * scale;
	float nearestY = cylinderCenterXY.y + dy * scale;

	return Vec3(nearestX, nearestY, nearestZ);
}

//-----------------------------------------------------------------------------------------------
Vec3 GetNearestPointOnOBB3D(Vec3 const& referencePos, OBB3 const& orientedBox) {
	Vec3 displacement = referencePos - orientedBox.m_center;

	float localX = DotProduct3D(displacement, orientedBox.m_iBasisNormal);
	float localY = DotProduct3D(displacement, orientedBox.m_jBasisNormal);
	float localZ = DotProduct3D(displacement, orientedBox.m_kBasisNormal);

	float minX = -orientedBox.m_halfDimensions.x;
	float maxX = orientedBox.m_halfDimensions.x;
	float clampedX = localX < minX ? minX : (localX > maxX ? maxX : localX);

	float minY = -orientedBox.m_halfDimensions.y;
	float maxY = orientedBox.m_halfDimensions.y;
	float clampedY = localY < minY ? minY : (localY > maxY ? maxY : localY);

	float minZ = -orientedBox.m_halfDimensions.z;
	float maxZ = orientedBox.m_halfDimensions.z;
	float clampedZ = localZ < minZ ? minZ : (localZ > maxZ ? maxZ : localZ);

	Vec3 nearestPoint = orientedBox.m_center;
	nearestPoint += orientedBox.m_iBasisNormal * clampedX;
	nearestPoint += orientedBox.m_jBasisNormal * clampedY;
	nearestPoint += orientedBox.m_kBasisNormal * clampedZ;

	return nearestPoint;
}

//-----------------------------------------------------------------------------------------------
Vec3 GetNearestPointOnPlane3D(Vec3 const& referencePos, Plane3 const& plane) {
	float distanceToPlane = DotProduct3D(plane.m_normal, referencePos) - plane.m_distance;
	return referencePos - plane.m_normal * distanceToPlane;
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
bool PushZCylinderOutOfFixedZCylinder3D(
	Vec3& mobileCenter, float mobileRadius, FloatRange mobileMinMaxZ,
	Vec3 const& fixedCenter, float fixedRadius, FloatRange fixedMinMaxZ, bool* isZPush)
{
	if(isZPush!=nullptr) *isZPush = false;
	if (mobileMinMaxZ.m_min >= fixedMinMaxZ.m_max || mobileMinMaxZ.m_max <= fixedMinMaxZ.m_min) {
		return false;
	}

	float dx = mobileCenter.x - fixedCenter.x;
	float dy = mobileCenter.y - fixedCenter.y;
	float distSqXY = (dx * dx) + (dy * dy);
	float radiusSum = mobileRadius + fixedRadius;

	if (distSqXY >= radiusSum * radiusSum) {
		return false;
	}

	float distXY = sqrtf(distSqXY);
	float pushDistXY = radiusSum - distXY;

	float pushDistZUp = fixedMinMaxZ.m_max - mobileMinMaxZ.m_min;
	float pushDistZDown = mobileMinMaxZ.m_max - fixedMinMaxZ.m_min;
	float pushDistZ = (pushDistZUp < pushDistZDown) ? pushDistZUp : -pushDistZDown;
	float absPushDistZ = (pushDistZ > 0.f) ? pushDistZ : -pushDistZ;

	if (pushDistXY <= absPushDistZ) {
		if (distXY > 0.0001f) {
			float fraction = pushDistXY / distXY;
			mobileCenter.x += dx * fraction;
			mobileCenter.y += dy * fraction;
		}
		else {
			mobileCenter.x += radiusSum;
		}
	}
	else {
		mobileCenter.z += pushDistZ;
		if (isZPush != nullptr) *isZPush = true;
	}

	return true;
}

//-----------------------------------------------------------------------------------------------
bool PushZCylinderOutOfFixedAABB3D(Vec3& mobileCylinderCenter, float mobileCylinderRadius, FloatRange mobileCylinderMinMaxZ, AABB3 const& fixedBox, bool* isZPush)
{
	if (isZPush != nullptr) *isZPush = false;
	FloatRange fixedBoxMinMaxZ(fixedBox.m_mins.z, fixedBox.m_maxs.z);
	if (!mobileCylinderMinMaxZ.IsOverlappingWith(fixedBoxMinMaxZ)) {
		return false;
	}

	AABB2 fixedBoxXY(Vec2(fixedBox.m_mins.x, fixedBox.m_mins.y), Vec2(fixedBox.m_maxs.x, fixedBox.m_maxs.y));
	Vec2 cylinderPosXY = Vec2(mobileCylinderCenter.x, mobileCylinderCenter.y);
	Vec2 nearestPointOnBoxXY = fixedBoxXY.GetNearestPoint(cylinderPosXY);

	float distSqXY = (cylinderPosXY - nearestPointOnBoxXY).GetLengthSquared();
	float radiusSq = mobileCylinderRadius * mobileCylinderRadius;

	if (distSqXY >= radiusSq) {
		return false;
	}

	float distXY = sqrtf(distSqXY);
	float pushDistXY = 0.f;
	Vec3 pushDirXY;

	if (distXY > 0.0001f) {
		pushDistXY = mobileCylinderRadius - distXY;
		Vec2 dir2D = (cylinderPosXY - nearestPointOnBoxXY).GetNormalized();
		pushDirXY = Vec3(dir2D.x, dir2D.y, 0.f);
	}
	else {
		float distToNorth = (fixedBox.m_maxs.x + mobileCylinderRadius) - mobileCylinderCenter.x;
		float distToSouth = mobileCylinderCenter.x - (fixedBox.m_mins.x - mobileCylinderRadius);
		float distToWest = (fixedBox.m_maxs.y + mobileCylinderRadius) - mobileCylinderCenter.y;
		float distToEast = mobileCylinderCenter.y - (fixedBox.m_mins.y - mobileCylinderRadius);

		pushDistXY = distToNorth;
		pushDirXY = Vec3(1.f, 0.f, 0.f);

		if (distToSouth < pushDistXY) { pushDistXY = distToSouth; pushDirXY = Vec3(-1.f, 0.f, 0.f); }
		if (distToWest < pushDistXY) { pushDistXY = distToWest;  pushDirXY = Vec3(0.f, 1.f, 0.f); }
		if (distToEast < pushDistXY) { pushDistXY = distToEast;  pushDirXY = Vec3(0.f, -1.f, 0.f); }
	}

	float pushDistUp = fixedBox.m_maxs.z - mobileCylinderMinMaxZ.m_min;
	float pushDistDown = mobileCylinderMinMaxZ.m_max - fixedBox.m_mins.z;

	if (pushDistUp < pushDistXY && pushDistUp < pushDistDown) {
		mobileCylinderCenter.z += pushDistUp;
		if (isZPush != nullptr) *isZPush = true;
	}
	else if (pushDistDown < pushDistXY) {
		mobileCylinderCenter.z -= pushDistDown;
		if (isZPush != nullptr) *isZPush = true;
	}
	else {
		mobileCylinderCenter += pushDirXY * pushDistXY;
	}

	return true;
}

//-----------------------------------------------------------------------------------------------
bool PushZCylindersOutOfEachOther3D(
	Vec3& aCenter, float aRadius, FloatRange aMinMaxZ,
	Vec3& bCenter, float bRadius, FloatRange bMinMaxZ, bool* isZPush)
{
	if (isZPush != nullptr) *isZPush = false;
	if (aMinMaxZ.m_min >= bMinMaxZ.m_max || bMinMaxZ.m_min >= aMinMaxZ.m_max) {
		return false;
	}

	float dx = bCenter.x - aCenter.x;
	float dy = bCenter.y - aCenter.y;
	float distSqXY = (dx * dx) + (dy * dy);
	float radiusSum = aRadius + bRadius;

	if (distSqXY >= radiusSum * radiusSum) {
		return false;
	}

	float distXY = sqrtf(distSqXY);
	float pushDistXY = (distXY > 0.0001f) ? (radiusSum - distXY) : radiusSum;

	float pushZUp = bMinMaxZ.m_max - aMinMaxZ.m_min;
	float pushZDown = aMinMaxZ.m_max - bMinMaxZ.m_min;
	float absPushZUp = (pushZUp > 0.f) ? pushZUp : -pushZUp;
	float absPushZDown = (pushZDown > 0.f) ? pushZDown : -pushZDown;

	float pushDistZ = (absPushZUp < absPushZDown) ? pushZUp : -pushZDown;
	float absPushDistZ = (pushDistZ > 0.f) ? pushDistZ : -pushDistZ;

	
	if (pushDistXY <= absPushDistZ) {
		float moveX, moveY;
		if (distXY > 0.0001f) {
			float halfFraction = (pushDistXY * 0.5f) / distXY;
			moveX = dx * halfFraction;
			moveY = dy * halfFraction;
		}
		else {
			moveX = radiusSum * 0.5f;
			moveY = 0.f;
		}
		aCenter.x -= moveX;
		aCenter.y -= moveY;
		bCenter.x += moveX;
		bCenter.y += moveY;
	}
	else {
		float halfPushZ = pushDistZ * 0.5f;
		aCenter.z += halfPushZ;
		bCenter.z -= halfPushZ;
		if (isZPush != nullptr) *isZPush = true;
	}

	return true;
}

//-----------------------------------------------------------------------------------------------
bool BounceOffDisc2DVsInfiniteBound(Vec2& mobileDiscCenter, float discRadius, Vec2& discVelocity,
	Vec2 const& pointOnBound,
	Vec2 const& outNormal, float elasticity, float friction)
{
	Vec2 boundToCenter = mobileDiscCenter - pointOnBound;
	float altitude = DotProduct2D(boundToCenter, outNormal);

	if (altitude >= discRadius) {
		return false;
	}

	float penetration = discRadius - altitude;
	mobileDiscCenter += outNormal * penetration;

	float velAlongNormal = DotProduct2D(discVelocity, outNormal);

	if (velAlongNormal > 0.0f) {
		return true;
	}

	Vec2 normalVelocity = outNormal * velAlongNormal;
	Vec2 tangentVelocity = discVelocity - normalVelocity;

	discVelocity = (normalVelocity * -elasticity) + (tangentVelocity * (1.0f - friction));

	return true;
}

//-----------------------------------------------------------------------------------------------
bool BounceOffDisc2DVsFixedDisc2D(Vec2& mobileDiscCenter, float discRadius, Vec2& discVelocity, Vec2 const& fixedDiscCenter, float fixedDiscRadius, float elasticity, float friction) {
	Vec2 toMobile = mobileDiscCenter - fixedDiscCenter;
	float distanceSq = toMobile.GetLengthSquared();
	float radiusSum = discRadius + fixedDiscRadius;
	if (distanceSq > radiusSum * radiusSum) {
		return false;
	}
	float distance = sqrtf(distanceSq);
	Vec2 normal = (distance > 0.0001f) ? (toMobile / distance) : Vec2(0.f, 1.f);
	float penetration = radiusSum - distance;
	mobileDiscCenter += normal * penetration;
	float velocityAlongNormalMagnitude = DotProduct2D(discVelocity, normal);
	if (velocityAlongNormalMagnitude < 0.0f) {
		Vec2 tangent(-normal.y, normal.x);
		float velocityAlongTangentMagnitude = DotProduct2D(discVelocity, tangent);
		Vec2 newVelocityNormal = normal * (-velocityAlongNormalMagnitude * elasticity);
		Vec2 newVelocityTangent = tangent * (velocityAlongTangentMagnitude * (1.0f - friction));
		discVelocity = newVelocityNormal + newVelocityTangent;
	}
	return true;
}

//-----------------------------------------------------------------------------------------------
bool BounceOffDiscs2D(Vec2& aCenter, float aRadius, Vec2& aVelocity, Vec2& bCenter, float bRadius, Vec2& bVelocity, float elasticity, float friction)
{
	Vec2 aToB = bCenter - aCenter;
	float distSq = aToB.GetLengthSquared();
	float radiusSum = aRadius + bRadius;

	if (distSq >= radiusSum * radiusSum || distSq < 1e-8f) {
		return false;
	}

	float dist = sqrtf(distSq);
	float invDist = 1.0f / dist;
	Vec2 normal = aToB * invDist;

	float pushOut = (radiusSum - dist) * 0.5f;
	aCenter -= normal * pushOut;
	bCenter += normal * pushOut;

	Vec2 relVel = bVelocity - aVelocity;
	float velAlongNormal = DotProduct2D(relVel, normal);

	if (velAlongNormal > 0.f) {
		return true;
	}

	float jn = -(1.0f + elasticity) * velAlongNormal * 0.5f;
	Vec2 normalImpulse = normal * jn;

	aVelocity -= normalImpulse;
	bVelocity += normalImpulse;

	Vec2 tangent(-normal.y, normal.x);
	float velAlongTangent = DotProduct2D(relVel, tangent);

	float jt = -velAlongTangent * friction * 0.5f;

	float maxFriction = friction * std::abs(jn);

	jt = GetClamped(jt, -maxFriction, maxFriction);

	Vec2 tangentImpulse = tangent * jt;
	aVelocity -= tangentImpulse;
	bVelocity += tangentImpulse;

	return true;
}

//-----------------------------------------------------------------------------------------------
bool BounceOffDisc2DVsFixedOBB2D(Vec2& mobileDiscCenter, float discRadius, Vec2& discVelocity, OBB2 const& fixedOBB, float elasticity, float friction) {
	Vec2 dispToCenter = mobileDiscCenter - fixedOBB.m_center;

	float obbRadiusSq = fixedOBB.m_halfDimensions.GetLengthSquared();
	float obbRadius = sqrtf(obbRadiusSq);
	float radiusSum = discRadius + obbRadius;

	if (dispToCenter.GetLengthSquared() >= radiusSum * radiusSum) {
		return false;
	}

	Vec2 iBasis = fixedOBB.m_iBasisNormal;
	Vec2 jBasis(-iBasis.y, iBasis.x);

	float localX = DotProduct2D(dispToCenter, iBasis);
	float localY = DotProduct2D(dispToCenter, jBasis);

	float halfX = fixedOBB.m_halfDimensions.x;
	float halfY = fixedOBB.m_halfDimensions.y;

	float clampedX = localX;
	float clampedY = localY;

	if (clampedX > halfX) clampedX = halfX;
	else if (clampedX < -halfX) clampedX = -halfX;

	if (clampedY > halfY) clampedY = halfY;
	else if (clampedY < -halfY) clampedY = -halfY;

	float localDispX = localX - clampedX;
	float localDispY = localY - clampedY;
	float distToNearestSq = localDispX * localDispX + localDispY * localDispY;

	if (distToNearestSq >= discRadius * discRadius) {
		return false;
	}

	float localNormalX = 0.0f;
	float localNormalY = 0.0f;
	float penetration = 0.0f;

	if (distToNearestSq > 1e-5f) {
		float distToNearest = sqrtf(distToNearestSq);
		float invDist = 1.0f / distToNearest;
		localNormalX = localDispX * invDist;
		localNormalY = localDispY * invDist;
		penetration = discRadius - distToNearest;
	}
	else {
		float distToRight = halfX - localX;
		float distToLeft = localX - (-halfX);
		float distToTop = halfY - localY;
		float distToBottom = localY - (-halfY);

		float minDist = distToRight;
		localNormalX = 1.0f; localNormalY = 0.0f;

		if (distToLeft < minDist) { minDist = distToLeft;   localNormalX = -1.0f; localNormalY = 0.0f; }
		if (distToTop < minDist) { minDist = distToTop;    localNormalX = 0.0f;  localNormalY = 1.0f; }
		if (distToBottom < minDist) { minDist = distToBottom; localNormalX = 0.0f;  localNormalY = -1.0f; }

		penetration = discRadius + minDist;
	}

	Vec2 worldNormal = (iBasis * localNormalX) + (jBasis * localNormalY);

	mobileDiscCenter += worldNormal * penetration;

	float vDotN = DotProduct2D(discVelocity, worldNormal);
	if (vDotN < 0.0f) {
		Vec2 vNormal = worldNormal * vDotN;
		Vec2 vTangent = discVelocity - vNormal;

		discVelocity = (vNormal * -elasticity) + (vTangent * (1.0f - friction));
	}

	return true;
}

//-----------------------------------------------------------------------------------------------
bool BounceOffDisc2DVsFixedCapsule2D(Vec2& mobileDiscCenter, float discRadius, Vec2& discVelocity, Capsule2 const& fixedCapsule, float elasticity, float friction)
{
	Vec2 startToEnd = fixedCapsule.m_end - fixedCapsule.m_start;
	Vec2 startToDisc = mobileDiscCenter - fixedCapsule.m_start;

	float lengthSq = startToEnd.GetLengthSquared();
	float t = 0.0f;

	if (lengthSq > 0.0f) {
		t = DotProduct2D(startToDisc, startToEnd) / lengthSq;
		t = GetClamped(t, 0.0f, 1.0f);
	}

	Vec2 nearestPoint = fixedCapsule.m_start + startToEnd * t;

	return BounceOffDisc2DVsFixedDisc2D(
		mobileDiscCenter,
		discRadius,
		discVelocity,
		nearestPoint,
		fixedCapsule.m_radius,
		elasticity,
		friction
	);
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

//-----------------------------------------------------------------------------------------------
Vec3 TransformVectorToLocalSpace3D(Vec3 const& vectorToSplit, Vec3 const& iBasis, Vec3 const& jBasis, Vec3 const& kBasis) {
	return Vec3(
		DotProduct3D(vectorToSplit, iBasis),
		DotProduct3D(vectorToSplit, jBasis),
		DotProduct3D(vectorToSplit, kBasis)
	);
}

//-----------------------------------------------------------------------------------------------
Vec3 TransformVectorToWorldSpace3D(Vec3 const& vectorToSplit, Vec3 const& iBasis, Vec3 const& jBasis, Vec3 const& kBasis) {
	return (iBasis * vectorToSplit.x) + (jBasis * vectorToSplit.y) + (kBasis * vectorToSplit.z);
}

//-----------------------------------------------------------------------------------------------
Mat44 GetBillboardTransform(BillboardType billboardType, Mat44 const& targetTransform, Vec3 const& billboardPosition, Vec2 const& billboardScale) {
	Mat44 billboardTransform;
	billboardTransform.SetTranslation3D(billboardPosition);

	Vec3 i, j, k;
	Vec3 worldUp(0.f, 0.f, 1.f); 

	if (billboardType == BillboardType::WORLD_UP_FACING) {
		Vec3 targetPos = targetTransform.GetTranslation3D();
		i = targetPos - billboardPosition;
		i.z = 0.f;
		i = i.GetNormalized();

		k = worldUp;
		j = CrossProduct3D(k, i);
	}
	else if (billboardType == BillboardType::FULL_FACING) {
		Vec3 targetPos = targetTransform.GetTranslation3D();
		i = targetPos - billboardPosition;
		i = i.GetNormalized();

		if (abs(i.z) > 0.999f) {
			j = targetTransform.GetJBasis3D();
			k = CrossProduct3D(i, j);
		}
		else {
			j = CrossProduct3D(worldUp, i);
			j = j.GetNormalized();
			k = CrossProduct3D(i, j);
		}
	}
	else if (billboardType == BillboardType::WORLD_UP_OPPOSING) {
		Vec3 targetForward = targetTransform.GetIBasis3D();
		i = targetForward * -1.f;
		i.z = 0.f;
		i = i.GetNormalized();

		k = worldUp;
		j = CrossProduct3D(k, i);
	}
	else if (billboardType == BillboardType::FULL_OPPOSING) {
		i = targetTransform.GetIBasis3D() * -1.f;
		j = targetTransform.GetJBasis3D() * -1.f;
		k = targetTransform.GetKBasis3D();
	}
	billboardTransform.SetIJK3D(i, j, k);

	billboardTransform.AppendScaleNonUniform3D(Vec3(1.f, billboardScale.x, billboardScale.y));

	return billboardTransform;
}

//-----------------------------------------------------------------------------------------------
RaycastResult3D RaycastVsAABB3D(Vec3 startPos, Vec3 fwdNormal, float maxDist, AABB3 const& aabb) {
	RaycastResult3D result;
	result.m_rayStartPos = startPos;
	result.m_rayFwdNormal = fwdNormal;
	result.m_rayMaxLength = maxDist;

	float invDirX = 1.0f / fwdNormal.x;
	float invDirY = 1.0f / fwdNormal.y;
	float invDirZ = 1.0f / fwdNormal.z;

	float tx1 = (aabb.m_mins.x - startPos.x) * invDirX;
	float tx2 = (aabb.m_maxs.x - startPos.x) * invDirX;
	float tMin = (tx1 < tx2) ? tx1 : tx2;
	float tMax = (tx1 < tx2) ? tx2 : tx1;

	float ty1 = (aabb.m_mins.y - startPos.y) * invDirY;
	float ty2 = (aabb.m_maxs.y - startPos.y) * invDirY;
	float tyMin = (ty1 < ty2) ? ty1 : ty2;
	float tyMax = (ty1 < ty2) ? ty2 : ty1;

	tMin = (tMin > tyMin) ? tMin : tyMin;
	tMax = (tMax < tyMax) ? tMax : tyMax;

	if (tMin > tMax) return result;

	float tz1 = (aabb.m_mins.z - startPos.z) * invDirZ;
	float tz2 = (aabb.m_maxs.z - startPos.z) * invDirZ;
	float tzMin = (tz1 < tz2) ? tz1 : tz2;
	float tzMax = (tz1 < tz2) ? tz2 : tz1;

	tMin = (tMin > tzMin) ? tMin : tzMin;
	tMax = (tMax < tzMax) ? tMax : tzMax;

	if (tMin > tMax || tMax < 0.f || tMin > maxDist) {
		return result;
	}

	if (tMin < 0.f) {
		result.m_didImpact = true;
		result.m_impactDist = 0.f;
		result.m_impactPos = startPos;
		result.m_impactNormal = -fwdNormal;
		return result;
	}

	result.m_didImpact = true;
	result.m_impactDist = tMin;
	result.m_impactPos = startPos + (fwdNormal * tMin);

	if (tMin == tx1)      result.m_impactNormal = Vec3(-1.f, 0.f, 0.f);
	else if (tMin == tx2) result.m_impactNormal = Vec3(1.f, 0.f, 0.f);
	else if (tMin == ty1) result.m_impactNormal = Vec3(0.f, -1.f, 0.f);
	else if (tMin == ty2) result.m_impactNormal = Vec3(0.f, 1.f, 0.f);
	else if (tMin == tz1) result.m_impactNormal = Vec3(0.f, 0.f, -1.f);
	else                  result.m_impactNormal = Vec3(0.f, 0.f, 1.f);

	return result;
}

//-----------------------------------------------------------------------------------------------
RaycastResult3D RaycastVsSphere3D(Vec3 startPos, Vec3 fwdNormal, float maxDist, Vec3 sphereCenter, float sphereRadius) {
	RaycastResult3D result;
	result.m_rayStartPos = startPos;
	result.m_rayFwdNormal = fwdNormal;
	result.m_rayMaxLength = maxDist;

	Vec3 L = sphereCenter - startPos;

	float tca = DotProduct3D(L, fwdNormal);

	float radius2 = sphereRadius * sphereRadius;
	float L2 = DotProduct3D(L, L);

	if (tca < 0.0f && L2 > radius2) {
		return result;
	}

	float d2 = L2 - tca * tca;

	if (d2 > radius2) {
		return result;
	}

	float thc = sqrtf(radius2 - d2);

	float t0 = tca - thc;
	float t1 = tca + thc;

	float t = (t0 < 0.0f) ? t1 : t0;

	if (t < 0.0f || t > maxDist) {
		return result;
	}

	result.m_didImpact = true;
	result.m_impactDist = t;
	result.m_impactPos = startPos + (fwdNormal * t);

	result.m_impactNormal = (result.m_impactPos - sphereCenter) * (1.0f / sphereRadius);

	return result;
}

//-----------------------------------------------------------------------------------------------
RaycastResult3D RaycastVsCylinderZ3D(Vec3 startPos, Vec3 fwdNormal, float maxDist,
	Vec2 cylinderCenterXY, float cylinderRadius, FloatRange cylinderMinMaxZ)
{
	RaycastResult3D result;
	result.m_rayStartPos = startPos;
	result.m_rayFwdNormal = fwdNormal;
	result.m_rayMaxLength = maxDist;

	float invDirZ = 1.0f / fwdNormal.z;
	float tz1 = (cylinderMinMaxZ.m_min - startPos.z) * invDirZ;
	float tz2 = (cylinderMinMaxZ.m_max - startPos.z) * invDirZ;
	float tCapEnter = (tz1 < tz2) ? tz1 : tz2;
	float tCapExit = (tz1 < tz2) ? tz2 : tz1;

	if (tCapEnter > maxDist || tCapExit < 0.f) return result;

	Vec2 startXY = Vec2(startPos.x, startPos.y);
	Vec2 fwdXY = Vec2(fwdNormal.x, fwdNormal.y);
	Vec2 centerXY = cylinderCenterXY;
	Vec2 toCenter = centerXY - startXY;

	float fwdScale = fwdXY.GetLength();
	if (fwdScale < 0.000001f) {
		float distSq = (startXY - centerXY).GetLengthSquared();
		if (distSq > cylinderRadius * cylinderRadius) return result;\
		float tMin = (tCapEnter < 0.f) ? 0.f : tCapEnter;
		float tMax = (tCapExit < maxDist) ? tCapExit : maxDist;
		if (tMin > tMax) return result;

		result.m_didImpact = true;
		result.m_impactDist = tMin;
		result.m_impactPos = startPos + fwdNormal * tMin;
		result.m_impactNormal = (tMin == 0.f) ? -fwdNormal : Vec3(0.f, 0.f, (fwdNormal.z > 0.f ? -1.f : 1.f));
		return result;
	}

	Vec2 fwdXYNormal = fwdXY / fwdScale;
	Vec2 leftXYNormal = fwdXYNormal.GetRotatedBy90Degrees();

	float normalProject = DotProduct2D(toCenter, leftXYNormal);
	if (fabsf(normalProject) >= cylinderRadius) return result;

	float fwdProject = DotProduct2D(toCenter, fwdXYNormal);
	float crossDis = sqrtf(cylinderRadius * cylinderRadius - normalProject * normalProject);

	float tSideEnter = (fwdProject - crossDis) / fwdScale;
	float tSideExit = (fwdProject + crossDis) / fwdScale;

	float tMin = (tSideEnter > tCapEnter) ? tSideEnter : tCapEnter;
	float tMax = (tSideExit < tCapExit) ? tSideExit : tCapExit;

	if (tMin > tMax || tMax < 0.f || tMin > maxDist) return result;

	result.m_didImpact = true;
	if (tMin <= 0.f) {
		result.m_impactDist = 0.f;
		result.m_impactPos = startPos;
		result.m_impactNormal = -fwdNormal;
	}
	else {
		result.m_impactDist = tMin;
		result.m_impactPos = startPos + fwdNormal * tMin;

		if (tMin == tCapEnter) {
			result.m_impactNormal = Vec3(0.f, 0.f, (fwdNormal.z > 0.f) ? -1.f : 1.f);
		}
		else {
			float invR = 1.0f / cylinderRadius;
			result.m_impactNormal = Vec3((result.m_impactPos.x - centerXY.x) * invR,
				(result.m_impactPos.y - centerXY.y) * invR,
				0.f);
		}
	}

	return result;
}

//-----------------------------------------------------------------------------------------------
RaycastResult3D RaycastVsOBB3D(Vec3 startPos, Vec3 fwdNormal, float maxDist, OBB3 const& orientedBox) {
	RaycastResult3D result;
	result.m_rayStartPos = startPos;
	result.m_rayFwdNormal = fwdNormal;
	result.m_rayMaxLength = maxDist;

	Vec3 offset = startPos - orientedBox.m_center;

	float localStartX = DotProduct3D(offset, orientedBox.m_iBasisNormal);
	float localStartY = DotProduct3D(offset, orientedBox.m_jBasisNormal);
	float localStartZ = DotProduct3D(offset, orientedBox.m_kBasisNormal);

	float localDirX = DotProduct3D(fwdNormal, orientedBox.m_iBasisNormal);
	float localDirY = DotProduct3D(fwdNormal, orientedBox.m_jBasisNormal);
	float localDirZ = DotProduct3D(fwdNormal, orientedBox.m_kBasisNormal);

	float invDirX = 1.0f / localDirX;
	float invDirY = 1.0f / localDirY;
	float invDirZ = 1.0f / localDirZ;

	float hx = orientedBox.m_halfDimensions.x;
	float tx1 = (-hx - localStartX) * invDirX;
	float tx2 = (hx - localStartX) * invDirX;
	float tMin = tx1 < tx2 ? tx1 : tx2;
	float tMax = tx1 < tx2 ? tx2 : tx1;

	float hy = orientedBox.m_halfDimensions.y;
	float ty1 = (-hy - localStartY) * invDirY;
	float ty2 = (hy - localStartY) * invDirY;
	float tyMin = ty1 < ty2 ? ty1 : ty2;
	float tyMax = ty1 < ty2 ? ty2 : ty1;

	tMin = tMin > tyMin ? tMin : tyMin;
	tMax = tMax < tyMax ? tMax : tyMax;

	if (tMin > tMax) {
		return result;
	}

	float hz = orientedBox.m_halfDimensions.z;
	float tz1 = (-hz - localStartZ) * invDirZ;
	float tz2 = (hz - localStartZ) * invDirZ;
	float tzMin = tz1 < tz2 ? tz1 : tz2;
	float tzMax = tz1 < tz2 ? tz2 : tz1;

	tMin = tMin > tzMin ? tMin : tzMin;
	tMax = tMax < tzMax ? tMax : tzMax;

	if (tMin > tMax || tMax < 0.f || tMin > maxDist) {
		return result;
	}

	if (tMin < 0.f) {
		result.m_didImpact = true;
		result.m_impactDist = 0.f;
		result.m_impactPos = startPos;
		result.m_impactNormal = -fwdNormal;
		return result;
	}

	result.m_didImpact = true;
	result.m_impactDist = tMin;
	result.m_impactPos = startPos + (fwdNormal * tMin);

	if (tMin == tx1)      result.m_impactNormal = -orientedBox.m_iBasisNormal;
	else if (tMin == tx2) result.m_impactNormal = orientedBox.m_iBasisNormal;
	else if (tMin == ty1) result.m_impactNormal = -orientedBox.m_jBasisNormal;
	else if (tMin == ty2) result.m_impactNormal = orientedBox.m_jBasisNormal;
	else if (tMin == tz1) result.m_impactNormal = -orientedBox.m_kBasisNormal;
	else                  result.m_impactNormal = orientedBox.m_kBasisNormal;

	return result;
}

//-----------------------------------------------------------------------------------------------
RaycastResult3D RaycastVsPlane3D(Vec3 startPos, Vec3 fwdNormal, float maxDist, Plane3 const& plane) {
	RaycastResult3D result;
	result.m_rayStartPos = startPos;
	result.m_rayFwdNormal = fwdNormal;
	result.m_rayMaxLength = maxDist;

	float fwdDotNormal = DotProduct3D(fwdNormal, plane.m_normal);

	if (fwdDotNormal > -1e-6f && fwdDotNormal < 1e-6f) {
		return result;
	}

	float startDist = plane.GetDistanceToPoint(startPos);

	float t = -startDist / fwdDotNormal;

	if (t < 0.f || t > maxDist) {
		return result;
	}

	result.m_didImpact = true;
	result.m_impactDist = t;
	result.m_impactPos = startPos + (fwdNormal * t);

	if (fwdDotNormal < 0.f) {
		result.m_impactNormal = plane.m_normal;
	}
	else {
		result.m_impactNormal = plane.m_normal * -1.f;
	}

	return result;
}

//-----------------------------------------------------------------------------------------------
float ComputeCubicBezier1D(float A, float B, float C, float D, float t) {
	float oneMinusT = 1.f - t;
	return (oneMinusT * oneMinusT * oneMinusT * A) +
		(3.f * oneMinusT * oneMinusT * t * B) +
		(3.f * oneMinusT * t * t * C) +
		(t * t * t * D);
}

//-----------------------------------------------------------------------------------------------
float ComputeQuinticBezier1D(float A, float B, float C, float D, float E, float F, float t) {
	float oneMinusT = 1.f - t;
	return (oneMinusT * oneMinusT * oneMinusT * oneMinusT * oneMinusT * A) +
		(5.f * oneMinusT * oneMinusT * oneMinusT * oneMinusT * t * B) +
		(10.f * oneMinusT * oneMinusT * oneMinusT * t * t * C) +
		(10.f * oneMinusT * oneMinusT * t * t * t * D) +
		(5.f * oneMinusT * t * t * t * t * E) +
		(t * t * t * t * t * F);
}

//-----------------------------------------------------------------------------------------------
float SmoothStart2(float t) {
	return t * t;
}

//-----------------------------------------------------------------------------------------------
float SmoothStart3(float t) {
	return t * t * t;
}

//-----------------------------------------------------------------------------------------------
float SmoothStart4(float t) {
	return t * t * t * t;
}

//-----------------------------------------------------------------------------------------------
float SmoothStart5(float t) {
	return t * t * t * t * t;
}

//-----------------------------------------------------------------------------------------------
float SmoothStart6(float t) {
	return t * t * t * t * t * t;
}

//-----------------------------------------------------------------------------------------------
float SmoothStop2(float t) {
	float oneMinusT = 1.f - t;
	return 1.f - (oneMinusT * oneMinusT);
}

//-----------------------------------------------------------------------------------------------
float SmoothStop3(float t) {
	float oneMinusT = 1.f - t;
	return 1.f - (oneMinusT * oneMinusT * oneMinusT);
}

//-----------------------------------------------------------------------------------------------
float SmoothStop4(float t) {
	float oneMinusT = 1.f - t;
	return 1.f - (oneMinusT * oneMinusT * oneMinusT * oneMinusT);
}

//-----------------------------------------------------------------------------------------------
float SmoothStop5(float t) {
	float oneMinusT = 1.f - t;
	return 1.f - (oneMinusT * oneMinusT * oneMinusT * oneMinusT * oneMinusT);
}

//-----------------------------------------------------------------------------------------------
float SmoothStop6(float t) {
	float oneMinusT = 1.f - t;
	return 1.f - (oneMinusT * oneMinusT * oneMinusT * oneMinusT * oneMinusT * oneMinusT);
}

//-----------------------------------------------------------------------------------------------
float SmoothStep3(float t) {
	if (t < 0.5f) {
		return 4.f * t * t * t;
	}
	else {
		float oneMinusT = 1.f - t;
		return 1.f - (4.f * oneMinusT * oneMinusT * oneMinusT);
	}
}

//-----------------------------------------------------------------------------------------------
float SmoothStep5(float t) {
	if (t < 0.5f) {
		return 16.f * t * t * t * t * t;
	}
	else {
		float oneMinusT = 1.f - t;
		return 1.f - (16.f * oneMinusT * oneMinusT * oneMinusT * oneMinusT * oneMinusT);
	}
}

//-----------------------------------------------------------------------------------------------
float Hesitate3(float t) {
	if (t < 0.5f) {
		float oneMinusT = 0.5f - t;
		return 0.5f - (4.f * oneMinusT * oneMinusT * oneMinusT);
	}
	else {
		t = t - 0.5f;
		return 0.5f + 4.f * t * t * t;
	}
}

//-----------------------------------------------------------------------------------------------
float Hesitate5(float t) {
	if (t < 0.5f) {
		float oneMinusT = 0.5f - t;
		return 0.5f - (16.f * oneMinusT * oneMinusT * oneMinusT * oneMinusT * oneMinusT);
	}
	else {
		t = t - 0.5f;
		return 0.5f + 16.f * t * t * t * t * t;
	}
}

//-----------------------------------------------------------------------------------------------
float CustomFunkyEasing(float t) {
	float p = 0.2f;
	float s = p / 4.f;
	t = t * 2.f;
	return 0.5f * (powf(2.f, -10.f * t) * sinf((t - s) * (2.f * (float)M_PI) / p) + 1.f);
}