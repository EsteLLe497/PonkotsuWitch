#include "main.h"
#include "controller.h"

#include <algorithm>
#include <cmath>
#include <Xinput.h>

namespace
{
	constexpr int ButtonMax = 16;
	constexpr float StickDeadZone = 0.18f;
	constexpr float TriggerDeadZone = 0.25f;
	constexpr float MouseAccelerationScale = 0.01f;

	bool g_oldButtonState[ButtonMax] = {};
	bool g_buttonState[ButtonMax] = {};
	Float2 g_leftStick = {};
	Float2 g_rightStick = {};
	Float2 g_touchPosition = {};
	Float2 g_mouseAcceleration = {};
	POINT g_oldMousePoint = {};
	bool g_hasOldMousePoint = false;
	int g_leftVibrationFrame = 0;
	int g_rightVibrationFrame = 0;
	XINPUT_STATE g_padState = {};
	bool g_isPadConnected = false;

	bool IsKeyDown(int virtualKey)
	{
		return (GetAsyncKeyState(virtualKey) & 0x8000) != 0;
	}

	void SetButton(int button, bool isPressed)
	{
		if (0 <= button && button < ButtonMax)
		{
			g_buttonState[button] = g_buttonState[button] || isPressed;
		}
	}

	float ClampFloat(float value, float minValue, float maxValue)
	{
		if (value < minValue) return minValue;
		if (value > maxValue) return maxValue;
		return value;
	}

	float NormalizeStickValue(short value, short deadZone)
	{
		float normalized = static_cast<float>(value) / 32767.0f;
		float deadZoneValue = static_cast<float>(deadZone) / 32767.0f;
		float absValue = std::fabs(normalized);
		if (absValue <= deadZoneValue)
		{
			return 0.0f;
		}

		float scaled = (absValue - deadZoneValue) / (1.0f - deadZoneValue);
		return ClampFloat(scaled, 0.0f, 1.0f) * (normalized < 0.0f ? -1.0f : 1.0f);
	}

	Float2 NormalizeStick(short x, short y, short deadZone)
	{
		Float2 stick = MakeFloat2(NormalizeStickValue(x, deadZone), NormalizeStickValue(y, deadZone));
		float length = std::sqrt(stick.x * stick.x + stick.y * stick.y);
		if (length > 1.0f)
		{
			stick.x /= length;
			stick.y /= length;
		}
		return stick;
	}

	float ClampAxis(float value)
	{
		return ClampFloat(value, -1.0f, 1.0f);
	}

	void AddStickFromDigitalInput(Float2& stick)
	{
		if (GetControllerPress(GameButton::Left::Index)) stick.x -= 1.0f;
		if (GetControllerPress(GameButton::Right::Index)) stick.x += 1.0f;
		if (GetControllerPress(GameButton::Down::Index)) stick.y -= 1.0f;
		if (GetControllerPress(GameButton::Up::Index)) stick.y += 1.0f;
		stick.x = ClampAxis(stick.x);
		stick.y = ClampAxis(stick.y);
	}

	void UpdateKeyboardMouseInput()
	{
		SetButton(GameButton::A::Index, IsKeyDown('L') || IsKeyDown(VK_LBUTTON));
		SetButton(GameButton::B::Index, IsKeyDown('K') || IsKeyDown(VK_RBUTTON));
		SetButton(GameButton::X::Index, IsKeyDown('I') || IsKeyDown(VK_MBUTTON));
		SetButton(GameButton::Y::Index, IsKeyDown('J'));
		SetButton(GameButton::Plus::Index, IsKeyDown(VK_RETURN) || IsKeyDown(VK_SPACE));
		SetButton(GameButton::Left::Index, IsKeyDown(VK_LEFT) || IsKeyDown('A'));
		SetButton(GameButton::Right::Index, IsKeyDown(VK_RIGHT) || IsKeyDown('D'));
		SetButton(GameButton::Up::Index, IsKeyDown(VK_UP) || IsKeyDown('W'));
		SetButton(GameButton::Down::Index, IsKeyDown(VK_DOWN) || IsKeyDown('S'));
		SetButton(GameButton::L::Index, IsKeyDown('Q'));
		SetButton(GameButton::R::Index, IsKeyDown('E'));
		SetButton(GameButton::ZL::Index, IsKeyDown('Z'));
		SetButton(GameButton::ZR::Index, IsKeyDown('X'));
	}

	void UpdatePadInput()
	{
		g_padState = {};
		g_isPadConnected = XInputGetState(0, &g_padState) == ERROR_SUCCESS;
		if (!g_isPadConnected)
		{
			return;
		}

		const XINPUT_GAMEPAD& pad = g_padState.Gamepad;
		SetButton(GameButton::A::Index, (pad.wButtons & XINPUT_GAMEPAD_A) != 0);
		SetButton(GameButton::B::Index, (pad.wButtons & XINPUT_GAMEPAD_B) != 0);
		SetButton(GameButton::X::Index, (pad.wButtons & XINPUT_GAMEPAD_X) != 0);
		SetButton(GameButton::Y::Index, (pad.wButtons & XINPUT_GAMEPAD_Y) != 0);
		SetButton(GameButton::Plus::Index, (pad.wButtons & XINPUT_GAMEPAD_START) != 0);
		SetButton(GameButton::Left::Index, (pad.wButtons & XINPUT_GAMEPAD_DPAD_LEFT) != 0);
		SetButton(GameButton::Right::Index, (pad.wButtons & XINPUT_GAMEPAD_DPAD_RIGHT) != 0);
		SetButton(GameButton::Up::Index, (pad.wButtons & XINPUT_GAMEPAD_DPAD_UP) != 0);
		SetButton(GameButton::Down::Index, (pad.wButtons & XINPUT_GAMEPAD_DPAD_DOWN) != 0);
		SetButton(GameButton::L::Index, (pad.wButtons & XINPUT_GAMEPAD_LEFT_SHOULDER) != 0);
		SetButton(GameButton::R::Index, (pad.wButtons & XINPUT_GAMEPAD_RIGHT_SHOULDER) != 0);
		SetButton(GameButton::ZL::Index, pad.bLeftTrigger >= static_cast<BYTE>(255 * TriggerDeadZone));
		SetButton(GameButton::ZR::Index, pad.bRightTrigger >= static_cast<BYTE>(255 * TriggerDeadZone));

		g_leftStick = NormalizeStick(pad.sThumbLX, pad.sThumbLY, XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE);
		g_rightStick = NormalizeStick(pad.sThumbRX, pad.sThumbRY, XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE);
	}

	void UpdateMousePosition()
	{
		POINT point = {};
		GetCursorPos(&point);
		HWND window = GetActiveWindow();
		if (window != nullptr)
		{
			ScreenToClient(window, &point);
			g_touchPosition.x = static_cast<float>(point.x) - SCREEN_WIDTH * 0.5f;
			g_touchPosition.y = static_cast<float>(point.y) - SCREEN_HEIGHT * 0.5f;
		}

		if (g_hasOldMousePoint && GetControllerTouchScreen())
		{
			g_mouseAcceleration.x = ClampAxis(static_cast<float>(point.x - g_oldMousePoint.x) * MouseAccelerationScale);
			g_mouseAcceleration.y = ClampAxis(static_cast<float>(point.y - g_oldMousePoint.y) * MouseAccelerationScale);
		}
		else
		{
			g_mouseAcceleration = MakeFloat2(0.0f, 0.0f);
		}

		g_oldMousePoint = point;
		g_hasOldMousePoint = true;
	}

	void UpdateVibration()
	{
		if (g_leftVibrationFrame > 0) g_leftVibrationFrame--;
		if (g_rightVibrationFrame > 0) g_rightVibrationFrame--;

		if (!g_isPadConnected)
		{
			return;
		}

		XINPUT_VIBRATION vibration = {};
		vibration.wLeftMotorSpeed = g_leftVibrationFrame > 0 ? 22000 : 0;
		vibration.wRightMotorSpeed = g_rightVibrationFrame > 0 ? 36000 : 0;
		XInputSetState(0, &vibration);
	}
}

void InitController()
{
	for (int i = 0; i < ButtonMax; i++)
	{
		g_oldButtonState[i] = false;
		g_buttonState[i] = false;
	}
	g_leftStick = MakeFloat2(0.0f, 0.0f);
	g_rightStick = MakeFloat2(0.0f, 0.0f);
	g_mouseAcceleration = MakeFloat2(0.0f, 0.0f);
	g_hasOldMousePoint = false;
}

void UninitController()
{
	XINPUT_VIBRATION vibration = {};
	XInputSetState(0, &vibration);
}

void UpdateController()
{
	for (int i = 0; i < ButtonMax; i++)
	{
		g_oldButtonState[i] = g_buttonState[i];
		g_buttonState[i] = false;
	}
	g_leftStick = MakeFloat2(0.0f, 0.0f);
	g_rightStick = MakeFloat2(0.0f, 0.0f);

	UpdateKeyboardMouseInput();
	UpdatePadInput();
	AddStickFromDigitalInput(g_leftStick);
	UpdateMousePosition();

	if (IsKeyDown(VK_ESCAPE))
	{
		PostQuitMessage(0);
	}

	UpdateVibration();
}

bool GetControllerPress(int button)
{
	return 0 <= button && button < ButtonMax && g_buttonState[button];
}

bool GetControllerTrigger(int button)
{
	return 0 <= button && button < ButtonMax && !g_oldButtonState[button] && g_buttonState[button];
}

Float2 GetControllerLeftStick()
{
	return g_leftStick;
}

Float2 GetControllerRightStick()
{
	return g_rightStick;
}

Float3 GetControllerLeftAcceleration()
{
	Float2 stick = GetControllerLeftStick();
	return MakeFloat3(stick.x, stick.y, 0.0f);
}

Float3 GetControllerRightAcceleration()
{
	Float2 stick = GetControllerRightStick();
	if (std::fabs(stick.x) < StickDeadZone && std::fabs(stick.y) < StickDeadZone)
	{
		stick = GetControllerLeftStick();
	}
	if (std::fabs(stick.x) < StickDeadZone && std::fabs(stick.y) < StickDeadZone)
	{
		stick = g_mouseAcceleration;
	}
	return MakeFloat3(stick.x, stick.y, 0.0f);
}

Float3 GetControllerLeftAngle()
{
	return GetControllerLeftAcceleration();
}

Float3 GetControllerRightAngle()
{
	return GetControllerRightAcceleration();
}

void SetControllerLeftVibration(int frame)
{
	g_leftVibrationFrame = frame;
}

void SetControllerRightVibration(int frame)
{
	g_rightVibrationFrame = frame;
}

bool GetControllerTouchScreen()
{
	return IsKeyDown(VK_LBUTTON);
}

Float2 GetControllerTouchScreenPosition()
{
	return g_touchPosition;
}
