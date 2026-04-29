#pragma once
#include "Engine/Input/KeyButtonState.hpp"
#include "Engine/Input/XboxController.hpp"
#include "Engine/Math/Vec2.hpp"

class NamedStrings;


//-----------------------------------------------------------------------------------------------------
extern unsigned char const KEYCODE_F1;
extern unsigned char const KEYCODE_F2;
extern unsigned char const KEYCODE_F3;
extern unsigned char const KEYCODE_F4;
extern unsigned char const KEYCODE_F5;
extern unsigned char const KEYCODE_F6;
extern unsigned char const KEYCODE_F7;
extern unsigned char const KEYCODE_F8;
extern unsigned char const KEYCODE_F9;
extern unsigned char const KEYCODE_F10;
extern unsigned char const KEYCODE_F11;
extern unsigned char const KEYCODE_F12;
extern unsigned char const KEYCODE_ESC;
extern unsigned char const KEYCODE_SPACE;
extern unsigned char const KEYCODE_LEFT_MOUSE;
extern unsigned char const KEYCODE_RIGHT_MOUSE;
extern unsigned char const KEYCODE_SHIFT;
extern unsigned char const KEYCODE_EQUALS;
extern unsigned char const KEYCODE_TILDE; //VK_OEM_3
extern unsigned char const KEYCODE_UPARROW;
extern unsigned char const KEYCODE_DOWNARROW;
extern unsigned char const KEYCODE_LEFTARROW;
extern unsigned char const KEYCODE_RIGHTARROW;
extern unsigned char const KEYCODE_ENTER;
extern unsigned char const KEYCODE_BACKSPACEE;
extern unsigned char const KEYCODE_INSERT;
extern unsigned char const KEYCODE_DELETE;
extern unsigned char const KEYCODE_HOME;
extern unsigned char const KEYCODE_END;
extern unsigned char const KEYCODE_LEFT_BRACKET;
extern unsigned char const KEYCODE_RIGHT_BRACKET;

//-----------------------------------------------------------------------------------------------------
constexpr int NUM_KEYCODES = 256;
constexpr int NUM_XBOX_CONTROLLERS = 4;

//-----------------------------------------------------------------------------------------------------
enum class CursorMode {
	POINTER,
	FPS,
	COUNT
};

struct CursorState {
	Vec2 m_cusorClientDelta;
	Vec2 m_cusorClientPosition;
	Vec2 m_privousCursorClientPosition;

	CursorMode m_currentMode = CursorMode::POINTER;
};

struct InputConfig {
	bool	m_isEnabled = true;
};

//-----------------------------------------------------------------------------------------------------
class InputSystem {
public:
	InputSystem(InputConfig const& config);
	~InputSystem();
	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();

	bool WasKeyJustPressed(unsigned char keyCode);
	bool WasKeyJustReleased(unsigned char keyCode);
	bool IsKeyDown(unsigned char keyCode);
	static bool InputSystem_HandleKeyPressed(NamedStrings& args);
	static bool InputSystem_HandleKeyReleased(NamedStrings& args);
	XboxController const& GetController(int controllerID);

	void SetCursorMode(CursorMode cursorMode);
	Vec2 GetCursorClientDelta() const;
	Vec2 GetCursorClientPosition() const;
	Vec2 GetCursorNormalizedPosition() const;

	void SetCursorToClientCenter() const;
	void SetFlydigiAdaptiveTrigger(
		int leftTriggerMode = 0, int ltp1 = 0, int ltp2 = 0, int ltp3 = 0, int ltp4 = 0, 
		int rightTriggerMode = 0, int rtp1 = 0, int rtp2 = 0, int rtp3 = 0, int rtp4 = 0,
		int coverPort = 7878 //What Flydigi used for cyber punk 2077
	);

public:
	InputConfig m_config;

protected:
	KeyButtonState m_keyStates[NUM_KEYCODES];
	XboxController m_controllers[NUM_XBOX_CONTROLLERS] = {0, 1, 2, 3};
	CursorState m_cursorState;
};