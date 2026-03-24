#pragma once
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/IntVec2.hpp"
#include <string>
#include <vector>

//-----------------------------------------------------------------------------------------------
class Image {
public:
	Image();
	~Image();
	Image(char const* imageFilePath);
	Image(IntVec2 size, Rgba8 color);

	std::string const& GetImageFilePath() const;
	IntVec2            GetDimentions() const;
	Rgba8              GetTexelColor(IntVec2 const& texelCoords) const;
	Rgba8              GetTexelColor(int x, int y) const;
	void               SetTexelColor(IntVec2 const& texelCoords, Rgba8 const& newColor);
	const void*        GetRawData() const;
private:
	std::string        m_imageFilePath;
	IntVec2            m_dimentions = IntVec2(0,0);
	std::vector<Rgba8> m_rgbaTexels;
};