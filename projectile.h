// projectile.h
#pragma once

#include "main.h"

// 最大プロジェクタイル数
#define MAX_PROJECTILE 1

// プロジェクタイル構造体
typedef struct {
    bool use;           // 使用中フラグ
    Float2 pos;         // 現在位置
    Float2 dir;         // 移動方向（正規化）
    Float2 size;        //サイズ
    float speed;        // 移動速度
    int life;           // 寿命（フレーム数）
    float damage;       // ダメージ量
} PROJECTILE;

// 関数プロトタイプ
void InitializeProjectile();
void UpdateProjectile();
void DrawProjectile();
void FinalizeProjectile();
void SpawnChaseProjectile(Float2 pos, Float2 dir);

PROJECTILE* GetProjectiles();
