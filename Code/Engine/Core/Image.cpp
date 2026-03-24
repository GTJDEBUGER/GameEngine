#include "Engine/Core/Image.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/StringUtils.hpp"
#define STB_IMAGE_IMPLEMENTATION
#include "ThirdParty/stb/stb_image.h"

//-----------------------------------------------------------------------------------------------
Image::Image() {
}

//-----------------------------------------------------------------------------------------------
Image::~Image() {
}

//-----------------------------------------------------------------------------------------------
Image::Image(char const* imageFilePath) : m_imageFilePath(imageFilePath) {
	int numComponents = 0;
	stbi_set_flip_vertically_on_load(1);
	unsigned char* imageDataBytes = stbi_load(imageFilePath, &m_dimentions.x, &m_dimentions.y, &numComponents, 0);
	GUARANTEE_OR_DIE(imageDataBytes != nullptr, Stringf("failed to load image at %s", imageFilePath));
	int numTexels = m_dimentions.x * m_dimentions.y;
	m_rgbaTexels.resize(numTexels);

	for (int texelIndex = 0; texelIndex < numTexels; texelIndex++) {
		Rgba8& texel = m_rgbaTexels[texelIndex];
		texel.r = imageDataBytes[texelIndex * numComponents + 0];
		texel.g = imageDataBytes[texelIndex * numComponents + 1];
		texel.b = imageDataBytes[texelIndex * numComponents + 2];
		texel.a = (numComponents==3) ? 255 : imageDataBytes[texelIndex * numComponents + 3];
	}

	stbi_image_free(imageDataBytes);
}

//----------------------------------------------------------------------------------------------
Image::Image(IntVec2 size, Rgba8 color) : m_dimentions(size) {
	int numTexels = m_dimentions.x * m_dimentions.y;
	m_rgbaTexels.resize(numTexels, color);
}

//-----------------------------------------------------------------------------------------------
std::string const& Image::GetImageFilePath() const {
	return m_imageFilePath;
}

//-----------------------------------------------------------------------------------------------
IntVec2 Image::GetDimentions() const {
	return m_dimentions;
}

//-----------------------------------------------------------------------------------------------
Rgba8 Image::GetTexelColor(IntVec2 const& texelCoords) const {
	GUARANTEE_OR_DIE(texelCoords.x<m_dimentions.x && texelCoords.y < m_dimentions.y &&
		texelCoords.x >-1 && texelCoords.y > -1, "Try get texel color out of range");
	return m_rgbaTexels[texelCoords.x + texelCoords.y * m_dimentions.x];
}

//-----------------------------------------------------------------------------------------------
Rgba8 Image::GetTexelColor(int x, int y) const {
	return GetTexelColor(IntVec2(x, y));
}

//-----------------------------------------------------------------------------------------------
void Image::SetTexelColor(IntVec2 const& texelCoords, Rgba8 const& newColor) {
	GUARANTEE_OR_DIE(texelCoords.x<m_dimentions.x && texelCoords.y < m_dimentions.y &&
		texelCoords.x >-1 && texelCoords.y > -1, "Try set texel color out of range");
	m_rgbaTexels[texelCoords.x + texelCoords.y * m_dimentions.x] = newColor;
}

//-----------------------------------------------------------------------------------------------
const void* Image::GetRawData() const {
	return (const void*)m_rgbaTexels.data();
}