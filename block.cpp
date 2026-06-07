// =========================================================
// block.cpp ゲームシーン制御
// 
// 制作者:		日付：
// =========================================================
#include "main.h"
#include "texture.h"
#include "sprite.h"
#include "controller.h"
#include "block.h"
#include"explosion.h"

// =========================================================
// グローバル変数
// =========================================================
BLOCK block[MAX_BLOCK];	// ゲームシーンの実体
unsigned int BlocktextureId;	// テクスチャID


// =========================================================
// 初期化
// =========================================================
void InitializeBlock(void)
{
	for (int i=0; i < MAX_BLOCK; i++) 
	{
		block[i].pos = MakeFloat2(100.0f, 0.0f);		// 座標
		block[i].size = MakeFloat2(200.0f, 200.0f);		// サイズ
		block[i].use = false;		// 使用フラグ
	}
	// テクスチャ読み込み
	BlocktextureId = LoadTexture("rom:/block_01.tga");

}

// =========================================================
// ゲームシーン更新
// =========================================================
void UpdateBlock(void)
{


}

// =========================================================
// ゲームシーン描画
// =========================================================
void DrawBlock(void)
{
	for (int i=0; i < MAX_BLOCK; i++)
	{
		if (block[i].use)
		{
			DrawSpriteQuadscroll
			(
				block[i].pos.x, block[i].pos.y,
				block[i].size.x, block[i].size.y,
				BlocktextureId
			);
		}
	}
}

// =========================================================
// ゲームシーン終了処理
// =========================================================
void FinalizeBlock(void)
{
	UnloadTexture(BlocktextureId);
}

// =========================================================
// ブロックのセッター
// =========================================================
void SetBlock(Float2 p, Float2 s)
{
	for (int i=0; i < MAX_BLOCK; i++)
	{
		if (!block[i].use)
		{
			block[i].pos = p;
			block[i].size = s;
			block[i].use = true;

			break;
		}
		
	}
}

// =========================================================
// ブロックのゲッター
// =========================================================
BLOCK* GetBlock(void)
{
	for (int i = 0; i < MAX_BLOCK; i++)
	{
		if (block[i].use)
		{
			return &block[i]; // 使用中のブロックのポインタを返す
		}
	}
	return nullptr; // 使用中ブロックが無い場合は nullptr を返す
}