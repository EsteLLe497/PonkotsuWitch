#pragma once
#include "main.h"

#define MAX_EFFECT 64

typedef struct {
    bool use;
    Float2 pos;
    int frame;      // 経過フレーム
    int life;       // エフェクト寿命
    float scale;    // 拡大率（波紋向け）
} EFFECT;

void InitializeEffect();
void UpdateEffect();
void DrawEffect();
void SpawnExplosion(Float2 pos);
