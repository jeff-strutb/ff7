# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_lamu 801B2870 DrawRamuhJudgmentBolt
# WHAT IT DOES: A task that draws one judgment bolt from the tip of the staff, with a spark at its end.
# HOW: Grows for two frames, stays for 38 and fades out in five. It goes slowly round the staff and is turned to the camera. The eight pictures
#      are in two animations of four.
# Entry: nothing; the running task has the turn. Exit: nothing.
.section .text.DrawRamuhJudgmentBolt, "ax", @progbits
.globl DrawRamuhJudgmentBolt
DrawRamuhJudgmentBolt:
    addiu $sp, $sp, -0x30
    sw $s2, 0x20($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x20
    sw $s3, 0x24($sp)
    lui $s3, 0x1F80
    ori $s3, $s3, 0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x2
    beq $v0, $zero, .L801B28EC
     lui $s0, %hi(D_1F80001C)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 11
    lui $at, %hi(D_1F800028)
    sw $v0, %lo(D_1F800028)($at)
    lui $at, %hi(D_1F800024)
    sw $v0, %lo(D_1F800024)($at)
    sw $v0, 0x0($s2)
    j .L801B2964
     ori $v0, $zero, 0x80
.L801B28EC:
    addiu $v1, $v1, -0x2
    slti $v0, $v1, 0x26
    beq $v0, $zero, .L801B2918
     ori $v0, $zero, 0x7000
    lui $at, %hi(D_1F800028)
    sw $v0, %lo(D_1F800028)($at)
    lui $at, %hi(D_1F800024)
    sw $v0, %lo(D_1F800024)($at)
    sw $v0, 0x0($s2)
    j .L801B2964
     ori $v0, $zero, 0x80
.L801B2918:
    addiu $v1, $v1, -0x26
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B2984
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    subu $v1, $zero, $v1
    mult $v1, $v0
    ori $v0, $zero, 0x7000
    sra $v1, $v1, 31
    lui $at, %hi(D_1F800028)
    sw $v0, %lo(D_1F800028)($at)
    lui $at, %hi(D_1F800024)
    sw $v0, %lo(D_1F800024)($at)
    sw $v0, 0x0($s2)
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x80
.L801B2964:
    lui $at, %hi(D_801E7D46)
    sb $v0, %lo(D_801E7D46)($at)
    lui $at, %hi(D_801E7D45)
    sb $v0, %lo(D_801E7D45)($at)
    lui $at, %hi(D_801E7D44)
    sb $v0, %lo(D_801E7D44)($at)
    j .L801B2990
     addiu $a0, $s1, 0xC
.L801B2984:
    addiu $v0, $zero, -0x1
    j .L801B2B18
     sh $v0, 0x0($s1)
.L801B2990:
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    lui $v0, %hi(ramuh_strike_place)
    lw $v0, %lo(ramuh_strike_place)($v0)
    nop
    lh $v1, 0x0($v0)
    lui $a0, %hi(ramuh_scene_matrix)
    addiu $a0, $a0, %lo(ramuh_scene_matrix)
    sw $v1, %lo(D_1F800014)($s0)
    lh $v1, 0x2($v0)
    addu $a1, $s0, $zero
    sw $v1, %lo(D_1F800018)($s0)
    lh $v0, 0x4($v0)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, %lo(D_1F80001C)($s0)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal OrthonormalizeFromSecondColumn
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    jal ScaleMatrix
     addu $a1, $s2, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lhu $v0, 0x2($s1)
    lui $a0, %hi(D_801E7D48)
    addiu $a0, $a0, %lo(D_801E7D48)
    andi $v1, $v0, 0x7
    addu $v0, $v1, $zero
    sh $v0, 0x0($a0)
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L801B2A44
     nop
    lui $v0, %hi(ramuh_judgment_bolt_animation_one)
    addiu $v0, $v0, %lo(ramuh_judgment_bolt_animation_one)
    lui $at, %hi(ramuh_judgment_bolt_request)
    sw $v0, %lo(ramuh_judgment_bolt_request)($at)
    j .L801B2A5C
     nop
.L801B2A44:
    lui $v0, %hi(ramuh_judgment_bolt_animation_other)
    addiu $v0, $v0, %lo(ramuh_judgment_bolt_animation_other)
    lui $at, %hi(ramuh_judgment_bolt_request)
    sw $v0, %lo(ramuh_judgment_bolt_request)($at)
    addiu $v0, $v1, -0x4
    sh $v0, 0x0($a0)
.L801B2A5C:
    lui $a0, %hi(ramuh_judgment_bolt_request)
    addiu $a0, $a0, %lo(ramuh_judgment_bolt_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawRamuhBoltFrame
     addiu $a1, $a1, 0x70
    addu $a0, $s3, $zero
    lui $s0, %hi(D_801E7D70)
    addiu $s0, $s0, %lo(D_801E7D70)
    addu $a1, $s0, $zero
    addiu $a2, $sp, 0x10
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    addiu $v0, $zero, -0x7C0
    sh $zero, 0x0($a0)
    sh $v0, 0x2($a0)
    jal RotTrans
     sh $zero, 0x4($a0)
    addiu $s0, $s0, -0x14
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(ramuh_judgment_spark_request)
    addiu $a0, $a0, %lo(ramuh_judgment_spark_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B2B18
     nop
    lhu $v1, 0x2($s1)
    lhu $v0, 0xE($s1)
    addiu $v1, $v1, 0x1
    addiu $v0, $v0, 0x50
    sh $v0, 0xE($s1)
    sh $v1, 0x2($s1)
.L801B2B18:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_lamu 801B2B38 StartRamuhJudgmentBolts
# WHAT IT DOES: A task that starts the eight judgment bolts.
# HOW: Even angles around the staff with a little chance in them, and a slope that is left to chance too.
# Entry: nothing. Exit: the tasks it starts; its own has ended.
.section .text.StartRamuhJudgmentBolts, "ax", @progbits
.globl StartRamuhJudgmentBolts
StartRamuhJudgmentBolts:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B2C20
     addu $s2, $v0, $v1
    addu $s1, $zero, $zero
.L801B2B74:
    lui $a0, %hi(DrawRamuhJudgmentBolt)
    addiu $a0, $a0, %lo(DrawRamuhJudgmentBolt)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    sh $zero, 0x8($s0)
    sh $zero, 0x6($s0)
    jal func_80042BE0
     sh $zero, 0x4($s0)
    lui $v1, 0x4BDA
    ori $v1, $v1, 0x12F7
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x600
    jal func_80042BE0
     sh $v0, 0xC($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B2BF4
     sll $a0, $s1, 9
    addiu $v0, $v1, 0xFF
.L801B2BF4:
    addiu $s1, $s1, 0x1
    sra $v0, $v0, 8
    sll $v0, $v0, 8
    subu $v0, $v1, $v0
    addu $v0, $a0, $v0
    sh $v0, 0xE($s0)
    slti $v0, $s1, 0x8
    bne $v0, $zero, .L801B2B74
     sh $zero, 0x10($s0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B2C20:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_lamu 801B2C3C DrawRamuhTargetShock
# WHAT IT DOES: A task that draws the shock on one target.
# HOW: Its animation runs round and round while the light goes down for 20 frames. A frame below 0 would show it in full light.
# Entry: nothing; the running task has the place. Exit: nothing.
.section .text.DrawRamuhTargetShock, "ax", @progbits
.globl DrawRamuhTargetShock
DrawRamuhTargetShock:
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
    bgez $v1, .L801B2C78
     slti $v0, $v1, 0x14
    j .L801B2CA4
     ori $v0, $zero, 0x80
.L801B2C78:
    beq $v0, $zero, .L801B2CC4
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    subu $v1, $zero, $v1
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x80
.L801B2CA4:
    lui $at, %hi(D_801E7D82)
    sb $v0, %lo(D_801E7D82)($at)
    lui $at, %hi(D_801E7D81)
    sb $v0, %lo(D_801E7D81)($at)
    lui $at, %hi(D_801E7D80)
    sb $v0, %lo(D_801E7D80)($at)
    j .L801B2CD0
     addiu $a0, $s0, 0x4
.L801B2CC4:
    addiu $v0, $zero, -0x1
    j .L801B2D6C
     sh $v0, 0x0($s0)
.L801B2CD0:
    ori $a1, $zero, 0x4000
    jal PlaceScaledBillboard
     addiu $a2, $zero, -0x1F4
    lh $v0, 0x2($s0)
    lui $v1, %hi(D_801D4018)
    lbu $v1, %lo(D_801D4018)($v1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B2CFC
     nop
    break 7
.L801B2CFC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B2D14
     lui $at, 0x8000
    bne $v0, $at, .L801B2D14
     nop
    break 6
.L801B2D14:
    mfhi $v1
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lui $v0, %hi(D_801E7D84)
    addiu $v0, $v0, %lo(D_801E7D84)
    addiu $a0, $v0, -0x8
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v1, 0x0($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B2D6C
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B2D6C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_lamu 801B2D80 DrawRamuhScreenSpark
# WHAT IT DOES: A task that draws one spark over the picture, not in the battle's space.
# HOW: Through a matrix that only has its size and its place before the camera. It runs through its animation once, behind all else.
# Entry: nothing; the running task has the place and the size. Exit: nothing.
.section .text.DrawRamuhScreenSpark, "ax", @progbits
.globl DrawRamuhScreenSpark
DrawRamuhScreenSpark:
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
    lhu $v0, 0x1C($s1)
    lui $s0, %hi(ramuh_screen_spark_matrix)
    addiu $s0, $s0, %lo(ramuh_screen_spark_matrix)
    lui $at, %hi(D_801E7D9C)
    sh $v0, %lo(D_801E7D9C)($at)
    sh $v0, 0x0($s0)
    lh $v0, 0x4($s1)
    nop
    lui $at, %hi(D_801E7DA8)
    sw $v0, %lo(D_801E7DA8)($at)
    lh $v0, 0x6($s1)
    nop
    lui $at, %hi(D_801E7DAC)
    sw $v0, %lo(D_801E7DAC)($at)
    lh $v0, 0x8($s1)
    nop
    lui $at, %hi(D_801E7DB0)
    sw $v0, %lo(D_801E7DB0)($at)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(D_801E7D90)
    addiu $v0, $v0, %lo(D_801E7D90)
    addiu $a0, $v0, -0x8
    addu $a2, $zero, $zero
    lhu $v1, 0x2($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x4084
    jal DrawEffectSpriteFrame
     sh $v1, 0x0($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B2E78
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801D42CC)
    lbu $v1, %lo(D_801D42CC)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B2E78
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B2E78:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_lamu 801B2E90 StartRamuhScreenSparks
# WHAT IT DOES: A task that puts sparks all over the picture for 45 frames.
# HOW: Two in each frame. Place and size are left to chance.
# Entry: nothing. Exit: the tasks it starts.
.section .text.StartRamuhScreenSparks, "ax", @progbits
.globl StartRamuhScreenSparks
StartRamuhScreenSparks:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B2FD4
     addu $s2, $v0, $v1
    addu $s1, $zero, $zero
.L801B2ECC:
    lui $a0, %hi(DrawRamuhScreenSpark)
    addiu $a0, $a0, %lo(DrawRamuhScreenSpark)
    jal StartEffectTask
     addiu $s1, $s1, 0x1
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal func_80042BE0
     addu $s0, $s0, $v0
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x500
    jal func_80042BE0
     sh $v0, 0x4($s0)
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    ori $v1, $zero, 0x1000
    sra $a0, $v0, 31
    sh $v1, 0x8($s0)
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 10
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 7
    subu $v0, $v0, $a0
    addiu $v0, $v0, -0x3C0
    jal func_80042BE0
     sh $v0, 0x6($s0)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 10
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x400
    sh $v0, 0x1C($s0)
    slti $v0, $s1, 0x2
    bne $v0, $zero, .L801B2ECC
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2D
    bne $v0, $zero, .L801B2FD4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B2FD4:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
