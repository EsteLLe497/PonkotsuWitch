// =========================================================
// raye.cpp ゲームシーン制御
// 
// 制作者:		日付：
// =========================================================
#include "main.h"
#include "texture.h"
#include "sprite.h"
#include "controller.h"
#include "rayEhhect.h"
#include"player.h"
#include"collision.h"
#include"score.h"
#include"enemy.h"
#include"damage.h"

// =========================================================
// マクロ定義
// =========================================================
#define PATTERN  (19.0f)
#define U (5)
#define V (4)
#define UW (1.0f/U)
#define VH (1.0f/V)


// =========================================================
// グローバル変数
// =========================================================
RAYE raye[MAX_RAYE];	// ゲームシーンの実体
unsigned int RayetextureId;	// テクスチャID


// =========================================================
// 初期化
// =========================================================
void InitializeRaye(void)
{
	for (int i = 0; i < MAX_RAYE; i++)
	{
		raye[i].pos = MakeFloat2(100.0f, 0.0f);		// 座標
		raye[i].size = MakeFloat2(200.0f, 200.0f);		// サイズ
		raye[i].frame = 0;
		raye[i].use = false;		// 使用フラグ
	}
	// テクスチャ読み込み
	RayetextureId = LoadTexture("rom:/raye.tga");

}

// =========================================================
// ゲームシーン更新
// =========================================================
void UpdateRaye(void)
{


	for (int i = 0; i < PATTERN; i++)
	{
		raye[i].frame++;

		if (raye[i].frame >= PATTERN)
		{
			raye[i].use = false;
		}


	}


}

// =========================================================
// ゲームシーン描画
// =========================================================
void DrawRaye(void)
{
	for (int i = 0; i < MAX_RAYE; i++)
	{
		if (raye[i].use)
		{
			DrawSpriteQuadscrollAnimation
			(
				raye[i].pos.x, raye[i].pos.y,
				raye[i].size.x, raye[i].size.y,
				(raye[i].frame % U) * UW,
				(raye[i].frame / U) * VH,
				UW, VH,
				RayetextureId
			);
		}
	}
}

// =========================================================
// ゲームシーン終了処理
// =========================================================
void FinalizeRaye(void)
{
	UnloadTexture(RayetextureId);
}

// =========================================================
// ブロックのセッター
// =========================================================
void SetRaye(Float2 p, Float2 s)
{
	for (int i = 0; i < MAX_RAYE; i++)
	{
		if (!raye[i].use)
		{
			raye[i].pos = p;
			raye[i].size = s;
			raye[i].use = true;

			break;
		}

	}
}

// =========================================================
// ブロックのゲッター
// =========================================================
RAYE* GetRaye(void)
{
	for (int i = 0; i < MAX_RAYE; i++)
	{
		if (raye[i].use)
		{
			return &raye[i]; // 使用中のブロックのポインタを返す
		}
	}
	return nullptr; // 使用中ブロックが無い場合は nullptr を返す
}