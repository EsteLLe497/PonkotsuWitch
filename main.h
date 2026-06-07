// ===================================================
// main.h GM21制作用プロジェクト
// 
// 制作者：		日付：
// ===================================================
#pragma once

#include "system.h"

#define SCREEN_WIDTH (1920)
#define SCREEN_HEIGHT (1080)

#define NUM_VERTEX_QUADS		(4)	// 頂点数(四角形)


// 頂点情報
struct VERTEX_3D
{
	Float3 Position;	// 座標
	Float4 Color;		// 色
	Float2 TexCoord;	// テクスチャ座標
};


enum SCENE {
	SCENE_TITLE=0,
	SCENE_LOAD,
	SCENE_GAME,
	SCENE_RESULT,
	SCENE_MAX,

};

void SetScene(SCENE next);
SCENE CheckScene(void);