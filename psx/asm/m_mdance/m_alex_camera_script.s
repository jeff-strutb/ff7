# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_mdance 801B0054 StartMogDanceEffect
# WHAT IT DOES: Calls BeginMogDance, which begins Mog Dance.
# HOW: The same few steps as AlexanderEntry of m_alex.
# Entry and exit: those of what it calls.
.section .text.StartMogDanceEffect, "ax", @progbits
.globl StartMogDanceEffect
StartMogDanceEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal BeginMogDance
     nop
    lui $v0, %hi(mog_dance_data)
    addiu $v0, $v0, %lo(mog_dance_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
