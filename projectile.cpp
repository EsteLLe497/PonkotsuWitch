#include "main.h"
#include "projectile.h"
#include"game.h"
#include "sprite.h"
#include "enemy.h"
#include"texture.h"
#include"explosionEffect.h"
#include"explosion.h"
#include"score.h"
#include"cursor.h"
#include"collision.h"
#include"hitEffect.h"
#include"damage.h"
#include <cmath>
#include"sound.h"
#include"controller.h"

static PROJECTILE g_projectile[MAX_PROJECTILE];
static unsigned int projectileTexId;

void InitializeProjectile() 
{
    for (int i = 0; i < MAX_PROJECTILE; ++i) {
        g_projectile[i].use = false;
 
        g_projectile->size = MakeFloat2(150.0f, 150.f);
    }

    projectileTexId = LoadTexture("rom:/bullet.tga");
}

void UpdateProjectile() {
    for (int i = 0; i < MAX_PROJECTILE; ++i) {
        if (g_projectile[i].use)
        {

            // 移動
            g_projectile[i].pos.x += g_projectile[i].dir.x * g_projectile[i].speed;
            g_projectile[i].pos.y += g_projectile[i].dir.y * g_projectile[i].speed;

            // 寿命減少
            if (--g_projectile[i].life <= 0) {
                g_projectile[i].use = false;
            }

            // 当たり判定（例：敵に当たる）
            ENEMY* enemy = GetEnemy();
            if (CheckCircleCollider(g_projectile[i].pos, enemy->pos, g_projectile[i].size.x / 2, enemy->size.x / 2))
            {
                PlaySE(WSD_HIT);
                SetControllerRightVibration(15);
                SethitEffect(g_projectile[i].pos, MakeFloat2(300, 300));
                AddScore(100,enemy->pos);
                AddDamage(100);
                GetEnemy()->HP -= 100;
                AddHitImpact(100.0f);
                g_projectile[i].use = false;
            }
            
        }
    }
}

void DrawProjectile() {
    for (int i = 0; i < MAX_PROJECTILE; ++i) {
        if (g_projectile[i].use)
        {

            DrawSpriteQuadscroll(
                g_projectile[i].pos.x, g_projectile[i].pos.y,
                g_projectile[i].size.x, g_projectile[i].size.y,
                projectileTexId
            );
        }
    }
}

void FinalizeProjectile() 
{
    UnloadTexture(projectileTexId);
}

void SpawnChaseProjectile(Float2 pos, Float2 dir)
{
    for (int i = 0; i < MAX_PROJECTILE; ++i) {
        if (!g_projectile[i].use) {
             PlaySE(WSD_VATTACK1);
            //PlaySE(WSD_HIT);
            g_projectile[i].use = true;
            g_projectile[i].pos = pos;

            // 方向を正規化
            float len = sqrtf(dir.x * dir.x + dir.y * dir.y);
            if (len > 0.0f) {
                g_projectile[i].dir.x = dir.x / len;
                g_projectile[i].dir.y = dir.y / len;
            }
            else {
                g_projectile[i].dir = { 1.0f, 0.0f }; // デフォルト方向
            }

            g_projectile[i].speed = 30.0f;
            g_projectile[i].life = 120;
            g_projectile[i].damage = 10.0f;
            return;
        }
    }
}

PROJECTILE* GetProjectiles() {
    return g_projectile;
}
