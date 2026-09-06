/* FF7 PC (1998, ff7.exe 1.00) -- byte-exact decompilation. Names are ours; original addresses in comments. */
/* Prototypes of battle-module functions not yet decompiled. FUN_xxxxxxxx = original address.
   Widths come from the call sites (movsx = int, mov ax/al = short/char); keep them exact, the pushes depend on them. */
#ifndef BATTLE_FNS_H
#define BATTLE_FNS_H
#include "ff7_types.h"

void FUN_00424abb(short, int, int);
short FUN_00424ecf(short, u8 *);
void FUN_00424f61(char, char, short, short);
void FUN_00425089(char);
void FUN_0042510a(short, u8 *, short, void (*)(), short, s16 *);
void FUN_00425420(short);
void FUN_00425458();
void FUN_00425598(short);
void FUN_004255ee(short, char, char);
void FUN_00425800(short, int);
void FUN_00426c0b(short, short, short);
void FUN_00427abb(char);
void FUN_00427b92(char);
void FUN_00428121(char);
int FUN_0042a2a0(int, int, int, char *);
void FUN_0042b5da(char);
void FUN_0042bb85(char);
void FUN_0042c124(int);
void FUN_0042c18b(int);
short FUN_0042dd95(int);
void FUN_00430a09(Pos3 *, Pos3 *);
void FUN_00430a17();
void FUN_00430c0f();
void FUN_00430ca2(short, short, char);
void FUN_0043927d(int, int, int, int, int, int);
void FUN_00439877(int, int, int, int);
void FUN_004398b6(int, int, int, int);
void FUN_004e1597(int, int); void FUN_004e15ae(int, int); void FUN_004e15c5(int, int); void FUN_004e15dc(int, int);
void FUN_004e15f3(int, int); void FUN_004e160a(int, int); void FUN_004e1621(int, int);
short FUN_005be3e5();
void FUN_005be400(int);
void FUN_005be7b4(int, s16 *, short, short, short);
void FUN_005be960(int, int, int);
void FUN_005bea97(int, int);
short FUN_005bebc0(void (*)());
short FUN_005bec61(void (*)());
short FUN_005bed02(void (*)());
void FUN_005bf2f8(int, int, int, int, int, int);
void FUN_005bfe39(int, s16 *);
int FUN_00661fbd(int);
int FUN_00661ff8(int);
int FUN_00662033(int, int);
Device *FUN_0066667e(int);
int FUN_00675c8b();
void FUN_006846b8(int, void (*)(), int);
void FUN_00687a3f(int, int, u8 *, u32, Surface *);
Model *FUN_006c1b4e(int);
void FUN_00736f40(int, int, int, int, int, int, int, int, int);
void FUN_0041fa8c(); void FUN_00425527(); void FUN_005bccb2(); void FUN_00426809(); void FUN_0042779a(); void FUN_00426996();
void FUN_0042792c(); void FUN_00687ad5(int); void FUN_00438ba6(int, int);
void FUN_00670a45(int *); void FUN_005e37fd(int, int); void FUN_00427898(int); void FUN_00428890(S99f688 *);
void FUN_00439010(int); void FUN_00438c80(int); void FUN_004285B0(SResGroup *);
void FUN_005c01a0(int, int); int FUN_005bd3a6(int, int, int); void FUN_00430c2f();
void FUN_00425490(); void FUN_005bbea1(); void FUN_004268b1(); void FUN_00425c99(); void FUN_004250eb(); void FUN_0042730d();
void FUN_00426ec8(); void FUN_00426761(); void FUN_00427721(); void FUN_00427626(); void FUN_004276a7(); void FUN_0042704e();
void FUN_00425a1d();


#endif
