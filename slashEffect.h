// =========================================================
// explosionEffect.h ゲームシーン背景制御
// 
// 制作者:		日付：
// =========================================================



// =========================================================
// マクロ定義
// =========================================================

#include "main.h"
#define MAX_slashEffect (500)

// =========================================================
// 構造体宣言
// =========================================================
struct SLASHE
{
	Float2 pos;		// 座標
	Float2 size;	// サイズ
	int frame;      //フレーム
	bool use;		// 使用フラグ
};

// =========================================================
// プロトタイプ宣言
// =========================================================

#pragma once
void InitializeslashEffect(void);
void UpdateslashEffect(void);
void DrawslashEffect(void);
void FinalizeslashEffect(void);
void SetslashEffect(Float2 p, Float2 s);
SLASHE* GetslashEffect(void);


