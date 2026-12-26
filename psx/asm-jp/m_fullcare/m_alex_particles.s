# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_fullcare 801B0020 ParticlesClear
# WHAT IT DOES: Empties the list of particles.
# HOW: A particle without a routine is free.
# Entry: nothing. Exit: nothing.
.section .text.ParticlesClear, "ax", @progbits
.globl ParticlesClear
ParticlesClear:
    ori $v1, $zero, 0xC7
    lui $v0, %hi(D_801E6494)
    addiu $v0, $v0, %lo(D_801E6494)
.L801B002C:
    sw $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L801B002C
     addiu $v0, $v0, -0x4
    jr $ra
     nop
