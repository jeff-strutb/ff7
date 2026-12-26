# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_oil 801B008C DrawOilSplash
# WHAT IT DOES: Draws one splash of oil at the target until its animation ends.
# HOW: A sprite that faces the camera; the kind 0 is smaller than the others. It is only drawn in front of the camera. Before that a command for
#      the way of mixing is put behind what the order has at a quarter of its depth: the entry itself is handed on, not its address.
# Entry: nothing; the running draw task has the place, the kind in stepD and counts the frames. Exit: the packet pointer moves on.
.section .text.DrawOilSplash, "ax", @progbits
.globl DrawOilSplash
DrawOilSplash:
    addiu $sp, $sp, -0x28
    ori $a1, $zero, 0x2000
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x1A($s0)
    nop
    bne $v0, $zero, .L801B00D0
     addiu $a0, $s0, 0x4
    ori $a1, $zero, 0x1800
.L801B00D0:
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $a0, %hi(D_801D4710)
    addiu $a0, $a0, %lo(D_801D4710)
    lhu $v1, 0x2($s0)
    addu $a2, $v0, $zero
    sh $v1, 0x0($a0)
    lh $v1, 0x1A($s0)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L801B0100
     ori $a1, $zero, 0x60
    ori $a1, $zero, 0x40
.L801B0100:
    lui $at, %hi(D_801D470E)
    sb $a1, %lo(D_801D470E)($at)
    lui $at, %hi(D_801D470D)
    sb $a1, %lo(D_801D470D)($at)
    lui $at, %hi(D_801D470C)
    sb $a1, %lo(D_801D470C)($at)
    lh $v0, 0x1A($s0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(oil_splash_animations)
    addiu $at, $at, %lo(oil_splash_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    sw $v0, -0x8($a0)
    lw $v0, 0x1C($a2)
    lui $s1, %hi(oil_splash_animations)
    addiu $s1, $s1, %lo(oil_splash_animations)
    blez $v0, .L801B0198
     addiu $s2, $a0, -0x8
    sra $v0, $v0, 4
    lui $v1, %hi(battle_frame)
    lw $v1, %lo(battle_frame)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $a0, 0x70($v0)
    jal ChangeTexturePage
     ori $a1, $zero, 0x20
    addu $a0, $s2, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B0198:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B01E0
     nop
    lhu $v0, 0x2($s0)
    lh $v1, 0x1A($s0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sh $v0, 0x2($s0)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B01E0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B01E0:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_oil 801B03B4 DrawOilPuddle
# WHAT IT DOES: Draws the puddle of oil under the target for 20 frames.
# HOW: A model with eight shapes, one after another, two and a half times as large as it is made. It gets clearer or darker by a count that goes
#      up in the first eight frames and down in the last ones.
# Entry: nothing; the running task has the place and counts the frames. Exit: the effect's packet pointer moves on.
.section .text.DrawOilPuddle, "ax", @progbits
.globl DrawOilPuddle
DrawOilPuddle:
    addiu $sp, $sp, -0x80
    addiu $a0, $sp, 0x48
    sw $s0, 0x70($sp)
    addiu $s0, $sp, 0x50
    addu $a1, $s0, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    ori $v0, $zero, 0x400
    sh $v0, 0x48($sp)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x78($sp)
    sw $s1, 0x74($sp)
    sh $zero, 0x4C($sp)
    sh $zero, 0x4A($sp)
    sll $v1, $v1, 5
    jal RotMatrixYXZ
     addu $s1, $v1, $v0
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x30
    ori $v0, $zero, 0x2800
    sw $v0, 0x38($sp)
    sw $v0, 0x34($sp)
    jal ScaleMatrix
     sw $v0, 0x30($sp)
    lh $v0, 0x4($s1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x64($sp)
    lh $v0, 0x6($s1)
    addu $a1, $s0, $zero
    sw $v0, 0x68($sp)
    lh $v0, 0x8($s1)
    addiu $a2, $sp, 0x10
    jal CompMatrix
     sw $v0, 0x6C($sp)
    lh $v1, 0x2($s1)
    lui $s0, %hi(oil_puddle_request)
    addiu $s0, $s0, %lo(oil_puddle_request)
    bgez $v1, .L801B045C
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x7
.L801B045C:
    sra $v0, $v0, 3
    sll $v0, $v0, 3
    subu $v0, $v1, $v0
    sll $v0, $v0, 16
    sra $v0, $v0, 14
    lui $at, %hi(oil_puddle_models)
    addiu $at, $at, %lo(oil_puddle_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    lui $v1, %hi(oil_puddle_fade)
    lh $v1, %lo(oil_puddle_fade)($v1)
    sw $v0, 0x0($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_801D4752)
    sh $v0, %lo(D_801D4752)($at)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(oil_packets)
    lw $a3, %lo(oil_packets)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(oil_packets)
    sw $v0, %lo(oil_packets)($at)
    bne $v1, $zero, .L801B0564
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L801B0514
     nop
    lui $v0, %hi(oil_puddle_fade)
    lhu $v0, %lo(oil_puddle_fade)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(oil_puddle_fade)
    sh $v0, %lo(oil_puddle_fade)($at)
.L801B0514:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0xD
    bne $v0, $zero, .L801B0540
     ori $v1, $zero, 0x14
    lui $v0, %hi(oil_puddle_fade)
    lhu $v0, %lo(oil_puddle_fade)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(oil_puddle_fade)
    sh $v0, %lo(oil_puddle_fade)($at)
.L801B0540:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0564
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0564:
    lw $ra, 0x78($sp)
    lw $s1, 0x74($sp)
    lw $s0, 0x70($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @routine m_oil 801B057C RunOilEffect
# WHAT IT DOES: The timetable of the attack on one target.
# HOW: The jet starts at once, with its direction, its length and the turn round the upright axis worked out from the two places. The puddle and
#      its sound come at frame 15, the battle hears of the hit at 40, and in the frames 5 to 8 three splashes start in each, two of them spread
#      twice as wide as the third.
# Entry: nothing; the running task has the attacker's middle as its place, the target's middle in step and the target. Exit: the tasks it starts.
.section .text.RunOilEffect, "ax", @progbits
.globl RunOilEffect
RunOilEffect:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x58
    sw $s0, 0x40($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B09E0
     addu $s2, $v0, $s0
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B06D8
     nop
    lui $a0, %hi(DrawOilJet)
    addiu $a0, $a0, %lo(DrawOilJet)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    lh $v1, 0xC($s2)
    lh $a0, 0x4($s2)
    lh $v0, 0x10($s2)
    lh $a1, 0x8($s2)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    sh $v0, 0x14($s1)
    lhu $v0, 0x4($s2)
    nop
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($s1)
    lhu $v0, 0xC($s2)
    lhu $v1, 0x4($s2)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xC($s1)
    sh $v0, 0x18($sp)
    lhu $v0, 0xE($s2)
    lhu $v1, 0x6($s2)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xE($s1)
    sh $v0, 0x1A($sp)
    lhu $v1, 0x10($s2)
    lhu $v0, 0x8($s2)
    nop
    subu $v1, $v1, $v0
    addu $a0, $v1, $zero
    sh $a0, 0x10($s1)
    lh $v0, 0x18($sp)
    nop
    mult $v0, $v0
    mflo $a1
    lh $v0, 0x1A($sp)
    nop
    mult $v0, $v0
    mflo $v0
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    mult $v1, $v1
    sh $a0, 0x1C($sp)
    addu $a1, $a1, $v0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    lui $v1, 0x5D9F
    ori $v1, $v1, 0x7391
    sll $v0, $v0, 16
    sra $v0, $v0, 4
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 10
    subu $v1, $v1, $v0
    sh $v1, 0x18($s1)
.L801B06D8:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0xF
    bne $v1, $v0, .L801B072C
     ori $v0, $zero, 0x28
    lui $a0, %hi(DrawOilPuddle)
    addiu $a0, $a0, %lo(DrawOilPuddle)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0xC($s2)
    addu $s1, $v0, $s0
    sh $zero, 0x6($s1)
    sh $v1, 0x4($s1)
    lhu $v0, 0x10($s2)
    ori $a0, $zero, 0xA
    sh $v0, 0x8($s1)
    lh $a1, 0x1C($s2)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x28
.L801B072C:
    bne $v1, $v0, .L801B0740
     nop
    lh $a0, 0x1C($s2)
    jal ShowTargetHit
     nop
.L801B0740:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x5
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L801B09BC
     lui $s0, 0x1B4E
    addu $s3, $zero, $zero
    ori $s0, $s0, 0x81B5
.L801B0760:
    lui $a0, %hi(DrawOilSplash)
    addiu $a0, $a0, %lo(DrawOilSplash)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $s4, %hi(drawTasks)
    addiu $s4, $s4, %lo(drawTasks)
    lh $a0, 0x1C($s2)
    addu $s1, $v0, $s4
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
     addiu $a2, $s1, 0x4
    jal func_80042DA8
     nop
    mult $v0, $s0
    lhu $a1, 0x4($s1)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x258
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x4($s1)
    mult $v0, $s0
    lhu $a1, 0x6($s1)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x258
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x6($s1)
    mult $v0, $s0
    addiu $a1, $s3, 0x1
    addu $s3, $a1, $zero
    sra $a0, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    lhu $a2, 0x8($s1)
    slti $a1, $a1, 0x2
    sh $zero, 0x1A($s1)
    addiu $a2, $a2, -0x258
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a2, $a2, $v0
    bne $a1, $zero, .L801B0760
     sh $a2, 0x8($s1)
    lui $a0, %hi(DrawOilSplash)
    addiu $a0, $a0, %lo(DrawOilSplash)
    jal StartDrawTask
     lui $s0, 0x1B4E
    sll $v0, $v0, 5
    addu $s1, $v0, $s4
    addiu $a2, $s1, 0x4
    lh $a0, 0x1C($s2)
    nop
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
     ori $s0, $s0, 0x81B5
    jal func_80042DA8
     nop
    mult $v0, $s0
    lhu $a1, 0x4($s1)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x12C
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x4($s1)
    mult $v0, $s0
    lhu $a1, 0x6($s1)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x12C
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x6($s1)
    mult $v0, $s0
    ori $v1, $zero, 0x1
    lhu $a1, 0x8($s1)
    sra $a0, $v0, 31
    sh $v1, 0x1A($s1)
    addiu $a1, $a1, -0x12C
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    sh $a1, 0x8($s1)
.L801B09BC:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x32
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B09E0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B09E0:
    lw $ra, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_oil 801B0AC4 StartOilOnTargets
# WHAT IT DOES: Starts the attack Oil on all its targets.
# HOW: The targets follow each other by four frames.
# Entry: the targets as a set of bits, the attacker. Exit: nothing.
.section .text.StartOilOnTargets, "ax", @progbits
.globl StartOilOnTargets
StartOilOnTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(OilPacketBufferTask)
    addiu $a0, $a0, %lo(OilPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(oil_textures)
    addiu $a0, $a0, %lo(oil_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartOilOnTarget)
    addiu $a3, $a3, %lo(StartOilOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0xD5
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
