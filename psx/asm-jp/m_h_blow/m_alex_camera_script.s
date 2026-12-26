# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_h_blow 801B0000 StartHammerblowEffect
# WHAT IT DOES: Calls StartHammerblow, which starts the limit break.
# HOW: Hands the movements that the attack brings with it back to the battle.
# Entry: that of what it calls. Exit: the address of the movements' table.
.section .text.StartHammerblowEffect, "ax", @progbits
.globl StartHammerblowEffect
StartHammerblowEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartHammerblow
     nop
    lui $v0, %hi(hammerblow_movements)
    addiu $v0, $v0, %lo(hammerblow_movements)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
