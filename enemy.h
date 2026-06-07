// enemy.h
#pragma once

#include "main.h"

#define ENEMY_MAX (3)
#define SYMBOL_MAX (4)
#define MAX_RAYS (5)
#define RAY_INTERVAL (30)
#define RAY_LIFE (90)

#define CROSS_DURATION 180 // 持続時間
#define CROSS_ANIM_FRAMES 8

struct RayAttack {
    Float2 pos;
    float currentSize;
    int timer;
    bool active;
    float speed;     
    bool damaged;
    bool se;
};


struct SymbolZone {
    Float2 pos;
    float radius;
    bool se;
};


struct CrossBeam {
    bool active;
    Float2 center;
    float angleDeg;
    int timer;
    int frame;          // 現在のアニメフレーム
    int frameTimer;     // フレーム切り替え用カウンタ
    bool damaged;
    bool se;
};

struct ZoneBullet {
    Float2 pos;
    Float2 vel;
    bool active;
};




// 移動・スキル制御用ステート
enum ENEMY_ACTION_STATE {
    ENEMY_ACTION_SKILL,
    ENEMY_ACTION_MOVE,
    ENEMY_ACTION_NONE
};


struct ENEMY {
    Float2 pos;
    Float2 oldpos;
    Float2 vel;
    Float2 size;
    Float2 targetPos;
    bool junp;
    bool use;
    int dir;
    int HP;
    int maxHP;
    int state;
    int stateTimer;
    int attackPattern;
    int moveIndex;
    bool isdead;
    int currentSkill;
    ENEMY_ACTION_STATE actionState;
    bool actionInProgress;


    // 封鎖領域（ゾーンロック）
    bool zoneActive;
    Float2 zonePos;
    float zoneRadius;
    int zoneTimer;
    bool zoneDamaged;
    float zoneRotation;
    bool zonese;
    
    // シンボルスキル
    bool symbolActive;
    int selectedSymbol; // 0?3
   Float2  symbolZones[SYMBOL_MAX];
    int symbolTimer;
    bool symbolDamaged;
    bool symse;
    //unsigned int SymbolTextures[4];

    //ビーム
    RayAttack rays[MAX_RAYS];
    bool raySkillActive;
    int raySkillTimer;
    bool rayse;

    //十字
    CrossBeam cross;
};

// スキルの種類
enum ENEMY_SKILL {
    SKILL_ZONE,
    SKILL_SYMBOL,
    SKILL_RAY,
    SKILL_CROSS,
    SKILL_COUNT  // スキル数
};


void StartRaySkill();
void StartZoneLock();
void StartSymbolSkill();
//void StartCrossBeamSkill();


void InitializeEnemy(void);
void UpdateEnemy(void);
void DrawEnemy(void);
void FinalizeEnemy(void);
ENEMY* GetEnemy(void);
void DrawEnemyHP();
void DrawEnemyName();
void DrawEnemyFlashEffect();
