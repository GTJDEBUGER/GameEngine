#pragma once
#include "Engine/Core/Vertex.hpp"
#include <vector>

//-----------------------------------------------------------------------------------------------
struct AABB2;
struct OBB2;
struct LineSegment2;
struct Capsule2;
struct Triangle2;
struct Disc2;
struct Rgba8;

constexpr int SHAPE_VERTEXS_SUBDIVISION = 32;

//-----------------------------------------------------------------------------------------------
void TransformVertexArrayXY3D(int numVerts, Vertex* verts, float uniformScaleXY, float rotationDegreesAboutZ, Vec2 const& translationXY);

//-----------------------------------------------------------------------------------------------
void AddVertexsForDisc2D(std::vector<Vertex>& verts, Vec2 discCenter, float discRadius, Rgba8 color);
void AddVertexsForRing2D(std::vector<Vertex>& verts, Vec2 ringCenter, float ringRadius, float thickness, Rgba8 color);
void AddVertexsForAABB2D(std::vector<Vertex>& verts, AABB2 const& alignedBox, Rgba8 color);
void AddVertexsForAABB2D(std::vector<Vertex>& verts, AABB2 const& alignedBox, Rgba8 tintColor, AABB2 spriteUV);
void AddVertexsForOBB2D(std::vector<Vertex>& verts, OBB2 const& orientedBox, Rgba8 color);
void AddVertexsForOBB2D(std::vector<Vertex>& verts, OBB2 const& orientedBox, Rgba8 tintColor, AABB2 spriteUV);
void AddVertexsForCapsule2D(std::vector<Vertex>& verts, Capsule2 const& capsule, Rgba8 color);
void AddVertexsForTriangle(std::vector<Vertex>& verts, Triangle2 const& triangle, Rgba8 color);
void AddVertexsForLineSegments2D(std::vector<Vertex>& verts, LineSegment2 const& lineSegment, float thickness, Rgba8 color);
void AddVertsForArrow2D(std::vector<Vertex>& verts, Vec2 tailPos, Vec2 tipPos, float arrowSize, float lineThickness, Rgba8 color);