// =========================================================
// result.cpp ゲームシーン制御
// 
// 制作者:		日付：
// =========================================================
#include "main.h"
#include "result.h"
#include "resultbg.h"
#include "sprite.h"
#include"controller.h"
#include"fade.h"
#include"sound.h"
// =========================================================
// ゲームシーン初期化
// =========================================================
int ResultMapChip[MAPCHIP_NUM_Y][MAPCHIP_NUM_X] = {
	{1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
	{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
	{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
	{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
	{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
	{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
	{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
	{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
	{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
	{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
	{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
	{1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
};

	



// =========================================================
// ゲームシーン初期化
// =========================================================
// 
//void InitializeResult(void)
//{
//	
//	InitializeResultbg();
//	InitializeBlock();
//	InitializePlayer();
//
//	for (int yCnt = 0; yCnt < RESULT_BLOCK_NUM_Y; yCnt++)
//	{
//		for (int xCnt = 0; xCnt < RESULT_BLOCK_NUM_X; xCnt++)
//		{
//			if (ResultMapTip[yCnt][xCnt] == 1)
//			{
//
//			}
//		}
//	}
//}
void InitializeResult(void)
{
	InitializeScreenOffset();

	InitializeResultbg();

	
	PlayBGM(GAMEOVER);
	PlaySE(WSD_VCLEAR);

	for (int yCnt = 0; yCnt < MAPCHIP_NUM_Y; yCnt++)
	{
		for (int xCnt = 0; xCnt < MAPCHIP_NUM_X; xCnt++)
		{
			if (ResultMapChip[yCnt][xCnt] == 1)
			{
				Float2 pos;
				pos.x = xCnt * RESULT_BLOCK_WIDTH - SCREEN_WIDTH / 2.0f + RESULT_BLOCK_WIDTH / 2.0f;
				pos.y = -yCnt * RESULT_BLOCK_HIGHT + SCREEN_HEIGHT / 2.0f - RESULT_BLOCK_HIGHT / 2.0f;


				Float2 size;
				size.x = RESULT_BLOCK_WIDTH;
				size.y = RESULT_BLOCK_HIGHT;

				
			}
			else
				if (ResultMapChip[yCnt][xCnt] == 2)
				{
					Float2 pos;
					pos.x = xCnt * RESULT_BLOCK_WIDTH - SCREEN_WIDTH / 2.0f + RESULT_BLOCK_WIDTH / 2.0f;
					pos.y = -yCnt * RESULT_BLOCK_HIGHT + SCREEN_HEIGHT / 2.0f - RESULT_BLOCK_HIGHT / 2.0f;


					Float2 size;
					size.x = RESULT_BLOCK_WIDTH;
					size.y = RESULT_BLOCK_HIGHT;

					
				}
		}
	}
}

// =========================================================
// ゲームシーン更新
// =========================================================
void UpdateResult(void)
{
	UpdateResultbg();
	
	if (GetControllerTrigger(GameButton::Plus::Index))
	{
		PlaySE(WSD_WATER_DROP2);
		StartFade();
	}
	
}

// =========================================================
// ゲームシーン描画
// =========================================================
void DrawResult(void)
{
	DrawResultbg();
}

// =========================================================
// ゲームシーン終了処理
// =========================================================
void FinalizeResult(void)
{
	FinalizeResultbg();
	
}