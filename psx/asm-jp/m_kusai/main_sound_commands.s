# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kusai 801B0054 StartBadBreathEffect
# WHAT IT DOES: Calls BeginBadBreath, which starts the enemy skill Bad Breath.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartBadBreathEffect, "ax", @progbits
.globl StartBadBreathEffect
StartBadBreathEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal BeginBadBreath
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
