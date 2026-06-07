#pragma once
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/FloatRange.hpp"

//-----------------------------------------------------------------------------------------------
struct Vec2;
struct Vec3;
struct Vec4;
struct Vertex;
struct AABB2;
struct AABB3;
struct OBB2;
struct OBB3;
struct Plane3;
struct Capsule2;
struct Triangle2;
struct LineSegment2;
struct Rgba8;
struct Mat44;

//-----------------------------------------------------------------------------------------------
struct RaycastResult2D
{
	bool	m_didImpact = false;
	float	m_impactDist = -1;
	Vec2	m_impactPos;
	IntVec2 m_impactIntPos;
	Vec2	m_impactNormal;

	Vec2	m_rayStartPos;
	Vec2	m_rayFwdNormal;
	float	m_rayMaxLength = 1.f;
};

struct RaycastResult3D
{
	bool	m_didImpact = false;
	float	m_impactDist = -1;
	Vec3	m_impactPos;
	Vec3	m_impactNormal;

	Vec3	m_rayStartPos;
	Vec3	m_rayFwdNormal;
	float	m_rayMaxLength = 1.f;
};

enum class BillboardType {
	NONE=-1,
	WORLD_UP_FACING,
	WORLD_UP_OPPOSING,
	FULL_FACING,
	FULL_OPPOSING,
	COUNT
};

//-----------------------------------------------------------------------------------------------
double GetClamped(double value, double minValue, double maxValue);
float GetClamped(float value, float minValue, float maxValue);
int GetClamped(int value, int minValue, int maxValue);
Vec3 GetClamped(Vec3 const& value, float minValue, float maxValue);
float GetClampedZeroToOne(float value);
float Interpolate(float start, float end, float fractionTowardEnd);
Rgba8 Interpolate(Rgba8 start, Rgba8 end, float fractionTowardEnd);
Vertex Interpolate(Vertex start, Vertex end, float fractionTowardEnd);
Vec2 Interpolate(Vec2 start, Vec2 end, float fractionTowardEnd);
Vec3 Interpolate(Vec3 start, Vec3 end, float fractionTowardEnd);
float GetFractionWithinRange(float value, float rangeStart, float rangeEnd);
float RangeMap(float inValue, float inStart, float inEnd, float outStart, float outEnd);
float RangeMapClamped(float inValue, float inStart, float inEnd, float outStart, float outEnd);
int RoundDownToInt(float value);
float NormalizeByte(unsigned char byteValue);
unsigned char DenormalizeByte(float zeroToOne);

//-----------------------------------------------------------------------------------------------
float ConvertDegreesToRadians(float degrees);
float ConvertRadiansToDegrees(float radians);
float CosDegrees(float degrees);
float SinDegrees(float degrees);
float Atan2Degrees(float y, float x);
float AsinDegrees(float value);
float GetShortestAngularDispDegrees(float startDegrees, float endDegrees);
float GetTurnedTowardDegrees(float currentDegrees, float goalDegrees, float maxDeltaDegrees = -1.f);
float GetDegreeModulo(float angle);
float GetAngleDegreesBetweenVectors2D(Vec2 const& a, Vec2 const& b);
float GetAngleDegreesBetweenVectors3D(Vec3 const& a, Vec3 const& b);

//-----------------------------------------------------------------------------------------------
float DotProduct2D(Vec2 const& a, Vec2 const& b);
float DotProduct3D(Vec3 const& a, Vec3 const& b);
float DotProduct4D(Vec4 const& a, Vec4 const& b);
float CrossProduct2D(Vec2 const& a, Vec2 const& b);
Vec3 CrossProduct3D(Vec3 const& a, Vec3 const& b);
float GetDistance2D(Vec2 const& positionA, Vec2 const& positionB);
float GetDistanceSquared2D(Vec2 const& positionA, Vec2 const& positionB);
float GetDistance3D(Vec3 const& positionA, Vec3 const& positionB);
float GetDistanceSquared3D(Vec3 const& positionA, Vec3 const& positionB);
float GetDistanceXY3D(Vec3 const& positionA, Vec3 const& positionB);
float GetDistanceXYSquared3D(Vec3 const& positionA, Vec3 const& positionB);
int GetTaxicabDistance2D(IntVec2 const& pointA, IntVec2 const& pointB);
float GetProjectedLength2D(Vec2 const& vectorToProject, Vec2 const& vectorToProjectOnto);
Vec2 GetProjectedVector2D(Vec2 const& vectorToProject, Vec2 const& vectorToProjectOnto);

//-----------------------------------------------------------------------------------------------
bool DoDiscsOverlap(Vec2 const& centerA, float radiusA, Vec2 const& centerB, float radiusB);
bool DoSpheresOverlap(Vec3 const& centerA, float radiusA, Vec3 const& centerB, float radiusB);
bool DoAABBsOverlap3D(AABB3 const& aabbA, AABB3 const& aabbB);
bool DoSpheresOverlap3D(Vec3 const& centerA, float radiusA, Vec3 const& centerB, float radiusB);
bool DoZCylinderOverlap3D(Vec2 const& cylinder1CenterXY, float cylinder1Radius, FloatRange cylinder1MinMaxZ,
	                      Vec2 const& cylinder2CenterXY, float cylinder2Radius, FloatRange cylinder2MinMaxZ);
bool DoSphereAndAABBOverlap3D(Vec3 const& sphereCenter, float sphereRadius, AABB3 const& aabb);
bool DoZCylinderAndAABBOverlap3D(Vec2 const& cylinderCenterXY, float cylinderRadius, FloatRange cylinderMinMaxZ, AABB3 const& aabb);
bool DoZCylinderAndSphereOverlap3D(Vec2 const& cylinderCenterXY, float cylinderRadius, FloatRange cylinderMinMaxZ, Vec3 const& sphereCenter, float sphereRadius);
bool DoSphereAndOBBOverlap3D(Vec3 const& sphereCenter, float sphereRadius, OBB3 const& orientedBox);
bool DoSphereAndPlaneOverlap3D(Vec3 const& sphereCenter, float sphereRadius, Plane3 const& plane);
bool DoAABBAndPlaneOverlap3D(AABB3 const& aabb, Plane3 const& plane);
bool DoOBBAndPlaneOverlap3D(OBB3 const& orientedBox, Plane3 const& plane);

bool IsPointInsideDisc2D(Vec2 const& point, Vec2 const& disCenter, float discRadius);
bool IsPointInsideAABB2D(Vec2 const& point, AABB2 const& alignedBox);
bool IsPointInsideOBB2D(Vec2 const& point, OBB2 const& orientedBox);
bool IsPointInsideCapsule2D(Vec2 const& point, Capsule2 const& capsule);
bool IsPointInsideTriangle2D(Vec2 const& point, Triangle2 const& triangle);
bool IsPointInsideOrientedSector2D(Vec2 const& point, Vec2 const& sectorTip, float sectorFwdDegrees, float sectionApertureDegrees, float sectionRadius);
bool IsPointInsideDirectedSector2D(Vec2 const& point, Vec2 const& sectorTip, Vec2 const& sectorFwdNormal, float sectorApertureDegrees, float sectorRadius);
bool IsPointInsideAABB3D(Vec3 const& point, AABB3 const& alignedBox);
bool IsPointInsideSphere3D(Vec3 const& point, Vec3 const& sphereCenter, float sphereRadius);
bool IsPointInsideCylinderZ3D(Vec3 const& point, Vec2 const& cylinderCenterXY, float cylinderRadius, FloatRange cylinderMinMaxZ);
bool IsPointInsideOBB3D(Vec3 const& point, OBB3 const& orientedBox);
bool IsPointInFrontOfPlane3D(Vec3 const& point, Plane3 const& plane);

Vec2 GetNearestPointOnDisc2D(Vec2 const& referencePos, Vec2 const& discCenter, float discRadius);
Vec2 GetNearestPointOnAABB2D(Vec2 const& referencePos, AABB2 const& alignedBox);
Vec2 GetNearestPointOnOBB2D(Vec2 const& referencePos, OBB2 const& orientedBox);
Vec2 GetNearestPointOnInfiniteLine2D(Vec2 const& referencePos, Vec2 const& pointOnLine, Vec2 const& anotherPointOnLine);
Vec2 GetNearestPointOnLineSegment2D(Vec2 const& referencePos, LineSegment2 const& lineSegment);
Vec2 GetNearestPointOnCapsule2D(Vec2 const& rederencePos, Capsule2 const& capsule);
Vec2 GetNearestPointOnTriangle2D(Vec2 const& referencePos, Triangle2 const& triangle);
Vec3 GetNearestPointOnAABB3D(Vec3 const& referencePos, AABB3 const& alignedBox);
Vec3 GetNearestPointOnSphere3D(Vec3 const& referencePos, Vec3 const& sphereCenter, float sphereRadius);
Vec3 GetNearestPointOnCylinderZ3D(Vec3 const& referencePos, Vec2 const& cylinderCenterXY, float cylinderRadius, FloatRange cylinderMinMaxZ);
Vec3 GetNearestPointOnOBB3D(Vec3 const& referencePos, OBB3 const& orientedBox);
Vec3 GetNearestPointOnPlane3D(Vec3 const& referencePos, Plane3 const& plane);

bool PushDiscOutOfFixedPoint2D(Vec2& mobileDiscCenter, float discCenter, Vec2 const& fixedPoint);
bool PushDiscOutOfFixedDisc2D(Vec2& mobileDiscCenter, float discRadius, Vec2 const& fixedDiscCenter, float fixedDiscRadius);
bool PushDiscsOutOfEachOther2D(Vec2& aCenter, float aRadius, Vec2& bCenter, float bRadius);
bool PushDiscOutOfFixedAABB2D(Vec2& mobileDiscCenter, float discRadius, AABB2 const& fixedBox);
bool PushZCylinderOutOfFixedZCylinder3D(Vec3& mobileCylinderCenter, float mobileCylinderRadius, FloatRange mobileCylinderMinMaxZ,
	                                    Vec3 const& fixedCylinderCenter, float fixedCylinderRadius, FloatRange fixedCylinderMinMaxZ, bool* isZPush = nullptr);
bool PushZCylinderOutOfFixedAABB3D(Vec3& mobileCylinderCenter, float mobileCylinderRadius, FloatRange mobileCylinderMinMaxZ, AABB3 const& fixedBox, bool* isZPush = nullptr);
bool PushZCylindersOutOfEachOther3D(Vec3& aCenter, float aRadius, FloatRange aMinMaxZ, Vec3& bCenter, float bRadius, FloatRange bMinMaxZ, bool* isZPush=nullptr);

bool BounceOffDisc2DVsInfiniteBound(Vec2& mobileDiscCenter, float discRadius, Vec2& discVelocity, Vec2 const& pointOnBound, Vec2 const& outNormal, float elasticity, float friction);
bool BounceOffDisc2DVsFixedDisc2D(Vec2& mobileDiscCenter, float discRadius, Vec2& discVelocity, Vec2 const& fixedDiscCenter, float fixedDiscRadius, float elasticity, float friction);
bool BounceOffDiscs2D(Vec2& aCenter, float aRadius, Vec2& aVelocity, Vec2& bCenter, float bRadius, Vec2& bVelocity, float elasticity, float friction);
bool BounceOffDisc2DVsFixedOBB2D(Vec2& mobileDiscCenter, float discRadius, Vec2& discVelocity, OBB2 const& fixedBox, float elasticity, float friction);
bool BounceOffDisc2DVsFixedCapsule2D(Vec2& mobileDiscCenter, float discRadius, Vec2& discVelocity, Capsule2 const& fixedCapsule, float elasticity, float friction);

//-----------------------------------------------------------------------------------------------
RaycastResult2D RaycastVsDisc2D(Vec2 startPos, Vec2 fwdNormal, float maxDist, Vec2 discCenter, float discRadius);
RaycastResult2D RaycastVsLineSegment2D(Vec2 startPos, Vec2 fwdNormal, float maxDist, LineSegment2 const& lineSegment);
RaycastResult2D RaycastVsAABB2D(Vec2 startPos, Vec2 fwdNormal, float maxDist, AABB2 const& aabb);
RaycastResult3D RaycastVsAABB3D(Vec3 startPos, Vec3 fwdNormal, float maxDist, AABB3 const& aabb);
RaycastResult3D RaycastVsSphere3D(Vec3 startPos, Vec3 fwdNormal, float maxDist, Vec3 sphereCenter, float sphereRadius);
RaycastResult3D RaycastVsCylinderZ3D(Vec3 startPos, Vec3 fwdNormal, float maxDist, Vec2 cylinderCenterXY, float cylinderRadius, FloatRange cylinderMinMaxZ);
RaycastResult3D RaycastVsOBB3D(Vec3 startPos, Vec3 fwdNormal, float maxDist, OBB3 const& orientedBox);
RaycastResult3D RaycastVsPlane3D(Vec3 startPos, Vec3 fwdNormal, float maxDist, Plane3 const& plane);

//-----------------------------------------------------------------------------------------------
void TransformPosition2D(Vec2& posToTransform, float uniformScale, float rotationDegrees, Vec2 const& translation);
void TransformPositionXY3D(Vec3& posToTransform, float xyScale, float zRotationDegrees, Vec2 const& xyTranslation);
void TransformPosition2D(Vec2& posToTransform, Vec2 const& iBasis, Vec2 const& jBasis, Vec2 const& translation);
void TransformPositionXY3D(Vec3& posToTransform, Vec2 const& iBasis, Vec2 const& jBasis, Vec2 const& translation);
void ReverseTransformPosition2D(Vec2& posToTransform, Vec2 const& iBasis, Vec2 const& jBasis, Vec2 const& translation);
Vec3 TransformVectorToLocalSpace3D(Vec3 const& vectorToSplit, Vec3 const& iBasis, Vec3 const& jBasis, Vec3 const& kBasis);
Vec3 TransformVectorToWorldSpace3D(Vec3 const& vectorToSplit, Vec3 const& iBasis, Vec3 const& jBasis, Vec3 const& kBasis);

Mat44 GetBillboardTransform(BillboardType billboardType, Mat44 const& targetTransform, Vec3 const& billboardPosition, Vec2 const& billboardScale = Vec2(1.f,1.f));
//-----------------------------------------------------------------------------------------------
float ComputeCubicBezier1D(float A, float B, float C, float D, float t);
float ComputeQuinticBezier1D(float A, float B, float C, float D, float E, float F, float t);

float SmoothStart2(float t);
float SmoothStart3(float t);
float SmoothStart4(float t);
float SmoothStart5(float t);
float SmoothStart6(float t);

float SmoothStop2(float t);
float SmoothStop3(float t);
float SmoothStop4(float t);
float SmoothStop5(float t);
float SmoothStop6(float t);

float SmoothStep3(float t);
float SmoothStep5(float t);

float Hesitate3(float t);
float Hesitate5(float t);

float CustomFunkyEasing(float t);