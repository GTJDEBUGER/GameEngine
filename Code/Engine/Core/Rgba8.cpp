#include "Engine/Core/Rgba8.hpp"

//-----------------------------------------------------------------------------------------------
Rgba8::Rgba8(unsigned char redByte, unsigned char greenByte, unsigned char blueByte, unsigned char alphaByte /*= 255*/) // explicit constructor (from r, g, b, a)
	: r(redByte)
	, g(greenByte)
	, b(blueByte)
	, a(alphaByte)
{
}