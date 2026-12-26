# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_mod 801B0000 StartDragonLimitEffect
# WHAT IT DOES: Calls StartDragonLimitTargets, which starts the limit break with the dragon.
# HOW: The same few steps as AlexanderEntry of m_alex.
# Entry and exit: those of what it calls.
.section .text.StartDragonLimitEffect, "ax", @progbits
.globl StartDragonLimitEffect
StartDragonLimitEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartDragonLimitTargets
     nop
    lui $v0, %hi(dragon_limit_data)
    addiu $v0, $v0, %lo(dragon_limit_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
