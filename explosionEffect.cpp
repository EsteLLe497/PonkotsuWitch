// =========================================================
// explosionEffect.cpp ゲームシーン制御
// 
// 制作者:		日付：
// =========================================================
#include "main.h"
#include "texture.h"
#include "sprite.h"
#include "controller.h"
#include "explosionEffect.h"


// =========================================================
// マクロ定義
// =========================================================
#define PATTERN  (24.0f)
#define U (5)
#define V (5)
#define UW (1.0f/U)
#define VH (1.0f/V)


// =========================================================
// グローバル変数
// =========================================================
EXPLOSIONE explosionEffect[MAX_explosionEffect];	// ゲームシーンの実体
unsigned int explosionEffecttextureId;	// テクスチャID


// =========================================================
// 初期化
// =========================================================
void InitializeexplosionEffect(void)
{
	for (int i=0; i < MAX_explosionEffect; i++) 
	{
		explosionEffect[i].pos = MakeFloat2(100.0f, 0.0f);		// 座標
		explosionEffect[i].size = MakeFloat2(200.0f, 200.0f);		// サイズ
		explosionEffect[i].frame = 0;                             //フレーム
		explosionEffect[i].use = false;		// 使用フラグ
	}
	// テクスチャ読み込み
	explosionEffecttextureId = LoadTexture("rom:/satan.tga");

}

// =========================================================
// ゲームシーン更新
// =========================================================
void UpdateexplosionEffect(void)
{
	for (int i = 0; i < PATTERN; i++)
	{
		explosionEffect[i].frame++;

		if (explosionEffect[i].frame >= PATTERN)
		{
			explosionEffect[i].use = false;
		}
	
	}

}

// =========================================================
// ゲームシーン描画
// =========================================================
void DrawexplosionEffect(void)
{
	for (int i=0; i < MAX_explosionEffect; i++)
	{
		if (explosionEffect[i].use)
		{
			DrawSpriteQuadscrollAnimation
			(
				explosionEffect[i].pos.x, explosionEffect[i].pos.y,
				explosionEffect[i].size.x, explosionEffect[i].size.y,
				(explosionEffect[i].frame%U)*UW,
				(explosionEffect[i].frame /U)*VH,
				UW, VH,
				explosionEffecttextureId
			);
		}
	}
}

// =========================================================
// ゲームシーン終了処理
// =========================================================
void FinalizeexplosionEffect(void)
{
	UnloadTexture(explosionEffecttextureId);
}

// =========================================================
// ブロックのセッター
// =========================================================
void SetexplosionEffect(Float2 p, Float2 s)
{
	for (int i=0; i < MAX_explosionEffect; i++)
	{
		if (!explosionEffect[i].use)
		{
			explosionEffect[i].pos = p;
			explosionEffect[i].size = s;
			explosionEffect[i].frame = 0;
			explosionEffect[i].use = true;

			break;
		}
		
	}
}

// =========================================================
// ブロックのゲッター
// =========================================================
EXPLOSIONE* GetexplosionEffect(void)
{
	for (int i = 0; i < MAX_explosionEffect; i++)
	{
		if (explosionEffect[i].use)
		{
			return &explosionEffect[i]; // 使用中のブロックのポインタを返す
		}
	}
	return nullptr; // 使用中ブロックが無い場合は nullptr を返す
}