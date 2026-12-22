#include "game.h"

/* @draft 0x00718D70 ff7 func_00718D70 */
int func_00718D70(int arg0)
{
    int local_4i;

    func_006C380E(D_00917948, 0);
    local_4i = D_00917948;
    D_00917948 += arg0;
    if (D_00917948 < 0) {
        D_00917948 = 0;
    }
    if (D_00917948 > 255) {
        D_00917948 = 255;
    }
    return local_4i;
}
