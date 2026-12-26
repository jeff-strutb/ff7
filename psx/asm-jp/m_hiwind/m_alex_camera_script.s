# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hiwind 801B0000 StartHighwindLimitEffect
# WHAT IT DOES: Calls StartHighwindLimit, which loads the textures and starts Highwind.
# HOW: Hands the movements that the attack brings with it back to the battle.
# Entry: that of what it calls. Exit: the address of the movements' table.
.section .text.StartHighwindLimitEffect, "ax", @progbits
.globl StartHighwindLimitEffect
StartHighwindLimitEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartHighwindLimit
     nop
    lui $v0, %hi(highwind_limit_movements)
    addiu $v0, $v0, %lo(highwind_limit_movements)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
