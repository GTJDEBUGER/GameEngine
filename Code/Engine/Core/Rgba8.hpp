#pragma once

//-----------------------------------------------------------------------------------------------
struct Rgba8
{
public:
	unsigned char r = 255;
	unsigned char g = 255;
	unsigned char b = 255;
	unsigned char a = 255;

public:
	~Rgba8() {}			// destructor (do nothing)
	Rgba8() {}			// default constructor (do nothing)
	explicit Rgba8(unsigned char redByte, unsigned char greenByte, unsigned char blueByte, unsigned char alphaByte = 255); 	// explicit constructor (from r, g, b, a)
	
	void SetFromText(char const* text);
	void GetAsFloats(float* colorAsFloats) const;

	static Rgba8 const Blend3Color(Rgba8 color1, Rgba8 color2, Rgba8 color3);
	static Rgba8 const Blend4Color(Rgba8 color1, Rgba8 color2, Rgba8 color3, Rgba8 color4);

	static Rgba8 const WHITE;
	static Rgba8 const BLACK;
	static Rgba8 const RED;
	static Rgba8 const YELLOW;
	static Rgba8 const GREEN;
	static Rgba8 const CYAN;
	static Rgba8 const BLUE;
	static Rgba8 const MEGENTA;

	Rgba8 const	operator*(float uniformScale) const;
	void		operator*=(const float uniformScale);
	bool        operator==(const Rgba8& compare) const;
};