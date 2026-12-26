# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_goblinp 801B0054 StartGoblinPunchEffect
# WHAT IT DOES: Calls BeginGoblinPunch, which starts the enemy skill Goblin Punch.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartGoblinPunchEffect, "ax", @progbits
.globl StartGoblinPunchEffect
StartGoblinPunchEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal BeginGoblinPunch
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
