# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_iyashi 801B0000 StartHealingWindEffect
# WHAT IT DOES: Calls StartHealingWind, which starts Healing Wind: its textures, its packets, its timetable and its lists.
# HOW: Hands the movements that the attack brings with it back to the battle.
# Entry: that of what it calls. Exit: the address of the movements' table.
.section .text.StartHealingWindEffect, "ax", @progbits
.globl StartHealingWindEffect
StartHealingWindEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartHealingWind
     nop
    lui $v0, %hi(healing_wind_movements)
    addiu $v0, $v0, %lo(healing_wind_movements)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
