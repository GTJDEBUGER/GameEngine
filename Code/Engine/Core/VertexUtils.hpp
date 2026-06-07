#pragma once
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/Vertex_TBN.hpp"
#include "Engine/Math/AABB2.hpp"

#include <vector>

//-----------------------------------------------------------------------------------------------
struct OBB2;
struct LineSegment2;
struct Capsule2;
struct Triangle2;
struct Disc2;
struct Rgba8;
struct AABB3;
struct OBB3;
struct Plane3;
struct Mat44;

constexpr int SHAPE_VERTEXS_SUBDIVISION = 32;

//-----------------------------------------------------------------------------------------------
void TransformVertexArrayXY3D(int numVerts, Vertex* verts, float uniformScaleXY, float rotationDegreesAboutZ, Vec2 const& translationXY);
void TransformVertexArray3D(std::vector<Vertex>& verts, Mat44 const& transform);
void TransformVertexArray3D(std::vector<Vertex_TBN>& verts, Mat44 const& transform);

//-----------------------------------------------------------------------------------------------
AABB2 GetVertexBounds2D(std::vector<Vertex> const& verts);

void AddVertexsForDisc2D(std::vector<Vertex>& verts, Vec2 discCenter, float discRadius, Rgba8 color);
void AddVertexsForRing2D(std::vector<Vertex>& verts, Vec2 ringCenter, float ringRadius, float thickness, Rgba8 color);
void AddVertexsForAABB2D(std::vector<Vertex>& verts, AABB2 const& alignedBox, Rgba8 color);
void AddVertexsForAABB2D(std::vector<Vertex>& verts, AABB2 const& alignedBox, Rgba8 tintColor, AABB2 const& spriteUV);
void AddVertexsForOBB2D(std::vector<Vertex>& verts, OBB2 const& orientedBox, Rgba8 color);
void AddVertexsForOBB2D(std::vector<Vertex>& verts, OBB2 const& orientedBox, Rgba8 tintColor, AABB2 const& spriteUV);
void AddVertexsForCapsule2D(std::vector<Vertex>& verts, Capsule2 const& capsule, Rgba8 color);
void AddVertexsForTriangle(std::vector<Vertex>& verts, Triangle2 const& triangle, Rgba8 color);
void AddVertexsForLineSegments2D(std::vector<Vertex>& verts, LineSegment2 const& lineSegment, float thickness, Rgba8 color);
void AddVertsForArrow2D(std::vector<Vertex>& verts, Vec2 tailPos, Vec2 tipPos, float arrowSize, float lineThickness, Rgba8 color);

void AddVertexForQuad3D(std::vector<Vertex>& verts, Vec3 const& bottomLeft, Vec3 const& bottomRight, Vec3 const& topRight, Vec3 const& topLeft,
						Rgba8 const& color = Rgba8::WHITE,AABB2 const& UVs=AABB2::ZERO_TO_ONE);
void AddVertexForQuad3D(std::vector<Vertex_TBN>& verts, Vec3 const& bottomLeft, Vec3 const& bottomRight, Vec3 const& topRight, Vec3 const& topLeft,
						Rgba8 const& color = Rgba8::WHITE, AABB2 const& UVs = AABB2::ZERO_TO_ONE);
void AddVertexForQuad3D(std::vector<Vertex_TBN>& verts, std::vector<unsigned int>& indexs, Vec3 const& bottomLeft, Vec3 const& bottomRight, Vec3 const& topRight, Vec3 const& topLeft,
						Rgba8 const& color = Rgba8::WHITE, AABB2 const& UVs = AABB2::ZERO_TO_ONE);

void AddVertexForGrid3D(std::vector<Vertex_TBN>& verts, std::vector<unsigned int>& indexs, unsigned int xNum, unsigned int yNum, float gridSize,
	                    Rgba8 const& color = Rgba8::WHITE, AABB2 const& UVs = AABB2::ZERO_TO_ONE);
void AddVertexForRadialGrid3D(std::vector<Vertex_TBN>& verts, std::vector<unsigned int>& indexes,
						unsigned int numRings, unsigned int numSlices, float maxRadius, float densityPower = 2.0f,
						Rgba8 const& color = Rgba8::WHITE, AABB2 const& UVs = AABB2::ZERO_TO_ONE);

void AddVertexForAABB3D(std::vector<Vertex>& verts, AABB3 const& bounds, 
						Rgba8 const& color = Rgba8::WHITE, AABB2 const& UVs = AABB2::ZERO_TO_ONE);
void AddVertexForAABB3D(std::vector<Vertex_TBN>& verts, AABB3 const& bounds,
						Rgba8 const& color = Rgba8::WHITE, AABB2 const& UVs = AABB2::ZERO_TO_ONE);
void AddVertexForWireframeAABB3D(std::vector<Vertex>& verts, AABB3 const& bounds, float thickness = 0.1f,
	                    Rgba8 const& color = Rgba8::WHITE, AABB2 const& UVs = AABB2::ZERO_TO_ONE);
void AddVertexForAABB3D(std::vector<Vertex_TBN>& verts, std::vector<unsigned int>& indexes, AABB3 const& bounds,
						Rgba8 const& color = Rgba8::WHITE, AABB2 const& UVs = AABB2::ZERO_TO_ONE);

void AddVertexForOBB3D(std::vector<Vertex>& verts, OBB3 const& bounds,
	                    Rgba8 const& color = Rgba8::WHITE, AABB2 const& UVs = AABB2::ZERO_TO_ONE);
void AddVertexForWireframeOBB3D(std::vector<Vertex>& verts, OBB3 const& bounds, float thickness = 0.1f,
						Rgba8 const& color = Rgba8::WHITE, AABB2 const& UVs = AABB2::ZERO_TO_ONE);
void AddVertexForOBB3D(std::vector<Vertex_TBN>& verts, std::vector<unsigned int>& indexes, OBB3 const& bounds,
						Rgba8 const& color = Rgba8::WHITE, AABB2 const& UVs = AABB2::ZERO_TO_ONE);

void AddVertexForWireframePlane3D(std::vector<Vertex>& verts, Plane3 const& plane, unsigned int xNum, unsigned int yNum, float gridSize, float thickness = 0.1f,
						Rgba8 const& color = Rgba8::WHITE, AABB2 const& UVs = AABB2::ZERO_TO_ONE);

void AddVertexForSphere3D(std::vector<Vertex>& verts, Vec3 const& center, float radius, 
						Rgba8 const& color = Rgba8::WHITE, AABB2 const& Uvs = AABB2::ZERO_TO_ONE, int numSlices = 32, int numStacks = 16, bool isReverseTriangle = false);
void AddVertexForWireframeSphere3D(std::vector<Vertex>& verts, Vec3 const& center, float radius, float thickness = 0.1f,
						Rgba8 const& color = Rgba8::WHITE, AABB2 const& Uvs = AABB2::ZERO_TO_ONE, int numSlices = 32, int numStacks = 16);
void AddVertexForSphere3D(std::vector<Vertex_TBN>& verts, std::vector<unsigned int>& indexes, Vec3 const& center, float radius,
	                    Rgba8 const& color = Rgba8::WHITE, AABB2 const& Uvs = AABB2::ZERO_TO_ONE, int numSlices = 32, int numStacks = 16, bool isReverseTriangle = false);

void AddVertexForCylinder3D(std::vector<Vertex>& verts, Vec3 const& start, Vec3 const& end, float radius, 
						Rgba8 const& color = Rgba8::WHITE, AABB2 const& UVs = AABB2::ZERO_TO_ONE, int numSlices = 32);
void AddVertexForWireframeCylinder3D(std::vector<Vertex>& verts, Vec3 const& start, Vec3 const& end, float radius, float thickness = 0.1f,
						Rgba8 const& color = Rgba8::WHITE, AABB2 const& UVs = AABB2::ZERO_TO_ONE, int numSlices = 32);
void AddVertexForCylinder3D(std::vector<Vertex_TBN>& verts, std::vector<unsigned int>& indexes, Vec3 const& start, Vec3 const& end, float radius,
						Rgba8 const& color = Rgba8::WHITE, AABB2 const& UVs = AABB2::ZERO_TO_ONE, int numSlices = 32);

void AddVertexForSector3D(std::vector<Vertex>& verts, Vec3 const& center, Vec3 const& forwardNormal, float radius, float apertureDegrees, float height,
						Rgba8 const& color = Rgba8::WHITE, AABB2 const& UVs = AABB2::ZERO_TO_ONE, int numSlices = 32);
void AddVertexForWireframeSector3D(std::vector<Vertex>& verts, Vec3 const& center, Vec3 const& forwardNormal, float radius, float apertureDegrees, float height, float thickness = 0.1f,
						Rgba8 const& color = Rgba8::WHITE, AABB2 const& UVs = AABB2::ZERO_TO_ONE, int numSlices = 32);

void AddVertexForCone3D(std::vector<Vertex>& verts, Vec3 const& start, Vec3 const& end, float radius, 
						Rgba8 const& color = Rgba8::WHITE, AABB2 const& UVs = AABB2::ZERO_TO_ONE, int numSlices = 32);
void AddVertexForWireframeCone3D(std::vector<Vertex>& verts, Vec3 const& start, Vec3 const& end, float radius, float thickness = 0.1f,
						Rgba8 const& color = Rgba8::WHITE, AABB2 const& UVs = AABB2::ZERO_TO_ONE, int numSlices = 32);

void AddVertexForArrow3D(std::vector<Vertex>& verts, Vec3 const& start, Vec3 const& end, float radius, Rgba8 const& color = Rgba8::WHITE, int numSlices = 32);