# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine submar 800A1BE8 UpdateSubCamera
# WHAT IT DOES: Works out the camera's matrix from the player's place and view.
# HOW: The angles are those of the view, of the submarine's lean and of the camera, taken backwards. The place is
#      turned by the matrix and becomes its shift, and the camera stands back by its offset.
# Entry: the player. Exit: sub_camera_matrix, which the geometry processor holds too.
.section .text.UpdateSubCamera, "ax", @progbits
.globl UpdateSubCamera
UpdateSubCamera:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(D_800AE914)
    lhu $v0, %lo(D_800AE914)($v0)
    lui $v1, %hi(D_800AE90C)
    lhu $v1, %lo(D_800AE90C)($v1)
    lui $a0, %hi(D_800AE968)
    lw $a0, %lo(D_800AE968)($a0)
    lui $a1, %hi(D_1F800000)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    subu $v0, $zero, $v0
    subu $v1, $v0, $v1
    bne $a0, $zero, .L800A1C34
     sh $v1, %lo(D_1F800000)($a1)
    lui $v0, %hi(D_800AE91C)
    lhu $v0, %lo(D_800AE91C)($v0)
    nop
    subu $v0, $v1, $v0
    sh $v0, %lo(D_1F800000)($a1)
.L800A1C34:
    lui $s0, %hi(sub_camera_matrix)
    addiu $s0, $s0, %lo(sub_camera_matrix)
    addu $a1, $s0, $zero
    lui $v0, %hi(D_800AE91E)
    lhu $v0, %lo(D_800AE91E)($v0)
    lui $v1, %hi(D_800AE916)
    lhu $v1, %lo(D_800AE916)($v1)
    lui $a0, %hi(D_800AE90E)
    lhu $a0, %lo(D_800AE90E)($a0)
    subu $v0, $zero, $v0
    subu $v0, $v0, $v1
    lui $v1, %hi(D_800AE920)
    lhu $v1, %lo(D_800AE920)($v1)
    subu $v0, $v0, $a0
    lui $at, %hi(D_1F800002)
    sh $v0, %lo(D_1F800002)($at)
    lui $v0, %hi(D_800AE918)
    lhu $v0, %lo(D_800AE918)($v0)
    lui $a0, %hi(D_800AE910)
    lhu $a0, %lo(D_800AE910)($a0)
    subu $v1, $zero, $v1
    subu $v1, $v1, $v0
    subu $v1, $v1, $a0
    lui $at, %hi(D_1F800004)
    sh $v1, %lo(D_1F800004)($at)
    jal SubCameraTurnMatrix
     lui $a0, 0x1F80
    lui $a0, 0x1F80
    ori $a0, $a0, 0x8
    lui $a2, 0x1F80
    ori $a2, $a2, 0xC
    lui $a1, 0x1F80
    lui $v0, %hi(player_sub)
    lw $v0, %lo(player_sub)($v0)
    ori $a1, $a1, 0x10
    sra $v0, $v0, 12
    sw $v0, 0x0($a0)
    lui $v0, %hi(D_800AE8D4)
    lw $v0, %lo(D_800AE8D4)($v0)
    lui $v1, %hi(D_800AE8D8)
    lw $v1, %lo(D_800AE8D8)($v1)
    sra $v0, $v0, 12
    sra $v1, $v1, 12
    sw $v0, 0x0($a2)
    sw $v1, 0x0($a1)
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
    lui $a3, 0x1F80
    ori $a3, $a3, 0x8
    lwc2 $9, 0x0($a3)
    lwc2 $10, 0x4($a3)
    lwc2 $11, 0x8($a3)
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    swc2 $25, 0x0($a3)
    swc2 $26, 0x4($a3)
    swc2 $27, 0x8($a3)
    lw $v0, 0x0($a0)
    lui $v1, %hi(D_800AE944)
    lw $v1, %lo(D_800AE944)($v1)
    subu $v0, $zero, $v0
    lui $at, %hi(D_800F5F60)
    sw $v0, %lo(D_800F5F60)($at)
    lw $v0, 0x0($a2)
    lw $a0, 0x0($a1)
    subu $v0, $zero, $v0
    subu $v1, $v1, $a0
    lui $at, %hi(D_800F5F64)
    sw $v0, %lo(D_800F5F64)($at)
    lui $at, %hi(D_800F5F68)
    sw $v1, %lo(D_800F5F68)($at)
    lw $t4, 0x14($s0)
    lw $t5, 0x18($s0)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($s0)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine submar 800A1DA0 SubCameraTurnMatrix
# WHAT IT DOES: Makes the matrix of three turns, one after the other.
# HOW: The turn about y goes column by column through the turn about x, and the result through the turn about z. The
#      columns stay in registers until the last step.
# Entry: the three angles, 4096 to a full turn; the matrix to fill. Exit: the matrix.
.section .text.SubCameraTurnMatrix, "ax", @progbits
.globl SubCameraTurnMatrix
SubCameraTurnMatrix:
    addiu $sp, $sp, -0x8
    lh $v0, 0x0($a0)
    lui $a3, %hi(sin_cos_rows)
    addiu $a3, $a3, %lo(sin_cos_rows)
    addiu $v0, $v0, 0x1000
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    lui $at, %hi(sin_cos_rows)
    addiu $at, $at, %lo(sin_cos_rows)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    ori $t0, $zero, 0x1000
    srl $a2, $v0, 16
    andi $v1, $v0, 0xFFFF
    .word 0x48C80000         # ctc2 $t0, $0
    .word 0x48C00800         # ctc2 $zero, $1
    subu $v0, $zero, $v1
    sll $v0, $v0, 16
    or $v0, $v0, $a2
    .word 0x48C21000         # ctc2 $v0, $2
    sll $v0, $v1, 16
    .word 0x48C21800         # ctc2 $v0, $3
    .word 0x48C62000         # ctc2 $a2, $4
    lh $v0, 0x2($a0)
    nop
    addiu $v0, $v0, 0x1000
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    lw $a2, 0x0($v0)
    nop
    srl $v1, $a2, 16
    andi $v0, $a2, 0xFFFF
    subu $a2, $zero, $v0
    mtc2 $v1, $0
    mtc2 $a2, $1
    nop
    nop
    .word 0x4A486012         # cop2 0x0486012
    lui $t0, 0x1000
    mtc2 $t0, $2
    mtc2 $zero, $3
    mtc2 $v0, $4
    mtc2 $v1, $5
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    nop
    nop
    .word 0x4A48E012         # cop2 0x048E012
    andi $t4, $t4, 0xFFFF
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    andi $t6, $t6, 0xFFFF
    mtc2 $t4, $0
    mtc2 $t6, $1
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    nop
    nop
    .word 0x4A496012         # cop2 0x0496012
    andi $t4, $t4, 0xFFFF
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    andi $t6, $t6, 0xFFFF
    mtc2 $t4, $2
    mtc2 $t6, $3
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    andi $t4, $t4, 0xFFFF
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    andi $t6, $t6, 0xFFFF
    mtc2 $t4, $4
    mtc2 $t6, $5
    lh $v0, 0x4($a0)
    nop
    addiu $v0, $v0, 0x1000
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    lw $v0, 0x0($v0)
    nop
    srl $a0, $v0, 16
    andi $v1, $v0, 0xFFFF
    subu $v0, $zero, $v1
    sll $v0, $v0, 16
    or $v0, $v0, $a0
    .word 0x48C20000         # ctc2 $v0, $0
    sll $v0, $v1, 16
    .word 0x48C20800         # ctc2 $v0, $1
    .word 0x48C41000         # ctc2 $a0, $2
    .word 0x48C01800         # ctc2 $zero, $3
    ori $t0, $zero, 0x1000
    .word 0x48C82000         # ctc2 $t0, $4
    nop
    nop
    .word 0x4A486012         # cop2 0x0486012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    nop
    nop
    .word 0x4A48E012         # cop2 0x048E012
    sh $t4, 0x0($a1)
    sh $t5, 0x6($a1)
    sh $t6, 0xC($a1)
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    nop
    nop
    .word 0x4A496012         # cop2 0x0496012
    sh $t4, 0x2($a1)
    sh $t5, 0x8($a1)
    sh $t6, 0xE($a1)
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x4($a1)
    sh $t5, 0xA($a1)
    sh $t6, 0x10($a1)
    addiu $sp, $sp, 0x8
    jr $ra
     nop
