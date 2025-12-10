#pragma once
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Math/FloatRange.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/AABB2.hpp"
#include <vector>

//-----------------------------------------------------------------------------------------------
class TileHeatMap {
public:
	TileHeatMap(IntVec2 const& dimentions);
	~TileHeatMap();

	void SetAllValues(float newValue);
	void SetValueAt(IntVec2 valuePos, float newValue);
	float GetValueAt(IntVec2 valuePos);
	float GetMaxValueNotEqualSpecial(float specialValue);
	void ChangeValueAt(IntVec2 valuePos, float deltaVal);
	void AddVertsForDebugDraw(
		std::vector<Vertex>& verts,
		AABB2 totalBounds,
		FloatRange valueRange,
		Rgba8 lowColor,
		Rgba8 highColor,
		float specialValue,
		Rgba8 specialColor
	);
	void GeneratePath(std::vector<IntVec2>& path, IntVec2 startCoords, IntVec2 endCoords, float specialValue);

public:
	IntVec2 m_dimentions;
	int     m_numTiles;
	float*  m_values;
};