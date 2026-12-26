# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_gaishu 801B0000 StartGauntletEffect
# WHAT IT DOES: Calls StartGauntletTasks, which starts the whole effect.
# HOW: Hands the movements that the attack brings with it back to the battle.
# Entry: that of what it calls. Exit: the address of the movements' table.
.section .text.StartGauntletEffect, "ax", @progbits
.globl StartGauntletEffect
StartGauntletEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartGauntletTasks
     nop
    lui $v0, %hi(gauntlet_movements)
    addiu $v0, $v0, %lo(gauntlet_movements)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
