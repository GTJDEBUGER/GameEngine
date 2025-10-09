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
void Camera::Translate2D(const Vec2& translation2D) {
	m_orthoBottomLeft += translation2D;
	m_orthoTopRight += translation2D;
}

//---------------------------------------------------------------------------------
void Camera::ResetOrthoViewToBase() {
	m_orthoBottomLeft = m_baseOrthoBottomLeft;
	m_orthoTopRight = m_baseOrthoTopRight;
}