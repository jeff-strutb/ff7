/* FF7 PC (1998, ff7.exe 1.00) -- byte-exact decompilation. Names are ours; original addresses in comments. */
/* Global variables of ff7.exe referenced so far. Address = where the symbol lives in the 1.00 image;
   array bases marked (inferred) are consistent with every access but not otherwise proven. */
#ifndef FF7_GLOBALS_H
#define FF7_GLOBALS_H
#include "ff7_types.h"

extern BattleActor g_actors[];        /* 0xbd2828 */
extern BattleUnit g_units[];          /* 0xbe3a70 */
extern Ent16 g_ents[];                /* 0x999ea4 */
extern Eff20a g_effA[];               /* 0xbe4520 (base; f0 @0xbe4524) */
extern Eff20b g_effB[];               /* 0xbecdc8 (base; f0 @0xbecdcc) */
extern Eff20c g_effC[];               /* 0xbeda50 (base; f0 @0xbeda52) */
extern Slot12 g_slot12[];             /* 0xbe3704 */
extern Tab12 g_tab12[];               /* 0xbe40f0 */
extern Pos6 g_pos6[];                 /* 0xbee750 */
extern Rec40 g_rec40[];               /* 0xbd24d8 */
extern Rec12 g_rec12[];               /* 0x99c428 */
extern int *g_unitBase[];             /* 0xbec968 */
extern char *g_names[];               /* 0x7b7098 */
extern s16 g_tab7b70b8[];             /* 0x7b70b8 */
extern s8 g_be44a8[];                 /* 0xbe44a8 */
extern s8 g_bee4a0[];                 /* 0xbee4a0 */
extern u8 g_scr2e[], g_scr2f[], g_scr30[], g_scr31[], g_scr32[], g_scr34[], g_scr35[], g_scr36[], g_scr37[], g_scr38[], g_scr39[], g_scr3a[], g_scr3b[];
extern ScriptCtx *g_ctx;              /* 0x8f42ac */
extern int *g_p1, *g_p2, *g_p3, *g_p4, *g_p5, *g_p6, *g_p7, *g_p8; /* 0xbf7698.. */
extern u8 g_db2454;
extern int g_99f34c;
extern char g_99e890[];
extern u16 g_99f090[];
extern int g_99f5bc;
extern S99f688 *g_99f688;
extern s16 g_bf7570;
extern int *g_bf76a4;
extern int g_bec990;
extern u8 g_99f5a8;
extern u8 g_99f5ac;
extern u8 g_99f5b0;
extern int g_99f588;
extern int g_99f590, g_99f594, g_99f598, g_99f5a0, g_99f5a4;
extern u8 g_99f5b4;
extern s8 g_99f5b8;
extern u16 g_999f5a, g_999f5e;
extern u16 g_999f6c;
extern u8 g_bd2764;
extern s8 g_bd2820;
extern u8 g_be37cc;
extern u8 g_be3800;
extern u8 g_be3a20;
extern u8 g_be3a6c;
extern u8 g_be40dc;
extern s8 g_be40e0;
extern s8 g_be40e8;
extern s16 g_be3a68;
extern s16 g_be44a0;
extern s16 g_be44a4;
extern u16 g_be44b8;
extern s8 g_be44cc;
extern s8 g_bec848;
extern u8 g_bec99c;
extern s8 g_becdc0;
extern s8 g_beda48;
extern s16 g_bee740;
extern s16 g_bee1d0;
extern u8 g_bee1d8;
extern s8 g_bee218;
extern s8 g_bee490;
extern s8 g_bee78c;
extern u8 g_bee790;
extern s8 g_bee794;
extern u8 g_bee7a0;
extern s16 g_bee7a8;
extern s16 g_bf756c;
extern s8 g_bf7630;


#endif
