# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800A2040 SetWorldViewMatrix
# WHAT IT DOES: Calls SetRotMatrix, then SetTransMatrix.
# HOW: The same few steps as MainMenuShowLastPicture of main.
# Entry and exit: those of what it calls.
.section .text.SetWorldViewMatrix, "ax", @progbits
.globl SetWorldViewMatrix
SetWorldViewMatrix:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a0, %hi(world_view_matrix)
    addiu $a0, $a0, %lo(world_view_matrix)
    jal SetRotMatrix
     nop
    lui $a0, %hi(world_view_shift)
    addiu $a0, $a0, %lo(world_view_shift)
    jal SetTransMatrix
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
