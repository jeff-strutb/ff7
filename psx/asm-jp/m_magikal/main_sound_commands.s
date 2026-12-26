# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_magikal 801B0054 StartMagicBreathEffect
# WHAT IT DOES: Calls BeginMagicBreath, which begins the enemy skill Magic Breath.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartMagicBreathEffect, "ax", @progbits
.globl StartMagicBreathEffect
StartMagicBreathEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal BeginMagicBreath
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
