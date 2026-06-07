// =========================================================
// resultbg.cpp ゲームシーン制御
// 
// 制作者:		日付：
// =========================================================
#include "main.h"
#include "texture.h"
#include "sprite.h"
#include "controller.h"
#include "resultbg.h"

// =========================================================
// グローバル変数
// =========================================================
RESULTBG resultbg;	// ゲームシーンの実体
unsigned int ResultbgtextureId;	// テクスチャID


// =========================================================
// ゲームシーン初期化
// =========================================================
void InitializeResultbg(void)
{
	resultbg.pos = MakeFloat2(0.0f, 0.0f);		// 座標
	resultbg.size = MakeFloat2(SCREEN_WIDTH, SCREEN_HEIGHT);		// サイズ
	resultbg.use = true;		// 使用フラグ

	// テクスチャ読み込み
	ResultbgtextureId = LoadTexture("rom:/over.tga");
}

// =========================================================
// ゲームシーン更新
// =========================================================
void UpdateResultbg(void)
{


}

// =========================================================
// ゲームシーン描画
// =========================================================
void DrawResultbg(void)
{
	if (resultbg.use)
	{
		DrawSpriteQuad(
			resultbg.pos.x, resultbg.pos.y,
			resultbg.size.x, resultbg.size.y,
			ResultbgtextureId
		);
	}
}

// =========================================================
// ゲームシーン終了処理
// =========================================================
void FinalizeResultbg(void)
{
	UnloadTexture(ResultbgtextureId);
}





