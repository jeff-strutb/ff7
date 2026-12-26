# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wpsi 801B08B4 ProjectSpiritLanceTrailEdge
# WHAT IT DOES: Puts the two edges of a trail's step on the screen.
# HOW: The view must have been set. The depth is that of the first edge.
# Entry: the work record, the points of both edges. Exit: the work record's screen points and depth.
.section .text.ProjectSpiritLanceTrailEdge, "ax", @progbits
.globl ProjectSpiritLanceTrailEdge
ProjectSpiritLanceTrailEdge:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    addu $a0, $a1, $zero
    addiu $a1, $s0, 0x40
    sw $s3, 0x1C($sp)
    addu $s3, $a2, $zero
    sw $s2, 0x18($sp)
    addiu $s2, $s0, 0x4
    addu $a2, $s2, $zero
    sw $s1, 0x14($sp)
    addiu $s1, $s0, 0xC
    sw $ra, 0x20($sp)
    jal RotTransPers
     addu $a3, $s1, $zero
    addu $a0, $s3, $zero
    addiu $a1, $s0, 0x44
    addu $a2, $s2, $zero
    addu $a3, $s1, $zero
    jal RotTransPers
     sw $v0, 0x8($s0)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_wpsi 801B0A8C AddSpiritLanceTrailPoint
# WHAT IT DOES: Adds a point to a trail.
# HOW: The points go round in a list. When it is full the oldest one drops out.
# Entry: the trail, the point. Exit: nothing.
.section .text.AddSpiritLanceTrailPoint, "ax", @progbits
.globl AddSpiritLanceTrailPoint
AddSpiritLanceTrailPoint:
    lw $a2, 0x0($a0)
    lw $a3, 0x4($a0)
    lw $v1, 0x8($a0)
    sll $v0, $a2, 2
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sw $a1, 0xC($v0)
    slti $v0, $v1, 0x18
    bne $v0, $zero, .L801B0AB8
     addiu $a2, $a2, 0x1
    ori $v1, $zero, 0x18
.L801B0AB8:
    slti $v0, $a2, 0x18
    bne $v0, $zero, .L801B0AC8
     nop
    addu $a2, $zero, $zero
.L801B0AC8:
    bne $a2, $a3, .L801B0AF0
     nop
    addiu $v1, $v1, -0x1
    bgez $v1, .L801B0AE0
     addiu $a3, $a3, 0x1
    addu $v1, $zero, $zero
.L801B0AE0:
    slti $v0, $a3, 0x18
    bne $v0, $zero, .L801B0AF0
     nop
    addu $a3, $zero, $zero
.L801B0AF0:
    sw $a2, 0x0($a0)
    sw $a3, 0x4($a0)
    jr $ra
     sw $v1, 0x8($a0)
