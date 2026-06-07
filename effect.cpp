#include "effect.h"
#include "texture.h"
#include "sprite.h"

static EFFECT g_effects[MAX_EFFECT];
static unsigned int explosionTex;

void InitializeEffect() {
    for (int i = 0; i < MAX_EFFECT; ++i)
        g_effects[i].use = false;

    explosionTex = LoadTexture("rom:/explosion.tga"); // ”š”­—p‰æ‘œ
}

void UpdateEffect() {
    for (int i = 0; i < MAX_EFFECT; ++i) {
        if (g_effects[i].use) {
            g_effects[i].frame++;
            g_effects[i].scale += 0.05f;

            if (g_effects[i].frame > g_effects[i].life) {
                g_effects[i].use = false;
            }
        }
    }
}

void DrawEffect() {
    for (int i = 0; i < MAX_EFFECT; ++i) {
        if (g_effects[i].use) {
            float s = g_effects[i].scale;
            DrawSpriteQuadscroll(
                g_effects[i].pos.x,
                g_effects[i].pos.y,
                64.0f * s,
                64.0f * s,
                explosionTex
            );
        }
    }
}

void SpawnExplosion(Float2 pos) {
    for (int i = 0; i < MAX_EFFECT; ++i) {
        if (!g_effects[i].use) {
            g_effects[i].use = true;
            g_effects[i].pos = pos;
            g_effects[i].frame = 0;
            g_effects[i].life = 30;
            g_effects[i].scale = 1.0f;
            return;
        }
    }
}
