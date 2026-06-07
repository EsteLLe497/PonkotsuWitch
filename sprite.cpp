#include "main.h"
#include "texture.h"
#include "sprite.h"

unsigned int	g_SpriteVertexArrayObject;
unsigned int	g_SpriteVertexBuffer;
Float2 ScreenOffset; //スクロールのオフセット
int screenShakeFrame = 0;
int screenShakeMaxFrame = 0;
float screenShakePower = 0.0f;

void InitSprite()
{
	// カリングをON
	glEnable(GL_CULL_FACE);

	glGenVertexArrays(1, &g_SpriteVertexArrayObject);
	glBindVertexArray(g_SpriteVertexArrayObject);

	glEnableVertexArrayAttrib(g_SpriteVertexArrayObject, 0);
	glEnableVertexArrayAttrib(g_SpriteVertexArrayObject, 1);
	glEnableVertexArrayAttrib(g_SpriteVertexArrayObject, 2);

	glVertexAttribFormat(0, 3, GL_FLOAT, GL_FALSE, 0);
	glVertexAttribFormat(1, 4, GL_FLOAT, GL_FALSE, sizeof(Float3));
	glVertexAttribFormat(2, 2, GL_FLOAT, GL_FALSE, sizeof(Float3) + sizeof(Float4));

	glVertexAttribBinding(0, 0);
	glVertexAttribBinding(1, 0);
	glVertexAttribBinding(2, 0);


	glGenBuffers(1, &g_SpriteVertexBuffer);
	glBindBuffer(GL_ARRAY_BUFFER, g_SpriteVertexBuffer);
	glBufferData(GL_ARRAY_BUFFER, sizeof(VERTEX_3D) * 4, 0, GL_DYNAMIC_DRAW);

	glBindVertexArray(0);

}

void UninitSprite()
{
	glDeleteVertexArrays(1, &g_SpriteVertexArrayObject);
	glDeleteBuffers(1, &g_SpriteVertexBuffer);
}

//スクロール用オフセットの初期化
void InitializeScreenOffset(void)
{
	ScreenOffset = MakeFloat2(0.0f, 0.0f);
	screenShakeFrame = 0;
	screenShakeMaxFrame = 0;
	screenShakePower = 0.0f;
}

void UpdateScreenShake(void)
{
	if (screenShakeFrame > 0)
	{
		screenShakeFrame--;
	}
}

void StartScreenShake(int frame, float power)
{
	if (frame <= 0 || power <= 0.0f)
	{
		return;
	}

	if (screenShakeFrame < frame || screenShakePower < power)
	{
		screenShakeFrame = frame;
		screenShakeMaxFrame = frame;
		screenShakePower = power;
	}
}

Float2 GetScreenShakeOffset(void)
{
	if (screenShakeFrame <= 0 || screenShakeMaxFrame <= 0)
	{
		return MakeFloat2(0.0f, 0.0f);
	}

	float rate = static_cast<float>(screenShakeFrame) / static_cast<float>(screenShakeMaxFrame);
	float power = screenShakePower * rate;
	float x = sinf(static_cast<float>(screenShakeFrame) * 2.47f) * power;
	float y = cosf(static_cast<float>(screenShakeFrame) * 3.11f) * power;
	return MakeFloat2(x, y);
}

//スクロール用オフセット
void SetScreenOffset(float x, float y)
{
	//進む方向の逆にスクロールさせるためにマイナスさせる
	ScreenOffset.x -= x;
	ScreenOffset.y -= y;
}

//  四角形の描画＋スクロール
void DrawSpriteQuadscroll(
	float x, float y, float w, float h,
	unsigned int texNo)
{
	VERTEX_3D vertexQuad[4];

	//スクロール処理
	Float2 shakeOffset = GetScreenShakeOffset();
	x += ScreenOffset.x + shakeOffset.x;
	y += ScreenOffset.y + shakeOffset.y;

	vertexQuad[0].Position = MakeFloat3(x + w * 0.5f, y - h * 0.5f, 0.0f);
	vertexQuad[1].Position = MakeFloat3(x - w * 0.5f, y - h * 0.5f, 0.0f);
	vertexQuad[2].Position = MakeFloat3(x + w * 0.5f, y + h * 0.5f, 0.0f);
	vertexQuad[3].Position = MakeFloat3(x - w * 0.5f, y + h * 0.5f, 0.0f);

	vertexQuad[0].Color = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);
	vertexQuad[1].Color = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);
	vertexQuad[2].Color = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);
	vertexQuad[3].Color = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);

	vertexQuad[0].TexCoord = MakeFloat2(1.0f, 0.0f);
	vertexQuad[1].TexCoord = MakeFloat2(0.0f, 0.0f);
	vertexQuad[2].TexCoord = MakeFloat2(1.0f, 1.0f);
	vertexQuad[3].TexCoord = MakeFloat2(0.0f, 1.0f);

	glBindBuffer(GL_ARRAY_BUFFER, g_SpriteVertexBuffer);
	glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(VERTEX_3D) * 4, vertexQuad);


	glBindVertexArray(g_SpriteVertexArrayObject);
	glBindVertexBuffer(0, g_SpriteVertexBuffer, 0, sizeof(VERTEX_3D));

	SetTexture(texNo);

	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

	glBindVertexArray(0);

}

//  四角形の描画  
void DrawSpriteQuad(
	float x, float y, float w, float h,
	unsigned int texNo)
{
	VERTEX_3D vertexQuad[4];

	vertexQuad[0].Position = MakeFloat3(x + w * 0.5f, y - h * 0.5f, 0.0f);
	vertexQuad[1].Position = MakeFloat3(x - w * 0.5f, y - h * 0.5f, 0.0f);
	vertexQuad[2].Position = MakeFloat3(x + w * 0.5f, y + h * 0.5f, 0.0f);
	vertexQuad[3].Position = MakeFloat3(x - w * 0.5f, y + h * 0.5f, 0.0f);

	vertexQuad[0].Color = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);
	vertexQuad[1].Color = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);
	vertexQuad[2].Color = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);
	vertexQuad[3].Color = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);

	vertexQuad[0].TexCoord = MakeFloat2(1.0f, 0.0f);
	vertexQuad[1].TexCoord = MakeFloat2(0.0f, 0.0f);
	vertexQuad[2].TexCoord = MakeFloat2(1.0f, 1.0f);
	vertexQuad[3].TexCoord = MakeFloat2(0.0f, 1.0f);

	glBindBuffer(GL_ARRAY_BUFFER, g_SpriteVertexBuffer);
	glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(VERTEX_3D) * 4, vertexQuad);


	glBindVertexArray(g_SpriteVertexArrayObject);
	glBindVertexBuffer(0, g_SpriteVertexBuffer, 0, sizeof(VERTEX_3D));

	SetTexture(texNo);

	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

	glBindVertexArray(0);

}

//  四角形の描画＋スクロール
void DrawSpriteQuadscrollAnimation(
	float x, float y, float w, float h,
	float u, float v, float uw, float vh,
	unsigned int texNo)
{
	VERTEX_3D vertexQuad[4];

	//スクロール処理
	Float2 shakeOffset = GetScreenShakeOffset();
	x += ScreenOffset.x + shakeOffset.x;
	y += ScreenOffset.y + shakeOffset.y;

	vertexQuad[0].Position = MakeFloat3(x + w * 0.5f, y - h * 0.5f, 0.0f);
	vertexQuad[1].Position = MakeFloat3(x - w * 0.5f, y - h * 0.5f, 0.0f);
	vertexQuad[2].Position = MakeFloat3(x + w * 0.5f, y + h * 0.5f, 0.0f);
	vertexQuad[3].Position = MakeFloat3(x - w * 0.5f, y + h * 0.5f, 0.0f);

	vertexQuad[0].Color = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);
	vertexQuad[1].Color = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);
	vertexQuad[2].Color = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);
	vertexQuad[3].Color = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);

	vertexQuad[0].TexCoord = MakeFloat2(u+uw, v);
	vertexQuad[1].TexCoord = MakeFloat2(u, v);
	vertexQuad[2].TexCoord = MakeFloat2(u+uw, v+vh);
	vertexQuad[3].TexCoord = MakeFloat2(u, v+vh);

	glBindBuffer(GL_ARRAY_BUFFER, g_SpriteVertexBuffer);
	glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(VERTEX_3D) * 4, vertexQuad);


	glBindVertexArray(g_SpriteVertexArrayObject);
	glBindVertexBuffer(0, g_SpriteVertexBuffer, 0, sizeof(VERTEX_3D));

	SetTexture(texNo);

	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

	glBindVertexArray(0);

}

//  四角形の描画  
void DrawSpriteQuadUVScroll(
	float x, float y, float w, float h,
	unsigned int texNo)
{
	VERTEX_3D vertexQuad[4];

	//uvスクロール処理（オフセットの0.5倍の移動地でスクロールする）
	float u = (ScreenOffset.x * 0.5f) / SCREEN_WIDTH * -1;
	float v = (ScreenOffset.y * 0.5f) / SCREEN_HEIGHT * -1;

	float uw = 1.0f;
	float vh = 1.0f;

	vertexQuad[0].Position = MakeFloat3(x + w * 0.5f, y - h * 0.5f, 0.0f);
	vertexQuad[1].Position = MakeFloat3(x - w * 0.5f, y - h * 0.5f, 0.0f);
	vertexQuad[2].Position = MakeFloat3(x + w * 0.5f, y + h * 0.5f, 0.0f);
	vertexQuad[3].Position = MakeFloat3(x - w * 0.5f, y + h * 0.5f, 0.0f);

	vertexQuad[0].Color = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);
	vertexQuad[1].Color = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);
	vertexQuad[2].Color = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);
	vertexQuad[3].Color = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);

	vertexQuad[0].TexCoord = MakeFloat2(u + uw, v);
	vertexQuad[1].TexCoord = MakeFloat2(u, v);
	vertexQuad[2].TexCoord = MakeFloat2(u + uw, v + vh);
	vertexQuad[3].TexCoord = MakeFloat2(u, v + vh);

	glBindBuffer(GL_ARRAY_BUFFER, g_SpriteVertexBuffer);
	glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(VERTEX_3D) * 4, vertexQuad);


	glBindVertexArray(g_SpriteVertexArrayObject);
	glBindVertexBuffer(0, g_SpriteVertexBuffer, 0, sizeof(VERTEX_3D));

	SetTexture(texNo);

	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

	glBindVertexArray(0);

};

void DrawSpriteQuadAnimation(
	float x, float y, float w, float h,
	float u, float v, float uw, float vh,
	unsigned int texNo)
{
	VERTEX_3D vertexQuad[4];


	vertexQuad[0].Position = MakeFloat3(x + w * 0.5f, y - h * 0.5f, 0.0f);
	vertexQuad[1].Position = MakeFloat3(x - w * 0.5f, y - h * 0.5f, 0.0f);
	vertexQuad[2].Position = MakeFloat3(x + w * 0.5f, y + h * 0.5f, 0.0f);
	vertexQuad[3].Position = MakeFloat3(x - w * 0.5f, y + h * 0.5f, 0.0f);

	vertexQuad[0].Color = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);
	vertexQuad[1].Color = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);
	vertexQuad[2].Color = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);
	vertexQuad[3].Color = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);

	vertexQuad[0].TexCoord = MakeFloat2(u + uw, v);
	vertexQuad[1].TexCoord = MakeFloat2(u, v);
	vertexQuad[2].TexCoord = MakeFloat2(u + uw, v + vh);
	vertexQuad[3].TexCoord = MakeFloat2(u, v + vh);

	glBindBuffer(GL_ARRAY_BUFFER, g_SpriteVertexBuffer);
	glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(VERTEX_3D) * 4, vertexQuad);


	glBindVertexArray(g_SpriteVertexArrayObject);
	glBindVertexBuffer(0, g_SpriteVertexBuffer, 0, sizeof(VERTEX_3D));

	SetTexture(texNo);

	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

	glBindVertexArray(0);

}

void DrawSpriteQuadColor(
	float x, float y, float w, float h,
	Float4 color,
	unsigned int texNo)
{
	VERTEX_3D vertexQuad[4];

	vertexQuad[0].Position = MakeFloat3(x + w * 0.5f, y - h * 0.5f, 0.0f);
	vertexQuad[1].Position = MakeFloat3(x - w * 0.5f, y - h * 0.5f, 0.0f);
	vertexQuad[2].Position = MakeFloat3(x + w * 0.5f, y + h * 0.5f, 0.0f);
	vertexQuad[3].Position = MakeFloat3(x - w * 0.5f, y + h * 0.5f, 0.0f);

	vertexQuad[0].Color = color;
	vertexQuad[1].Color = color;
	vertexQuad[2].Color = color;
	vertexQuad[3].Color = color;

	vertexQuad[0].TexCoord = MakeFloat2(1.0f, 0.0f);
	vertexQuad[1].TexCoord = MakeFloat2(0.0f, 0.0f);
	vertexQuad[2].TexCoord = MakeFloat2(1.0f, 1.0f);
	vertexQuad[3].TexCoord = MakeFloat2(0.0f, 1.0f);

	glBindBuffer(GL_ARRAY_BUFFER, g_SpriteVertexBuffer);
	glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(VERTEX_3D) * 4, vertexQuad);


	glBindVertexArray(g_SpriteVertexArrayObject);
	glBindVertexBuffer(0, g_SpriteVertexBuffer, 0, sizeof(VERTEX_3D));

	SetTexture(texNo);

	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

	glBindVertexArray(0);

}

void DrawSpriteQuadscrollReverse(
	float x, float y, float w, float h,
	unsigned int texNo)
{
	VERTEX_3D vertexQuad[4];

	//スクロール処理
	Float2 shakeOffset = GetScreenShakeOffset();
	x += ScreenOffset.x + shakeOffset.x;
	y += ScreenOffset.y + shakeOffset.y;

	vertexQuad[0].Position = MakeFloat3(x + w * 0.5f, y - h * 0.5f, 0.0f);
	vertexQuad[1].Position = MakeFloat3(x - w * 0.5f, y - h * 0.5f, 0.0f);
	vertexQuad[2].Position = MakeFloat3(x + w * 0.5f, y + h * 0.5f, 0.0f);
	vertexQuad[3].Position = MakeFloat3(x - w * 0.5f, y + h * 0.5f, 0.0f);

	vertexQuad[0].Color = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);
	vertexQuad[1].Color = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);
	vertexQuad[2].Color = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);
	vertexQuad[3].Color = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);

	vertexQuad[0].TexCoord = MakeFloat2(0.0f, 0.0f);
	vertexQuad[1].TexCoord = MakeFloat2(1.0f, 0.0f);
	vertexQuad[2].TexCoord = MakeFloat2(0.0f, 1.0f);
	vertexQuad[3].TexCoord = MakeFloat2(1.0f, 1.0f);

	glBindBuffer(GL_ARRAY_BUFFER, g_SpriteVertexBuffer);
	glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(VERTEX_3D) * 4, vertexQuad);


	glBindVertexArray(g_SpriteVertexArrayObject);
	glBindVertexBuffer(0, g_SpriteVertexBuffer, 0, sizeof(VERTEX_3D));

	SetTexture(texNo);

	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

	glBindVertexArray(0);

}

// 四角形の描画　+　回転
void DrawSpriteQuadRotation(
	float x, float y, float w, float h,
	float rad,
	unsigned int texNo)
{
	VERTEX_3D vertexQuad[4]; //カリングの向きはCGW（）

	Float2 shakeOffset = GetScreenShakeOffset();
	x += shakeOffset.x;
	y += shakeOffset.y;

	//サイズのみ設定
	vertexQuad[0].Position = MakeFloat3(+w * 0.5f, -h * 0.5f, 0.0f);
	vertexQuad[1].Position = MakeFloat3(-w * 0.5f, -h * 0.5f, 0.0f);
	vertexQuad[2].Position = MakeFloat3(+w * 0.5f, +h * 0.5f, 0.0f);
	vertexQuad[3].Position = MakeFloat3(-w * 0.5f, +h * 0.5f, 0.0f);

	//回転のやつ
	for (int i = 0; i < 4; i++) {
		Float2 size;
		size.x = vertexQuad[i].Position.x;
		size.y = vertexQuad[i].Position.y;

		//加法定理を使った回転処理
		vertexQuad[i].Position.x =
			size.x * cosf(rad) - size.y * sinf(rad) + x;
		vertexQuad[i].Position.y =
			size.x * sinf(rad) + size.y * cosf(rad) + y;
	}

	vertexQuad[0].Color = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);
	vertexQuad[1].Color = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);
	vertexQuad[2].Color = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);
	vertexQuad[3].Color = MakeFloat4(1.0f, 1.0f, 1.0f, 1.0f);

	vertexQuad[0].TexCoord = MakeFloat2(1.0f, 0.0f);
	vertexQuad[1].TexCoord = MakeFloat2(0.0f, 0.0f);
	vertexQuad[2].TexCoord = MakeFloat2(1.0f, 1.0f);
	vertexQuad[3].TexCoord = MakeFloat2(0.0f, 1.0f);

	glBindBuffer(GL_ARRAY_BUFFER, g_SpriteVertexBuffer);
	glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(VERTEX_3D) * 4, vertexQuad);


	glBindVertexArray(g_SpriteVertexArrayObject);
	glBindVertexBuffer(0, g_SpriteVertexBuffer, 0, sizeof(VERTEX_3D));

	SetTexture(texNo);

	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

	glBindVertexArray(0);

}

void DrawSpriteQuadscrollRotatedUV(float x, float y, float w, float h, float angle,
	float u, float v, float du, float dv,
	unsigned int texId)
{
	Float2 shakeOffset = GetScreenShakeOffset();
	x += shakeOffset.x;
	y += shakeOffset.y;

	float hw = w * 0.5f;
	float hh = h * 0.5f;

	float cosA = cosf(angle);
	float sinA = sinf(angle);

	Float2 verts[4] = {
		{-hw, -hh}, { hw, -hh}, { hw, hh}, { -hw, hh }
	};

	for (int i = 0; i < 4; i++) {
		float tx = verts[i].x;
		float ty = verts[i].y;
		verts[i].x = x + tx * cosA - ty * sinA;
		verts[i].y = y + tx * sinA + ty * cosA;
	}

	glBindTexture(GL_TEXTURE_2D, texId);
	glBegin(GL_QUADS);
	glTexCoord2f(u, v);         glVertex2f(verts[0].x, verts[0].y);
	glTexCoord2f(u + du, v);    glVertex2f(verts[1].x, verts[1].y);
	glTexCoord2f(u + du, v + dv); glVertex2f(verts[2].x, verts[2].y);
	glTexCoord2f(u, v + dv);    glVertex2f(verts[3].x, verts[3].y);
	glEnd();
}

//void DrawRect(float x, float y, float w, float h, Float4 col) {
//	col = MakeFloat4(0.0f, 0.0f, 0.0f, 0.0f);
//	glDisable(GL_TEXTURE_2D);
//	
//
//	glBegin(GL_QUADS);
//	glVertex2f(x, y);
//	glVertex2f(x + w, y);
//	glVertex2f(x + w, y + h);
//	glVertex2f(x, y + h);
//	glEnd();
//
//	glColor4f(1, 1, 1, 1); // カラーリセット
//	glEnable(GL_TEXTURE_2D);
//}

void DrawCircleFillColor(float cx, float cy, float r, int segments, Float4 color)
{
	constexpr int MaxSegments = 64;
	if (segments < 8) segments = 8;
	if (segments > MaxSegments) segments = MaxSegments;

	VERTEX_3D vertices[MaxSegments + 2];
	vertices[0].Position = MakeFloat3(cx, cy, 0.0f);
	vertices[0].Color = color;
	vertices[0].TexCoord = MakeFloat2(0.5f, 0.5f);

	for (int i = 0; i <= segments; i++)
	{
		float angle = 2.0f * PI * static_cast<float>(i) / static_cast<float>(segments);
		vertices[i + 1].Position = MakeFloat3(cx + cosf(angle) * r, cy + sinf(angle) * r, 0.0f);
		vertices[i + 1].Color = color;
		vertices[i + 1].TexCoord = MakeFloat2(0.5f, 0.5f);
	}

	glBindBuffer(GL_ARRAY_BUFFER, g_SpriteVertexBuffer);
	glBufferData(GL_ARRAY_BUFFER, sizeof(VERTEX_3D) * (segments + 2), vertices, GL_DYNAMIC_DRAW);

	glBindVertexArray(g_SpriteVertexArrayObject);
	glBindVertexBuffer(0, g_SpriteVertexBuffer, 0, sizeof(VERTEX_3D));

	SetTexture(0);
	glDrawArrays(GL_TRIANGLE_FAN, 0, segments + 2);
	glBindVertexArray(0);
}
void DrawRingColor(float cx, float cy, float innerR, float outerR, int segments, Float4 color)
{
	constexpr int MaxSegments = 64;
	if (segments < 8) segments = 8;
	if (segments > MaxSegments) segments = MaxSegments;
	if (innerR < 0.0f) innerR = 0.0f;
	if (outerR < innerR) outerR = innerR;

	VERTEX_3D vertices[(MaxSegments + 1) * 2];
	for (int i = 0; i <= segments; i++)
	{
		float angle = 2.0f * PI * static_cast<float>(i) / static_cast<float>(segments);
		float cosValue = cosf(angle);
		float sinValue = sinf(angle);
		int index = i * 2;
		vertices[index + 0].Position = MakeFloat3(cx + cosValue * outerR, cy + sinValue * outerR, 0.0f);
		vertices[index + 1].Position = MakeFloat3(cx + cosValue * innerR, cy + sinValue * innerR, 0.0f);
		vertices[index + 0].Color = color;
		vertices[index + 1].Color = color;
		vertices[index + 0].TexCoord = MakeFloat2(0.5f, 0.5f);
		vertices[index + 1].TexCoord = MakeFloat2(0.5f, 0.5f);
	}

	glBindBuffer(GL_ARRAY_BUFFER, g_SpriteVertexBuffer);
	glBufferData(GL_ARRAY_BUFFER, sizeof(VERTEX_3D) * (segments + 1) * 2, vertices, GL_DYNAMIC_DRAW);
	glBindVertexArray(g_SpriteVertexArrayObject);
	glBindVertexBuffer(0, g_SpriteVertexBuffer, 0, sizeof(VERTEX_3D));
	SetTexture(0);
	glDrawArrays(GL_TRIANGLE_STRIP, 0, (segments + 1) * 2);
	glBindVertexArray(0);
}
void DrawCircleSimple(float cx, float cy, float r, int segments) {
	glBegin(GL_LINE_LOOP);
	for (int i = 0; i < segments; ++i) {
		float angle = 2.0f * M_PI * i / segments;
		float x = cx + cosf(angle) * r;
		float y = cy + sinf(angle) * r;
		glVertex2f(x, y);
	}
	glEnd();
}



Float2 GetScreenOffset()
{
	return  ScreenOffset;
}
