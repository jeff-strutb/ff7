# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_debaria 801B0314 BreakDeBarrierWall
# WHAT IT DOES: Makes the pieces the barrier breaks into.
# HOW: The list of triangles stands behind the model's points. The stack lies in the fast RAM while it is read.
# Entry: the setup. Exit: nothing.
.section .text.BreakDeBarrierWall, "ax", @progbits
.globl BreakDeBarrierWall
BreakDeBarrierWall:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $a1, 0x0($a0)
    lui $v1, 0x1F80
    ori $v1, $v1, 0x3FC
    lw $a2, 0x0($a1)
    addiu $a1, $a1, 0x4
    sw $zero, 0x24($a0)
    addu $a2, $a1, $a2
    addu $t0, $v1, $zero
    sw $sp, 0x0($t0)
    addiu $t0, $t0, -0x4
    addu $sp, $t0, $zero
    jal BreakDeBarrierTriangles
     addiu $a2, $a2, 0x8
    addiu $sp, $sp, 0x4
    lw $sp, 0x0($sp)
    nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_debaria 801B0CD4 DrawDeBarrierWall
# WHAT IT DOES: Draws the barrier while it breaks into its pieces.
# HOW: Finds the list behind the points and has all triangles drawn, with the stack in the fast RAM.
# Entry: the drawing work, the frame of the barrier. Exit: the packet pointer after the last packet.
.section .text.DrawDeBarrierWall, "ax", @progbits
.globl DrawDeBarrierWall
DrawDeBarrierWall:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    addu $a3, $a1, $zero
    sw $ra, 0x14($sp)
    lw $a1, 0x0($s0)
    lui $v1, 0xFFFF
    lw $a2, 0x0($a1)
    addiu $a1, $a1, 0x4
    addu $a2, $a1, $a2
    lw $v0, 0x0($a2)
    lui $t1, 0x1F80
    ori $t1, $t1, 0x3FC
    sw $zero, 0x24($s0)
    and $v0, $v0, $v1
    sw $v0, 0x10($s0)
    addu $t0, $t1, $zero
    sw $sp, 0x0($t0)
    addiu $t0, $t0, -0x4
    addu $sp, $t0, $zero
    jal DrawDeBarrierTriangles
     addiu $a2, $a2, 0x8
    addiu $sp, $sp, 0x4
    lw $sp, 0x0($sp)
    lw $v0, 0xC($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
