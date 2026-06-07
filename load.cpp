// =========================================================
// load.cpp タイトルシーン制御
// 
// 制作者:		日付：
// =========================================================
#include "main.h"
#include "load.h"
#include "loadbg.h"
#include "sprite.h"
#include"controller.h"
#include"fade.h"
#include"sound.h"



void InitializeLoad(void)
{
	InitializeScreenOffset();

	InitializeLoadbg();

	PlayBGM(CLEAR);

	
}

// =========================================================
// タイトルシーン更新
// =========================================================
void UpdateLoad(void)
{
	UpdateLoadbg();

	//
	if (GetControllerTrigger(GameButton::Plus::Index))
	{
		PlaySE(WSD_WATER_DROP2);
		StartFade();
	}
}

// =========================================================
// タイトルシーン描画
// =========================================================
void DrawLoad(void)
{
	DrawLoadbg();
	
}

// =========================================================
// タイトルシーン終了処理
// =========================================================
void FinalizeLoad(void)
{
	FinalizeLoadbg();

}