#include "game.h"

/* WHAT IT DOES: Runs at the start of the program and gives the work value battleWorkA its
 *      memory.
 * HOW: Only calls the routine after it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005BF940 ff7 StartUpBattleWorkA */
void StartUpBattleWorkA(void)
{
    PointBattleWorkA();
}

/* WHAT IT DOES: Lets battleWorkA point at its own place in memory.
 * HOW: The scripts and tasks of the battle use the eight work values battleWorkA to battleWorkH
 *      as shared memory for single numbers.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005BF94A ff7 PointBattleWorkA */
void PointBattleWorkA(void)
{
    battleWorkA = (int *)battleWorkMemoryA;
}

/* WHAT IT DOES: Runs at the start of the program and gives the work value battleWorkB its
 *      memory.
 * HOW: Only calls the routine after it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005BF959 ff7 StartUpBattleWorkB */
void StartUpBattleWorkB(void)
{
    PointBattleWorkB();
}

/* WHAT IT DOES: Lets battleWorkB point at its own place in memory.
 * HOW: The scripts and tasks of the battle use the eight work values battleWorkA to battleWorkH
 *      as shared memory for single numbers.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005BF963 ff7 PointBattleWorkB */
void PointBattleWorkB(void)
{
    battleWorkB = (int *)battleWorkMemoryB;
}

/* WHAT IT DOES: Runs at the start of the program and gives the work value battleWorkC its
 *      memory.
 * HOW: Only calls the routine after it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005BF972 ff7 StartUpBattleWorkC */
void StartUpBattleWorkC(void)
{
    PointBattleWorkC();
}

/* WHAT IT DOES: Lets battleWorkC point at its own place in memory.
 * HOW: The scripts and tasks of the battle use the eight work values battleWorkA to battleWorkH
 *      as shared memory for single numbers.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005BF97C ff7 PointBattleWorkC */
void PointBattleWorkC(void)
{
    battleWorkC = (int *)battleWorkMemoryC;
}

/* WHAT IT DOES: Runs at the start of the program and gives the work value battleWorkD its
 *      memory.
 * HOW: Only calls the routine after it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005BF98B ff7 StartUpBattleWorkD */
void StartUpBattleWorkD(void)
{
    PointBattleWorkD();
}

/* WHAT IT DOES: Lets battleWorkD point at its own place in memory.
 * HOW: The scripts and tasks of the battle use the eight work values battleWorkA to battleWorkH
 *      as shared memory for single numbers.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005BF995 ff7 PointBattleWorkD */
void PointBattleWorkD(void)
{
    battleWorkD = (int *)battleWorkMemoryD;
}

/* WHAT IT DOES: Runs at the start of the program and gives the work value battleWorkE its
 *      memory.
 * HOW: Only calls the routine after it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005BF9A4 ff7 StartUpBattleWorkE */
void StartUpBattleWorkE(void)
{
    PointBattleWorkE();
}

/* WHAT IT DOES: Lets battleWorkE point at its own place in memory.
 * HOW: The scripts and tasks of the battle use the eight work values battleWorkA to battleWorkH
 *      as shared memory for single numbers.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005BF9AE ff7 PointBattleWorkE */
void PointBattleWorkE(void)
{
    battleWorkE = (int *)battleWorkMemoryE;
}

/* WHAT IT DOES: Runs at the start of the program and gives the work value battleWorkF its
 *      memory.
 * HOW: Only calls the routine after it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005BF9BD ff7 StartUpBattleWorkF */
void StartUpBattleWorkF(void)
{
    PointBattleWorkF();
}

/* WHAT IT DOES: Lets battleWorkF point at its own place in memory.
 * HOW: The scripts and tasks of the battle use the eight work values battleWorkA to battleWorkH
 *      as shared memory for single numbers.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005BF9C7 ff7 PointBattleWorkF */
void PointBattleWorkF(void)
{
    battleWorkF = (int *)battleWorkMemoryF;
}

/* WHAT IT DOES: Runs at the start of the program and gives the work value battleWorkG its
 *      memory.
 * HOW: Only calls the routine after it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005BF9D6 ff7 StartUpBattleWorkG */
void StartUpBattleWorkG(void)
{
    PointBattleWorkG();
}

/* WHAT IT DOES: Lets battleWorkG point at its own place in memory.
 * HOW: The scripts and tasks of the battle use the eight work values battleWorkA to battleWorkH
 *      as shared memory for single numbers.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005BF9E0 ff7 PointBattleWorkG */
void PointBattleWorkG(void)
{
    battleWorkG = (int *)battleWorkMemoryG;
}

/* WHAT IT DOES: Runs at the start of the program and gives the work value battleWorkH its
 *      memory.
 * HOW: Only calls the routine after it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005BF9EF ff7 StartUpBattleWorkH */
void StartUpBattleWorkH(void)
{
    PointBattleWorkH();
}

/* WHAT IT DOES: Lets battleWorkH point at its own place in memory.
 * HOW: The scripts and tasks of the battle use the eight work values battleWorkA to battleWorkH
 *      as shared memory for single numbers.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005BF9F9 ff7 PointBattleWorkH */
void PointBattleWorkH(void)
{
    battleWorkH = (int *)battleWorkMemoryH;
}
