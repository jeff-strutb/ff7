#include "game.h"

/* @draft 0x006590B0 ff7 Object::func_006590B0 */
S_006590B0_m8 *Object::func_006590B0(void)
{
    int local_4i;

    ((S_006590B0_m8 *)this)->f00 = 0;
    for (local_4i = 0; local_4i < 4; local_4i++) {
        *(int *)((char *)this + local_4i * 4 + 8) = 0;
        *(u8 *)((char *)this + local_4i + 1) = 0;
    }
    return (S_006590B0_m8 *)this;
}

/* @draft 0x006590F8 ff7 Object::func_006590F8 */
u8 Object::func_006590F8(void)
{
    S_006592CD_8 *local_4i;

    local_4i = D_00D7EABC;
    ((S_006590F8_m8 *)this)->f08 = ((Object *)D_00D7EABC)->func_006598CE(174, local_4i, 0, 0, 0, 0, 0, 0);
    ((S_006590F8_m8 *)this)->f0C = ((Object *)D_00D7EABC)->func_006598CE(165, local_4i, 0, 0, 0, 0, 0, 0);
    ((S_006590F8_m8 *)this)->f10 = ((Object *)D_00D7EABC)->func_006598CE(163, local_4i, 0, 0, 0, 0, 0, 0);
    ((S_006590F8_m8 *)this)->f14 = ((Object *)D_00D7EABC)->func_006598CE(167, local_4i, 0, 0, 0, 0, 0, 0);
    return 1;
}

/* @draft 0x006591A7 ff7 Object::func_006591A7 */
void Object::func_006591A7(void)
{
    if (((S_006591A7_m4 *)this)->f01) {
        ((Object *)((S_006591A7_m4 *)this)->f08)->func_006596C0(-500, 0, ((S_006591A7_m4 *)this)->f00);
    }
    if (((S_006591A7_m4 *)this)->f02) {
        ((Object *)((S_006591A7_m4 *)this)->f0C)->func_006596C0(-300, 0, ((S_006591A7_m4 *)this)->f00);
    }
    if (((S_006591A7_m4 *)this)->f03) {
        ((Object *)((S_006591A7_m4 *)this)->f10)->func_006596C0(0, 0, ((S_006591A7_m4 *)this)->f00);
    }
    if (((S_006591A7_m4 *)this)->f04) {
        ((Object *)((S_006591A7_m4 *)this)->f14)->func_006596C0(-500, 1, ((S_006591A7_m4 *)this)->f00);
    }
}
