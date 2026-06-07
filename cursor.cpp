#include "cursor.h"
#include "sprite.h"
#include "player.h"
#include"controller.h"
#include"texture.h"
#include"enemy.h"
#include <math.h>

static float cursorAngle = 0.0f;
static const float radius = 150.0f;
static unsigned int texCursor;
static Float2 cursorPos;
Float2 cursorOffset; // ƒvƒŒƒCƒ„[‚©‚ç‚Ì‘Š‘ÎˆÊ’ui³‹K‰»‚³‚ê‚½ƒxƒNƒgƒ‹ ~ ”¼Œaj

void InitializeCursor()
{
    cursorAngle = 0.0f;
    texCursor = LoadTexture("rom:/cu.tga"); 
}

void UpdateCursor()
{
    PLAYER* pPlayer = GetPlayer();
    ENEMY* pEnemy = GetEnemy(); // 

    if (!pEnemy || !pPlayer) return;

    // “G‚Ö‚Ì•ûŒüƒxƒNƒgƒ‹‚ðŒvŽZ
    Float2 dir;
    dir.x = pEnemy->pos.x - pPlayer->pos.x;
    dir.y = pEnemy->pos.y - pPlayer->pos.y;

    // ³‹K‰»
    float len = sqrtf(dir.x * dir.x + dir.y * dir.y);
    if (len != 0.0f) {
        dir.x /= len;
        dir.y /= len;
    }

    // ƒvƒŒƒCƒ„[’†S‚©‚ç”¼Œa‚ÅƒJ[ƒ\ƒ‹‚ð•`‰æ
    float radius = 150.0f; // ‰~‚Ì”¼Œa
    cursorOffset.x = dir.x * radius;
    cursorOffset.y = dir.y * radius;
}

void DrawCursor()
{

    PLAYER* p = GetPlayer();
    Float2 cursorPos = {
        p->pos.x + cursorOffset.x,
        p->pos.y + cursorOffset.y
    };

    DrawSpriteQuadscroll(cursorPos.x, cursorPos.y, 125, 125, texCursor);
}

Float2 GetCursorPos()
{
    return cursorPos;
}

float GetCursorAngle()
{
    return cursorAngle;
}
