// =========================================================
// loadbg.cpp タイトルシーン制御
// 
// 制作者:		日付：
// =========================================================
#include "main.h"
#include "texture.h"
#include "sprite.h"
#include "controller.h"
#include "loadbg.h"
#include"fade.h"
#include"hat.h"

// =========================================================
// グローバル変数
// =========================================================
LOADBG loadbg;	// タイトルシーンの実体
unsigned int LoadbgtextureId;	// テクスチャID


// =========================================================
// タイトルシーン初期化
// =========================================================
void InitializeLoadbg(void)
{
	loadbg.pos = MakeFloat2(0.0f, 0.0f);		// 座標
	loadbg.size = MakeFloat2(SCREEN_WIDTH, SCREEN_HEIGHT);		// サイズ
	loadbg.use = true;		// 使用フラグ

	// テクスチャ読み込み
	LoadbgtextureId = LoadTexture("rom:/clear.tga");
}

// =========================================================
// タイトルシーン更新
// =========================================================
void UpdateLoadbg(void)
{

	if (GetControllerTrigger(GameButton::Plus::Index))
	{
		StartFade();
	}

	UpdateHat();
}

// =========================================================
// タイトルシーン描画
// =========================================================
void DrawLoadbg(void)
{
	if (loadbg.use)
	{
		DrawSpriteQuad(
			loadbg.pos.x, loadbg.pos.y,
			loadbg.size.x, loadbg.size.y,
			LoadbgtextureId
		);

		Float2 pos;
		pos.x = 600;
		pos.y = 300;

		Float2 size;
		size.x = 1000;
		size.y = 1000;

		SetHat(pos,size);
	}
}

// =========================================================
// タイトルシーン終了処理
// =========================================================
void FinalizeLoadbg(void)
{
	UnloadTexture(LoadbgtextureId);
}





