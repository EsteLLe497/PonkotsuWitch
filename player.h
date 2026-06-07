// =========================================================
// player.h プレイヤー制御
// 
// 制作者:		日付：
// =========================================================
#pragma once

//マクロ定義
#define PLAYER_MOVE_AXCEL (3.5f)
#define PLAYER_JUMP_FORCE (-50.0f)
#define MAX_PLAYER_HP (5)
extern unsigned int HPTextureId;

// =========================================================
// 構造体宣言
// =========================================================
struct PLAYER {
	Float2 pos;		// 座標
	Float2 oldpos;
	Float2 vel;		// 移動値
	Float2 size;	// サイズ
	bool junp;
	bool use;		// 使用フラグ
	int dir;
	int HP;    //現在の体力
	int maxHP; //最大の体力
	bool isDead;  
	

	// スキル用変数
	bool isInvincible;
	float invincibleTimer;

	float cdTriple;    // 三連斬り
	float cdChase;     // 追尾斬り
	float cdDodge;     // 無敵回避
	float cdExplosion; // 爆発攻撃

	int state;
	int skillAnimTimer; 
	bool trise;
	
};

enum PLAYER_STATE {
	PLAYER_STATE_IDLE,
	PLAYER_STATE_MOVE,
	PLAYER_STATE_TRIPLE,
	PLAYER_STATE_CHASE,
	PLAYER_STATE_EXPLOSION
};


//プロトタイプ宣言
void InitializePlayer(void);
void UpdatePlayer(void);
void DrawPlayer(void);
void FinalizePlayer(void);
PLAYER* GetPlayer(void);

void SkillTripleSlash();   // Yボタン
void SkillChaseSlash();    // Bボタン
void SkillDodge();         // Aボタン
void SkillExplosion();     // Xボタン

void DrawPlayerHP();
// スキルアイコン描画
void DrawSkillIcons();