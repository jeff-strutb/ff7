# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_matra 801B0EE0 DrawMatraMagicTrailPiece
# WHAT IT DOES: Draws the four sides of the tube between the last section and this one.
# HOW: The colour of the section lies between the trail's own and a grey, by how far along the trail it is. The tip takes the colours the other way
#      round. Every side is a half clear shaded quad at the depth between the two sections.
# Entry: the working memory, the section's number, how many there are, 1 for the tip. Exit: the section's colour; the packet pointer moves on.
.section .text.DrawMatraMagicTrailPiece, "ax", @progbits
.globl DrawMatraMagicTrailPiece
DrawMatraMagicTrailPiece:
    addiu $sp, $sp, -0x8
    sw $s0, 0x0($sp)
    beq $a3, $zero, .L801B0F00
     addu $t0, $a0, $zero
    lw $t3, 0x6C($t0)
    lw $t2, 0x68($t0)
    j .L801B0F8C
     addu $a1, $zero, $zero
.L801B0F00:
    ori $t8, $zero, 0x60
    ori $t9, $zero, 0x60
    ori $s0, $zero, 0x60
    sll $t4, $t8, 4
    sll $t5, $t9, 4
    sll $t6, $s0, 4
    .word 0x48CCA800         # ctc2 $t4, $21
    .word 0x48CDB000         # ctc2 $t5, $22
    .word 0x48CEB800         # ctc2 $t6, $23
    ori $v0, $zero, 0x1000
    div $zero, $v0, $a2
    bne $a2, $zero, .L801B0F38
     nop
    break 7
.L801B0F38:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L801B0F50
     lui $at, 0x8000
    bne $v0, $at, .L801B0F50
     nop
    break 6
.L801B0F50:
    mflo $v0
    nop
    mult $v0, $a1
    addiu $v0, $t0, 0x64
    mflo $a1
    lwc2 $6, 0x0($v0)
    mtc2 $a1, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $t0, 0x68
    swc2 $22, 0x0($v0)
    lw $t3, 0x68($t0)
    lw $t2, 0x6C($t0)
    addu $a1, $zero, $zero
.L801B0F8C:
    ori $t7, $zero, 0x8
    ori $t6, $zero, 0x3A
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t4, 0xFF00
    lw $v0, 0x60($t0)
    lw $v1, 0x8($t0)
    lui $a3, %hi(matra_magic_packet_pointer)
    lw $a3, %lo(matra_magic_packet_pointer)($a3)
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sll $t5, $v0, 2
    addiu $a2, $a3, 0x7
.L801B0FC0:
    sll $a0, $a1, 2
    addu $a0, $a0, $t0
    addiu $a1, $a1, 0x1
    andi $v1, $a1, 0x3
    sll $v1, $v1, 2
    lw $v0, 0x40($a0)
    addu $v1, $v1, $t0
    sw $v0, 0x1($a2)
    lw $v0, 0x40($v1)
    nop
    sw $v0, 0x9($a2)
    lw $v0, 0x50($a0)
    nop
    sw $v0, 0x11($a2)
    lw $v0, 0x50($v1)
    sw $t3, -0x3($a2)
    sw $t3, 0x5($a2)
    sw $t2, 0xD($a2)
    sw $t2, 0x15($a2)
    sb $t7, -0x4($a2)
    sb $t6, 0x0($a2)
    sw $v0, 0x19($a2)
    addiu $a2, $a2, 0x24
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lw $v1, 0x0($a3)
    addu $a0, $t5, $a0
    lw $v0, 0x70($a0)
    and $v1, $v1, $t4
    and $v0, $v0, $t1
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    and $v1, $a3, $t1
    lw $v0, 0x70($a0)
    nop
    and $v0, $v0, $t4
    or $v0, $v0, $v1
    sw $v0, 0x70($a0)
    slti $v0, $a1, 0x4
    bne $v0, $zero, .L801B0FC0
     addiu $a3, $a3, 0x24
    lui $at, %hi(matra_magic_packet_pointer)
    sw $a3, %lo(matra_magic_packet_pointer)($at)
    lw $s0, 0x0($sp)
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine m_matra 801B107C PlaceMatraMagicTrailSection
# WHAT IT DOES: Finds where the corners of a section lie on the screen.
# HOW: The section stands across the way from start to end. For the tip the last section's turn stays and the place goes on by a quarter of the
#      piece's length. The four corners go through the geometry processor.
# Entry: the working memory with start and end, half the section's size, 1 for the tip. Exit: the corners on the screen, the depth, turn and way.
.section .text.PlaceMatraMagicTrailSection, "ax", @progbits
.globl PlaceMatraMagicTrailSection
PlaceMatraMagicTrailSection:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    sw $ra, 0x1C($sp)
    beq $a2, $zero, .L801B110C
     sw $s0, 0x10($sp)
    lw $a0, 0xDC($s1)
    jal SquareRoot0
     nop
    lw $v1, 0xC0($s1)
    sra $a1, $v0, 2
    mult $a1, $v1
    mflo $v1
    lw $v0, 0xC4($s1)
    nop
    mult $a1, $v0
    mflo $a0
    lw $v0, 0xC8($s1)
    nop
    mult $a1, $v0
    lw $v0, 0x94($s1)
    sra $v1, $v1, 12
    addu $v1, $v1, $v0
    lw $v0, 0x98($s1)
    sra $a0, $a0, 12
    sw $v1, 0x94($s1)
    lw $v1, 0x9C($s1)
    addu $a0, $a0, $v0
    sw $a0, 0x98($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    j .L801B1190
     sw $v0, 0x9C($s1)
.L801B110C:
    addiu $s0, $s1, 0xC0
    addu $a0, $s0, $zero
    addu $a1, $s0, $zero
    lh $v0, 0x38($s1)
    lh $v1, 0x30($s1)
    lh $a2, 0x32($s1)
    lh $a3, 0x34($s1)
    subu $v0, $v0, $v1
    sw $v0, 0xC0($s1)
    lh $v0, 0x3A($s1)
    lh $v1, 0x3C($s1)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    sw $v0, 0xC4($s1)
    jal func_80039EC4
     sw $v1, 0xC8($s1)
    lui $a0, %hi(matra_magic_missile_way)
    addiu $a0, $a0, %lo(matra_magic_missile_way)
    addu $a1, $s0, $zero
    addiu $s0, $s1, 0xE0
    addu $a2, $s0, $zero
    jal AngleBetweenVectors
     sw $v0, 0xDC($s1)
    addu $a0, $v0, $zero
    addiu $a1, $s1, 0x80
    jal BuildAxisAngleMatrix
     addu $a2, $s0, $zero
    lh $v0, 0x38($s1)
    lh $v1, 0x3A($s1)
    lh $a0, 0x3C($s1)
    sw $v0, 0x94($s1)
    sw $v1, 0x98($s1)
    sw $a0, 0x9C($s1)
.L801B1190:
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addiu $a1, $s1, 0x80
    addiu $s0, $s1, 0xA0
    addu $a2, $s0, $zero
    subu $v1, $zero, $s2
    addu $v0, $s2, $zero
    sh $zero, 0x10($s1)
    sh $v1, 0x12($s1)
    sh $zero, 0x14($s1)
    sh $v0, 0x18($s1)
    sh $zero, 0x1A($s1)
    sh $zero, 0x1C($s1)
    sh $zero, 0x20($s1)
    sh $v0, 0x22($s1)
    sh $zero, 0x24($s1)
    sh $v1, 0x28($s1)
    sh $zero, 0x2A($s1)
    jal CompMatrix
     sh $zero, 0x2C($s1)
    lw $t4, 0x0($s0)
    lw $t5, 0x4($s0)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($s0)
    lw $t5, 0xC($s0)
    lw $t6, 0x10($s0)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($s0)
    lw $t5, 0x18($s0)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($s0)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    addiu $a0, $s1, 0x10
    addiu $v1, $s1, 0x18
    addiu $v0, $s1, 0x20
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x0($v1)
    lwc2 $3, 0x4($v1)
    lwc2 $4, 0x0($v0)
    lwc2 $5, 0x4($v0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    addiu $a0, $s1, 0x40
    addiu $v1, $s1, 0x44
    addiu $v0, $s1, 0x48
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    addiu $v0, $s1, 0x28
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $s1, 0x4C
    swc2 $14, 0x0($v0)
    nop
    nop
    .word 0x4B68002E         # cop2 0x168002E
    addiu $v0, $s1, 0x8
    swc2 $7, 0x0($v0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_matra 801B12B8 DrawMatraMagicMissile
# WHAT IT DOES: Draws the missile itself at the end of its trail.
# HOW: It takes the turn of the last section and stands a quarter of the last piece's length in front of it. The model gets its size from a global.
# Entry: the working memory after the last section. Exit: the packet pointer moves on.
.section .text.DrawMatraMagicMissile, "ax", @progbits
.globl DrawMatraMagicMissile
DrawMatraMagicMissile:
    addiu $sp, $sp, -0x30
    sw $s0, 0x20($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x28($sp)
    sw $s1, 0x24($sp)
    lw $a0, 0xDC($s0)
    jal SquareRoot0
     addiu $s1, $s0, 0x80
    lw $v1, 0xC0($s0)
    sra $v0, $v0, 2
    mult $v0, $v1
    mflo $a2
    lw $v1, 0xC4($s0)
    nop
    mult $v0, $v1
    mflo $a3
    lw $v1, 0xC8($s0)
    addu $a0, $s1, $zero
    mult $v0, $v1
    addiu $a1, $sp, 0x10
    sra $a2, $a2, 12
    lw $v0, 0x94($s0)
    lui $v1, %hi(matra_magic_missile_scale)
    lh $v1, %lo(matra_magic_missile_scale)($v1)
    addu $a2, $a2, $v0
    lw $v0, 0x98($s0)
    sra $a3, $a3, 12
    sw $a2, 0x94($s0)
    lw $a2, 0x9C($s0)
    addu $a3, $a3, $v0
    sw $a3, 0x98($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $a2
    sw $v0, 0x9C($s0)
    sw $v1, 0x18($sp)
    sw $v1, 0x14($sp)
    jal ScaleMatrix
     sw $v1, 0x10($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s1, $zero
    addiu $s0, $s0, 0xA0
    jal CompMatrix
     addu $a2, $s0, $zero
    lw $t4, 0x0($s0)
    lw $t5, 0x4($s0)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($s0)
    lw $t5, 0xC($s0)
    lw $t6, 0x10($s0)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($s0)
    lw $t5, 0x18($s0)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($s0)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(matra_magic_packet_pointer)
    lw $a3, %lo(matra_magic_packet_pointer)($a3)
    lui $v0, %hi(matra_magic_missile_model)
    addiu $v0, $v0, %lo(matra_magic_missile_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $at, %hi(matra_magic_packet_pointer)
    sw $v0, %lo(matra_magic_packet_pointer)($at)
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
