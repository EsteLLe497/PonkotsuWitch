#pragma once

namespace GameButton
{
	struct A { static const int Index = 0; };
	struct B { static const int Index = 1; };
	struct X { static const int Index = 2; };
	struct Y { static const int Index = 3; };
	struct Plus { static const int Index = 4; };
	struct Left { static const int Index = 5; };
	struct Right { static const int Index = 6; };
	struct Up { static const int Index = 7; };
	struct Down { static const int Index = 8; };
	struct L { static const int Index = 9; };
	struct R { static const int Index = 10; };
	struct ZL { static const int Index = 11; };
	struct ZR { static const int Index = 12; };
}

void InitController();
void UninitController();
void UpdateController();

bool GetControllerPress(int button);
bool GetControllerTrigger(int button);

Float2 GetControllerLeftStick();
Float2 GetControllerRightStick();

void SetControllerLeftVibration(int frame);
void SetControllerRightVibration(int frame);

Float3 GetControllerLeftAcceleration();
Float3 GetControllerRightAcceleration();
Float3 GetControllerLeftAngle();
Float3 GetControllerRightAngle();

bool GetControllerTouchScreen();
Float2 GetControllerTouchScreenPosition();
