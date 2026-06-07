// =========================================================
// hat.cpp ゲームシーン制御
// 
// 制作者:		日付：
// =========================================================
#include "main.h"
#include "texture.h"
#include "sprite.h"
#include "controller.h"
#include "hat.h"


// =========================================================
// マクロ定義
// =========================================================
#define PATTERN  (2.0f)
#define U (3)
#define V (1)
#define UW (1.0f/U)
#define VH (1.0f/V)


// =========================================================
// グローバル変数
// =========================================================
HAT hat[MAX_HAT];	// ゲームシーンの実体
unsigned int HattextureId;	// テクスチャID


// =========================================================
// 初期化
// =========================================================
void InitializeHat(void)
{
	for (int i=0; i < MAX_HAT; i++) 
	{
		hat[i].pos = MakeFloat2(100.0f, 100.0f);		// 座標
		hat[i].size = MakeFloat2(200.0f, 200.0f);		// サイズ
		hat[i].frame = 0;                             //フレーム
		hat[i].use = false;		// 使用フラグ
	}
	// テクスチャ読み込み
	HattextureId = LoadTexture("rom:/hat.tga");

}

// =========================================================
// ゲームシーン更新
// =========================================================
void UpdateHat(void)
{
	for (int i = 0; i < PATTERN; i++)
	{
		hat[i].frame++;

		if (hat[i].frame >= PATTERN)
		{
			hat[i].frame = 0;
		}
	
	}

}

// =========================================================
// ゲームシーン描画
// =========================================================
void DrawHat(void)
{
	for (int i=0; i < MAX_HAT; i++)
	{
		if (hat[i].use)
		{
			DrawSpriteQuadAnimation
			(
				hat[i].pos.x, hat[i].pos.y,
				hat[i].size.x, hat[i].size.y,
				(hat[i].frame%U)*UW,
				(hat[i].frame /U)*VH,
				UW, VH,
				HattextureId
			);
		}
	}
}

// =========================================================
// ゲームシーン終了処理
// =========================================================
void FinalizeHat(void)
{
	UnloadTexture(HattextureId);
}

// =========================================================
// ブロックのセッター
// =========================================================
void SetHat(Float2 p, Float2 s)
{
	for (int i=0; i < MAX_HAT; i++)
	{
		if (!hat[i].use)
		{
			hat[i].pos = p;
			hat[i].size = s;
			hat[i].frame = 0;
			hat[i].use = true;

			break;
		}
		
	}
}

// =========================================================
// ブロックのゲッター
// =========================================================
HAT* GetHat(void)
{
	for (int i = 0; i < MAX_HAT; i++)
	{
		if (hat[i].use)
		{
			return &hat[i]; // 使用中のブロックのポインタを返す
		}
	}
	return nullptr; // 使用中ブロックが無い場合は nullptr を返す
}