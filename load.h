// =========================================================
// load.h タイトルシーン制御
// 
// 制作者:		日付：
// =========================================================
#ifndef _LOAD_H_
#define _LOAD_H_

#define MAPCHIP_NUM_X (20)
#define MAPCHIP_NUM_Y (12)
#define LOAD_BLOCK_WIDTH  (96.0f)
#define LOAD_BLOCK_HIGHT  (96.0f)


void InitializeLoad(void);
void UpdateLoad(void);
void DrawLoad(void);
void FinalizeLoad(void);

#endif