// =========================================================
// item.cpp ゲームシーン制御
// 
// 制作者:		日付：
// =========================================================
#include "main.h"
#include "texture.h"
#include "sprite.h"
#include "controller.h"
#include "item.h"
#include"player.h"
#include"collision.h"
#include"explosion.h"
#include"score.h"

// =========================================================
// グローバル変数
// =========================================================
ITEM item[MAX_ITEM];	// ゲームシーンの実体
unsigned int ItemtextureId;	// テクスチャID


// =========================================================
// 初期化
// =========================================================
void InitializeItem(void)
{
	for (int i=0; i < MAX_ITEM; i++) 
	{
		item[i].pos = MakeFloat2(100.0f, 0.0f);		// 座標
		item[i].size = MakeFloat2(200.0f, 200.0f);		// サイズ
		item[i].use = false;		// 使用フラグ
	}
	// テクスチャ読み込み
	ItemtextureId = LoadTexture("rom:/texture.tga");

}

// =========================================================
// ゲームシーン更新
// =========================================================
void UpdateItem(void)
{

	for (int i = 0; i < MAX_ITEM; i++)
	{
		if (item[i].use)
		{
			//アイテムとプレイヤーの当たり判定
			PLAYER* pPlayer = GetPlayer();

			if (CheckCircleCollider(item[i].pos,pPlayer->pos,item[i].size.x/2,pPlayer->size.x/2))
			{
				item[i].use = false;
				SetExplosion(item[i].pos,MakeFloat2(300,300));

				/*AddScore(100);*/
			}
		}
	}

}

// =========================================================
// ゲームシーン描画
// =========================================================
void DrawItem(void)
{
	for (int i=0; i < MAX_ITEM; i++)
	{
		if (item[i].use)
		{
			DrawSpriteQuadscroll
			(
				item[i].pos.x, item[i].pos.y,
				item[i].size.x, item[i].size.y,
				ItemtextureId
			);
		}
	}
}

// =========================================================
// ゲームシーン終了処理
// =========================================================
void FinalizeItem(void)
{
	UnloadTexture(ItemtextureId);
}

// =========================================================
// ブロックのセッター
// =========================================================
void SetItem(Float2 p, Float2 s)
{
	for (int i=0; i < MAX_ITEM; i++)
	{
		if (!item[i].use)
		{
			item[i].pos = p;
			item[i].size = s;
			item[i].use = true;

			break;
		}
		
	}
}

// =========================================================
// ブロックのゲッター
// =========================================================
ITEM* GetItem(void)
{
	for (int i = 0; i < MAX_ITEM; i++)
	{
		if (item[i].use)
		{
			return &item[i]; // 使用中のブロックのポインタを返す
		}
	}
	return nullptr; // 使用中ブロックが無い場合は nullptr を返す
}