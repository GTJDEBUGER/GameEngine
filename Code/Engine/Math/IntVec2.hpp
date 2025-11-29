#pragma once
#include "Engine/Math/Vec2.hpp"

//-----------------------------------------------------------------------------------------------
struct IntVec2 {
public:
	int x = 0;
	int y = 0;

public:
	~IntVec2() {};
	IntVec2() {};
	IntVec2(const IntVec2& copyFrom);
	explicit IntVec2(int initialX, int initialY);

	float           GetLength() const;
	int             GetTaxicabLength() const;
	int             GetLengthSquared() const;
	float           GetOrientationRadians() const;
	float           GetOrientationDegrees() const;
	IntVec2 const   GetRotatedBy90Degrees() const;
	IntVec2 const   GetRotatedByMinus90Degrees() const;
	Vec2 const      GetVec2() const;
				    
	void            Rotate90Degrees();
	void            RotateMinus90Degrees();
	void            SetFromText(char const* text);

	// Operators (const)
	bool		    operator==(IntVec2 const& compare) const;
	bool		    operator!=(IntVec2 const& compare) const;		
	IntVec2 const	operator+(IntVec2 const& vecToAdd) const;		
	IntVec2 const	operator-(IntVec2 const& vecToSubtract) const;	
	IntVec2 const	operator-() const;

	// Operators (self-mutating / non-const)
	void		    operator+=(IntVec2 const& vecToAdd);
	void		    operator-=(IntVec2 const& vecToSubtract);
	void		    operator=(const IntVec2& copyFrom);	
};