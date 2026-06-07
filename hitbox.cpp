//// hitbox.cpp
//
//#include "hitbox.h"
//#include "enemy.h"  // 敵との当たり判定に使用
//#include "sprite.h" // エフェクト表示などに使う場合
//#include"collision.h"
//#include"sound.h"
//#include "effect.h" // 斬撃の見た目
//
//HITBOX g_Hitboxes[MAX_HITBOX];
//
//
//void InitializeHitboxes()
//{
//    for (int i = 0; i < MAX_HITBOX; i++)
//    {
//        g_Hitboxes[i].use = false;
//    }
//}
//
//void SpawnHitbox(float x, float y, float w, float h, float damage, int delay, int lifeTime)
//{
//    for (int i = 0; i < MAX_HITBOX; i++) {
//        if (!g_Hitboxes[i].use) {
//            g_Hitboxes[i].pos = MakeFloat2(x, y);
//            g_Hitboxes[i].size = MakeFloat2(w, h);
//            g_Hitboxes[i].damage = damage;
//            g_Hitboxes[i].delay = delay;
//            g_Hitboxes[i].lifeTime = lifeTime;
//            g_Hitboxes[i].use = true;
//            break;
//        }
//    }
//}
//
//void UpdateHitboxes()
//{
//    for (int i = 0; i < MAX_HITBOX; i++) {
//        HITBOX* hb = &g_Hitboxes[i];
//        if (!hb->use) continue;
//
//        if (hb->delay > 0) {
//            hb->delay--;
//            continue;
//        }
//
//        // 敵との当たり判定（自機攻撃用）
//        ENEMY* pEnemy = GetEnemy();
//        for (int j = 0; j < ENEMY_MAX; j++) {
//            if ((pEnemy + j)->use) {
//                if (CheckBoxCollider(hb->pos, (pEnemy + j)->pos, hb->size, (pEnemy + j)->size)) {
//                    (pEnemy + j)->hp -= hb->damage;
//
//                    PlaySlashEffect(hb->pos);  //  エフェクト + 効果音再生
//
//                    // 一度当たったら消す or 複数ヒット許容かは好みに応じて
//                    hb->lifeTime = 0;
//                    break;
//                }
//            }
//        }
//
//        hb->lifeTime--;
//        if (hb->lifeTime <= 0) {
//            hb->use = false;
//        }
//    }
//}
//
//void DrawHitboxes()
//{
//    for (int i = 0; i < MAX_HITBOX; i++) 
//    {
//        HITBOX* hb = &g_Hitboxes[i];
//        if (!hb->use) continue;
//
//        if (hb->delay > 0) continue;
//
//        
//    }
//}
//
//void SpawnDelayedHitbox(float x, float y, float w, float h, float damage, int delay = 0)
//{
//    for (int i = 0; i < MAX_HITBOX; i++)
//    {
//        if (!g_Hitboxes[i].use)
//        {
//            g_Hitboxes[i].pos = MakeFloat2(x, y);
//            g_Hitboxes[i].size = MakeFloat2(w, h);
//            g_Hitboxes[i].damage = damage;
//            g_Hitboxes[i].lifeTime = 10;
//            g_Hitboxes[i].delay = delay;
//            g_Hitboxes[i].use = true;
//            break;
//        }
//    }
//}
//
//void PlaySlashEffect(const Float2& pos)
//{
//    //PlaySE("rom:/slash.wav");  // 効果音
//    //SpawnEffectSlash(pos.x, pos.y);  // ビジュアルエフェクト
//   
//}
