# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_phoenix 801B1B74 RunPhoenixFireRing
# WHAT IT DOES: Draws the ring of fire for 65 frames.
# HOW: Two models lie in one place and turn against each other. They grow to their full size in 20 frames, then to half as much again while they
#      go to black. All that is worked out lies in the fast RAM.
# Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
.section .text.RunPhoenixFireRing, "ax", @progbits
.globl RunPhoenixFireRing
RunPhoenixFireRing:
    addiu $sp, $sp, -0x30
    sw $s4, 0x20($sp)
    lui $s4, 0x1F80
    ori $s4, $s4, 0x20
    sw $s5, 0x24($sp)
    lui $s5, 0x1F80
    ori $s5, $s5, 0x28
    sw $s6, 0x28($sp)
    lui $s6, 0x1F80
    ori $s6, $s6, 0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $a0, 0x2($s2)
    nop
    slti $v0, $a0, 0x14
    beq $v0, $zero, .L801B1C1C
     lui $s3, %hi(D_1F80001C)
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $a0, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    lui $at, %hi(D_801EC6F6)
    sh $zero, %lo(D_801EC6F6)($at)
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    lui $at, %hi(D_1F800030)
    sw $v0, %lo(D_1F800030)($at)
    lui $at, %hi(D_1F80002C)
    sw $v0, %lo(D_1F80002C)($at)
    j .L801B1CC8
     sw $v0, 0x0($s5)
.L801B1C1C:
    addiu $a0, $a0, -0x14
    bgez $a0, .L801B1C50
     slti $v0, $a0, 0x2D
    ori $v0, $zero, 0x1000
    lui $at, %hi(D_1F800030)
    sw $v0, %lo(D_1F800030)($at)
    lui $at, %hi(D_1F80002C)
    sw $v0, %lo(D_1F80002C)($at)
    sw $v0, 0x0($s5)
    lui $at, %hi(D_801EC6F6)
    sh $zero, %lo(D_801EC6F6)($at)
    j .L801B1CCC
     addu $a0, $s4, $zero
.L801B1C50:
    beq $v0, $zero, .L801B1CBC
     lui $a1, 0xB60B
    ori $a1, $a1, 0x60B7
    sll $v1, $a0, 11
    mult $v1, $a1
    mfhi $v0
    sll $a0, $a0, 12
    mult $a0, $a1
    addu $v0, $v0, $v1
    sra $v0, $v0, 5
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1000
    lui $at, %hi(D_1F800030)
    sw $v0, %lo(D_1F800030)($at)
    lui $at, %hi(D_1F80002C)
    sw $v0, %lo(D_1F80002C)($at)
    sw $v0, 0x0($s5)
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 5
    sra $a0, $a0, 31
    subu $v0, $v0, $a0
    lui $at, %hi(D_801EC6F6)
    sh $v0, %lo(D_801EC6F6)($at)
    j .L801B1CCC
     addu $a0, $s4, $zero
.L801B1CBC:
    addiu $v0, $zero, -0x1
    j .L801B1E14
     sh $v0, 0x0($s2)
.L801B1CC8:
    addu $a0, $s4, $zero
.L801B1CCC:
    sh $zero, 0x0($s4)
    lh $v0, 0x2($s2)
    addu $a1, $s3, $zero
    sh $zero, 0x4($s4)
    sll $v0, $v0, 7
    jal RotMatrixYXZ
     sh $v0, 0x2($s4)
    addu $a0, $s3, $zero
    jal ScaleMatrix
     addu $a1, $s5, $zero
    lui $s1, %hi(phoenix_view_matrix)
    addiu $s1, $s1, %lo(phoenix_view_matrix)
    lh $v0, 0x4($s2)
    addu $a0, $s1, $zero
    sw $v0, %lo(D_1F800014)($s3)
    lh $v0, 0x6($s2)
    addu $a1, $s3, $zero
    sw $v0, %lo(D_1F800018)($s3)
    lh $v0, 0x8($s2)
    addu $a2, $s6, $zero
    jal CompMatrix
     sw $v0, %lo(D_1F80001C)($s3)
    jal SetRotMatrix
     addu $a0, $s6, $zero
    jal SetTransMatrix
     addu $a0, $s6, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $s0, %hi(phoenix_fire_ring_request)
    addiu $s0, $s0, %lo(phoenix_fire_ring_request)
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(phoenix_fire_ring_model)
    addiu $v0, $v0, %lo(phoenix_fire_ring_model)
    sw $v0, 0x0($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s4, $zero
    lh $v1, 0x2($s2)
    addu $a1, $s3, $zero
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    sll $v1, $v1, 7
    subu $v1, $zero, $v1
    jal RotMatrixYXZ
     sh $v1, 0x2($a0)
    addu $a0, $s3, $zero
    jal ScaleMatrix
     addu $a1, $s5, $zero
    addu $a0, $s1, $zero
    addu $a1, $s3, $zero
    jal MulMatrix0
     addu $a2, $s6, $zero
    jal SetRotMatrix
     addu $a0, $s6, $zero
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(phoenix_fire_ring_inner_model)
    addiu $v0, $v0, %lo(phoenix_fire_ring_inner_model)
    sw $v0, 0x0($a0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B1E14
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B1E14:
    lw $ra, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
