# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_alex 801B1E24 GetAlexanderGroundOffsets
# WHAT IT DOES: Works out how far each point of a mesh is from another shape.
# HOW: Takes the shape's points from the mesh's points, one after the other.
# Entry: the mesh, the shape's points, where the ways go. Exit: the ways are filled.
.section .text.GetAlexanderGroundOffsets, "ax", @progbits
.globl GetAlexanderGroundOffsets
GetAlexanderGroundOffsets:
    lw $v1, 0x0($a0)
    nop
    bgez $v1, .L801B1E38
     addiu $sp, $sp, -0x8
    addiu $v1, $v1, 0x7
.L801B1E38:
    addiu $t2, $a0, 0x4
    sra $t3, $v1, 3
    blez $t3, .L801B1EA8
     addu $t1, $zero, $zero
    addiu $t0, $a2, 0x4
    addiu $a3, $a1, 0x4
    addiu $a0, $a0, 0x8
.L801B1E54:
    lhu $v0, 0x0($t2)
    addiu $t2, $t2, 0x8
    lhu $v1, 0x0($a1)
    addiu $a1, $a1, 0x8
    addiu $t1, $t1, 0x1
    subu $v0, $v0, $v1
    sh $v0, 0x0($a2)
    lhu $v0, -0x2($a0)
    lhu $v1, -0x2($a3)
    addiu $a2, $a2, 0x8
    subu $v0, $v0, $v1
    sh $v0, -0x2($t0)
    lhu $v0, 0x0($a0)
    addiu $a0, $a0, 0x8
    lhu $v1, 0x0($a3)
    addiu $a3, $a3, 0x8
    subu $v0, $v0, $v1
    sh $v0, 0x0($t0)
    slt $v0, $t1, $t3
    bne $v0, $zero, .L801B1E54
     addiu $t0, $t0, 0x8
.L801B1EA8:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine m_alex 801B1EB4 MoveAlexanderGround
# WHAT IT DOES: Puts the points of a mesh somewhere between where they were and another shape.
# HOW: Each point is the shape's point and what is left of the way to it.
# Entry: the mesh, the shape's points, the ways of GetAlexanderGroundOffsets, how much of the way is done (0x1000 is all). Exit:
#        the mesh's points are changed.
.section .text.MoveAlexanderGround, "ax", @progbits
.globl MoveAlexanderGround
MoveAlexanderGround:
    lw $v1, 0x0($a0)
    nop
    bgez $v1, .L801B1EC8
     addiu $sp, $sp, -0x8
    addiu $v1, $v1, 0x7
.L801B1EC8:
    addiu $t3, $a0, 0x4
    ori $v0, $zero, 0x1000
    subu $a3, $v0, $a3
    sra $t4, $v1, 3
    blez $t4, .L801B1F70
     addu $t2, $zero, $zero
    addiu $t1, $a2, 0x4
    addiu $t0, $a1, 0x4
    addiu $a0, $a0, 0x8
.L801B1EEC:
    lh $v0, 0x0($a2)
    nop
    mult $v0, $a3
    lhu $v1, 0x0($a1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x0($t3)
    lh $v0, -0x2($t1)
    nop
    mult $v0, $a3
    lhu $v1, -0x2($t0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, -0x2($a0)
    lh $v0, 0x0($t1)
    nop
    mult $v0, $a3
    addiu $a1, $a1, 0x8
    addiu $a2, $a2, 0x8
    addiu $t2, $t2, 0x1
    addiu $t3, $t3, 0x8
    lhu $v1, 0x0($t0)
    addiu $t0, $t0, 0x8
    addiu $t1, $t1, 0x8
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x0($a0)
    slt $v0, $t2, $t4
    bne $v0, $zero, .L801B1EEC
     addiu $a0, $a0, 0x8
.L801B1F70:
    addiu $sp, $sp, 0x8
    jr $ra
     nop
