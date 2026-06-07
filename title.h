// =========================================================
// title.h タイトルシーン制御
// 
// 制作者:		日付：
// =========================================================
#ifndef _TITLE_H_
#define _TITLE_H_

#define MAPCHIP_NUM_X (20)
#define MAPCHIP_NUM_Y (12)
#define TITLE_BLOCK_WIDTH  (96.0f)
#define TITLE_BLOCK_HIGHT  (96.0f)


void InitializeTitle(void);
void UpdateTitle(void);
void DrawTitle(void);
void FinalizeTitle(void);

#endif