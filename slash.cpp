// =========================================================
// slash.cpp ゲームシーン制御
// 
// 制作者:		日付：
// =========================================================
#include "main.h"
#include "texture.h"
#include "sprite.h"
#include"game.h"
#include "controller.h"
#include "slash.h"
#include"player.h"
#include"collision.h"
#include"explosion.h"
#include"score.h"
#include"enemy.h"
#include"slashEffect.h"
#include"damage.h"
#include"sound.h"

// =========================================================
// グローバル変数
// =========================================================
SLASH slash[MAX_SLASH];	// ゲームシーンの実体
unsigned int SlashtextureId;	// テクスチャID


// =========================================================
// 初期化
// =========================================================
void InitializeSlash(void)
{
	for (int i=0; i < MAX_SLASH; i++) 
	{
		slash[i].pos = MakeFloat2(100.0f, 0.0f);		// 座標
		slash[i].size = MakeFloat2(200.0f, 200.0f);		// サイズ
		slash[i].use = false;		// 使用フラグ
	}
	// テクスチャ読み込み
	SlashtextureId = LoadTexture("rom:/slash.tga");

}

// =========================================================
// ゲームシーン更新
// =========================================================
void UpdateSlash(void)
{

	for (int i = 0; i < MAX_SLASH; i++)
	{
		if (slash[i].use)
		{
			//スラッシュと敵の当たり判定
			ENEMY* pEnemy = GetEnemy();

			SetslashEffect(slash[i].pos, MakeFloat2(300, 300));

			if (CheckCircleCollider(slash[i].pos,pEnemy->pos,slash[i].size.x/2,pEnemy->size.x/2))
			{
			
				AddDamage(300);
				AddScore(300,pEnemy->pos);
				GetEnemy()->HP -= 300;
				SetControllerRightVibration(15);
				AddHitImpact(300.0f);

			
			}
			slash[i].use = false;
		}
	}

}

// =========================================================
// ゲームシーン描画
// =========================================================
void DrawSlash(void)
{
	for (int i=0; i < MAX_SLASH; i++)
	{
		if (slash[i].use)
		{
			DrawSpriteQuadscroll
			(
				slash[i].pos.x, slash[i].pos.y,
				slash[i].size.x, slash[i].size.y,
				SlashtextureId
			);
		}
	}
}

// =========================================================
// ゲームシーン終了処理
// =========================================================
void FinalizeSlash(void)
{
	UnloadTexture(SlashtextureId);
}

// =========================================================
// ブロックのセッター
// =========================================================
void SetSlash(Float2 p, Float2 s)
{
	/*PlaySE(WSD_VATTACK2);*/
	/*PlaySE(WSD_3NOYATU);*/
	for (int i=0; i < MAX_SLASH; i++)
	{
		 
		if (!slash[i].use)
		{
			slash[i].pos = p;
			slash[i].size = s;
			slash[i].use = true;

			break;
		}
		
	}
}

// =========================================================
// ブロックのゲッター
// =========================================================
SLASH* GetSlash(void)
{
	for (int i = 0; i < MAX_SLASH; i++)
	{
		if (slash[i].use)
		{
			return &slash[i]; // 使用中のブロックのポインタを返す
		}
	}
	return nullptr; // 使用中ブロックが無い場合は nullptr を返す
}