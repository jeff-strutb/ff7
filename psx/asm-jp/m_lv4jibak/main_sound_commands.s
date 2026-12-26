# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_lv4jibak 801B0070 StartLevel4SuicideEffect
# WHAT IT DOES: Calls BeginLevel4Suicide, which begins the enemy skill Level 4 Suicide.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartLevel4SuicideEffect, "ax", @progbits
.globl StartLevel4SuicideEffect
StartLevel4SuicideEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal BeginLevel4Suicide
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
