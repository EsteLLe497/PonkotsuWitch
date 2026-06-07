#include "main.h"
#include "texture.h"
#include "sprite.h"
#include "controller.h"
#include "score.h"
#include "enemy.h"

#define SCORE_U (5)
#define SCORE_V (5)
#define SCORE_UW (1.0f/SCORE_U)
#define SCORE_VH (1.0f/SCORE_V)
#define SCORE_DIGIT (6)
#define NUMBER_SPACE (65)
#define SCORE_TIMER_MAX (60)  // 1秒

// =========================================================
// グローバル変数
// =========================================================
SCORE scores[MAX_SCORE];   // ダメージ表示用
unsigned int ScoretextureId;

// =========================================================
// 初期化
// =========================================================
void InitializeScore(void)
{
    for (int i = 0; i < MAX_SCORE; i++) {
        scores[i].use = false;
        scores[i].size = MakeFloat2(50.0f, 50.0f);
    }

    // テクスチャ読み込み
    ScoretextureId = LoadTexture("rom:/number.tga");
}

// =========================================================
// 更新
// =========================================================
void UpdateScore(void)
{
    for (int i = 0; i < MAX_SCORE; i++) {
        if (scores[i].use) {
            scores[i].timer--;

            // 少し上に浮く演出
            scores[i].pos.y -= 1.0f;

            if (scores[i].timer <= 0) {
                scores[i].use = false;
            }
        }
    }
}

// =========================================================
// 描画
// =========================================================
void DrawScore(void)
{
    for (int i = 0; i < MAX_SCORE; i++) {
        if (scores[i].use) {
            int value = scores[i].value;

            for (int d = 0; d < SCORE_DIGIT; d++) {
                int num = value % 10;
                value /= 10;

                DrawSpriteQuadAnimation(
                    scores[i].pos.x - NUMBER_SPACE * d,
                    scores[i].pos.y,
                    scores[i].size.x, scores[i].size.y,
                    (num % SCORE_U) * SCORE_UW,
                    (num / SCORE_U) * SCORE_VH,
                    SCORE_UW, SCORE_VH,
                    ScoretextureId
                );

                if (value <= 0) break; // 残りの桁がなければ抜ける
            }
        }
    }
}

// =========================================================
// 終了処理
// =========================================================
void FinalizeScore(void)
{
    UnloadTexture(ScoretextureId);
}

// =========================================================
// 新しいダメージテキストを追加
// =========================================================
void AddScore(int num, Float2 basePos)
{
    for (int i = 0; i < MAX_SCORE; i++) {
        if (!scores[i].use) {
            scores[i].use = true;
            scores[i].value = num;
            scores[i].timer = SCORE_TIMER_MAX;

            // 敵位置周りにランダム配置
            float offsetX = (rand() % 100) - 50;  // -50～+50
            float offsetY = (rand() % 100) - 50;
            scores[i].pos.x = basePos.x + offsetX;
            scores[i].pos.y = basePos.y + offsetY;

            return;
        }
    }
}
