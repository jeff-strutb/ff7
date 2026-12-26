# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_cometeo 801B0020 DrawComet2Spark
# WHAT IT DOES: Draws one spark of the rock and moves it on.
# HOW: A single dot, red with a random part of green. It moves for six frames and ends after eight.
# Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
.section .text.DrawComet2Spark, "ax", @progbits
.globl DrawComet2Spark
DrawComet2Spark:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addu $a0, $s0, $zero
    sw $s1, 0x1C($sp)
    lui $s1, %hi(comet2_packet_pointer)
    lw $s1, %lo(comet2_packet_pointer)($s1)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    sll $v0, $v0, 5
    jal SetRotMatrix
     addu $s2, $v0, $v1
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s2, 0x4
    addiu $a1, $s1, 0x8
    addiu $a2, $sp, 0x10
    jal RotTransPers
     addiu $a3, $sp, 0x14
    addu $s0, $v0, $zero
    lw $v0, 0x14($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B00E0
     nop
    jal SetTile1
     addu $a0, $s1, $zero
    ori $v0, $zero, 0xFF
    jal func_80042DA8
     sb $v0, 0x4($s1)
    addu $a1, $s1, $zero
    sra $a0, $s0, 2
    sll $a0, $a0, 2
    sb $v0, 0x5($s1)
    sb $zero, 0x6($s1)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s1, 0xC
    lui $at, %hi(comet2_packet_pointer)
    sw $v0, %lo(comet2_packet_pointer)($at)
.L801B00E0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0160
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x6
    beq $v0, $zero, .L801B0138
     nop
    lhu $v0, 0x4($s2)
    lhu $v1, 0xC($s2)
    lhu $a0, 0xE($s2)
    lhu $a1, 0x10($s2)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s2)
    lhu $v0, 0x6($s2)
    lhu $v1, 0x8($s2)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x6($s2)
    sh $v1, 0x8($s2)
.L801B0138:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L801B0160
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0160:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_cometeo 801B0844 DrawComet2Stone
# WHAT IT DOES: Draws one stone with its shadow and moves it on.
# HOW: It falls, turning. Each time it touches the ground it jumps up again with a quarter of its speed, and the rest of its movement is halved.
#      From the second touch on it fades and ends after eight frames.
# Entry: nothing; the running task is the stone. Exit: the packet pointer moves on.
.section .text.DrawComet2Stone, "ax", @progbits
.globl DrawComet2Stone
DrawComet2Stone:
    addiu $sp, $sp, -0x60
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x1E($s1)
    nop
    bne $v0, $zero, .L801B088C
     nop
    lui $v0, %hi(comet2_stone_model_1)
    addiu $v0, $v0, %lo(comet2_stone_model_1)
    j .L801B0894
     nop
.L801B088C:
    lui $v0, %hi(comet2_stone_model_2)
    addiu $v0, $v0, %lo(comet2_stone_model_2)
.L801B0894:
    lui $at, %hi(comet2_stone_request)
    sw $v0, %lo(comet2_stone_request)($at)
    lh $v0, 0x0($s1)
    nop
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L801B08C8
     ori $v0, $zero, 0x80
    lui $at, %hi(D_801D4208)
    sw $v0, %lo(D_801D4208)($at)
    lui $at, %hi(D_801D420E)
    sh $zero, %lo(D_801D420E)($at)
    j .L801B08E8
     nop
.L801B08C8:
    ori $v0, $zero, 0x88
    lui $at, %hi(D_801D4208)
    sw $v0, %lo(D_801D4208)($at)
    lh $v0, 0x2($s1)
    nop
    sll $v0, $v0, 9
    lui $at, %hi(D_801D420E)
    sh $v0, %lo(D_801D420E)($at)
.L801B08E8:
    lbu $v0, 0x14($s1)
    nop
    sll $v0, $v0, 4
    sh $v0, 0x40($sp)
    lbu $v0, 0x15($s1)
    addiu $a0, $sp, 0x40
    sll $v0, $v0, 4
    sh $v0, 0x42($sp)
    lbu $v0, 0x16($s1)
    addiu $a1, $sp, 0x10
    sll $v0, $v0, 4
    jal RotMatrixYXZ
     sh $v0, 0x44($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addiu $a0, $sp, 0x10
    sw $v0, 0x2C($sp)
    lh $v0, 0x1C($s1)
    addiu $a1, $sp, 0x30
    sw $v0, 0x38($sp)
    sw $v0, 0x34($sp)
    jal ScaleMatrix
     sw $v0, 0x30($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    jal CompMatrix
     addu $a2, $a1, $zero
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(comet2_stone_request)
    addiu $a0, $a0, %lo(comet2_stone_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(comet2_packet_pointer)
    lw $a3, %lo(comet2_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s0, $zero
    lui $v1, %hi(D_801D4228)
    addiu $v1, $v1, %lo(D_801D4228)
    lh $a2, 0x4($s1)
    addiu $a1, $v1, -0x14
    lui $at, %hi(D_801D422C)
    sw $zero, %lo(D_801D422C)($at)
    lui $at, %hi(comet2_packet_pointer)
    sw $v0, %lo(comet2_packet_pointer)($at)
    sw $a2, 0x0($v1)
    lh $v1, 0x8($s1)
    nop
    lui $at, %hi(D_801D4230)
    sw $v1, %lo(D_801D4230)($at)
    jal CompMatrix
     addiu $a2, $sp, 0x10
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(comet2_stone_shadow_request)
    addiu $a0, $a0, %lo(comet2_stone_shadow_request)
    ori $a2, $zero, 0x1
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(comet2_packet_pointer)
    lw $a3, %lo(comet2_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4078
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(comet2_packet_pointer)
    sw $v0, %lo(comet2_packet_pointer)($at)
    bne $v1, $zero, .L801B0B70
     nop
    lh $v0, 0x0($s1)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L801B0A84
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L801B0A84
     nop
    addiu $v0, $zero, -0x1
    j .L801B0B70
     sh $v0, 0x0($s1)
.L801B0A84:
    lhu $v0, 0x4($s1)
    lhu $v1, 0xC($s1)
    lhu $a0, 0xE($s1)
    lhu $a1, 0x10($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s1)
    lhu $v1, 0x8($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s1)
    lhu $v0, 0xE($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s1)
    lh $v1, 0x6($s1)
    addiu $v0, $v0, 0x32
    sh $v0, 0xE($s1)
    blez $v1, .L801B0B40
     addu $v0, $v1, $zero
    lh $v1, 0xE($s1)
    subu $v0, $zero, $v0
    sh $v0, 0x6($s1)
    subu $v0, $zero, $v1
    bgez $v0, .L801B0AE8
     nop
    addiu $v0, $v0, 0x3
.L801B0AE8:
    lhu $a0, 0x0($s1)
    sra $v0, $v0, 2
    sh $v0, 0xE($s1)
    lhu $v0, 0xC($s1)
    lhu $v1, 0x10($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    sll $v1, $v1, 16
    sh $v0, 0xC($s1)
    lbu $v0, 0x18($s1)
    sra $v1, $v1, 17
    sh $v1, 0x10($s1)
    lbu $v1, 0x1A($s1)
    addiu $a0, $a0, 0x1
    sh $a0, 0x0($s1)
    srl $v0, $v0, 1
    sb $v0, 0x18($s1)
    lbu $v0, 0x19($s1)
    srl $v1, $v1, 1
    sb $v1, 0x1A($s1)
    srl $v0, $v0, 1
    sb $v0, 0x19($s1)
.L801B0B40:
    lbu $v0, 0x14($s1)
    lbu $v1, 0x18($s1)
    lbu $a0, 0x19($s1)
    lbu $a1, 0x1A($s1)
    addu $v0, $v0, $v1
    sb $v0, 0x14($s1)
    lbu $v0, 0x15($s1)
    lbu $v1, 0x16($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sb $v0, 0x15($s1)
    sb $v1, 0x16($s1)
.L801B0B70:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop
