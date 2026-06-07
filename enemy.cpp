#include "main.h"
#include "texture.h"
#include "sprite.h"
#include "controller.h"
#include "enemy.h"
#include "collision.h"
#include "effect.h"
#include "block.h"
#include "item.h"
#include <cmath>
#include "player.h"
#include "projectile.h"
#include"explosion.h"
#include"rayEhhect.h"
#include "fade.h"
#include"sound.h"

ENEMY enemy;
unsigned int EnemytextureId[5];
unsigned int SymboltextureId[4]; // ← 修正: 4個分
unsigned int RaytextureId[5];
unsigned int CrossBeamTextureId;
unsigned int SafeZonetextureId;
unsigned int eHPtextureId;
unsigned int eNametextureId;
unsigned int enemyBulletTexId;
unsigned int NoticetextureId;



static const Float2 movePoints[] = {
    {500.0f, 0.0f},
    {0.0f, 200.0f},
    {-500.0f, 0.0f},
    {0.0f,-200.0f}

};
static const int movePointCount = 4; // 上記で定義した数だけ

#define MAX_ZONE_BULLETS 10

static ZoneBullet zoneBullets[MAX_ZONE_BULLETS];

// 管理用
static int zoneSkillTimer = 0;
static int zoneBulletsPhase = 0;
static int magicFlashTimer = 0;

namespace
{
    constexpr int ZoneLockFrames = 180;
    constexpr int SymbolLockFrames = 180;
    constexpr int RayWarningFrames = 45;
    constexpr int CrossWarningFrames = 45;
    constexpr int NumberTextureColumn = 5;
    constexpr float NumberTextureUw = 1.0f / NumberTextureColumn;
    constexpr float NumberTextureVh = 1.0f / NumberTextureColumn;

    float Clamp01(float value)
    {
        if (value < 0.0f) return 0.0f;
        if (value > 1.0f) return 1.0f;
        return value;
    }

    float PulseScale(int timer)
    {
        return 1.0f + 0.08f * sinf(static_cast<float>(timer) * 0.35f);
    }


    void DrawCountdownNumber(int number, Float2 pos, float size)
    {
        if (number < 0) number = 0;
        if (number > 9) number = 9;

        DrawSpriteQuadAnimation(
            pos.x,
            pos.y,
            size,
            size,
            (number % NumberTextureColumn) * NumberTextureUw,
            (number / NumberTextureColumn) * NumberTextureVh,
            NumberTextureUw,
            NumberTextureVh,
            CrossBeamTextureId
        );
    }

    void DrawMagicFlash()
    {
        if (magicFlashTimer <= 0)
        {
            return;
        }

        float alpha = static_cast<float>(magicFlashTimer) / 8.0f;
        DrawSpriteQuadColor(0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT, MakeFloat4(1.0f, 1.0f, 1.0f, alpha), 0);
    }
    void ApplyPlayerDamageFeedback(int shakeFrame, float shakePower)
    {
        SetControllerRightVibration(15);
        StartScreenShake(shakeFrame, shakePower);
    }
}


void StartZoneLock() {
    enemy.zoneActive = true;
    enemy.zoneRadius = 150.0f;
    Float2 playerPos = GetPlayer()->pos;
    float offsetX = static_cast<float>((rand() % 301) - 150);
    float offsetY = static_cast<float>((rand() % 201) - 100);
    enemy.zonePos = MakeFloat2(playerPos.x + offsetX, playerPos.y + offsetY);
    if (enemy.zonePos.x < -620.0f) enemy.zonePos.x = -620.0f;
    if (enemy.zonePos.x > 620.0f) enemy.zonePos.x = 620.0f;
    if (enemy.zonePos.y < -360.0f) enemy.zonePos.y = -360.0f;
    if (enemy.zonePos.y > 360.0f) enemy.zonePos.y = 360.0f; // 例：-300?300 x軸、0?200 y軸
    enemy.zoneTimer = ZoneLockFrames;
    enemy.zoneDamaged = false;
    magicFlashTimer = 0;
    zoneSkillTimer = 1200;
    zoneBulletsPhase = 0;
}

void StartSymbolSkill() {
    enemy.symbolActive = true;
    enemy.symbolDamaged = false;
    enemy.symbolTimer = SymbolLockFrames;
    magicFlashTimer = 0;
    enemy.selectedSymbol = rand() % 4;
}

void StartRaySkill() 
{
    enemy.raySkillActive = true;
    enemy.raySkillTimer = 0;

    for (int i = 0; i < MAX_RAYS; i++) {
        enemy.rays[i].pos = MakeFloat2(static_cast<float>(rand() % 600 - 300), static_cast<float>(rand() % 200)); // 例：-300?300 x軸、0?200 y軸
        enemy.rays[i].currentSize = 50.0f;
        enemy.rays[i].timer = 0;
        enemy.rays[i].active = false;
        enemy.rays[i].damaged = false;
    }
}

void StartCrossBeamSkill() {
    enemy.cross.active = true;
    enemy.cross.center = enemy.pos;
    enemy.cross.angleDeg = 0.0f;
    enemy.cross.timer = CROSS_DURATION + CrossWarningFrames;
    enemy.cross.frame = 0;
    enemy.cross.frameTimer = 0;
    enemy.cross.damaged = false;
}

//void SpawnRadialBullets(Float2 center, float radius) 
//{
//    const int numBullets = 24;
//    for (int i = 0; i < numBullets; ++i) {
//        float angle = (2 * M_PI / numBullets) * i;
//        Float2 pos = {
//            center.x + cosf(angle) * radius,
//            center.y + sinf(angle) * radius
//        };
//        Float2 velocity = {
//            cosf(angle) * 4.0f,
//            sinf(angle) * 4.0f
//        };
//        SpawnChaseProjectile(pos, velocity);
//
//    }
//}




void InitializeEnemy(void)
{
    enemy.pos = movePoints[0];
    enemy.oldpos = enemy.pos;
    enemy.vel = { 0.0f, 0.0f };
    enemy.size = { 200.0f, 200.0f };
    enemy.junp = false;
    enemy.use = true;
    enemy.dir = 1;
    enemy.HP = 10000;
    enemy.maxHP = 10000;

   
    enemy.stateTimer = 0;
    enemy.attackPattern = 0;
    enemy.moveIndex = 0;
    enemy.zoneRotation = 0.0f;
    enemy.isdead = false;
    enemy.actionState = ENEMY_ACTION_MOVE;
    enemy.currentSkill = 0;
    enemy.actionInProgress = false;


    EnemytextureId[0] = LoadTexture("rom:/reaper.tga");
    EnemytextureId[1] = LoadTexture("rom:/zone2.tga");

    enemy.symbolZones[0] = MakeFloat2(-300.0f, -200.0f);
    enemy.symbolZones[1] = MakeFloat2(-100.0f, 200.0f);
    enemy.symbolZones[2] = MakeFloat2(100.0f, -200.0f);
    enemy.symbolZones[3] = MakeFloat2(300.0f, 200.0f);

    SymboltextureId[0] = LoadTexture("rom:/Spade.tga");
    SymboltextureId[1] = LoadTexture("rom:/Heart.tga");
    SymboltextureId[2] = LoadTexture("rom:/Diamond.tga");
    SymboltextureId[3] = LoadTexture("rom:/Clover.tga");

    RaytextureId[0] = LoadTexture("rom:/ray.tga");

    CrossBeamTextureId = LoadTexture("rom:/number.tga");  // アニメスプライト
    SafeZonetextureId = LoadTexture("rom:/zone2.tga");
    eHPtextureId= LoadTexture("rom:/health.tga");
    eNametextureId= LoadTexture("rom:/ename.tga");
    enemyBulletTexId= LoadTexture("rom:/ebullet.tga");
    NoticetextureId = LoadTexture("rom:/notice.tga");
    enemy.cross.active = false;

    enemy.symbolActive = false;

    zoneSkillTimer = 1200;      // 7秒
    zoneBulletsPhase = 0;

    // 弾リセット
    for (int i = 0; i < MAX_ZONE_BULLETS; i++) {
        zoneBullets[i].active = false;
    }
}

void UpdateEnemy(void)
{
    if (!enemy.use) return;
    if (magicFlashTimer > 0) magicFlashTimer--;
    enemy.oldpos = enemy.pos;

    if (enemy.isdead == false)
    {

        ////デバッグ用
        //if (GetControllerTrigger(GameButton::ZR::Index)) {
        //    StartSymbolSkill();
        //}

        ////デバッグ用
        //if (GetControllerTrigger(GameButton::R::Index)) {
        //    StartZoneLock();
        //}

        ////デバッグ用
        //if (GetControllerTrigger(GameButton::ZL::Index)) 
        //{
        //    StartRaySkill();
        //}

        //// デバッグ用
        //if (GetControllerTrigger(GameButton::L::Index)) {
        //    StartCrossBeamSkill();
        //}

        PLAYER* player = GetPlayer();

        // 向き切り替え
        if (enemy.pos.x > player->pos.x) {
            enemy.dir = 1;
        }
        else if (enemy.pos.x < player->pos.x) {
            enemy.dir = -1;
        }


        switch (enemy.actionState) {

        case ENEMY_ACTION_NONE:
            enemy.actionInProgress = false;
            enemy.use = false;
            enemy.zoneActive = false;
            enemy.raySkillActive = false;
            enemy.symbolActive = false;
            break;

        case ENEMY_ACTION_SKILL:
            if (!enemy.actionInProgress) {
                // スキル開始
                switch (enemy.currentSkill) {
                case SKILL_ZONE:   StartZoneLock(); break;
                case SKILL_SYMBOL: StartSymbolSkill(); break;
                case SKILL_RAY:    StartRaySkill(); break;
                case SKILL_CROSS:  StartCrossBeamSkill(); break;
                }
                enemy.actionInProgress = true;
            }

            // スキルが終了したか確認
            if (!enemy.zoneActive && !enemy.symbolActive && !enemy.raySkillActive && !enemy.cross.active) {
                enemy.actionState = ENEMY_ACTION_MOVE;
                enemy.actionInProgress = false;

                // 次のスキルへ
                enemy.currentSkill = (enemy.currentSkill + 1) % SKILL_COUNT;
            }
            break;
        case ENEMY_ACTION_MOVE:
            if (!enemy.actionInProgress) {
                enemy.moveIndex = (enemy.moveIndex + 1) % movePointCount;
                enemy.targetPos = movePoints[enemy.moveIndex];

                Float2 diff = {
                    enemy.targetPos.x - enemy.pos.x,
                    enemy.targetPos.y - enemy.pos.y
                };

                float len = sqrtf(diff.x * diff.x + diff.y * diff.y);
                if (len > 0.0f) {
                    enemy.vel = { diff.x / len * 6.0f, diff.y / len * 6.0f }; // 毎フレーム速度4
                }
                else {
                    enemy.vel = { 0.0f, 0.0f };
                }

                enemy.actionInProgress = true;
            }

            // 位置更新
            enemy.pos.x += enemy.vel.x;
            enemy.pos.y += enemy.vel.y;

            // 近づいたら止める
            Float2 toTarget = {
                enemy.targetPos.x - enemy.pos.x,
                enemy.targetPos.y - enemy.pos.y
            };
            float distSq = toTarget.x * toTarget.x + toTarget.y * toTarget.y;

            if (distSq < 16.0f) { // 4px以内になったら停止
                enemy.pos = enemy.targetPos;
                enemy.vel = { 0.0f, 0.0f };
                enemy.actionState = ENEMY_ACTION_SKILL;
                enemy.actionInProgress = false;
            }
            break;

        }



        // Zone skill
        if (enemy.zoneActive)
        {



            if (zoneSkillTimer > 0) {
                zoneSkillTimer--;

                enemy.zoneTimer--;

                enemy.zoneRotation += 1.0f;  // 1フレームに2度回転（60FPSなら1周3秒）
                /*if (enemy.zoneRotation >= 360.0f) {
                    enemy.zoneRotation -= 360.0f;
                }*/

                Float2 playerPos = GetPlayer()->pos;
                float dx = playerPos.x - enemy.zonePos.x;
                float dy = playerPos.y - enemy.zonePos.y;
                float distSq = dx * dx + dy * dy;

                if (enemy.zoneTimer <= 0 && !enemy.zoneDamaged) {
                    if (distSq > enemy.zoneRadius * enemy.zoneRadius) {
                        GetPlayer()->HP -= 1;
                        ApplyPlayerDamageFeedback(14, 12.0f);
                        PlaySE(WSD_VFIT);
                    }
                    magicFlashTimer = 8;
                    StartScreenShake(8, 6.0f);
                    enemy.zoneActive = false;

                    enemy.zoneDamaged = true;
                }

                // ====== 右→左 ======
                if (zoneBulletsPhase == 0 && zoneSkillTimer == 1200 - 30) {
                    PlaySE(WSD_HIT);
                    StartScreenShake(8, 5.0f);
                    for (int i = 0; i < 5; i++) {

                        ;
                        zoneBullets[i].pos = MakeFloat2(700.0f, -400.0f + i * 200.0f);
                        zoneBullets[i].vel = MakeFloat2(-8.0f, 0.0f);
                        zoneBullets[i].active = true;
                    }
                    zoneBulletsPhase = 1;
                }

                // ====== 左→右 ======
                if (zoneBulletsPhase == 1 && zoneSkillTimer == 1200 - 210) {
                    PlaySE(WSD_HIT);
                    StartScreenShake(8, 5.0f);
                    for (int i = 5; i < 10; i++) {


                        zoneBullets[i].pos = MakeFloat2(-700.0f, -400.0f + (i - 5) * 200.0f);
                        zoneBullets[i].vel = MakeFloat2(8.0f, 0.0f);
                        zoneBullets[i].active = true;
                    }
                    zoneBulletsPhase = 2;
                }
            }

            // 弾の更新
            for (int i = 0; i < MAX_ZONE_BULLETS; i++) {
                if (!zoneBullets[i].active) continue;

                zoneBullets[i].pos.x += zoneBullets[i].vel.x;
                zoneBullets[i].pos.y += zoneBullets[i].vel.y;

                // 画面外に出たら消す
                if (zoneBullets[i].pos.x < -2000 || zoneBullets[i].pos.x > 2000) {
                    zoneBullets[i].active = false;
                }

                // プレイヤーとの当たり判定
                PLAYER* p = GetPlayer();
                if (!p->isDead &&
                    fabsf(p->pos.x - zoneBullets[i].pos.x) < 50.0f &&
                    fabsf(p->pos.y - zoneBullets[i].pos.y) < 50.0f) {
                    p->HP -= 1;  // ダメージ
                    ApplyPlayerDamageFeedback(14, 12.0f);
                    PlaySE(WSD_VFIT);
                    zoneBullets[i].active = false;
                }
            }
        }


        // Symbol skill
        if (enemy.symbolActive)
        {
            enemy.symbolTimer--;


            enemy.zoneRotation += 1.0f;  // 1フレームに2度回転（60FPSなら1周3秒）
            if (enemy.zoneRotation >= 360.0f) {
                enemy.zoneRotation -= 360.0f;
            }

            Float2 playerPos = GetPlayer()->pos;
            Float2 target = enemy.symbolZones[enemy.selectedSymbol];

            float dx = playerPos.x - target.x;
            float dy = playerPos.y - target.y;
            float distSq = dx * dx + dy * dy;
            float radius = 100.0f;

            if (enemy.symbolTimer <= 0 && !enemy.symbolDamaged) {
                if (distSq > radius * radius) {
                    GetPlayer()->HP -= 1;
                    ApplyPlayerDamageFeedback(14, 12.0f);
                    PlaySE(WSD_VFIT);
                }
                magicFlashTimer = 8;
                StartScreenShake(8, 6.0f);
                enemy.symbolActive = false;
                enemy.symbolDamaged = true;
                PlaySE(WSD_ETRANP);
            }
        }


        //rayskill
        if (enemy.raySkillActive)
        {

            enemy.raySkillTimer++;

            enemy.zoneRotation += 0.5f;  // 1フレームに2度回転（60FPSなら1周3秒）
            if (enemy.zoneRotation >= 360.0f) {
                enemy.zoneRotation -= 360.0f;
            }

            // 5つのRayを順番にプレイヤーの位置に出す
            for (int i = 0; i < MAX_RAYS; ++i) {

                if (enemy.raySkillTimer == i * RAY_INTERVAL) {
                    RayAttack& ray = enemy.rays[i];
                    ray.active = true;
                    ray.damaged = false;
                    ray.timer = 45; // 45F後に判定
                    ray.currentSize = 30.0f;
                    ray.pos = GetPlayer()->pos;  // 現在位置に生成

                }
            }

            // Rayの更新
            for (int i = 0; i < MAX_RAYS; ++i) {
                RayAttack& ray = enemy.rays[i];
                if (!ray.active) continue;

                ray.currentSize += 2.0f;
                ray.timer--;

                if (ray.timer == 0 && !ray.damaged) {
                    Float2 playerPos = GetPlayer()->pos;
                    float dx = fabs(playerPos.x - ray.pos.x);
                    float dy = fabs(playerPos.y - ray.pos.y);
                    if (dx < ray.currentSize * 0.5f && dy < ray.currentSize * 0.5f) {
                        GetPlayer()->HP -= 1;
                        ApplyPlayerDamageFeedback(14, 12.0f);
                        PlaySE(WSD_VFIT);
                    }
                    ray.damaged = true;

                    PlaySE(WSD_EOKKAKE);
                    StartScreenShake(10, 8.0f);

                }

                if (ray.timer <= -RAY_LIFE) {
                    ray.active = false;
                }
            }

            // 全て終わったら終了
            if (enemy.raySkillTimer > MAX_RAYS * RAY_INTERVAL + RAY_LIFE) {
                enemy.raySkillActive = false;
                enemy.raySkillTimer = 0;
            }
        }


        if (enemy.cross.active) {
            enemy.cross.angleDeg += 2.0f;  // 回転
            if (enemy.cross.angleDeg >= 360.0f) {
                enemy.cross.angleDeg -= 360.0f;
            }

            // アニメーションフレーム進行（6フレームごとに切り替え）
            enemy.cross.frameTimer++;
            if (enemy.cross.frameTimer >= 6) {
                enemy.cross.frameTimer = 0;
                enemy.cross.frame = (enemy.cross.frame + 1) % CROSS_ANIM_FRAMES;
            }

            // プレイヤーとの当たり判定（同様に）
            Float2 playerPos = GetPlayer()->pos;
            float dx = playerPos.x - enemy.cross.center.x;
            float dy = playerPos.y - enemy.cross.center.y;

            float rad = enemy.cross.angleDeg * (3.14159f / 180.0f);
            float sinA = sinf(rad);
            float cosA = cosf(rad);

            float rx = dx * cosA + dy * sinA;
            float ry = -dx * sinA + dy * cosA;

            float beamWidth = 36.0f;
            float beamLength = 420.0f;

            if (enemy.cross.timer <= CROSS_DURATION && !enemy.cross.damaged && (
                (fabs(rx) < beamWidth && fabs(ry) < beamLength) ||
                (fabs(ry) < beamWidth && fabs(rx) < beamLength)))
            {
                GetPlayer()->HP -= 1;
                ApplyPlayerDamageFeedback(18, 16.0f);
                enemy.cross.damaged = true;
            }

            enemy.cross.timer--;
            if (enemy.cross.timer <= 0) {
                enemy.cross.active = false;
            }
        }


        enemy.stateTimer++;

        // UpdateEnemy関数内のどこかに追加
        if (!enemy.isdead && enemy.HP <= 0) {
            enemy.isdead = true;

            StartFade();
            enemy.state = ENEMY_ACTION_NONE;
        }
    }
}

void DrawEnemy(void)
{
    if (enemy.use) {
        if (enemy.dir == 1)
        {
            DrawSpriteQuadscroll(
                enemy.pos.x, enemy.pos.y,
                enemy.size.x, enemy.size.y,
                EnemytextureId[0]
            );
        }
        else if (enemy.dir == -1)
        {
            DrawSpriteQuadscrollReverse(
                enemy.pos.x, enemy.pos.y,
                enemy.size.x, enemy.size.y,
                EnemytextureId[0]
            );
        }

    }

    if (enemy.zoneActive) {
        int countdown = (enemy.zoneTimer + 59) / 60;
        DrawCountdownNumber(countdown, MakeFloat2(enemy.pos.x, enemy.pos.y - enemy.size.y * 0.85f), 120.0f);
        Float2 playerPos = GetPlayer()->pos;
        float dx = playerPos.x - enemy.zonePos.x;
        float dy = playerPos.y - enemy.zonePos.y;
        float distSq = dx * dx + dy * dy;
        float radiusSq = enemy.zoneRadius * enemy.zoneRadius;

        if (distSq > radiusSq) {
            glColor4f(1.0f, 0.2f, 0.2f, 0.7f);
        }
        else {
            glColor4f(1.0f, 1.0f, 1.0f, 0.4f);
        }

        float rad = enemy.zoneRotation * (3.14159f / 180.0f);

        // 元の魔法陣をそのまま使って危険範囲を見せます。
        DrawSpriteQuadRotation(enemy.zonePos.x, enemy.zonePos.y,
            enemy.zoneRadius * 6.0f, enemy.zoneRadius * 6.0f, rad,
            EnemytextureId[1]);

        for (int i = 0; i < MAX_ZONE_BULLETS; i++) {
            if (zoneBullets[i].active) {
                DrawSpriteQuad(zoneBullets[i].pos.x, zoneBullets[i].pos.y,
                    100.0f, 100.0f, enemyBulletTexId);
            }
        }

        // 頭上に危険信号
        float iconSizex = 200.0f;
        float iconSizey = 100.0f;
        float offsetY = 200.0f;

        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
       /* PlaySE(WSD_INSIDE);*/
        DrawSpriteQuadscroll(playerPos.x, playerPos.y - offsetY,
            iconSizex, iconSizey,
            NoticetextureId);

        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    }

    if (enemy.symbolActive) {
        int countdown = (enemy.symbolTimer + 59) / 60;
        DrawCountdownNumber(countdown, MakeFloat2(enemy.pos.x, enemy.pos.y - enemy.size.y * 0.85f), 120.0f);
        for (int i = 0; i < 4; ++i) {
           /* PlaySE(WSD_ETRANP);*/
            Float2 pos = enemy.symbolZones[i];

            if (i == enemy.selectedSymbol) {
                Float2 playerPos = GetPlayer()->pos;
                float dx = playerPos.x - pos.x;
                float dy = playerPos.y - pos.y;
                float distSq = dx * dx + dy * dy;
                float radius = 100.0f;

                if (distSq <= radius * radius) {
                    glColor3f(0.0f, 1.0f, 0.0f); // 緑
                }
                else {
                    glColor3f(1.0f, 0.0f, 0.0f); // 赤
                }
            }
            else {
                glColor3f(0.7f, 0.7f, 0.7f); // グレー
            }
            

           

            float rad = enemy.zoneRotation * (3.14159f / 180.0f);

            DrawSpriteQuadRotation(pos.x, pos.y, 280.0f, 280.0f, rad, SafeZonetextureId);
            DrawSpriteQuadscroll(pos.x, pos.y, 128.0f, 128.0f, SymboltextureId[i]);
        }

        // 頭上に正しいシンボルを表示
        Float2 playerPos = GetPlayer()->pos;
        float iconSize = 64.0f;
        float iconSize2x = 200.0f;
        float iconSize2y = 100;
        float offsetY = 120.0f;
        float offsetY2 = 170;

        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        DrawSpriteQuadscroll(playerPos.x, playerPos.y- offsetY,
            iconSize, iconSize,
            SymboltextureId[enemy.selectedSymbol]);


        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
       /* PlaySE(WSD_INSIDE);*/
        DrawSpriteQuadscroll(playerPos.x, playerPos.y - offsetY2,
            iconSize2x, iconSize2y,
            NoticetextureId);

        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    }

    // Rayスキル描画
    if (enemy.raySkillActive) {
        for (int i = 0; i < MAX_RAYS; i++) 
        {
            RayAttack& ray = enemy.rays[i];
            if (!ray.active) continue;

            float rayRate = 1.0f - static_cast<float>(ray.timer) / static_cast<float>(RayWarningFrames);
            float alpha = ray.timer > 0 ? 0.35f + 0.45f * Clamp01(rayRate) : 0.25f;

            float rad = enemy.zoneRotation * (3.14159f / 180.0f);

            glColor4f(1.0f, 1.0f, 0.0f, alpha);
            DrawSpriteQuadRotation(ray.pos.x, ray.pos.y,
                ray.currentSize, ray.currentSize,rad,
                RaytextureId[0]); 
            glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
            /*PlaySE(WSD_EOKKAKE);
                    StartScreenShake(10, 8.0f);*/
        }
    }

    if (enemy.cross.active) {
        float crossRate = enemy.cross.timer > CROSS_DURATION ? 1.0f - static_cast<float>(enemy.cross.timer - CROSS_DURATION) / static_cast<float>(CrossWarningFrames) : 1.0f;
        float angleRad = enemy.cross.angleDeg * (3.14159f / 180.0f);
        float beamLength = 800.0f;
        float beamWidth = 64.0f;
        int frame = enemy.cross.frame;

        float u = frame / (float)CROSS_ANIM_FRAMES;
        float du = 1.0f / (float)CROSS_ANIM_FRAMES;

        glColor4f(1.0f, 1.0f, 0.5f, enemy.cross.timer > CROSS_DURATION ? 0.35f : 0.8f);

        // 横ビーム
        DrawSpriteQuadscrollRotatedUV(enemy.cross.center.x, enemy.cross.center.y,
            beamLength, beamWidth,
            angleRad,
            u, 0.0f, du, 1.0f,
            CrossBeamTextureId);

        // 縦ビーム（90度回転）
        DrawSpriteQuadscrollRotatedUV(enemy.cross.center.x, enemy.cross.center.y,
            beamLength, beamWidth,
            angleRad + 3.14159f * 0.5f,
            u, 0.0f, du, 1.0f,
            CrossBeamTextureId);

        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    }


}

void DrawEnemyFlashEffect()
{
    DrawMagicFlash();
}

void FinalizeEnemy(void)
{
    UnloadTexture(EnemytextureId[0]);
    UnloadTexture(EnemytextureId[1]);
    for (int i = 0; i < 4; i++) {
        UnloadTexture(SymboltextureId[i]);
    }
    UnloadTexture(RaytextureId[0]);
    UnloadTexture(eHPtextureId);
    UnloadTexture(eNametextureId);
    UnloadTexture(enemyBulletTexId);
    UnloadTexture(NoticetextureId);
}

ENEMY* GetEnemy(void)
{
    return &enemy;
}


void DrawEnemyHP()
{
    const float hpSize = 150.0f;   // ハート1個の大きさ
    const float spacing = 65.0f;  // ハート同士の間隔
    float startX = 200.0f;         // 表示位置（調整可）
    float startY = -400.0f;

    const int HP_PER_HEART = 1000;           // 1ハートあたりのHP
    const int MAX_ENEMY_HP = 10000;          // 敵の最大HP
    const int MAX_ENEMY_HEARTS = MAX_ENEMY_HP / HP_PER_HEART;

    // 残りのハート数
    int remainingHearts = (enemy.HP + HP_PER_HEART - 1) / HP_PER_HEART;
    // ↑切り上げして「2001HPなら2個残る」

    for (int i = 0; i < MAX_ENEMY_HEARTS; i++) {
        float x = startX + i * spacing;
        float y = startY;

        if (i < remainingHearts) {
            // ハートが残っている分を描画
            DrawSpriteQuad(x, y, hpSize, hpSize, eHPtextureId);
        }
        else {
            // 空のハート描画（あるなら）
            // DrawSpriteQuad(x, y, hpSize, hpSize, emptyEHPtextureId);
        }
    }
}

void DrawEnemyName()
{
    const float hpSize = 200.0f;   // ハート1個の大きさ
    float startX = 250.0f;         // 表示位置（調整可）
    float startY = -450.0f;

    float x = startX;
    float y = startY;



    DrawSpriteQuad(x, y, hpSize, hpSize, eNametextureId);

}
