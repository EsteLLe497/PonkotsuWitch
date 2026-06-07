// =========================================================
// player.cpp プレイヤー制御
// =========================================================

#include "main.h"
#include "texture.h"
#include "sprite.h"
#include "controller.h"
#include "player.h"
#include "collision.h"
#include "block.h"
#include "item.h"
#include"hitbox.h"
#include"explosion.h"
#include"slash.h"
#include"cursor.h"
#include"projectile.h"
#include"fade.h"
#include"enemy.h"
#include"sound.h"

PLAYER player;
unsigned int PlayertextureId[5];
unsigned int HPTextureId;
unsigned int DeadtextureId;

unsigned int SkillIconTripleId;
unsigned int SkillIconExplosionId;



void InitializePlayer(void)
{
    player.pos = MakeFloat2(0.0f, 0.0f);
    player.oldpos = MakeFloat2(0.0f, 0.0f);
    player.vel = MakeFloat2(0.0f, 0.0f);
    player.size = MakeFloat2(150.0f, 150.0f);
    player.junp = false;
    player.use = true;
    player.isInvincible = false;
    player.invincibleTimer = 0.0f;
    player.cdTriple = 0.0f;
    player.cdChase = 0.0f;
    player.cdDodge = 0.0f;
    player.cdExplosion = 0.0f;
    player.dir = 1;
    player.HP = 5;
    player.state = 0;
    player.isDead = false;

    PlayertextureId[0] = LoadTexture("rom:/idle.tga"); //待機
    PlayertextureId[1] = LoadTexture("rom:/texture.tga"); //移動中
    PlayertextureId[2] = LoadTexture("rom:/attack3.tga"); //三連切り
    PlayertextureId[3] = LoadTexture("rom:/attack5.tga"); //単発
    PlayertextureId[4] = LoadTexture("rom:/attack1.tga"); //爆発

    HPTextureId = LoadTexture("rom:/hp.tga");

    DeadtextureId = LoadTexture("rom:/texture.tga");

    SkillIconTripleId= LoadTexture("rom:/skill2.tga");
    SkillIconExplosionId= LoadTexture("rom:/skill3.tga");
   

}

void UpdatePlayer(void)
{
    if (!player.use) return;

    player.oldpos = player.pos;

    // クールタイム & 無敵時間管理
    if (player.invincibleTimer > 0.0f) {
        player.invincibleTimer -= 1.0f;
        if (player.invincibleTimer <= 0.0f) player.isInvincible = false;
    }
    if (player.cdTriple > 0) player.cdTriple -= 1.0f;
    if (player.cdChase > 0) player.cdChase -= 1.0f;
    if (player.cdDodge > 0) player.cdDodge -= 1.0f;
    if (player.cdExplosion > 0) player.cdExplosion -= 1.0f;

    //// 移動処理
    //if (GetControllerPress(GameButton::Left::Index))  player.vel.x -= PLAYER_MOVE_AXCEL;
    //if (GetControllerPress(GameButton::Right::Index)) player.vel.x += PLAYER_MOVE_AXCEL;

  
        Float3 acc;
        acc = GetControllerRightAcceleration();

        ENEMY* enemy = GetEnemy();

        player.pos.x += acc.x * 10.0f;
        player.pos.y += -acc.y * 20.0f;

        // 向き切り替え
        if (player.pos.x>enemy->pos.x) {
            player.dir = 1;
        }
        else if (player.pos.x<enemy->pos.x) {
            player.dir = -1;
        }
    



    // 当たり判定（略）
    BLOCK* pBlock = GetBlock();
    for (int BlockCnt = 0; BlockCnt < MAX_BLOCK; BlockCnt++) {
        if ((pBlock + BlockCnt)->use) {
            float playerTop = player.pos.y - player.size.y / 2;
            float playerBottom = player.pos.y + player.size.y / 2;
            float playerLeft = player.pos.x - player.size.x / 2;
            float playerRight = player.pos.x + player.size.x / 2;

            float playeroldTop = player.oldpos.y - player.size.y / 2;
            float playeroldBottom = player.oldpos.y + player.size.y / 2;
            float playeroldLeft = player.oldpos.x - player.size.x / 2;
            float playeroldRight = player.oldpos.x + player.size.x / 2;

            float blockTop = (pBlock + BlockCnt)->pos.y - (pBlock + BlockCnt)->size.y / 2;
            float blockBottom = (pBlock + BlockCnt)->pos.y + (pBlock + BlockCnt)->size.y / 2;
            float blockLeft = (pBlock + BlockCnt)->pos.x - (pBlock + BlockCnt)->size.x / 2;
            float blockRight = (pBlock + BlockCnt)->pos.x + (pBlock + BlockCnt)->size.x / 2;

            if (CheckBoxCollider(player.pos, (pBlock + BlockCnt)->pos, player.size, (pBlock + BlockCnt)->size)) {
                if (playeroldBottom <= blockTop && playerBottom > blockTop) {
                    player.vel.y = 0.0f;
                    player.pos.y = blockTop - player.size.y / 2 - 0.1f;
                    player.junp = false;
                }
                else if (playeroldTop >= blockBottom && playerTop < blockBottom) {
                    player.pos.y = blockBottom + player.size.y / 2;
                    player.vel.y = 0.0f;
                }
                else if (playeroldRight <= blockLeft && playerRight > blockLeft) {
                    player.pos.x = blockLeft - player.size.x / 2 - 0.1f;
                    player.vel.x = 0.0f;
                }
                else if (playeroldLeft >= blockRight && playerLeft < blockRight) {
                    player.pos.x = blockRight + player.size.x / 2 + 0.1f;
                    player.vel.x = 0.0f;
                }
                
            }
        }
    }

    SetScreenOffset(player.vel.x, 0.0f);

    // スキル入力
    if (GetControllerTrigger(GameButton::Y::Index))
    {
        /*PlaySE(WSD_VATTACK2);*/
        /* PlaySE(WSD_3NOYATU);*/
        SkillTripleSlash();
    }
        
  

    if (GetControllerTrigger(GameButton::X::Index)) 
        SkillExplosion();
  

    if (GetControllerTrigger(GameButton::A::Index)) 
        SkillDodge();

    if (GetControllerTrigger(GameButton::B::Index))
        SkillChaseSlash();
  
    // 移動検出（移動中かどうか）
    if (fabsf(player.vel.x) > 0.1f || fabsf(player.vel.y) > 0.1f) {
        if (player.skillAnimTimer <= 0) {
            player.state = PLAYER_STATE_MOVE;
        }
    }
    else {
        if (player.skillAnimTimer <= 0) {
            player.state = PLAYER_STATE_IDLE;
        }
    }

    // スキル演出タイマー更新
    if (player.skillAnimTimer > 0) {
        player.skillAnimTimer--;
        if (player.skillAnimTimer == 0) {
            player.state = PLAYER_STATE_IDLE;
        }
    }
    if (!player.isDead && player.HP <= 0) {
        player.isDead = true;
        StartFade();  
        PlaySE(WSD_VDEAD);
        enemy->use=false;
    }
}

void DrawPlayer(void)
{
    /*SetScreenOffset(0.0f, 0.0f);*/
    int texId = 0;

    switch (player.state) {
    case PLAYER_STATE_IDLE:        texId = 0; break;
    case PLAYER_STATE_MOVE:        texId = 1; break;
    case PLAYER_STATE_TRIPLE: texId = 2; break;
    case PLAYER_STATE_CHASE:  texId = 3; break;
    case PLAYER_STATE_EXPLOSION: texId = 4; break;
    }

    if (player.use) {
        if (player.dir == 1)
        {
            DrawSpriteQuadscroll(
                player.pos.x, player.pos.y,
                player.size.x, player.size.y,
                PlayertextureId[texId]
            );
        }
        else if (player.dir == -1)
        {
            DrawSpriteQuadscrollReverse(
                player.pos.x, player.pos.y,
                player.size.x, player.size.y,
                PlayertextureId[texId]
            );
        }

    }

    if (player.isDead)
    {
        DrawSpriteQuadscroll(
            player.pos.x, player.pos.y,
            player.size.x, player.size.y,
            PlayertextureId[texId]
        );
    }


    DrawSkillIcons();

}

void FinalizePlayer(void)
{
    for (int i = 0; i < 5; ++i) {
        UnloadTexture(PlayertextureId[i]);

    }
    UnloadTexture(HPTextureId);
    UnloadTexture(SkillIconTripleId);
    UnloadTexture(SkillIconExplosionId);

}

PLAYER* GetPlayer(void)
{
    return &player;
}

// スキル関数
void SkillTripleSlash()
{
    PlaySE(WSD_VATTACK2);

    if (player.cdTriple > 0.0f) return;

    const int numSlash = 3;
    const float offsetX = 40.0f;
    const float intervalX = 200.0f;
    const float damage = 10.0f;
    const float width = 60.0f;
    const float height = 60.0f;

    // カーソル方向を取得
    Float2 cursor = GetCursorPos();
    Float2 pos = player.pos;

    Float2 dir = { cursor.x - pos.x, cursor.y - pos.y };
    float len = sqrtf(dir.x * dir.x + dir.y * dir.y);
    if (len != 0.0f) {
        dir.x /= len;
        dir.y /= len;
    }

    for (int i = 0; i < numSlash; ++i)
    {
        if (i == 1)
        {
            PlaySE(WSD_VATTACK2);
            PlaySE(WSD_3NOYATU);
        }

        float delay = i * 3;
        Float2 Spos;
        Spos.x = player.pos.x + (-player.dir * (offsetX + i * intervalX));
        Spos.y = player.pos.y;

        Float2 SSize;
        SSize.x = 500;
        SSize.y = 200;

        SetSlash(Spos, SSize);
        StartScreenShake(6, 4.0f);
       
    }

    player.cdTriple = 120; //2秒
    player.state = PLAYER_STATE_TRIPLE;
    player.skillAnimTimer = 30;
}

void SkillChaseSlash()
{
   
    if (player.cdChase > 0) return;

    Float2 pos = player.pos;
    Float2 target = GetEnemy()->pos;

    // 敵の方向をベクトルとして取得
    Float2 dir = {
        target.x - pos.x,
        target.y - pos.y
    };

    float len = sqrtf(dir.x * dir.x + dir.y * dir.y);
    if (len > 0.0f) {
        dir.x /= len;
        dir.y /= len;
    }
    else {
        dir = { 1.0f, 0.0f }; // fallback
    }

    SpawnChaseProjectile(pos, dir);
    player.state = PLAYER_STATE_CHASE;
    player.skillAnimTimer = 30;
    player.cdChase = 60;
}

void SkillDodge() 
{
    if (player.cdDodge > 0) return;
    player.isInvincible = true;
    player.invincibleTimer = 30; // 0.5秒（60fps）
    player.cdDodge = 600;
}

void SkillExplosion()
{
    

    if (player.cdExplosion > 0) return;

    
    const float damage = 300.0f;
    const float width = 60.0f;
    const float height = 60.0f;




    Float2 Spos;
    Spos.x = player.pos.x;
    Spos.y = player.pos.y;

    Float2 SSize;
    SSize.x = 1000;
    SSize.y = 1000;

    SetExplosion(Spos, SSize);
    StartScreenShake(18, 18.0f);
    player.cdExplosion = 480; // 約8秒
    player.state = PLAYER_STATE_EXPLOSION;
    player.skillAnimTimer = 30;
}

void DrawPlayerHP()
{
    const float heartSize = 78.0f;
    const float spacing = 82.0f;
    const float startX = -805.0f;
    const float startY = 455.0f;

    DrawSpriteQuadColor(startX + 170.0f, startY, 430.0f, 112.0f, MakeFloat4(0.0f, 0.0f, 0.0f, 0.55f), 0);

    for (int i = 0; i < MAX_PLAYER_HP; i++) {
        float x = startX + i * spacing;
        DrawSpriteQuadColor(x, startY, heartSize + 12.0f, heartSize + 12.0f, MakeFloat4(0.08f, 0.02f, 0.02f, 0.8f), 0);
        if (i < player.HP) {
            DrawSpriteQuad(x, startY, heartSize, heartSize, HPTextureId);
        }
        else {
            DrawSpriteQuadColor(x, startY, heartSize, heartSize, MakeFloat4(0.25f, 0.03f, 0.03f, 0.65f), 0);
        }
    }
}

void DrawSkillIcons()
{
    const float iconSize = 96.0f;
    const float spacing = 116.0f;
    const float baseX = -820.0f;
    const float baseY = -395.0f;

    struct SkillHudItem
    {
        unsigned int textureId;
        float cooldown;
    };

    SkillHudItem items[] = {
        { SkillIconTripleId, player.cdTriple },
        { SkillIconExplosionId, player.cdExplosion }
    };

    DrawSpriteQuadColor(baseX + 70.0f, baseY, 270.0f, 132.0f, MakeFloat4(0.0f, 0.0f, 0.0f, 0.55f), 0);

    for (int i = 0; i < 2; i++) {
        float x = baseX + i * spacing;
        DrawSpriteQuadColor(x, baseY, iconSize + 12.0f, iconSize + 12.0f, MakeFloat4(0.08f, 0.08f, 0.1f, 0.85f), 0);
        DrawSpriteQuad(x, baseY, iconSize, iconSize, items[i].textureId);

        if (items[i].cooldown > 0.0f) {
            DrawSpriteQuadColor(x, baseY, iconSize, iconSize, MakeFloat4(0.0f, 0.0f, 0.0f, 0.58f), 0);
        }
    }
}