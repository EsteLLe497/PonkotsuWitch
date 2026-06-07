// =========================================================
// game.cpp ゲームシーン制御
// 
// 制作者:		日付：
// =========================================================
#include "main.h"
#include "game.h"
#include"controller.h"
#include "player.h"
#include "gamebg.h"
#include "block.h"
#include "sprite.h"
#include"item.h"
#include"explosion.h"
#include"score.h"
#include"fade.h"
#include"enemy.h"
#include"hitbox.h"
#include"effect.h"
#include"slash.h"
#include"cursor.h"
#include"slashEffect.h"
#include"explosionEffect.h"
#include"projectile.h"
#include"hitEffect.h"
#include"damage.h"
#include"rayEhhect.h"
#include"sound.h"

namespace
{
	int hitStopFrame = 0;

	float ClampFloat(float value, float minValue, float maxValue)
	{
		if (value < minValue) return minValue;
		if (value > maxValue) return maxValue;
		return value;
	}
}

void AddHitImpact(float damage)
{
	float normalizedDamage = ClampFloat(damage, 0.0f, 1200.0f);
	int stopFrame = 3 + static_cast<int>(normalizedDamage / 120.0f);
	float shakePower = 4.0f + normalizedDamage / 90.0f;

	if (stopFrame > 14) stopFrame = 14;
	if (shakePower > 22.0f) shakePower = 22.0f;

	if (hitStopFrame < stopFrame)
	{
		hitStopFrame = stopFrame;
	}
	StartScreenShake(stopFrame + 6, shakePower);
}


// =========================================================
// ゲームシーン初期化
// =========================================================
int GameMapChip[MAPCHIP_NUM_Y][MAPCHIP_NUM_X] = {
	{1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
	{1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
	{1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
	{1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
	{1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
	{1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
	{1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
	{1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
	{1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
	{1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
	{1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
	{1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
};

	



// =========================================================
// ゲームシーン初期化
// =========================================================
// 
//void InitializeGame(void)
//{
//	
//	InitializeGamebg();
//	InitializeBlock();
//	InitializePlayer();
//
//	for (int yCnt = 0; yCnt < GAME_BLOCK_NUM_Y; yCnt++)
//	{
//		for (int xCnt = 0; xCnt < GAME_BLOCK_NUM_X; xCnt++)
//		{
//			if (GameMapTip[yCnt][xCnt] == 1)
//			{
//
//			}
//		}
//	}
//}
void InitializeGame(void)
{
	InitializeScreenOffset();
	hitStopFrame = 0;

	InitializeGamebg();
	InitializeBlock();
	InitializePlayer();
	InitializeEnemy();
	InitializeItem();
	InitializeExplosion();
	InitializeScore();
	InitializeSlash();
	InitializeCursor();
	InitializeslashEffect();
	InitializeexplosionEffect();
	InitializeProjectile();
	InitializehitEffect();
	InitializeDamage();
	InitializeEffect();
	/*InitializeRaye();*/

	/*InitializeHitboxes();
	InitializeEffects();*/
	PlayBGM(GAME);
	

	

	for (int yCnt = 0; yCnt < MAPCHIP_NUM_Y; yCnt++)
	{
		for (int xCnt = 0; xCnt < MAPCHIP_NUM_X; xCnt++)
		{
			if (GameMapChip[yCnt][xCnt] == 1)
			{
				Float2 pos;
				pos.x = xCnt * GAME_BLOCK_WIDTH - SCREEN_WIDTH / 2.0f + GAME_BLOCK_WIDTH / 2.0f;
				pos.y = -yCnt * GAME_BLOCK_HIGHT + SCREEN_HEIGHT / 2.0f - GAME_BLOCK_HIGHT / 2.0f;


				Float2 size;
				size.x = GAME_BLOCK_WIDTH;
				size.y = GAME_BLOCK_HIGHT;

				SetBlock(pos, size);
			}
			else
				if (GameMapChip[yCnt][xCnt] == 2)
				{
					Float2 pos;
					pos.x = xCnt * GAME_BLOCK_WIDTH - SCREEN_WIDTH / 2.0f + GAME_BLOCK_WIDTH / 2.0f;
					pos.y = -yCnt * GAME_BLOCK_HIGHT + SCREEN_HEIGHT / 2.0f - GAME_BLOCK_HIGHT / 2.0f;


					Float2 size;
					size.x = GAME_BLOCK_WIDTH;
					size.y = GAME_BLOCK_HIGHT;

					SetItem(pos, size);
				}
		}
	}
}

// =========================================================
// ゲームシーン更新
// =========================================================
void UpdateGame(void)
{
	if (hitStopFrame > 0)
	{
		hitStopFrame--;
		UpdateScreenShake();
		return;
	}

	UpdateGamebg();
	UpdateBlock();
	UpdatePlayer();
	UpdateEnemy();
	UpdateItem();
	UpdateExplosion();
	UpdateScore();
	UpdateSlash();
	UpdateCursor();
	UpdateslashEffect();
	UpdateexplosionEffect();
	UpdateProjectile();
	UpdatehitEffect();
	UpdateDamage();
	UpdateEffect();
	UpdateScreenShake();
	/*UpdateRaye();*/
	/*UpdateHitboxes();
	UpdateEffects();
	*/

	/*if (GetControllerTrigger(GameButton::Plus::Index))
	{
		StartFade();
	}*/
	
}

// =========================================================
// ゲームシーン描画
// =========================================================
void DrawGame(void)
{
	DrawGamebg();
	
	DrawBlock();
	DrawEnemy();
	DrawItem();
	DrawExplosion();
	DrawScore();
	DrawSlash();
	DrawslashEffect();
	DrawCursor();
	DrawexplosionEffect();
	DrawProjectile();
	DrawhitEffect();
	DrawDamage();
	DrawEffect();
	DrawPlayerHP();              // 体力表示
	DrawEnemyHP();
	DrawEnemyName();
	DrawPlayer();
	DrawEnemyFlashEffect();
	/*DrawRaye();*/


	/*DrawHitboxes();
	DrawEffects();*/
}

// =========================================================
// ゲームシーン終了処理
// =========================================================
void FinalizeGame(void)
{
	FinalizeGamebg();
	FinalizePlayer();
	FinalizeBlock();
	FinalizeEnemy();
	FinalizeItem();
	FinalizeExplosion();
	FinalizeScore();
	FinalizeSlash();
	FinalizeslashEffect();
	FinalizeexplosionEffect();
	FinalizeProjectile();
	FinalizehitEffect();
	FinalizeDamage();
	/*FinalizeRaye();*/
}