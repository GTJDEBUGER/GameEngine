#include "Engine/Renderer/Camera.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/Engine.hpp"

//---------------------------------------------------------------------------------
Camera::Camera(Vec2 const& bottomLeft, Vec2 const& topRight, float near, float far)
	: m_orthoBottomLeft(bottomLeft)
	, m_orthoTopRight(topRight)
	, m_orthoNear(near)
	, m_orthoFar(far){
	m_baseOrthoBottomLeft = bottomLeft;
	m_baseOrthoTopRight = topRight;
	m_mode = CameraMode::ORTHOGRAPHIC;
	m_cameraToRendererTransform = Mat44::MakeDXRendererMat();
	if (g_engine != nullptr && g_engine->m_window != nullptr) {
		SetViewPort(AABB2(
			Vec2(0.f, 0.f),
			Vec2((float)g_engine->m_window->GetClientDimensions().x, (float)g_engine->m_window->GetClientDimensions().y)
		));
	}
}

//---------------------------------------------------------------------------------
Camera::Camera(float aspect, float fov, float near, float far)
	: m_perspAspect(aspect)
	, m_perspFOV(fov)
	, m_perspNear(near)
	, m_perspFar(far) {
	m_mode = CameraMode::PERSPERCTIVE;
	m_cameraToRendererTransform = Mat44::MakeDXRendererMat();
	if (g_engine != nullptr && g_engine->m_window != nullptr) {
		SetViewPort(AABB2(
			Vec2(0.f, 0.f),
			Vec2((float)g_engine->m_window->GetClientDimensions().x, (float)g_engine->m_window->GetClientDimensions().y)
		));
	}
}

//---------------------------------------------------------------------------------
void Camera::SetOrthoView(Vec2 const& bottomLeft, Vec2 const& topRight, float near, float far){
	m_orthoBottomLeft = bottomLeft;
	m_orthoTopRight = topRight;
	m_baseOrthoBottomLeft = bottomLeft;
	m_baseOrthoTopRight = topRight;
	m_orthoNear = near;
	m_orthoFar = far;

	m_mode = CameraMode::ORTHOGRAPHIC;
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
void Camera::Translate3D(const Vec3& translation3D) {
	m_position += translation3D;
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

//---------------------------------------------------------------------------------

CameraMode Camera::GetCameraMode() const {
	return m_mode;
}

//---------------------------------------------------------------------------------
void Camera::SetPerspView(float aspect, float fov, float near, float far) {
	m_perspAspect = aspect;
	m_perspFOV = fov;
	m_perspNear = near;
	m_perspFar = far;

	m_mode = CameraMode::PERSPERCTIVE;
}

//---------------------------------------------------------------------------------
void Camera::SerPerspFOV(float fov) {
	m_perspFOV = fov;
}

//---------------------------------------------------------------------------------
void Camera::SetPositionAndOrientation(const Vec3& position, const EulerAngles& orientation) {
	m_position = position;
	m_orientation = orientation;
}

//---------------------------------------------------------------------------------
void Camera::SetPosition(const Vec3& position) {
	m_position = position;
}

//---------------------------------------------------------------------------------
Vec3 Camera::GetPosition() const{
	return m_position;
}

//---------------------------------------------------------------------------------
void Camera::SetOrientation(const EulerAngles& orientation) {
	m_orientation = orientation;
}

//---------------------------------------------------------------------------------
EulerAngles Camera::GetOrientation() const {
	return m_orientation;
}

//---------------------------------------------------------------------------------
Mat44 Camera::GetCameraToWorldTransform() const {
	Vec3 iBias;
	Vec3 jBias;
	Vec3 kBias;
	m_orientation.GetAsVectors_IFwd_JLeft_KUp(iBias, jBias, kBias);
	return Mat44(iBias, jBias, kBias, m_position);
}

//---------------------------------------------------------------------------------
Mat44 Camera::GetWorldToCameraTransform() const {
	Vec3 iBias;
	Vec3 jBias; 
	Vec3 kBias; 
	m_orientation.GetAsVectors_IFwd_JLeft_KUp(iBias, jBias, kBias);

	float tx = -DotProduct3D(m_position, iBias);
	float ty = -DotProduct3D(m_position, jBias);
	float tz = -DotProduct3D(m_position, kBias);

	return Mat44(
		Vec4(iBias.x, jBias.x, kBias.x, 0.f),
		Vec4(iBias.y, jBias.y, kBias.y, 0.f), 
		Vec4(iBias.z, jBias.z, kBias.z, 0.f), 
		Vec4(tx, ty, tz, 1.f)
	);
}

//---------------------------------------------------------------------------------
void Camera::SetCameraToRendererTransform(const Mat44& m) {
	m_cameraToRendererTransform = m;
}

//---------------------------------------------------------------------------------
Mat44 Camera::GetCameraToRendererTransform() const {
	return m_cameraToRendererTransform;
}

//---------------------------------------------------------------------------------
Mat44 Camera::GetRendererToClipTransform() const {
	return GetProjectionMat();
}

//---------------------------------------------------------------------------------
Mat44 Camera::GetClipToWorldTransform() const {
	Mat44 clipToWorld = GetCameraToWorldTransform();

	Mat44 rendererToCamera = m_cameraToRendererTransform.GetOrthonormalInverse();
	clipToWorld.Append(rendererToCamera);

	Mat44 invProj = GetInverseProjectionMat();
	clipToWorld.Append(invProj);

	return clipToWorld;
}

//---------------------------------------------------------------------------------
Mat44 Camera::GetOrthoMat() const {
	return Mat44::MakeOrthoProjection(
		m_orthoBottomLeft.x,
		m_orthoTopRight.x,
		m_orthoBottomLeft.y,
		m_orthoTopRight.y,
		m_orthoNear,
		m_orthoFar
	);
}

//---------------------------------------------------------------------------------
Mat44 Camera::GetOrthoInversMat() const {
	return Mat44::MakeOrthoProjectionInverse(
		m_orthoBottomLeft.x,
		m_orthoTopRight.x,
		m_orthoBottomLeft.y,
		m_orthoTopRight.y,
		m_orthoNear,
		m_orthoFar
	);
}

//---------------------------------------------------------------------------------
Mat44 Camera::GetPerspMat() const {
	return Mat44::MakePerspProjection(
		m_perspFOV,
		m_perspAspect,
		m_perspNear,
		m_perspFar
	);
}

//---------------------------------------------------------------------------------
Mat44 Camera::GetPerspInversMat() const {
	return Mat44::MakePerspProjectionInverse(
		m_perspFOV,
		m_perspAspect,
		m_perspNear,
		m_perspFar
	);
}

//---------------------------------------------------------------------------------
Mat44 Camera::GetProjectionMat() const {
	switch (m_mode)
	{
	case CameraMode::ORTHOGRAPHIC:
		return GetOrthoMat();
		break;
	case CameraMode::PERSPERCTIVE:
		return GetPerspMat();
		break;
	default:
		ERROR_AND_DIE("Unknown camera mode!");
		break;
	}
}

//---------------------------------------------------------------------------------
Mat44 Camera::GetInverseProjectionMat() const {
	switch (m_mode)
	{
	case CameraMode::ORTHOGRAPHIC:
		return GetOrthoInversMat();
		break;
	case CameraMode::PERSPERCTIVE:
		return GetPerspInversMat();
		break;
	default:
		ERROR_AND_DIE("Unknown camera mode!");
		break;
	}
}

//---------------------------------------------------------------------------------
float Camera::GetPerspNear() const {
	return m_perspNear;
}

//---------------------------------------------------------------------------------
float Camera::GetPerspFar() const {
	return m_perspFar;
}

//---------------------------------------------------------------------------------
void Camera::SetViewPort(const AABB2& viewPort) {
	float width = viewPort.m_maxs.x - viewPort.m_mins.x;
	float height = viewPort.m_maxs.y - viewPort.m_mins.y;
	float aspect = width / height;

	if (m_mode == CameraMode::ORTHOGRAPHIC) {
		float baseWidth = m_baseOrthoTopRight.x - m_baseOrthoBottomLeft.x;
		float baseHeight = m_baseOrthoTopRight.y - m_baseOrthoBottomLeft.y;
		float baseAspect = baseWidth / baseHeight;

		float newOrthoWidth = baseWidth;
		float newOrthoHeight = baseHeight;

		if (aspect < baseAspect) {
			newOrthoHeight = baseWidth / aspect;
		}
		else {
			newOrthoWidth = baseHeight * aspect;
		}

		Vec2 center = (m_baseOrthoBottomLeft + m_baseOrthoTopRight) * 0.5f;

		m_orthoBottomLeft = Vec2(center.x - newOrthoWidth * 0.5f, center.y - newOrthoHeight * 0.5f);
		m_orthoTopRight = Vec2(center.x + newOrthoWidth * 0.5f, center.y + newOrthoHeight * 0.5f);
	}
	else if (m_mode == CameraMode::PERSPERCTIVE) {
		SetPerspView(aspect, m_perspFOV, m_perspNear, m_perspFar);
	}

	m_viewPort = viewPort;
}

//---------------------------------------------------------------------------------
AABB2 Camera::GetViewPort() const {
	return m_viewPort;
}