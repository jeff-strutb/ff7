# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_harrier 801B0000 PlayHarrierShot
# WHAT IT DOES: Calls StartHarrierShot, which loads the textures of the harrier shots, starts them for every target and plays the sound.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.PlayHarrierShot, "ax", @progbits
.globl PlayHarrierShot
PlayHarrierShot:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartHarrierShot
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
