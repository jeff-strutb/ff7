# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_mrain 801B08AC UpdateMeteorainSpark
# WHAT IT DOES: Draws one spark behind a meteor and moves it on.
# HOW: One point of the screen between red and yellow. It moves for three frames and ends after five.
# Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
.section .text.UpdateMeteorainSpark, "ax", @progbits
.globl UpdateMeteorainSpark
UpdateMeteorainSpark:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addu $a0, $s0, $zero
    sw $s1, 0x1C($sp)
    lui $s1, %hi(meteorain_packet_pointer)
    lw $s1, %lo(meteorain_packet_pointer)($s1)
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
    bne $v0, $zero, .L801B096C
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
    lui $at, %hi(meteorain_packet_pointer)
    sw $v0, %lo(meteorain_packet_pointer)($at)
.L801B096C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B09EC
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x3
    beq $v0, $zero, .L801B09C4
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
.L801B09C4:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x5
    bne $v0, $zero, .L801B09EC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B09EC:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_mrain 801B0A08 UpdateMeteorainRock
# WHAT IT DOES: Draws one meteor with its fire and its shadow, and moves it on.
# HOW: The fire points the way it flies, the rock in it turns about all three axes, and the shadow lies below on the ground, in an order list of its
#      own. Each frame leaves one spark behind it. It ends after 6 frames.
# Entry: nothing; the running task holds place, step and, in target, the size. Exit: the packet pointer moves on.
.section .text.UpdateMeteorainRock, "ax", @progbits
.globl UpdateMeteorainRock
UpdateMeteorainRock:
    addiu $sp, $sp, -0x40
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, 0x6666
    sw $ra, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $v0, 0x1C($s3)
    lui $s0, %hi(meteorain_rock_scale)
    addiu $s0, $s0, %lo(meteorain_rock_scale)
    lui $at, %hi(D_801D57C0)
    sw $v0, %lo(D_801D57C0)($at)
    lui $at, %hi(D_801D57BC)
    sw $v0, %lo(D_801D57BC)($at)
    sw $v0, 0x0($s0)
    lh $v1, 0x1C($s3)
    ori $a0, $a0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $a0
    lui $s4, 0x1F80
    lui $s1, %hi(meteorain_shadow_matrix)
    addiu $s1, $s1, %lo(meteorain_shadow_matrix)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 10
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D57D8)
    sh $v0, %lo(D_801D57D8)($at)
    lui $at, %hi(D_801D57D0)
    sh $v0, %lo(D_801D57D0)($at)
    sh $v0, 0x0($s1)
    lhu $v0, 0xC($s3)
    ori $s4, $s4, 0x60
    subu $v0, $zero, $v0
    sh $v0, 0x10($sp)
    lhu $v0, 0xE($s3)
    lui $a1, 0x1F80
    subu $v0, $zero, $v0
    sh $v0, 0x12($sp)
    lhu $v0, 0x10($s3)
    addiu $a0, $sp, 0x10
    subu $v0, $zero, $v0
    jal BuildDirectionMatrix
     sh $v0, 0x14($sp)
    lh $v0, 0x4($s3)
    lui $s2, 0x1F80
    lui $at, %hi(D_1F800014)
    sw $v0, %lo(D_1F800014)($at)
    lh $v0, 0x6($s3)
    lui $a0, 0x1F80
    lui $at, %hi(D_1F800018)
    sw $v0, %lo(D_1F800018)($at)
    lh $v0, 0x8($s3)
    nop
    lui $at, %hi(D_1F80001C)
    sw $v0, %lo(D_1F80001C)($at)
    jal ScaleMatrix
     addu $a1, $s0, $zero
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    lui $a1, 0x1F80
    lui $a2, 0x1F80
    jal CompMatrix
     ori $a2, $a2, 0x20
    lui $a0, 0x1F80
    jal SetRotMatrix
     ori $a0, $a0, 0x20
    lui $a0, 0x1F80
    jal SetTransMatrix
     ori $a0, $a0, 0x20
    lui $a0, %hi(meteorain_fire_request)
    addiu $a0, $a0, %lo(meteorain_fire_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(meteorain_packet_pointer)
    lw $a3, %lo(meteorain_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $a0, %hi(meteorain_rock_turn)
    addiu $a0, $a0, %lo(meteorain_rock_turn)
    lui $a1, 0x1F80
    lui $at, %hi(meteorain_packet_pointer)
    sw $v0, %lo(meteorain_packet_pointer)($at)
    jal RotMatrixYXZ
     ori $a1, $a1, 0x40
    lui $a0, 0x1F80
    ori $a0, $a0, 0x20
    lui $a1, 0x1F80
    ori $a1, $a1, 0x40
    lui $a2, 0x1F80
    jal CompMatrix
     ori $a2, $a2, 0x40
    lui $a0, 0x1F80
    jal SetRotMatrix
     ori $a0, $a0, 0x40
    lui $a0, %hi(meteorain_rock_request)
    addiu $a0, $a0, %lo(meteorain_rock_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(meteorain_packet_pointer)
    lw $a3, %lo(meteorain_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lh $v1, 0x4($s3)
    lui $a2, 0x1F80
    lui $at, %hi(D_801D57DC)
    sw $v1, %lo(D_801D57DC)($at)
    lh $v1, 0x8($s3)
    lui $at, %hi(meteorain_packet_pointer)
    sw $v0, %lo(meteorain_packet_pointer)($at)
    lui $at, %hi(D_801D57E4)
    sw $v1, %lo(D_801D57E4)($at)
    jal CompMatrix
     ori $a2, $a2, 0x20
    lui $a0, 0x1F80
    jal SetRotMatrix
     ori $a0, $a0, 0x20
    lui $a0, 0x1F80
    jal SetTransMatrix
     ori $a0, $a0, 0x20
    lui $a0, %hi(meteorain_shadow_request)
    addiu $a0, $a0, %lo(meteorain_shadow_request)
    ori $a2, $zero, 0x1
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(meteorain_packet_pointer)
    lw $a3, %lo(meteorain_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4078
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(meteorain_packet_pointer)
    sw $v0, %lo(meteorain_packet_pointer)($at)
    bne $v1, $zero, .L801B0E80
     ori $s2, $s2, 0x68
    jal SetRotMatrix
     lui $a0, 0x1F80
    jal SetTransMatrix
     lui $a0, 0x1F80
    addu $s1, $zero, $zero
    lui $s5, 0x5555
    ori $s5, $s5, 0x5556
.L801B0C74:
    jal func_80042DA8
     nop
    addu $s0, $v0, $zero
    bgez $v0, .L801B0C8C
     sll $v1, $s1, 12
    addiu $s0, $v0, 0xFFF
.L801B0C8C:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    addu $s0, $v1, $s0
    jal rsin
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    srl $v1, $v1, 9
    jal rcos
     sh $v1, 0x0($s4)
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    sra $v1, $v1, 12
    jal func_80042DA8
     sh $v1, 0x2($s4)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    addu $a0, $s4, $zero
    addu $a1, $s2, $zero
    addiu $a2, $sp, 0x18
    sra $v1, $v0, 31
    mfhi $a3
    sra $a3, $a3, 6
    subu $a3, $a3, $v1
    sll $v1, $a3, 5
    subu $v1, $v1, $a3
    sll $v1, $v1, 2
    addu $v1, $v1, $a3
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    jal RotTrans
     sh $v0, 0x4($s4)
    lui $a0, %hi(UpdateMeteorainSpark)
    addiu $a0, $a0, %lo(UpdateMeteorainSpark)
    jal StartEffectTask
     addiu $s1, $s1, 0x1
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    lhu $v1, 0x0($s2)
    addu $s0, $s0, $v0
    sh $v1, 0x4($s0)
    lhu $v0, 0x4($s2)
    addu $a0, $s4, $zero
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s2)
    addu $a1, $s2, $zero
    sh $v0, 0x8($s0)
    jal ApplyRotMatrix
     sh $zero, 0x4($s4)
    lw $v1, 0x0($s2)
    nop
    subu $v1, $zero, $v1
    mult $v1, $s5
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    lw $v1, 0x4($s2)
    nop
    subu $v1, $zero, $v1
    mult $v1, $s5
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0xE($s0)
    lw $v1, 0x8($s2)
    nop
    subu $v1, $zero, $v1
    mult $v1, $s5
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    blez $s1, .L801B0C74
     sh $v0, 0x10($s0)
    lui $a0, %hi(D_801D57A8)
    addiu $a0, $a0, %lo(D_801D57A8)
    lui $a1, %hi(meteorain_rock_turn)
    addiu $a1, $a1, %lo(meteorain_rock_turn)
    lhu $v0, 0x0($a0)
    lhu $v1, 0x0($a1)
    xori $v0, $v0, 0x80
    addiu $v1, $v1, 0x80
    sh $v0, 0x0($a0)
    sh $v1, 0x0($a1)
    lui $v0, %hi(D_801D57B2)
    lhu $v0, %lo(D_801D57B2)($v0)
    lui $v1, %hi(D_801D57B4)
    lhu $v1, %lo(D_801D57B4)($v1)
    addiu $v0, $v0, 0x100
    addiu $v1, $v1, 0x180
    lui $at, %hi(D_801D57B2)
    sh $v0, %lo(D_801D57B2)($at)
    lui $at, %hi(D_801D57B4)
    sh $v1, %lo(D_801D57B4)($at)
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L801B0E50
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0E50:
    lhu $v0, 0x4($s3)
    lhu $v1, 0xC($s3)
    lhu $a0, 0xE($s3)
    lhu $a1, 0x10($s3)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s3)
    lhu $v0, 0x6($s3)
    lhu $v1, 0x8($s3)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x6($s3)
    sh $v1, 0x8($s3)
.L801B0E80:
    lw $ra, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_mrain 801B0F6C UpdateMeteorainSmoke
# WHAT IT DOES: Draws the smoke where one meteor has struck and starts new puffs.
# HOW: Each meteor has 64 places for puffs of its own. A puff shows eight pictures. In the first six frames two new ones start in each, at random
#      places round the task's place. It ends after 17 frames.
# Entry: nothing; the running task holds the place, the spread in valueD and the meteor's number in valueE. Exit: the packet pointer moves on.
.section .text.UpdateMeteorainSmoke, "ax", @progbits
.globl UpdateMeteorainSmoke
UpdateMeteorainSmoke:
    addiu $sp, $sp, -0x30
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lh $v1, 0x1C($s4)
    lui $s1, %hi(D_801D580C)
    addiu $s1, $s1, %lo(D_801D580C)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 9
    lui $v1, %hi(meteorain_smoke_puffs)
    addiu $v1, $v1, %lo(meteorain_smoke_puffs)
    addu $s5, $v0, $v1
    addu $s0, $s5, $zero
.L801B0FD0:
    lh $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L801B1068
     addiu $a0, $s0, 0x4
    lhu $v0, 0x2($s0)
    nop
    sh $v0, 0x0($s1)
    lhu $a2, 0x16($s0)
    nop
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s1, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(meteorain_packet_pointer)
    lw $a3, %lo(meteorain_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(meteorain_packet_pointer)
    sw $v0, %lo(meteorain_packet_pointer)($at)
    bne $v1, $zero, .L801B1068
     nop
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x7
    bne $v0, $zero, .L801B1058
     nop
    sh $zero, 0x0($s0)
.L801B1058:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B1068:
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x40
    bne $v0, $zero, .L801B0FD0
     addiu $s0, $s0, 0x18
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1210
     nop
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B10A4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B10A4:
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x6
    beq $v0, $zero, .L801B1200
     addu $v1, $zero, $zero
    lh $s1, 0x18($s4)
    addu $s3, $zero, $zero
    sll $s2, $s1, 1
.L801B10C4:
    addu $a0, $s5, $zero
.L801B10C8:
    lh $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L801B10EC
     slti $v0, $v1, 0x40
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x40
    bne $v0, $zero, .L801B10C8
     addiu $a0, $a0, 0x18
    slti $v0, $v1, 0x40
.L801B10EC:
    beq $v0, $zero, .L801B1200
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $s0, $v0, $s5
    ori $v0, $zero, 0x1
    sh $v0, 0x0($s0)
    jal func_80042DA8
     sh $zero, 0x2($s0)
    div $zero, $v0, $s2
    bne $s2, $zero, .L801B1120
     nop
    break 7
.L801B1120:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B1138
     lui $at, 0x8000
    bne $v0, $at, .L801B1138
     nop
    break 6
.L801B1138:
    mfhi $v1
    lhu $v0, 0x4($s4)
    subu $v1, $v1, $s1
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x4($s0)
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B1160
     nop
    break 7
.L801B1160:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B1178
     lui $at, 0x8000
    bne $v0, $at, .L801B1178
     nop
    break 6
.L801B1178:
    mfhi $v1
    lhu $v0, 0x6($s4)
    nop
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x6($s0)
    div $zero, $v0, $s2
    bne $s2, $zero, .L801B11A0
     nop
    break 7
.L801B11A0:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B11B8
     lui $at, 0x8000
    bne $v0, $at, .L801B11B8
     nop
    break 6
.L801B11B8:
    mfhi $v1
    lhu $v0, 0x8($s4)
    subu $v1, $v1, $s1
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x8($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B11E0
     addiu $s3, $s3, 0x1
    addiu $v0, $v1, 0x7FF
.L801B11E0:
    sra $v0, $v0, 11
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x2000
    sh $v0, 0x16($s0)
    slti $v0, $s3, 0x2
    bne $v0, $zero, .L801B10C4
     addu $v1, $zero, $zero
.L801B1200:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B1210:
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_mrain 801B1238 UpdateMeteorainOuterBlast
# WHAT IT DOES: Draws the outer ring of fire where a meteor strikes and moves it on.
# HOW: The model turns and grows, both more and more slowly. It gets darker from frame 8 on and ends after 17 frames.
# Entry: nothing; the running task holds the place, the turn and its speed in stepX and stepY, the size and its growth in valueD and stepD.
# Exit: the packet pointer moves on.
.section .text.UpdateMeteorainOuterBlast, "ax", @progbits
.globl UpdateMeteorainOuterBlast
UpdateMeteorainOuterBlast:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0xC($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x18($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(meteorain_outer_blast_model)
    addiu $v0, $v0, %lo(meteorain_outer_blast_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x8
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x8
    bne $v0, $zero, .L801B1350
     lui $a0, 0x1F80
    addiu $v1, $v1, -0x8
    sll $v1, $v1, 4
    ori $v0, $zero, 0x80
    subu $v0, $v0, $v1
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B1350:
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(meteorain_packet_pointer)
    lw $a3, %lo(meteorain_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(meteorain_packet_pointer)
    sw $v0, %lo(meteorain_packet_pointer)($at)
    slti $v1, $v1, 0x10
    bne $v1, $zero, .L801B1388
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1388:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1408
     lui $a0, 0x6666
    ori $a0, $a0, 0x6667
    lhu $a3, 0x2($s1)
    lhu $v1, 0xC($s1)
    lhu $v0, 0xE($s1)
    lhu $a2, 0xE($s1)
    addu $v1, $v1, $v0
    sll $a1, $a2, 16
    sra $v0, $a1, 16
    mult $v0, $a0
    lhu $v0, 0x18($s1)
    lhu $a0, 0x1A($s1)
    addiu $a3, $a3, 0x1
    sh $v1, 0xC($s1)
    lhu $v1, 0x1A($s1)
    sra $a1, $a1, 31
    sh $a3, 0x2($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x18($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 18
    subu $v1, $v1, $v0
    sh $v1, 0x1A($s1)
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $a1
    subu $a2, $a2, $v0
    sh $a2, 0xE($s1)
.L801B1408:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_mrain 801B1420 UpdateMeteorainInnerBlast
# WHAT IT DOES: Draws the inner ring of fire where a meteor strikes and moves it on.
# HOW: The same as the outer ring, with another model.
# Entry: nothing; the running task holds the same as there. Exit: the packet pointer moves on.
.section .text.UpdateMeteorainInnerBlast, "ax", @progbits
.globl UpdateMeteorainInnerBlast
UpdateMeteorainInnerBlast:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0xC($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x18($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(meteorain_inner_blast_model)
    addiu $v0, $v0, %lo(meteorain_inner_blast_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x8
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x8
    bne $v0, $zero, .L801B1538
     lui $a0, 0x1F80
    addiu $v1, $v1, -0x8
    sll $v1, $v1, 4
    ori $v0, $zero, 0x80
    subu $v0, $v0, $v1
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B1538:
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(meteorain_packet_pointer)
    lw $a3, %lo(meteorain_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(meteorain_packet_pointer)
    sw $v0, %lo(meteorain_packet_pointer)($at)
    slti $v1, $v1, 0x10
    bne $v1, $zero, .L801B1570
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1570:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B15F0
     lui $a0, 0x6666
    ori $a0, $a0, 0x6667
    lhu $a3, 0x2($s1)
    lhu $v1, 0xC($s1)
    lhu $v0, 0xE($s1)
    lhu $a2, 0xE($s1)
    addu $v1, $v1, $v0
    sll $a1, $a2, 16
    sra $v0, $a1, 16
    mult $v0, $a0
    lhu $v0, 0x18($s1)
    lhu $a0, 0x1A($s1)
    addiu $a3, $a3, 0x1
    sh $v1, 0xC($s1)
    lhu $v1, 0x1A($s1)
    sra $a1, $a1, 31
    sh $a3, 0x2($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x18($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 18
    subu $v1, $v1, $v0
    sh $v1, 0x1A($s1)
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $a1
    subu $a2, $a2, $v0
    sh $a2, 0xE($s1)
.L801B15F0:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_mrain 801B1608 UpdateMeteorainBlastFlash
# WHAT IT DOES: Draws the flash where a meteor strikes and lets it grow.
# HOW: The model goes to black from frame 4 on and ends after 13 frames.
# Entry: nothing; the running task holds the place, the size and its growth in valueD and stepD. Exit: the packet pointer moves on.
.section .text.UpdateMeteorainBlastFlash, "ax", @progbits
.globl UpdateMeteorainBlastFlash
UpdateMeteorainBlastFlash:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s1, $v1, $v0
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x18($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(meteorain_blast_flash_model)
    addiu $v0, $v0, %lo(meteorain_blast_flash_model)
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
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x4
    bne $v0, $zero, .L801B170C
     addu $a0, $zero, $zero
    addiu $v0, $v1, -0x4
    sll $v0, $v0, 9
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B170C:
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(meteorain_packet_pointer)
    lw $a3, %lo(meteorain_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(meteorain_packet_pointer)
    sw $v0, %lo(meteorain_packet_pointer)($at)
    slti $v1, $v1, 0xC
    bne $v1, $zero, .L801B1754
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1754:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1784
     nop
    lhu $v0, 0x18($s1)
    lhu $v1, 0x2($s1)
    lhu $a0, 0x1A($s1)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0x18($s1)
    sh $v1, 0x2($s1)
.L801B1784:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_mrain 801B179C UpdateMeteorainFlash
# WHAT IT DOES: Draws the flash round Cloud in which he vanishes.
# HOW: A model that faces the camera. It comes out of black in six frames, gets smaller for eight, and goes back to black from frame 17 on. It ends
#      after 28 frames.
# Entry: nothing; the running task holds the place, the size in valueD and how fast it shrinks in stepD. Exit: the packet pointer moves on.
.section .text.UpdateMeteorainFlash, "ax", @progbits
.globl UpdateMeteorainFlash
UpdateMeteorainFlash:
    addiu $sp, $sp, -0x58
    addiu $a2, $zero, -0x240
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x18($s0)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $s1, %hi(D_1F800000)
    lui $v0, %hi(meteorain_flash_model)
    addiu $v0, $v0, %lo(meteorain_flash_model)
    sw $v0, %lo(D_1F800000)($s1)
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
    lh $a0, 0x2($s0)
    nop
    slti $v0, $a0, 0x6
    beq $v0, $zero, .L801B1854
     sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v1, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    ori $v1, $zero, 0x1000
    subu $v1, $v1, $v0
    lui $at, %hi(D_1F80000A)
    sh $v1, %lo(D_1F80000A)($at)
    j .L801B1894
     addu $a0, $zero, $zero
.L801B1854:
    slti $v0, $a0, 0x11
    bne $v0, $zero, .L801B1888
     addiu $v0, $a0, -0x11
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $a0, $v1, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    lui $at, %hi(D_1F80000A)
    sh $v1, %lo(D_1F80000A)($at)
    j .L801B1894
     addu $a0, $zero, $zero
.L801B1888:
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
    addu $a0, $zero, $zero
.L801B1894:
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(meteorain_packet_pointer)
    lw $a3, %lo(meteorain_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s0)
    lui $at, %hi(meteorain_packet_pointer)
    sw $v0, %lo(meteorain_packet_pointer)($at)
    slti $v1, $v1, 0x1B
    bne $v1, $zero, .L801B18DC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B18DC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1928
     nop
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L801B1918
     nop
    lhu $v0, 0x18($s0)
    lhu $v1, 0x1A($s0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x18($s0)
.L801B1918:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B1928:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_mrain 801B1940 UpdateMeteorainWhirl
# WHAT IT DOES: Draws the whirl of wind round Cloud and moves it on.
# HOW: The model turns, a little slower with each frame. It gets wider all the time and higher for nine frames. It gets darker from frame 12 on and
#      ends after 21 frames.
# Entry: nothing; the running task holds the place, the turn and its speed in stepX and stepY, the width and its growth in stepZ and
#        valueB, the height and its growth in valueC and stepC. Exit: the packet pointer moves on.
.section .text.UpdateMeteorainWhirl, "ax", @progbits
.globl UpdateMeteorainWhirl
UpdateMeteorainWhirl:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0xC($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    nop
    sw $v0, 0x34($sp)
    lh $v0, 0x10($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x40($sp)
    sw $v0, 0x38($sp)
    lh $v0, 0x14($s1)
    addiu $a1, $sp, 0x38
    jal ScaleMatrix
     sw $v0, 0x3C($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(meteorain_wind_model)
    addiu $v0, $v0, %lo(meteorain_wind_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x28
    ori $a0, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $a0, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0xC
    bne $v0, $zero, .L801B1A5C
     ori $a2, $zero, 0xC
    addiu $v0, $v1, -0xC
    sll $v0, $v0, 4
    subu $v0, $a0, $v0
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B1A5C:
    lui $a0, 0x1F80
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(meteorain_packet_pointer)
    lw $a3, %lo(meteorain_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(meteorain_packet_pointer)
    sw $v0, %lo(meteorain_packet_pointer)($at)
    slti $v1, $v1, 0x14
    bne $v1, $zero, .L801B1A94
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1A94:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1B0C
     nop
    lhu $v0, 0xC($s1)
    lhu $a0, 0xE($s1)
    lhu $v1, 0xE($s1)
    addu $v0, $v0, $a0
    sh $v0, 0xC($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 22
    subu $v1, $v1, $v0
    lhu $v0, 0x10($s1)
    lhu $a0, 0x12($s1)
    sh $v1, 0xE($s1)
    lh $v1, 0x2($s1)
    addu $v0, $v0, $a0
    slti $v1, $v1, 0x9
    beq $v1, $zero, .L801B1AFC
     sh $v0, 0x10($s1)
    lhu $v0, 0x14($s1)
    lhu $v1, 0x16($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($s1)
.L801B1AFC:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B1B0C:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_mrain 801B1B24 UpdateMeteorainLight
# WHAT IT DOES: Draws one light that falls from Cloud and moves it on.
# HOW: A part of a texture that faces the camera, eight pictures side by side. It falls a little slower with each frame and ends with its last
#      picture.
# Entry: nothing; the running task holds the place, the size in valueD and the way down in stepD. Exit: the packet pointer moves on.
.section .text.UpdateMeteorainLight, "ax", @progbits
.globl UpdateMeteorainLight
UpdateMeteorainLight:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    lui $s0, %hi(D_801D5814)
    addiu $s0, $s0, %lo(D_801D5814)
    sll $v0, $v0, 5
    sb $v0, 0x0($s0)
    lhu $a2, 0x18($s1)
    addiu $a0, $s1, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s0, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(meteorain_packet_pointer)
    lw $a3, %lo(meteorain_packet_pointer)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(meteorain_packet_pointer)
    sw $v0, %lo(meteorain_packet_pointer)($at)
    slti $v1, $v1, 0x7
    bne $v1, $zero, .L801B1BB8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1BB8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1BFC
     nop
    lhu $a1, 0x2($s1)
    lhu $v0, 0x6($s1)
    lhu $a0, 0x1A($s1)
    lhu $v1, 0x1A($s1)
    addiu $a1, $a1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0x6($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    subu $v1, $v1, $v0
    sh $v1, 0x1A($s1)
    sh $a1, 0x2($s1)
.L801B1BFC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_mrain 801B1C14 RunMeteorainMeteor
# WHAT IT DOES: Runs one meteor from its start to its smoke.
# HOW: Waits the number of frames in place.pad. Then frame 0 starts the meteor from where Cloud is, frame 5 the two rings and the flash with the
#      sound, frame 7 the smoke. It ends after 21 frames and three more for each meteor before it.
# Entry: nothing; the running task holds the place the meteor strikes, its number in stepX, its size in valueD and the frames waited in valueE.
# Exit: nothing.
.section .text.RunMeteorainMeteor, "ax", @progbits
.globl RunMeteorainMeteor
RunMeteorainMeteor:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x40
    sw $ra, 0x38($sp)
    sw $s7, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    bne $v0, $zero, .L801B2018
     sw $s0, 0x18($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s6, %hi(effect_tasks)
    addiu $s6, $s6, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $s6
    lh $v0, 0x1C($s1)
    lh $v1, 0xA($s1)
    addu $a0, $v0, $zero
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B1C80
     addiu $v0, $a0, 0x1
    j .L801B2018
     sh $v0, 0x1C($s1)
.L801B1C80:
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B1D4C
     nop
    lui $a0, %hi(UpdateMeteorainRock)
    addiu $a0, $a0, %lo(UpdateMeteorainRock)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $v0, $v0, $s6
    lui $a2, %hi(meteorain_origin)
    addiu $a2, $a2, %lo(meteorain_origin)
    lwl $v1, 0x3($a2)
    lwr $v1, 0x0($a2)
    lwl $a0, 0x7($a2)
    lwr $a0, 0x4($a2)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    lui $a1, 0x2AAA
    lh $a0, 0x4($s1)
    lh $v1, 0x4($v0)
    ori $a1, $a1, 0xAAAB
    subu $a0, $a0, $v1
    mult $a0, $a1
    sra $a0, $a0, 31
    mfhi $v1
    subu $v1, $v1, $a0
    sh $v1, 0xC($v0)
    lh $a0, 0x6($s1)
    lh $v1, 0x6($v0)
    nop
    subu $a0, $a0, $v1
    mult $a0, $a1
    sra $a0, $a0, 31
    mfhi $v1
    subu $v1, $v1, $a0
    sh $v1, 0xE($v0)
    lh $a0, 0x8($s1)
    lh $v1, 0x8($v0)
    nop
    subu $a0, $a0, $v1
    mult $a0, $a1
    sra $a0, $a0, 31
    mfhi $v1
    subu $v1, $v1, $a0
    sh $v1, 0x10($v0)
    lhu $v1, 0x18($s1)
    nop
    sh $v1, 0x1C($v0)
.L801B1D4C:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x5
    bne $v1, $v0, .L801B1F6C
     ori $v0, $zero, 0x7
    lui $a0, 0x6666
    lh $v1, 0x18($s1)
    ori $a0, $a0, 0x6667
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    mult $v0, $a0
    lui $a0, %hi(UpdateMeteorainOuterBlast)
    addiu $a0, $a0, %lo(UpdateMeteorainOuterBlast)
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 10
    subu $s2, $v1, $v0
    sra $v0, $s2, 1
    jal StartEffectTask
     addu $s2, $s2, $v0
    sll $v0, $v0, 5
    addu $s0, $v0, $s6
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042DA8
     addiu $s7, $s1, 0x4
    addu $v1, $v0, $zero
    bgez $v1, .L801B1DEC
     lui $s4, 0x8888
    addiu $v0, $v1, 0xFFF
.L801B1DEC:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0xC($s0)
    ori $s4, $s4, 0x8889
    mult $v0, $s4
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    lui $a0, %hi(UpdateMeteorainInnerBlast)
    addiu $a0, $a0, %lo(UpdateMeteorainInnerBlast)
    mfhi $a1
    sll $s2, $s2, 12
    sra $s5, $s2, 31
    mult $s2, $v1
    sh $zero, 0x18($s0)
    addu $a1, $a1, $v0
    sra $a1, $a1, 7
    sra $v1, $v0, 31
    subu $a1, $a1, $v1
    sll $v1, $a1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x12C
    sh $v0, 0xE($s0)
    mfhi $v0
    sra $v0, $v0, 7
    subu $s3, $v0, $s5
    jal StartEffectTask
     sh $s3, 0x1A($s0)
    sll $v0, $v0, 5
    addu $s0, $v0, $s6
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B1EAC
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B1EAC:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0xC($s0)
    mult $v0, $s4
    lui $a0, %hi(UpdateMeteorainBlastFlash)
    addiu $a0, $a0, %lo(UpdateMeteorainBlastFlash)
    sra $a1, $v0, 31
    sh $zero, 0x18($s0)
    sh $s3, 0x1A($s0)
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 7
    subu $v1, $v1, $a1
    sll $a1, $v1, 4
    subu $a1, $a1, $v1
    sll $a1, $a1, 4
    subu $v0, $v0, $a1
    addiu $v0, $v0, 0x12C
    subu $v0, $zero, $v0
    jal StartEffectTask
     sh $v0, 0xE($s0)
    lui $v1, 0x7CD4
    ori $v1, $v1, 0x9A17
    mult $s2, $v1
    sll $v0, $v0, 5
    addu $s0, $v0, $s6
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    addu $a0, $s7, $zero
    mfhi $v0
    sra $v0, $v0, 10
    subu $v0, $v0, $s5
    sh $v0, 0x1A($s0)
    jal GetSoundPan
     sh $v0, 0x18($s0)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0xFA
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x7
.L801B1F6C:
    bne $v1, $v0, .L801B1FE0
     nop
    lui $a0, %hi(UpdateMeteorainSmoke)
    addiu $a0, $a0, %lo(UpdateMeteorainSmoke)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    lhu $v0, 0x18($s1)
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    sh $v1, 0x18($s0)
    lhu $v0, 0xC($s1)
    nop
    sh $v0, 0x1C($s0)
.L801B1FE0:
    lh $v0, 0xC($s1)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lh $v0, 0x2($s1)
    addiu $v1, $v1, 0x14
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B2008
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B2008:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B2018:
    lw $ra, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_mrain 801B2048 RunMeteorain
# WHAT IT DOES: Runs the limit break.
# HOW: Frame 1 starts the whirl, as large as Cloud's body needs, with its sound. Frame 25 starts eight lights one below the other, frame 28 the
#      flash. Frame 40 starts one meteor for each of the eight targets in the battle's list, at a random place round it. The stage gets orange over
#      the first 16 frames and goes back from frame 67 on. From frame 50 on every third frame gives the battle a message about the next target. The
#      task ends after 76 frames.
# Entry: nothing; the attacker is in the global. The running task counts the messages in valueE. Exit: nothing.
.section .text.RunMeteorain, "ax", @progbits
.globl RunMeteorain
RunMeteorain:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x30
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B277C
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s5, $v0, $s0
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801B2190
     ori $v0, $zero, 0x19
    lui $v0, %hi(D_801ED836)
    lh $v0, %lo(D_801ED836)($v0)
    lui $a0, %hi(UpdateMeteorainWhirl)
    addiu $a0, $a0, %lo(UpdateMeteorainWhirl)
    jal StartEffectTask
     addiu $s4, $v0, 0x120
    lui $a0, 0x576
    ori $a0, $a0, 0x19F1
    sll $v1, $s4, 12
    mult $v1, $a0
    lui $a3, 0x38E3
    ori $a3, $a3, 0x8E39
    sra $v1, $v1, 31
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $a2, $a0, 16
    sra $v1, $a2, 16
    mult $v1, $a3
    sll $v0, $v0, 5
    addu $s2, $v0, $s0
    lui $t0, %hi(meteorain_origin)
    addiu $t0, $t0, %lo(meteorain_origin)
    lwl $v0, 0x3($t0)
    lwr $v0, 0x0($t0)
    lwl $v1, 0x7($t0)
    lwr $v1, 0x4($t0)
    swl $v0, 0x7($s2)
    swr $v0, 0x4($s2)
    swl $v1, 0xB($s2)
    swr $v1, 0x8($s2)
    sh $a0, 0x10($s2)
    lhu $a1, 0x10($s2)
    mfhi $v1
    sll $a1, $a1, 16
    sra $v0, $a1, 16
    mult $v0, $a3
    addiu $a0, $s5, 0x4
    sra $a2, $a2, 31
    sh $zero, 0x6($s2)
    sh $zero, 0xC($s2)
    sh $zero, 0x14($s2)
    sra $a1, $a1, 31
    addiu $v0, $zero, -0x120
    sra $v1, $v1, 1
    subu $v1, $v1, $a2
    sh $v0, 0xE($s2)
    sh $v1, 0x12($s2)
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $a1
    sll $v0, $v0, 16
    sra $v0, $v0, 15
    jal GetSoundPan
     sh $v0, 0x16($s2)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x21B
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0x19
.L801B2190:
    bne $v1, $v0, .L801B2368
     nop
    lui $a2, %hi(meteorain_origin)
    addiu $a2, $a2, %lo(meteorain_origin)
    addu $s4, $zero, $zero
    addu $s3, $a2, $zero
    lui $s1, 0x51EB
    ori $s1, $s1, 0x851F
    lui $a0, %hi(meteorain_attacker)
    lw $a0, %lo(meteorain_attacker)($a0)
    lui $s0, 0x8888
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
     ori $s0, $s0, 0x8889
.L801B21F0:
    lui $a0, %hi(UpdateMeteorainLight)
    addiu $a0, $a0, %lo(UpdateMeteorainLight)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s2, $v0, $v1
    lwl $v0, 0x3($s3)
    lwr $v0, 0x0($s3)
    lwl $v1, 0x7($s3)
    lwr $v1, 0x4($s3)
    swl $v0, 0x7($s2)
    swr $v0, 0x4($s2)
    swl $v1, 0xB($s2)
    swr $v1, 0x8($s2)
    jal func_80042DA8
     nop
    mult $v0, $s1
    lhu $a1, 0x4($s2)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0xC8
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x4($s2)
    mult $v0, $s1
    lhu $a1, 0x8($s2)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0xC8
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x8($s2)
    mult $v0, $s0
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    subu $v0, $v0, $a0
    sll $v1, $s4, 2
    addiu $v1, $v1, 0x96
    addu $v0, $v0, $v1
    lhu $a0, 0x2($s3)
    sll $v1, $s4, 9
    addu $a0, $a0, $v0
    ori $v0, $zero, 0x2000
    subu $v0, $v0, $v1
    sh $a0, 0x2($s3)
    jal func_80042DA8
     sh $v0, 0x18($s2)
    mult $v0, $s0
    addiu $a1, $s4, 0x50
    addiu $s4, $s4, 0x1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 1
    subu $v0, $v0, $a0
    addu $v0, $v0, $a1
    sh $v0, 0x1A($s2)
    slti $v0, $s4, 0x8
    bne $v0, $zero, .L801B21F0
     nop
    jal GetSoundPan
     addiu $a0, $s5, 0x4
    ori $a0, $zero, 0x29
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x30
.L801B2368:
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0x1C
    bne $v1, $v0, .L801B2444
     ori $v0, $zero, 0x28
    lui $v0, %hi(D_801ED836)
    lh $v0, %lo(D_801ED836)($v0)
    lui $a0, %hi(UpdateMeteorainFlash)
    addiu $a0, $a0, %lo(UpdateMeteorainFlash)
    jal StartEffectTask
     addiu $s4, $v0, 0x240
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $a0, %hi(meteorain_attacker)
    lw $a0, %lo(meteorain_attacker)($a0)
    addu $s2, $v0, $v1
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
     addiu $a2, $s2, 0x4
    lui $a0, 0x1062
    ori $a0, $a0, 0x4DD3
    sll $a1, $s4, 15
    mult $a1, $a0
    sll $s3, $s4, 3
    mfhi $v0
    subu $v1, $s3, $s4
    sll $v1, $v1, 12
    mult $v1, $a0
    sra $a1, $a1, 31
    addiu $a0, $s5, 0x4
    sra $v0, $v0, 6
    subu $v0, $v0, $a1
    sra $v1, $v1, 31
    sh $v0, 0x18($s2)
    mfhi $v0
    sra $v0, $v0, 9
    subu $v0, $v0, $v1
    jal GetSoundPan
     sh $v0, 0x1A($s2)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x188
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0x28
.L801B2444:
    bne $v1, $v0, .L801B2644
     nop
    lui $a0, %hi(meteorain_attacker)
    lw $a0, %lo(meteorain_attacker)($a0)
    lui $a2, %hi(meteorain_origin)
    addiu $a2, $a2, %lo(meteorain_origin)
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
     addu $s4, $zero, $zero
.L801B2490:
    lui $at, %hi(effectTargetList)
    addiu $at, $at, %lo(effectTargetList)
    addu $at, $at, $s4
    lbu $s3, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $s3, $v0, .L801B2644
     nop
    lui $a0, %hi(RunMeteorainMeteor)
    addiu $a0, $a0, %lo(RunMeteorainMeteor)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s2, $v0, $v1
    addu $a0, $s3, $zero
    sll $v0, $s3, 1
    addu $v0, $v0, $s3
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $s3
    sll $s0, $s0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s2, 0x4
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    addiu $s1, $v0, 0x120
    slti $v0, $s1, 0x76D
    bne $v0, $zero, .L801B252C
     nop
    ori $s1, $zero, 0x76C
.L801B252C:
    jal func_80042DA8
     sll $s0, $s1, 1
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B2544
     nop
    break 7
.L801B2544:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B255C
     lui $at, 0x8000
    bne $v0, $at, .L801B255C
     nop
    break 6
.L801B255C:
    mfhi $v1
    lhu $v0, 0x4($s2)
    sh $zero, 0x6($s2)
    subu $v1, $v1, $s1
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x4($s2)
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B2588
     nop
    break 7
.L801B2588:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B25A0
     lui $at, 0x8000
    bne $v0, $at, .L801B25A0
     nop
    break 6
.L801B25A0:
    mfhi $v1
    lhu $v0, 0x8($s2)
    subu $v1, $v1, $s1
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x8($s2)
    lui $v1, 0x38E3
    ori $v1, $v1, 0x8E39
    mult $v0, $v1
    sra $v1, $v0, 31
    sh $s4, 0xC($s2)
    sh $s3, 0xE($s2)
    mfhi $a0
    sra $a0, $a0, 1
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    sra $v1, $s4, 1
    addu $v0, $v0, $v1
    addiu $v0, $v0, 0x1
    jal func_80042DA8
     sh $v0, 0xA($s2)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    addiu $s4, $s4, 0x1
    sra $v1, $v0, 31
    sh $zero, 0x1C($s2)
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x500
    sh $v0, 0x18($s2)
    slti $v0, $s4, 0x8
    bne $v0, $zero, .L801B2490
     nop
.L801B2644:
    lh $v1, 0x2($s5)
    nop
    slti $v0, $v1, 0x10
    beq $v0, $zero, .L801B2690
     ori $v0, $zero, 0x54
    lui $at, %hi(stage_colour_red)
    sb $v0, %lo(stage_colour_red)($at)
    ori $v0, $zero, 0x1C
    lui $at, %hi(stage_colour_green)
    sb $v0, %lo(stage_colour_green)($at)
    ori $v0, $zero, 0x4
    lui $at, %hi(stage_colour_blue)
    sb $v0, %lo(stage_colour_blue)($at)
    lh $v1, 0x2($s5)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    j .L801B26B4
     sll $s0, $v0, 4
.L801B2690:
    slti $v0, $v1, 0x43
    bne $v0, $zero, .L801B26B4
     ori $s0, $zero, 0x900
    addiu $v0, $v1, -0x43
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 5
    ori $v0, $zero, 0x900
    subu $s0, $v0, $v1
.L801B26B4:
    lhu $v0, 0x2($s5)
    nop
    sll $v1, $v0, 16
    sra $a0, $v1, 16
    slti $v0, $a0, 0x32
    bne $v0, $zero, .L801B2748
     lui $v0, 0x5555
    ori $v0, $v0, 0x5556
    mult $a0, $v0
    sra $v0, $v1, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $v0, $a0, $v0
    sll $v0, $v0, 16
    bne $v0, $zero, .L801B2748
     nop
    lh $v0, 0x1C($s5)
    nop
    lui $at, %hi(effectTargetList)
    addiu $at, $at, %lo(effectTargetList)
    addu $at, $at, $v0
    lbu $s4, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $s4, $v0, .L801B2748
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0xA
    sh $s4, 0x0($v0)
    lhu $v1, 0x1C($s5)
    nop
    sh $v1, 0x10($v0)
    lhu $v0, 0x1C($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x1C($s5)
.L801B2748:
    lh $v0, 0x2($s5)
    nop
    slti $v0, $v0, 0x4B
    bne $v0, $zero, .L801B2764
     addiu $v0, $zero, -0x1
    addu $s0, $zero, $zero
    sh $v0, 0x0($s5)
.L801B2764:
    lui $at, %hi(stage_fade_level)
    sh $s0, %lo(stage_fade_level)($at)
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
.L801B277C:
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_mrain 801B27A4 SetUpMeteorain
# WHAT IT DOES: Gets the limit break ready and starts it.
# HOW: Keeps the attacker's place and how far its body reaches, starts the task that runs the limit break, and lays the texture round the wind.
# Entry: nothing; the attacker is in the global. Exit: nothing; the task ends at once.
.section .text.SetUpMeteorain, "ax", @progbits
.globl SetUpMeteorain
SetUpMeteorain:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(meteorain_attacker)
    lw $a0, %lo(meteorain_attacker)($a0)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x18($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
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
    lui $a2, %hi(meteorain_origin)
    addiu $a2, $a2, %lo(meteorain_origin)
    jal GetActorBonePosition
     nop
    lui $a0, %hi(meteorain_attacker)
    lw $a0, %lo(meteorain_attacker)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    lui $a0, %hi(RunMeteorain)
    addiu $a0, $a0, %lo(RunMeteorain)
    lui $at, %hi(D_801ED836)
    sh $v0, %lo(D_801ED836)($at)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $at, %hi(D_80162994)
    addiu $at, $at, %lo(D_80162994)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $v0, %hi(meteorain_wind_model)
    addiu $v0, $v0, %lo(meteorain_wind_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    jal PrepareMeteorainWind
     lui $a0, 0x1F80
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
