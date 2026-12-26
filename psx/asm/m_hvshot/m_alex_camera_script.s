# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hvshot 801B0000 StartBigShotEffect
# WHAT IT DOES: Calls StartBigShot, which starts the limit break.
# HOW: Hands the movements that the attack brings with it back to the battle.
# Entry: that of what it calls. Exit: the address of the movements' table.
.section .text.StartBigShotEffect, "ax", @progbits
.globl StartBigShotEffect
StartBigShotEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartBigShot
     nop
    lui $v0, %hi(big_shot_movements)
    addiu $v0, $v0, %lo(big_shot_movements)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
