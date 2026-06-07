// =========================================================
// game.h ゲームシーン制御
// 
// 制作者:		日付：
// =========================================================
#ifndef _GAME_H_
#define _GAME_H_

#define MAPCHIP_NUM_X (21)
#define MAPCHIP_NUM_Y (12)
#define GAME_BLOCK_WIDTH  (96.0f)
#define GAME_BLOCK_HIGHT  (96.0f)


void InitializeGame(void);
void UpdateGame(void);
void DrawGame(void);
void FinalizeGame(void);
void AddHitImpact(float damage);

#endif