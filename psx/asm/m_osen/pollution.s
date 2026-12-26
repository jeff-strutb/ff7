# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_osen 801B008C DrawPollutionExplosion
# WHAT IT DOES: Draws one explosion at a target until its animation ends.
# HOW: A sprite that faces the camera, only drawn in front of it. Before that a command for the way of mixing is put behind what the order has at
#      a quarter of its depth: the entry itself is handed on, not its address.
# Entry: nothing; the running task has the place and counts the frames. Exit: the effect's packet pointer moves on.
.section .text.DrawPollutionExplosion, "ax", @progbits
.globl DrawPollutionExplosion
DrawPollutionExplosion:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x2000
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lw $v0, 0x1C($v0)
    nop
    blez $v0, .L801B0124
     sra $v0, $v0, 4
    lui $v1, %hi(battle_frame)
    lw $v1, %lo(battle_frame)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $a0, 0x70($v0)
    jal ChangeTexturePage
     ori $a1, $zero, 0x20
    lui $v1, %hi(D_801D2CD8)
    addiu $v1, $v1, %lo(D_801D2CD8)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(pollution_packets)
    lw $a3, %lo(pollution_packets)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $at, %hi(pollution_packets)
    sw $v0, %lo(pollution_packets)($at)
.L801B0124:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0160
     nop
    lhu $v0, 0x2($s0)
    lui $v1, %hi(pollution_explosion_frames)
    lw $v1, %lo(pollution_explosion_frames)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0160
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0160:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_osen 801B0174 DrawPollutionSpark
# WHAT IT DOES: Draws one spark at a target until its animation ends.
# HOW: A sprite that faces the camera and does not move.
# Entry: nothing; the running draw task has the place and counts the frames. Exit: the packet pointer moves on.
.section .text.DrawPollutionSpark, "ax", @progbits
.globl DrawPollutionSpark
DrawPollutionSpark:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x1000
    addu $a2, $zero, $zero
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801D2CE4)
    addiu $v1, $v1, %lo(D_801D2CE4)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0218
     nop
    lhu $v0, 0x2($s0)
    lui $v1, %hi(pollution_spark_frames)
    lw $v1, %lo(pollution_spark_frames)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0218
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0218:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_osen 801B02DC DrawPollutionScreenPicture
# WHAT IT DOES: Draws a picture that turns in front of the whole view, for 60 frames.
# HOW: It lies in the camera's space and turns by 16 in every frame. It gets brighter for 16 frames and darker in the last 15.
# Entry: nothing; the running task has the place and the turn and counts the frames. Exit: the effect's packet pointer moves on.
.section .text.DrawPollutionScreenPicture, "ax", @progbits
.globl DrawPollutionScreenPicture
DrawPollutionScreenPicture:
    addiu $sp, $sp, -0x18
    ori $a2, $zero, 0x1000
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    addiu $a0, $s0, 0x4
    jal PlacePollutionScreenPicture
     addiu $a1, $s0, 0xC
    lui $t0, %hi(D_801D2CEC)
    addiu $t0, $t0, %lo(D_801D2CEC)
    addiu $a0, $t0, -0x4
    ori $a2, $zero, 0xC
    lui $v1, %hi(pollution_screen_light)
    lh $v1, %lo(pollution_screen_light)($v1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(pollution_packets)
    lw $a3, %lo(pollution_packets)($a3)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addiu $a1, $a1, 0x70
    lui $at, %hi(D_801D2CEE)
    sb $v0, %lo(D_801D2CEE)($at)
    lui $at, %hi(D_801D2CED)
    sb $v0, %lo(D_801D2CED)($at)
    jal DrawEffectSpriteFrame
     sb $v0, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(pollution_packets)
    sw $v0, %lo(pollution_packets)($at)
    bne $v1, $zero, .L801B03F8
     nop
    lhu $v0, 0x10($s0)
    lh $v1, 0x2($s0)
    addiu $v0, $v0, 0x10
    slti $v1, $v1, 0x10
    beq $v1, $zero, .L801B03A8
     sh $v0, 0x10($s0)
    lui $v0, %hi(pollution_screen_light)
    lhu $v0, %lo(pollution_screen_light)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(pollution_screen_light)
    sh $v0, %lo(pollution_screen_light)($at)
.L801B03A8:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x2D
    bne $v0, $zero, .L801B03D4
     ori $v1, $zero, 0x3C
    lui $v0, %hi(pollution_screen_light)
    lhu $v0, %lo(pollution_screen_light)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(pollution_screen_light)
    sh $v0, %lo(pollution_screen_light)($at)
.L801B03D4:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B03F8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B03F8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_osen 801B040C DrawPollutionRibbon
# WHAT IT DOES: Draws a ribbon that waves to the sides, in eight pieces from top to bottom.
# HOW: A sine gives the place of each edge. The pieces show the right half of a texture one below the other. The matrix has to be set before.
# Entry: how far the ribbon goes to the side, the angle of its first edge, what each edge adds to it, the brightness. Exit: the effect's packet
#        pointer moves on.
.section .text.DrawPollutionRibbon, "ax", @progbits
.globl DrawPollutionRibbon
DrawPollutionRibbon:
    addiu $sp, $sp, -0xA0
    sw $s2, 0x80($sp)
    addu $s2, $a0, $zero
    sw $s0, 0x78($sp)
    addu $s0, $a1, $zero
    sw $s1, 0x7C($sp)
    addu $s1, $a2, $zero
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x2
    ori $a2, $zero, 0x380
    sll $t1, $a3, 16
    addu $a3, $zero, $zero
    sra $t1, $t1, 16
    sll $t0, $t1, 16
    sll $v0, $t1, 8
    lui $v1, 0x2E00
    or $v0, $v0, $v1
    or $t0, $t0, $v0
    or $t0, $t0, $t1
    sw $ra, 0x9C($sp)
    sw $fp, 0x98($sp)
    sw $s7, 0x94($sp)
    sw $s6, 0x90($sp)
    sw $s5, 0x8C($sp)
    sw $s4, 0x88($sp)
    sw $s3, 0x84($sp)
    jal GetTPage
     sw $t0, 0x60($sp)
    ori $a0, $zero, 0x80
    ori $a1, $zero, 0x1E3
    jal GetClut
     sh $v0, 0x58($sp)
    addu $s7, $zero, $zero
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    sll $s1, $s1, 16
    sra $s1, $s1, 16
    sll $s2, $s2, 16
    lui $s4, %hi(pollution_packets)
    lw $s4, %lo(pollution_packets)($s4)
    sra $fp, $s2, 16
    sh $v0, 0x50($sp)
    sw $s0, 0x68($sp)
    sw $s1, 0x70($sp)
    addiu $s3, $s4, 0xE
.L801B04C0:
    sll $s0, $s7, 16
    lw $t4, 0x70($sp)
    sra $s0, $s0, 16
    mult $s0, $t4
    lw $t4, 0x68($sp)
    mflo $a0
    jal rsin
     addu $a0, $t4, $a0
    mult $v0, $fp
    mflo $s1
    lw $t4, 0x70($sp)
    addiu $s2, $s0, 0x1
    mult $s2, $t4
    sra $s1, $s1, 12
    lw $t4, 0x68($sp)
    mflo $a0
    jal rsin
     addu $a0, $t4, $a0
    mult $v0, $fp
    sll $v0, $s0, 7
    subu $s5, $v0, $s0
    addu $a0, $s5, $zero
    addiu $t3, $s1, -0x3F
    addiu $s1, $s1, 0x3F
    sh $t3, 0x28($sp)
    sh $s1, 0x30($sp)
    mflo $v0
    sra $v0, $v0, 12
    addiu $t1, $v0, -0x3F
    addiu $t2, $v0, 0x3F
    sh $t1, 0x38($sp)
    bgez $s5, .L801B0548
     sh $t2, 0x40($sp)
    addiu $a0, $s5, 0x7
.L801B0548:
    sll $v0, $s2, 7
    subu $s0, $v0, $s2
    addu $v1, $s0, $zero
    sra $s6, $a0, 3
    addiu $t0, $s6, -0x3F
    addu $v0, $t0, $zero
    sh $v0, 0x32($sp)
    bgez $s0, .L801B0570
     sh $v0, 0x2A($sp)
    addiu $v1, $s0, 0x7
.L801B0570:
    addiu $a0, $sp, 0x28
    addiu $a1, $sp, 0x30
    addiu $a2, $sp, 0x38
    addiu $a3, $sp, 0x40
    sra $s2, $v1, 3
    addiu $v1, $s2, -0x3F
    addu $v0, $v1, $zero
    sh $v0, 0x42($sp)
    sh $v0, 0x3A($sp)
    sll $v0, $t3, 3
    sh $v0, 0x28($sp)
    sll $v0, $s1, 3
    sh $v0, 0x30($sp)
    sll $v0, $t1, 3
    sh $v0, 0x38($sp)
    sll $v0, $t2, 3
    sh $v0, 0x40($sp)
    sll $v0, $t0, 3
    sll $v1, $v1, 3
    sh $v0, 0x2A($sp)
    sh $v0, 0x32($sp)
    addiu $v0, $s4, 0x8
    sh $v1, 0x3A($sp)
    sh $v1, 0x42($sp)
    sh $zero, 0x44($sp)
    sh $zero, 0x3C($sp)
    sh $zero, 0x34($sp)
    sh $zero, 0x2C($sp)
    sw $v0, 0x10($sp)
    addiu $v0, $s4, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s4, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s4, 0x20
    sw $v0, 0x1C($sp)
    addiu $v0, $sp, 0x48
    sw $v0, 0x20($sp)
    addiu $v0, $sp, 0x4C
    jal RotTransPers4
     sw $v0, 0x24($sp)
    addu $a0, $v0, $zero
    blez $a0, .L801B06C4
     addiu $v0, $s7, 0x1
    lui $v0, 0x900
    sw $v0, 0x0($s4)
    lw $t4, 0x60($sp)
    ori $v0, $zero, 0x80
    sb $v0, 0xE($s3)
    sb $v0, -0x2($s3)
    ori $v0, $zero, 0xFF
    sb $v0, 0x16($s3)
    sb $v0, 0x6($s3)
    sw $t4, -0xA($s3)
    addu $v0, $s6, $zero
    sb $v0, 0x7($s3)
    sb $v0, -0x1($s3)
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    addu $v0, $s2, $zero
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    sb $v0, 0x17($s3)
    sb $v0, 0xF($s3)
    lhu $t4, 0x58($sp)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lui $a2, 0xFF00
    sh $t4, 0x8($s3)
    lhu $t4, 0x50($sp)
    addu $a0, $a0, $v0
    sh $t4, 0x0($s3)
    addiu $s3, $s3, 0x28
    lw $v1, 0x0($s4)
    lw $v0, 0x70($a0)
    and $v1, $v1, $a2
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    and $a1, $s4, $a1
    sw $v1, 0x0($s4)
    lw $v0, 0x70($a0)
    addiu $s4, $s4, 0x28
    and $v0, $v0, $a2
    or $v0, $v0, $a1
    sw $v0, 0x70($a0)
    addiu $v0, $s7, 0x1
.L801B06C4:
    addu $s7, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L801B04C0
     nop
    lui $at, %hi(pollution_packets)
    sw $s4, %lo(pollution_packets)($at)
    lw $ra, 0x9C($sp)
    lw $fp, 0x98($sp)
    lw $s7, 0x94($sp)
    lw $s6, 0x90($sp)
    lw $s5, 0x8C($sp)
    lw $s4, 0x88($sp)
    lw $s3, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0xA0
    jr $ra
     nop

# @routine m_osen 801B0718 DrawPollutionSlime
# WHAT IT DOES: Draws one drop of slime on its way to the targets, for 35 frames.
# HOW: A waving ribbon and an animated sprite at the same place, that goes dark in the last eight frames.
# Entry: nothing; the running task has the place, the step and the ribbon's angle in stepD, and counts the frames. Exit: the effect's packet
#        pointer moves on.
.section .text.DrawPollutionSlime, "ax", @progbits
.globl DrawPollutionSlime
DrawPollutionSlime:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x1B
    bne $v0, $zero, .L801B0764
     ori $s1, $zero, 0x8
    ori $v0, $zero, 0x23
    subu $s1, $v0, $v1
.L801B0764:
    addiu $s2, $s0, 0x4
    addu $a0, $s2, $zero
    ori $a1, $zero, 0x1800
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lw $v0, 0x1C($v0)
    nop
    blez $v0, .L801B07BC
     sra $v0, $v0, 4
    lui $v1, %hi(battle_frame)
    lw $v1, %lo(battle_frame)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $a0, 0x70($v0)
    jal ChangeTexturePage
     ori $a1, $zero, 0x20
    ori $a0, $zero, 0x8
    ori $a2, $zero, 0x320
    sll $a3, $s1, 18
    lh $a1, 0x1A($s0)
    jal DrawPollutionRibbon
     sra $a3, $a3, 16
.L801B07BC:
    addu $a0, $s2, $zero
    ori $a1, $zero, 0x1800
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lh $v0, 0x2($s0)
    lui $v1, %hi(D_801D2A0C)
    lw $v1, %lo(D_801D2A0C)($v1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B07EC
     nop
    break 7
.L801B07EC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0804
     lui $at, 0x8000
    bne $v0, $at, .L801B0804
     nop
    break 6
.L801B0804:
    mfhi $t0
    ori $a2, $zero, 0xC
    lui $a3, %hi(pollution_packets)
    lw $a3, %lo(pollution_packets)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sll $v0, $s1, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(D_801D2D00)
    addiu $v0, $v0, %lo(D_801D2D00)
    addiu $a0, $v0, -0x8
    addiu $a1, $a1, 0x70
    lui $at, %hi(D_801D2CFE)
    sb $v1, %lo(D_801D2CFE)($at)
    lui $at, %hi(D_801D2CFD)
    sb $v1, %lo(D_801D2CFD)($at)
    lui $at, %hi(D_801D2CFC)
    sb $v1, %lo(D_801D2CFC)($at)
    jal DrawEffectSpriteFrame
     sh $t0, 0x0($v0)
    lui $at, %hi(pollution_packets)
    sw $v0, %lo(pollution_packets)($at)
    lhu $v0, 0x1A($s0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $v0, $v0, 0x100
    bne $v1, $zero, .L801B08D4
     sh $v0, 0x1A($s0)
    lhu $v0, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0x8($s0)
    lhu $a0, 0x10($s0)
    sh $v0, 0x4($s0)
    lhu $v0, 0x2($s0)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x8($s0)
    ori $v1, $zero, 0x23
    bne $v0, $v1, .L801B08D4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B08D4:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_osen 801B08F0 DrawPollutionBackdrop
# WHAT IT DOES: Draws a model far in front of the camera behind the explosions, for 50 frames.
# HOW: It lies in the camera's space, turns and grows upwards. The middle of the view is put to (160, 100) for it and back again. A count that
#      goes up in the first eight frames and down in the last seven gives its fade.
# Entry: nothing; the running task counts the frames. Exit: the effect's packet pointer moves on.
.section .text.DrawPollutionBackdrop, "ax", @progbits
.globl DrawPollutionBackdrop
DrawPollutionBackdrop:
    addiu $sp, $sp, -0x70
    addiu $a0, $sp, 0x58
    addiu $a1, $sp, 0x5C
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    jal ReadGeomOffset
     addu $s1, $v0, $v1
    ori $a0, $zero, 0xA0
    jal SetGeomOffset
     ori $a1, $zero, 0x64
    addiu $a0, $sp, 0x50
    ori $v0, $zero, 0x400
    lh $a1, 0x2($s1)
    lui $s0, %hi(D_801D2D0C)
    addiu $s0, $s0, %lo(D_801D2D0C)
    sh $v0, 0x50($sp)
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addiu $v0, $v0, 0x2000
    sw $v0, 0x0($s0)
    lhu $v0, 0x2($s1)
    addiu $a1, $sp, 0x10
    sh $zero, 0x54($sp)
    sll $v0, $v0, 4
    jal RotMatrix
     sh $v0, 0x52($sp)
    addiu $a0, $sp, 0x10
    jal ScaleMatrix
     addiu $a1, $s0, -0x4
    addiu $a0, $sp, 0x10
    ori $v0, $zero, 0x1F40
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    jal SetRotMatrix
     sw $v0, 0x2C($sp)
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $v1, %hi(D_801D2D22)
    addiu $v1, $v1, %lo(D_801D2D22)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(pollution_backdrop_fade)
    lhu $v0, %lo(pollution_backdrop_fade)($v0)
    lui $a3, %hi(pollution_packets)
    lw $a3, %lo(pollution_packets)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 4
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    lw $a0, 0x58($sp)
    lw $a1, 0x5C($sp)
    lui $at, %hi(pollution_packets)
    sw $v0, %lo(pollution_packets)($at)
    jal SetGeomOffset
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0A88
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L801B0A38
     nop
    lui $v0, %hi(pollution_backdrop_fade)
    lhu $v0, %lo(pollution_backdrop_fade)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(pollution_backdrop_fade)
    sh $v0, %lo(pollution_backdrop_fade)($at)
.L801B0A38:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x2B
    bne $v0, $zero, .L801B0A64
     ori $v1, $zero, 0x32
    lui $v0, %hi(pollution_backdrop_fade)
    lhu $v0, %lo(pollution_backdrop_fade)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(pollution_backdrop_fade)
    sh $v0, %lo(pollution_backdrop_fade)($at)
.L801B0A64:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0A88
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0A88:
    lw $ra, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_osen 801B0AA0 RunPollutionEffect
# WHAT IT DOES: The timetable of the attack.
# HOW: In each of the first twelve frames a drop of slime starts from the attacker's mouth, with a way to the targets' middle that is bent by 80 to
#      a side taken by chance. In the frames 31 to 39 every target gets an explosion and a spark in each. The two pictures before the camera
#      start at frame 30, and the battle hears of all the hits at 80.
# Entry: nothing; the running task has the attacker's mouth as its place, the targets' middle in step and counts the frames. Exit: the tasks it
#        starts.
.section .text.RunPollutionEffect, "ax", @progbits
.globl RunPollutionEffect
RunPollutionEffect:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x68
    sw $s0, 0x48($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x64($sp)
    sw $s6, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0FE0
     addu $s3, $v0, $s0
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0xC
    beq $v0, $zero, .L801B0C78
     nop
    lui $a0, %hi(DrawPollutionSlime)
    addiu $a0, $a0, %lo(DrawPollutionSlime)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s3)
    addu $s1, $v0, $s0
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s3)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s3)
    jal func_80042DA8
     sh $v0, 0x8($s1)
    andi $s0, $v0, 0xFFF
    jal rcos
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    srl $v1, $v1, 8
    jal rsin
     sh $v1, 0x10($sp)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    srl $v1, $v1, 8
    sh $v1, 0x12($sp)
    sh $zero, 0x14($sp)
    sh $zero, 0x1C($sp)
    sh $zero, 0x18($sp)
    lh $v1, 0xC($s3)
    lh $a0, 0x4($s3)
    lh $v0, 0x10($s3)
    lh $a1, 0x8($s3)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    addiu $a0, $sp, 0x18
    addiu $s0, $sp, 0x20
    addu $a1, $s0, $zero
    jal RotMatrixYXZ
     sh $v0, 0x1A($sp)
    addu $a0, $s0, $zero
    sw $zero, 0x3C($sp)
    sw $zero, 0x38($sp)
    jal SetRotMatrix
     sw $zero, 0x34($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $sp, 0x10
    addu $a1, $a0, $zero
    jal RotTransSV
     addiu $a2, $sp, 0x40
    lui $a1, 0x8888
    lh $v1, 0xC($s3)
    lh $v0, 0x4($s3)
    ori $a1, $a1, 0x8889
    subu $v1, $v1, $v0
    mult $v1, $a1
    lhu $a0, 0x10($sp)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    addu $v0, $v0, $a0
    sh $v0, 0xC($s1)
    lh $v1, 0xE($s3)
    lh $v0, 0x6($s3)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a1
    lhu $a0, 0x12($sp)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    addu $v0, $v0, $a0
    sh $v0, 0xE($s1)
    lh $v1, 0x10($s3)
    lh $v0, 0x8($s3)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a1
    lhu $a0, 0x14($sp)
    ori $v0, $zero, 0x32
    sh $v0, 0x1A($s1)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    addu $v0, $v0, $a0
    sh $v0, 0x10($s1)
.L801B0C78:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, -0x1F
    sltiu $v0, $v0, 0x9
    beq $v0, $zero, .L801B0EF8
     nop
    addu $s4, $zero, $zero
    lui $s6, 0x51EB
    ori $s6, $s6, 0x851F
    lui $s5, 0x1B4E
    ori $s5, $s5, 0x81B5
    sll $v1, $s4, 16
.L801B0CA8:
    lui $v0, %hi(pollution_targets)
    lw $v0, %lo(pollution_targets)($v0)
    sra $s2, $v1, 16
    srav $v0, $v0, $s2
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B0EE0
     addiu $v0, $s4, 0x1
    lui $a0, %hi(DrawPollutionExplosion)
    addiu $a0, $a0, %lo(DrawPollutionExplosion)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    addu $a0, $s2, $zero
    sll $v0, $s2, 1
    addu $v0, $v0, $s2
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $s2
    sll $s0, $s0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    jal func_80042DA8
     nop
    mult $v0, $s6
    lhu $a1, 0x4($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x190
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x4($s1)
    mult $v0, $s6
    lhu $a1, 0x6($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x190
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x6($s1)
    mult $v0, $s6
    lui $a0, %hi(DrawPollutionSpark)
    addiu $a0, $a0, %lo(DrawPollutionSpark)
    lhu $a2, 0x8($s1)
    sra $v1, $v0, 31
    addiu $a2, $a2, -0x190
    mfhi $a1
    sra $a1, $a1, 8
    subu $a1, $a1, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    addu $v1, $v1, $a1
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addu $a2, $a2, $v0
    jal StartDrawTask
     sh $a2, 0x8($s1)
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    addu $s1, $v0, $v1
    addu $a0, $s2, $zero
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    jal func_80042DA8
     nop
    mult $v0, $s5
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
    mult $v0, $s5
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
    mult $v0, $s5
    lhu $a1, 0x8($s1)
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
    sh $a1, 0x8($s1)
    addiu $v0, $s4, 0x1
.L801B0EE0:
    addu $s4, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B0CA8
     sll $v1, $s4, 16
.L801B0EF8:
    lh $s0, 0x2($s3)
    ori $v0, $zero, 0x1E
    bne $s0, $v0, .L801B0F64
     nop
    lui $a0, %hi(DrawPollutionScreenPicture)
    addiu $a0, $a0, %lo(DrawPollutionScreenPicture)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    ori $v0, $zero, 0x7D0
    sh $zero, 0x4($s1)
    sh $zero, 0x6($s1)
    sh $v0, 0x8($s1)
    sh $zero, 0x10($s1)
    sh $zero, 0xE($s1)
    sh $zero, 0xC($s1)
    lh $v0, 0x2($s3)
    nop
    bne $v0, $s0, .L801B0F64
     nop
    lui $a0, %hi(DrawPollutionBackdrop)
    addiu $a0, $a0, %lo(DrawPollutionBackdrop)
    jal StartEffectTask
     nop
.L801B0F64:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x50
    bne $v1, $v0, .L801B0FBC
     nop
    addu $s4, $zero, $zero
    sll $v1, $s4, 16
.L801B0F7C:
    lui $v0, %hi(pollution_targets)
    lw $v0, %lo(pollution_targets)($v0)
    sra $a0, $v1, 16
    srav $v0, $v0, $a0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B0FA4
     addiu $v0, $s4, 0x1
    jal ShowTargetHit
     nop
    addiu $v0, $s4, 0x1
.L801B0FA4:
    addu $s4, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B0F7C
     sll $v1, $s4, 16
.L801B0FBC:
    lhu $v0, 0x2($s3)
    ori $v1, $zero, 0x64
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0FE0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0FE0:
    lw $ra, 0x64($sp)
    lw $s6, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_osen 801B100C StartPollutionTask
# WHAT IT DOES: Starts the attack on all its targets at once.
# HOW: Its task gets the attacker's mouth and the middle of the targets.
# Entry: the targets as a set of bits, the attacker. Exit: the targets are kept in a global.
.section .text.StartPollutionTask, "ax", @progbits
.globl StartPollutionTask
StartPollutionTask:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(PollutionPacketBufferTask)
    addiu $a0, $a0, %lo(PollutionPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    lui $a0, %hi(pollution_textures)
    addiu $a0, $a0, %lo(pollution_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(pollution_targets)
    sw $s1, %lo(pollution_targets)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    ori $a0, $zero, 0xBA
    addu $a1, $s0, $zero
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    lui $a0, %hi(RunPollutionEffect)
    addiu $a0, $a0, %lo(RunPollutionEffect)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    sll $a1, $a0, 1
    addu $a1, $a1, $a0
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(D_80151918)
    addiu $at, $at, %lo(D_80151918)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s1, $zero
    jal GetTargetsCentre
     addiu $a1, $s0, 0xC
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
