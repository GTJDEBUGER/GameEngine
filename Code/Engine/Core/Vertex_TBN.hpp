#pragma once
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Core/Rgba8.hpp"

//-----------------------------------------------------------------------------------------------
struct Vertex_TBN
{
public:
	Vec3 m_position;
	Rgba8 m_color;
	Vec2 m_uvTexCoords;
	Vec3 m_tangent;
	Vec3 m_bitangent;
	Vec3 m_normal;

public:
	~Vertex_TBN() {};
	Vertex_TBN() {};
	explicit Vertex_TBN(
		Vec3 const& position,
		Rgba8 const& color,
		Vec2 const& uvTexCoords,
		Vec3 const& tangent,
		Vec3 const& bitangent,
		Vec3 const& normal
	);
	explicit Vertex_TBN(
		float posX, float posY, float posZ,
		unsigned char r, unsigned char g, unsigned char b, unsigned char a,
		float uvX, float uvY,
		float tanX, float tanY, float tanZ,
		float bitanX, float bitanY, float bitanZ,
		float normX, float normY, float normZ
	);
};