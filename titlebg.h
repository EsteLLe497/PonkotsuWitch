// =========================================================
// titlebg.h タイトルシーン背景制御
// 
// 制作者:		日付：
// =========================================================
#pragma once
void InitializeTitlebg(void);
void UpdateTitlebg(void);
void DrawTitlebg(void);
void FinalizeTitlebg(void);

// =========================================================
// 構造体宣言
// =========================================================
struct TITLEBG {
	Float2 pos;		// 座標
	Float2 size;	// サイズ
	bool use;		// 使用フラグ
	
};

