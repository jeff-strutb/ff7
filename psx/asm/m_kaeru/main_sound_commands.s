# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kaeru 801B0054 StartFrogSongEffect
# WHAT IT DOES: Calls BeginFrogSong, which starts Frog Song.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.StartFrogSongEffect, "ax", @progbits
.globl StartFrogSongEffect
StartFrogSongEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal BeginFrogSong
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
