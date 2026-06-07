// =========================================================
// explosion.cpp ゲームシーン制御
// 
// 制作者:		日付：
// =========================================================
#include "main.h"
#include "texture.h"
#include "sprite.h"
#include"game.h"
#include "controller.h"
#include "explosion.h"
#include"player.h"
#include"collision.h"
#include"score.h"
#include"enemy.h"
#include"explosionEffect.h"
#include"damage.h"
#include"sound.h"

// =========================================================
// グローバル変数
// =========================================================
EXPLOSION explosion[MAX_EXPLOSION];	// ゲームシーンの実体
unsigned int ExplosiontextureId;	// テクスチャID


// =========================================================
// 初期化
// =========================================================
void InitializeExplosion(void)
{
	for (int i = 0; i < MAX_EXPLOSION; i++)
	{
		explosion[i].pos = MakeFloat2(100.0f, 0.0f);		// 座標
		explosion[i].size = MakeFloat2(200.0f, 200.0f);		// サイズ
		explosion[i].use = false;		// 使用フラグ
	}
	// テクスチャ読み込み
	ExplosiontextureId = LoadTexture("rom:/Gun2.tga");

}

// =========================================================
// ゲームシーン更新
// =========================================================
void UpdateExplosion(void)
{

	for (int i = 0; i < MAX_EXPLOSION; i++)
	{
		if (explosion[i].use)
		{
			//スラッシュと敵の当たり判定
			ENEMY* pEnemy = GetEnemy();

			SetexplosionEffect(explosion[i].pos, MakeFloat2(800, 800));

			if (CheckCircleCollider(explosion[i].pos, pEnemy->pos, explosion[i].size.x / 2, pEnemy->size.x / 2))
			{

				AddDamage(1000);
				AddScore(1000,pEnemy->pos);
				GetEnemy()->HP -= 1000;
				AddHitImpact(1000.0f);
			}
			explosion[i].use = false;
		}
	}

}

// =========================================================
// ゲームシーン描画
// =========================================================
void DrawExplosion(void)
{
	for (int i = 0; i < MAX_EXPLOSION; i++)
	{
		if (explosion[i].use)
		{
			DrawSpriteQuadscroll
			(
				explosion[i].pos.x, explosion[i].pos.y,
				explosion[i].size.x, explosion[i].size.y,
				ExplosiontextureId
			);
		}
	}
}

// =========================================================
// ゲームシーン終了処理
// =========================================================
void FinalizeExplosion(void)
{
	UnloadTexture(ExplosiontextureId);
}

// =========================================================
// ブロックのセッター
// =========================================================
void SetExplosion(Float2 p, Float2 s)
{
	for (int i = 0; i < MAX_EXPLOSION; i++)
	{
		PlaySE(WSD_VEXP);
		PlaySE(WSD_EX);
		SetControllerRightVibration(15);
		if (!explosion[i].use)
		{
			explosion[i].pos = p;
			explosion[i].size = s;
			explosion[i].use = true;

			break;
		}

	}
}

// =========================================================
// ブロックのゲッター
// =========================================================
EXPLOSION* GetExplosion(void)
{
	for (int i = 0; i < MAX_EXPLOSION; i++)
	{
		if (explosion[i].use)
		{
			return &explosion[i]; // 使用中のブロックのポインタを返す
		}
	}
	return nullptr; // 使用中ブロックが無い場合は nullptr を返す
}