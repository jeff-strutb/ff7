/* FF7 PC (1998, ff7.exe 1.00) -- byte-exact decompilation. Names are ours; original addresses in comments. */
/* Prototypes of field-module functions called by ad_data.cpp but not yet decompiled.
   FUN_xxxxxxxx = original address. Widths/order taken from the call sites; keep them exact. */
#ifndef FIELD_FNS_H
#define FIELD_FNS_H
#include "ff7_types.h"

int  FUN_0065f871(u32 size, char *file, int line);           /* tracking allocator (returns address) */
void FUN_006499da(int arg0, int dst);                        /* arg0 = CONCAT22(hi16(dst), word) */
void FUN_006499f5(int dst, u8 a, u8 b);
void FUN_0064996a(int arg0, int *a, s16 *b, s16 *c, int *d); /* arg0 = CONCAT22(hi16(&d), word) */
u8   FUN_00623ada(int a, int tile);
u16  FUN_00646bb0(int arg0, int n);
u16  FUN_00646d22(int arg0, int n);
void FUN_00623a2a(int a, int b, int c, int d);
void FUN_00642c74(void);
float FUN_00623b7f(void *p, s16 a, int b, int c);

#endif
