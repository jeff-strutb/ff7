/* The globals and routines the parts of the first Bahamut share. */
#ifndef BAHAMUT_PROGRAM_H
#define BAHAMUT_PROGRAM_H

#include "bahamut.h"

extern u8 bahamut_textures[];
extern SVECTOR mouth_place;
extern SVECTOR summon_turn;
extern MATRIX summon_space;
extern MATRIX summon_view;
extern s32 summon_targets;

extern MATRIX *PlaceBahamutBillboard(SVECTOR *place, s16 size, s32 nearer);
extern s32 EaseBahamutMove(s32 done, s32 curve);
extern void CameraScriptStart(s16 *script, MATRIX *parentMatrix, s32 actor);
extern void StartBahamutCameraShake(s16 strength, s16 growFrames, s16 fullFrames, s16 fadeFrames);
extern void DrawBahamutFlash(void);
extern void StartBahamutFlashes(void);
extern void DrawBahamutSky(void);
extern void DrawBahamutLight(void);
extern void DrawBahamutBlastRing(void);
extern void DrawBahamutBlast(void);
extern void DrawBahamutBomb(void);
extern void StartBahamutBombs(void);
extern void DrawBahamutCharge(void);
extern void DrawBahamutStreak(void);
extern void StartBahamutStreaks(void);
extern void DrawBahamutWind(void);
extern void DrawBahamutBreathRing(void);
extern void DrawBahamutBreath(void);
extern void RunBahamutScene(void);
extern void MoveBahamut(void);

#endif
