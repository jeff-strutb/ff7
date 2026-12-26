# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kakusan 801B0020 GetTargetsAimCentre
# WHAT IT DOES: Gives the middle of all targets.
# HOW: Adds up the places of the centre parts of the targets and divides by how many there are.
# Entry: the targets as bits, where the result goes. Exit: center is set. There must be at least one target.
.section .text.GetTargetsAimCentre, "ax", @progbits
.globl GetTargetsAimCentre
GetTargetsAimCentre:
    addiu $sp, $sp, -0x40
    sw $s2, 0x30($sp)
    addu $s2, $a1, $zero
    sw $s1, 0x2C($sp)
    addu $s1, $zero, $zero
    sw $s0, 0x28($sp)
    addu $s0, $zero, $zero
    sll $a0, $a0, 16
    sw $s3, 0x34($sp)
    sra $s3, $a0, 16
    sw $ra, 0x38($sp)
    sw $zero, 0x18($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x10($sp)
    sll $v0, $s0, 16
.L801B005C:
    sra $a0, $v0, 16
    srav $v0, $s3, $a0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B00DC
     addiu $v0, $s0, 0x1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $sp, 0x20
    addiu $s1, $s1, 0x1
    lh $v0, 0x20($sp)
    lw $v1, 0x10($sp)
    lw $a0, 0x14($sp)
    lw $a1, 0x18($sp)
    addu $v0, $v0, $v1
    sw $v0, 0x10($sp)
    lh $v0, 0x22($sp)
    lh $v1, 0x24($sp)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sw $v0, 0x14($sp)
    sw $v1, 0x18($sp)
    addiu $v0, $s0, 0x1
.L801B00DC:
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B005C
     sll $v0, $s0, 16
    sll $v1, $s1, 16
    lw $v0, 0x10($sp)
    sra $v1, $v1, 16
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0110
     nop
    break 7
.L801B0110:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0128
     lui $at, 0x8000
    bne $v0, $at, .L801B0128
     nop
    break 6
.L801B0128:
    mflo $v0
    nop
    sh $v0, 0x0($s2)
    lw $v0, 0x14($sp)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B014C
     nop
    break 7
.L801B014C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0164
     lui $at, 0x8000
    bne $v0, $at, .L801B0164
     nop
    break 6
.L801B0164:
    mflo $v0
    nop
    sh $v0, 0x2($s2)
    lw $v0, 0x18($sp)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0188
     nop
    break 7
.L801B0188:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B01A0
     lui $at, 0x8000
    bne $v0, $at, .L801B01A0
     nop
    break 6
.L801B01A0:
    mflo $v0
    nop
    sh $v0, 0x4($s2)
    lw $ra, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_kakusan 801B01CC RandomPointOnSphere
# WHAT IT DOES: Gives a random point on a shell above the origin. Nothing here is known to call it.
# HOW: Takes a point straight along the y axis, at the given distance with a random part added or taken away, and tilts it by up to 400 of 4096
#      about x and z.
# Entry: the distance, how far it may differ, where the result goes. Exit: point is set.
.section .text.RandomPointOnSphere, "ax", @progbits
.globl RandomPointOnSphere
RandomPointOnSphere:
    addiu $sp, $sp, -0x58
    sw $s0, 0x40($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x44($sp)
    addu $s1, $a1, $zero
    sw $s3, 0x4C($sp)
    addu $s3, $a2, $zero
    sw $ra, 0x50($sp)
    sw $s2, 0x48($sp)
    sh $zero, 0x14($sp)
    jal func_80042BE0
     sh $zero, 0x10($sp)
    sll $v1, $s1, 16
    sra $v1, $v1, 16
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0214
     nop
    break 7
.L801B0214:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B022C
     lui $at, 0x8000
    bne $v0, $at, .L801B022C
     nop
    break 6
.L801B022C:
    mfhi $v1
    lui $s2, 0x51EB
    ori $s2, $s2, 0x851F
    sh $zero, 0x1A($sp)
    sll $v1, $v1, 1
    subu $v1, $v1, $s1
    addu $s0, $s0, $v1
    jal func_80042BE0
     sh $s0, 0x12($sp)
    mult $v0, $s2
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x190
    jal func_80042BE0
     sh $v0, 0x18($sp)
    mult $v0, $s2
    addiu $a0, $sp, 0x18
    addiu $s0, $sp, 0x20
    addu $a1, $s0, $zero
    sra $v1, $v0, 31
    mfhi $a2
    sra $a2, $a2, 8
    subu $a2, $a2, $v1
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sll $v1, $v1, 3
    addu $v1, $v1, $a2
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x190
    jal RotMatrix
     sh $v0, 0x1C($sp)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    jal ApplyMatrixSV
     addu $a2, $s3, $zero
    lw $ra, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_kakusan 801B02FC PlaceTurnedSprite
# WHAT IT DOES: Sets the geometry processor to draw something at a place, facing the camera, with a turn and a size of its own.
#      Nothing here is known to call it.
# HOW: Only the place goes through the camera's matrix. It can be moved along the line of sight. The size and the turn then make the new matrix.
# Entry: the place, the turn, the size (0x1000 is 1), how far to move the place away from the camera. Exit: the matrix is set for drawing.
.section .text.PlaceTurnedSprite, "ax", @progbits
.globl PlaceTurnedSprite
PlaceTurnedSprite:
    addiu $sp, $sp, -0x80
    sw $s3, 0x74($sp)
    addu $s3, $a0, $zero
    sw $s4, 0x78($sp)
    addu $s4, $a1, $zero
    sw $s1, 0x6C($sp)
    addu $s1, $a3, $zero
    sw $s2, 0x70($sp)
    addu $s2, $a2, $zero
    addu $a0, $zero, $zero
    addiu $a1, $sp, 0x10
    sw $ra, 0x7C($sp)
    sw $s0, 0x68($sp)
.L801B0330:
    sll $v0, $a0, 16
    addiu $v1, $a0, 0x1
    addu $a0, $v1, $zero
    sra $v0, $v0, 15
    addu $v0, $v0, $a1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x3
    sh $zero, 0xC($v0)
    sh $zero, 0x6($v0)
    bne $v1, $zero, .L801B0330
     sh $zero, 0x0($v0)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s3, $zero
    addiu $s0, $sp, 0x24
    addu $a1, $s0, $zero
    jal RotTrans
     addiu $a2, $sp, 0x60
    beq $s1, $zero, .L801B0400
     nop
    addu $a0, $s0, $zero
    jal func_80039EC4
     addiu $a1, $sp, 0x50
    lw $v0, 0x50($sp)
    nop
    mult $s1, $v0
    mflo $v1
    lw $v0, 0x54($sp)
    nop
    mult $s1, $v0
    mflo $a0
    lw $v0, 0x58($sp)
    nop
    mult $s1, $v0
    lw $v0, 0x24($sp)
    sra $v1, $v1, 12
    addu $v1, $v1, $v0
    lw $v0, 0x28($sp)
    sra $a0, $a0, 12
    sw $v1, 0x24($sp)
    lw $v1, 0x2C($sp)
    addu $a0, $a0, $v0
    sw $a0, 0x28($sp)
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    sw $v0, 0x2C($sp)
.L801B0400:
    addu $a0, $s4, $zero
    addiu $s0, $sp, 0x30
    addu $a1, $s0, $zero
    sh $s2, 0x20($sp)
    sh $s2, 0x18($sp)
    jal RotMatrixYXZ
     sh $s2, 0x10($sp)
    addiu $a0, $sp, 0x10
    jal MulMatrix
     addu $a1, $s0, $zero
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lw $ra, 0x7C($sp)
    lw $s4, 0x78($sp)
    lw $s3, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop
