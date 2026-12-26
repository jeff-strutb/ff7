# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_daionpa 801B0000 PlayGreatSoundWave
# WHAT IT DOES: Calls StartGreatSoundWave, which starts Great Sound Wave: its packets, its textures, its first sound and the task that runs
#      it, and lets the stage go dark and blue.
# HOW: Nothing but the call.
# Entry and exit: those of what it calls.
.section .text.PlayGreatSoundWave, "ax", @progbits
.globl PlayGreatSoundWave
PlayGreatSoundWave:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartGreatSoundWave
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
