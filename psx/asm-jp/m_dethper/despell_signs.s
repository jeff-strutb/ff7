# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_dethper 801B11FC RunDeSpellMain
# WHAT IT DOES: Draws the large sign, breaks it and moves its pieces.
# HOW: The sign stands between the target and the camera and always turns its face to it, besides its own turn about the height. It fades in over 8
#      frames. From frame 33 on its pieces are drawn in its stead. The screen is made white in frame 31 and comes back from 32 on. The target is hit
#      in frame 44; the task ends after 53.
# Entry: nothing; the running task holds everything. Exit: the packet pointer moves on.
.section .text.RunDeSpellMain, "ax", @progbits
.globl RunDeSpellMain
RunDeSpellMain:
    addiu $sp, $sp, -0xB8
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s2, 0xA8($sp)
    addiu $s2, $sp, 0x20
    sw $ra, 0xB0($sp)
    sw $s3, 0xAC($sp)
    sw $s1, 0xA4($sp)
    sw $s0, 0xA0($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s3, $v1, $v0
    lhu $v0, 0xC($s3)
    addu $a1, $s2, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    lhu $v0, 0x10($s3)
    addiu $a0, $sp, 0x70
    subu $v0, $zero, $v0
    sh $v0, 0x1C($sp)
    lui $v0, %hi(camera_eye)
    lh $v0, %lo(camera_eye)($v0)
    lh $v1, 0x4($s3)
    addiu $s0, $sp, 0x80
    sw $zero, 0x74($sp)
    subu $v0, $v0, $v1
    sw $v0, 0x70($sp)
    lui $v0, %hi(D_80159100)
    lh $v0, %lo(D_80159100)($v0)
    lh $v1, 0x8($s3)
    addu $a1, $s0, $zero
    subu $v0, $v0, $v1
    jal func_80039EC4
     sw $v0, 0x78($sp)
    lui $a0, %hi(despell_model_direction)
    addiu $a0, $a0, %lo(despell_model_direction)
    addu $a1, $s0, $zero
    addiu $s1, $sp, 0x90
    jal AngleBetweenVectors
     addu $a2, $s1, $zero
    addu $a0, $v0, $zero
    addiu $s0, $sp, 0x40
    addu $a1, $s0, $zero
    jal BuildAxisAngleMatrix
     addu $a2, $s1, $zero
    addu $a0, $s0, $zero
    addu $a1, $s2, $zero
    jal MulMatrix0
     addu $a2, $s2, $zero
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x18
    jal ApplyMatrix
     addiu $a2, $sp, 0x34
    lh $v0, 0x4($s3)
    lw $v1, 0x34($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x34($sp)
    lh $v0, 0x6($s3)
    lw $v1, 0x38($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x38($sp)
    lh $v0, 0x8($s3)
    lw $v1, 0x3C($sp)
    addu $a0, $s2, $zero
    addu $v0, $v0, $v1
    sw $v0, 0x3C($sp)
    lh $v0, 0x14($s3)
    addiu $a1, $sp, 0x60
    sw $v0, 0x68($sp)
    sw $v0, 0x64($sp)
    jal ScaleMatrix
     sw $v0, 0x60($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s2, $zero
    jal CompMatrix
     addu $a2, $s2, $zero
    jal SetRotMatrix
     addu $a0, $s2, $zero
    jal SetTransMatrix
     addu $a0, $s2, $zero
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x21
    beq $v0, $zero, .L801B1400
     ori $a0, $zero, 0x80
    lui $v0, %hi(despell_model)
    addiu $v0, $v0, %lo(despell_model)
    ori $a1, $zero, 0x8
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800004)
    sw $a1, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $a0, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v1, 0x2($s3)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B13DC
     ori $a2, $zero, 0xC
    subu $v0, $a1, $v1
    sll $v0, $v0, 4
    subu $v0, $a0, $v0
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B13DC:
    lui $a0, 0x1F80
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(despell_packet_pointer)
    lw $a3, %lo(despell_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    j .L801B1460
     nop
.L801B1400:
    lui $v0, %hi(despell_model)
    addiu $v0, $v0, %lo(despell_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0xC
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lui $v1, %hi(despell_packet_pointer)
    lw $v1, %lo(despell_packet_pointer)($v1)
    addiu $v0, $v0, 0x70
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F80000C)
    sw $v1, %lo(D_1F80000C)($at)
    lh $v0, 0x1C($s3)
    nop
    lui $at, %hi(D_1F80002C)
    sw $v0, %lo(D_1F80002C)($at)
    lh $a1, 0x2($s3)
    lui $a0, 0x1F80
    jal DrawDeSpellPieces
     addiu $a1, $a1, -0x21
.L801B1460:
    lui $at, %hi(despell_packet_pointer)
    sw $v0, %lo(despell_packet_pointer)($at)
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x35
    bne $v0, $zero, .L801B1480
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B1480:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B14FC
     ori $v0, $zero, 0x2C
    lh $v1, 0x2($s3)
    nop
    bne $v1, $v0, .L801B14B8
     ori $v0, $zero, 0x1F
    lh $a0, 0x1A($s3)
    jal ShowTargetHit
     nop
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x1F
.L801B14B8:
    bne $v1, $v0, .L801B14C8
     nop
    jal FadeScreenToWhite
     ori $a0, $zero, 0x1
.L801B14C8:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x20
    bne $v1, $v0, .L801B14E0
     nop
    jal FadeScreenFromWhite
     ori $a0, $zero, 0x4
.L801B14E0:
    lhu $v0, 0xC($s3)
    lhu $v1, 0x2($s3)
    lhu $a0, 0xE($s3)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0xC($s3)
    sh $v1, 0x2($s3)
.L801B14FC:
    lw $ra, 0xB0($sp)
    lw $s3, 0xAC($sp)
    lw $s2, 0xA8($sp)
    lw $s1, 0xA4($sp)
    lw $s0, 0xA0($sp)
    addiu $sp, $sp, 0xB8
    jr $ra
     nop

# @routine m_dethper 801B151C DrawDeSpellLight
# WHAT IT DOES: Draws the light at the large sign.
# HOW: It stands between the target and the camera, comes out of the dark in 8 frames and goes back into it from frame 43 on. Ends after 51 frames.
# Entry: nothing; the running task holds place, distance and size. Exit: the packet pointer moves on.
.section .text.DrawDeSpellLight, "ax", @progbits
.globl DrawDeSpellLight
DrawDeSpellLight:
    addiu $sp, $sp, -0x90
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x8C($sp)
    sw $s2, 0x88($sp)
    sw $s1, 0x84($sp)
    sw $s0, 0x80($sp)
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    sll $v1, $v1, 5
    addu $s2, $v1, $v0
    lhu $v0, 0x10($s2)
    addiu $a0, $sp, 0x50
    subu $v0, $zero, $v0
    sh $v0, 0x1C($sp)
    lui $v0, %hi(camera_eye)
    lh $v0, %lo(camera_eye)($v0)
    lh $v1, 0x4($s2)
    addiu $s0, $sp, 0x60
    sw $zero, 0x54($sp)
    subu $v0, $v0, $v1
    sw $v0, 0x50($sp)
    lui $v0, %hi(D_80159100)
    lh $v0, %lo(D_80159100)($v0)
    lh $v1, 0x8($s2)
    addu $a1, $s0, $zero
    subu $v0, $v0, $v1
    jal func_80039EC4
     sw $v0, 0x58($sp)
    lui $a0, %hi(despell_light_direction)
    addiu $a0, $a0, %lo(despell_light_direction)
    addu $a1, $s0, $zero
    addiu $s1, $sp, 0x70
    jal AngleBetweenVectors
     addu $a2, $s1, $zero
    addu $a0, $v0, $zero
    addiu $s0, $sp, 0x20
    addu $a1, $s0, $zero
    jal BuildAxisAngleMatrix
     addu $a2, $s1, $zero
    addu $a0, $s0, $zero
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    jal ApplyMatrixSV
     addu $a2, $s0, $zero
    lhu $v0, 0x18($sp)
    lhu $v1, 0x4($s2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x18($sp)
    lhu $v0, 0x1A($sp)
    lhu $v1, 0x6($s2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x1A($sp)
    lhu $v0, 0x1C($sp)
    lhu $v1, 0x8($s2)
    addu $a0, $s0, $zero
    addu $v0, $v0, $v1
    sh $v0, 0x1C($sp)
    lh $a1, 0x14($s2)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $s0, %hi(D_1F80000A)
    lui $v0, %hi(despell_light_model)
    addiu $v0, $v0, %lo(despell_light_model)
    sw $v0, %lo(D_1F800000)($s0)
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
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B1678
     ori $v0, $zero, 0x8
    j .L801B1684
     subu $v0, $v0, $v1
.L801B1678:
    slti $v0, $v1, 0x2B
    bne $v0, $zero, .L801B1690
     addiu $v0, $v1, -0x2B
.L801B1684:
    sll $v0, $v0, 9
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B1690:
    lhu $v0, %lo(D_1F80000A)($s0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1001
    bne $v0, $zero, .L801B16B4
     addu $a0, $zero, $zero
    ori $v0, $zero, 0x1000
    sh $v0, %lo(D_1F80000A)($s0)
.L801B16B4:
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(despell_packet_pointer)
    lw $a3, %lo(despell_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s2)
    lui $at, %hi(despell_packet_pointer)
    sw $v0, %lo(despell_packet_pointer)($at)
    slti $v1, $v1, 0x33
    bne $v1, $zero, .L801B16FC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B16FC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1720
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B1720:
    lw $ra, 0x8C($sp)
    lw $s2, 0x88($sp)
    lw $s1, 0x84($sp)
    lw $s0, 0x80($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine m_dethper 801B173C DrawDeSpellSmallModel
# WHAT IT DOES: Draws one small sign.
# HOW: It stands over the target's middle, turned round it by a quarter for each sign, and faces the camera. It fades in and out over 8 frames. In
#      its last 17 frames it goes round and away from the middle.
# Entry: nothing; the running task holds everything. Exit: the packet pointer moves on.
.section .text.DrawDeSpellSmallModel, "ax", @progbits
.globl DrawDeSpellSmallModel
DrawDeSpellSmallModel:
    addiu $sp, $sp, -0xB8
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s2, 0xA8($sp)
    addiu $s2, $sp, 0x20
    sw $ra, 0xB4($sp)
    sw $s4, 0xB0($sp)
    sw $s3, 0xAC($sp)
    sw $s1, 0xA4($sp)
    sw $s0, 0xA0($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sll $v1, $v1, 5
    addu $s4, $v1, $v0
    lhu $v0, 0xC($s4)
    addu $a1, $s2, $zero
    jal RotMatrix
     sh $v0, 0x14($sp)
    addu $a0, $s2, $zero
    addiu $s3, $sp, 0x18
    sh $zero, 0x18($sp)
    lhu $v0, 0x12($s4)
    addu $a1, $s3, $zero
    subu $v0, $zero, $v0
    sh $v0, 0x1A($sp)
    lhu $v0, 0x10($s4)
    addu $a2, $s3, $zero
    subu $v0, $zero, $v0
    jal ApplyMatrixSV
     sh $v0, 0x1C($sp)
    addiu $a0, $sp, 0x70
    lui $v0, %hi(camera_eye)
    lh $v0, %lo(camera_eye)($v0)
    lh $v1, 0x4($s4)
    addiu $s0, $sp, 0x80
    sw $zero, 0x74($sp)
    subu $v0, $v0, $v1
    sw $v0, 0x70($sp)
    lui $v0, %hi(D_80159100)
    lh $v0, %lo(D_80159100)($v0)
    lh $v1, 0x8($s4)
    addu $a1, $s0, $zero
    subu $v0, $v0, $v1
    jal func_80039EC4
     sw $v0, 0x78($sp)
    lui $a0, %hi(despell_small_model_direction)
    addiu $a0, $a0, %lo(despell_small_model_direction)
    addu $a1, $s0, $zero
    addiu $s1, $sp, 0x90
    jal AngleBetweenVectors
     addu $a2, $s1, $zero
    addu $a0, $v0, $zero
    addiu $s0, $sp, 0x40
    addu $a1, $s0, $zero
    jal BuildAxisAngleMatrix
     addu $a2, $s1, $zero
    addu $a0, $s0, $zero
    addu $a1, $s2, $zero
    jal MulMatrix0
     addu $a2, $s2, $zero
    addu $a0, $s0, $zero
    addu $a1, $s3, $zero
    jal ApplyMatrix
     addiu $a2, $sp, 0x34
    lh $v0, 0x4($s4)
    lw $v1, 0x34($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x34($sp)
    lh $v0, 0x6($s4)
    lw $v1, 0x38($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x38($sp)
    lh $v0, 0x8($s4)
    lw $v1, 0x3C($sp)
    addu $a0, $s2, $zero
    addu $v0, $v0, $v1
    sw $v0, 0x3C($sp)
    lh $v0, 0x14($s4)
    addiu $a1, $sp, 0x60
    sw $v0, 0x68($sp)
    sw $v0, 0x64($sp)
    jal ScaleMatrix
     sw $v0, 0x60($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s2, $zero
    jal CompMatrix
     addu $a2, $s2, $zero
    jal SetRotMatrix
     addu $a0, $s2, $zero
    jal SetTransMatrix
     addu $a0, $s2, $zero
    lui $a0, %hi(D_1F800000)
    lui $v0, %hi(despell_small_model)
    addiu $v0, $v0, %lo(despell_small_model)
    ori $a1, $zero, 0x8
    ori $a2, $zero, 0x80
    sw $v0, %lo(D_1F800000)($a0)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800004)
    sw $a1, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $a2, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v1, 0x2($s4)
    nop
    slti $v0, $v1, 0x8
    bne $v0, $zero, .L801B1934
     subu $v0, $a1, $v1
    lh $a1, 0x18($s4)
    nop
    addiu $v0, $a1, -0x8
    slt $v0, $v1, $v0
    bne $v0, $zero, .L801B1944
     addiu $v0, $v1, 0x8
    subu $v0, $v0, $a1
.L801B1934:
    sll $v0, $v0, 4
    subu $v0, $a2, $v0
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B1944:
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(despell_packet_pointer)
    lw $a3, %lo(despell_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s4)
    lh $a0, 0x18($s4)
    lui $at, %hi(despell_packet_pointer)
    sw $v0, %lo(despell_packet_pointer)($at)
    slt $v1, $v1, $a0
    bne $v1, $zero, .L801B1980
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B1980:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B19DC
     nop
    lh $v0, 0x18($s4)
    lh $v1, 0x2($s4)
    addiu $v0, $v0, -0x11
    slt $v1, $v1, $v0
    bne $v1, $zero, .L801B19CC
     nop
    lhu $v0, 0xC($s4)
    lhu $a0, 0xE($s4)
    lhu $v1, 0x12($s4)
    lhu $a1, 0x16($s4)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0xC($s4)
    sh $v1, 0x12($s4)
.L801B19CC:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B19DC:
    lw $ra, 0xB4($sp)
    lw $s4, 0xB0($sp)
    lw $s3, 0xAC($sp)
    lw $s2, 0xA8($sp)
    lw $s1, 0xA4($sp)
    lw $s0, 0xA0($sp)
    addiu $sp, $sp, 0xB8
    jr $ra
     nop

# @routine m_dethper 801B1A00 RunDeSpellSmallModels
# WHAT IT DOES: Starts the four small signs one after the other.
# HOW: A table holds the frame each starts in. All end in the same frame, so the later ones live shorter. Each stands a quarter further round.
# Entry: nothing; the running task holds place, distance, height and size. Exit: nothing.
.section .text.RunDeSpellSmallModels, "ax", @progbits
.globl RunDeSpellSmallModels
RunDeSpellSmallModels:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    bne $v0, $zero, .L801B1B64
     sw $s0, 0x18($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $s1
    lh $a0, 0x1A($s0)
    lh $v1, 0x2($s0)
    sll $v0, $a0, 1
    lui $at, %hi(despell_small_start_frames)
    addiu $at, $at, %lo(despell_small_start_frames)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    lui $s2, %hi(despell_small_start_frames)
    addiu $s2, $s2, %lo(despell_small_start_frames)
    bne $v1, $v0, .L801B1B3C
     slti $v0, $a0, 0x4
    beq $v0, $zero, .L801B1B50
     addiu $v0, $zero, -0x1
    lui $a0, %hi(DrawDeSpellSmallModel)
    addiu $a0, $a0, %lo(DrawDeSpellSmallModel)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $v0, $v0, $s1
    lwl $v1, 0x7($s0)
    lwr $v1, 0x4($s0)
    lwl $a0, 0xB($s0)
    lwr $a0, 0x8($s0)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    lhu $v1, 0x1A($s0)
    ori $a0, $zero, 0x80
    sh $a0, 0xE($v0)
    sll $v1, $v1, 10
    sh $v1, 0xC($v0)
    lhu $v1, 0x10($s0)
    nop
    sh $v1, 0x10($v0)
    lhu $v1, 0x12($s0)
    nop
    sll $v1, $v1, 16
    sra $a0, $v1, 17
    sra $v1, $v1, 18
    addu $a0, $a0, $v1
    sh $a0, 0x12($v0)
    lhu $v1, 0x14($s0)
    nop
    sh $v1, 0x14($v0)
    lhu $v1, 0x12($s0)
    nop
    sll $v1, $v1, 16
    sra $v1, $v1, 19
    sh $v1, 0x16($v0)
    lh $v1, 0x1A($s0)
    nop
    sll $v1, $v1, 1
    addu $v1, $v1, $s2
    lhu $a0, 0x0($v1)
    ori $v1, $zero, 0x32
    subu $v1, $v1, $a0
    sh $v1, 0x18($v0)
    lhu $v1, 0x1A($s0)
    nop
    sh $v1, 0x1A($v0)
    lhu $v0, 0x1A($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x1A($s0)
.L801B1B3C:
    lh $v0, 0x1A($s0)
    nop
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L801B1B54
     addiu $v0, $zero, -0x1
.L801B1B50:
    sh $v0, 0x0($s0)
.L801B1B54:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B1B64:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_dethper 801B1B80 StartDeSpellOnTarget
# WHAT IT DOES: Starts DeSpell on one target.
# HOW: Starts the large sign, the light and the task of the small signs at the target's middle, 224 further out than its body but not over 1266. The
#      pieces the sign will break into are made at once, in a set of their own for each target. The sound comes from the target's side.
# Entry: the target. Exit: the number of the next set of pieces.
.section .text.StartDeSpellOnTarget, "ax", @progbits
.globl StartDeSpellOnTarget
StartDeSpellOnTarget:
    addiu $sp, $sp, -0x28
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    lui $a0, %hi(RunDeSpellMain)
    addiu $a0, $a0, %lo(RunDeSpellMain)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s1, 0x14($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    addu $a0, $s2, $zero
    sll $v1, $s2, 1
    addu $v1, $v1, $s2
    sll $s0, $v1, 5
    subu $s0, $s0, $v1
    sll $s0, $s0, 3
    subu $s0, $s0, $s2
    sll $s0, $s0, 2
    sll $v0, $v0, 5
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    addu $s1, $v0, $s3
    addiu $s4, $s1, 0x4
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s4, $zero
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    addiu $v1, $v0, 0xE0
    slti $v0, $v1, 0x4F3
    bne $v0, $zero, .L801B1C20
     nop
    ori $v1, $zero, 0x4F2
.L801B1C20:
    lui $a1, %hi(despell_piece_set)
    lhu $a1, %lo(despell_piece_set)($a1)
    lui $a0, %hi(DrawDeSpellLight)
    addiu $a0, $a0, %lo(DrawDeSpellLight)
    sh $v1, 0x10($s1)
    lui $v1, %hi(despell_piece_set)
    lw $v1, %lo(despell_piece_set)($v1)
    ori $v0, $zero, 0x30
    sh $v0, 0xE($s1)
    ori $v0, $zero, 0x400
    sh $zero, 0xC($s1)
    sh $v0, 0x14($s1)
    sh $s2, 0x1A($s1)
    addiu $v1, $v1, 0x1
    sh $a1, 0x1C($s1)
    lui $at, %hi(despell_piece_set)
    sw $v1, %lo(despell_piece_set)($at)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s3
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lui $a0, %hi(RunDeSpellSmallModels)
    addiu $a0, $a0, %lo(RunDeSpellSmallModels)
    lhu $v1, 0x10($s1)
    ori $v0, $zero, 0xBDA
    sh $v0, 0x14($a2)
    jal StartEffectTask
     sh $v1, 0x10($a2)
    sll $v0, $v0, 5
    addu $a2, $v0, $s3
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lhu $v1, 0x10($s1)
    ori $v0, $zero, 0x1F4
    sh $v0, 0x12($a2)
    ori $v0, $zero, 0x435
    sh $v0, 0x14($a2)
    lui $v0, %hi(despell_model)
    addiu $v0, $v0, %lo(despell_model)
    sh $zero, 0x1A($a2)
    sh $v1, 0x10($a2)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    lh $v0, 0x1C($s1)
    nop
    lui $at, %hi(D_1F80002C)
    sw $v0, %lo(D_1F80002C)($at)
    jal BreakDeSpellModel
     lui $a0, 0x1F80
    jal GetSoundPan
     addu $a0, $s4, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x86
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_dethper 801B1D58 StartDeSpellOnTargets
# WHAT IT DOES: Starts the spell DeSpell.
# HOW: Starts the task of the packet buffer, loads the textures and has the spell started on each target, six frames apart.
# Entry: the targets as bits, the action. Exit: the packet buffer's task; the sets of pieces are counted from 0.
.section .text.StartDeSpellOnTargets, "ax", @progbits
.globl StartDeSpellOnTargets
StartDeSpellOnTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(DeSpellPacketBufferTask)
    addiu $a0, $a0, %lo(DeSpellPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(despell_textures)
    addiu $a0, $a0, %lo(despell_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $at, %hi(despell_packet_task)
    sw $v0, %lo(despell_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartDeSpellOnTarget)
    addiu $a3, $a3, %lo(StartDeSpellOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x6
    lui $at, %hi(despell_piece_set)
    sw $zero, %lo(despell_piece_set)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
