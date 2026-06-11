#include "Engine/Renderer/DebugRenderSystem.hpp"
#include "Engine/Renderer/BitmapFont.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Core/EventSystem.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Core/Timer.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Renderer/Camera.hpp"

struct DebugObject {
	DebugObject() = default;
	~DebugObject() = default;

	std::vector<Vertex> m_vertices;
	bool m_isText = false;
	Vec3 m_position = Vec3(0.f,0.f,0.f);
	Timer m_timer{0.f};
	float m_duration = 0.f;
	Rgba8 m_startColor = Rgba8::WHITE;
	Rgba8 m_endColor = Rgba8::WHITE;
	DebugRenderMode m_mode = DebugRenderMode::USE_DEPTH;
	RasterizerMode m_rasterizerMode = RasterizerMode::SOLID_CULL_BACK;
	BillboardType m_billboardType = BillboardType::NONE;
};
struct DebugMessage {
	DebugMessage() = default;
	~DebugMessage() = default;
	std::vector<Vertex> m_vertices;
	std::string m_text;
	Timer m_timer{0.f};
	float m_duration = 0.f;
	Rgba8 m_startColor = Rgba8::WHITE;
	Rgba8 m_endColor = Rgba8::WHITE;
};

std::vector<DebugObject> l_debugObjects;
std::vector<DebugMessage> l_debugMessages;
BitmapFont* l_font = nullptr;
bool l_isVisible = true;

//-----------------------------------------------------------------------------------------------
void DebugRenderSystemStartup(DebugRenderConfig const& config) {
	l_font = config.m_renderer->CreateOrGetBitmapFontFromFile((config.m_fontPath + config.m_fontName + ".png").c_str());
	g_engine->m_eventSystem->SubscribeEventCallbackFunction("clearDebugRender", &Command_DebugRenderClear, "Clear all debug render objects and messages.", true);
	g_engine->m_eventSystem->SubscribeEventCallbackFunction("toggleDebugRender", &Command_DebugRenderToggle, "Toggle all debug render objects and messages.", true);
}

//-----------------------------------------------------------------------------------------------
void DebugRenderSystemShutdown() {
	for (DebugObject& debugObj : l_debugObjects) {
		debugObj.m_vertices.clear();
	}
	for (DebugMessage& debugMsg : l_debugMessages) {
		debugMsg.m_text.clear();
	}
	l_font = nullptr;
}

//-----------------------------------------------------------------------------------------------
void DebugRenderSetVisible() {
	l_isVisible = true;
}

//-----------------------------------------------------------------------------------------------
void DebugRenderSetHide() {
	l_isVisible = false;
}

//-----------------------------------------------------------------------------------------------
void DebugRenderClear() {
	l_debugObjects.clear();
	l_debugMessages.clear();
}

//-----------------------------------------------------------------------------------------------
void DebugRenderBeginFrame() {
	for (int i = (int)l_debugObjects.size() - 1; i >= 0; --i) {
		if (!l_debugObjects[i].m_timer.IsStopped() && l_debugObjects[i].m_timer.HasPeriodElapsed()) {
			l_debugObjects.erase(l_debugObjects.begin() + i);
		}
	}

	for (int i = (int)l_debugMessages.size() - 1; i >= 0; --i) {
		if (!l_debugMessages[i].m_timer.IsStopped() && l_debugMessages[i].m_timer.HasPeriodElapsed()) {
			l_debugMessages.erase(l_debugMessages.begin() + i);
		}
	}
}

//-----------------------------------------------------------------------------------------------
void DebugRenderWorld(const Camera& camera) {
	g_engine->m_renderer->BeginCamera(camera);

	Mat44 cameraTransform = Mat44::MakeTransform3D(camera.GetPosition(), camera.GetOrientation(), Vec3(1.f, 1.f, 1.f));
	std::vector<Vertex> tempMesh;

	for (int i = 0; i < (int)l_debugObjects.size(); ++i) {
		DebugObject& debugObj = l_debugObjects[i];

		if (l_isVisible) {
			g_engine->m_renderer->SetRasterizerMode(debugObj.m_rasterizerMode);

			tempMesh = debugObj.m_vertices;

			float elapsedFraction = (float)debugObj.m_timer.GetElapsedFraction();
			Rgba8 currentColor = Interpolate(debugObj.m_startColor, debugObj.m_endColor, elapsedFraction);

			for (int vIdx = 0; vIdx < (int)tempMesh.size(); ++vIdx) {
				tempMesh[vIdx].m_color = currentColor;
			}

			if (debugObj.m_billboardType != BillboardType::NONE && debugObj.m_billboardType != BillboardType::COUNT) {
				TransformVertexArray3D(tempMesh, GetBillboardTransform(debugObj.m_billboardType, cameraTransform, debugObj.m_position));
			}

			if (debugObj.m_isText) {
				g_engine->m_renderer->BindTexture(&(l_font->GetTexture()));
			}
			else {
				g_engine->m_renderer->BindTexture(nullptr);
			}

			switch (debugObj.m_mode) {
			case DebugRenderMode::ALWAYS:
				g_engine->m_renderer->SetDepthMode(DepthMode::DISABLED);
				g_engine->m_renderer->DrawVertexArray((int)tempMesh.size(), tempMesh.data());
				break;

			case DebugRenderMode::USE_DEPTH:
				g_engine->m_renderer->SetDepthMode(DepthMode::READ_WRITE_LESS_EQUAL);
				g_engine->m_renderer->DrawVertexArray((int)tempMesh.size(), tempMesh.data());
				break;

			case DebugRenderMode::X_RAY:
				for (int vIdx = 0; vIdx < (int)tempMesh.size(); ++vIdx) {
					tempMesh[vIdx].m_color *= 0.5f;
				}
				g_engine->m_renderer->SetDepthMode(DepthMode::READ_ONLY_ALWAYS);
				g_engine->m_renderer->SetBlendMode(BlendMode::ALPHA);
				g_engine->m_renderer->DrawVertexArray((int)tempMesh.size(), tempMesh.data());

				for (int vIdx = 0; vIdx < (int)tempMesh.size(); ++vIdx) {
					tempMesh[vIdx].m_color *= 2.f;
				}
				g_engine->m_renderer->SetDepthMode(DepthMode::READ_WRITE_LESS_EQUAL);
				g_engine->m_renderer->SetBlendMode(BlendMode::OPAQUE);
				g_engine->m_renderer->SetBlendMode(BlendMode::ALPHA);
				g_engine->m_renderer->DrawVertexArray((int)tempMesh.size(), tempMesh.data());
				break;
			}
		}
	}

	g_engine->m_renderer->SetRasterizerMode(RasterizerMode::SOLID_CULL_BACK);
	g_engine->m_renderer->SetDepthMode(DepthMode::READ_WRITE_LESS_EQUAL);
	g_engine->m_renderer->BindTexture(nullptr);

	g_engine->m_renderer->EndCamera(camera);
}

//-----------------------------------------------------------------------------------------------
void DebugRenderScreen(const Camera& camera)
{
	g_engine->m_renderer->BeginCamera(camera, true);

	std::vector<Vertex> textVerts;

	float persistentHeight = 12.5f;
	float normalHeight = 12.5f;

	int persistentCount = 0;
	for (size_t i = 0; i < l_debugMessages.size(); ++i) {
		if (l_debugMessages[i].m_timer.m_period < 0.f) {
			persistentCount++;
		}
	}

	normalHeight += persistentCount * 12.5f;

	for (int i = (int)l_debugMessages.size() - 1; i >= 0; --i) {
		DebugMessage& debugMsg = l_debugMessages[i];

		if (!l_isVisible) {
			continue;
		}

		if (!debugMsg.m_vertices.empty()) {
			textVerts.insert(textVerts.end(), debugMsg.m_vertices.begin(), debugMsg.m_vertices.end());
			continue;
		}

		float elapsedFraction = (float)debugMsg.m_timer.GetElapsedFraction();
		Rgba8 currentColor = Interpolate(debugMsg.m_startColor, debugMsg.m_endColor, elapsedFraction);

		Vec2 textPos;

		if (debugMsg.m_timer.m_period < 0.f) {
			textPos = Vec2(5.f, 800.f - persistentHeight);
			persistentHeight += 12.5f;
		}
		else {
			textPos = Vec2(5.f, 800.f - normalHeight);
			normalHeight += 12.5f;
		}

		l_font->AddVertsForText2D(textVerts, textPos, 10.f, debugMsg.m_text, currentColor);
	}

	g_engine->m_renderer->SetDepthMode(DepthMode::DISABLED);
	g_engine->m_renderer->BindTexture(&(l_font->GetTexture()));
	g_engine->m_renderer->SetSamplerMode(SamplerMode::POINT_CLAMP);

	if (!textVerts.empty()) {
		g_engine->m_renderer->DrawVertexArray((int)textVerts.size(), textVerts.data());
	}

	g_engine->m_renderer->SetDepthMode(DepthMode::READ_WRITE_LESS_EQUAL);
	g_engine->m_renderer->BindTexture(nullptr);

	g_engine->m_renderer->EndCamera(camera);
}

//-----------------------------------------------------------------------------------------------
void DebugRenderEndFrame() {
	for (int i = (int)l_debugObjects.size() - 1; i >= 0; --i) {
		if (l_debugObjects[i].m_timer.m_period == 0.0) {
			l_debugObjects.erase(l_debugObjects.begin() + i);
		}
	}

	for (int i = (int)l_debugMessages.size() - 1; i >= 0; --i) {
		if (l_debugMessages[i].m_timer.m_period == 0.0) {
			l_debugMessages.erase(l_debugMessages.begin() + i);
		}
	}
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldSphere(
	Vec3 const& center,
	float radius,
	float duration,
	Rgba8 const& startColor,
	Rgba8 const& endColor,
	DebugRenderMode mode
) {
	DebugObject debugObj;
	AddVertexForSphere3D(debugObj.m_vertices, center, radius, startColor);
	debugObj.m_timer = Timer(duration);
	debugObj.m_duration = duration;
	debugObj.m_startColor = startColor;
	debugObj.m_endColor = endColor;
	debugObj.m_mode = mode;
	debugObj.m_rasterizerMode = RasterizerMode::SOLID_CULL_BACK;
	l_debugObjects.push_back(debugObj);
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldWireSphere(
	Vec3 const& center,
	float radius,
	float duration,
	Rgba8 const& startColor,
	Rgba8 const& endColor,
	DebugRenderMode mode
) {
	DebugObject debugObj;
	AddVertexForSphere3D(debugObj.m_vertices, center, radius, startColor);
	debugObj.m_timer = Timer(duration);
	debugObj.m_duration = duration;
	debugObj.m_startColor = startColor;
	debugObj.m_endColor = endColor;
	debugObj.m_mode = mode;
	debugObj.m_rasterizerMode = RasterizerMode::WIREFRAME_CULL_BACK;
	l_debugObjects.push_back(debugObj);
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldCylinder(
	Vec3 const& startPos,
	Vec3 const& endPos,
	float radius,
	float duration,
	Rgba8 const& startColor,
	Rgba8 const& endColor,
	DebugRenderMode mode
) {
	DebugObject debugObj;
	AddVertexForCylinder3D(debugObj.m_vertices, startPos, endPos, radius, startColor);
	debugObj.m_timer = Timer(duration);
	debugObj.m_duration = duration;
	debugObj.m_startColor = startColor;
	debugObj.m_endColor = endColor;
	debugObj.m_mode = mode;
	debugObj.m_rasterizerMode = RasterizerMode::SOLID_CULL_BACK;
	l_debugObjects.push_back(debugObj);
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldWireCylinder(
	Vec3 const& startPos,
	Vec3 const& endPos,
	float radius,
	float duration,
	Rgba8 const& startColor,
	Rgba8 const& endColor,
	DebugRenderMode mode
) {
	DebugObject debugObj;
	AddVertexForCylinder3D(debugObj.m_vertices, startPos, endPos, radius, startColor);
	debugObj.m_timer = Timer(duration);
	debugObj.m_duration = duration;
	debugObj.m_startColor = startColor;
	debugObj.m_endColor = endColor;
	debugObj.m_mode = mode;
	debugObj.m_rasterizerMode = RasterizerMode::WIREFRAME_CULL_BACK;
	l_debugObjects.push_back(debugObj);
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldSector(
	Vec3 const& center,
	Vec3 const& forward,
	float radius,
	float angleDegrees,
	float height,
	float duration,
	Rgba8 const& startColor,
	Rgba8 const& endColor,
	DebugRenderMode mode
) {
	DebugObject debugObj;
	AddVertexForSector3D(debugObj.m_vertices, center, forward, radius, angleDegrees, height, startColor);
	debugObj.m_timer = Timer(duration);
	debugObj.m_duration = duration;
	debugObj.m_startColor = startColor;
	debugObj.m_endColor = endColor;
	debugObj.m_mode = mode;
	debugObj.m_rasterizerMode = RasterizerMode::SOLID_CULL_BACK;
	l_debugObjects.push_back(debugObj);
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldWireSector(
	Vec3 const& center,
	Vec3 const& forward,
	float radius,
	float angleDegrees,
	float height,
	float duration,
	Rgba8 const& startColor,
	Rgba8 const& endColor,
	DebugRenderMode mode
) {
	DebugObject debugObj;
	AddVertexForSector3D(debugObj.m_vertices, center, forward, radius, angleDegrees, height, startColor);
	debugObj.m_timer = Timer(duration);
	debugObj.m_duration = duration;
	debugObj.m_startColor = startColor;
	debugObj.m_endColor = endColor;
	debugObj.m_mode = mode;
	debugObj.m_rasterizerMode = RasterizerMode::WIREFRAME_CULL_BACK;
	l_debugObjects.push_back(debugObj);
}


//-----------------------------------------------------------------------------------------------
void DebugAddWorldArrow(
	Vec3 const& startPos,
	Vec3 const& endPos,
	float radius,
	float duration,
	Rgba8 const& startColor,
	Rgba8 const& endColor,
	DebugRenderMode mode
) {
	DebugObject debugObj;
	AddVertexForArrow3D(debugObj.m_vertices, startPos, endPos, radius, startColor);
	debugObj.m_timer = Timer(duration);
	debugObj.m_duration = duration;
	debugObj.m_startColor = startColor;
	debugObj.m_endColor = endColor;
	debugObj.m_mode = mode;
	debugObj.m_rasterizerMode = RasterizerMode::SOLID_CULL_BACK;
	l_debugObjects.push_back(debugObj);
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldWireArrow(
	Vec3 const& startPos,
	Vec3 const& endPos,
	float radius,
	float duration,
	Rgba8 const& startColor,
	Rgba8 const& endColor,
	DebugRenderMode mode
) {
	DebugObject debugObj;
	AddVertexForArrow3D(debugObj.m_vertices, startPos, endPos, radius, startColor);
	debugObj.m_timer = Timer(duration);
	debugObj.m_duration = duration;
	debugObj.m_startColor = startColor;
	debugObj.m_endColor = endColor;
	debugObj.m_mode = mode;
	debugObj.m_rasterizerMode = RasterizerMode::WIREFRAME_CULL_BACK;
	l_debugObjects.push_back(debugObj);
}

//-----------------------------------------------------------------------------------------------
void DebugAddBasis(
	Mat44 const& transform,
	float duration,
	float length,
	float radius,
	float colorScale,
	float alphaScale,
	DebugRenderMode mode
) {
	DebugAddWorldArrow(
		transform.GetTranslation3D(),
		transform.GetTranslation3D() + transform.GetIBasis3D() * length,
		radius,
		duration,
		Rgba8(static_cast<unsigned char>(255.f * colorScale), 0, 0, static_cast<unsigned char>(255.f * alphaScale)),
		Rgba8(static_cast<unsigned char>(255.f * colorScale), 0, 0, static_cast<unsigned char>(255.f * alphaScale)),
		mode
	);

	DebugAddWorldArrow(
		transform.GetTranslation3D(),
		transform.GetTranslation3D() + transform.GetJBasis3D() * length,
		radius,
		duration,
		Rgba8(0, static_cast<unsigned char>(255.f * colorScale), 0, static_cast<unsigned char>(255.f * alphaScale)),
		Rgba8(0, static_cast<unsigned char>(255.f * colorScale), 0, static_cast<unsigned char>(255.f * alphaScale)),
		mode
	);

	DebugAddWorldArrow(
		transform.GetTranslation3D(),
		transform.GetTranslation3D() + transform.GetKBasis3D() * length,
		radius,
		duration,
		Rgba8(0, 0, static_cast<unsigned char>(255.f * colorScale), static_cast<unsigned char>(255.f * alphaScale)),
		Rgba8(0, 0, static_cast<unsigned char>(255.f * colorScale), static_cast<unsigned char>(255.f * alphaScale)),
		mode
	);
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldBasis(
	Mat44 const& transform,
	float duration,
	DebugRenderMode mode
) {
	DebugAddBasis(transform, duration, 1.f, 0.125f, 1.f, 1.f, mode);
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldText(
	std::string const& text,
	Mat44 const& transform,
	float texHeight,
	Vec2 const& alignment,
	float duration,
	Rgba8 const& startColor,
	Rgba8 const& endColor,
	DebugRenderMode mode
){
	DebugObject debugObj;
	l_font->AddVertsForText3DAtOriginXForward(debugObj.m_vertices, texHeight, text, startColor, 1.f, alignment);
	debugObj.m_timer = Timer(duration);
	debugObj.m_duration = duration;
	debugObj.m_startColor = startColor;
	debugObj.m_endColor = endColor;
	debugObj.m_mode = mode;
	debugObj.m_rasterizerMode = RasterizerMode::SOLID_CULL_BACK;
	debugObj.m_isText = true;
	Mat44 textTransform = transform;
	TransformVertexArray3D(debugObj.m_vertices, transform);
	l_debugObjects.push_back(debugObj);
}

//-----------------------------------------------------------------------------------------------
void DebugAddWorldBillboardText(
	std::string const& text,
	Vec3 const& origin,
	float texHeight,
	Vec2 const& alignment,
	float duration,
	Rgba8 const& startColor,
	Rgba8 const& endColor,
	DebugRenderMode mode
) {
	DebugObject debugObj;
	l_font->AddVertsForText3DAtOriginXForward(debugObj.m_vertices, texHeight, text, startColor, 1.f, alignment);
	debugObj.m_timer = Timer(duration);
	debugObj.m_duration = duration;
	debugObj.m_startColor = startColor;
	debugObj.m_endColor = endColor;
	debugObj.m_mode = mode;
	debugObj.m_billboardType = BillboardType::FULL_FACING;
	debugObj.m_rasterizerMode = RasterizerMode::SOLID_CULL_BACK;
	debugObj.m_isText = true;
	debugObj.m_position = origin;
	l_debugObjects.push_back(debugObj);
}

//-----------------------------------------------------------------------------------------------
void DebugAddScreenText(
	std::string const& text,
	AABB2 const& box,
	float cellHeight,
	Vec2 const& alignment,
	float duration,
	Rgba8 const& startColor,
	Rgba8 const& endColor
) {
	DebugMessage debugMsg;
	l_font->AddVertsForTextBox2D(debugMsg.m_vertices, text, box, cellHeight, startColor, 1.f, alignment);
	debugMsg.m_text = text;
	debugMsg.m_timer = Timer(duration);
	debugMsg.m_duration = duration;
	debugMsg.m_startColor = startColor;
	debugMsg.m_endColor = endColor;
	l_debugMessages.push_back(debugMsg);
}

//------------------------------------------------------------------------------------------------
void DebugAddMessage(
	std::string const& text,
	float duration,
	Rgba8 const& startColor,
	Rgba8 const& endColor
) {
	DebugMessage debugMsg;
	debugMsg.m_text = text;
	debugMsg.m_timer = Timer(duration);
	debugMsg.m_duration = duration;
	debugMsg.m_startColor = startColor;
	debugMsg.m_endColor = endColor;
	l_debugMessages.push_back(debugMsg);
}

//-------------------------------------------------------------------------------------------------
bool Command_DebugRenderClear([[maybe_unused]] EventArgs& args) {
	DebugRenderClear();
	return true;
}

//--------------------------------------------------------------------------------------------------
bool Command_DebugRenderToggle([[maybe_unused]] EventArgs& args) {
	l_isVisible = !l_isVisible;
	return true;

}