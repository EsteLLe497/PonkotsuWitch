// ===================================================
// main.cpp GM21 project entry point
// ===================================================
#include "main.h"
#include "texture.h"
#include "sprite.h"
#include "controller.h"
#include "title.h"
#include "load.h"
#include "result.h"
#include "game.h"
#include "fade.h"
#include "sound.h"

#include <mmsystem.h>

void Initialize(void);
void Update(void);
void Draw(void);
void Finalize(void);

SCENE scene;

namespace
{
	constexpr double TargetFrameRate = 60.0;
	LARGE_INTEGER g_frameFrequency = {};
	LONGLONG g_nextFrameCounter = 0;

	void InitializeFrameLimiter()
	{
		timeBeginPeriod(1);
		QueryPerformanceFrequency(&g_frameFrequency);

		LARGE_INTEGER now = {};
		QueryPerformanceCounter(&now);
		g_nextFrameCounter = now.QuadPart;
	}

	void WaitNextFrame()
	{
		const LONGLONG frameCounter = static_cast<LONGLONG>(static_cast<double>(g_frameFrequency.QuadPart) / TargetFrameRate);
		g_nextFrameCounter += frameCounter;

		for (;;)
		{
			LARGE_INTEGER now = {};
			QueryPerformanceCounter(&now);
			const LONGLONG remainingCounter = g_nextFrameCounter - now.QuadPart;
			if (remainingCounter <= 0)
			{
				break;
			}

			const DWORD sleepMillisec = static_cast<DWORD>((remainingCounter * 1000) / g_frameFrequency.QuadPart);
			Sleep(sleepMillisec > 1 ? sleepMillisec - 1 : 0);
		}

		LARGE_INTEGER now = {};
		QueryPerformanceCounter(&now);
		if (now.QuadPart - g_nextFrameCounter > frameCounter)
		{
			g_nextFrameCounter = now.QuadPart;
		}
	}

	void FinalizeFrameLimiter()
	{
		timeEndPeriod(1);
	}
}

int main()
{
	Initialize();
	InitializeFrameLimiter();

	while (!ShouldCloseWindow())
	{
		PollWindowEvents();
		Update();
		Draw();

		// Enemy movement and ability cooldowns are frame-based, so keep the update loop at 60FPS.
		WaitNextFrame();
	}

	Finalize();
	FinalizeFrameLimiter();
	return 0;
}

void Initialize(void)
{
	InitSound();

	InitSystem();
	InitSprite();
	InitController();
	InitializeFade();

	scene = SCENE_TITLE;

	switch (scene)
	{
	case SCENE_TITLE:
		InitializeTitle();
		break;

	case SCENE_LOAD:
		InitializeLoad();
		break;

	case SCENE_GAME:
		InitializeGame();
		break;

	case SCENE_RESULT:
		InitializeResult();
		break;

	default:
		break;
	}
}

void Update(void)
{
	UpdateSound();
	UpdateController();
	UpdateFade();

	switch (scene)
	{
	case SCENE_TITLE:
		UpdateTitle();
		break;

	case SCENE_LOAD:
		UpdateLoad();
		break;

	case SCENE_GAME:
		UpdateGame();
		break;

	case SCENE_RESULT:
		UpdateResult();
		break;

	default:
		break;
	}
}

void Draw(void)
{
	glClearColor(0.0f, 0.0f, 0.5f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	switch (scene)
	{
	case SCENE_TITLE:
		DrawTitle();
		break;

	case SCENE_LOAD:
		DrawLoad();
		break;

	case SCENE_GAME:
		DrawGame();
		break;

	case SCENE_RESULT:
		DrawResult();
		break;

	default:
		break;
	}

	DrawFade();
	glFinish();
	SwapBuffers();
}

void Finalize(void)
{
	switch (scene)
	{
	case SCENE_TITLE:
		FinalizeTitle();
		break;

	case SCENE_LOAD:
		FinalizeLoad();
		break;

	case SCENE_GAME:
		FinalizeGame();
		break;

	case SCENE_RESULT:
		FinalizeResult();
		break;

	default:
		break;
	}

	UninitController();
	UninitSprite();
	UninitSystem();
	FinalizeFade();
	UninitSound();
}

void SetScene(SCENE next)
{
	switch (scene)
	{
	case SCENE_TITLE:
		FinalizeTitle();
		break;

	case SCENE_LOAD:
		FinalizeLoad();
		break;

	case SCENE_GAME:
		FinalizeGame();
		break;

	case SCENE_RESULT:
		FinalizeResult();
		break;

	default:
		break;
	}

	scene = next;

	switch (scene)
	{
	case SCENE_TITLE:
		InitializeTitle();
		break;

	case SCENE_LOAD:
		InitializeLoad();
		break;

	case SCENE_GAME:
		InitializeGame();
		break;

	case SCENE_RESULT:
		InitializeResult();
		break;

	default:
		break;
	}
}

SCENE CheckScene(void)
{
	return scene;
}