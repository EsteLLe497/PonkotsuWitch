// =========================================================
// explosionEffect.h ゲームシーン背景制御
// 
// 制作者:		日付：
// =========================================================



// =========================================================
// マクロ定義
// =========================================================

#include "main.h"
#define MAX_explosionEffect (500)

// =========================================================
// 構造体宣言
// =========================================================
struct EXPLOSIONE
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
void InitializeexplosionEffect(void);
void UpdateexplosionEffect(void);
void DrawexplosionEffect(void);
void FinalizeexplosionEffect(void);
void SetexplosionEffect(Float2 p, Float2 s);
EXPLOSIONE* GetexplosionEffect(void);


