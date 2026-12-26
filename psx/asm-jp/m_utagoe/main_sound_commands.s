# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_utagoe 801B0054 StartSongEffect
# WHAT IT DOES: Calls StartSongNotes, which begins the song.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartSongEffect, "ax", @progbits
.globl StartSongEffect
StartSongEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartSongNotes
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
