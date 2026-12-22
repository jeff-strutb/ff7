#include "game.h"

/* A rotation and a move, 30 bytes. */
#pragma pack(push, 1)
struct EffectMatrix {
    s16 m[3][3];
    int t[3];
};
#pragma pack(pop)
/* A vector of four 16 bit values. */
struct EffectVector {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
};
/* The task slot of this effect, 32 bytes of D_00BECDC8. */
struct EffectTask {
    s16 state;
    s16 frame;
    EffectVector pos;
    EffectVector step;
};
/* The model that is drawn: its two resources. */
extern S_005D1F6B_8 D_00895B40;
/* The model of the flash, and the angles it is turned by. */
extern S_005D1B14_8 D_00895B50;
extern EffectVector D_00895B60;
void func_0052D697(void);

/* @draft 0x0052CAB0 ff7 func_0052CAB0 */
void func_0052CAB0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B4FB14) {
        local_E4o = 18;
        local_4i = (S_00428FFC_mC *)D_008959C8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/KOUDAN1", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B4FB14, local_18e);
    }
}

/* @draft 0x0052CB40 ff7 func_0052CB40 */
void func_0052CB40(int arg0, int arg1)
{
    func_0052CB55(arg0, arg1);
}

/* @draft 0x0052CB55 ff7 func_0052CB55 */
void func_0052CB55(int arg0, int arg1)
{
    func_0052CAB0();
    func_005BFCAE(arg0, arg1, 4, (int)func_0052CB8A);
    func_00430CA2(392, arg1, 64);
}

/* @draft 0x0052CB8A ff7 func_0052CB8A */
void func_0052CB8A(int arg0, int arg1)
{
    S_0052CB8A_m4 *local_4i;

    local_4i = (S_0052CB8A_m4 *)(func_005BEBC0((int)func_0052CC00) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f33, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1C = arg0;
}

/* @draft 0x0052CC00 ff7 func_0052CC00 */
void func_0052CC00(void)
{
    int unused_54c[11];
    S_0052CC00_m28 *local_28f;
    int unused_24p;
    s16 local_20c;
    int unused_1Cn[2];
    S_0052CC00_m14 *local_14o;
    int unused_10g[4];

    local_14o = (S_0052CC00_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_14o->f02) {
            local_28f = (S_0052CC00_m28 *)(func_005BEBC0((int)func_0052CF80) * 32 + (int)&D_00BECDC8[0].f00);
            local_28f->f04 = local_14o->f04;
            local_28f->f06 = local_14o->f06;
            local_28f->f08 = local_14o->f08;
            local_28f->f0C = (local_14o->f0C - local_14o->f04) / 20;
            local_28f->f0E = (local_14o->f0E - local_14o->f06) / 20;
            local_28f->f10 = (local_14o->f10 - local_14o->f08) / 20;
        }
        if (local_14o->f02 == 20) {
            func_005C00C8(local_14o->f1C);
            local_28f = (S_0052CC00_m28 *)(func_005BEBC0((int)func_0052D697) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_14o->f1C, D_00BD2828[local_14o->f1C].f2B, (P_00BADF18 *)((int)local_28f + 4));
            func_00430CA2(393, local_14o->f1C, 64);
        }
        if (local_14o->f02 > 18 && local_14o->f02 < 28) {
            for (local_20c = 0; local_20c < 3; local_20c++) {
                local_28f = (S_0052CC00_m28 *)(func_005BEBC0((int)func_0052CE85) * 32 + (int)&D_00BECDC8[0].f00);
                func_005D2D70(local_14o->f1C, D_00BD2828[local_14o->f1C].f2B, (P_00BADF18 *)((int)local_28f + 4));
                local_28f->f04 += rand() % 0x640 - 800;
                local_28f->f06 += rand() % 0x640 - 800;
                local_28f->f08 += rand() % 0x640 - 800;
                local_28f->f1A = local_20c;
            }
        }
        local_14o->f02++;
        if (local_14o->f02 == 40) {
            local_14o->f00 = 0xffff;
        }
    }
}

/* @draft 0x0052CE85 ff7 func_0052CE85 */
void func_0052CE85(void)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    S_0052CE85_m4 *local_4i;

    local_4i = (S_0052CE85_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10i = 15;
    local_Cd = 16;
    local_8e = 17;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_00895B3C = local_4i->f02;
    D_00895B30 = func_00688985(*(int *)((char *)&local_10i + local_4i->f1A * 4), D_00B4FB14);
    D_00895B34 = func_00688945(*(int *)((char *)&local_10i + local_4i->f1A * 4), D_00B4FB14);
    D_00B4FB10 = func_005D1F6B((S_005D1F6B_8 *)&D_00895B30, D_00BD27D8 + 112, 12, D_00B4FB10);
    if (!D_00DB2454 && D_00895B30) {
        local_4i->f02++;
        if (local_4i->f02 >= D_00895B30->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the ball of the koudan1 effect with its parts and moves it on.
 * HOW: Eleven parts are drawn, each by its own case. A twelfth case is there and not reached.
 *      Part i stands at (6 - i) sixths of the place, so the last ones are past the origin. Each
 *      part is one picture, the second has two more and its first one swings in size. Then the
 *      place moves by its step, and the slot is freed at frame 20.
 * Entry: the task slot of the running effect (D_00BE3A68).
 * Exit: nothing. */
/* @implements 0x0052CF80 ff7 func_0052CF80 */
void func_0052CF80(void)
{
    int unused_4m;
    EffectTask *slot;
    s16 i;
    s16 point[4];

    slot = (EffectTask *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    for (i = 0; i < 11; i++) {
        point[0] = slot->pos.x * (6 - i) / 6;
        point[1] = slot->pos.y * (6 - i) / 6;
        point[2] = slot->pos.z * (6 - i) / 6;
        switch (i) {
        case 0:
            D_00895B40.f00 = func_00688985(1, D_00B4FB14);
            D_00895B40.f04 = func_00688945(1, D_00B4FB14);
            func_005D2AB4((P_009E5084 *)point, 0x1000, 0);
            D_00B4FB10 = func_005D1F6B(&D_00895B40, D_00BD27D8 + 112, 12, D_00B4FB10);
            break;
        case 1:
            D_00895B40.f00 = func_00688985(2, D_00B4FB14);
            D_00895B40.f04 = func_00688945(2, D_00B4FB14);
            func_005D2AB4((P_009E5084 *)point, (func_00661FF8(slot->frame * 0x400) * 0x800 >> 12) + 0x2000, 0);
            D_00B4FB10 = func_005D1F6B(&D_00895B40, D_00BD27D8 + 112, 12, D_00B4FB10);
            D_00895B40.f00 = func_00688985(3, D_00B4FB14);
            D_00895B40.f04 = func_00688945(3, D_00B4FB14);
            func_005D2AB4((P_009E5084 *)point, 0x1000, 0);
            D_00B4FB10 = func_005D1F6B(&D_00895B40, D_00BD27D8 + 112, 12, D_00B4FB10);
            D_00895B40.f00 = func_00688985(4, D_00B4FB14);
            D_00895B40.f04 = func_00688945(4, D_00B4FB14);
            func_005D2AB4((P_009E5084 *)point, 0x1000, 0);
            D_00B4FB10 = func_005D1F6B(&D_00895B40, D_00BD27D8 + 112, 12, D_00B4FB10);
            break;
        case 2:
            D_00895B40.f00 = func_00688985(5, D_00B4FB14);
            D_00895B40.f04 = func_00688945(5, D_00B4FB14);
            func_005D2AB4((P_009E5084 *)point, 0x1000, 0);
            D_00B4FB10 = func_005D1F6B(&D_00895B40, D_00BD27D8 + 112, 12, D_00B4FB10);
            break;
        case 3:
            D_00895B40.f00 = func_00688985(6, D_00B4FB14);
            D_00895B40.f04 = func_00688945(6, D_00B4FB14);
            func_005D2AB4((P_009E5084 *)point, 0x1000, 0);
            D_00B4FB10 = func_005D1F6B(&D_00895B40, D_00BD27D8 + 112, 12, D_00B4FB10);
            break;
        case 4:
            D_00895B40.f00 = func_00688985(7, D_00B4FB14);
            D_00895B40.f04 = func_00688945(7, D_00B4FB14);
            func_005D2AB4((P_009E5084 *)point, 0x1000, 0);
            D_00B4FB10 = func_005D1F6B(&D_00895B40, D_00BD27D8 + 112, 12, D_00B4FB10);
            break;
        case 5:
            D_00895B40.f00 = func_00688985(8, D_00B4FB14);
            D_00895B40.f04 = func_00688945(8, D_00B4FB14);
            func_005D2AB4((P_009E5084 *)point, 0x1000, 0);
            D_00B4FB10 = func_005D1F6B(&D_00895B40, D_00BD27D8 + 112, 12, D_00B4FB10);
            break;
        case 6:
            D_00895B40.f00 = func_00688985(9, D_00B4FB14);
            D_00895B40.f04 = func_00688945(9, D_00B4FB14);
            func_005D2AB4((P_009E5084 *)point, 0x1000, 0);
            D_00B4FB10 = func_005D1F6B(&D_00895B40, D_00BD27D8 + 112, 12, D_00B4FB10);
            break;
        case 7:
            D_00895B40.f00 = func_00688985(10, D_00B4FB14);
            D_00895B40.f04 = func_00688945(10, D_00B4FB14);
            func_005D2AB4((P_009E5084 *)point, 0x1000, 0);
            D_00B4FB10 = func_005D1F6B(&D_00895B40, D_00BD27D8 + 112, 12, D_00B4FB10);
            break;
        case 8:
            D_00895B40.f00 = func_00688985(11, D_00B4FB14);
            D_00895B40.f04 = func_00688945(11, D_00B4FB14);
            func_005D2AB4((P_009E5084 *)point, 0x1000, 0);
            D_00B4FB10 = func_005D1F6B(&D_00895B40, D_00BD27D8 + 112, 12, D_00B4FB10);
            break;
        case 9:
            D_00895B40.f00 = func_00688985(12, D_00B4FB14);
            D_00895B40.f04 = func_00688945(12, D_00B4FB14);
            func_005D2AB4((P_009E5084 *)point, 0x1000, 0);
            D_00B4FB10 = func_005D1F6B(&D_00895B40, D_00BD27D8 + 112, 12, D_00B4FB10);
            break;
        case 10:
            D_00895B40.f00 = func_00688985(13, D_00B4FB14);
            D_00895B40.f04 = func_00688945(13, D_00B4FB14);
            func_005D2AB4((P_009E5084 *)point, 0x1000, 0);
            D_00B4FB10 = func_005D1F6B(&D_00895B40, D_00BD27D8 + 112, 12, D_00B4FB10);
            break;
        case 11:
            D_00895B40.f00 = func_00688985(14, D_00B4FB14);
            D_00895B40.f04 = func_00688945(14, D_00B4FB14);
            func_005D2AB4((P_009E5084 *)point, 0x1000, 0);
            D_00B4FB10 = func_005D1F6B(&D_00895B40, D_00BD27D8 + 112, 12, D_00B4FB10);
        }
    }
    if (D_00DB2454) {
        return;
    }
    slot->pos.x += slot->step.x;
    slot->pos.y += slot->step.y;
    slot->pos.z += slot->step.z;
    slot->frame++;
    if (slot->frame == 20) {
        slot->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws the flash of the koudan1 effect.
 * HOW: A model that always faces the viewer: the place is projected, the matrix is cleared but
 *      for a size that grows by 800 for each frame from 4096, and a turn is multiplied in. The
 *      value f0A of the model follows the frame number, and the slot is freed at frame 15.
 * Entry: the task slot of the running effect (D_00BE3A68).
 * Exit: nothing. */
/* @implements 0x0052D697 ff7 func_0052D697 */
void func_0052D697(void)
{
    int unused_8l[2];
    EffectTask *slot;
    int unused_10m;
    s16 i;
    int unused_38a;
    EffectMatrix matrix;
    EffectMatrix rot_m;
    int pers_flag;

    slot = (EffectTask *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00895B50.f00 = func_00688905(0, D_00B4FB14);
    for (i = 0; i < 3; i++) {
        matrix.m[2][i] = 0;
        matrix.m[1][i] = 0;
        matrix.m[0][i] = 0;
    }
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)&slot->pos, (P_00A21A58 *)matrix.t, &pers_flag);
    matrix.m[2][2] = slot->frame * 800 + 0x1000;
    matrix.m[1][1] = matrix.m[2][2];
    matrix.m[0][0] = matrix.m[1][1];
    func_00662598((P_009E5084 *)&D_00895B60, (S_005D2B8F_C *)&rot_m);
    func_006619F6((S_00663133_8 *)&matrix, (S_005D2B8F_C *)&rot_m);
    func_00663133((S_00663133_8 *)&matrix);
    func_006631C7((S_00660E0B_8 *)&matrix);
    func_00662E1F(0, 0, 0);
    D_00895B50.f0A = slot->frame * 256;
    D_00B4FB10 = func_005D1B14(&D_00895B50, D_00BD27D8 + 112, 12, D_00B4FB10);
    if (D_00DB2454) {
        return;
    }
    slot->frame++;
    if (slot->frame == 15) {
        slot->state = 0xffff;
    }
}
