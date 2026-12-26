# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_lv5deth 801B0054 StartLevel5DeathEffect
# WHAT IT DOES: Calls BeginLevel5Death, which begins the enemy skill Level 5 Death.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartLevel5DeathEffect, "ax", @progbits
.globl StartLevel5DeathEffect
StartLevel5DeathEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal BeginLevel5Death
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
