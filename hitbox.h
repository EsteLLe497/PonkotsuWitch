//// hitbox.h
//
//#pragma once
//
//#include "main.h"
//
//#define MAX_HITBOX 64
//
//struct HITBOX {
//    Float2 pos;
//    Float2 size;
//    float damage;
//    int lifeTime;   // 表示/当たり判定の残るフレーム数
//    int delay;      // 出現までの待ち時間（フレーム）
//    bool use;
//};
//
//void InitializeHitboxes();
//void UpdateHitboxes();
//void DrawHitboxes();
//void SpawnHitbox(float x, float y, float w, float h, float damage, int delay = 0, int lifeTime = 10);
//void SpawnDelayedHitbox(float x, float y, float w, float h, float damage, int delay = 0);
//void PlaySlashEffect(const Float2& pos);