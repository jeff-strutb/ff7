# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_satan 801B4F68 UpdateSatanSlamFlashes
# WHAT IT DOES: Shows two flashes at the raised part of the ground, one to each side.
# HOW: Their places go through the ground's matrix and the camera's, and then a little towards the camera, the more the bigger they
#      are. The model always faces the camera. It grows for four frames and then halves its size in each. A place is copied with its
#      fourth word, which lands in the size behind the matrix; that is not needed any more.
# Entry: nothing; the running task holds the size and how fast it grows. Exit: the packet pointer moves on.
.section .text.UpdateSatanSlamFlashes, "ax", @progbits
.globl UpdateSatanSlamFlashes
UpdateSatanSlamFlashes:
    addiu $sp, $sp, -0x90
    addiu $a0, $sp, 0x10
    sw $s3, 0x84($sp)
    addiu $s3, $sp, 0x18
    addu $a1, $s3, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x8C($sp)
    sw $s4, 0x88($sp)
    sw $s2, 0x80($sp)
    sw $s1, 0x7C($sp)
    sw $s0, 0x78($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s4, $v1, $v0
    addu $a0, $s3, $zero
    addiu $v0, $zero, -0x366
    addiu $a1, $zero, -0x55A
    addiu $v1, $zero, -0x3CA
    sw $v0, 0x48($sp)
    ori $v0, $zero, 0x366
    sw $a1, 0x4C($sp)
    sw $v1, 0x50($sp)
    sw $v0, 0x58($sp)
    sw $a1, 0x5C($sp)
    sw $v1, 0x60($sp)
    lh $v0, 0xC($s4)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    lui $s0, %hi(satan_ground_space)
    addiu $s0, $s0, %lo(satan_ground_space)
    addu $a0, $s0, $zero
    addiu $s1, $sp, 0x48
    addu $a1, $s1, $zero
    jal ApplyMatrixLV
     addu $a2, $s1, $zero
    addu $a0, $s0, $zero
    addiu $s2, $sp, 0x58
    addu $a1, $s2, $zero
    jal ApplyMatrixLV
     addu $a2, $s2, $zero
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    addu $a2, $s1, $zero
    lw $v0, 0x48($sp)
    lui $t0, %hi(D_801E0838)
    lw $t0, %lo(D_801E0838)($t0)
    lw $v1, 0x4C($sp)
    lui $t1, %hi(D_801E083C)
    lw $t1, %lo(D_801E083C)($t1)
    lui $a3, %hi(D_801E0840)
    lw $a3, %lo(D_801E0840)($a3)
    addu $v0, $v0, $t0
    sw $v0, 0x48($sp)
    lw $v0, 0x50($sp)
    addu $v1, $v1, $t1
    sw $v1, 0x4C($sp)
    lw $v1, 0x58($sp)
    addu $v0, $v0, $a3
    sw $v0, 0x50($sp)
    lw $v0, 0x5C($sp)
    addu $v1, $v1, $t0
    sw $v1, 0x58($sp)
    lw $v1, 0x60($sp)
    addu $v0, $v0, $t1
    addu $v1, $v1, $a3
    sw $v0, 0x5C($sp)
    jal ApplyMatrixLV
     sw $v1, 0x60($sp)
    addu $a0, $s0, $zero
    addu $a1, $s2, $zero
    jal ApplyMatrixLV
     addu $a2, $s2, $zero
    addu $a0, $s1, $zero
    addiu $s1, $sp, 0x68
    lw $v0, 0x48($sp)
    lui $a2, %hi(D_800FAA4C)
    lw $a2, %lo(D_800FAA4C)($a2)
    lw $v1, 0x4C($sp)
    lui $a3, %hi(D_800FAA50)
    lw $a3, %lo(D_800FAA50)($a3)
    lui $a1, %hi(D_800FAA54)
    lw $a1, %lo(D_800FAA54)($a1)
    addu $v0, $v0, $a2
    sw $v0, 0x48($sp)
    lw $v0, 0x50($sp)
    addu $v1, $v1, $a3
    sw $v1, 0x4C($sp)
    lw $v1, 0x58($sp)
    addu $v0, $v0, $a1
    sw $v0, 0x50($sp)
    lw $v0, 0x5C($sp)
    addu $v1, $v1, $a2
    sw $v1, 0x58($sp)
    lw $v1, 0x60($sp)
    addu $v0, $v0, $a3
    addu $v1, $v1, $a1
    sw $v0, 0x5C($sp)
    sw $v1, 0x60($sp)
    lhu $s0, 0xC($s4)
    addu $a1, $s1, $zero
    sll $s0, $s0, 16
    sra $s0, $s0, 19
    jal func_80039EC4
     subu $s0, $zero, $s0
    lw $v0, 0x68($sp)
    nop
    mult $s0, $v0
    mflo $v1
    lw $v0, 0x6C($sp)
    nop
    mult $s0, $v0
    mflo $a2
    lw $v0, 0x70($sp)
    nop
    mult $s0, $v0
    addu $a0, $s2, $zero
    addu $a1, $s1, $zero
    lw $v0, 0x48($sp)
    sra $v1, $v1, 12
    addu $v1, $v1, $v0
    lw $v0, 0x4C($sp)
    sra $a2, $a2, 12
    sw $v1, 0x48($sp)
    lw $v1, 0x50($sp)
    addu $a2, $a2, $v0
    sw $a2, 0x4C($sp)
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    jal func_80039EC4
     sw $v0, 0x50($sp)
    lw $v0, 0x68($sp)
    nop
    mult $s0, $v0
    mflo $v1
    lw $v0, 0x6C($sp)
    nop
    mult $s0, $v0
    mflo $a1
    lw $v0, 0x70($sp)
    nop
    mult $s0, $v0
    addu $a0, $s3, $zero
    lw $v0, 0x58($sp)
    sra $v1, $v1, 12
    addu $v1, $v1, $v0
    lw $v0, 0x5C($sp)
    sra $a1, $a1, 12
    sw $v1, 0x58($sp)
    lw $v1, 0x60($sp)
    addu $a1, $a1, $v0
    sw $a1, 0x5C($sp)
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    jal SetRotMatrix
     sw $v0, 0x60($sp)
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    lui $v0, %hi(satan_flash_model)
    addiu $v0, $v0, %lo(satan_flash_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x88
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
    jal SetFarColor
     addu $a2, $zero, $zero
    lw $v0, 0x48($sp)
    lw $v1, 0x4C($sp)
    lw $a0, 0x50($sp)
    lw $a1, 0x54($sp)
    sw $v0, 0x2C($sp)
    sw $v1, 0x30($sp)
    sw $a0, 0x34($sp)
    sw $a1, 0x38($sp)
    jal SetTransMatrix
     addu $a0, $s3, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(satan_packet_pointer)
    lw $a3, %lo(satan_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lw $v1, 0x58($sp)
    lw $a0, 0x5C($sp)
    lw $a1, 0x60($sp)
    lw $a2, 0x64($sp)
    sw $v1, 0x2C($sp)
    sw $a0, 0x30($sp)
    sw $a1, 0x34($sp)
    sw $a2, 0x38($sp)
    lui $at, %hi(satan_packet_pointer)
    sw $v0, %lo(satan_packet_pointer)($at)
    jal SetTransMatrix
     addu $a0, $s3, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(satan_packet_pointer)
    lw $a3, %lo(satan_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s4)
    lui $at, %hi(satan_packet_pointer)
    sw $v0, %lo(satan_packet_pointer)($at)
    slti $v1, $v1, 0xC
    bne $v1, $zero, .L801B5308
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B5308:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B5364
     nop
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x4
    beq $v0, $zero, .L801B5340
     nop
    lhu $v0, 0xC($s4)
    lhu $v1, 0xE($s4)
    j .L801B5350
     addu $v0, $v0, $v1
.L801B5340:
    lhu $v0, 0xC($s4)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 17
.L801B5350:
    sh $v0, 0xC($s4)
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B5364:
    lw $ra, 0x8C($sp)
    lw $s4, 0x88($sp)
    lw $s3, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop
