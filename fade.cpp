// =========================================================
// fade.cpp フェードシーン制御
// 
// 制作者:		日付：
// =========================================================
#include "main.h"
#include "texture.h"
#include "sprite.h"
#include "controller.h"
#include "fade.h"
#include"player.h"
#include"enemy.h"

// =========================================================
// グローバル変数
// =========================================================
FADE fade;	// フェードシーンの実体
unsigned int FadetextureId;	// テクスチャID


// =========================================================
// フェードシーン初期化
// =========================================================
void InitializeFade(void)
{
	fade.pos = MakeFloat2(0.0f, 0.0f);		             // 座標
	fade.size = MakeFloat2(SCREEN_WIDTH, SCREEN_HEIGHT); // サイズ
	fade.color = MakeFloat4(1.0f, 1.0f, 1.0f, 0.0f);     //カラー
	fade.state = STATE_FADE_NONE;
	fade.use = true;		                             // 使用フラグ

	// テクスチャ読み込み
	FadetextureId =0;
}

// =========================================================
// フェードシーン更新
// =========================================================
void UpdateFade(void)
{
	ENEMY* enemy = GetEnemy();
	PLAYER* player = GetPlayer();

	if (fade.use)
	{
		switch (fade.state)
		{
		case STATE_FADE_NONE:
			break;

		case STATE_FADE_OUT:
			//フェードのアルファ値を加算
			fade.color.w += 0.01;

			//フェードアウトの終了
			if (fade.color.w >= 1.0f)
			{
				fade.color.w = 1.0f;
				fade.state = STATE_FADE_IN;

				switch (CheckScene())
				{
				case SCENE_TITLE:
					SetScene(SCENE_GAME);
					break;


				case SCENE_GAME:
					if (player->isDead == true)
					{
						SetScene(SCENE_RESULT);
					}
					if (enemy->isdead == true)
					{
						SetScene(SCENE_LOAD);
					}

					break;

				case SCENE_LOAD:
					SetScene(SCENE_TITLE);
					break;

				case SCENE_RESULT:
					SetScene(SCENE_TITLE);
					break;

				default:
					break;
				}
			}
			break;

		case STATE_FADE_IN:
			//フェードのアルファ値を減算
			fade.color.w -= 0.01;

			//フェードインの終了
			if (fade.color.w <= 0.0f)
			{
				fade.color.w = 0.0f;
				fade.state = STATE_FADE_NONE;
			}
			break;

		default:
			break;
		}
	}

}

// =========================================================
// フェードシーン描画
// =========================================================
void DrawFade(void)
{
	if (fade.use)
	{
		DrawSpriteQuadColor(
			fade.pos.x, fade.pos.y,
			fade.size.x, fade.size.y,
			fade.color,
			FadetextureId
		);
	}
}

// =========================================================
// フェードシーン終了処理
// =========================================================
void FinalizeFade(void)
{
	UnloadTexture(FadetextureId);
}


// =========================================================
// フェードのスタート
// =========================================================
void StartFade(void)
{
	if (fade.state == STATE_FADE_NONE)
	{
		fade.state = STATE_FADE_OUT;
		fade.color.w = 0.0f;
	}
}




