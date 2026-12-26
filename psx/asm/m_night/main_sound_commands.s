# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_night 801B0054 StartNightmare
# WHAT IT DOES: Calls StartNightmareTasks, which gets Nightmare ready.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartNightmare, "ax", @progbits
.globl StartNightmare
StartNightmare:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartNightmareTasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
