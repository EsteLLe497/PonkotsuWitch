// =========================================================
// gamebg.cpp ゲームシーン制御
// 
// 制作者:		日付：
// =========================================================
#include "main.h"
#include "texture.h"
#include "sprite.h"
#include "controller.h"
#include "gamebg.h"

// =========================================================
// グローバル変数
// =========================================================
GAMEBG gamebg;	// ゲームシーンの実体
unsigned int GamebgtextureId;	// テクスチャID


// =========================================================
// ゲームシーン初期化
// =========================================================
void InitializeGamebg(void)
{
	gamebg.pos = MakeFloat2(0.0f, 0.0f);		// 座標
	gamebg.size = MakeFloat2(SCREEN_WIDTH, SCREEN_HEIGHT);		// サイズ
	gamebg.use = true;		// 使用フラグ

	// テクスチャ読み込み
	GamebgtextureId = LoadTexture("rom:/bg02.tga");
}

// =========================================================
// ゲームシーン更新
// =========================================================
void UpdateGamebg(void)
{
	SetScreenOffset(0.0f, 0.0f);

}

// =========================================================
// ゲームシーン描画
// =========================================================
void DrawGamebg(void)
{
	if (gamebg.use)
	{
		DrawSpriteQuadUVScroll(
			gamebg.pos.x, gamebg.pos.y,
			gamebg.size.x, gamebg.size.y,
			GamebgtextureId
		);

	}
}

// =========================================================
// ゲームシーン終了処理
// =========================================================
void FinalizeGamebg(void)
{
	UnloadTexture(GamebgtextureId);
}





