#define _USE_MATH_DEFINES
#include <math.h>

#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Core/Vertex.hpp"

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
float GetFractionWithRange(float value, float rangeStart, float rangeEnd) {
	return (value - rangeStart) / (rangeEnd - rangeStart);
}

//-----------------------------------------------------------------------------------------------
float RangeMap(float inValue, float inStart, float inEnd, float outStart, float outEnd) {
	return Interpolate(outStart,outEnd,GetFractionWithRange(inValue,inStart, inEnd));
}

//-----------------------------------------------------------------------------------------------
int RoundDownToInt(float value) {
	return static_cast<int>(floorf(value));
}

//-----------------------------------------------------------------------------------------------
float RangeMapClamped(float inValue, float inStart, float inEnd, float outStart, float outEnd){
	return Interpolate(outStart, outEnd, GetClampedZeroToOne(GetFractionWithRange(inValue, inStart, inEnd)));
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