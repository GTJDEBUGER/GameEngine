#pragma once
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Core/EventSystem.hpp"
#include <string>
//-----------------------------------------------------------------------------------------------
class Renderer;
class Camera;
struct Rgba8;
struct Vec3;
struct Vec2;
struct Mat44;
struct AABB2;

//-----------------------------------------------------------------------------------------------
enum class DebugRenderMode
{
	ALWAYS,
	USE_DEPTH,
	X_RAY,
};

struct DebugRenderConfig
{
	Renderer* m_renderer = nullptr;
	std::string m_fontPath = "Data/Fonts/";
	std::string m_fontName = "SquirrelFixedFont";
};

//-----------------------------------------------------------------------------------------------
void DebugRenderSystemStartup(DebugRenderConfig const& config);
void DebugRenderSystemShutdown();

void DebugRenderSetVisible();
void DebugRenderSetHide();
void DebugRenderClear();

void DebugRenderBeginFrame();
void DebugRenderWorld(const Camera& camera);
void DebugRenderScreen(const Camera& canera);
void DebugRenderEndFrame();

//-----------------------------------------------------------------------------------------------
void DebugAddWorldSphere(
	Vec3 const& center,
	float radius,
	float duration,
	Rgba8 const& startColor = Rgba8::WHITE,
	Rgba8 const& endColor = Rgba8::WHITE,
	DebugRenderMode mode = DebugRenderMode::USE_DEPTH
);

void DebugAddWorldWireSphere(
	Vec3 const& center,
	float radius,
	float duration,
	Rgba8 const& startColor = Rgba8::WHITE,
	Rgba8 const& endColor = Rgba8::WHITE,
	DebugRenderMode mode = DebugRenderMode::USE_DEPTH
);

void DebugAddWorldCylinder(
	Vec3 const& startPos,
	Vec3 const& endPos,
	float radius,
	float duration,
	Rgba8 const& startColor = Rgba8::WHITE,
	Rgba8 const& endColor = Rgba8::WHITE,
	DebugRenderMode mode = DebugRenderMode::USE_DEPTH
);

void DebugAddWorldWireCylinder(
	Vec3 const& startPos,
	Vec3 const& endPos,
	float radius,
	float duration,
	Rgba8 const& startColor = Rgba8::WHITE,
	Rgba8 const& endColor = Rgba8::WHITE,
	DebugRenderMode mode = DebugRenderMode::USE_DEPTH
);

void DebugAddWorldSector(
	Vec3 const& center,
	Vec3 const& forward,
	float radius,
	float angleDegrees,
	float height,
	float duration,
	Rgba8 const& startColor = Rgba8::WHITE,
	Rgba8 const& endColor = Rgba8::WHITE,
	DebugRenderMode mode = DebugRenderMode::USE_DEPTH
);

void DebugAddWorldWireSector(
	Vec3 const& center,
	Vec3 const& forward,
	float radius,
	float angleDegrees,
	float height,
	float duration,
	Rgba8 const& startColor = Rgba8::WHITE,
	Rgba8 const& endColor = Rgba8::WHITE,
	DebugRenderMode mode = DebugRenderMode::USE_DEPTH
);

void DebugAddWorldArrow(
	Vec3 const& startPos,
	Vec3 const& endPos,
	float radius,
	float duration,
	Rgba8 const& startColor = Rgba8::WHITE,
	Rgba8 const& endColor = Rgba8::WHITE,
	DebugRenderMode mode = DebugRenderMode::USE_DEPTH
);

void DebugAddWorldWireArrow(
	Vec3 const& startPos,
	Vec3 const& endPos,
	float radius,
	float duration,
	Rgba8 const& startColor = Rgba8::WHITE,
	Rgba8 const& endColor = Rgba8::WHITE,
	DebugRenderMode mode = DebugRenderMode::USE_DEPTH
);

void DebugAddBasis(
	Mat44 const& transform,
	float duration,
	float length,
	float radius,
	float colorScale = 1.0f,
	float alphaScale = 1.0f,
	DebugRenderMode mode = DebugRenderMode::USE_DEPTH
);

void DebugAddWorldBasis(
	Mat44 const& transform,
	float duration,
	DebugRenderMode mode = DebugRenderMode::USE_DEPTH
);

void DebugAddWorldText(
	std::string const& text,
	Mat44 const& transform,
	float texHeight,
	Vec2 const& alignment,
	float duration,
	Rgba8 const& startColor = Rgba8::WHITE,
	Rgba8 const& endColor = Rgba8::WHITE,
	DebugRenderMode mode = DebugRenderMode::USE_DEPTH
);

void DebugAddWorldBillboardText(
	std::string const& text,
	Vec3 const& origin,
	float texHeight,
	Vec2 const& alignment,
	float duration,
	Rgba8 const& startColor = Rgba8::WHITE,
	Rgba8 const& endColor = Rgba8::WHITE,
	DebugRenderMode mode = DebugRenderMode::USE_DEPTH
);

void DebugAddScreenText(
	std::string const& text,
	AABB2 const& box,
	float cellHeight,
	Vec2 const& alignment,
	float duration,
	Rgba8 const& startColor = Rgba8::WHITE,
	Rgba8 const& endColor = Rgba8::WHITE
);

void DebugAddMessage(
	std::string const& text, 
	float duration, 
	Rgba8 const& startColor = Rgba8::WHITE, 
	Rgba8 const& endColor = Rgba8::WHITE
);

bool Command_DebugRenderClear(EventArgs& args);
bool Command_DebugRenderToggle(EventArgs& args);