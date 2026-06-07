// =========================================================
// result.h ゲームシーン制御
// 
// 制作者:		日付：
// =========================================================
#ifndef _RESULT_H_
#define _RESULT_H_

#define MAPCHIP_NUM_X (20)
#define MAPCHIP_NUM_Y (12)
#define RESULT_BLOCK_WIDTH  (96.0f)
#define RESULT_BLOCK_HIGHT  (96.0f)


void InitializeResult(void);
void UpdateResult(void);
void DrawResult(void);
void FinalizeResult(void);

#endif