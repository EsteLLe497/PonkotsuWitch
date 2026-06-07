#pragma once

using SoundItemId = unsigned int;

constexpr SoundItemId STRM_CYLINDER = 0x01000000;
constexpr SoundItemId STRM_NIGHT_DRIVE = 0x01000001;
constexpr SoundItemId TITLE = 0x01000002;
constexpr SoundItemId GAMEOVER = 0x01000003;
constexpr SoundItemId GAME = 0x01000004;
constexpr SoundItemId CLEAR = 0x01000005;
constexpr SoundItemId WSD_DECISION24 = 0x01000006;
constexpr SoundItemId WSD_STONE_BREAK1 = 0x01000007;
constexpr SoundItemId WSD_WATER_DROP1 = 0x01000008;
constexpr SoundItemId WSD_WATER_DROP2 = 0x01000009;
constexpr SoundItemId WSD_VATTACK = 0x0100000A;
constexpr SoundItemId WSD_VATTACK1 = 0x0100000B;
constexpr SoundItemId WSD_VATTACK2 = 0x0100000C;
constexpr SoundItemId WSD_VDEAD = 0x0100000D;
constexpr SoundItemId WSD_VEXP = 0x0100000E;
constexpr SoundItemId WSD_VFIT = 0x0100000F;
constexpr SoundItemId WSD_3NOYATU = 0x01000010;
constexpr SoundItemId WSD_AVILITY = 0x01000011;
constexpr SoundItemId WSD_DECISION240 = 0x01000012;
constexpr SoundItemId WSD_EOKKAKE = 0x01000013;
constexpr SoundItemId WSD_ETRANP = 0x01000014;
constexpr SoundItemId WSD_EXP = 0x01000015;
constexpr SoundItemId WSD_HIT = 0x01000016;
constexpr SoundItemId WSD_INSIDE = 0x01000017;
constexpr SoundItemId WSD_EX = 0x01000018;
constexpr SoundItemId WSD_VCLEAR = 0x01000019;

void InitSound();
void UninitSound();
void UpdateSound();

void PlayBGM(SoundItemId soundId);
void StopBGM();
void SetVolumeBGM(float volume, int delayFrame = 0);

void PlaySE(SoundItemId soundId);