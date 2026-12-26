# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_queir 801B05EC PrepareQuake2Pieces
# WHAT IT DOES: Makes the pieces the ground will break into.
# HOW: The lists of faces stand behind the model's points. The stack lies in the fast RAM while the two lists are read.
# Entry: the work, with the model and the set of pieces. Exit: nothing.
.section .text.PrepareQuake2Pieces, "ax", @progbits
.globl PrepareQuake2Pieces
PrepareQuake2Pieces:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    lw $s0, 0x0($s1)
    lui $v1, 0x1F80
    ori $v1, $v1, 0x3FC
    lw $a2, 0x0($s0)
    addiu $s0, $s0, 0x4
    sw $zero, 0x24($s1)
    addu $a2, $s0, $a2
    addu $t0, $v1, $zero
    sw $sp, 0x0($t0)
    addiu $t0, $t0, -0x4
    addu $sp, $t0, $zero
    jal PrepareQuake2Triangles
     addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    jal PrepareQuake2Quads
     addu $a2, $v0, $zero
    addiu $sp, $sp, 0x4
    lw $sp, 0x0($sp)
    nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_queir 801B17F4 DrawQuake2Pieces
# WHAT IT DOES: Moves and draws all pieces of the ground.
# HOW: The texture page is the upper half of the word in front of the triangles. The stack lies in the fast RAM while the pieces are drawn.
# Entry: the work, frames since the ground broke. Exit: where the next packet goes.
.section .text.DrawQuake2Pieces, "ax", @progbits
.globl DrawQuake2Pieces
DrawQuake2Pieces:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    sw $ra, 0x1C($sp)
    sw $s0, 0x10($sp)
    lw $s0, 0x0($s1)
    lui $v1, 0xFFFF
    lw $a2, 0x0($s0)
    addiu $s0, $s0, 0x4
    addu $a2, $s0, $a2
    lw $v0, 0x0($a2)
    lui $t1, 0x1F80
    ori $t1, $t1, 0x3FC
    sw $zero, 0x24($s1)
    and $v0, $v0, $v1
    sw $v0, 0x10($s1)
    addu $t0, $t1, $zero
    sw $sp, 0x0($t0)
    addiu $t0, $t0, -0x4
    addu $sp, $t0, $zero
    addu $a1, $s0, $zero
    jal DrawQuake2Triangles
     addu $a3, $s2, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    addu $a2, $v0, $zero
    jal DrawQuake2Quads
     addu $a3, $s2, $zero
    addiu $sp, $sp, 0x4
    lw $sp, 0x0($sp)
    lw $v0, 0xC($s1)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
