# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hvshot 801B0028 DrawBigShotBall
# WHAT IT DOES: Draws the ball that grows at the muzzle.
# HOW: The same model is drawn twice, solid and half clear, and the two turn against each other. The ball grows for 22 frames. In the last
#      one the screen goes white.
# Entry: nothing; the running task has the attacker in place.vy. Exit: nothing.
.section .text.DrawBigShotBall, "ax", @progbits
.globl DrawBigShotBall
DrawBigShotBall:
    addiu $sp, $sp, -0x78
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x74($sp)
    sw $s6, 0x70($sp)
    sw $s5, 0x6C($sp)
    sw $s4, 0x68($sp)
    sw $s3, 0x64($sp)
    sw $s2, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    addu $s5, $v0, $v1
    lh $s6, 0x2($s5)
    nop
    slti $v0, $s6, 0x16
    beq $v0, $zero, .L801B0200
     lui $v1, 0x2E8B
    ori $v1, $v1, 0xA2E9
    sll $v0, $s6, 3
    subu $v0, $v0, $s6
    sll $v0, $v0, 9
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 2
    subu $v1, $v1, $v0
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $v1, $v1, 0x200
    sw $v1, 0x18($sp)
    sw $v1, 0x14($sp)
    bne $v0, $zero, .L801B00E0
     sw $v1, 0x10($sp)
    lui $a0, %hi(D_801B52E8)
    addiu $a0, $a0, %lo(D_801B52E8)
    lui $a1, %hi(D_801B52F0)
    addiu $a1, $a1, %lo(D_801B52F0)
    lhu $v0, 0x0($a0)
    lhu $v1, 0x0($a1)
    addiu $v0, $v0, 0x280
    addiu $v1, $v1, -0x1C0
    sh $v0, 0x0($a0)
    sh $v1, 0x0($a1)
.L801B00E0:
    lui $a0, %hi(big_shot_ball_turn)
    addiu $a0, $a0, %lo(big_shot_ball_turn)
    lui $s0, %hi(big_shot_ball_matrix)
    addiu $s0, $s0, %lo(big_shot_ball_matrix)
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    addu $a0, $s0, $zero
    jal ScaleMatrix
     addiu $a1, $sp, 0x10
    addu $a1, $s0, $zero
    addiu $s1, $sp, 0x20
    addu $a2, $s1, $zero
    lh $a0, 0x6($s5)
    lui $s4, %hi(actorWeapons)
    addiu $s4, $s4, %lo(actorWeapons)
    sll $a0, $a0, 6
    jal CompMatrix
     addu $a0, $a0, $s4
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $s2, %hi(D_801B52D8)
    addiu $s2, $s2, %lo(D_801B52D8)
    addiu $s3, $s2, -0x4
    addu $a0, $s3, $zero
    lui $a3, %hi(big_shot_packet_pointer)
    lw $a3, %lo(big_shot_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    sw $zero, 0x0($s2)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $a0, %hi(big_shot_ball_light_turn)
    addiu $a0, $a0, %lo(big_shot_ball_light_turn)
    lui $at, %hi(big_shot_packet_pointer)
    sw $v0, %lo(big_shot_packet_pointer)($at)
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    addu $a0, $s0, $zero
    jal ScaleMatrix
     addiu $a1, $sp, 0x10
    addu $a1, $s0, $zero
    lh $a0, 0x6($s5)
    addu $a2, $s1, $zero
    sll $a0, $a0, 6
    jal CompMatrix
     addu $a0, $a0, $s4
    lui $a1, %hi(big_shot_ball_light_scale)
    addiu $a1, $a1, %lo(big_shot_ball_light_scale)
    jal ScaleMatrix
     addu $a0, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    addu $a0, $s3, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(big_shot_packet_pointer)
    lw $a3, %lo(big_shot_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $v0, $zero, 0x8
    sw $v0, 0x0($s2)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $at, %hi(big_shot_packet_pointer)
    sw $v0, %lo(big_shot_packet_pointer)($at)
    ori $v0, $zero, 0x15
    bne $s6, $v0, .L801B0208
     nop
    jal FadeScreenToWhite
     ori $a0, $zero, 0x1
.L801B0200:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B0208:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B022C
     nop
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
.L801B022C:
    lw $ra, 0x74($sp)
    lw $s6, 0x70($sp)
    lw $s5, 0x6C($sp)
    lw $s4, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_hvshot 801B0258 DrawBigShotChargeSpark
# WHAT IT DOES: Moves and draws one spark that flies to the muzzle.
# HOW: The spark gets bright over four frames and lasts eight.
# Entry: nothing; the running task is a ShotPiece. Exit: nothing.
.section .text.DrawBigShotChargeSpark, "ax", @progbits
.globl DrawBigShotChargeSpark
DrawBigShotChargeSpark:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a0, 0x2($s0)
    nop
    slti $v0, $a0, 0x4
    beq $v0, $zero, .L801B02C8
     nop
    sll $a0, $a0, 5
    lh $v0, 0x0($s0)
    lui $v1, %hi(big_shot_charge_spark_requests)
    addiu $v1, $v1, %lo(big_shot_charge_spark_requests)
    sll $v0, $v0, 4
    addu $v1, $v0, $v1
    sb $a0, 0xA($v1)
    sb $a0, 0x9($v1)
    lui $at, %hi(D_801B5310)
    addiu $at, $at, %lo(D_801B5310)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    j .L801B031C
     addiu $a0, $s0, 0x8
.L801B02C8:
    addiu $a0, $a0, -0x4
    slti $v0, $a0, 0x4
    beq $v0, $zero, .L801B0310
     ori $v0, $zero, 0x80
    lui $v1, %hi(big_shot_charge_spark_requests)
    addiu $v1, $v1, %lo(big_shot_charge_spark_requests)
    lh $a0, 0x0($s0)
    nop
    sll $a0, $a0, 4
    addu $v1, $a0, $v1
    sb $v0, 0xA($v1)
    sb $v0, 0x9($v1)
    lui $at, %hi(D_801B5310)
    addiu $at, $at, %lo(D_801B5310)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    j .L801B031C
     addiu $a0, $s0, 0x8
.L801B0310:
    addiu $v0, $zero, -0x1
    j .L801B03AC
     sh $v0, 0x0($s0)
.L801B031C:
    lh $a1, 0x18($s0)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    ori $a2, $zero, 0xC
    lui $v0, %hi(big_shot_charge_spark_requests)
    addiu $v0, $v0, %lo(big_shot_charge_spark_requests)
    lh $a0, 0x0($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(big_shot_packet_pointer)
    lw $a3, %lo(big_shot_packet_pointer)($a3)
    sll $a0, $a0, 4
    addu $a0, $a0, $v0
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(big_shot_packet_pointer)
    sw $v0, %lo(big_shot_packet_pointer)($at)
    bne $v1, $zero, .L801B03AC
     nop
    lhu $v0, 0x2($s0)
    lhu $v1, 0x8($s0)
    lhu $a0, 0x10($s0)
    lhu $a1, 0x14($s0)
    addiu $v0, $v0, 0x1
    addu $v1, $v1, $a0
    sh $v0, 0x2($s0)
    lhu $v0, 0xA($s0)
    lhu $a0, 0x12($s0)
    sh $v1, 0x8($s0)
    lhu $v1, 0xC($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0xA($s0)
    sh $v1, 0xC($s0)
.L801B03AC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_hvshot 801B03C0 DrawBigShotFragment
# WHAT IT DOES: Moves and draws one fragment of the hit.
# HOW: The fragment tumbles and falls faster by 10 each frame. It is solid for 14 frames, then half clear and darker for eight. It ends
#      sooner when it reaches the ground.
# Entry: nothing; the running task is a ShotPiece, and its record in the global table has the turn. Exit: nothing.
.section .text.DrawBigShotFragment, "ax", @progbits
.globl DrawBigShotFragment
DrawBigShotFragment:
    addiu $sp, $sp, -0x58
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0xE
    beq $v0, $zero, .L801B0438
     ori $v0, $zero, 0x80
    lui $v1, %hi(big_shot_fragment_requests)
    addiu $v1, $v1, %lo(big_shot_fragment_requests)
    lh $a0, 0x0($s1)
    nop
    sll $a0, $a0, 4
    addu $v1, $a0, $v1
    sb $v0, 0xA($v1)
    sb $v0, 0x9($v1)
    lui $at, %hi(D_801B5340)
    addiu $at, $at, %lo(D_801B5340)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    lh $v0, 0x0($s1)
    j .L801B0490
     ori $v1, $zero, 0x2C
.L801B0438:
    addiu $v1, $v1, -0xE
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B0660
     sll $v1, $v1, 7
    lh $v0, 0x0($s1)
    subu $v1, $zero, $v1
    sll $a1, $v0, 4
    lui $v0, %hi(big_shot_fragment_requests)
    addiu $v0, $v0, %lo(big_shot_fragment_requests)
    bgez $v1, .L801B0468
     addu $a0, $a1, $v0
    addiu $v1, $v1, 0x7
.L801B0468:
    sra $v0, $v1, 3
    addiu $v0, $v0, -0x80
    sb $v0, 0xA($a0)
    sb $v0, 0x9($a0)
    lui $at, %hi(D_801B5340)
    addiu $at, $at, %lo(D_801B5340)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
    lh $v0, 0x0($s1)
    ori $v1, $zero, 0x2E
.L801B0490:
    sll $v0, $v0, 4
    lui $at, %hi(D_801B5343)
    addiu $at, $at, %lo(D_801B5343)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    addiu $a1, $sp, 0x10
    lui $a0, %hi(current_effect_task)
    lh $a0, %lo(current_effect_task)($a0)
    lui $v0, %hi(big_shot_fragment_spins)
    addiu $v0, $v0, %lo(big_shot_fragment_spins)
    sll $a0, $a0, 4
    jal RotMatrixYXZ
     addu $a0, $a0, $v0
    addiu $a0, $sp, 0x10
    lh $v0, 0x18($s1)
    addiu $a1, $sp, 0x30
    sw $v0, 0x38($sp)
    sw $v0, 0x34($sp)
    jal ScaleMatrix
     sw $v0, 0x30($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x8
    addiu $a1, $sp, 0x24
    jal RotTrans
     addiu $a2, $sp, 0x40
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    ori $a2, $zero, 0xC
    lui $v0, %hi(big_shot_fragment_requests)
    addiu $v0, $v0, %lo(big_shot_fragment_requests)
    lh $a0, 0x0($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(big_shot_packet_pointer)
    lw $a3, %lo(big_shot_packet_pointer)($a3)
    sll $a0, $a0, 4
    addu $a0, $a0, $v0
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(big_shot_packet_pointer)
    sw $v0, %lo(big_shot_packet_pointer)($at)
    bne $v1, $zero, .L801B0668
     nop
    lhu $v0, 0x2($s1)
    lhu $v1, 0x8($s1)
    lhu $a0, 0x10($s1)
    lhu $a1, 0x14($s1)
    addiu $v0, $v0, 0x1
    addu $v1, $v1, $a0
    sh $v0, 0x2($s1)
    lhu $v0, 0xA($s1)
    lhu $a0, 0x12($s1)
    sh $v1, 0x8($s1)
    lhu $v1, 0xC($s1)
    addu $v0, $v0, $a0
    sh $v0, 0xA($s1)
    lhu $v0, 0x12($s1)
    addu $v1, $v1, $a1
    sh $v1, 0xC($s1)
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    addiu $v0, $v0, 0xA
    sll $v1, $v1, 4
    sh $v0, 0x12($s1)
    lui $at, %hi(big_shot_fragment_spins)
    addiu $at, $at, %lo(big_shot_fragment_spins)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801B53C0)
    addiu $at, $at, %lo(D_801B53C0)
    addu $at, $at, $v1
    lhu $a0, 0x0($at)
    lui $at, %hi(D_801B53C2)
    addiu $at, $at, %lo(D_801B53C2)
    addu $at, $at, $v1
    lhu $a1, 0x0($at)
    lui $at, %hi(D_801B53C4)
    addiu $at, $at, %lo(D_801B53C4)
    addu $at, $at, $v1
    lhu $a2, 0x0($at)
    addu $v0, $v0, $a0
    lui $at, %hi(big_shot_fragment_spins)
    addiu $at, $at, %lo(big_shot_fragment_spins)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801B53BA)
    addiu $at, $at, %lo(D_801B53BA)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801B53BC)
    addiu $at, $at, %lo(D_801B53BC)
    addu $at, $at, $v1
    lhu $a0, 0x0($at)
    addu $v0, $v0, $a1
    addu $a0, $a0, $a2
    lui $at, %hi(D_801B53BA)
    addiu $at, $at, %lo(D_801B53BA)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801B53BC)
    addiu $at, $at, %lo(D_801B53BC)
    addu $at, $at, $v1
    sh $a0, 0x0($at)
    lh $v0, 0xA($s1)
    nop
    blez $v0, .L801B0668
     nop
.L801B0660:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0668:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_hvshot 801B0680 DrawBigShotSpark
# WHAT IT DOES: Moves and draws one spark of the hit.
# HOW: The spark is bright for 14 frames and gets darker over eight. It ends sooner when it reaches the ground.
# Entry: nothing; the running task is a ShotPiece. Exit: nothing.
.section .text.DrawBigShotSpark, "ax", @progbits
.globl DrawBigShotSpark
DrawBigShotSpark:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0xE
    beq $v0, $zero, .L801B06F0
     ori $v0, $zero, 0x80
    lui $v1, %hi(big_shot_spark_requests)
    addiu $v1, $v1, %lo(big_shot_spark_requests)
    lh $a0, 0x0($s0)
    nop
    sll $a0, $a0, 4
    addu $v1, $a0, $v1
    sb $v0, 0xA($v1)
    sb $v0, 0x9($v1)
    lui $at, %hi(D_801B5370)
    addiu $at, $at, %lo(D_801B5370)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    j .L801B0744
     addiu $a0, $s0, 0x8
.L801B06F0:
    addiu $v1, $v1, -0xE
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B07DC
     sll $v1, $v1, 7
    lh $v0, 0x0($s0)
    subu $v1, $zero, $v1
    sll $a1, $v0, 4
    lui $v0, %hi(big_shot_spark_requests)
    addiu $v0, $v0, %lo(big_shot_spark_requests)
    bgez $v1, .L801B0720
     addu $a0, $a1, $v0
    addiu $v1, $v1, 0x7
.L801B0720:
    sra $v0, $v1, 3
    addiu $v0, $v0, -0x80
    sb $v0, 0xA($a0)
    sb $v0, 0x9($a0)
    lui $at, %hi(D_801B5370)
    addiu $at, $at, %lo(D_801B5370)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
    addiu $a0, $s0, 0x8
.L801B0744:
    lh $a1, 0x18($s0)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    ori $a2, $zero, 0xC
    lui $v0, %hi(big_shot_spark_requests)
    addiu $v0, $v0, %lo(big_shot_spark_requests)
    lh $a0, 0x0($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(big_shot_packet_pointer)
    lw $a3, %lo(big_shot_packet_pointer)($a3)
    sll $a0, $a0, 4
    addu $a0, $a0, $v0
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(big_shot_packet_pointer)
    sw $v0, %lo(big_shot_packet_pointer)($at)
    bne $v1, $zero, .L801B07E4
     nop
    lhu $v0, 0x2($s0)
    lhu $a0, 0x10($s0)
    lhu $v1, 0xA($s0)
    lhu $a1, 0x12($s0)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    lhu $v0, 0x8($s0)
    addu $v1, $v1, $a1
    sh $v1, 0xA($s0)
    lhu $v1, 0x14($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x8($s0)
    lhu $v0, 0xC($s0)
    lh $a0, 0xA($s0)
    addu $v0, $v0, $v1
    blez $a0, .L801B07E4
     sh $v0, 0xC($s0)
.L801B07DC:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B07E4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_hvshot 801B07F8 RunBigShot
# WHAT IT DOES: Runs Big Shot on one target frame by frame.
# HOW: Frame 0 starts the ball with the sound. Two sparks a frame gather at the muzzle in frames 0 to 13, each from a random direction.
#      Frame 22 brings the screen back from white, tells the battle of the hit, and throws 50 fragments and 30 sparks away from the
#      attacker. The task ends 22 frames later.
# Entry: nothing; the running task has the target in place.vx and the attacker in place.vy. Exit: nothing.
.section .text.RunBigShot, "ax", @progbits
.globl RunBigShot
RunBigShot:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x98
    sw $s1, 0x7C($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x90($sp)
    sw $s5, 0x8C($sp)
    sw $s4, 0x88($sp)
    sw $s3, 0x84($sp)
    sw $s2, 0x80($sp)
    sw $s0, 0x78($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0F60
     addu $s3, $v0, $s1
    lh $s0, 0x2($s3)
    nop
    bltz $s0, .L801B0F50
     slti $v0, $s0, 0x16
    beq $v0, $zero, .L801B0AB4
     nop
    bne $s0, $zero, .L801B08D0
     slti $v0, $s0, 0xE
    lui $a0, %hi(DrawBigShotBall)
    addiu $a0, $a0, %lo(DrawBigShotBall)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s3)
    addu $s1, $v0, $s1
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s3)
    nop
    sh $v0, 0x6($s1)
    lh $v1, 0x6($s3)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v0, %hi(D_80151A4C)
    addiu $v0, $v0, %lo(D_80151A4C)
    jal GetSoundPan
     addu $a0, $a0, $v0
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x28
    slti $v0, $s0, 0xE
.L801B08D0:
    beq $v0, $zero, .L801B0F50
     addiu $a2, $sp, 0x40
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $s2, $zero, $zero
    lh $a1, 0x6($s3)
    addiu $s0, $sp, 0x20
    lui $v0, %hi(actorWeapons)
    addiu $v0, $v0, %lo(actorWeapons)
    sll $a1, $a1, 6
    jal MakeMatrixRelative
     addu $a1, $a1, $v0
.L801B0900:
    lui $a0, %hi(DrawBigShotChargeSpark)
    addiu $a0, $a0, %lo(DrawBigShotChargeSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    sh $zero, 0x1A($sp)
    jal func_80042DA8
     sh $zero, 0x18($sp)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x3E8
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0x1C($sp)
    andi $v0, $v0, 0x3FF
    addiu $v0, $v0, -0x200
    jal func_80042DA8
     sh $v0, 0x10($sp)
    addiu $a0, $sp, 0x10
    addu $a1, $s0, $zero
    andi $v0, $v0, 0x3FF
    addiu $v0, $v0, -0x200
    sh $v0, 0x12($sp)
    jal RotMatrixYXZ
     sh $zero, 0x14($sp)
    addiu $a0, $sp, 0x40
    addu $a1, $s0, $zero
    addu $a2, $s0, $zero
    addiu $v0, $zero, -0xB4
    sw $v0, 0x3C($sp)
    sw $v0, 0x38($sp)
    jal CompMatrix
     sw $v0, 0x34($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $sp, 0x18
    addiu $a1, $sp, 0x60
    jal RotTrans
     addiu $a2, $sp, 0x70
    lhu $v0, 0x60($sp)
    nop
    sh $v0, 0x8($s1)
    lhu $v0, 0x64($sp)
    nop
    sh $v0, 0xA($s1)
    lhu $v0, 0x68($sp)
    nop
    sh $v0, 0xC($s1)
    lw $v1, 0x34($sp)
    lw $v0, 0x60($sp)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0A1C
     nop
    addiu $v0, $v0, 0x7
.L801B0A1C:
    sra $v0, $v0, 3
    sh $v0, 0x10($s1)
    lw $v1, 0x38($sp)
    lw $v0, 0x64($sp)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0A40
     nop
    addiu $v0, $v0, 0x7
.L801B0A40:
    sra $v0, $v0, 3
    sh $v0, 0x12($s1)
    lw $v1, 0x3C($sp)
    lw $v0, 0x68($sp)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0A64
     addiu $s2, $s2, 0x1
    addiu $v0, $v0, 0x7
.L801B0A64:
    sra $v0, $v0, 3
    jal func_80042DA8
     sh $v0, 0x14($s1)
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    ori $v1, $zero, 0x1000
    sh $v1, 0x18($s1)
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    sh $v0, 0x0($s1)
    slti $v0, $s2, 0x2
    beq $v0, $zero, .L801B0F50
     nop
    j .L801B0900
     nop
.L801B0AB4:
    addiu $s0, $s0, -0x16
    slti $v0, $s0, 0x7
    beq $v0, $zero, .L801B0F3C
     nop
    bne $s0, $zero, .L801B0F50
     nop
    jal FadeScreenFromWhite
     ori $a0, $zero, 0x2
    lh $a0, 0x4($s3)
    addu $s2, $zero, $zero
    addiu $s5, $sp, 0x20
    lui $s4, 0x1B4E
    jal ShowTargetHit
     ori $s4, $s4, 0x81B5
.L801B0AEC:
    lui $a0, %hi(DrawBigShotFragment)
    addiu $a0, $a0, %lo(DrawBigShotFragment)
    jal StartEffectTask
     addiu $s2, $s2, 0x1
    addu $s0, $v0, $zero
    sll $v1, $s0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    lh $a0, 0x4($s3)
    addu $s1, $v1, $v0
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
     addiu $a2, $s1, 0x8
    sh $zero, 0x1A($sp)
    jal func_80042DA8
     sh $zero, 0x18($sp)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v1, $zero, -0x64
    subu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0x1C($sp)
    andi $v0, $v0, 0x7FF
    addiu $v0, $v0, -0x400
    jal func_80042DA8
     sh $v0, 0x10($sp)
    addiu $a0, $sp, 0x10
    lh $a2, 0x6($s3)
    andi $v0, $v0, 0x7FF
    sll $a1, $a2, 1
    addu $a1, $a1, $a2
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a2
    sll $v1, $v1, 2
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    addu $a1, $s5, $zero
    sh $zero, 0x14($sp)
    addu $v1, $v1, $v0
    addiu $v1, $v1, 0x400
    jal RotMatrixYXZ
     sh $v1, 0x12($sp)
    addu $a0, $s5, $zero
    addiu $a1, $sp, 0x18
    jal ApplyMatrixSV
     addiu $a2, $s1, 0x10
    jal func_80042DA8
     sll $s0, $s0, 4
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 11
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x800
    jal func_80042DA8
     sh $v0, 0x18($s1)
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x0($s1)
    andi $v0, $v0, 0xFFF
    lui $at, %hi(big_shot_fragment_spins)
    addiu $at, $at, %lo(big_shot_fragment_spins)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal func_80042DA8
     nop
    andi $v0, $v0, 0xFFF
    lui $at, %hi(D_801B53BA)
    addiu $at, $at, %lo(D_801B53BA)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal func_80042DA8
     nop
    andi $v0, $v0, 0xFFF
    lui $at, %hi(D_801B53BC)
    addiu $at, $at, %lo(D_801B53BC)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal func_80042DA8
     nop
    mult $v0, $s4
    sra $a0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x32
    lui $at, %hi(D_801B53C0)
    addiu $at, $at, %lo(D_801B53C0)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal func_80042DA8
     nop
    mult $v0, $s4
    sra $a0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x32
    lui $at, %hi(D_801B53C2)
    addiu $at, $at, %lo(D_801B53C2)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal func_80042DA8
     nop
    mult $v0, $s4
    sra $a0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x32
    lui $at, %hi(D_801B53C4)
    addiu $at, $at, %lo(D_801B53C4)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    slti $v0, $s2, 0x32
    bne $v0, $zero, .L801B0AEC
     addu $s0, $s5, $zero
    addu $s2, $zero, $zero
.L801B0DA8:
    lui $a0, %hi(DrawBigShotSpark)
    addiu $a0, $a0, %lo(DrawBigShotSpark)
    jal StartEffectTask
     addiu $s2, $s2, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lh $a0, 0x4($s3)
    addu $s1, $v0, $v1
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
     addiu $a2, $s1, 0x8
    sh $zero, 0x1A($sp)
    jal func_80042DA8
     sh $zero, 0x18($sp)
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v1, $zero, -0x1F4
    subu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0x1C($sp)
    andi $v0, $v0, 0x7FF
    addiu $v0, $v0, -0x400
    jal func_80042DA8
     sh $v0, 0x10($sp)
    addiu $a0, $sp, 0x10
    lh $a2, 0x6($s3)
    andi $v0, $v0, 0x7FF
    sll $a1, $a2, 1
    addu $a1, $a1, $a2
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a2
    sll $v1, $v1, 2
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    addu $v1, $v1, $v0
    addiu $v1, $v1, 0x400
    jal RotMatrixYXZ
     sh $v1, 0x12($sp)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x18
    jal ApplyMatrixSV
     addiu $a2, $s1, 0x10
    jal func_80042DA8
     nop
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 11
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x800
    jal func_80042DA8
     sh $v0, 0x18($s1)
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    sh $v0, 0x0($s1)
    slti $v0, $s2, 0x1E
    beq $v0, $zero, .L801B0F50
     nop
    j .L801B0DA8
     nop
.L801B0F3C:
    addiu $s0, $s0, -0x7
    slti $v0, $s0, 0xF
    bne $v0, $zero, .L801B0F50
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0F50:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B0F60:
    lw $ra, 0x90($sp)
    lw $s5, 0x8C($sp)
    lw $s4, 0x88($sp)
    lw $s3, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x98
    jr $ra
     nop
