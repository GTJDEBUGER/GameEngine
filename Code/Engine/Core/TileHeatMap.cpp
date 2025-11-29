#include "Engine/Core/TileHeatMap.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Math/MathUtils.hpp"

//-----------------------------------------------------------------------------------------------
TileHeatMap::TileHeatMap(IntVec2 const& dimentions) : m_dimentions(dimentions) {
	m_numTiles = m_dimentions.x * m_dimentions.y;
	m_values = new float[m_numTiles];
	SetAllValues(0);
}

//-----------------------------------------------------------------------------------------------
TileHeatMap::~TileHeatMap() {
	delete[] m_values;
}

//-----------------------------------------------------------------------------------------------
void TileHeatMap::SetAllValues(float newValue) {
	for (int i = 0; i < m_numTiles; i++) {
		m_values[i] = newValue;
	}
}

//-----------------------------------------------------------------------------------------------
void TileHeatMap::SetValueAt(IntVec2 valuePos, float newValue) {
	GUARANTEE_OR_DIE(valuePos.x<m_dimentions.x && valuePos.y < m_dimentions.y && 
			         valuePos.x >-1 && valuePos.y > -1, "Try set heat map pos out of range");
	m_values[valuePos.x + valuePos.y * m_dimentions.x] = newValue;
}

//-----------------------------------------------------------------------------------------------
float TileHeatMap::GetValueAt(IntVec2 valuePos) {
	GUARANTEE_OR_DIE(valuePos.x<m_dimentions.x && valuePos.y < m_dimentions.y &&
		valuePos.x >-1 && valuePos.y > -1, "Try get heat map pos out of range");
	return m_values[valuePos.x + valuePos.y * m_dimentions.x];
}

//-----------------------------------------------------------------------------------------------
float TileHeatMap::GetMaxValueNotEqualSpecial(float specialValue) {
	float maxVal = m_values[0];
	for (int i = 1; i < m_numTiles; i++) {
		if (m_values[i] != specialValue && m_values[i] > maxVal) {
			maxVal = m_values[i];
		}
	}
	return maxVal;
}

//-----------------------------------------------------------------------------------------------
void TileHeatMap::ChangeValueAt(IntVec2 valuePos, float deltaVal) {
	GUARANTEE_OR_DIE(valuePos.x<m_dimentions.x && valuePos.y < m_dimentions.y &&
		valuePos.x >-1 && valuePos.y > -1, "Try change heat map pos out of range");
	m_values[valuePos.x + valuePos.y * m_dimentions.x] += deltaVal;
}

//-----------------------------------------------------------------------------------------------
void TileHeatMap::AddVertsForDebugDraw(
	std::vector<Vertex>& verts,
	AABB2 totalBounds,
	FloatRange valueRange,
	Rgba8 lowColor,
	Rgba8 highColor,
	float specialValue,
	Rgba8 specialColor)
{
	float tileSizeX = (totalBounds.m_maxs.x - totalBounds.m_mins.x) / static_cast<float>(m_dimentions.x);
	float tileSizeY = (totalBounds.m_maxs.y - totalBounds.m_mins.y) / static_cast<float>(m_dimentions.y);
	float orthoWeight = 0.5f;
	float cornorWeight = 1.f;

	for (int i = 0; i < m_numTiles; i++) {
		int tileX = i % m_dimentions.x;
		int tileY = i / m_dimentions.x;
		float curTileVal = GetValueAt(IntVec2(tileX, tileY));
		Rgba8 curTileColor = Interpolate(lowColor, highColor, valueRange.GetClampedFraction(curTileVal));

		Vertex downLeft(
			Vec3(totalBounds.m_mins.x + tileX * tileSizeX, totalBounds.m_mins.y + tileY * tileSizeY, 0.f),
			curTileVal == specialValue ? specialColor : curTileColor,
			Vec2(0, 0)
		);
		Vertex topLeft(
			Vec3(totalBounds.m_mins.x + tileX * tileSizeX, totalBounds.m_mins.y + (tileY + 1) * tileSizeY, 0.f),
			curTileVal == specialValue ? specialColor : curTileColor,
			Vec2(0, 0)
		);
		Vertex topRight(
			Vec3(totalBounds.m_mins.x + (tileX + 1) * tileSizeX, totalBounds.m_mins.y + (tileY + 1) * tileSizeY, 0.f),
			curTileVal == specialValue ? specialColor : curTileColor,
			Vec2(0, 0)
		);
		Vertex downRight(
			Vec3(totalBounds.m_mins.x + (tileX + 1) * tileSizeX, totalBounds.m_mins.y + tileY * tileSizeY, 0.f),
			curTileVal == specialValue ? specialColor : curTileColor,
			Vec2(0, 0)
		);

		verts.push_back(downLeft);
		verts.push_back(topLeft);
		verts.push_back(topRight);

		verts.push_back(downLeft);
		verts.push_back(topRight);
		verts.push_back(downRight);
	}
}