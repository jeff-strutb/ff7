# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_daionpa 801B008C DrawGreatSoundWaveSpark
# WHAT IT DOES: Draws one spark at a target and moves it on.
# HOW: A sprite that faces the camera at one and a half times its size. The task holds which of six animations it is; it ends after that one's last
#      picture.
# Entry: nothing; the running task is the spark. Exit: the packet pointer moves on.
.section .text.DrawGreatSoundWaveSpark, "ax", @progbits
.globl DrawGreatSoundWaveSpark
DrawGreatSoundWaveSpark:
    addiu $sp, $sp, -0x28
    ori $a1, $zero, 0x1800
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801D4418)
    addiu $v1, $v1, %lo(D_801D4418)
    addiu $a0, $v1, -0x8
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    lh $v0, 0x14($s0)
    lui $a3, %hi(great_sound_wave_packet_pointer)
    lw $a3, %lo(great_sound_wave_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(great_sound_wave_spark_animations)
    addiu $at, $at, %lo(great_sound_wave_spark_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($v1)
    lui $at, %hi(great_sound_wave_packet_pointer)
    sw $v0, %lo(great_sound_wave_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(great_sound_wave_spark_animations)
    addiu $s1, $s1, %lo(great_sound_wave_spark_animations)
    bne $v0, $zero, .L801B0194
     nop
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lhu $a0, 0xE($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x8($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s0)
    lhu $v0, 0x2($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s0)
    lh $v1, 0x14($s0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sh $v0, 0x2($s0)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0194
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0194:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_daionpa 801B01AC DrawGreatSoundWaveLight
# WHAT IT DOES: Draws the light that opens at a target.
# HOW: A model that always faces the picture: its place is taken through the camera's matrix first, its turn is not. It gets larger with each frame
#      while it fades to black. The task ends after 15 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawGreatSoundWaveLight, "ax", @progbits
.globl DrawGreatSoundWaveLight
DrawGreatSoundWaveLight:
    addiu $sp, $sp, -0x68
    addu $a0, $zero, $zero
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
.L801B01DC:
    sll $v0, $a0, 16
    addiu $v1, $a0, 0x1
    addu $a0, $v1, $zero
    sra $v0, $v0, 15
    addu $v0, $v0, $a1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x3
    sh $zero, 0xC($v0)
    sh $zero, 0x6($v0)
    bne $v1, $zero, .L801B01DC
     sh $zero, 0x0($v0)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    addiu $a1, $sp, 0x24
    jal RotTrans
     addiu $a2, $sp, 0x50
    lui $a0, %hi(great_sound_wave_light_turn)
    addiu $a0, $a0, %lo(great_sound_wave_light_turn)
    addiu $s0, $sp, 0x30
    lh $v0, 0x2($s1)
    addu $a1, $s0, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    addiu $v0, $v0, 0x800
    sh $v0, 0x20($sp)
    sh $v0, 0x18($sp)
    jal RotMatrixYXZ
     sh $v0, 0x10($sp)
    addiu $a0, $sp, 0x10
    jal MulMatrix
     addu $a1, $s0, $zero
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801D443E)
    addiu $v1, $v1, %lo(D_801D443E)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v0, 0x2($s1)
    lui $a3, %hi(great_sound_wave_packet_pointer)
    lw $a3, %lo(great_sound_wave_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 8
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(great_sound_wave_packet_pointer)
    sw $v0, %lo(great_sound_wave_packet_pointer)($at)
    bne $v1, $zero, .L801B030C
     ori $v1, $zero, 0xF
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B030C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B030C:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_daionpa 801B0324 DrawGreatSoundWaveRainbow
# WHAT IT DOES: Draws the rainbow that lies over the whole picture.
# HOW: A flat model far before the camera, turned by a quarter, that spins and gets taller. It gets bright in eight frames and dark from frame 23 on.
#      The middle of the picture is moved to its real middle for it and put back.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawGreatSoundWaveRainbow, "ax", @progbits
.globl DrawGreatSoundWaveRainbow
DrawGreatSoundWaveRainbow:
    addiu $sp, $sp, -0x68
    lui $a0, %hi(great_sound_wave_kept_middle_x)
    addiu $a0, $a0, %lo(great_sound_wave_kept_middle_x)
    lui $a1, %hi(great_sound_wave_kept_middle_y)
    addiu $a1, $a1, %lo(great_sound_wave_kept_middle_y)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    jal ReadGeomOffset
     addu $s1, $v0, $v1
    ori $a0, $zero, 0xA0
    jal SetGeomOffset
     ori $a1, $zero, 0x64
    addiu $a0, $sp, 0x50
    ori $v0, $zero, 0x400
    lh $a1, 0x2($s1)
    lui $s0, %hi(D_801D4454)
    addiu $s0, $s0, %lo(D_801D4454)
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
    sll $v0, $v0, 5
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
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $t0, %hi(D_801D446A)
    addiu $t0, $t0, %lo(D_801D446A)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    ori $v0, $zero, 0x1000
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v1, %hi(great_sound_wave_rainbow_brightness)
    lh $v1, %lo(great_sound_wave_rainbow_brightness)($v1)
    lui $a3, %hi(great_sound_wave_packet_pointer)
    lw $a3, %lo(great_sound_wave_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    jal DrawEffectModel
     sh $v0, 0x0($t0)
    lui $a0, %hi(great_sound_wave_kept_middle_x)
    lw $a0, %lo(great_sound_wave_kept_middle_x)($a0)
    lui $a1, %hi(great_sound_wave_kept_middle_y)
    lw $a1, %lo(great_sound_wave_kept_middle_y)($a1)
    lui $at, %hi(great_sound_wave_packet_pointer)
    sw $v0, %lo(great_sound_wave_packet_pointer)($at)
    jal SetGeomOffset
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B04E4
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L801B0494
     nop
    lui $v0, %hi(great_sound_wave_rainbow_brightness)
    lhu $v0, %lo(great_sound_wave_rainbow_brightness)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(great_sound_wave_rainbow_brightness)
    sh $v0, %lo(great_sound_wave_rainbow_brightness)($at)
.L801B0494:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x17
    bne $v0, $zero, .L801B04C0
     ori $v1, $zero, 0x1E
    lui $v0, %hi(great_sound_wave_rainbow_brightness)
    lhu $v0, %lo(great_sound_wave_rainbow_brightness)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(great_sound_wave_rainbow_brightness)
    sh $v0, %lo(great_sound_wave_rainbow_brightness)($at)
.L801B04C0:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B04E4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B04E4:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_daionpa 801B04FC DrawGreatSoundWaveRing
# WHAT IT DOES: Draws one ring that flies to the targets and moves it on.
# HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight. It gets darker in its last 8 frames and
#      ends after 20.
# Entry: nothing; the running task holds the place, the step and which of seven animations it is. Exit: the packet pointer moves on.
.section .text.DrawGreatSoundWaveRing, "ax", @progbits
.globl DrawGreatSoundWaveRing
DrawGreatSoundWaveRing:
    addiu $sp, $sp, -0x78
    addu $a1, $zero, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sh $zero, 0x52($sp)
    sh $zero, 0x50($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0x2($s1)
    addiu $a2, $sp, 0x10
    sll $v0, $v0, 8
    sh $v0, 0x54($sp)
.L801B0540:
    sll $v0, $a1, 16
    addiu $a0, $a1, 0x1
    addu $a1, $a0, $zero
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    addu $v1, $a2, $v1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    slti $a0, $a0, 0x3
    sh $zero, 0x4($v1)
    sh $zero, 0x2($v1)
    bne $a0, $zero, .L801B0540
     sh $zero, 0x0($v1)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    addiu $a1, $sp, 0x24
    jal RotTrans
     addiu $a2, $sp, 0x58
    addiu $a0, $sp, 0x50
    addiu $s0, $sp, 0x30
    addu $a1, $s0, $zero
    ori $v0, $zero, 0x1400
    sh $v0, 0x20($sp)
    sh $v0, 0x18($sp)
    jal RotMatrixYXZ
     sh $v0, 0x10($sp)
    addiu $a0, $sp, 0x10
    jal MulMatrix
     addu $a1, $s0, $zero
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lh $v0, 0x2($s1)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0xC
    bne $v0, $zero, .L801B0600
     ori $v0, $zero, 0x14
    j .L801B0604
     subu $v0, $v0, $v1
.L801B0600:
    ori $v0, $zero, 0x8
.L801B0604:
    sll $v1, $v0, 4
    lui $a0, %hi(great_sound_wave_ring_request)
    addiu $a0, $a0, %lo(great_sound_wave_ring_request)
    ori $a2, $zero, 0xC
    lh $v0, 0x14($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(great_sound_wave_packet_pointer)
    lw $a3, %lo(great_sound_wave_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(great_sound_wave_ring_animations)
    addiu $at, $at, %lo(great_sound_wave_ring_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    lui $at, %hi(D_801D4476)
    sb $v1, %lo(D_801D4476)($at)
    lui $at, %hi(D_801D4475)
    sb $v1, %lo(D_801D4475)($at)
    lui $at, %hi(D_801D4474)
    sb $v1, %lo(D_801D4474)($at)
    jal DrawEffectSpriteFrame
     sw $v0, 0x0($a0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(great_sound_wave_packet_pointer)
    sw $v0, %lo(great_sound_wave_packet_pointer)($at)
    bne $v1, $zero, .L801B06CC
     nop
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0xE($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x6($s1)
    lhu $v1, 0x8($s1)
    lhu $a0, 0x10($s1)
    sh $v0, 0x4($s1)
    lhu $v0, 0x2($s1)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x8($s1)
    ori $v1, $zero, 0x14
    bne $v0, $v1, .L801B06CC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B06CC:
    lw $ra, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_daionpa 801B06E4 RunGreatSoundWave
# WHAT IT DOES: Runs Great Sound Wave.
# HOW: For 20 frames two rings start in each frame, to reach the middle of the targets in 15, a little beside the straight way. The rainbow starts in
#      frame 30 with a sound. In frame 54 a light opens at each target with a sound, in frames 57 to 63 two sparks in each frame fly off each, and
#      all are hit in frame 60. The stage gets light again at the end.
# Entry: nothing; the running task counts the frames and holds the two places. Exit: the parts run as tasks.
.section .text.RunGreatSoundWave, "ax", @progbits
.globl RunGreatSoundWave
RunGreatSoundWave:
    addiu $sp, $sp, -0x68
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x64($sp)
    sw $s6, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0D6C
     addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x14
    beq $v0, $zero, .L801B0944
     nop
    addu $s3, $zero, $zero
    lui $s5, 0x8888
    ori $s5, $s5, 0x8889
    addiu $s4, $sp, 0x20
.L801B0750:
    lui $a0, %hi(DrawGreatSoundWaveRing)
    addiu $a0, $a0, %lo(DrawGreatSoundWaveRing)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x4($s2)
    addu $s1, $v0, $v1
    sh $a0, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($s1)
    lh $v1, 0xC($s2)
    lh $v0, 0x4($s2)
    nop
    subu $v1, $v1, $v0
    mult $v1, $s5
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0xC($s1)
    lh $v1, 0xE($s2)
    lh $v0, 0x6($s2)
    nop
    subu $v1, $v1, $v0
    mult $v1, $s5
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0xE($s1)
    lh $v1, 0x10($s2)
    lh $v0, 0x8($s2)
    nop
    subu $v1, $v1, $v0
    mult $v1, $s5
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x10($s1)
    bgez $v0, .L801B0824
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0824:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal rsin
     sh $v1, 0x10($sp)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    sh $v1, 0x12($sp)
    sh $zero, 0x14($sp)
    sh $zero, 0x1C($sp)
    sh $zero, 0x18($sp)
    lh $v1, 0xC($s2)
    lh $a0, 0x4($s2)
    lh $v0, 0x10($s2)
    lh $a1, 0x8($s2)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    addiu $a0, $sp, 0x18
    addu $a1, $s4, $zero
    sh $v0, 0x16($s1)
    jal RotMatrixYXZ
     sh $v0, 0x1A($sp)
    lh $v0, 0xC($s1)
    nop
    sw $v0, 0x34($sp)
    lh $v0, 0xE($s1)
    nop
    sw $v0, 0x38($sp)
    lh $v0, 0x10($s1)
    addu $a0, $s4, $zero
    jal SetRotMatrix
     sw $v0, 0x3C($sp)
    jal SetTransMatrix
     addu $a0, $s4, $zero
    addiu $a0, $sp, 0x10
    addiu $a1, $s1, 0xC
    jal RotTransSV
     addiu $a2, $sp, 0x40
    jal func_80042BE0
     nop
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    addiu $a1, $s3, 0x1
    addu $s3, $a1, $zero
    sra $a0, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x2
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    subu $v0, $v0, $a0
    bne $a1, $zero, .L801B0750
     sh $v0, 0x14($s1)
.L801B0944:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x1E
    bne $v1, $v0, .L801B097C
     ori $v0, $zero, 0x36
    lui $a0, %hi(DrawGreatSoundWaveRainbow)
    addiu $a0, $a0, %lo(DrawGreatSoundWaveRainbow)
    jal StartEffectTask
     nop
    ori $a0, $zero, 0xF6
    addiu $a1, $zero, -0x1
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x36
.L801B097C:
    bne $v1, $v0, .L801B0A28
     nop
    addu $s3, $zero, $zero
    sll $v1, $s3, 16
.L801B098C:
    lui $v0, %hi(great_sound_wave_targets)
    lw $v0, %lo(great_sound_wave_targets)($v0)
    sra $s0, $v1, 16
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B0A00
     addiu $v0, $s3, 0x1
    lui $a0, %hi(DrawGreatSoundWaveLight)
    addiu $a0, $a0, %lo(DrawGreatSoundWaveLight)
    jal StartEffectTask
     nop
    lui $s1, %hi(D_80162D78)
    addiu $s1, $s1, %lo(D_80162D78)
    addu $a0, $s0, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $a1, $v1, 5
    subu $a1, $a1, $v1
    sll $a1, $a1, 3
    subu $a1, $a1, $a0
    sll $a1, $a1, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $a1
    lbu $a1, 0x0($at)
    sll $v0, $v0, 5
    jal GetActorBonePosition
     addu $a2, $v0, $s1
    addiu $v0, $s3, 0x1
.L801B0A00:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B098C
     sll $v1, $s3, 16
    ori $a0, $zero, 0x189
    addiu $a1, $zero, -0x1
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
.L801B0A28:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x39
    sltiu $v0, $v0, 0x7
    beq $v0, $zero, .L801B0CE4
     nop
    addu $s3, $zero, $zero
    lui $s5, 0x1B4E
    ori $s5, $s5, 0x81B5
    sll $v1, $s3, 16
.L801B0A50:
    lui $v0, %hi(great_sound_wave_targets)
    lw $v0, %lo(great_sound_wave_targets)($v0)
    sra $a0, $v1, 16
    srav $v0, $v0, $a0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B0CCC
     addiu $v0, $s3, 0x1
    addu $s6, $zero, $zero
    addu $s4, $a0, $zero
.L801B0A74:
    lui $a0, %hi(DrawGreatSoundWaveSpark)
    addiu $a0, $a0, %lo(DrawGreatSoundWaveSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    addu $a0, $s4, $zero
    sll $v1, $s4, 1
    addu $v1, $v1, $s4
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s4
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    jal func_80042BE0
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
    jal func_80042BE0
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
    jal func_80042BE0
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
    jal func_80042BE0
     sh $a1, 0x8($s1)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x14($s1)
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    sll $v0, $v0, 11
    addiu $v0, $v0, 0x1000
    jal func_80042BE0
     sh $v0, 0x18($s1)
    bgez $v0, .L801B0C04
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0C04:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal rsin
     sh $v1, 0x10($sp)
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    srl $v1, $v1, 10
    sh $v1, 0x12($sp)
    sh $zero, 0x14($sp)
    sh $zero, 0x1C($sp)
    jal func_80042BE0
     sh $zero, 0x18($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0C68
     addiu $a0, $sp, 0x18
    addiu $v0, $v1, 0xFFF
.L801B0C68:
    addiu $s0, $sp, 0x20
    addu $a1, $s0, $zero
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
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
    addiu $a1, $s1, 0xC
    jal RotTransSV
     addiu $a2, $sp, 0x40
    addiu $v0, $s6, 0x1
    addu $s6, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L801B0A74
     addiu $v0, $s3, 0x1
.L801B0CCC:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B0A50
     sll $v1, $s3, 16
.L801B0CE4:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x3C
    bne $v1, $v0, .L801B0D3C
     nop
    addu $s3, $zero, $zero
    sll $v1, $s3, 16
.L801B0CFC:
    lui $v0, %hi(great_sound_wave_targets)
    lw $v0, %lo(great_sound_wave_targets)($v0)
    sra $a0, $v1, 16
    srav $v0, $v0, $a0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B0D24
     addiu $v0, $s3, 0x1
    jal ShowTargetHit
     nop
    addiu $v0, $s3, 0x1
.L801B0D24:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B0CFC
     sll $v1, $s3, 16
.L801B0D3C:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x46
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0D6C
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0D6C:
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

# @routine m_daionpa 801B0D98 StartGreatSoundWave
# WHAT IT DOES: Starts Great Sound Wave: its packets, its textures, its first sound and the task that runs it, and lets the stage go dark and blue.
# HOW: The rings go from a part of the attacker's body to the middle of all targets.
# Entry: targets as bits, attacker. Exit: the targets in the effect's global.
.section .text.StartGreatSoundWave, "ax", @progbits
.globl StartGreatSoundWave
StartGreatSoundWave:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(GreatSoundWavePacketBufferTask)
    addiu $a0, $a0, %lo(GreatSoundWavePacketBufferTask)
    sw $ra, 0x1C($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    lui $a0, %hi(great_sound_wave_textures)
    addiu $a0, $a0, %lo(great_sound_wave_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(great_sound_wave_targets)
    sw $s2, %lo(great_sound_wave_targets)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(RunGreatSoundWave)
    addiu $a0, $a0, %lo(RunGreatSoundWave)
    jal StartEffectTask
     nop
    addu $a0, $s1, $zero
    sll $a1, $s1, 1
    addu $a1, $a1, $s1
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $s1
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(D_80151D13)
    addiu $at, $at, %lo(D_80151D13)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s2, $zero
    jal GetTargetsCentre
     addiu $a1, $s0, 0xC
    ori $a0, $zero, 0x118
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    ori $a0, $zero, 0xF00
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    ori $v0, $zero, 0x20
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $v0, %lo(stage_colour_blue)($at)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
