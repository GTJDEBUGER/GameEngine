#define _USE_MATH_DEFINES
#include <math.h>

#include "Engine/Math/MathUtils.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Core/Vertex.hpp"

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