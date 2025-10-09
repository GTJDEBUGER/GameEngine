#pragma once
#include "Engine/Math/Vec2.hpp"

//-----------------------------------------------------------------------------------------------
class Camera {
public:
	~Camera() = default;
	Camera(Vec2 const& bottomLeft, Vec2 const& topRight);

	void SetOrthoView(Vec2 const& bottomLeft, Vec2 const& topRight); 
	Vec2 GetOrthoBottomLeft() const;
	Vec2 GetOrthoTopRight() const;
	void Translate2D(const Vec2& translation2D);
	void ResetOrthoViewToBase();

private:
	Vec2 m_orthoBottomLeft;
	Vec2 m_orthoTopRight;
	Vec2 m_baseOrthoBottomLeft;
	Vec2 m_baseOrthoTopRight;
};