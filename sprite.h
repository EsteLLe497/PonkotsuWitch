#pragma once


// プロトタイプ宣言
void InitSprite();
void UninitSprite();

void DrawSpriteQuad(
	float x, float y, float w, float h,
	unsigned int texNo);

void DrawSpriteQuadscroll(
	float x, float y, float w, float h,
	unsigned int texNo);

void DrawSpriteQuadscrollAnimation(
	float x, float y, float w, float h,
	float u, float v, float uw, float vh,
	unsigned int texNo);

void DrawSpriteQuadUVScroll(
	float x, float y, float w, float h,
	unsigned int texNo);

void DrawSpriteQuadAnimation(
	float x, float y, float w, float h,
	float u, float v, float uw, float vh,
	unsigned int texNo);

void DrawSpriteQuadColor(
	float x, float y, float w, float h,
	Float4 color,
	unsigned int texNo);

void InitializeScreenOffset(void);
void UpdateScreenShake(void);
void StartScreenShake(int frame, float power);
Float2 GetScreenShakeOffset(void);

void SetScreenOffset(float x, float y);

void DrawSpriteQuadscrollReverse(
	float x, float y, float w, float h,
	unsigned int texNo);

void DrawSpriteQuadRotation(
	float x, float y, float w, float h,
	float rad,
	unsigned int texNo);

void DrawSpriteQuadscrollRotatedUV(float x, float y, float w, float h, float angle,
	float u, float v, float du, float dv,
	unsigned int texId);

void DrawCircleSimple(float cx, float cy, float r, int segments);
void DrawCircleFillColor(float cx, float cy, float r, int segments, Float4 color);
void DrawRingColor(float cx, float cy, float innerR, float outerR, int segments, Float4 color);

//void DrawRect(float x, float y, float w, float h, unsigned int color);

Float2 GetScreenOffset();  
