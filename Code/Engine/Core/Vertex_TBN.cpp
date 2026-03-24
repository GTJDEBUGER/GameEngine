#include "Vertex_TBN.hpp"

//-----------------------------------------------------------------------------------------------
Vertex_TBN::Vertex_TBN(
	Vec3 const& position,
	Rgba8 const& color,
	Vec2 const& uvTexCoords,
	Vec3 const& tangent,
	Vec3 const& bitangent,
	Vec3 const& normal
) : 
m_position(position)
, m_color(color)
, m_uvTexCoords(uvTexCoords)
, m_tangent(tangent)
, m_bitangent(bitangent)
, m_normal(normal)
{
}

//-----------------------------------------------------------------------------------------------
Vertex_TBN::Vertex_TBN(
	float posX, float posY, float posZ,
	unsigned char r, unsigned char g, unsigned char b, unsigned char a,
	float uvX, float uvY,
	float tanX, float tanY, float tanZ,
	float bitanX, float bitanY, float bitanZ,
	float normX, float normY, float normZ
) : 
m_position(posX, posY, posZ)
, m_color(r, g, b, a)
, m_uvTexCoords(uvX, uvY)
, m_tangent(tanX, tanY, tanZ)
, m_bitangent(bitanX, bitanY, bitanZ)
, m_normal(normX, normY, normZ)
{
}