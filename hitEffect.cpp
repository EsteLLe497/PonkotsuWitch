// =========================================================
// hitEffect.cpp ゲームシーン制御
// 
// 制作者:		日付：
// =========================================================
#include "main.h"
#include "texture.h"
#include "sprite.h"
#include "controller.h"
#include "hitEffect.h"


// =========================================================
// マクロ定義
// =========================================================
#define PATTERN  (18.0f)
#define U (5)
#define V (4)
#define UW (1.0f/U)
#define VH (1.0f/V)


// =========================================================
// グローバル変数
// =========================================================
HITE hitEffect[MAX_hitEffect];	// ゲームシーンの実体
unsigned int hitEffecttextureId;	// テクスチャID


// =========================================================
// 初期化
// =========================================================
void InitializehitEffect(void)
{
	for (int i=0; i < MAX_hitEffect; i++) 
	{
		hitEffect[i].pos = MakeFloat2(100.0f, 0.0f);		// 座標
		hitEffect[i].size = MakeFloat2(200.0f, 200.0f);		// サイズ
		hitEffect[i].frame = 0;                             //フレーム
		hitEffect[i].use = false;		// 使用フラグ
	}
	// テクスチャ読み込み
	hitEffecttextureId = LoadTexture("rom:/Hit1.tga");

}

// =========================================================
// ゲームシーン更新
// =========================================================
void UpdatehitEffect(void)
{
	for (int i = 0; i < PATTERN; i++)
	{
		hitEffect[i].frame++;

		if (hitEffect[i].frame >= PATTERN)
		{
			hitEffect[i].use = false;
		}
	
	}

}

// =========================================================
// ゲームシーン描画
// =========================================================
void DrawhitEffect(void)
{
	for (int i=0; i < MAX_hitEffect; i++)
	{
		if (hitEffect[i].use)
		{
			DrawSpriteQuadscrollAnimation
			(
				hitEffect[i].pos.x, hitEffect[i].pos.y,
				hitEffect[i].size.x, hitEffect[i].size.y,
				(hitEffect[i].frame%U)*UW,
				(hitEffect[i].frame /U)*VH,
				UW, VH,
				hitEffecttextureId
			);
		}
	}
}

// =========================================================
// ゲームシーン終了処理
// =========================================================
void FinalizehitEffect(void)
{
	UnloadTexture(hitEffecttextureId);
}

// =========================================================
// ブロックのセッター
// =========================================================
void SethitEffect(Float2 p, Float2 s)
{
	for (int i=0; i < MAX_hitEffect; i++)
	{
		if (!hitEffect[i].use)
		{
			hitEffect[i].pos = p;
			hitEffect[i].size = s;
			hitEffect[i].frame = 0;
			hitEffect[i].use = true;

			break;
		}
		
	}
}

// =========================================================
// ブロックのゲッター
// =========================================================
HITE* GethitEffect(void)
{
	for (int i = 0; i < MAX_hitEffect; i++)
	{
		if (hitEffect[i].use)
		{
			return &hitEffect[i]; // 使用中のブロックのポインタを返す
		}
	}
	return nullptr; // 使用中ブロックが無い場合は nullptr を返す
}