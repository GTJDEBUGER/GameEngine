#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/LineSegment2.hpp"
#include "Engine/Math/OBB2.hpp"
#include "Engine/Math/Capsule2.hpp"
#include "Engine/Math/Triangle2.hpp"
#include "Engine/Math/AABB3.hpp"
#include "Engine/Math/OBB3.hpp"
#include "Engine/Math/Plane3.hpp"
#include "Engine/Math/Mat44.hpp"
#include <math.h>

//-----------------------------------------------------------------------------------------------
void TransformVertexArrayXY3D(int numVerts, Vertex* verts, float uniformScaleXY, float rotationDegreesAboutZ, Vec2 const& translationXY) {
	Vec2 iBias = Vec2::MakeFromPolarDegrees(rotationDegreesAboutZ, uniformScaleXY);
	Vec2 jBias = iBias.GetRotatedBy90Degrees();
	for (int i = 0; i < numVerts; i++) {
		TransformPositionXY3D(verts[i].m_position, iBias, jBias, translationXY);
	}
}

//-----------------------------------------------------------------------------------------------
void TransformVertexArray3D(std::vector<Vertex>& verts, Mat44 const& transform) {
	for (size_t i = 0; i < verts.size(); i++) {
		verts[i].m_position = transform.TransformPosition3D(verts[i].m_position);
	}
}

//-----------------------------------------------------------------------------------------------
void TransformVertexArray3D(std::vector<Vertex_TBN>& verts, Mat44 const& transform) {
	for (size_t i = 0; i < verts.size(); i++) {
		verts[i].m_position = transform.TransformPosition3D(verts[i].m_position);
		verts[i].m_tangent = transform.TransformDirection3D(verts[i].m_tangent);
		verts[i].m_bitangent = transform.TransformDirection3D(verts[i].m_bitangent);
		verts[i].m_normal = transform.TransformDirection3D(verts[i].m_normal);
	}
}

//-----------------------------------------------------------------------------------------------
AABB2 GetVertexBounds2D(std::vector<Vertex> const& verts) {
	AABB2 bounds;
	for (int i = 0; i < (int)verts.size(); i++) {
		Vec2 vertPos = verts[i].m_position.GetXY();
		if (!bounds.IsPointInside(vertPos)) {
			bounds.StretchToIncludePoint(vertPos);
		}
	}
	return bounds;
}

//-----------------------------------------------------------------------------------------------
void AddVertexsForDisc2D(std::vector<Vertex>& verts, Vec2 discCenter, float discRadius, Rgba8 color) {
	for (int i = 0; i < (SHAPE_VERTEXS_SUBDIVISION - 1) * 3; i += 3) {
		verts.push_back(Vertex(
			Vec3(discCenter.x + discRadius * CosDegrees(((float)i / 3.f + 1.f) * 360.f / (float)SHAPE_VERTEXS_SUBDIVISION),
				discCenter.y + discRadius * SinDegrees(((float)i / 3.f + 1.f) * 360.f / (float)SHAPE_VERTEXS_SUBDIVISION),
				0.f),
			color,
			Vec2(0.f, 0.f))
		);
		verts.push_back( Vertex(
			Vec3(discCenter.x + discRadius * CosDegrees((float)i / 3.f * 360.f / (float)SHAPE_VERTEXS_SUBDIVISION),
				discCenter.y + discRadius * SinDegrees((float)i / 3.f * 360.f / (float)SHAPE_VERTEXS_SUBDIVISION),
				0.f),
			color,
			Vec2(0.f, 0.f))
		);
		verts.push_back( Vertex(
			Vec3(discCenter.x, discCenter.y, 0.f),
			color,
			Vec2(0.f, 0.f))
		);
	}


	verts.push_back( Vertex(
		Vec3(discCenter.x + discRadius, discCenter.y, 0.f),
		color,
		Vec2(0.f, 0.f))
	);
	verts.push_back( Vertex(
		Vec3(discCenter.x + discRadius * CosDegrees(((float)SHAPE_VERTEXS_SUBDIVISION - 1.f) / (float)SHAPE_VERTEXS_SUBDIVISION * 360.f),
			discCenter.y + discRadius * SinDegrees(((float)SHAPE_VERTEXS_SUBDIVISION - 1.f) / (float)SHAPE_VERTEXS_SUBDIVISION * 360.f),
			0.f),
		color,
		Vec2(0.f, 0.f))
	);
	verts.push_back( Vertex(
		Vec3(discCenter.x, discCenter.y, 0.f),
		color,
		Vec2(0.f, 0.f))
	);
}

//-----------------------------------------------------------------------------------------------
void AddVertexsForRing2D(std::vector<Vertex>& verts, Vec2 ringCenter, float ringRadius, float thickness, Rgba8 color) {
	float halfThickness = thickness * 0.5f;
	float innerRadius = ringRadius - halfThickness;
	float outerRadius = ringRadius + halfThickness;

	int numSegments = SHAPE_VERTEXS_SUBDIVISION;
	float angleIncrement = 360.f / (float)numSegments;

	for (int i = 0; i < numSegments; i++) {
		float currentAngle = i * angleIncrement;
		float nextAngle = (i + 1) * angleIncrement;

		float u1 = (float)i / (float)numSegments;
		float u2 = (float)(i + 1) / (float)numSegments;

		Vec3 p1_inner(ringCenter.x + innerRadius * CosDegrees(currentAngle), ringCenter.y + innerRadius * SinDegrees(currentAngle), 0.f);
		Vec3 p1_outer(ringCenter.x + outerRadius * CosDegrees(currentAngle), ringCenter.y + outerRadius * SinDegrees(currentAngle),0.f);
		Vec3 p2_inner(ringCenter.x + innerRadius * CosDegrees(nextAngle), ringCenter.y + innerRadius * SinDegrees(nextAngle),0.f);
		Vec3 p2_outer(ringCenter.x + outerRadius * CosDegrees(nextAngle), ringCenter.y + outerRadius * SinDegrees(nextAngle),0.f);

		Vec2 uv1_inner(u1, 0.f);
		Vec2 uv1_outer(u1, 1.f);
		Vec2 uv2_inner(u2, 0.f);
		Vec2 uv2_outer(u2, 1.f);

		verts.push_back(Vertex(p1_inner, color, uv1_inner));
		verts.push_back(Vertex(p1_outer, color, uv1_outer));
		verts.push_back(Vertex(p2_outer, color, uv2_outer));

		verts.push_back(Vertex(p1_inner, color, uv1_inner));
		verts.push_back(Vertex(p2_outer, color, uv2_outer));
		verts.push_back(Vertex(p2_inner, color, uv2_inner));
	}
}

//-----------------------------------------------------------------------------------------------
void AddVertexsForAABB2D(std::vector<Vertex>& verts, AABB2 const& alignedBox, Rgba8 color) {
	Vertex topLeft(Vec3(alignedBox.m_mins.x, alignedBox.m_maxs.y, 0.f), color, Vec2(0, 1));
	Vertex topRight(Vec3(alignedBox.m_maxs.x, alignedBox.m_maxs.y, 0.f), color, Vec2(1, 1));
	Vertex downRight(Vec3(alignedBox.m_maxs.x, alignedBox.m_mins.y, 0.f), color, Vec2(1, 0));
	Vertex downLeft(Vec3(alignedBox.m_mins.x, alignedBox.m_mins.y, 0.f), color, Vec2(0, 0));

	verts.push_back(topLeft);
	verts.push_back(topRight);
	verts.push_back(downLeft);
	verts.push_back(downLeft);
	verts.push_back(topRight);
	verts.push_back(downRight);
}

//-----------------------------------------------------------------------------------------------
void AddVertexsForAABB2D(std::vector<Vertex>& verts, AABB2 const& alignedBox, Rgba8 tintColor, AABB2 const& spriteUV) {
	Vertex topLeft(Vec3(alignedBox.m_mins.x, alignedBox.m_maxs.y, 0.f), tintColor, Vec2(spriteUV.m_mins.x, spriteUV.m_maxs.y));
	Vertex topRight(Vec3(alignedBox.m_maxs.x, alignedBox.m_maxs.y, 0.f), tintColor, Vec2(spriteUV.m_maxs.x, spriteUV.m_maxs.y));
	Vertex downRight(Vec3(alignedBox.m_maxs.x, alignedBox.m_mins.y, 0.f), tintColor, Vec2(spriteUV.m_maxs.x, spriteUV.m_mins.y));
	Vertex downLeft(Vec3(alignedBox.m_mins.x, alignedBox.m_mins.y, 0.f), tintColor, Vec2(spriteUV.m_mins.x, spriteUV.m_mins.y));
	verts.push_back(topLeft);
	verts.push_back(topRight);
	verts.push_back(downLeft);
	verts.push_back(downLeft);
	verts.push_back(topRight);
	verts.push_back(downRight);
}

//-----------------------------------------------------------------------------------------------
void AddVertexsForOBB2D(std::vector<Vertex>& verts, OBB2 const& orientedBox, Rgba8 color) {
	Vec2 cornerPoints[4];
	orientedBox.GetCornerPoints(cornerPoints);

	verts.push_back(Vertex(cornerPoints[0].GetVec3(), color, Vec2(0, 0)));
	verts.push_back(Vertex(cornerPoints[1].GetVec3(), color, Vec2(0, 0)));
	verts.push_back(Vertex(cornerPoints[3].GetVec3(), color, Vec2(0, 0)));
	verts.push_back(Vertex(cornerPoints[3].GetVec3(), color, Vec2(0, 0)));
	verts.push_back(Vertex(cornerPoints[1].GetVec3(), color, Vec2(0, 0)));
	verts.push_back(Vertex(cornerPoints[2].GetVec3(), color, Vec2(0, 0)));
}

//-----------------------------------------------------------------------------------------------
void AddVertexsForOBB2D(std::vector<Vertex>& verts, OBB2 const& orientedBox, Rgba8 tintColor, AABB2 const& spriteUV) {
	Vec2 cornerPoints[4];
	orientedBox.GetCornerPoints(cornerPoints);
	verts.push_back(Vertex(cornerPoints[0].GetVec3(), tintColor, Vec2(spriteUV.m_mins.x, spriteUV.m_maxs.y)));
	verts.push_back(Vertex(cornerPoints[1].GetVec3(), tintColor, Vec2(spriteUV.m_maxs.x, spriteUV.m_maxs.y)));
	verts.push_back(Vertex(cornerPoints[3].GetVec3(), tintColor, Vec2(spriteUV.m_mins.x, spriteUV.m_mins.y)));
	verts.push_back(Vertex(cornerPoints[3].GetVec3(), tintColor, Vec2(spriteUV.m_mins.x, spriteUV.m_mins.y)));
	verts.push_back(Vertex(cornerPoints[1].GetVec3(), tintColor, Vec2(spriteUV.m_maxs.x, spriteUV.m_maxs.y)));
	verts.push_back(Vertex(cornerPoints[2].GetVec3(), tintColor, Vec2(spriteUV.m_maxs.x, spriteUV.m_mins.y)));
}

//-----------------------------------------------------------------------------------------------
void AddVertexsForCapsule2D(std::vector<Vertex>& verts, Capsule2 const& capsule, Rgba8 color) {
	const int numSegments = SHAPE_VERTEXS_SUBDIVISION;
	Vec2 axis = (capsule.m_end - capsule.m_start).GetNormalized();
	Vec2 axisPerp = axis.GetRotatedBy90Degrees();

	float startAngle = axis.GetOrientationDegrees() + 90.f;
	for (int i = 0; i < numSegments; ++i) {
		float angle0 = startAngle + (180.f / numSegments) * i;
		float angle1 = startAngle + (180.f / numSegments) * (i + 1);

		Vec2 p0 = capsule.m_start + capsule.m_radius * Vec2::MakeFromPolarDegrees(angle0);
		Vec2 p1 = capsule.m_start + capsule.m_radius * Vec2::MakeFromPolarDegrees(angle1);

		verts.push_back(Vertex(capsule.m_start.GetVec3(), color, Vec2(0, 0)));
		verts.push_back(Vertex(p0.GetVec3(), color, Vec2(0, 0)));
		verts.push_back(Vertex(p1.GetVec3(), color, Vec2(0, 0)));
	}

	float endAngle = axis.GetOrientationDegrees() - 90.f;
	for (int i = 0; i < numSegments; ++i) {
		float angle0 = endAngle + (180.f / numSegments) * i;
		float angle1 = endAngle + (180.f / numSegments) * (i + 1);

		Vec2 p0 = capsule.m_end + capsule.m_radius * Vec2::MakeFromPolarDegrees(angle0);
		Vec2 p1 = capsule.m_end + capsule.m_radius * Vec2::MakeFromPolarDegrees(angle1);

		verts.push_back(Vertex(capsule.m_end.GetVec3(), color, Vec2(0, 0)));
		verts.push_back(Vertex(p0.GetVec3(), color, Vec2(0, 0)));
		verts.push_back(Vertex(p1.GetVec3(), color, Vec2(0, 0)));
	}

	Vec2 leftOffset = axisPerp * capsule.m_radius;
	Vec2 rightOffset = -leftOffset;

	Vec2 downLeft = capsule.m_start + leftOffset;
	Vec2 upLeft = capsule.m_end + leftOffset;
	Vec2 upRight = capsule.m_end + rightOffset;
	Vec2 downRight = capsule.m_start + rightOffset;

	verts.push_back(Vertex(downLeft.GetVec3(), color, Vec2(0, 0)));
	verts.push_back(Vertex(upLeft.GetVec3(), color, Vec2(0, 0)));
	verts.push_back(Vertex(upRight.GetVec3(), color, Vec2(0, 0)));

	verts.push_back(Vertex(downLeft.GetVec3(), color, Vec2(0, 0)));
	verts.push_back(Vertex(upRight.GetVec3(), color, Vec2(0, 0)));
	verts.push_back(Vertex(downRight.GetVec3(), color, Vec2(0, 0)));
}

//-----------------------------------------------------------------------------------------------
void AddVertexsForTriangle(std::vector<Vertex>& verts, Triangle2 const& triangle, Rgba8 color) {
	verts.push_back(Vertex(triangle.m_pointsCounterClockwise[0].GetVec3(), color, Vec2(0, 0)));
	verts.push_back(Vertex(triangle.m_pointsCounterClockwise[1].GetVec3(), color, Vec2(0, 0)));
	verts.push_back(Vertex(triangle.m_pointsCounterClockwise[2].GetVec3(), color, Vec2(0, 0)));
}

//-----------------------------------------------------------------------------------------------
void AddVertexsForLineSegments2D(std::vector<Vertex>& verts, LineSegment2 const& lineSegment, float thickness, Rgba8 color) {
	Vec2 forwardDir = (lineSegment.m_end - lineSegment.m_start).GetNormalized();
	Vec2 leftDir = forwardDir.GetRotatedBy90Degrees().GetNormalized();

	Vertex topLeft(lineSegment.m_start.GetVec3() + ((leftDir - forwardDir) * (thickness / 2.f)).GetVec3(), color, Vec2(0, 0));
	Vertex downLeft(lineSegment.m_start.GetVec3() - ((leftDir + forwardDir) * (thickness / 2.f)).GetVec3(), color, Vec2(0, 0));
	Vertex topRight(lineSegment.m_end.GetVec3() + ((leftDir + forwardDir) * (thickness / 2.f)).GetVec3(), color, Vec2(0, 0));
	Vertex downRight(lineSegment.m_end.GetVec3() - ((leftDir - forwardDir) * (thickness / 2.f)).GetVec3(), color, Vec2(0, 0));

	verts.push_back(topLeft);
	verts.push_back(topRight);
	verts.push_back(downLeft);
	verts.push_back(downLeft);
	verts.push_back(topRight);
	verts.push_back(downRight);
}

//-----------------------------------------------------------------------------------------------
void AddVertsForArrow2D(std::vector<Vertex>& verts, Vec2 tailPos, Vec2 tipPos, float arrowSize, float lineThickness, Rgba8 color) {
	Vec2 fwdDirction = (tipPos - tailPos).GetNormalized();
	Vertex downLeft((tailPos + fwdDirction.GetRotatedBy90Degrees() * lineThickness * 0.5f).GetVec3(), color, Vec2(0, 0));
	Vertex topLeft((tipPos - fwdDirction * arrowSize * 0.5f + fwdDirction.GetRotatedBy90Degrees() * lineThickness * 0.5f).GetVec3(), color, Vec2(0, 0));
	Vertex topRight((tipPos - fwdDirction * arrowSize * 0.5f - fwdDirction.GetRotatedBy90Degrees() * lineThickness * 0.5f).GetVec3(), color, Vec2(0, 0));
	Vertex downRight((tailPos - fwdDirction.GetRotatedBy90Degrees() * lineThickness * 0.5f).GetVec3(), color, Vec2(0, 0));

	Vertex arrowTriangle1((tipPos - fwdDirction * arrowSize * 0.5f + fwdDirction.GetRotatedBy90Degrees() * arrowSize * 0.5f).GetVec3(), color, Vec2(0, 0));
	Vertex arrowTriangle2((tipPos + fwdDirction * arrowSize * 0.5f).GetVec3(), color, Vec2(0, 0));
	Vertex arrowTriangle3((tipPos - fwdDirction * arrowSize * 0.5f - fwdDirction.GetRotatedBy90Degrees() * arrowSize * 0.5f).GetVec3(), color, Vec2(0, 0));

	verts.push_back(topLeft);
	verts.push_back(topRight);
	verts.push_back(downLeft);
	verts.push_back(downLeft);
	verts.push_back(topRight);
	verts.push_back(downRight);
	verts.push_back(arrowTriangle1);
	verts.push_back(arrowTriangle2);
	verts.push_back(arrowTriangle3);
}

//----------------------------------------------------------------------------------------------
void AddVertexForQuad3D(std::vector<Vertex>& verts, Vec3 const& bottomLeft, Vec3 const& bottomRight, Vec3 const& topRight, Vec3 const& topLeft, Rgba8 const& color, AABB2 const& UVs) {
	Vertex bottomLeftVertex(bottomLeft, color, UVs.m_mins);
	Vertex bottomRightVertex(bottomRight, color, Vec2(UVs.m_maxs.x,UVs.m_mins.y));
	Vertex topRightVertex(topRight, color, UVs.m_maxs);
	Vertex topLeftVertex(topLeft, color, Vec2(UVs.m_mins.x,UVs.m_maxs.y));

	verts.push_back(bottomLeftVertex);
	verts.push_back(topRightVertex);
	verts.push_back(bottomRightVertex);

	verts.push_back(bottomLeftVertex);
	verts.push_back(topLeftVertex);
	verts.push_back(topRightVertex);
}

//----------------------------------------------------------------------------------------------
void AddVertexForQuad3D(std::vector<Vertex_TBN>& verts, Vec3 const& bottomLeft, Vec3 const& bottomRight, Vec3 const& topRight, Vec3 const& topLeft, Rgba8 const& color, AABB2 const& UVs) {
	Vec3 e1 = bottomRight - bottomLeft;
	Vec3 e2 = topLeft - bottomLeft;
	Vec3 normal = CrossProduct3D(e1, e2).GetNormalized();
	Vec3 tangent = e1.GetNormalized();
	Vec3 bitangent = e2.GetNormalized();
	verts.push_back(Vertex_TBN(bottomLeft, color, Vec2(UVs.m_mins.x, UVs.m_mins.y), tangent, bitangent, normal));
	verts.push_back(Vertex_TBN(topRight, color, Vec2(UVs.m_maxs.x, UVs.m_maxs.y), tangent, bitangent, normal));
	verts.push_back(Vertex_TBN(bottomRight, color, Vec2(UVs.m_maxs.x, UVs.m_mins.y), tangent, bitangent, normal));

	verts.push_back(Vertex_TBN(bottomLeft, color, Vec2(UVs.m_mins.x, UVs.m_mins.y), tangent, bitangent, normal));
	verts.push_back(Vertex_TBN(topLeft, color, Vec2(UVs.m_mins.x, UVs.m_maxs.y), tangent, bitangent, normal));
	verts.push_back(Vertex_TBN(topRight, color, Vec2(UVs.m_maxs.x, UVs.m_maxs.y), tangent, bitangent, normal));
}

//----------------------------------------------------------------------------------------------
void AddVertexForQuad3D(std::vector<Vertex_TBN>& verts, std::vector<unsigned int>& indexes,
	Vec3 const& bottomLeft, Vec3 const& bottomRight, Vec3 const& topRight, Vec3 const& topLeft,
	Rgba8 const& color, AABB2 const& UVs) {

	unsigned int startIndex = static_cast<unsigned int>(verts.size());

	Vec3 e1 = bottomRight - bottomLeft;
	Vec3 e2 = topLeft - bottomLeft;

	Vec3 normal = CrossProduct3D(e1, e2).GetNormalized();

	Vec3 tangent = e1.GetNormalized();
	Vec3 bitangent = e2.GetNormalized();

	verts.push_back(Vertex_TBN(bottomLeft, color, Vec2(UVs.m_mins.x, UVs.m_mins.y), tangent, bitangent, normal));
	verts.push_back(Vertex_TBN(bottomRight, color, Vec2(UVs.m_maxs.x, UVs.m_mins.y), tangent, bitangent, normal));
	verts.push_back(Vertex_TBN(topRight, color, Vec2(UVs.m_maxs.x, UVs.m_maxs.y), tangent, bitangent, normal));
	verts.push_back(Vertex_TBN(topLeft, color, Vec2(UVs.m_mins.x, UVs.m_maxs.y), tangent, bitangent, normal));

	indexes.push_back(startIndex + 0);
	indexes.push_back(startIndex + 2);
	indexes.push_back(startIndex + 1);

	indexes.push_back(startIndex + 0);
	indexes.push_back(startIndex + 3);
	indexes.push_back(startIndex + 2);
}

//----------------------------------------------------------------------------------------------
void AddVertexForGrid3D(std::vector<Vertex_TBN>& verts, std::vector<unsigned int>& indexs, unsigned int xNum, unsigned int yNum, float gridSize, Rgba8 const& color, AABB2 const& UVs) {
	if (xNum == 0 || yNum == 0) return;

	unsigned int startVertexIndex = static_cast<unsigned int>(verts.size());

	Vec3 normal(0.f, 0.f, 1.f);
	Vec3 tangent(1.f, 0.f, 0.f);
	Vec3 bitangent(0.f, 1.f, 0.f);

	float startX = -static_cast<float>(xNum) * gridSize * 0.5f;
	float startY = -static_cast<float>(yNum) * gridSize * 0.5f;

	for (unsigned int y = 0; y <= yNum; ++y) {
		for (unsigned int x = 0; x <= xNum; ++x) {
			float posX = startX + static_cast<float>(x) * gridSize;
			float posY = startY + static_cast<float>(y) * gridSize;
			Vec3 position(posX, posY, 0.f);

			float u = UVs.m_mins.x + (static_cast<float>(x) / static_cast<float>(xNum)) * (UVs.m_maxs.x - UVs.m_mins.x);
			float v = UVs.m_mins.y + (static_cast<float>(y) / static_cast<float>(yNum)) * (UVs.m_maxs.y - UVs.m_mins.y);

			verts.push_back(Vertex_TBN(position, color, Vec2(u, v), tangent, bitangent, normal));
		}
	}

	for (unsigned int y = 0; y < yNum; ++y) {
		for (unsigned int x = 0; x < xNum; ++x) {
			unsigned int bottomLeft = startVertexIndex + y * (xNum + 1) + x;
			unsigned int bottomRight = bottomLeft + 1;
			unsigned int topLeft = startVertexIndex + (y + 1) * (xNum + 1) + x;
			unsigned int topRight = topLeft + 1;

			indexs.push_back(bottomLeft);
			indexs.push_back(topRight);
			indexs.push_back(bottomRight);

			indexs.push_back(bottomLeft);
			indexs.push_back(topLeft);
			indexs.push_back(topRight);
		}
	}
}

//----------------------------------------------------------------------------------------------
void AddVertexForRadialGrid3D(std::vector<Vertex_TBN>& verts, std::vector<unsigned int>& indexes,
	unsigned int numRings, unsigned int numSlices, float maxRadius, float densityPower,
	Rgba8 const& color, AABB2 const& UVs)
{
	if (numRings == 0 || numSlices == 0) return;

	unsigned int startIndex = static_cast<unsigned int>(verts.size());

	Vec3 normal(0.f, 0.f, 1.f);
	Vec3 tangent(1.f, 0.f, 0.f);
	Vec3 bitangent(0.f, 1.f, 0.f);

	verts.push_back(Vertex_TBN(Vec3(), color, Vec2(0.5f, 0.5f), tangent, bitangent, normal));

	for (unsigned int ring = 1; ring <= numRings; ++ring) {
		float t = static_cast<float>(ring) / static_cast<float>(numRings);
		float r = powf(t, densityPower) * maxRadius;

		for (unsigned int slice = 0; slice < numSlices; ++slice) {
			float theta = static_cast<float>(slice) * (360.f / static_cast<float>(numSlices));

			float cosT = CosDegrees(theta);
			float sinT = SinDegrees(theta);

			Vec3 pos(r * cosT, r * sinT, 0.f);

			float u = RangeMap(pos.x, -maxRadius, maxRadius, UVs.m_mins.x, UVs.m_maxs.x);
			float v = RangeMap(pos.y, -maxRadius, maxRadius, UVs.m_mins.y, UVs.m_maxs.y);

			verts.push_back(Vertex_TBN(pos, color, Vec2(u, v), tangent, bitangent, normal));
		}
	}

	for (unsigned int slice = 0; slice < numSlices; ++slice) {
		unsigned int nextSlice = (slice + 1) % numSlices;
		indexes.push_back(startIndex + 0);
		indexes.push_back(startIndex + 1 + nextSlice);
		indexes.push_back(startIndex + 1 + slice);
	}

	for (unsigned int ring = 0; ring < numRings - 1; ++ring) {
		unsigned int currentRingStart = startIndex + 1 + ring * numSlices;
		unsigned int nextRingStart = currentRingStart + numSlices;

		for (unsigned int slice = 0; slice < numSlices; ++slice) {
			unsigned int nextSlice = (slice + 1) % numSlices;

			unsigned int bl = currentRingStart + slice;
			unsigned int br = currentRingStart + nextSlice;
			unsigned int tl = nextRingStart + slice;
			unsigned int tr = nextRingStart + nextSlice;

			indexes.push_back(bl);
			indexes.push_back(tr);
			indexes.push_back(br);

			indexes.push_back(bl);
			indexes.push_back(tl);
			indexes.push_back(tr);
		}
	}
}

//----------------------------------------------------------------------------------------------
void AddVertexForAABB3D(std::vector<Vertex>& verts, AABB3 const& bounds, Rgba8 const& color, AABB2 const& UVs) {
	Vec3 nXnYnZ = bounds.m_mins;
	Vec3 nXnYpZ = Vec3(bounds.m_mins.x, bounds.m_mins.y, bounds.m_maxs.z);
	Vec3 nXpYnZ = Vec3(bounds.m_mins.x, bounds.m_maxs.y, bounds.m_mins.z);
	Vec3 nXpYpZ = Vec3(bounds.m_mins.x, bounds.m_maxs.y, bounds.m_maxs.z);

	Vec3 pXnYnZ = Vec3(bounds.m_maxs.x, bounds.m_mins.y, bounds.m_mins.z);
	Vec3 pXnYpZ = Vec3(bounds.m_maxs.x, bounds.m_mins.y, bounds.m_maxs.z);
	Vec3 pXpYnZ = Vec3(bounds.m_maxs.x, bounds.m_maxs.y, bounds.m_mins.z);
	Vec3 pXpYpZ = bounds.m_maxs;

	AddVertexForQuad3D(verts, pXnYnZ, pXpYnZ, pXpYpZ, pXnYpZ, color, UVs);

	AddVertexForQuad3D(verts, nXpYnZ, nXnYnZ, nXnYpZ, nXpYpZ, color, UVs);

	AddVertexForQuad3D(verts, pXpYnZ, nXpYnZ, nXpYpZ, pXpYpZ, color, UVs);

	AddVertexForQuad3D(verts, nXnYnZ, pXnYnZ, pXnYpZ, nXnYpZ, color, UVs);

	AddVertexForQuad3D(verts, nXnYpZ, pXnYpZ, pXpYpZ, nXpYpZ, color, UVs);

	AddVertexForQuad3D(verts, nXpYnZ, pXpYnZ, pXnYnZ, nXnYnZ, color, UVs);
}

//----------------------------------------------------------------------------------------------
void AddVertexForAABB3D(std::vector<Vertex_TBN>& verts, AABB3 const& bounds, Rgba8 const& color, AABB2 const& UVs) {
	Vec3 nXnYnZ = bounds.m_mins;
	Vec3 nXnYpZ = Vec3(bounds.m_mins.x, bounds.m_mins.y, bounds.m_maxs.z);
	Vec3 nXpYnZ = Vec3(bounds.m_mins.x, bounds.m_maxs.y, bounds.m_mins.z);
	Vec3 nXpYpZ = Vec3(bounds.m_mins.x, bounds.m_maxs.y, bounds.m_maxs.z);
	Vec3 pXnYnZ = Vec3(bounds.m_maxs.x, bounds.m_mins.y, bounds.m_mins.z);
	Vec3 pXnYpZ = Vec3(bounds.m_maxs.x, bounds.m_mins.y, bounds.m_maxs.z);
	Vec3 pXpYnZ = Vec3(bounds.m_maxs.x, bounds.m_maxs.y, bounds.m_mins.z);
	Vec3 pXpYpZ = bounds.m_maxs;

	AddVertexForQuad3D(verts, pXnYnZ, pXpYnZ, pXpYpZ, pXnYpZ, color, UVs);
	AddVertexForQuad3D(verts, nXpYnZ, nXnYnZ, nXnYpZ, nXpYpZ, color, UVs);
	AddVertexForQuad3D(verts, pXpYnZ, nXpYnZ, nXpYpZ, pXpYpZ, color, UVs);
	AddVertexForQuad3D(verts, nXnYnZ, pXnYnZ, pXnYpZ, nXnYpZ, color, UVs);
	AddVertexForQuad3D(verts, nXnYpZ, pXnYpZ, pXpYpZ, nXpYpZ, color, UVs);
	AddVertexForQuad3D(verts, nXpYnZ, pXpYnZ, pXnYnZ, nXnYnZ, color, UVs);
}

//----------------------------------------------------------------------------------------------
void AddVertexForWireframeAABB3D(std::vector<Vertex>& verts, AABB3 const& bounds, float thickness, Rgba8 const& color, AABB2 const& UVs) {
	Vec3 nXnYnZ = bounds.m_mins;
	Vec3 nXnYpZ = Vec3(bounds.m_mins.x, bounds.m_mins.y, bounds.m_maxs.z);
	Vec3 nXpYnZ = Vec3(bounds.m_mins.x, bounds.m_maxs.y, bounds.m_mins.z);
	Vec3 nXpYpZ = Vec3(bounds.m_mins.x, bounds.m_maxs.y, bounds.m_maxs.z);
	Vec3 pXnYpZ = Vec3(bounds.m_maxs.x, bounds.m_mins.y, bounds.m_maxs.z);
	Vec3 pXnYnZ = Vec3(bounds.m_maxs.x, bounds.m_mins.y, bounds.m_mins.z);
	Vec3 pXpYnZ = Vec3(bounds.m_maxs.x, bounds.m_maxs.y, bounds.m_mins.z);
	Vec3 pXpYpZ = bounds.m_maxs;

	thickness *= 0.5f;

	AddVertexForAABB3D(
		verts,
		AABB3(
			nXnYnZ - Vec3(thickness, thickness, thickness),
			nXnYpZ + Vec3(thickness, thickness, thickness)
		),
		color,
		UVs
	);

	AddVertexForAABB3D(
		verts,
		AABB3(
			nXpYnZ - Vec3(thickness, thickness, thickness),
			nXpYpZ + Vec3(thickness, thickness, thickness)
		),
		color,
		UVs
	);

	AddVertexForAABB3D(
		verts,
		AABB3(
			pXnYnZ - Vec3(thickness, thickness, thickness),
			pXnYpZ + Vec3(thickness, thickness, thickness)
		),
		color,
		UVs
	);

	AddVertexForAABB3D(
		verts,
		AABB3(
			pXpYnZ - Vec3(thickness, thickness, thickness),
			pXpYpZ + Vec3(thickness, thickness, thickness)
		),
		color,
		UVs
	);

	AddVertexForAABB3D(
		verts,
		AABB3(
			nXnYnZ - Vec3(thickness, thickness, thickness),
			pXnYnZ + Vec3(thickness, thickness, thickness)
		),
		color,
		UVs
	);

	AddVertexForAABB3D(
		verts,
		AABB3(
			nXnYpZ - Vec3(thickness, thickness, thickness),
			pXnYpZ + Vec3(thickness, thickness, thickness)
		),
		color,
		UVs
	);

	AddVertexForAABB3D(
		verts,
		AABB3(
			nXpYnZ - Vec3(thickness, thickness, thickness),
			pXpYnZ + Vec3(thickness, thickness, thickness)
		),
		color,
		UVs
	);

	AddVertexForAABB3D(
		verts,
		AABB3(
			nXpYpZ - Vec3(thickness, thickness, thickness),
			pXpYpZ + Vec3(thickness, thickness, thickness)
		),
		color,
		UVs
	);

	AddVertexForAABB3D(
		verts,
		AABB3(
			nXnYnZ - Vec3(thickness, thickness, thickness),
			nXpYnZ + Vec3(thickness, thickness, thickness)
		),
		color,
		UVs
	);

	AddVertexForAABB3D(
		verts,
		AABB3(
			nXnYpZ - Vec3(thickness, thickness, thickness),
			nXpYpZ + Vec3(thickness, thickness, thickness)
		),
		color,
		UVs
	);

	AddVertexForAABB3D(
		verts,
		AABB3(
			pXnYnZ - Vec3(thickness, thickness, thickness),
			pXpYnZ + Vec3(thickness, thickness, thickness)
		),
		color,
		UVs
	);

	AddVertexForAABB3D(
		verts,
		AABB3(
			pXnYpZ - Vec3(thickness, thickness, thickness),
			pXpYpZ + Vec3(thickness, thickness, thickness)
		),
		color,
		UVs
	);
}

//----------------------------------------------------------------------------------------------
void AddVertexForAABB3D(std::vector<Vertex_TBN>& verts, std::vector<unsigned int>& indexes, AABB3 const& bounds, Rgba8 const& color, AABB2 const& UVs) {
	Vec3 nXnYnZ = bounds.m_mins;
	Vec3 nXnYpZ = Vec3(bounds.m_mins.x, bounds.m_mins.y, bounds.m_maxs.z);
	Vec3 nXpYnZ = Vec3(bounds.m_mins.x, bounds.m_maxs.y, bounds.m_mins.z);
	Vec3 nXpYpZ = Vec3(bounds.m_mins.x, bounds.m_maxs.y, bounds.m_maxs.z);
	Vec3 pXnYnZ = Vec3(bounds.m_maxs.x, bounds.m_mins.y, bounds.m_mins.z);
	Vec3 pXnYpZ = Vec3(bounds.m_maxs.x, bounds.m_mins.y, bounds.m_maxs.z);
	Vec3 pXpYnZ = Vec3(bounds.m_maxs.x, bounds.m_maxs.y, bounds.m_mins.z);
	Vec3 pXpYpZ = bounds.m_maxs;

	AddVertexForQuad3D(verts, indexes, pXnYnZ, pXpYnZ, pXpYpZ, pXnYpZ, color, UVs);
	AddVertexForQuad3D(verts, indexes, nXpYnZ, nXnYnZ, nXnYpZ, nXpYpZ, color, UVs);
	AddVertexForQuad3D(verts, indexes, pXpYnZ, nXpYnZ, nXpYpZ, pXpYpZ, color, UVs);
	AddVertexForQuad3D(verts, indexes, nXnYnZ, pXnYnZ, pXnYpZ, nXnYpZ, color, UVs);
	AddVertexForQuad3D(verts, indexes, nXnYpZ, pXnYpZ, pXpYpZ, nXpYpZ, color, UVs);
	AddVertexForQuad3D(verts, indexes, nXpYnZ, pXpYnZ, pXnYnZ, nXnYnZ, color, UVs);
}

//----------------------------------------------------------------------------------------------
void AddVertexForOBB3D(std::vector<Vertex>& verts, OBB3 const& bounds, Rgba8 const& color, AABB2 const& UVs) {
	Vec3 i = bounds.m_iBasisNormal * bounds.m_halfDimensions.x;
	Vec3 j = bounds.m_jBasisNormal * bounds.m_halfDimensions.y;
	Vec3 k = bounds.m_kBasisNormal * bounds.m_halfDimensions.z;
	Vec3 c = bounds.m_center;

	Vec3 nXnYnZ = c - i - j - k;
	Vec3 nXnYpZ = c - i - j + k;
	Vec3 nXpYnZ = c - i + j - k;
	Vec3 nXpYpZ = c - i + j + k;

	Vec3 pXnYnZ = c + i - j - k;
	Vec3 pXnYpZ = c + i - j + k;
	Vec3 pXpYnZ = c + i + j - k;
	Vec3 pXpYpZ = c + i + j + k;

	AddVertexForQuad3D(verts, pXnYnZ, pXpYnZ, pXpYpZ, pXnYpZ, color, UVs);
	AddVertexForQuad3D(verts, nXpYnZ, nXnYnZ, nXnYpZ, nXpYpZ, color, UVs);
	AddVertexForQuad3D(verts, pXpYnZ, nXpYnZ, nXpYpZ, pXpYpZ, color, UVs);
	AddVertexForQuad3D(verts, nXnYnZ, pXnYnZ, pXnYpZ, nXnYpZ, color, UVs);
	AddVertexForQuad3D(verts, nXnYpZ, pXnYpZ, pXpYpZ, nXpYpZ, color, UVs);
	AddVertexForQuad3D(verts, nXpYnZ, pXpYnZ, pXnYnZ, nXnYnZ, color, UVs);
}

//----------------------------------------------------------------------------------------------
void AddVertexForWireframeOBB3D(std::vector<Vertex>& verts, OBB3 const& bounds, float thickness, Rgba8 const& color, AABB2 const& UVs) {
	float t = thickness * 0.5f;
	Vec3 h = bounds.m_halfDimensions;
	Vec3 c = bounds.m_center;
	Vec3 i = bounds.m_iBasisNormal;
	Vec3 j = bounds.m_jBasisNormal;
	Vec3 k = bounds.m_kBasisNormal;

	Vec3 hX = Vec3(h.x + t, t, t);
	AddVertexForOBB3D(verts, OBB3(c - j * h.y - k * h.z, i, j, hX), color, UVs);
	AddVertexForOBB3D(verts, OBB3(c - j * h.y + k * h.z, i, j, hX), color, UVs);
	AddVertexForOBB3D(verts, OBB3(c + j * h.y - k * h.z, i, j, hX), color, UVs);
	AddVertexForOBB3D(verts, OBB3(c + j * h.y + k * h.z, i, j, hX), color, UVs);

	Vec3 hY = Vec3(t, h.y + t, t);
	AddVertexForOBB3D(verts, OBB3(c - i * h.x - k * h.z, i, j, hY), color, UVs);
	AddVertexForOBB3D(verts, OBB3(c - i * h.x + k * h.z, i, j, hY), color, UVs);
	AddVertexForOBB3D(verts, OBB3(c + i * h.x - k * h.z, i, j, hY), color, UVs);
	AddVertexForOBB3D(verts, OBB3(c + i * h.x + k * h.z, i, j, hY), color, UVs);

	Vec3 hZ = Vec3(t, t, h.z + t);
	AddVertexForOBB3D(verts, OBB3(c - i * h.x - j * h.y, i, j, hZ), color, UVs);
	AddVertexForOBB3D(verts, OBB3(c - i * h.x + j * h.y, i, j, hZ), color, UVs);
	AddVertexForOBB3D(verts, OBB3(c + i * h.x - j * h.y, i, j, hZ), color, UVs);
	AddVertexForOBB3D(verts, OBB3(c + i * h.x + j * h.y, i, j, hZ), color, UVs);
}

//----------------------------------------------------------------------------------------------
void AddVertexForOBB3D(std::vector<Vertex_TBN>& verts, std::vector<unsigned int>& indexes, OBB3 const& bounds, Rgba8 const& color, AABB2 const& UVs) {
	Vec3 i = bounds.m_iBasisNormal * bounds.m_halfDimensions.x;
	Vec3 j = bounds.m_jBasisNormal * bounds.m_halfDimensions.y;
	Vec3 k = bounds.m_kBasisNormal * bounds.m_halfDimensions.z;
	Vec3 c = bounds.m_center;

	Vec3 nXnYnZ = c - i - j - k;
	Vec3 nXnYpZ = c - i - j + k;
	Vec3 nXpYnZ = c - i + j - k;
	Vec3 nXpYpZ = c - i + j + k;

	Vec3 pXnYnZ = c + i - j - k;
	Vec3 pXnYpZ = c + i - j + k;
	Vec3 pXpYnZ = c + i + j - k;
	Vec3 pXpYpZ = c + i + j + k;

	AddVertexForQuad3D(verts, indexes, pXnYnZ, pXpYnZ, pXpYpZ, pXnYpZ, color, UVs);
	AddVertexForQuad3D(verts, indexes, nXpYnZ, nXnYnZ, nXnYpZ, nXpYpZ, color, UVs);
	AddVertexForQuad3D(verts, indexes, pXpYnZ, nXpYnZ, nXpYpZ, pXpYpZ, color, UVs);
	AddVertexForQuad3D(verts, indexes, nXnYnZ, pXnYnZ, pXnYpZ, nXnYpZ, color, UVs);
	AddVertexForQuad3D(verts, indexes, nXnYpZ, pXnYpZ, pXpYpZ, nXpYpZ, color, UVs);
	AddVertexForQuad3D(verts, indexes, nXpYnZ, pXpYnZ, pXnYnZ, nXnYnZ, color, UVs);
}

//----------------------------------------------------------------------------------------------
void AddVertexForWireframePlane3D(std::vector<Vertex>& verts, Plane3 const& plane, unsigned int xNum, unsigned int yNum, float gridSize, float thickness, Rgba8 const& color, AABB2 const& UVs) {
	Vec3 normal = plane.m_normal;

	Vec3 center = normal * plane.m_distance;

	Vec3 worldUp = (std::abs(normal.z) < 0.999f) ? Vec3(0.f, 0.f, 1.f) : Vec3(1.f, 0.f, 0.f);
	Vec3 iBasis = CrossProduct3D(worldUp, normal).GetNormalized();
	Vec3 jBasis = CrossProduct3D(normal, iBasis).GetNormalized();

	float startX = -static_cast<float>(xNum) * gridSize * 0.5f;
	float startY = -static_cast<float>(yNum) * gridSize * 0.5f;

	float lengthX = static_cast<float>(xNum) * gridSize;
	float lengthY = static_cast<float>(yNum) * gridSize;
	float t = thickness * 0.5f;

	for (unsigned int x = 0; x <= xNum; ++x) {
		float currentX = startX + static_cast<float>(x) * gridSize;
		Vec3 lineCenter = center + iBasis * currentX;

		OBB3 lineBox(lineCenter, iBasis, jBasis, Vec3(t, lengthY * 0.5f + t, t));
		AddVertexForOBB3D(verts, lineBox, color, UVs);
	}

	for (unsigned int y = 0; y <= yNum; ++y) {
		float currentY = startY + static_cast<float>(y) * gridSize;
		Vec3 lineCenter = center + jBasis * currentY;

		OBB3 lineBox(lineCenter, iBasis, jBasis, Vec3(lengthX * 0.5f + t, t, t));
		AddVertexForOBB3D(verts, lineBox, color, UVs);
	}
}

//----------------------------------------------------------------------------------------------
void AddVertexForSphere3D(std::vector<Vertex>& verts, Vec3 const& center, float radius, Rgba8 const& color, AABB2 const& Uvs, int numSlices, int numStacks, bool isReverseTriangle) {
	float pitchStep = 180.0f / (float)numStacks;
	float yawStep = 360.0f / (float)numSlices;

	for (int stackIdx = 0; stackIdx < numStacks; ++stackIdx) {
		float latStart = -90.0f + (float)stackIdx * pitchStep;
		float latEnd = latStart + pitchStep;

		for (int sliceIdx = 0; sliceIdx < numSlices; ++sliceIdx) {
			float lonStart = (float)sliceIdx * yawStep;
			float lonEnd = lonStart + yawStep;

			Vec3 posBL = center + Vec3::MakeFromPolarDegrees(latStart, lonStart, radius);
			Vec3 posBR = center + Vec3::MakeFromPolarDegrees(latStart, lonEnd, radius);
			Vec3 posTL = center + Vec3::MakeFromPolarDegrees(latEnd, lonStart, radius);
			Vec3 posTR = center + Vec3::MakeFromPolarDegrees(latEnd, lonEnd, radius);

			float uLeft = RangeMap((float)sliceIdx, 0.f, (float)numSlices, Uvs.m_mins.x, Uvs.m_maxs.x);
			float uRight = RangeMap((float)sliceIdx + 1, 0.f, (float)numSlices, Uvs.m_mins.x, Uvs.m_maxs.x);
			float vBot = RangeMap((float)stackIdx, 0.f, (float)numStacks, Uvs.m_mins.y, Uvs.m_maxs.y);
			float vTop = RangeMap((float)stackIdx + 1, 0.f, (float)numStacks, Uvs.m_mins.y, Uvs.m_maxs.y);

			if (!isReverseTriangle) {
				verts.push_back(Vertex(posBL, color, Vec2(uLeft, vBot)));
				verts.push_back(Vertex(posTR, color, Vec2(uRight, vTop)));
				verts.push_back(Vertex(posBR, color, Vec2(uRight, vBot)));

				verts.push_back(Vertex(posBL, color, Vec2(uLeft, vBot)));
				verts.push_back(Vertex(posTL, color, Vec2(uLeft, vTop)));
				verts.push_back(Vertex(posTR, color, Vec2(uRight, vTop)));
			}
			else {
				verts.push_back(Vertex(posBL, color, Vec2(uLeft, vBot)));
				verts.push_back(Vertex(posBR, color, Vec2(uRight, vBot)));
				verts.push_back(Vertex(posTR, color, Vec2(uRight, vTop)));

				verts.push_back(Vertex(posBL, color, Vec2(uLeft, vBot)));
				verts.push_back(Vertex(posTR, color, Vec2(uRight, vTop)));
				verts.push_back(Vertex(posTL, color, Vec2(uLeft, vTop)));
			}
		}
	}
}

//----------------------------------------------------------------------------------------------
void AddVertexForWireframeSphere3D(std::vector<Vertex>& verts, Vec3 const& center, float radius, float thickness,
	Rgba8 const& color, AABB2 const& Uvs, int numSlices, int numStacks) {

	float pitchStep = 180.0f / (float)numStacks;
	float yawStep = 360.0f / (float)numSlices;

	float lineRadius = thickness * 0.5f;
	int cylinderSlices = 3;

	for (int stackIdx = 1; stackIdx < numStacks; ++stackIdx) {
		float lat = -90.0f + (float)stackIdx * pitchStep;

		for (int sliceIdx = 0; sliceIdx < numSlices; ++sliceIdx) {
			float lonStart = (float)sliceIdx * yawStep;
			float lonEnd = (float)(sliceIdx + 1) * yawStep;

			Vec3 start = center + Vec3::MakeFromPolarDegrees(lat, lonStart, radius);
			Vec3 end = center + Vec3::MakeFromPolarDegrees(lat, lonEnd, radius);

			AddVertexForCylinder3D(verts, start, end, lineRadius, color, Uvs, cylinderSlices);
		}
	}

	for (int sliceIdx = 0; sliceIdx < numSlices; ++sliceIdx) {
		float lon = (float)sliceIdx * yawStep;

		for (int stackIdx = 0; stackIdx < numStacks; ++stackIdx) {
			float latStart = -90.0f + (float)stackIdx * pitchStep;
			float latEnd = latStart + pitchStep;

			Vec3 start = center + Vec3::MakeFromPolarDegrees(latStart, lon, radius);
			Vec3 end = center + Vec3::MakeFromPolarDegrees(latEnd, lon, radius);

			AddVertexForCylinder3D(verts, start, end, lineRadius, color, Uvs, cylinderSlices);
		}
	}
}

//----------------------------------------------------------------------------------------------
void AddVertexForSphere3D(std::vector<Vertex_TBN>& verts, std::vector<unsigned int>& indexes, Vec3 const& center, float radius,
	Rgba8 const& color, AABB2 const& Uvs, int numSlices, int numStacks, bool isReverseTriangle) {

	unsigned int baseIndex = (unsigned int)verts.size();

	for (int stackIdx = 0; stackIdx <= numStacks; ++stackIdx) {
		float lat = -90.0f + (float)stackIdx * (180.0f / (float)numStacks);
		float v = RangeMap((float)stackIdx, 0.f, (float)numStacks, Uvs.m_mins.y, Uvs.m_maxs.y);

		for (int sliceIdx = 0; sliceIdx <= numSlices; ++sliceIdx) {
			float lon = (float)sliceIdx * (360.0f / (float)numSlices);
			float u = RangeMap((float)sliceIdx, 0.f, (float)numSlices, Uvs.m_mins.x, Uvs.m_maxs.x);

			Vec3 localPos = Vec3::MakeFromPolarDegrees(lat, lon, radius);
			Vec3 worldPos = center + localPos;

			Vec3 normal = localPos.GetNormalized();

			Vec3 tangent = Vec3::MakeFromPolarDegrees(0.0f, lon + 90.0f, 1.0f);

			Vec3 bitangent = CrossProduct3D(normal, tangent).GetNormalized();

			verts.push_back(Vertex_TBN(worldPos, color, Vec2(u, v), tangent, bitangent, normal));
		}
	}

	int stride = numSlices + 1;

	for (int stackIdx = 0; stackIdx < numStacks; ++stackIdx) {
		for (int sliceIdx = 0; sliceIdx < numSlices; ++sliceIdx) {
			unsigned int botLeft = baseIndex + (stackIdx * stride) + sliceIdx;
			unsigned int botRight = botLeft + 1;
			unsigned int topLeft = botLeft + stride;
			unsigned int topRight = topLeft + 1;

			if (!isReverseTriangle) {
				indexes.push_back(botLeft);
				indexes.push_back(topLeft);
				indexes.push_back(topRight);

				indexes.push_back(botLeft);
				indexes.push_back(topRight);
				indexes.push_back(botRight);
			}
			else {
				indexes.push_back(botLeft);
				indexes.push_back(topRight);
				indexes.push_back(topLeft);

				indexes.push_back(botLeft);
				indexes.push_back(botRight);
				indexes.push_back(topRight);
			}
		}
	}
}

//----------------------------------------------------------------------------------------------
void AddVertexForWireframeCylinder3D(std::vector<Vertex>& verts, Vec3 const& start, Vec3 const& end, float radius, float thickness, Rgba8 const& color, AABB2 const& UVs, int numSlices) {
	Vec3 fwd = (end - start).GetNormalized();

	Vec3 worldUp = (abs(fwd.z) < 0.9999f) ? Vec3(0.f, 0.f, 1.f) : Vec3(1.f, 0.f, 0.f);
	Vec3 right = CrossProduct3D(worldUp, fwd).GetNormalized();
	Vec3 up = CrossProduct3D(fwd, right).GetNormalized();

	float lineRadius = thickness * 0.5f;
	int cylinderSlices = 3;

	for (int sliceIdx = 0; sliceIdx < numSlices; ++sliceIdx) {
		float angleStart = (float)sliceIdx * 360.f / (float)numSlices;
		float angleEnd = ((float)(sliceIdx + 1)) * 360.f / (float)numSlices;

		float cosStart = CosDegrees(angleStart);
		float sinStart = SinDegrees(angleStart);
		float cosEnd = CosDegrees(angleEnd);
		float sinEnd = SinDegrees(angleEnd);

		Vec3 offsetStart = (right * cosStart + up * sinStart) * radius;
		Vec3 offsetEnd = (right * cosEnd + up * sinEnd) * radius;

		Vec3 posBotStart = start + offsetStart;
		Vec3 posBotEnd = start + offsetEnd;

		Vec3 posTopStart = end + offsetStart;
		Vec3 posTopEnd = end + offsetEnd;

		AddVertexForCylinder3D(verts, posBotStart, posBotEnd, lineRadius, color, UVs, cylinderSlices);

		AddVertexForCylinder3D(verts, posTopStart, posTopEnd, lineRadius, color, UVs, cylinderSlices);

		AddVertexForCylinder3D(verts, posBotStart, posTopStart, lineRadius, color, UVs, cylinderSlices);
	}
}

//----------------------------------------------------------------------------------------------
void AddVertexForCylinder3D(std::vector<Vertex_TBN>& verts, std::vector<unsigned int>& indexes, Vec3 const& start, Vec3 const& end, float radius, Rgba8 const& color, AABB2 const& UVs, int numSlices) {
	Vec3 fwd = (end - start).GetNormalized();
	Vec3 worldUp = (abs(fwd.z) < 0.9999f) ? Vec3(0.f, 0.f, 1.f) : Vec3(1.f, 0.f, 0.f);
	Vec3 right = CrossProduct3D(worldUp, fwd).GetNormalized();
	Vec3 up = CrossProduct3D(fwd, right).GetNormalized();

	Vec3 bottomNormal = -fwd;
	Vec3 bottomTangent = -right;
	Vec3 bottomBitangent = up;

	Vec3 topNormal = fwd;
	Vec3 topTangent = right;
	Vec3 topBitangent = up;

	unsigned int startIndex = (unsigned int)verts.size();

	unsigned int botCenterIdx = startIndex;
	unsigned int topCenterIdx = startIndex + 1;
	verts.push_back(Vertex_TBN(start, color, Vec2(0.5f, 0.5f), bottomTangent, bottomBitangent, bottomNormal));
	verts.push_back(Vertex_TBN(end, color, Vec2(0.5f, 0.5f), topTangent, topBitangent, topNormal));

	unsigned int ringBaseIdx = startIndex + 2;

	for (int i = 0; i <= numSlices; ++i) {
		float angle = (float)i * 360.f / (float)numSlices;
		float cosA = CosDegrees(angle);
		float sinA = SinDegrees(angle);

		Vec3 dir = right * cosA + up * sinA;
		Vec3 posBottom = start + dir * radius;
		Vec3 posTop = end + dir * radius;

		Vec3 sideNormal = dir;
		Vec3 sideTangent = -right * sinA + up * cosA;
		Vec3 sideBitangent = fwd;
		float sideU = RangeMap((float)i, 0.f, (float)numSlices, UVs.m_mins.x, UVs.m_maxs.x);

		verts.push_back(Vertex_TBN(posBottom, color, Vec2(sideU, UVs.m_mins.y), sideTangent, sideBitangent, sideNormal));
		verts.push_back(Vertex_TBN(posTop, color, Vec2(sideU, UVs.m_maxs.y), sideTangent, sideBitangent, sideNormal));

		float capBotU = 0.5f - 0.5f * cosA;
		float capTopU = 0.5f + 0.5f * cosA;
		float capV = 0.5f + 0.5f * sinA;

		verts.push_back(Vertex_TBN(posBottom, color, Vec2(capBotU, capV), bottomTangent, bottomBitangent, bottomNormal));
		verts.push_back(Vertex_TBN(posTop, color, Vec2(capTopU, capV), topTangent, topBitangent, topNormal));

		if (i < numSlices) {
			unsigned int curSliceBase = ringBaseIdx + (i * 4);
			unsigned int nextSliceBase = ringBaseIdx + ((i + 1) * 4);

			unsigned int sideBL = curSliceBase + 0;  
			unsigned int sideTL = curSliceBase + 1;  
			unsigned int capBL = curSliceBase + 2; 
			unsigned int capTL = curSliceBase + 3;  

			unsigned int sideBR = nextSliceBase + 0;  
			unsigned int sideTR = nextSliceBase + 1; 
			unsigned int capBR = nextSliceBase + 2; 
			unsigned int capTR = nextSliceBase + 3;

			indexes.push_back(sideBL);
			indexes.push_back(sideTR);
			indexes.push_back(sideBR);

			indexes.push_back(sideBL);
			indexes.push_back(sideTL);
			indexes.push_back(sideTR);

			indexes.push_back(capBL);
			indexes.push_back(capBR);
			indexes.push_back(botCenterIdx);

			indexes.push_back(capTR);
			indexes.push_back(capTL);
			indexes.push_back(topCenterIdx);
		}
	}
}

//----------------------------------------------------------------------------------------------
void AddVertexForCylinder3D(std::vector<Vertex>& verts, Vec3 const& start, Vec3 const& end, float radius, Rgba8 const& color, AABB2 const& UVs, int numSlices) {
	Vec3 fwd = (end - start).GetNormalized();

	Vec3 worldUp = (abs(fwd.z) < 0.9999f) ? Vec3(0.f, 0.f, 1.f) : Vec3(1.f, 0.f, 0.f);
	Vec3 right = CrossProduct3D(worldUp, fwd).GetNormalized();
	Vec3 up = CrossProduct3D(fwd, right).GetNormalized();

	for (int sliceIdx = 0; sliceIdx < numSlices; ++sliceIdx) {
		float angleStart = (float)sliceIdx * 360.f / (float)numSlices;
		float angleEnd = ((float)(sliceIdx + 1)) * 360.f / (float)numSlices;

		float cosStart = CosDegrees(angleStart);
		float sinStart = SinDegrees(angleStart);
		float cosEnd = CosDegrees(angleEnd);
		float sinEnd = SinDegrees(angleEnd);

		Vec3 offsetStart = (right * cosStart + up * sinStart) * radius;
		Vec3 offsetEnd = (right * cosEnd + up * sinEnd) * radius;

		Vec3 posBL = start + offsetStart;
		Vec3 posBR = start + offsetEnd;
		Vec3 posTL = end + offsetStart;
		Vec3 posTR = end + offsetEnd;

		float uLeft = RangeMap((float)sliceIdx, 0.f, (float)numSlices, UVs.m_mins.x, UVs.m_maxs.x);
		float uRight = RangeMap((float)sliceIdx + 1, 0.f, (float)numSlices, UVs.m_mins.x, UVs.m_maxs.x);
		float vBot = UVs.m_mins.y;
		float vTop = UVs.m_maxs.y;

		verts.push_back(Vertex(posBL, color, Vec2(uLeft, vBot)));
		verts.push_back(Vertex(posTR, color, Vec2(uRight, vTop)));
		verts.push_back(Vertex(posBR, color, Vec2(uRight, vBot)));

		verts.push_back(Vertex(posBL, color, Vec2(uLeft, vBot)));
		verts.push_back(Vertex(posTL, color, Vec2(uLeft, vTop)));
		verts.push_back(Vertex(posTR, color, Vec2(uRight, vTop)));

		float uLeft_circle = 0.5f + 0.5f * cosStart;
		float vLeft_circle = 0.5f + 0.5f * sinStart;
		float uRight_circle = 0.5f + 0.5f * cosEnd;
		float vRight_circle = 0.5f + 0.5f * sinEnd;

		float uLeft_circle_bottom = 0.5f - 0.5f * cosStart;
		float uRight_circle_bottom = 0.5f - 0.5f * cosEnd;

		verts.push_back(Vertex(posBL, color, Vec2(uLeft_circle_bottom, vLeft_circle)));
		verts.push_back(Vertex(posBR, color, Vec2(uRight_circle_bottom, vRight_circle)));
		verts.push_back(Vertex(start, color, Vec2(0.5f, 0.5f)));

		verts.push_back(Vertex(posTR, color, Vec2(uRight_circle, vRight_circle)));
		verts.push_back(Vertex(posTL, color, Vec2(uLeft_circle, vLeft_circle)));
		verts.push_back(Vertex(end, color, Vec2(0.5f, 0.5f)));
	}
}

//----------------------------------------------------------------------------------------------
void AddVertexForSector3D(std::vector<Vertex>& verts, Vec3 const& center, Vec3 const& forwardNormal, float radius, float apertureDegrees, float height, Rgba8 const& color, AABB2 const& UVs, int numSlices) {
	Vec3 axisX = forwardNormal.GetNormalized();
	Vec3 worldUp = (abs(axisX.z) < 0.999f) ? Vec3(0.f, 0.f, 1.f) : Vec3(1.f, 0.f, 0.f);
	Vec3 axisY = CrossProduct3D(worldUp, axisX).GetNormalized();
	Vec3 axisZ = CrossProduct3D(axisX, axisY).GetNormalized();

	float halfAperture = apertureDegrees * 0.5f;
	float angleStep = apertureDegrees / (float)numSlices;
	float halfHeight = height * 0.5f;

	Vec3 topCenter = center + axisZ * halfHeight;
	Vec3 botCenter = center - axisZ * halfHeight;

	float uCenter = (UVs.m_mins.x + UVs.m_maxs.x) * 0.5f;
	float vCenter = (UVs.m_mins.y + UVs.m_maxs.y) * 0.5f;

	for (int sliceIdx = 0; sliceIdx < numSlices; ++sliceIdx) {
		float angleStart = -halfAperture + (float)sliceIdx * angleStep;
		float angleEnd = -halfAperture + (float)(sliceIdx + 1) * angleStep;

		Vec3 offsetStart = (axisX * CosDegrees(angleStart) + axisY * SinDegrees(angleStart)) * radius;
		Vec3 offsetEnd = (axisX * CosDegrees(angleEnd) + axisY * SinDegrees(angleEnd)) * radius;

		Vec3 topStart = topCenter + offsetStart;
		Vec3 topEnd = topCenter + offsetEnd;
		Vec3 botStart = botCenter + offsetStart;
		Vec3 botEnd = botCenter + offsetEnd;

		float uStart = RangeMap((float)sliceIdx, 0.f, (float)numSlices, UVs.m_mins.x, UVs.m_maxs.x);
		float uEnd = RangeMap((float)sliceIdx + 1, 0.f, (float)numSlices, UVs.m_mins.x, UVs.m_maxs.x);
		float vTop = UVs.m_maxs.y;
		float vBot = UVs.m_mins.y;

		verts.push_back(Vertex(topCenter, color, Vec2(uCenter, vCenter)));
		verts.push_back(Vertex(topStart, color, Vec2(uStart, vTop)));
		verts.push_back(Vertex(topEnd, color, Vec2(uEnd, vTop)));

		verts.push_back(Vertex(botCenter, color, Vec2(uCenter, vCenter)));
		verts.push_back(Vertex(botEnd, color, Vec2(uEnd, vBot)));
		verts.push_back(Vertex(botStart, color, Vec2(uStart, vBot)));

		AddVertexForQuad3D(verts, botEnd, botStart, topStart, topEnd, color, UVs);

		if (sliceIdx == 0) {
			AddVertexForQuad3D(verts, botStart, botCenter, topCenter, topStart, color, UVs);
		}
		if (sliceIdx == numSlices - 1) {
			AddVertexForQuad3D(verts, botCenter, botEnd, topEnd, topCenter, color, UVs);
		}
	}
}

//----------------------------------------------------------------------------------------------
void AddVertexForWireframeSector3D(std::vector<Vertex>& verts, Vec3 const& center, Vec3 const& forwardNormal, float radius, float apertureDegrees, float height, float thickness, Rgba8 const& color, AABB2 const& UVs, int numSlices) {
	Vec3 axisX = forwardNormal.GetNormalized();
	Vec3 worldUp = (abs(axisX.z) < 0.999f) ? Vec3(0.f, 0.f, 1.f) : Vec3(1.f, 0.f, 0.f);
	Vec3 axisY = CrossProduct3D(worldUp, axisX).GetNormalized();
	Vec3 axisZ = CrossProduct3D(axisX, axisY).GetNormalized();

	float halfHeight = height * 0.5f;
	Vec3 topCenter = center + axisZ * halfHeight;
	Vec3 botCenter = center - axisZ * halfHeight;

	float lineRadius = thickness * 0.5f;
	int cylinderSlices = 3;

	float halfAperture = apertureDegrees * 0.5f;
	float angleStep = apertureDegrees / (float)numSlices;

	AddVertexForCylinder3D(verts, botCenter, topCenter, lineRadius, color, UVs, cylinderSlices);

	for (int sliceIdx = 0; sliceIdx < numSlices; ++sliceIdx) {
		float angleStart = -halfAperture + (float)sliceIdx * angleStep;
		float angleEnd = -halfAperture + (float)(sliceIdx + 1) * angleStep;

		Vec3 offsetStart = (axisX * CosDegrees(angleStart) + axisY * SinDegrees(angleStart)) * radius;
		Vec3 offsetEnd = (axisX * CosDegrees(angleEnd) + axisY * SinDegrees(angleEnd)) * radius;

		Vec3 topStart = topCenter + offsetStart;
		Vec3 topEnd = topCenter + offsetEnd;
		Vec3 botStart = botCenter + offsetStart;
		Vec3 botEnd = botCenter + offsetEnd;

		AddVertexForCylinder3D(verts, topStart, topEnd, lineRadius, color, UVs, cylinderSlices);
		AddVertexForCylinder3D(verts, botStart, botEnd, lineRadius, color, UVs, cylinderSlices);

		AddVertexForCylinder3D(verts, botStart, topStart, lineRadius, color, UVs, cylinderSlices);

		AddVertexForCylinder3D(verts, topCenter, topStart, lineRadius, color, UVs, cylinderSlices);
		AddVertexForCylinder3D(verts, botCenter, botStart, lineRadius, color, UVs, cylinderSlices);

		if (sliceIdx == numSlices - 1) {
			AddVertexForCylinder3D(verts, botEnd, topEnd, lineRadius, color, UVs, cylinderSlices);
			AddVertexForCylinder3D(verts, topCenter, topEnd, lineRadius, color, UVs, cylinderSlices);
			AddVertexForCylinder3D(verts, botCenter, botEnd, lineRadius, color, UVs, cylinderSlices);
		}
	}
}


//----------------------------------------------------------------------------------------------
void AddVertexForWireframeCone3D(std::vector<Vertex>& verts, Vec3 const& start, Vec3 const& end, float radius, float thickness, Rgba8 const& color, AABB2 const& UVs, int numSlices) {
	Vec3 fwd = (end - start).GetNormalized();

	Vec3 worldUp = (abs(fwd.z) < 0.9999f) ? Vec3(0.f, 0.f, 1.f) : Vec3(1.f, 0.f, 0.f);
	Vec3 right = CrossProduct3D(worldUp, fwd).GetNormalized();
	Vec3 up = CrossProduct3D(fwd, right).GetNormalized();

	float lineRadius = thickness * 0.5f;
	int cylinderSlices = 3;

	for (int sliceIdx = 0; sliceIdx < numSlices; ++sliceIdx) {
		float angleStart = (float)sliceIdx * 360.f / (float)numSlices;
		float angleEnd = ((float)(sliceIdx + 1)) * 360.f / (float)numSlices;

		float cosStart = CosDegrees(angleStart);
		float sinStart = SinDegrees(angleStart);
		float cosEnd = CosDegrees(angleEnd);
		float sinEnd = SinDegrees(angleEnd);

		Vec3 offsetStart = (right * cosStart + up * sinStart) * radius;
		Vec3 offsetEnd = (right * cosEnd + up * sinEnd) * radius;

		Vec3 posBotStart = start + offsetStart;
		Vec3 posBotEnd = start + offsetEnd;

		AddVertexForCylinder3D(verts, posBotStart, posBotEnd, lineRadius, color, UVs, cylinderSlices);
		AddVertexForCylinder3D(verts, posBotStart, end, lineRadius, color, UVs, cylinderSlices);
	}
}

//----------------------------------------------------------------------------------------------
void AddVertexForCone3D(std::vector<Vertex>& verts, Vec3 const& start, Vec3 const& end, float radius, Rgba8 const& color, AABB2 const& UVs, int numSlices) {
	Vec3 fwd = (end - start).GetNormalized();

	Vec3 worldUp = (abs(fwd.z) < 0.999f) ? Vec3(0.f, 0.f, 1.f) : Vec3(1.f, 0.f, 0.f);
	Vec3 right = CrossProduct3D(worldUp, fwd).GetNormalized();
	Vec3 up = CrossProduct3D(fwd, right).GetNormalized();

	for (int sliceIdx = 0; sliceIdx < numSlices; ++sliceIdx) {
		float angleStart = (float)sliceIdx * 360.f / (float)numSlices;
		float angleEnd = ((float)sliceIdx + 1) * 360.f / (float)numSlices;

		float cosStart = CosDegrees(angleStart);
		float sinStart = SinDegrees(angleStart);
		float cosEnd = CosDegrees(angleEnd);
		float sinEnd = SinDegrees(angleEnd);

		Vec3 offsetStart = (right * cosStart + up * sinStart) * radius;
		Vec3 offsetEnd = (right * cosEnd + up * sinEnd) * radius;

		Vec3 posBL = start + offsetStart;
		Vec3 posBR = start + offsetEnd;

		float uLeft = RangeMap((float)sliceIdx, 0.f, (float)numSlices, UVs.m_mins.x, UVs.m_maxs.x);
		float uRight = RangeMap((float)sliceIdx + 1, 0.f, (float)numSlices, UVs.m_mins.x, UVs.m_maxs.x);
		float vBot = UVs.m_mins.y;
		float vTop = UVs.m_maxs.y;

		verts.push_back(Vertex(posBL, color, Vec2(uLeft, vBot)));
		verts.push_back(Vertex(end, color, Vec2((uLeft + uRight) * 0.5f, vTop)));
		verts.push_back(Vertex(posBR, color, Vec2(uRight, vBot)));

		float uLeft_circle = 0.5f + 0.5f * cosStart;
		float vLeft_circle = 0.5f + 0.5f * sinStart;
		float uRight_circle = 0.5f + 0.5f * cosEnd;
		float vRight_circle = 0.5f + 0.5f * sinEnd;

		verts.push_back(Vertex(posBL, color, Vec2(uLeft_circle, vLeft_circle)));
		verts.push_back(Vertex(posBR, color, Vec2(uRight_circle, vRight_circle)));
		verts.push_back(Vertex(start, color, Vec2(0.5f, 0.5f)));
	}
}

//----------------------------------------------------------------------------------------------
void AddVertexForArrow3D(std::vector<Vertex>& verts, Vec3 const& start, Vec3 const& end, float radius, Rgba8 const& color, int numSlices) {
	const float MIN_LENGTH = 0.0001f;

	Vec3 dir = end - start;
	float length = dir.GetLength();

	if (length < MIN_LENGTH)
		return;

	Vec3 axis = dir / length;

	float idealHeadLength = radius * 2.0f;
	float idealHeadRadius = radius;
	float shaftRadius = radius * 0.4f;

	if (length < idealHeadLength)
	{
		float scale = length / idealHeadLength;
		float scaledHeadRadius = idealHeadRadius * scale;

		AddVertexForCone3D(
			verts,
			start,
			end,
			scaledHeadRadius,
			color,
			AABB2::ZERO_TO_ONE,
			numSlices);

		return;
	}

	float headLength = idealHeadLength;
	float headRadius = idealHeadRadius;
	float shaftLength = length - headLength;

	Vec3 shaftEnd = start + axis * shaftLength;
	int slices = numSlices;

	if (length < radius * 4.f)
		slices = 6 > numSlices * 0.5f ? 6 : (int)(numSlices * 0.5f);

	AddVertexForCylinder3D(
		verts,
		start,
		shaftEnd,
		shaftRadius,
		color,
		AABB2::ZERO_TO_ONE,
		slices);

	AddVertexForCone3D(
		verts,
		shaftEnd,
		end,
		headRadius,
		color,
		AABB2::ZERO_TO_ONE,
		slices);
}