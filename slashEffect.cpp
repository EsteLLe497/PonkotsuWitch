// =========================================================
// slashEffect.cpp ゲームシーン制御
// 
// 制作者:		日付：
// =========================================================
#include "main.h"
#include "texture.h"
#include "sprite.h"
#include "controller.h"
#include "slashEffect.h"


// =========================================================
// マクロ定義
// =========================================================
#define PATTERN  (20.0f)
#define U (5)
#define V (5)
#define UW (1.0f/U)
#define VH (1.0f/V)


// =========================================================
// グローバル変数
// =========================================================
SLASHE slashEffect[MAX_slashEffect];	// ゲームシーンの実体
unsigned int slashEffecttextureId;	// テクスチャID


// =========================================================
// 初期化
// =========================================================
void InitializeslashEffect(void)
{
	for (int i=0; i < MAX_slashEffect; i++) 
	{
		slashEffect[i].pos = MakeFloat2(100.0f, 0.0f);		// 座標
		slashEffect[i].size = MakeFloat2(200.0f, 200.0f);		// サイズ
		slashEffect[i].frame = 0;                             //フレーム
		slashEffect[i].use = false;		// 使用フラグ
	}
	// テクスチャ読み込み
	slashEffecttextureId = LoadTexture("rom:/3c.tga");

}

// =========================================================
// ゲームシーン更新
// =========================================================
void UpdateslashEffect(void)
{
	for (int i = 0; i < PATTERN; i++)
	{
		slashEffect[i].frame++;

		if (slashEffect[i].frame >= PATTERN)
		{
			slashEffect[i].use = false;
		}
	
	}

}

// =========================================================
// ゲームシーン描画
// =========================================================
void DrawslashEffect(void)
{
	for (int i=0; i < MAX_slashEffect; i++)
	{
		if (slashEffect[i].use)
		{
			DrawSpriteQuadscrollAnimation
			(
				slashEffect[i].pos.x, slashEffect[i].pos.y,
				slashEffect[i].size.x, slashEffect[i].size.y,
				(slashEffect[i].frame%U)*UW,
				(slashEffect[i].frame /U)*VH,
				UW, VH,
				slashEffecttextureId
			);
		}
	}
}

// =========================================================
// ゲームシーン終了処理
// =========================================================
void FinalizeslashEffect(void)
{
	UnloadTexture(slashEffecttextureId);
}

// =========================================================
// ブロックのセッター
// =========================================================
void SetslashEffect(Float2 p, Float2 s)
{
	for (int i=0; i < MAX_slashEffect; i++)
	{
		if (!slashEffect[i].use)
		{
			slashEffect[i].pos = p;
			slashEffect[i].size = s;
			slashEffect[i].frame = 0;
			slashEffect[i].use = true;

			break;
		}
		
	}
}

// =========================================================
// ブロックのゲッター
// =========================================================
SLASHE* GetslashEffect(void)
{
	for (int i = 0; i < MAX_slashEffect; i++)
	{
		if (slashEffect[i].use)
		{
			return &slashEffect[i]; // 使用中のブロックのポインタを返す
		}
	}
	return nullptr; // 使用中ブロックが無い場合は nullptr を返す
}