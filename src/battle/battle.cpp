/* src/battle/battle.cpp -- battle actor animation-script interpreter.
 *
 * Module: C:\FF7\src\Battle\Battle.cpp (inferred from the __FILE__ map: the function sits between that
 * file's allocator references at 0x41B843 and b3ddata.cpp's at 0x428A82 -- see docs/DECOMP_VIABILITY.md).
 * Original: ff7.exe 1.00, VC5 SP3 /Od. Verified by tools/match_sweep.py.
 */
#include "ff7_types.h"
#include "ff7_globals.h"
#include "battle_fns.h"

#define A      g_actors[idx]
#define A_RD   actx->script[g_actors[idx].pc]

/* WHAT IT DOES: run one actor's battle animation script for this frame. Rebinds the shared
 * script context to the actor's current animation (with hard-coded scripts for animation ids
 * 0x2E..0x3B), then executes opcodes 0x8E..0xFF from the actor's program counter until an
 * opcode clears the context's active flag (a frame-ending pose, a wait, or a return). Opcodes
 * move/rotate the actor, spawn effects, play sounds and camera cues, read script arguments via
 * the shared p1..p8 scratch cells, and can jump back to the actor's idle animation. After the
 * loop it advances the per-unit frame counter and calls the frame-step callback one to two
 * times depending on the unit's playback mode. Args: actor index, table of scripts per
 * animation id, and two values passed through to the frame-step callback. */
/* @implements 0x0041FB14 ff7 RunActorScript */
void RunActorScript(short idx, u8 **scripts, int p3, int p4)
{
    UnitData *pdat;           /* -4    */
    UnitData *unit;           /* -8    */
    int t;                    /* -0x1c */
    u32 tmp;                  /* -0x18 */
    ScriptCtx *actx;          /* -0x14 */
    int cnt;                  /* -0x10 */
    Model *pm;                /* -0xc  */
    int prio;                 /* -0x20 */
    u8 *pc;                   /* -0x24 */
    short pix;                /* -0x28 */
    Device *dv;               /* -0x2c */
    u8 cl[4];                 /* -0x30 */
    Surface *tx;              /* -0x38 */
    int who;                  /* -0x34 */

    if (g_db2454) return;
    actx = g_ctx;
    g_99f5a8 = 0;
    actx->active = 1;
    actx->script = scripts[A.animId];
    switch (A.animId) {
    case 0x2e: actx->script = g_scr2e; break;
    case 0x2f: actx->script = g_scr2f; break;
    case 0x30: actx->script = g_scr30; break;
    case 0x31: actx->script = g_scr31; break;
    case 0x32: actx->script = g_scr32; break;
    case 0x34: actx->script = g_scr34; break;
    case 0x35: actx->script = g_scr35; break;
    case 0x36: actx->script = g_scr36; break;
    case 0x37: actx->script = g_scr37; break;
    case 0x38: actx->script = g_scr38; break;
    case 0x39: A.flags25 = A.flags25 | 0x80; actx->script = g_scr39; break;
    case 0x3a: actx->script = g_scr3a; break;
    case 0x3b: actx->script = g_scr3b;
    }
    if (A.flags3e & 1) {
        FUN_00425420(idx);
        A.flags3e = A.flags3e & ~0x1;
    }
    if (A.f3b) {
        A.fb9c = 0;
        while (actx->active) {
            actx->op = A_RD;
            A.pc++;
            switch (actx->op) {
            case 0xfe:
                if (A.wait == 0) {
                    actx->op = A_RD;
                    if (actx->op == 0xc0) {
                        A.pc = 0;
                        g_rec40[idx].f0 = 0;
                        g_units[idx].f36 = 0;
                        A.f74 = 0;
                        A.wait = 0;
                        A.f0e = *actx->script;
                        A.animId = g_be44a8[idx];
                        actx->script = scripts[A.animId];
                        FUN_00425420(idx);
                    }
                }
                break;
            case 0x91:
                *g_p1 = A_RD;
                A.pc++;
                actx->f14 = (char)FUN_005bed02(FUN_00425527);
                g_effC[actx->f14].f2 = (short)*g_p1;
                break;
            case 0x9c:
                FUN_00430c0f();
                break;
            case 0xf8:
                *g_p1 = A_RD;
                A.pc++;
                actx->fa = FUN_005bed02(FUN_00425a1d);
                if (idx < 4) {
                    *g_p3 = idx;
                    pdat = (UnitData *)*g_unitBase[*g_p3];
                } else {
                    *g_p3 = g_slot12[idx - 4].f0;
                    pdat = (UnitData *)*g_unitBase[*g_p3];
                }
                g_effC[actx->fa].fe = pdat->f24[*g_p1];
                g_effC[actx->fa].f4 = idx;
                g_effC[actx->fa].f16 = 0;
                g_effC[actx->fa].f2 = 0;
                g_units[idx].f34++;
                g_effC[actx->fa].f0 = g_units[idx].f34;
                break;
            case 0xa9:
                A.pc++;
                A.f0e = A_RD;
                A.pc++;
                A.f74 = 0;
                g_units[idx].f36 = 0;
                g_rec40[idx].f0 = 0;
                g_bf7630 += 3;
                *g_p1 = g_bf7630 & 0xf;
                for (cnt = 0; cnt < *g_p1; cnt++) {
                    g_units[idx].f36++;
                    FUN_00424abb(idx, p3, p4);
                }
                actx->active = 0;
                break;
            case 0x8f:
                g_be3800 = 0;
                break;
            case 0x8e:
                if (g_becdc0 == 0) {
                    g_be3800 = 1;
                    g_becdc0 = 1;
                }
                break;
            case 0x92:
                g_bec99c = 1;
                break;
            case 0x93:
                FUN_005bed02(FUN_005bccb2);
                break;
            case 0xb9:
                g_be37cc = A_RD;
                A.pc++;
                g_rec12[g_be40e8].f0 = -2;
                FUN_00430a17();
                break;
            case 0xbc:
                g_bee1d8 = A_RD;
                A.pc++;
                break;
            case 0xfd:
                A.pos.x = FUN_00424ecf(idx, actx->script);
                A.pos.y = FUN_00424ecf(idx, actx->script);
                A.pos.z = FUN_00424ecf(idx, actx->script);
                break;
            case 0x94:
                *g_p1 = FUN_00424ecf(idx, actx->script);
                *g_p2 = FUN_00424ecf(idx, actx->script);
                *g_p3 = A_RD;
                A.pc++;
                actx->f14 = (char)FUN_005bec61(FUN_00426809);
                g_effA[actx->f14].f4 = idx;
                g_effA[actx->f14].f6 = (short)*g_p1;
                g_effA[actx->f14].f8 = (short)*g_p2;
                g_effA[actx->f14].fa = (short)((*g_p2 - *g_p1) / *g_p3);
                g_effA[actx->f14].f0 = (short)*g_p3;
                break;
            case 0xba:
                A.pos.rot = A.dir;
                A.pos.rot += FUN_00424ecf(idx, actx->script);
            case 0xb4:
                switch (g_bee790) {
                case 2: A.dir = 0x800; break;
                case 4: A.dir = 0; break;
                }
                A.pos.rot = A.dir;
                break;
            case 0x95:
                switch (g_bee790) {
                case 1: break;
                case 2:
                    if (idx < 4) A.dir = 0x800;
                    break;
                }
                A.pos.rot = A.dir;
                break;
            case 0xe5:
                switch (g_bee790) {
                case 4:
                    if (idx < 4 && (idx != g_bee490 || idx != g_bd2820) && g_be44cc == 0) {
                        if (idx == g_bd2820) {
                            if (g_actors[g_bee490].dir == 0) A.dir = 0x800;
                            else A.dir = 0;
                        } else {
                            if (g_actors[g_bd2820].dir == 0) A.dir = 0x800;
                            else A.dir = 0;
                        }
                    }
                    break;
                case 3: case 5: case 6:
                    if (idx >= 4) {
                        if (idx == g_bd2820) {
                            if (g_actors[g_bee490].dir == 0) A.dir = 0x800;
                            else A.dir = 0;
                        } else {
                            if (g_actors[g_bd2820].dir == 0) A.dir = 0x800;
                            else A.dir = 0;
                        }
                    }
                    break;
                case 1:
                    if (idx >= 4) A.dir = 0x800;
                    break;
                case 2:
                    if (idx < 4) A.dir = 0x800;
                    break;
                }
                A.pos.rot = A.dir;
                break;
            case 0xc7:
                actx->fe = idx + FUN_00424ecf(idx, actx->script);
                actx->f10 = A_RD;
                A.pc++;
                if (actx->fe < 10 && actx->fe >= 4) {
                    if ((g_units[idx].st0c & 4) == 0) {
                        if (g_actors[actx->fe].flags25 & 0x80) {
                            g_actors[actx->fe].dir = A.dir;
                            g_actors[actx->fe].pos.rot = g_actors[actx->fe].dir;
                            g_actors[actx->fe].animId = actx->f10;
                            g_actors[actx->fe].flags3e = g_actors[actx->fe].flags3e | 1;
                            g_actors[actx->fe].f26 = 0;
                            g_units[actx->fe].st0c = g_units[actx->fe].st0c | 4;
                        }
                    } else {
                        if (g_units[idx].st0c & 8) {
                            if (g_be44cc) {
                                if (g_bee78c == idx) {
                                    if (g_actors[actx->fe].flags25 & 0x80) {
                                        g_actors[actx->fe].animId = actx->f10;
                                        g_actors[actx->fe].flags3e = g_actors[actx->fe].flags3e | 1;
                                        g_actors[actx->fe].f26 = 0;
                                        g_units[actx->fe].st0c = g_units[actx->fe].st0c | 4;
                                    }
                                }
                            } else {
                                if (g_actors[actx->fe].flags25 & 0x80) {
                                    g_actors[actx->fe].animId = actx->f10;
                                    g_actors[actx->fe].flags3e = g_actors[actx->fe].flags3e | 1;
                                    g_actors[actx->fe].f26 = 0;
                                    g_units[actx->fe].st0c = g_units[actx->fe].st0c | 4;
                                }
                            }
                        }
                    }
                }
                break;
            case 0xf9:
                A.pos.rot = A.dir;
                break;
            case 0xe3:
                g_pos6[g_bd2820].x = g_actors[g_bd2820].pos.x;
                g_pos6[g_bd2820].z = g_actors[g_bd2820].pos.z;
                break;
            case 0xd4:
                actx->f12 = FUN_00424ecf(idx, actx->script);
                actx->f10 = A_RD;
                A.pc++;
                *g_p1 = actx->f12 / actx->f10;
                actx->f14 = (char)FUN_005bec61(FUN_00426761);
                g_effA[actx->f14].f4 = idx;
                g_effA[actx->f14].f6 = (short)*g_p1;
                g_effA[actx->f14].f0 = actx->f10;
                break;
            case 0xdf:
                FUN_005bfe39(g_bee7a8, actx->pos);
                A.pos.rot = FUN_00662033(actx->pos[0] - A.pos.x, actx->pos[2] - A.pos.z) + 0x800;
                break;
            case 0xfc:
                if (g_be44cc) {
                    switch (g_bee790) {
                    case 3: case 5: case 6: case 7:
                        for (cnt = 4; cnt < 10; cnt++) {
                            if (A.dir == 0) g_actors[cnt].dir = 0x800;
                            else g_actors[cnt].dir = 0;
                        }
                        break;
                    case 4:
                        if (g_999f5a & g_bee7a8) A.pos.rot = 0;
                        if (g_999f5e & g_bee7a8) A.pos.rot = 0x800;
                        break;
                    }
                } else {
                    if ((A.f22 != 0x15 || A.f23 != 0xd) && g_bd2820 != g_bec848) {
                        A.pos.rot = FUN_00662033(g_actors[g_bec848].pos.x - A.pos.x, g_actors[g_bec848].pos.z - A.pos.z) + 0x800;
                        g_units[g_bec848].f2c = FUN_00662033(g_actors[g_bec848].pos.x - A.pos.x, g_actors[g_bec848].pos.z - A.pos.z);
                    }
                }
                break;
            case 0x9a: case 0xfb:
                actx->f12 = FUN_00424ecf(idx, actx->script);
                actx->fc = FUN_00424ecf(idx, actx->script);
                actx->f8 = 0x1000 - (g_units[g_bec848].f2c + 0x800);
                actx->fa = ((actx->f12 * A.scale) >> 12) + ((g_actors[g_bec848].f12 * g_actors[g_bec848].scale) >> 12);
                A.pos.x = g_actors[g_bec848].pos.x - ((FUN_00661ff8(actx->f8) * actx->fa) >> 12);
                A.pos.z = g_actors[g_bec848].pos.z + ((FUN_00661fbd(actx->f8) * actx->fa) >> 12);
                A.pos.y = actx->fc;
                break;
            case 0xa8:
                *g_p1 = A_RD;
                A.pc++;
                *g_p2 = A_RD;
                A.pc++;
                FUN_00426c0b(idx, (short)*g_p2, (short)*g_p1);
                break;
            case 0xe9:
                actx->f12 = FUN_00424ecf(idx, actx->script);
                actx->f10 = A_RD;
                A.pc++;
                *g_p1 = g_units[idx].f28;
                FUN_0042510a(idx, actx->script, actx->f12, FUN_00426996, actx->f10, &g_actors[g_bec848].pos.x);
                break;
            case 0x99:
                g_bd2764 = A_RD;
                A.pc++;
                actx->f12 = FUN_00424ecf(idx, actx->script);
                *g_p1 = FUN_00424ecf(idx, actx->script);
                actx->f10 = A_RD;
                A.pc++;
                if (g_be44cc == 0) {
                    FUN_0042510a(idx, actx->script, actx->f12, FUN_00426996, actx->f10, &g_actors[g_bec848].pos.x);
                } else {
                    FUN_005bfe39(g_bee7a8, actx->pos);
                    FUN_0042510a(idx, actx->script, actx->f12, FUN_00426996, actx->f10, actx->pos);
                }
                break;
            case 0xd1:
                actx->f12 = FUN_00424ecf(idx, actx->script);
                *g_p1 = FUN_00424ecf(idx, actx->script);
                actx->f10 = A_RD;
                A.pc++;
                if (g_be44cc == 0) {
                    FUN_0042510a(idx, actx->script, actx->f12, FUN_00426996, actx->f10, &g_actors[g_bec848].pos.x);
                } else {
                    FUN_005bfe39(g_bee7a8, actx->pos);
                    FUN_0042510a(idx, actx->script, actx->f12, FUN_00426996, actx->f10, actx->pos);
                }
                break;
            case 0xc8:
                *g_p1 = FUN_00424ecf(idx, actx->script);
                *g_p2 = FUN_00424ecf(idx, actx->script);
                *g_p3 = A_RD;
                A.pc++;
                *g_p4 = FUN_005bec61(FUN_004268b1);
                g_effA[*g_p4].f4 = idx;
                g_effA[*g_p4].f6 = (short)*g_p1;
                g_effA[*g_p4].f8 = (short)*g_p2;
                g_effA[*g_p4].f0 = (short)*g_p3;
                break;
            case 0xc3:
                A.f26 = 1;
                FUN_00425598(idx);
                actx->f14 = (char)FUN_005bec61(FUN_005bbea1);
                g_effA[actx->f14].f4 = idx;
                g_effA[actx->f14].f6 = 0;
                g_effA[actx->f14].f2 = 1;
                break;
            case 0xb8:
                A.flags25 = A.flags25 & ~0x80;
                A.flags25 = A.flags25 | 4;
                break;
            case 0xb7:
                FUN_00425800(idx, 1);
                break;
            case 0xc4:
                if (g_99f5b8 == 0) {
                    FUN_00430ca2(0x185, -1, 0x40);
                    g_99f5b8 = 1;
                }
                *g_p2 = FUN_00424ecf(idx, actx->script);
                *g_p3 = A_RD;
                A.pc++;
                *g_p4 = FUN_005bec61(FUN_004268b1);
                g_effA[*g_p4].f4 = idx;
                g_effA[*g_p4].f6 = 0;
                g_effA[*g_p4].f0 = (short)*g_p3;
                switch (g_bee790) {
                case 0: case 1: case 8:
                    *g_p5 = *g_p2;
                    break;
                case 2:
                    *g_p5 = -*g_p2;
                    break;
                case 3: case 5: case 6: case 7:
                    if (A.dir == 0) *g_p5 = *g_p2;
                    else *g_p5 = -*g_p2;
                    break;
                case 4:
                    if (g_999f6c) {
                        A.pos.rot = 0;
                        *g_p5 = *g_p2;
                    } else {
                        A.pos.rot = 0x800;
                        *g_p5 = -*g_p2;
                    }
                    break;
                }
                g_effA[*g_p4].f8 = (short)*g_p5;
                break;
            case 0xbd:
                g_be3a20 = 1;
                actx->f12 = FUN_00424ecf(idx, actx->script);
                actx->fc = FUN_00424ecf(idx, actx->script);
                FUN_00424f61((char)idx, g_bec848, actx->f12, actx->fc);
                break;
            case 0xa6:
                g_actors[g_bee218].pos.x = g_pos6[g_bee218].x;
                g_actors[g_bee218].pos.y = g_pos6[g_bee218].y;
                g_actors[g_bee218].pos.z = g_pos6[g_bee218].z;
                break;
            case 0xab:
                *g_p1 = FUN_00424ecf(idx, actx->script);
                actx->f12 = 0;
                actx->fc = FUN_00424ecf(idx, actx->script);
                A.pos.x = g_pos6[g_bee218].x;
                A.pos.y = g_pos6[g_bee218].y;
                A.pos.z = g_pos6[g_bee218].z;
                A.pos.rot = g_actors[g_bee218].dir;
                actx->f12 = (short)*g_p1;
                actx->fc = 0;
                actx->f8 = 0x1000 - (g_actors[g_bd2820].pos.rot + 0x800);
                actx->fa = ((actx->f12 * g_actors[g_bee218].scale) >> 12) + ((A.f12 * A.scale) >> 12);
                g_actors[g_bee218].pos.x = A.pos.x - ((FUN_00661ff8(actx->f8) * actx->fa) >> 12);
                g_actors[g_bee218].pos.z = A.pos.z + ((FUN_00661fbd(actx->f8) * actx->fa) >> 12);
                g_actors[g_bee218].pos.y = actx->fc;
                break;
            case 0xcc:
                actx->f12 = 0;
                *g_p1 = 0;
                actx->f10 = A_RD;
                A.pc++;
                FUN_005bfe39(g_bee7a8, actx->pos);
                actx->pos[0] = actx->pos[0] << 1;
                actx->pos[2] = actx->pos[2] << 1;
                FUN_0042510a(idx, actx->script, actx->f12, FUN_00426996, actx->f10, actx->pos);
                break;
            case 0xa3:
                FUN_00736f40(0xa4, actx->script[g_actors[idx].pc++], 0, 0, 0, 0, 0, 0, 0);
                break;
            case 0xcb:
                *g_p1 = A_RD;
                A.pc++;
                *g_p2 = FUN_00424ecf(idx, actx->script);
                *g_p3 = A_RD;
                A.pc++;
                *g_p7 = A_RD;
                A.pc++;
                *g_p8 = A_RD;
                A.pc++;
                *g_p4 = A_RD;
                A.pc++;
                *g_p5 = A_RD;
                A.pc++;
                *g_p6 = ((*g_p3 & 0xff) << 10) | ((*g_p7 & 0xff) << 5) | (*g_p8 & 0xff);
                if (*g_p1 == 0xff) {
                    FUN_005bf2f8(idx, 0, *g_p2, *g_p6, *g_p4, *g_p5);
                } else {
                    FUN_005bf2f8(idx, *g_p1, *g_p2, *g_p6, *g_p4, *g_p5);
                }
                break;
            case 0xd5:
                actx->f12 = FUN_00424ecf(idx, actx->script);
                *g_p2 = FUN_00424ecf(idx, actx->script);
                *g_p1 = FUN_00424ecf(idx, actx->script);
                *g_p3 = A_RD;
                A.pc++;
                *g_p4 = A_RD;
                A.pc++;
                actx->f10 = (short)*g_p4;
                FUN_0042510a(idx, actx->script, actx->f12, FUN_0042704e, actx->f10, &g_actors[g_bec848].pos.x);
                break;
            case 0xcf:
                actx->f12 = FUN_00424ecf(idx, actx->script);
                *g_p2 = FUN_00424ecf(idx, actx->script);
                *g_p1 = FUN_00424ecf(idx, actx->script);
                *g_p3 = A_RD;
                A.pc++;
                *g_p4 = A_RD;
                A.pc++;
                actx->f10 = (short)*g_p4;
                FUN_0042510a(idx, actx->script, actx->f12, FUN_0042730d, actx->f10, &g_actors[g_bec848].pos.x);
                break;
            case 0xe7:
                *g_p3 = A_RD;
                A.pc++;
                if (*g_p3 == 0) A.flags25 = A.flags25 | 4;
                else A.flags25 = A.flags25 & ~0x4;
                break;
            case 0xf5:
                *g_p4 = A_RD;
                A.pc++;
                g_slot12[idx - 4].f0 = *g_p4 + 3;
                FUN_0042bb85((char)idx);
                A.flags3e = A.flags3e | 1;
                break;
            case 0xd0:
                actx->f12 = FUN_00424ecf(idx, actx->script);
                *g_p1 = A_RD;
                A.pc++;
                switch (*g_p1) {
                case 0: case 1: case 2: case 3:
                    actx->f10 = 5;
                    break;
                case 4: case 5: case 6: case 7:
                    actx->f10 = 8;
                    break;
                }
                if (g_be44cc == 0) {
                    FUN_0042510a(idx, actx->script, actx->f12, FUN_00426ec8, actx->f10, &g_actors[g_bec848].pos.x);
                } else {
                    FUN_005bfe39(g_bee7a8, actx->pos);
                    FUN_0042510a(idx, actx->script, actx->f12, FUN_00426ec8, actx->f10, actx->pos);
                }
                break;
            case 0xf3:
                if (A.wait != 0) {
                    A.wait--;
                    A.pc--;
                    actx->active = 0;
                    return;
                }
                break;
            case 0xf4:
                A.wait = A_RD;
                A.pc++;
                break;
            case 0xc5:
                A.wait = g_bee7a0;
                break;
            case 0xfa:
                FUN_00425089((char)idx);
                break;
            case 0xc2:
                *g_p1 = A_RD;
                A.pc++;
                *g_p2 = FUN_005bebc0(FUN_00425c99);
                g_effB[*g_p2].f4 = g_bee490;
                cnt = FUN_0042dd95(g_bee490);
                g_effB[*g_p2].f6 = g_tab12[cnt].f0;
                g_effB[*g_p2].fa = g_tab12[cnt].f2;
                g_effB[*g_p2].f2 = g_tab12[cnt].f8;
                g_effB[*g_p2].f15 = g_tab12[cnt].fa;
                g_effB[*g_p2].f0 = (short)*g_p1;
                break;
            case 0xf7:
                g_be3a6c = 0;
                *g_p1 = A_RD;
                A.pc++;
                FUN_005be960(g_bee7a8, *g_p1, 1);
                break;
            case 0xa1:
                g_be3a6c = 0;
                *g_p1 = A_RD;
                A.pc++;
                *g_p2 = A_RD;
                A.pc++;
                FUN_005bea97(*g_p1, *g_p2);
                break;
            case 0xbe:
                g_be3a6c = 1;
                *g_p1 = A_RD;
                A.pc++;
                if (g_ents[g_bd2820].f0 != 2 || *g_p1 != 8 || !(g_ents[g_bee490].f8 & 0x800)) {
                    FUN_005be960(g_bee7a8, *g_p1, 1);
                }
                break;
            case 0xf6:
                if (g_beda48 == 0) {
                    if (g_bee1d0 & (1 << idx)) {
                        FUN_00425800(idx, 1);
                    }
                } else {
                    if (g_units[idx].st0c & 0x10) {
                        FUN_00425800(idx, 1);
                    }
                }
                break;
            case 0xce:
                if (idx >= 4) {
                    while (actx->script[g_actors[idx].pc++] != 0xcd);
                }
                break;
            case 0xb3:
                if (g_units[idx].flags & 0x1000) {
                    while (actx->script[g_actors[idx].pc++] != 0xb2);
                }
                break;
            case 0xbf:
                *g_p1 = A_RD;
                A.pc++;
                *g_p2 = A_RD;
                A.pc++;
                g_bee4a0[*g_p1] = (char)*g_p2;
                FUN_00425458();
                break;
            case 0xc1:
                A.pc = 0;
                while (actx->script[g_actors[idx].pc++] != 0xc9);
                break;
            case 0xca:
                if (g_be40e0) {
                    A.pc = 0;
                    while (actx->script[g_actors[idx].pc++] != 0xc9);
                }
                break;
            case 0xed:
                *g_p1 = A.pos.rot;
                A.pos.x -= (FUN_00661ff8(*g_p1) * 0x204) >> 12;
                A.pos.z -= (FUN_00661fbd(*g_p1) * 0x204) >> 12;
                break;
            case 0xe4:
                *g_p1 = A.pos.rot + 0x800;
                A.pos.x -= (FUN_00661ff8(*g_p1) * 0x204) >> 12;
                A.pos.z -= (FUN_00661fbd(*g_p1) * 0x204) >> 12;
                break;
            case 0xb1:
                *g_p1 = A.pos.rot;
                A.pos.x -= (FUN_00661ff8(*g_p1) * 0x102) >> 12;
                A.pos.z -= (FUN_00661fbd(*g_p1) * 0x102) >> 12;
                break;
            case 0xb0:
                *g_p1 = A.pos.rot + 0x800;
                A.pos.x -= (FUN_00661ff8(*g_p1) * 0x102) >> 12;
                A.pos.z -= (FUN_00661fbd(*g_p1) * 0x102) >> 12;
                break;
            case 0xd7:
                *g_p1 = A_RD;
                A.pc++;
                *g_p2 = A_RD;
                A.pc++;
                actx->fa = FUN_005bed02(FUN_00427626);
                g_effC[actx->fa].f2 = (short)*g_p1;
                g_effC[actx->fa].f4 = (short)*g_p2;
                g_effC[actx->fa].f6 = idx;
                break;
            case 0xd8:
                *g_p1 = A_RD;
                A.pc++;
                *g_p2 = FUN_00424ecf(idx, actx->script);
                actx->fa = FUN_005bed02(FUN_004276a7);
                g_effC[actx->fa].f2 = (short)*g_p1;
                g_effC[actx->fa].f4 = (short)*g_p2;
                break;
            case 0xf2:
                break;
            case 0x9e:
                if (idx == g_bee490) {
                    if (g_bf756c == 0) {
                        A.f26 = 1;
                        return;
                    }
                    A.pc--;
                    return;
                }
                if (g_actors[g_bee490].f26 == 1 && g_bf756c == 0) {
                    A.f26 = 1;
                    return;
                }
                A.pc--;
                return;
            case 0xee: case 0xff:
                g_units[idx].st0c = g_units[idx].st0c & ~0x4;
                A.f26 = 1;
                g_units[idx].st0c = g_units[idx].st0c & ~0x8;
                g_be44a8[idx] = g_ents[idx].f1;
                A.animId = g_be44a8[idx];
                actx->script = scripts[A.animId];
                FUN_00425420(idx);
                break;
            case 0xf1:
                g_units[idx].st0c = g_units[idx].st0c & ~0x4;
                A.f26 = 1;
                g_units[idx].st0c = g_units[idx].st0c & ~0x8;
                A.pc--;
                return;
            case 0xa0:
                g_units[g_bec848].st0c = g_units[g_bec848].st0c | 1;
                *g_p1 = A_RD;
                A.pc++;
                FUN_00430a09(&A.sub[*g_p1], &g_actors[g_bec848].pos);
                g_actors[g_bec848].pos.rot = 0;
                g_actors[g_bec848].pos.f1e = 0;
                g_actors[g_bec848].pos.z = 0;
                g_actors[g_bec848].pos.y = 0;
                g_actors[g_bec848].pos.x = 0;
                g_actors[g_bec848].pos.f22 = 0x800;
                g_actors[g_bec848].flags25 = g_actors[g_bec848].flags25 | 0x10;
                g_actors[g_bec848].f1ae4 = idx;
                g_actors[g_bec848].f1ae8 = *g_p1;
                break;
            case 0xaf:
                g_units[g_bec848].st0c = g_units[g_bec848].st0c | 1;
                *g_p1 = A_RD;
                A.pc++;
                FUN_00430a09(&A.sub[*g_p1], &g_actors[g_bec848].pos);
                g_actors[g_bec848].pos.f22 = 0;
                g_actors[g_bec848].pos.rot = 0;
                g_actors[g_bec848].pos.f1e = 0;
                g_actors[g_bec848].pos.z = 0;
                g_actors[g_bec848].pos.y = 0;
                g_actors[g_bec848].pos.x = 0;
                g_actors[g_bec848].flags25 = g_actors[g_bec848].flags25 | 0x10;
                g_actors[g_bec848].f1ae4 = idx;
                g_actors[g_bec848].f1ae8 = *g_p1;
                break;
            case 0xae:
                g_units[g_bec848].st0c = g_units[g_bec848].st0c & ~0x1;
                FUN_00430a09((Pos3 *)0xbe3818, &g_actors[g_bec848].pos);
                g_actors[g_bec848].pos.x = g_pos6[g_bec848].x;
                g_actors[g_bec848].pos.y = g_pos6[g_bec848].y;
                g_actors[g_bec848].pos.z = g_pos6[g_bec848].z;
                g_actors[g_bec848].pos.f22 = 0;
                g_actors[g_bec848].pos.rot = 0;
                g_actors[g_bec848].pos.f1e = 0;
                g_actors[g_bec848].flags25 = g_actors[g_bec848].flags25 & ~0x10;
                break;
            case 0x9d:
                *g_p1 = A_RD;
                A.pc++;
                switch (*g_p1) {
                case 0: FUN_004e1597(g_bee7a8, g_bd2820); break;
                case 1: FUN_004e15ae(g_bee7a8, g_bd2820); break;
                case 2: FUN_004e15c5(g_bee7a8, g_bd2820); break;
                case 3: FUN_004e15dc(g_bee7a8, g_bd2820); break;
                case 4: FUN_004e15f3(g_bee7a8, g_bd2820); break;
                case 5: FUN_004e160a(g_bee7a8, g_bd2820); break;
                case 6: FUN_004e1621(g_bee7a8, g_bd2820); break;
                }
                break;
            case 0xda:
                A.f22 = A_RD;
                A.pc++;
                A.f23 = 2;
                break;
            case 0x96:
                actx->fa = A_RD;
                A.pc++;
                actx->fc = A_RD;
                A.pc++;
                pm = FUN_006c1b4e(idx);
                if (pm != 0) {
                    actx->fe = g_tab7b70b8[pm->f411 & 0xf];
                    FUN_0043927d(g_bee490, idx, -1, actx->fe, actx->fa, actx->fc);
                }
                break;
            case 0xdc:
                actx->fa = A_RD;
                A.pc++;
                A.f1a[actx->fa] = (short)((FUN_00424ecf(idx, actx->script) * A.scale) >> 12);
                break;
            case 0xde:
                actx->fa = A_RD;
                A.pc++;
                actx->fc = A_RD;
                A.pc++;
                FUN_00439877(g_bee490, idx, actx->fa, actx->fc);
                break;
            case 0xdd:
                actx->fa = A_RD;
                A.pc++;
                actx->fc = A_RD;
                A.pc++;
                FUN_004398b6(g_bee490, idx, actx->fa, actx->fc);
                break;
            case 0xad:
                actx->f10 = A_RD;
                A.pc++;
                actx->fe = FUN_00424ecf(idx, actx->script);
                actx->fa = A_RD;
                A.pc++;
                actx->fc = A_RD;
                A.pc++;
                FUN_0043927d(g_bee490, idx, A.f2b[actx->f10], actx->fe, actx->fa, actx->fc);
                break;
            case 0xdb:
                actx->fe = FUN_00424ecf(idx, actx->script);
                actx->fa = A_RD;
                A.pc++;
                actx->fc = A_RD;
                A.pc++;
                FUN_0043927d(g_bee490, idx, -1, actx->fe, actx->fa, actx->fc);
                break;
            case 0xf0:
                FUN_005be400(idx);
                break;
            case 0xb5:
                actx->pos[0] = FUN_00424ecf(idx, actx->script);
                actx->pos[1] = FUN_00424ecf(idx, actx->script);
                actx->pos[2] = FUN_00424ecf(idx, actx->script);
                actx->fa = A_RD;
                A.pc++;
                actx->fc = FUN_00424ecf(idx, actx->script);
                actx->fe = FUN_00424ecf(idx, actx->script);
                FUN_005be7b4(idx, actx->pos, actx->fa, actx->fc, actx->fe);
                break;
            case 0xa4:
                cnt = FUN_005bed02(FUN_00425490);
                g_effC[cnt].f0 = 2;
                g_effC[cnt].f2 = 0x1f0;
                break;
            case 0xa5:
                cnt = FUN_005bed02(FUN_00425490);
                g_effC[cnt].f0 = 3;
                g_effC[cnt].f2 = 0x1e9;
                break;
            case 0xe6:
                cnt = FUN_005bed02(FUN_00425490);
                g_effC[cnt].f0 = 0;
                g_effC[cnt].f2 = 0xd;
                break;
            case 0xe0:
                cnt = FUN_005bed02(FUN_00425490);
                g_effC[cnt].f0 = 1;
                g_effC[cnt].f2 = 0x24;
                break;
            case 0x90:
                actx->f15 = A_RD;
                A.pc++;
                switch (idx) {
                case 6: *g_p1 = 0; *g_p2 = actx->f15; break;
                case 7: *g_p1 = 0; *g_p2 = actx->f15 + 8; break;
                case 8: *g_p1 = 1; *g_p2 = actx->f15; break;
                case 9: *g_p1 = 1; *g_p2 = actx->f15 + 8; break;
                }
                dv = FUN_0066667e(FUN_00675c8b());
                who = 4;
                pix = FUN_00424ecf(idx, actx->script);
                pc = cl;
                pc[2] = (u8)((pix & 0x1f) << 3);
                pc[1] = (u8)((pix & 0x3e0) >> 2);
                pc[0] = (u8)((pix & 0x7c00) >> 7);
                pc[3] = 0xff;
                tmp = *g_p2;
                prio = 0;
                g_99f598 = 0;
                g_99f590 = 0;
                g_99f594 = 0;
                g_99f5a0 = 0;
                g_99f5a4 = 0;
                FUN_006846b8(prio, FUN_0041fa8c, g_actors[who].pba8->f4);
                if (idx < 8) tx = (Surface *)g_99f590;
                else tx = (Surface *)g_99f594;
                if (tx != 0) {
                    FUN_00687a3f(0, 1, pc, tmp, tx);
                    dv->f54(tmp, 1, tmp, tx->f8c, tx);
                }
                break;
            case 0x9b:
                g_be3a20 = 1;
                break;
            case 0x9f:
                g_be3a20 = 0;
                break;
            case 0xc6:
                g_bee7a0 = A_RD;
                A.pc++;
                break;
            case 0xe2:
                A.flags3e = A.flags3e | 2;
                break;
            case 0xe1:
                A.flags3e = A.flags3e | 4;
                break;
            case 0xe8:
                FUN_00428121((char)idx);
                break;
            case 0xac:
                A.flags3e = A.flags3e | 0x20;
                g_units[idx].flags = g_ents[idx].f8;
                A.pos.rot = A.dir;
                actx->fa = A_RD;
                A.pc++;
                if (actx->fa == 10) {
                    pm = FUN_006c1b4e(idx);
                    if (pm) {
                        actx->fc = pm->f411 & 0xf0;
                        switch (actx->fc) {
                        case 0: actx->fe = 4; break;
                        case 0x10: actx->fe = 5; break;
                        case 0x20: actx->fe = 6; break;
                        default: actx->fe = 4; break;
                        }
                    } else {
                        actx->fe = 4;
                    }
                    t = actx->fe;
                } else {
                    t = actx->fa;
                }
                g_99f588 = t;
                break;
            case 0xa2:
                actx->fe = A_RD;
                A.pc++;
                if (g_99f588 >= 4) {
                    FUN_0042a2a0(0, 0, idx, g_names[g_99f588]);
                } else {
                    FUN_0042a2a0(0, 1, idx, g_names[g_99f588]);
                }
                if (g_unitBase[idx] != 0) {
                    A.pba8 = (ModelHdr *)g_unitBase[idx];
                }
                A.f0e = 0;
                A.fb9c = 0;
                A.fba0 = 0;
                A.fba4 = 0;
                A.f1ac4 = 0;
                FUN_0042c18b(idx);
                FUN_0042c124(idx);
                unit = (UnitData *)*g_unitBase[idx];
                for (cnt = 0; cnt < 0x4a; cnt++) {
                    unit->f68[cnt] = unit->f68[cnt] + *g_unitBase[idx];
                }
                FUN_0042b5da((char)idx);
                A.animId = actx->fe;
                g_ents[idx].f1 = (char)A.animId;
                g_be44a8[idx] = g_ents[idx].f1;
                A.flags3e = A.flags3e | 1;
                A.flags3e = A.flags3e | 4;
                A.flags25 = A.flags25 & ~0x2;
                FUN_00430ca2(0x2d9, idx, 0);
                return;
            case 0xd6:
                actx->fa = A_RD;
                A.pc++;
                actx->fc = FUN_005bed02(FUN_00427721);
                g_effC[actx->fc].f4 = idx;
                g_effC[actx->fc].f2 = actx->fa;
                break;
            case 0xec:
                if (g_be40e0 == 0) {
                    FUN_00427b92((char)idx);
                    g_99f5b4 = 0;
                } else {
                    A.pc--;
                    actx->active = 0;
                    g_99f5b4 = 1;
                }
                break;
            case 0x97:
                *g_p1 = A_RD;
                A.pc++;
                *g_p2 = A_RD;
                A.pc++;
                FUN_004255ee(idx, (char)*g_p1, (char)*g_p2);
                break;
            case 0x98:
                *g_p1 = A_RD;
                A.pc++;
                actx->f14 = (char)FUN_005bebc0(FUN_0042779a);
                g_effB[actx->f14].f0 = FUN_005be3e5();
                g_effB[actx->f14].f2 = (short)*g_p1;
                break;
            case 0xea:
                actx->f14 = (char)FUN_005bebc0(FUN_0042779a);
                g_effB[actx->f14].f0 = FUN_005be3e5();
                g_effB[actx->f14].f2 = 0;
                break;
            case 0xeb:
                if (g_be40e0 == 0) {
                    FUN_00427abb((char)idx);
                } else {
                    A.pc--;
                    actx->active = 0;
                }
                break;
            case 0xb2: case 0xc9:
                break;
            case 0xaa:
                g_be40dc = 0;
                break;
            case 0xa7:
                A.f0e = A_RD;
                A.pc++;
                A.f74 = 0;
                g_rec40[idx].f0 = 0;
                if (g_units[idx].f36 != 0) {
                    for (cnt = 0; cnt < g_units[idx].f36; cnt++) {
                        FUN_00424abb(idx, p3, p4);
                    }
                }
                actx->active = 0;
                break;
            case 0xb6:
                FUN_005bed02(FUN_004250eb);
                A.f0e = A_RD;
                A.pc++;
                A.f74 = 0;
                g_rec40[idx].f0 = 0;
                if (g_units[idx].f36 != 0) {
                    for (cnt = 0; cnt < g_units[idx].f36; cnt++) {
                        FUN_00424abb(idx, p3, p4);
                    }
                }
                actx->active = 0;
                break;
            default:
                A.f0e = actx->op;
                A.f74 = 0;
                g_units[idx].f36 = 0;
                g_rec40[idx].f0 = 0;
                actx->active = 0;
                break;
            }
        }
    }
    if (g_units[idx].st0c & 2) return;
    g_units[idx].f36++;
    if (A.animId != g_be44a8[idx]) {
        FUN_00424abb(idx, p3, p4);
    } else {
        switch (g_units[idx].f33) {
        default:
            FUN_00424abb(idx, p3, p4);
            break;
        case 1:
            FUN_00424abb(idx, p3, p4);
            FUN_00424abb(idx, p3, p4);
            break;
        case 2:
            if (g_bee794 & 1) FUN_00424abb(idx, p3, p4);
            break;
        case 3:
            A.f74 = 0;
            g_rec40[idx].f0 = 0;
            g_99f5a8 = 1;
            FUN_00424abb(idx, p3, p4);
        }
    }
}

/* WHAT IT DOES: reset one actor's script-playback state -- mark its script slot busy (f3b=1)
 * and rewind the program counter and wait timer to zero. */
/* @implements 0x00425420 ff7 FUN_00425420 */
void FUN_00425420(short idx)
{
    g_actors[idx].f3b = 1;
    g_actors[idx].pc = 0;
    g_actors[idx].wait = 0;
}

/* WHAT IT DOES: set or clear bit 0 of the battle flag word g_be44b8 according to whether the
 * gate byte g_bee4a0[0] is nonzero. */
/* @implements 0x00425458 ff7 FUN_00425458 */
void FUN_00425458(void)
{
    if (g_bee4a0[0])
        g_be44b8 = g_be44b8 | 1;
    else
        g_be44b8 = g_be44b8 & ~1;
}

/* WHAT IT DOES: initialise a battle unit's three word fields at 0x38/0x3a/0x3c to 0x1000 and
 * set bit 5 of its state word st0c. */
/* @implements 0x00425598 ff7 FUN_00425598 */
void FUN_00425598(short idx)
{
    g_units[idx].f3c = 0x1000;
    g_units[idx].f3a = 0x1000;
    g_units[idx].f38 = 0x1000;
    g_units[idx].st0c = g_units[idx].st0c | 0x20;
}

/* WHAT IT DOES: copy a Pos6 world position (g_pos6[idx]) into actor idx's position x/y/z. */
/* @implements 0x00425089 ff7 FUN_00425089 */
void FUN_00425089(char idx)
{
    g_actors[idx].pos.x = g_pos6[idx].x;
    g_actors[idx].pos.y = g_pos6[idx].y;
    g_actors[idx].pos.z = g_pos6[idx].z;
}

/* WHAT IT DOES: constant predicate -- always returns true. */
/* @implements 0x0041FA85 ff7 FUN_0041fa85 */
char FUN_0041fa85(void)
{
    return 1;
}

/* WHAT IT DOES: thin forwarder to FUN_0042792c (pop one queued item). */
/* @implements 0x0042798E ff7 FUN_0042798E */
void FUN_0042798E(void)
{
    FUN_0042792c();
}

/* WHAT IT DOES: return the dword global g_99f34c. */
/* @implements 0x0041F9CA ff7 FUN_0041f9ca */
int FUN_0041f9ca(void)
{
    return g_99f34c;
}

/* WHAT IT DOES: map index a through the u16 table g_99f090 into a pointer within g_99e890. */
/* @implements 0x0041D255 ff7 FUN_0041d255 */
char *FUN_0041d255(int a)
{
    return g_99e890 + g_99f090[a];
}

/* WHAT IT DOES: release the object referenced by g_99f5bc and null the slot. */
/* @implements 0x0042787B ff7 FUN_0042787B */
void FUN_0042787B(void)
{
    FUN_00687ad5(g_99f5bc);
    g_99f5bc = 0;
}

/* WHAT IT DOES: drain the queue -- while g_99f5bc is non-null, pop one item via FUN_0042792c. */
/* @implements 0x00427971 ff7 FUN_00427971 */
void FUN_00427971(void)
{
    int t;
    while ((t = g_99f5bc) != 0)
        FUN_0042792c();
}

/* WHAT IT DOES: clear the four status bytes g_99f5a8/ac/b0/b4. */
/* @implements 0x0041F9E0 ff7 FUN_0041f9e0 */
void FUN_0041f9e0(void)
{
    g_99f5a8 = 0;
    g_99f5ac = 0;
    g_99f5b0 = 0;
    g_99f5b4 = 0;
}

/* WHAT IT DOES: empty counting loop over 8 slots (body compiled away, iteration preserved). */
/* @implements 0x00427998 ff7 FUN_00427998 */
void FUN_00427998(void)
{
    int i;
    for (i = 0; i < 8; i++) {}
}

/* WHAT IT DOES: empty counting loop over 8 slots (sibling of FUN_00427998). */
/* @implements 0x004279BA ff7 FUN_004279BA */
void FUN_004279BA(void)
{
    int i;
    for (i = 0; i < 8; i++) {}
}

/* WHAT IT DOES: predicate -- true when a is in [0,3) and b is in [0x2c,0x34). */
/* @implements 0x00424A8A ff7 FUN_00424A8A */
int FUN_00424A8A(int a, int b)
{
    int t;
    t = 0;
    if (a >= 0 && a < 3 && b >= 0x2c && b < 0x34)
        t = 1;
    return t;
}

/* WHAT IT DOES: zero the three s16 fields at 0x2e/0x30/0x32 of g_rec40[c]. */
/* @implements 0x0041FA50 ff7 FUN_0041fa50 */
void FUN_0041fa50(int a, int b, short c)
{
    g_rec40[c].f32 = 0;
    g_rec40[c].f30 = 0;
    g_rec40[c].f2e = 0;
}

/* WHAT IT DOES: start an actor action -- queue a 0x14 event for a2, kick off unit a1, and
 * dispatch a 0x2c action for the current target g_bee490. */
/* @implements 0x004254EF ff7 FUN_004254EF */
void FUN_004254EF(int a1, short a2)
{
    FUN_00430ca2(0x14, a2, 0);
    FUN_005be960(a1, 1, 1);
    FUN_00438ba6(g_bee490, 0x2c);
}

/* WHAT IT DOES: if p is non-null, release its six resource handles at 0x10..0x24. */
/* @implements 0x00428890 ff7 FUN_00428890 */
void FUN_00428890(S99f688 *p)
{
    if (p != 0) {
        FUN_00670a45(&p->f10);
        FUN_00670a45(&p->f14);
        FUN_00670a45(&p->f18);
        FUN_00670a45(&p->f1c);
        FUN_00670a45(&p->f20);
        FUN_00670a45(&p->f24);
    }
}

/* WHAT IT DOES: tear down a battle resource -- when a is the sentinel 0x439970, free the
 * g_99f688 record and detach its two model slots (6,7); then run the per-item teardown and
 * pop one queued item. */
/* @implements 0x00428417 ff7 FUN_00428417 */
void FUN_00428417(int a)
{
    if (a != 0) {
        if (a == 0x439970) {
            FUN_00428890(g_99f688);
            FUN_005e37fd(6, g_99f688->f0);
            FUN_005e37fd(7, g_99f688->f0);
        }
        FUN_00427898(a);
        FUN_0042798E();
    }
}

/* WHAT IT DOES: for the current effB slot g_be3a68, act on its bit index f4 -- if that bit is
 * set in g_be44a0, run FUN_00439010(f4); otherwise if set in g_bee740, run FUN_00438c80(f4). */
/* @implements 0x00425EAF ff7 FUN_00425EAF */
void FUN_00425EAF(void)
{
    if (g_be44a0 & (1 << g_effB[g_be3a68].f4))
        FUN_00439010(g_effB[g_be3a68].f4);
    else if (g_bee740 & (1 << g_effB[g_be3a68].f4))
        FUN_00438c80(g_effB[g_be3a68].f4);
}

/* WHAT IT DOES: if p is non-null, release its fifteen resource handles at 0x10..0x48. */
/* @implements 0x004285B0 ff7 FUN_004285B0 */
void FUN_004285B0(SResGroup *p)
{
    if (p != 0) {
        FUN_00670a45(&p->f10);
        FUN_00670a45(&p->f14);
        FUN_00670a45(&p->f18);
        FUN_00670a45(&p->f1c);
        FUN_00670a45(&p->f20);
        FUN_00670a45(&p->f24);
        FUN_00670a45(&p->f28);
        FUN_00670a45(&p->f2c);
        FUN_00670a45(&p->f30);
        FUN_00670a45(&p->f34);
        FUN_00670a45(&p->f38);
        FUN_00670a45(&p->f3c);
        FUN_00670a45(&p->f40);
        FUN_00670a45(&p->f44);
        FUN_00670a45(&p->f48);
    }
}

/* WHAT IT DOES: mark camera-shake active (g_be40dc) and flag the current effC slot g_be44a4 as
 * pending (fm2 = -1). */
/* @implements 0x004250EB ff7 FUN_004250eb */
void FUN_004250eb(void)
{
    g_be40dc = 1;
    g_effC[g_be44a4].fm2 = -1;
}

/* WHAT IT DOES: kick off a camera cue for the current effC slot -- queue event on f2, run the
 * shake with f0, then retire the slot (fm2 = -1). */
/* @implements 0x00425490 ff7 FUN_00425490 */
void FUN_00425490(void)
{
    FUN_00430ca2(g_effC[g_be44a4].f2, g_bd2820, 0);
    FUN_005c01a0(g_bd2820, g_effC[g_be44a4].f0);
    g_effC[g_be44a4].fm2 = -1;
}

/* WHAT IT DOES: tick the current effC slot's f2 countdown; on reaching zero spawn the follow-up
 * effect (g_bec990) and retire the slot, otherwise decrement. */
/* @implements 0x00425527 ff7 FUN_00425527 */
void FUN_00425527(void)
{
    if (g_effC[g_be44a4].f2 == 0) {
        g_bec990 = FUN_005bd3a6(0xfa, 0xfa, 0xfa);
        g_effC[g_be44a4].fm2 = -1;
    } else {
        g_effC[g_be44a4].f2 -= 1;
    }
}

/* WHAT IT DOES: advance the effA slot g_bf7570 -- when its counter f0 hits zero retire it
 * (fm4 = -1); otherwise nudge the target actor's y by f6 and decrement the counter. */
/* @implements 0x00426761 ff7 FUN_00426761 */
void FUN_00426761(void)
{
    if (g_effA[g_bf7570].f0 == 0) {
        g_effA[g_bf7570].fm4 = -1;
    } else {
        *g_bf76a4 = g_effA[g_bf7570].f4;
        g_actors[*g_bf76a4].pos.y += g_effA[g_bf7570].f6;
        g_effA[g_bf7570].f0 -= 1;
    }
}

/* WHAT IT DOES: tick effC slot g_be44a4; at zero retire the slot and run FUN_00430c2f, else count down. */
/* @implements 0x00427A61 ff7 FUN_00427A61 */
void FUN_00427A61(void)
{
    if (g_effC[g_be44a4].f2 == 0) {
        g_effC[g_be44a4].fm2 = -1;
        FUN_00430c2f();
    } else {
        g_effC[g_be44a4].f2 -= 1;
    }
}

/* WHAT IT DOES: tick effC slot; at zero, unless g_be40e0 is set, fire FUN_00427b92 with f4's low
 * byte and retire the slot; otherwise count down. */
/* @implements 0x00427721 ff7 FUN_00427721 */
void FUN_00427721(void)
{
    if (g_effC[g_be44a4].f2 == 0) {
        if (g_be40e0 == 0) {
            FUN_00427b92((char)g_effC[g_be44a4].f4);
            g_effC[g_be44a4].fm2 = -1;
        }
    } else {
        g_effC[g_be44a4].f2 -= 1;
    }
}

/* WHAT IT DOES: tick effC slot; at zero queue a camera event for f4 and retire the slot, else count down. */
/* @implements 0x004276A7 ff7 FUN_004276A7 */
void FUN_004276A7(void)
{
    if (g_effC[g_be44a4].f2 == 0) {
        FUN_00430ca2(g_effC[g_be44a4].f4, g_bd2820, 0);
        g_effC[g_be44a4].fm2 = -1;
    } else {
        g_effC[g_be44a4].f2 -= 1;
    }
}

/* WHAT IT DOES: tick effC slot; at zero dispatch action f6/f4 via FUN_00438ba6 and retire the slot,
 * else count down. */
/* @implements 0x00427626 ff7 FUN_00427626 */
void FUN_00427626(void)
{
    if (g_effC[g_be44a4].f2 == 0) {
        FUN_00438ba6(g_effC[g_be44a4].f6, g_effC[g_be44a4].f4);
        g_effC[g_be44a4].fm2 = -1;
    } else {
        g_effC[g_be44a4].f2 -= 1;
    }
}

/* WHAT IT DOES: advance effA slot g_bf7570's rotation axis -- publish target to *g_bf76a4, and while
 * the counter f0 is nonzero nudge the target actor's rot by fa and decrement; at zero retire (fm4=-1). */
/* @implements 0x00426809 ff7 FUN_00426809 */
void FUN_00426809(void)
{
    *g_bf76a4 = g_effA[g_bf7570].f4;
    if (g_effA[g_bf7570].f0 == 0) {
        g_effA[g_bf7570].fm4 = -1;
    } else {
        g_actors[*g_bf76a4].pos.rot += g_effA[g_bf7570].fa;
        g_effA[g_bf7570].f0 -= 1;
    }
}

/* WHAT IT DOES: read a little-endian 16-bit operand from actor idx's script at its program
 * counter, advancing pc by two. Returns (script[pc+1] << 8) | script[pc]. */
/* @implements 0x00424ECF ff7 FUN_00424ecf */
short FUN_00424ecf(short idx, u8 *script)
{
    int lo;
    int hi;
    lo = script[g_actors[idx].pc];
    g_actors[idx].pc++;
    hi = script[g_actors[idx].pc];
    g_actors[idx].pc++;
    return (short)((hi << 8) + lo);
}
