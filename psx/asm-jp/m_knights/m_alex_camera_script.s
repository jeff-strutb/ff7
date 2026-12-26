# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_knights 801B1E40 ReadKnightsCameraFrames
# WHAT IT DOES: Reads the next number of a script.
# HOW: A number below zero stands for a variable, whose value is given in its place.
# Entry: where the script's place is kept. Exit: the number; the place moves on.
.section .text.ReadKnightsCameraFrames, "ax", @progbits
.globl ReadKnightsCameraFrames
ReadKnightsCameraFrames:
    lw $v1, 0x0($a0)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0x0($a0)
    lh $v1, 0x0($v1)
    nop
    bgez $v1, .L801B1E74
     nop
    lui $v0, %hi(camera_script_variables)
    addiu $v0, $v0, %lo(camera_script_variables)
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    lh $v1, 0x0($v0)
.L801B1E74:
    jr $ra
     addu $v0, $v1, $zero
