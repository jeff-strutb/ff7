# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_jammer2 801B0000 StartJammer2Effect
# WHAT IT DOES: Calls StartJammer2Task, which starts the effect: its packets, its textures, its first sound and its timetable, and lets the
#      stage go dark and green.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartJammer2Effect, "ax", @progbits
.globl StartJammer2Effect
StartJammer2Effect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartJammer2Task
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
