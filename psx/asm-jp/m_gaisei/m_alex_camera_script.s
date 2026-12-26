# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_gaisei 801B0000 StartLandscaperEffect
# WHAT IT DOES: Calls StartLandscaperTasks, which starts the whole limit break.
# HOW: Hands the movements that the attack brings with it back to the battle.
# Entry: that of what it calls. Exit: the address of the movements' table.
.section .text.StartLandscaperEffect, "ax", @progbits
.globl StartLandscaperEffect
StartLandscaperEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartLandscaperTasks
     nop
    lui $v0, %hi(landscaper_movements)
    addiu $v0, $v0, %lo(landscaper_movements)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
