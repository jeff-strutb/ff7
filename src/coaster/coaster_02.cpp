/* @flags /Od /Ob1 */
#include "game.h"

/* @draft 0x005EA830 ff7 func_005EA830 */
void func_005EA830(void)
{
    int local_Cb;
    int *local_8;
    int local_4i;

    local_4i = Entry_00C30DF4(6);
    if (local_4i >= D_00C30DEC) {
        local_8 = 0;
    } else {
        local_8 = (int *)(D_00C30DE8 + local_4i);
    }
    D_00C30F70 = local_8;
    local_Cb = Entry_00C30DF4(5);
    D_00C30F48 = (int *)(local_Cb >= D_00C30DEC ? 0 : D_00C30DE8 + local_Cb);
    D_00C30FA8 = 0;
    D_00C30FAC = -0x1b76;
    D_00C30FB0 = 200;
    func_005EAA63(0);
    D_00C30F40 = 1;
}

/* @draft 0x005EA8E3 ff7 func_005EA8E3 */
void func_005EA8E3(void)
{
    int local_44j;
    int local_40h;
    int local_3Cl;
    int local_38e;
    s16 local_34g[2];
    s16 local_30d[2];
    s16 local_2Ch[2];
    s16 local_28b[2];
    s16 local_24c[4];
    int local_1Cc[2];
    s16 local_14a[2];
    s16 local_10n;
    s16 local_Cj[2];
    s16 local_8h;
    int local_4i;

    local_34g[0] = 0x1000;
    local_34g[1] = 0;
    local_30d[0] = 0;
    local_30d[1] = 0;
    local_2Ch[0] = 0x1000;
    local_2Ch[1] = 0;
    local_28b[0] = 0;
    local_28b[1] = 0;
    local_24c[0] = 0x1000;
    *(int *)((char *)local_24c + 2) = 0;
    *(int *)((char *)local_24c + 6) = 0;
    *(int *)((char *)local_1Cc + 2) = 0;
    func_005EA104(D_00C30E28, -100, (S_005EB53F_m68 *)(int)&local_44j, (S_005EA104_14 *)(int)local_14a);
    D_00C30E28 += D_00C30E18;
    D_00C30F98 = local_44j;
    D_00C30F9C = local_40h;
    D_00C30FA0 = local_3Cl;
    D_00C30FA4 = local_38e;
    D_00C30F88 = D_00C30F98;
    D_00C30F8C = D_00C30F9C;
    D_00C30F90 = D_00C30FA0;
    D_00C30F94 = D_00C30FA4;
    if (local_14a[0] < 0) {
        local_14a[0] += 0x1000;
    }
    local_4i = func_00661FF8(local_14a[0]) / 15;
    if (local_4i > 0 && D_00C30E18 > 0xa7f8) {
        D_00C30E18 -= local_4i;
    }
    if (local_4i < 0 && D_00C30E18 < 0x1d4c0) {
        D_00C30E18 -= local_4i;
    }
    local_Cj[0] = -local_14a[0];
    local_Cj[1] = -local_14a[1];
    local_8h = -local_10n;
    func_00662598((P_009E5084 *)(int)local_Cj, (S_005D2B8F_C *)(int)local_34g);
    func_005E9F5D((S_005D2B8F_C *)(int)local_34g, (S_005D2B8F_C *)D_00C30F50, (S_005D2B8F_C *)D_00C30F50);
}

/* @draft 0x005EAA63 ff7 func_005EAA63 */
void func_005EAA63(u8 arg0)
{
    int local_8a;
    int local_4i;

    local_4i = D_00C30F48[arg0];
    local_8a = Entry_00C30DF4(4);
    D_00C30F80 = (local_8a >= D_00C30DEC ? 0 : D_00C30DE8 + local_8a) + local_4i;
    D_00C30F44 = *D_00C30F70;
}

/* @draft 0x005EAACE ff7 func_005EAACE */
void func_005EAACE(void)
{
}
