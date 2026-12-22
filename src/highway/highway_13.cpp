#include "game.h"

/* @draft 0x0065DFF0 ff7 Object::func_0065DFF0 */
int Object::func_0065DFF0(int arg0)
{
    int local_4i;

    local_4i = ((S_0065DFF0_m8 *)this)->f0C[arg0];
    if (local_4i >= ((S_0065DFF0_m8 *)this)->f04) {
        return 0;
    }
    return ((S_0065DFF0_m8 *)this)->f00 + local_4i;
}
