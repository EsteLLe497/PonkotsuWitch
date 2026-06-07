// =========================================================
// titlebg.cpp タイトルシーン制御
// 
// 制作者:		日付：
// =========================================================
#include "main.h"
#include "texture.h"
#include "sprite.h"
#include "controller.h"
#include "titlebg.h"
#include"fade.h"

// =========================================================
// グローバル変数
// =========================================================
TITLEBG titlebg;	// タイトルシーンの実体
unsigned int TitlebgtextureId;	// テクスチャID


// =========================================================
// タイトルシーン初期化
// =========================================================
void InitializeTitlebg(void)
{
	titlebg.pos = MakeFloat2(0.0f, 0.0f);		// 座標
	titlebg.size = MakeFloat2(SCREEN_WIDTH, SCREEN_HEIGHT);		// サイズ
	titlebg.use = true;		// 使用フラグ

	// テクスチャ読み込み
	TitlebgtextureId = LoadTexture("rom:/title.tga");
}

// =========================================================
// タイトルシーン更新
// =========================================================
void UpdateTitlebg(void)
{

}

// =========================================================
// タイトルシーン描画
// =========================================================
void DrawTitlebg(void)
{
	if (titlebg.use)
	{
		DrawSpriteQuad(
			titlebg.pos.x, titlebg.pos.y,
			titlebg.size.x, titlebg.size.y,
			TitlebgtextureId
		);
	}
}

// =========================================================
// タイトルシーン終了処理
// =========================================================
void FinalizeTitlebg(void)
{
	UnloadTexture(TitlebgtextureId);
}





