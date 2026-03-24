#include "Engine/Core/Rgba8.hpp"
#include "Engine/Core/StringUtils.hpp"

//-----------------------------------------------------------------------------------------------
Rgba8::Rgba8(unsigned char redByte, unsigned char greenByte, unsigned char blueByte, unsigned char alphaByte /*= 255*/) // explicit constructor (from r, g, b, a)
	: r(redByte)
	, g(greenByte)
	, b(blueByte)
	, a(alphaByte)
{
}

//-----------------------------------------------------------------------------------------------
void Rgba8::SetFromText(char const* text) {
	Strings splitedStrings = SplitStringOnDelimiter(text, ',');
	if (splitedStrings.size() == 4) {
		r = static_cast<unsigned char>(std::atoi(splitedStrings[0].data()));
		g = static_cast<unsigned char>(std::atoi(splitedStrings[1].data()));
		b = static_cast<unsigned char>(std::atoi(splitedStrings[2].data()));
		a = static_cast<unsigned char>(std::atoi(splitedStrings[3].data()));
	}
	else if (splitedStrings.size() == 3) {
		r = static_cast<unsigned char>(std::atoi(splitedStrings[0].data()));
		g = static_cast<unsigned char>(std::atoi(splitedStrings[1].data()));
		b = static_cast<unsigned char>(std::atoi(splitedStrings[2].data()));
		a = 255;
	}
}

//-----------------------------------------------------------------------------------------------
void Rgba8::GetAsFloats(float* colorAsFloats) const {
	colorAsFloats[0] = static_cast<float>(r) / 255.f;
	colorAsFloats[1] = static_cast<float>(g) / 255.f;
	colorAsFloats[2] = static_cast<float>(b) / 255.f;
	colorAsFloats[3] = static_cast<float>(a) / 255.f;
}

//-----------------------------------------------------------------------------------------------
Rgba8 const Rgba8::Blend3Color(Rgba8 color1, Rgba8 color2, Rgba8 color3) {
	float newR = static_cast<float>(color1.r) + static_cast<float>(color2.r) + static_cast<float>(color3.r);
	float newG = static_cast<float>(color1.g) + static_cast<float>(color2.g) + static_cast<float>(color3.g);
	float newB = static_cast<float>(color1.b) + static_cast<float>(color2.b) + static_cast<float>(color3.b);
	float newA = static_cast<float>(color1.a) + static_cast<float>(color2.a) + static_cast<float>(color3.a);
	return Rgba8(
		static_cast<unsigned char>(newR * 0.333333f),
		static_cast<unsigned char>(newG * 0.333333f),
		static_cast<unsigned char>(newB * 0.333333f),
		static_cast<unsigned char>(newA * 0.333333f)
	);
}

//-----------------------------------------------------------------------------------------------
Rgba8 const Rgba8::Blend4Color(Rgba8 color1, Rgba8 color2, Rgba8 color3, Rgba8 color4) {
	float newR = static_cast<float>(color1.r) + static_cast<float>(color2.r) + static_cast<float>(color3.r) + static_cast<float>(color4.r);
	float newG = static_cast<float>(color1.g) + static_cast<float>(color2.g) + static_cast<float>(color3.g) + static_cast<float>(color4.g);
	float newB = static_cast<float>(color1.b) + static_cast<float>(color2.b) + static_cast<float>(color3.b) + static_cast<float>(color4.b);
	float newA = static_cast<float>(color1.a) + static_cast<float>(color2.a) + static_cast<float>(color3.a) + static_cast<float>(color4.a);
	return Rgba8(
		static_cast<unsigned char>(newR * 0.25f),
		static_cast<unsigned char>(newG * 0.25f),
		static_cast<unsigned char>(newB * 0.25f),
		static_cast<unsigned char>(newA * 0.25f)
	);
}

//-----------------------------------------------------------------------------------------------
Rgba8 const Rgba8::WHITE   = Rgba8(255, 255, 255);
Rgba8 const Rgba8::BLACK   = Rgba8(0,   0,   0);
Rgba8 const Rgba8::RED     = Rgba8(255, 0,   0);
Rgba8 const Rgba8::YELLOW  = Rgba8(255, 255, 0);
Rgba8 const Rgba8::GREEN   = Rgba8(0,   255, 0);
Rgba8 const Rgba8::CYAN    = Rgba8(0,   255, 255);
Rgba8 const Rgba8::BLUE    = Rgba8(0,   0,   255);
Rgba8 const Rgba8::MEGENTA = Rgba8(255, 0,   255);

//-----------------------------------------------------------------------------------------------
Rgba8 const Rgba8::operator*(float uniformScale) const {
	return Rgba8(
		static_cast<unsigned char>(static_cast<float>(r) * uniformScale),
		static_cast<unsigned char>(static_cast<float>(g) * uniformScale),
		static_cast<unsigned char>(static_cast<float>(b) * uniformScale),
		static_cast<unsigned char>(static_cast<float>(a) * uniformScale)
	);
}

//-----------------------------------------------------------------------------------------------
void Rgba8::operator*=(const float uniformScale) {
	r = static_cast<unsigned char>(static_cast<float>(r) * uniformScale);
	g = static_cast<unsigned char>(static_cast<float>(g) * uniformScale);
	b = static_cast<unsigned char>(static_cast<float>(b) * uniformScale);
	a = static_cast<unsigned char>(static_cast<float>(a) * uniformScale);
}

//-----------------------------------------------------------------------------------------------
bool Rgba8::operator==(const Rgba8& compare) const {
	return r == compare.r && g == compare.g && b == compare.b && a == compare.a;
}