#pragma once

//-----------------------------------------------------------------------------------------------
struct FloatRange
{
public: 
	float m_min = 0.f;
	float m_max = 0.f;

public:
	~FloatRange() {}												
	FloatRange() {}												
	FloatRange(FloatRange const& copyFrom);							
	explicit FloatRange(float initialMin, float initialMax);

	bool                    IsOnRange(float inputVal);
	bool                    IsOverlappingWith(FloatRange otherRange);
	float                   GetClampedFraction(float value);
	float                   GetLength() const;
	void                    SetFromText(char const* text);

	void		            operator=(FloatRange const& copyFrom);
	bool		            operator==(FloatRange const& compare) const;
	bool		            operator!=(FloatRange const& compare) const;

	static const FloatRange ZERO;
	static const FloatRange ONE;
	static const FloatRange ZERO_TO_ONE;
};

