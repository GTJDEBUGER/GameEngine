#pragma once
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Math/EulerAngles.hpp"
#include "Engine/Math/AABB2.hpp"

//-----------------------------------------------------------------------------------------------
enum class CameraMode {
	ORTHOGRAPHIC,
	PERSPERCTIVE,
	COUNT
};

//-----------------------------------------------------------------------------------------------
class Camera {
public:
	~Camera() = default;
	Camera(Vec2 const& bottomLeft, Vec2 const& topRight, float near=0.f, float far=1.f);
	Camera(float aspect, float fov, float near, float far);

	void SetOrthoView(Vec2 const& bottomLeft, Vec2 const& topRight, float near=0.f, float far=1.f); 
	Vec2 GetOrthoBottomLeft() const;
	Vec2 GetOrthoTopRight() const;
	Vec2 GetOrthoBottomRight() const;
	Vec2 GetOrthoTopLeft() const;
	void Translate2D(const Vec2& translation2D);
	void Translate3D(const Vec3& translation3D);
	void ResetOrthoViewToBase();
	void LookAt2D(const Vec2& target, Vec2 const& relatedBottomLeft, Vec2 const& relatedTopRight);
	void ConstrainOrthoView(Vec2 const& boundaryBottomLeft, Vec2 const& boundaryTopRight);

	CameraMode GetCameraMode() const;
	void SetPerspView(float aspect, float fov, float near, float far);
	void SerPerspFOV(float fov);
	void SetPositionAndOrientation(const Vec3& position, const EulerAngles& orientation);
	void SetPosition(const Vec3& position);
	Vec3 GetPosition() const;
	void SetOrientation(const EulerAngles& orientation);
	EulerAngles GetOrientation() const;

	Mat44 GetCameraToWorldTransform() const;
	Mat44 GetWorldToCameraTransform() const;

	void SetCameraToRendererTransform(const Mat44& m);
	Mat44 GetCameraToRendererTransform() const;

	Mat44 GetRendererToClipTransform() const;

	Mat44 GetClipToWorldTransform() const;

	Mat44 GetOrthoMat() const;
	Mat44 GetOrthoInversMat() const;
	Mat44 GetPerspMat() const;
	Mat44 GetPerspInversMat() const;
	Mat44 GetProjectionMat() const;
	Mat44 GetInverseProjectionMat() const;
	float GetPerspNear() const;
	float GetPerspFar() const;

	void SetViewPort(const AABB2& viewPort);
	AABB2 GetViewPort() const;

private:
	CameraMode m_mode = CameraMode::ORTHOGRAPHIC;

	Vec3 m_position;
	EulerAngles m_orientation;

	Vec2 m_orthoBottomLeft;
	Vec2 m_orthoTopRight;
	Vec2 m_baseOrthoBottomLeft;
	Vec2 m_baseOrthoTopRight;
	float m_orthoNear;
	float m_orthoFar;

	float m_perspAspect;
	float m_perspFOV;
	float m_perspNear;
	float m_perspFar;

	Mat44 m_cameraToRendererTransform;
	AABB2 m_viewPort;
};