# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_gesui 801B00AC DrawSewageWaveSplash
# WHAT IT DOES: Draws one splash at a target.
# HOW: One of two animated sprites that faces the camera, one picture for each frame. The second one is larger.
# Entry: nothing; the running task holds the place and, in stepD, which sprite. Exit: the packet pointer moves on.
.section .text.DrawSewageWaveSplash, "ax", @progbits
.globl DrawSewageWaveSplash
DrawSewageWaveSplash:
    addiu $sp, $sp, -0x28
    ori $a1, $zero, 0x2800
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x1A($s0)
    nop
    bne $v0, $zero, .L801B00EC
     addiu $a0, $s0, 0x4
    ori $a1, $zero, 0x1800
.L801B00EC:
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801C10F8)
    addiu $v1, $v1, %lo(D_801C10F8)
    addiu $a0, $v1, -0x8
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    lh $v0, 0x1A($s0)
    lui $a3, %hi(sewage_wave_packets)
    lw $a3, %lo(sewage_wave_packets)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(sewage_wave_splash_animations)
    addiu $at, $at, %lo(sewage_wave_splash_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($v1)
    lui $at, %hi(sewage_wave_packets)
    sw $v0, %lo(sewage_wave_packets)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(sewage_wave_splash_animations)
    addiu $s1, $s1, %lo(sewage_wave_splash_animations)
    bne $v0, $zero, .L801B0194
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

# @routine m_gesui 801B01AC SewageWaveMirrorTexture
# WHAT IT DOES: Mirrors the two ends of a cell's side in the texture.
# HOW: Each end is taken from 256; 0 and 255 stand for the texture's two edges.
# Entry: the coordinates of the near and the far end. Exit: both are changed.
.section .text.SewageWaveMirrorTexture, "ax", @progbits
.globl SewageWaveMirrorTexture
SewageWaveMirrorTexture:
    lbu $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L801B01C8
     ori $v0, $zero, 0xFF
    lbu $v0, 0x0($a0)
    nop
    subu $v0, $zero, $v0
.L801B01C8:
    sb $v0, 0x0($a0)
    lbu $v1, 0x0($a1)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L801B01E4
     nop
    j .L801B01F4
     sb $zero, 0x0($a1)
.L801B01E4:
    lbu $v0, 0x0($a1)
    nop
    subu $v0, $zero, $v0
    sb $v0, 0x0($a1)
.L801B01F4:
    jr $ra
     nop

# @routine m_gesui 801B01FC SewageWaveHeight
# WHAT IT DOES: Gives the height of the water at one corner of the net.
# HOW: Half of a sine wave, 2500 high, highest in the middle column and lower to both sides along a sine. Outside the half wave the water is flat.
#      Both come from the table of sines.
# Entry: the angle on the wave, the column. Exit: the height, below 0 upwards.
.section .text.SewageWaveHeight, "ax", @progbits
.globl SewageWaveHeight
SewageWaveHeight:
    andi $v0, $a0, 0xFFFF
    sltiu $v0, $v0, 0x801
    bne $v0, $zero, .L801B0210
     addiu $sp, $sp, -0x8
    addu $a0, $zero, $zero
.L801B0210:
    sll $v0, $a0, 16
    sra $v0, $v0, 15
    lui $at, %hi(sewage_wave_sines)
    addiu $at, $at, %lo(sewage_wave_sines)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    nop
    subu $v1, $zero, $v1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    sll $v1, $a1, 16
    sra $v1, $v1, 16
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 6
    sll $v0, $v0, 6
    lui $at, %hi(D_801D930C)
    addiu $at, $at, %lo(D_801D930C)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    sra $v0, $v0, 16
    mult $v1, $v0
    mflo $v0
    sll $v0, $v0, 4
    sra $v0, $v0, 16
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine m_gesui 801B0290 DrawSewageWater
# WHAT IT DOES: Draws the water and moves the wave on.
# HOW: A net of 16 columns and 20 rows of textured quads. The net moves with the wave and starts anew every 1000 units, so its rows and their texture
#      stay on the ground. Each second half of eight cells is mirrored. The water comes in over 4 frames and fades from frame 43 on; the wave gets a
#      little slower in each frame. It ends after 50 frames.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawSewageWater, "ax", @progbits
.globl DrawSewageWater
DrawSewageWater:
    addiu $sp, $sp, -0x80
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x7C($sp)
    sw $fp, 0x78($sp)
    sw $s7, 0x74($sp)
    sw $s6, 0x70($sp)
    sw $s5, 0x6C($sp)
    sw $s4, 0x68($sp)
    sw $s3, 0x64($sp)
    sw $s2, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    addu $s6, $v0, $v1
    lhu $v1, 0x2($s6)
    lui $v0, %hi(sewage_wave_speed)
    lhu $v0, %lo(sewage_wave_speed)($v0)
    nop
    mult $v1, $v0
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    addiu $fp, $zero, -0x4
    ori $a2, $zero, 0x300
    addu $a3, $zero, $zero
    mflo $s0
    jal GetTPage
     addiu $s0, $s0, -0x3E8
    ori $a0, $zero, 0x80
    ori $a1, $zero, 0x1E0
    jal GetClut
     sh $v0, 0x40($sp)
    lui $s1, %hi(battle_camera_matrix)
    addiu $s1, $s1, %lo(battle_camera_matrix)
    lui $s4, %hi(sewage_wave_packets)
    lw $s4, %lo(sewage_wave_packets)($s4)
    addu $a0, $s1, $zero
    jal SetRotMatrix
     sh $v0, 0x38($sp)
    jal SetTransMatrix
     addu $a0, $s1, $zero
    sll $s0, $s0, 16
    sra $t0, $s0, 16
    sra $s0, $s0, 31
    sw $t0, 0x48($sp)
    sw $s0, 0x50($sp)
.L801B0350:
    addu $s5, $zero, $zero
    addiu $s3, $s4, 0xE
    lui $v0, 0x1062
.L801B035C:
    lw $t0, 0x48($sp)
    ori $v0, $v0, 0x4DD3
    mult $t0, $v0
    lw $t0, 0x50($sp)
    mfhi $a2
    sra $a2, $a2, 6
    subu $a2, $a2, $t0
    subu $a2, $fp, $a2
    sll $s0, $a2, 16
    sra $s0, $s0, 16
    addiu $v1, $s0, -0x8
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lw $t0, 0x48($sp)
    lui $v1, %hi(sewage_wave_direction)
    lh $v1, %lo(sewage_wave_direction)($v1)
    addu $v0, $t0, $v0
    mult $v0, $v1
    sll $s1, $s5, 16
    sra $s1, $s1, 16
    addu $a1, $s1, $zero
    sll $s2, $s0, 1
    addu $s2, $s2, $s0
    sll $s2, $s2, 3
    addu $s2, $s2, $s0
    mflo $a0
    sll $s2, $s2, 4
    addiu $v0, $v0, 0x3E8
    mult $v0, $v1
    addiu $v1, $s1, -0x8
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addiu $v1, $v0, 0x3E8
    sh $v0, 0x10($sp)
    sh $v1, 0x18($sp)
    sh $v0, 0x20($sp)
    sh $v1, 0x28($sp)
    sh $a0, 0x14($sp)
    sh $a0, 0x1C($sp)
    mflo $v0
    sh $v0, 0x24($sp)
    sh $v0, 0x2C($sp)
    lh $v0, 0x2($s6)
    addu $s7, $a2, $zero
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 5
    subu $a0, $a0, $s2
    sll $a0, $a0, 16
    jal SewageWaveHeight
     sra $a0, $a0, 16
    addiu $v0, $v0, -0xC8
    addu $a1, $s1, $zero
    addiu $s0, $s0, 0x1
    sll $s1, $s0, 1
    addu $s1, $s1, $s0
    sll $s1, $s1, 3
    addu $s1, $s1, $s0
    sh $v0, 0x12($sp)
    lh $v0, 0x2($s6)
    sll $s1, $s1, 4
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 5
    subu $a0, $a0, $s1
    sll $a0, $a0, 16
    jal SewageWaveHeight
     sra $a0, $a0, 16
    addiu $v0, $v0, -0xC8
    addiu $s0, $s5, 0x1
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    sh $v0, 0x22($sp)
    lh $v0, 0x2($s6)
    addu $a1, $s0, $zero
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 5
    subu $a0, $a0, $s2
    sll $a0, $a0, 16
    jal SewageWaveHeight
     sra $a0, $a0, 16
    addiu $v0, $v0, -0xC8
    sh $v0, 0x1A($sp)
    lh $v0, 0x2($s6)
    addu $a1, $s0, $zero
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 5
    subu $a0, $a0, $s1
    sll $a0, $a0, 16
    jal SewageWaveHeight
     sra $a0, $a0, 16
    addiu $v0, $v0, -0xC8
    addiu $a0, $sp, 0x18
    addiu $v1, $sp, 0x20
    sh $v0, 0x2A($sp)
    addiu $v0, $sp, 0x10
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    lwc2 $2, 0x0($a0)
    lwc2 $3, 0x4($a0)
    lwc2 $4, 0x0($v1)
    lwc2 $5, 0x4($v1)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    addiu $a0, $s4, 0x8
    addiu $v1, $s4, 0x10
    addiu $v0, $s4, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    addiu $v0, $sp, 0x28
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $s4, 0x20
    swc2 $14, 0x0($v0)
    nop
    nop
    .word 0x4B68002E         # cop2 0x168002E
    addiu $v0, $sp, 0x30
    swc2 $7, 0x0($v0)
    lw $v0, 0x30($sp)
    nop
    blez $v0, .L801B06E0
     addiu $v0, $s5, 0x1
    lui $v1, %hi(sewage_wave_light)
    lh $v1, %lo(sewage_wave_light)($v1)
    lui $v0, 0x900
    sw $v0, 0x0($s4)
    sll $v0, $v1, 8
    addu $v0, $v0, $v1
    sll $v0, $v0, 8
    addu $a0, $v0, $v1
    ori $v0, $zero, 0x80
    bne $v1, $v0, .L801B05AC
     lui $v0, 0x2E00
    lui $v0, 0x2C00
.L801B05AC:
    addu $v0, $a0, $v0
    addu $v1, $s5, $zero
    sll $a1, $v1, 6
    sw $v0, -0xA($s3)
    addu $v0, $s7, $zero
    sll $a0, $v0, 6
    addiu $v1, $v1, 0x1
    sll $v1, $v1, 6
    addiu $v0, $v0, 0x1
    sb $a0, -0x1($s3)
    sb $v1, 0x6($s3)
    sb $a0, 0x7($s3)
    lbu $a0, 0x6($s3)
    sll $v0, $v0, 6
    sb $a1, -0x2($s3)
    sb $a1, 0xE($s3)
    sb $v0, 0xF($s3)
    sb $v1, 0x16($s3)
    bne $a0, $zero, .L801B0608
     sb $v0, 0x17($s3)
    ori $v0, $zero, 0xFF
    sb $v0, 0x16($s3)
    sb $v0, 0x6($s3)
.L801B0608:
    lbu $v0, 0xF($s3)
    nop
    bne $v0, $zero, .L801B0628
     andi $v0, $s5, 0x7
    ori $v0, $zero, 0xFF
    sb $v0, 0x17($s3)
    sb $v0, 0xF($s3)
    andi $v0, $s5, 0x7
.L801B0628:
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L801B0650
     andi $v0, $s7, 0x7
    addiu $a0, $s4, 0xC
    jal SewageWaveMirrorTexture
     addiu $a1, $s4, 0x14
    addiu $a0, $s4, 0x1C
    jal SewageWaveMirrorTexture
     addiu $a1, $s4, 0x24
    andi $v0, $s7, 0x7
.L801B0650:
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L801B0678
     lui $a1, 0xFF
    addiu $a0, $s4, 0xD
    jal SewageWaveMirrorTexture
     addiu $a1, $s4, 0x1D
    addiu $a0, $s4, 0x15
    jal SewageWaveMirrorTexture
     addiu $a1, $s4, 0x25
    lui $a1, 0xFF
.L801B0678:
    lhu $t0, 0x40($sp)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    ori $a1, $a1, 0xFFFF
    sh $t0, 0x8($s3)
    lhu $t0, 0x38($sp)
    lui $a2, 0xFF00
    sh $t0, 0x0($s3)
    lw $a0, 0x30($sp)
    addiu $s3, $s3, 0x28
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    lw $v0, 0x0($s4)
    lw $v1, 0x70($a0)
    and $v0, $v0, $a2
    and $v1, $v1, $a1
    or $v0, $v0, $v1
    and $a1, $s4, $a1
    sw $v0, 0x0($s4)
    lw $v0, 0x70($a0)
    addiu $s4, $s4, 0x28
    and $v0, $v0, $a2
    or $v0, $v0, $a1
    sw $v0, 0x70($a0)
    addiu $v0, $s5, 0x1
.L801B06E0:
    addu $s5, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B035C
     lui $v0, 0x1062
    addiu $v0, $fp, 0x1
    addu $fp, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B0350
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $at, %hi(sewage_wave_packets)
    sw $s4, %lo(sewage_wave_packets)($at)
    bne $v0, $zero, .L801B07B8
     nop
    lui $v0, %hi(sewage_wave_speed)
    lhu $v0, %lo(sewage_wave_speed)($v0)
    lh $v1, 0x2($s6)
    addiu $v0, $v0, -0x3
    slti $v1, $v1, 0x4
    lui $at, %hi(sewage_wave_speed)
    sh $v0, %lo(sewage_wave_speed)($at)
    beq $v1, $zero, .L801B0768
     nop
    lui $v0, %hi(sewage_wave_light)
    lhu $v0, %lo(sewage_wave_light)($v0)
    nop
    addiu $v0, $v0, 0x20
    lui $at, %hi(sewage_wave_light)
    sh $v0, %lo(sewage_wave_light)($at)
.L801B0768:
    lh $v0, 0x2($s6)
    nop
    slti $v0, $v0, 0x2B
    bne $v0, $zero, .L801B0794
     ori $v1, $zero, 0x32
    lui $v0, %hi(sewage_wave_light)
    lhu $v0, %lo(sewage_wave_light)($v0)
    nop
    addiu $v0, $v0, -0x10
    lui $at, %hi(sewage_wave_light)
    sh $v0, %lo(sewage_wave_light)($at)
.L801B0794:
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s6)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B07B8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s6)
.L801B07B8:
    lw $ra, 0x7C($sp)
    lw $fp, 0x78($sp)
    lw $s7, 0x74($sp)
    lw $s6, 0x70($sp)
    lw $s5, 0x6C($sp)
    lw $s4, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @routine m_gesui 801B07EC RunSewageWave
# WHAT IT DOES: Runs the wave of sewage.
# HOW: Frame 0 darkens the stage and starts the water, frame 20 brings the light back. Frames 37 to 43 start two splashes at each target. The targets
#      are hit in frame 40. The task ends after 60 frames. It stands still while the battle is paused.
# Entry: nothing; the running task counts the frames, the targets are in a global. Exit: nothing.
.section .text.RunSewageWave, "ax", @progbits
.globl RunSewageWave
RunSewageWave:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x38
    sw $s0, 0x10($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $fp, 0x30($sp)
    sw $s7, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0BB4
     addu $s4, $v0, $s0
    lh $v0, 0x2($s4)
    nop
    bne $v0, $zero, .L801B086C
     ori $a0, $zero, 0x1000
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0x4
.L801B086C:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x14
    bne $v1, $v0, .L801B0884
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0x8
.L801B0884:
    lh $v0, 0x2($s4)
    nop
    bne $v0, $zero, .L801B08A4
     nop
    lui $a0, %hi(DrawSewageWater)
    addiu $a0, $a0, %lo(DrawSewageWater)
    jal StartEffectTask
     nop
.L801B08A4:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, -0x25
    sltiu $v0, $v0, 0x7
    beq $v0, $zero, .L801B0B38
     nop
    addu $s3, $zero, $zero
    lui $fp, %hi(DrawSewageWaveSplash)
    addiu $fp, $fp, %lo(DrawSewageWaveSplash)
    addu $s7, $s0, $zero
    lui $s6, 0x1B4E
    ori $s6, $s6, 0x81B5
    lui $s5, 0x5D9F
    ori $s5, $s5, 0x7391
.L801B08DC:
    lui $v1, %hi(sewage_wave_targets)
    lh $v1, %lo(sewage_wave_targets)($v1)
    sll $v0, $s3, 16
    sra $s2, $v0, 16
    srav $v1, $v1, $s2
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B0B20
     addiu $v0, $s3, 0x1
    jal StartEffectTask
     addu $a0, $fp, $zero
    sll $v0, $v0, 5
    addu $s1, $v0, $s7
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
    jal func_80042BE0
     nop
    mult $v0, $s6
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
    jal func_80042BE0
     sh $a1, 0x4($s1)
    mult $v0, $s6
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
    jal func_80042BE0
     sh $a1, 0x6($s1)
    mult $v0, $s6
    addu $a0, $fp, $zero
    ori $v1, $zero, 0x1
    lhu $a2, 0x8($s1)
    sra $a1, $v0, 31
    sh $v1, 0x1A($s1)
    addiu $a2, $a2, -0x12C
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a1
    sll $a1, $v1, 2
    addu $a1, $a1, $v1
    sll $v1, $a1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a2, $a2, $v0
    jal StartEffectTask
     sh $a2, 0x8($s1)
    sll $v0, $v0, 5
    addu $s1, $v0, $s7
    addu $a0, $s2, $zero
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    jal func_80042BE0
     nop
    mult $v0, $s5
    lhu $a1, 0x4($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x2BC
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s1)
    mult $v0, $s5
    lhu $a1, 0x6($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x2BC
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s1)
    mult $v0, $s5
    lhu $a1, 0x8($s1)
    sra $v1, $v0, 31
    sh $zero, 0x1A($s1)
    addiu $a1, $a1, -0x2BC
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    sh $a1, 0x8($s1)
    addiu $v0, $s3, 0x1
.L801B0B20:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B08DC
     nop
.L801B0B38:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x28
    bne $v1, $v0, .L801B0B90
     nop
    addu $s3, $zero, $zero
.L801B0B4C:
    lui $v1, %hi(sewage_wave_targets)
    lh $v1, %lo(sewage_wave_targets)($v1)
    sll $v0, $s3, 16
    sra $a0, $v0, 16
    srav $v1, $v1, $a0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B0B78
     addiu $v0, $s3, 0x1
    jal ShowTargetHit
     nop
    addiu $v0, $s3, 0x1
.L801B0B78:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B0B4C
     nop
.L801B0B90:
    lhu $v0, 0x2($s4)
    ori $v1, $zero, 0x3C
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0BB4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B0BB4:
    lw $ra, 0x34($sp)
    lw $fp, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_gesui 801B0BE8 StartSewageWave
# WHAT IT DOES: Starts the attack with the wave of sewage.
# HOW: Sends the textures to video RAM, makes the table of sines, starts the task that runs the wave and lets the wave run the other way when the
#      attacker stands behind the targets. The sound plays, then the task for the packet buffers starts.
# Entry: targets as bits, attacker. Exit: the targets are kept in a global.
.section .text.StartSewageWave, "ax", @progbits
.globl StartSewageWave
StartSewageWave:
    addiu $sp, $sp, -0x28
    sw $s4, 0x20($sp)
    addu $s4, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    lui $a0, %hi(sewage_wave_textures)
    addiu $a0, $a0, %lo(sewage_wave_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    sw $ra, 0x24($sp)
    sw $s3, 0x1C($sp)
    sw $s1, 0x14($sp)
    jal EffectTexturesLoad
     sw $s0, 0x10($sp)
    addu $s1, $zero, $zero
    lui $s3, %hi(sewage_wave_sines)
    addiu $s3, $s3, %lo(sewage_wave_sines)
    lui $at, %hi(sewage_wave_targets)
    sh $s4, %lo(sewage_wave_targets)($at)
    sll $s0, $s1, 16
.L801B0C3C:
    sra $s0, $s0, 16
    jal rsin
     addu $a0, $s0, $zero
    sll $s0, $s0, 1
    addu $s0, $s0, $s3
    sh $v0, 0x0($s0)
    addiu $v0, $s1, 0x1
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1000
    bne $v0, $zero, .L801B0C3C
     sll $s0, $s1, 16
    lui $a0, %hi(RunSewageWave)
    addiu $a0, $a0, %lo(RunSewageWave)
    jal StartEffectTask
     nop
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
    lui $at, %hi(D_80151D14)
    addiu $at, $at, %lo(D_80151D14)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s4, $zero
    jal GetTargetsCentre
     addiu $a1, $s0, 0xC
    lh $v1, 0x8($s0)
    lh $v0, 0x10($s0)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B0D04
     ori $a0, $zero, 0x132
    lui $v0, %hi(sewage_wave_direction)
    lh $v0, %lo(sewage_wave_direction)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(sewage_wave_direction)
    sh $v0, %lo(sewage_wave_direction)($at)
.L801B0D04:
    addu $a1, $s2, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lui $a0, %hi(SewageWavePacketBufferTask)
    addiu $a0, $a0, %lo(SewageWavePacketBufferTask)
    jal StartEffectTask
     nop
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_gesui 801B0D44 StartSewageWaveOther
# WHAT IT DOES: Starts the attack with the wave of sewage, as the program's second entry.
# HOW: As the first one, but the wave runs the other way when the attacker stands before the targets, and the task for the packet buffers starts
#      first.
# Entry: targets as bits, attacker. Exit: the targets are kept in a global.
.section .text.StartSewageWaveOther, "ax", @progbits
.globl StartSewageWaveOther
StartSewageWaveOther:
    addiu $sp, $sp, -0x28
    sw $s4, 0x20($sp)
    addu $s4, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    lui $a0, %hi(SewageWavePacketBufferTask)
    addiu $a0, $a0, %lo(SewageWavePacketBufferTask)
    sw $ra, 0x24($sp)
    sw $s3, 0x1C($sp)
    sw $s1, 0x14($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    lui $a0, %hi(sewage_wave_textures)
    addiu $a0, $a0, %lo(sewage_wave_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $s1, $zero, $zero
    lui $s3, %hi(sewage_wave_sines)
    addiu $s3, $s3, %lo(sewage_wave_sines)
    lui $at, %hi(sewage_wave_targets)
    sh $s4, %lo(sewage_wave_targets)($at)
    sll $s0, $s1, 16
.L801B0DA4:
    sra $s0, $s0, 16
    jal rsin
     addu $a0, $s0, $zero
    sll $s0, $s0, 1
    addu $s0, $s0, $s3
    sh $v0, 0x0($s0)
    addiu $v0, $s1, 0x1
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1000
    bne $v0, $zero, .L801B0DA4
     sll $s0, $s1, 16
    lui $a0, %hi(RunSewageWave)
    addiu $a0, $a0, %lo(RunSewageWave)
    jal StartEffectTask
     nop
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
    lui $at, %hi(D_80151D14)
    addiu $at, $at, %lo(D_80151D14)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s4, $zero
    jal GetTargetsCentre
     addiu $a1, $s0, 0xC
    lh $v0, 0x8($s0)
    lh $v1, 0x10($s0)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B0E6C
     ori $a0, $zero, 0x132
    lui $v0, %hi(sewage_wave_direction)
    lh $v0, %lo(sewage_wave_direction)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(sewage_wave_direction)
    sh $v0, %lo(sewage_wave_direction)($at)
.L801B0E6C:
    addu $a1, $s2, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
