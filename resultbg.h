// =========================================================
// resultbg.h ゲームシーン背景制御
// 
// 制作者:		日付：
// =========================================================
#pragma once
void InitializeResultbg(void);
void UpdateResultbg(void);
void DrawResultbg(void);
void FinalizeResultbg(void);

// =========================================================
// 構造体宣言
// =========================================================
struct RESULTBG {
	Float2 pos;		// 座標
	Float2 size;	// サイズ
	bool use;		// 使用フラグ
	
};

