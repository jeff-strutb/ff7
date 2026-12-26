# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_scope 801B04D0 SetScorpionBillboardMatrix
# WHAT IT DOES: Sets the view for something flat that faces the camera, turned and with a size. Nothing known reaches it.
# HOW: Multiplies the size, the camera's matrix and the turn into one matrix. The camera's own place, set first, is replaced by 0 at
#      the end. The first argument and 16 bytes of the stack are never used.
# Entry: a number that is not used, the turn, the size with 0x1000 as 1. Exit: the matrix is loaded.
.section .text.SetScorpionBillboardMatrix, "ax", @progbits
.globl SetScorpionBillboardMatrix
SetScorpionBillboardMatrix:
    addiu $sp, $sp, -0x78
    sw $s3, 0x6C($sp)
    addu $s3, $a1, $zero
    sw $ra, 0x70($sp)
    sw $s2, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    lui $a1, %hi(D_801B0000)
    addiu $a1, $a1, %lo(D_801B0000)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0x30($sp)
    sw $v1, 0x34($sp)
    sw $a0, 0x38($sp)
    lw $v0, 0xC($a1)
    lw $v1, 0x10($a1)
    lw $a0, 0x14($a1)
    sw $v0, 0x3C($sp)
    sw $v1, 0x40($sp)
    sw $a0, 0x44($sp)
    lw $v0, 0x18($a1)
    lw $v1, 0x1C($a1)
    sw $v0, 0x48($sp)
    sw $v1, 0x4C($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    jal SetRotMatrix
     addu $s1, $a2, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $s2, $sp, 0x30
    addu $a0, $s2, $zero
    addu $a1, $s0, $zero
    sh $s1, 0x40($sp)
    sh $s1, 0x38($sp)
    jal MulMatrix
     sh $s1, 0x30($sp)
    addu $a0, $s3, $zero
    jal RotMatrixYXZ
     addiu $a1, $sp, 0x10
    addu $a0, $s2, $zero
    jal MulMatrix
     addiu $a1, $sp, 0x10
    jal SetRotMatrix
     addu $a0, $s2, $zero
    jal SetTransMatrix
     addu $a0, $s2, $zero
    lw $ra, 0x70($sp)
    lw $s3, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_scope 801B06D0 DrawScorpionLaserBeam
# WHAT IT DOES: Shows one of the four beams for 32 frames, and lets smoke rise at its end.
# HOW: The beams swing a little round the way to the targets, two to each side. The even ones are thinner, have another model and start
#      a puff of smoke in every frame. All share one counter for the brightness: it grows for 8 frames and falls again from frame 25.
# Entry: nothing; the running task holds the place, the size and number of the beam and the distance. Exit: the packet pointer moves
#        on. It is declared to return a number and returns none.
.section .text.DrawScorpionLaserBeam, "ax", @progbits
.globl DrawScorpionLaserBeam
DrawScorpionLaserBeam:
    addiu $sp, $sp, -0x90
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x88($sp)
    sw $s1, 0x84($sp)
    sw $s0, 0x80($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $a0, 0x2($s1)
    lhu $s0, 0x16($s1)
    sll $a0, $a0, 8
    sll $s0, $s0, 16
    sra $s0, $s0, 17
    sll $s0, $s0, 1
    jal rsin
     addiu $s0, $s0, -0x1
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v0, $v0, 31
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    mfhi $v1
    sra $v1, $v1, 4
    subu $v1, $v1, $v0
    mult $v1, $s0
    mflo $v0
    sh $v0, 0x50($sp)
    sh $v0, 0x58($sp)
    lh $a0, 0x2($s1)
    jal rsin
     sll $a0, $a0, 7
    sra $v0, $v0, 4
    mult $v0, $s0
    addiu $a0, $sp, 0x50
    lhu $v0, 0x50($sp)
    addiu $a1, $sp, 0x10
    sh $zero, 0x54($sp)
    sh $zero, 0x5C($sp)
    addiu $v0, $v0, -0x400
    sh $v0, 0x50($sp)
    mflo $v0
    sh $v0, 0x52($sp)
    jal RotMatrixYXZ
     sh $v0, 0x5A($sp)
    lui $a0, %hi(scorpion_beam_space)
    addiu $a0, $a0, %lo(scorpion_beam_space)
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    lh $v0, 0x14($s1)
    nop
    sw $v0, 0x6C($sp)
    lhu $v0, 0x16($s1)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B07C4
     ori $v1, $zero, 0x4000
    ori $v1, $zero, 0x3000
.L801B07C4:
    addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x68
    sw $v1, 0x70($sp)
    jal ScaleMatrix
     sw $v1, 0x68($sp)
    lh $v0, 0x4($s1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addu $a2, $a1, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $v1, %hi(scorpion_wide_beam_model)
    addiu $v1, $v1, %lo(scorpion_wide_beam_model)
    lhu $v0, 0x16($s1)
    lui $a0, %hi(scorpion_beam_request)
    addiu $a0, $a0, %lo(scorpion_beam_request)
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B084C
     addiu $a1, $a0, 0xA
    lui $v1, %hi(scorpion_thin_beam_model)
    addiu $v1, $v1, %lo(scorpion_thin_beam_model)
.L801B084C:
    sw $v1, 0x0($a0)
    lhu $v0, 0x16($s1)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B087C
     ori $v1, $zero, 0x1000
    lui $v0, %hi(scorpion_beam_brightness)
    lh $v0, %lo(scorpion_beam_brightness)($v0)
    nop
    sll $v0, $v0, 5
    j .L801B089C
     subu $v0, $v1, $v0
.L801B087C:
    lui $v0, %hi(scorpion_beam_brightness)
    lh $v0, %lo(scorpion_beam_brightness)($v0)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
.L801B089C:
    lui $a0, %hi(scorpion_beam_request)
    addiu $a0, $a0, %lo(scorpion_beam_request)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($a1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(scorpion_packet_pointer)
    lw $a3, %lo(scorpion_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(scorpion_packet_pointer)
    sw $v0, %lo(scorpion_packet_pointer)($at)
    bne $v1, $zero, .L801B0A30
     nop
    lhu $v0, 0x16($s1)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B09B0
     nop
    lui $a0, %hi(DrawScorpionLaserHit)
    addiu $a0, $a0, %lo(DrawScorpionLaserHit)
    jal StartEffectTask
     nop
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    lhu $v1, 0x4($s1)
    addu $s0, $s0, $v0
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s1)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s1)
    addiu $a0, $sp, 0x58
    sh $v0, 0x8($s0)
    sh $zero, 0x60($sp)
    sh $zero, 0x62($sp)
    lhu $v0, 0x18($s1)
    addiu $a1, $sp, 0x10
    jal RotMatrixYXZ
     sh $v0, 0x64($sp)
    lui $a0, %hi(scorpion_beam_space)
    addiu $a0, $a0, %lo(scorpion_beam_space)
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    lh $v0, 0x4($s0)
    nop
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s0)
    nop
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s0)
    addiu $a0, $sp, 0x10
    jal SetRotMatrix
     sw $v0, 0x2C($sp)
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addiu $a0, $sp, 0x60
    addiu $a1, $s0, 0x4
    jal RotTransSV
     addiu $a2, $sp, 0x78
    sh $zero, 0xC($s0)
    lhu $v0, 0xE($s1)
    sh $zero, 0x10($s0)
    sh $zero, 0x1A($s0)
    sh $v0, 0xE($s0)
.L801B09B0:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L801B09DC
     nop
    lui $v0, %hi(scorpion_beam_brightness)
    lhu $v0, %lo(scorpion_beam_brightness)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(scorpion_beam_brightness)
    sh $v0, %lo(scorpion_beam_brightness)($at)
.L801B09DC:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x19
    bne $v0, $zero, .L801B0A08
     ori $v1, $zero, 0x20
    lui $v0, %hi(scorpion_beam_brightness)
    lhu $v0, %lo(scorpion_beam_brightness)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(scorpion_beam_brightness)
    sh $v0, %lo(scorpion_beam_brightness)($at)
.L801B0A08:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0A30
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0A30:
    lw $ra, 0x88($sp)
    lw $s1, 0x84($sp)
    lw $s0, 0x80($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine m_scope 801B0A48 RunScorpionLaser
# WHAT IT DOES: Leads the attack: starts the beams, lets the targets react and lights the stage again.
# HOW: The beams get the distance to the targets and the size that fits it. The hits are shown at frame 32, and the task ends at frame
#      40. 48 bytes of its stack are never used.
# Entry: nothing; the running task holds the place the beams come from and the one they go to. Exit: nothing.
.section .text.RunScorpionLaser, "ax", @progbits
.globl RunScorpionLaser
RunScorpionLaser:
    addiu $sp, $sp, -0x60
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s5, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0C6C
     addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B0BE4
     nop
    lhu $v1, 0xC($s1)
    lhu $v0, 0x4($s1)
    nop
    subu $v1, $v1, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    lui $at, %hi(scorpion_beam_way)
    sh $v1, %lo(scorpion_beam_way)($at)
    lhu $v1, 0xE($s1)
    lhu $v0, 0x6($s1)
    nop
    subu $v1, $v1, $v0
    mflo $a1
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    lui $at, %hi(D_801BD93A)
    sh $v1, %lo(D_801BD93A)($at)
    lhu $v1, 0x10($s1)
    lhu $v0, 0x8($s1)
    nop
    subu $v1, $v1, $v0
    mflo $a0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    addu $s2, $zero, $zero
    lui $at, %hi(D_801BD93C)
    sh $v1, %lo(D_801BD93C)($at)
    addu $a1, $a1, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    addu $s5, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $s3, $v1, 8
    sra $s4, $s3, 31
.L801B0B48:
    lui $a0, %hi(DrawScorpionLaserBeam)
    addiu $a0, $a0, %lo(DrawScorpionLaserBeam)
    jal StartEffectTask
     nop
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    lhu $v1, 0x4($s1)
    addu $s0, $s0, $v0
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s1)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s1)
    nop
    sh $v0, 0x8($s0)
    lh $v1, 0xC($s1)
    lh $a0, 0x4($s1)
    lh $v0, 0x10($s1)
    lh $a1, 0x8($s1)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    lui $v1, 0x5D9F
    ori $v1, $v1, 0x7391
    mult $s3, $v1
    addiu $v1, $s2, 0x1
    sh $s2, 0x16($s0)
    addu $s2, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x4
    sh $v0, 0xE($s0)
    sh $s5, 0x18($s0)
    mfhi $v0
    sra $v0, $v0, 10
    subu $v0, $v0, $s4
    bne $v1, $zero, .L801B0B48
     sh $v0, 0x14($s0)
.L801B0BE4:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x20
    bne $v1, $v0, .L801B0C3C
     nop
    addu $s2, $zero, $zero
.L801B0BF8:
    lui $v1, %hi(actionTargets)
    lh $v1, %lo(actionTargets)($v1)
    sll $v0, $s2, 16
    sra $a0, $v0, 16
    srav $v1, $v1, $a0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B0C24
     addiu $v0, $s2, 0x1
    jal ShowTargetHit
     nop
    addiu $v0, $s2, 0x1
.L801B0C24:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B0BF8
     nop
.L801B0C3C:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x28
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0C6C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
    addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
.L801B0C6C:
    lw $ra, 0x58($sp)
    lw $s5, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_scope 801B0C94 StartScorpionLaserEffect
# WHAT IT DOES: Starts the attack. Nothing in this program calls it.
# HOW: Loads the textures, starts the task for the packets and the one that leads the attack, finds the way from the tail to the middle
#      of the targets, and darkens the stage with a sound.
# Entry: the targets, a bit for each; the attacker. Exit: nothing.
.section .text.StartScorpionLaserEffect, "ax", @progbits
.globl StartScorpionLaserEffect
StartScorpionLaserEffect:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x20($sp)
    addu $s2, $a1, $zero
    lui $a0, %hi(scorpion_textures)
    addiu $a0, $a0, %lo(scorpion_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    sw $ra, 0x24($sp)
    jal EffectTexturesLoad
     sw $s0, 0x18($sp)
    lui $a0, %hi(ScorpionLaserPacketBufferTask)
    addiu $a0, $a0, %lo(ScorpionLaserPacketBufferTask)
    jal StartEffectTask
     nop
    lui $a0, %hi(RunScorpionLaser)
    addiu $a0, $a0, %lo(RunScorpionLaser)
    lui $at, %hi(scorpion_targets)
    sh $s1, %lo(scorpion_targets)($at)
    jal StartEffectTask
     sll $s1, $s1, 16
    addu $a0, $s2, $zero
    sll $a1, $s2, 1
    addu $a1, $a1, $s2
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $s2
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
    sra $a0, $s1, 16
    jal GetTargetsAimCentre
     addiu $a1, $s0, 0xC
    lhu $v0, 0xC($s0)
    lhu $v1, 0x4($s0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lhu $v0, 0xE($s0)
    lhu $v1, 0x6($s0)
    addiu $a0, $sp, 0x10
    subu $v0, $v0, $v1
    sh $v0, 0x12($sp)
    lhu $v0, 0x10($s0)
    lhu $v1, 0x8($s0)
    lui $a1, %hi(scorpion_beam_space)
    addiu $a1, $a1, %lo(scorpion_beam_space)
    subu $v0, $v0, $v1
    jal BuildDirectionMatrix
     sh $v0, 0x14($sp)
    ori $a0, $zero, 0x400
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    ori $a0, $zero, 0x62
    addu $a1, $s2, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
