# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_erave 801B0054 StartEarthRaveEffect
# WHAT IT DOES: Calls StartEarthRave, which starts the limit break Earth Rave.
# HOW: Hands the movements that the attack brings with it back to the battle.
# Entry: that of what it calls. Exit: the address of the movements' table.
.section .text.StartEarthRaveEffect, "ax", @progbits
.globl StartEarthRaveEffect
StartEarthRaveEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartEarthRave
     nop
    lui $v0, %hi(earth_rave_movements)
    addiu $v0, $v0, %lo(earth_rave_movements)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
