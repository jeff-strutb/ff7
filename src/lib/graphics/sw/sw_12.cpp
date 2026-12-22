#include "game.h"

/* @draft 0x006B2340 ff7 func_006B2340 */
void func_006B2340(S_006B2340_8 *arg0, S_006B2340_C *arg1, S_006B2340_10 *arg2, S_006B2340_14 *arg3)
{
    float local_8a;
    float local_4i;

    arg3->f00 = arg1->f00 - arg0->f00;
    arg3->f04 = arg2->f00 - arg0->f00;
    arg3->f08 = arg1->f04 - arg0->f04;
    arg3->f0C = arg2->f04 - arg0->f04;
    local_4i = arg3->f00 * arg3->f0C;
    local_8a = arg3->f04 * arg3->f08;
    arg3->f10 = 1.0f / (local_4i - local_8a);
    arg3->f14 = 1.0f / (local_8a - local_4i);
}

/* @draft 0x006B23CE ff7 func_006B23CE */
void func_006B23CE(S_006B23CE_8 *arg0, S_006A6F01_m14 *arg1, S_006A67F0_mC *arg2, S_006B23CE_14 *arg3)
{
    float local_8a;
    float local_4i;

    arg3->f00 = arg1->f00 - arg0->f00;
    arg3->f04 = arg2->f00 - arg0->f00;
    arg3->f08 = arg1->f04 - arg0->f04;
    arg3->f0C = arg2->f04 - arg0->f04;
    local_4i = arg3->f00 * arg3->f0C;
    local_8a = arg3->f04 * arg3->f08;
    arg3->f10 = 1.0f / (local_4i - local_8a);
    arg3->f14 = 1.0f / (local_8a - local_4i);
}

/* @draft 0x006B245C ff7 func_006B245C */
float func_006B245C(float arg0, float arg1, S_006B23CE_14 *arg2)
{
    return (arg0 * arg2->f0C - arg1 * arg2->f08) * arg2->f10;
}

/* @draft 0x006B247B ff7 func_006B247B */
float func_006B247B(float arg0, float arg1, S_006B23CE_14 *arg2)
{
    return (arg0 * arg2->f04 - arg1 * arg2->f00) * arg2->f14;
}
