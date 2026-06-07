// =========================================================
// fade.h フェードシーン背景制御
// 
// 制作者:		日付：
// =========================================================
#pragma once
void InitializeFade(void);
void UpdateFade(void);
void DrawFade(void);
void FinalizeFade(void);
void StartFade(void);


// =========================================================
// 列挙体宣言
// =========================================================

enum STATE_FADE
{
	STATE_FADE_NONE=0,
	STATE_FADE_OUT,
	STATE_FADE_IN,
	STATE_FADE_MAX,

};

// =========================================================
// 構造体宣言
// =========================================================
struct FADE {
	Float2 pos;		// 座標
	Float2 size;	// サイズ
	Float4 color; //カラー
	STATE_FADE state;
	bool use;		// 使用フラグ
	
};

