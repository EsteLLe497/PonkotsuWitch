// =========================================================
// loadbg.h タイトルシーン背景制御
// 
// 制作者:		日付：
// =========================================================
#pragma once
void InitializeLoadbg(void);
void UpdateLoadbg(void);
void DrawLoadbg(void);
void FinalizeLoadbg(void);

// =========================================================
// 構造体宣言
// =========================================================
struct LOADBG {
	Float2 pos;		// 座標
	Float2 size;	// サイズ
	bool use;		// 使用フラグ

};

