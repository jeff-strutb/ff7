# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_dynamite 801B0000 StartDynamiteEffect
# WHAT IT DOES: Calls StartDynamite, which starts the limit break Dynamite.
# HOW: Hands the movements that the attack brings with it back to the battle.
# Entry: that of what it calls. Exit: the address of the movements' table.
.section .text.StartDynamiteEffect, "ax", @progbits
.globl StartDynamiteEffect
StartDynamiteEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartDynamite
     nop
    lui $v0, %hi(dynamite_movements)
    addiu $v0, $v0, %lo(dynamite_movements)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
