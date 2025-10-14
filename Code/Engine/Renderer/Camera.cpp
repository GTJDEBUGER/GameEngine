#include "Engine/Renderer/Camera.hpp"

//---------------------------------------------------------------------------------
Camera::Camera(Vec2 const& bottomLeft, Vec2 const& topRight)
	: m_orthoBottomLeft(bottomLeft)
	, m_orthoTopRight(topRight) {
	m_baseOrthoBottomLeft = bottomLeft;
	m_baseOrthoTopRight = topRight;
}

//---------------------------------------------------------------------------------
void Camera::SetOrthoView(Vec2 const& bottomLeft, Vec2 const& topRight){
	m_orthoBottomLeft = bottomLeft;
	m_orthoTopRight = topRight;
	m_baseOrthoBottomLeft = bottomLeft;
	m_baseOrthoTopRight = topRight;
}

//---------------------------------------------------------------------------------
Vec2 Camera::GetOrthoBottomLeft() const{
	return m_orthoBottomLeft;
}

//---------------------------------------------------------------------------------
Vec2 Camera::GetOrthoTopRight() const{
	return m_orthoTopRight;
}

//---------------------------------------------------------------------------------
Vec2 Camera::GetOrthoBottomRight() const {
	return Vec2(m_orthoTopRight.x, m_orthoBottomLeft.y);
}

//---------------------------------------------------------------------------------
Vec2 Camera::GetOrthoTopLeft() const {
	return Vec2(m_orthoBottomLeft.x, m_orthoTopRight.y);
}

//---------------------------------------------------------------------------------
void Camera::Translate2D(const Vec2& translation2D) {
	m_orthoBottomLeft += translation2D;
	m_orthoTopRight += translation2D;
}

//---------------------------------------------------------------------------------
void Camera::ResetOrthoViewToBase() {
	m_orthoBottomLeft = m_baseOrthoBottomLeft;
	m_orthoTopRight = m_baseOrthoTopRight;
}

//---------------------------------------------------------------------------------
void Camera::LookAt2D(const Vec2& target, Vec2 const& relatedBottomLeft, Vec2 const& relatedTopRight) {
	SetOrthoView(target + relatedBottomLeft, target + relatedTopRight);
}

//---------------------------------------------------------------------------------
void Camera::ConstrainOrthoView(Vec2 const& boundaryBottomLeft, Vec2 const& boundaryTopRight) {
	float viewWidth = m_orthoTopRight.x - m_orthoBottomLeft.x;
	float viewHeight = m_baseOrthoTopRight.y - m_orthoBottomLeft.y;
	Vec2 newViewBottomLeft = m_baseOrthoBottomLeft;
	Vec2 newViewTopRight = m_baseOrthoTopRight;
	if (m_orthoBottomLeft.x < boundaryBottomLeft.x) {
		newViewBottomLeft.x = boundaryBottomLeft.x;
		newViewTopRight.x = boundaryBottomLeft.x + viewWidth;
	}
	else if (m_orthoTopRight.x > boundaryTopRight.x) {
		newViewTopRight.x = boundaryTopRight.x;
		newViewBottomLeft.x = boundaryTopRight.x - viewWidth;
	}

	if (m_orthoBottomLeft.y < boundaryBottomLeft.y) {
		newViewBottomLeft.y = boundaryBottomLeft.y;
		newViewTopRight.y = boundaryBottomLeft.y + viewHeight;
	}
	else if (m_orthoTopRight.y > boundaryTopRight.y) {
		newViewTopRight.y = boundaryTopRight.y;
		newViewBottomLeft.y = boundaryTopRight.y - viewHeight;
	}
	SetOrthoView(newViewBottomLeft, newViewTopRight);
}