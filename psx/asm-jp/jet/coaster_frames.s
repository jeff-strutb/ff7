# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine jet 800A0450 CoasterRun
# WHAT IT DOES: The shooting coaster from start to end: it sets the game up, runs one frame after another and stops
#      the music again.
# HOW: The loop ends 16 places before the track's end, or when coaster_is_over is set. In a frame the pad is read, the
#      camera moves on, the lists of track pieces are brought up to date and everything is drawn into the packets of
#      the display that is not shown. The picture is only shown once coaster_picture_is_on is set. While the game is paused the
#      word for it is drawn and nothing moves. The noise of the ride is silent below a speed of 0x4000.
# Entry: nothing. Exit: the score.
.section .text.CoasterRun, "ax", @progbits
.globl CoasterRun
CoasterRun:
    addiu $sp, $sp, -0x48
    sw $ra, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    jal SetUpCoasterGame
     sw $s0, 0x38($sp)
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x300
    jal GetTPage
     addu $a3, $zero, $zero
    lui $a0, %hi(coaster_draw_mode)
    addiu $a0, $a0, %lo(coaster_draw_mode)
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    andi $a3, $v0, 0xFFFF
    jal SetDrawMode
     sw $zero, 0x10($sp)
    addu $a0, $zero, $zero
    lui $s2, %hi(coaster_speed)
    addiu $s2, $s2, %lo(coaster_speed)
    lui $v0, %hi(coaster_loaded_turns)
    lw $v0, %lo(coaster_loaded_turns)($v0)
    lui $s1, %hi(coaster_display)
    addiu $s1, $s1, %lo(coaster_display)
    lui $at, %hi(coaster_turns)
    sw $v0, %lo(coaster_turns)($at)
    jal CoasterChooseTrack
     addu $a1, $zero, $zero
    ori $a0, $zero, 0x1
    lui $s0, %hi(coaster_chosen_track)
    addiu $s0, $s0, %lo(coaster_chosen_track)
    lw $v0, 0x0($s0)
    nop
    lui $at, %hi(coaster_left_rail)
    sw $v0, %lo(coaster_left_rail)($at)
    jal CoasterChooseTrack
     addu $a1, $zero, $zero
    lw $v0, 0x0($s0)
    nop
    lui $at, %hi(coaster_right_rail)
    sw $v0, %lo(coaster_right_rail)($at)
    jal StartCoasterSounds
     ori $s0, $zero, 0x20
    lui $a0, %hi(coaster_fog_near)
    lw $a0, %lo(coaster_fog_near)($a0)
    lui $a1, %hi(coaster_fog_far)
    lw $a1, %lo(coaster_fog_far)($a1)
    jal SetFogNearFar
     ori $a2, $zero, 0x100
    ori $a0, $zero, 0x1E
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    lui $v0, %hi(coaster_root_node)
    addiu $v0, $v0, %lo(coaster_root_node)
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x4B0
    sw $v0, 0x14($sp)
    ori $v0, $zero, 0x32
    sw $v0, 0x18($sp)
    ori $v0, $zero, 0xBB8
    sw $v0, 0x1C($sp)
    ori $v0, $zero, 0x3E8
    sw $zero, 0x20($sp)
    sw $v0, 0x24($sp)
    jal CreateCoasterInstance
     sw $zero, 0x28($sp)
    lui $at, %hi(coaster_shot_node)
    sw $v0, %lo(coaster_shot_node)($at)
.L800A0568:
    lui $v1, %hi(coaster_step)
    lw $v1, %lo(coaster_step)($v1)
    lui $v0, %hi(coaster_track_length)
    lw $v0, %lo(coaster_track_length)($v0)
    sll $v1, $v1, 2
    addiu $v0, $v0, -0x10
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A0834
     ori $v0, $zero, 0x1
    lui $v1, %hi(coaster_is_over)
    lbu $v1, %lo(coaster_is_over)($v1)
    nop
    beq $v1, $v0, .L800A0838
     ori $v0, $zero, 0xB8
    jal CoasterReadPad
     nop
    lui $v0, %hi(coaster_is_paused)
    lbu $v0, %lo(coaster_is_paused)($v0)
    nop
    bne $v0, $zero, .L800A06E0
     ori $a0, $zero, 0x9
    jal CoasterMoveCar
     nop
    lw $a0, 0x0($s2)
    jal AddCoasterScenery
     nop
    jal CoasterSetTrackView
     nop
    jal DrawCoasterTrack
     nop
    jal DrawCoasterScenery
     nop
    ori $a2, $zero, 0x5
    lw $a0, 0x0($s1)
    lui $a1, %hi(coaster_shot_model)
    lh $a1, %lo(coaster_shot_model)($a1)
    ori $a3, $zero, 0x28
    jal ShowCoasterHit
     sw $zero, 0x10($sp)
    lw $a0, 0x0($s2)
    jal RemoveCoasterScenery
     nop
    lw $a0, 0x0($s1)
    jal RunCoasterTargets
     nop
    ori $a1, $zero, 0xF4
    ori $a2, $zero, 0xC8
    lui $a0, %hi(coaster_score)
    lw $a0, %lo(coaster_score)($a0)
    addu $a3, $zero, $zero
    jal CoasterDrawNumber
     sw $zero, 0x10($sp)
    ori $a0, $zero, 0x7
    ori $a1, $zero, 0xCC
    ori $a2, $zero, 0xC8
    ori $a3, $zero, 0x27
    ori $v1, $zero, 0x11
    ori $v0, $zero, 0x27
    sw $v1, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $v0, 0x1C($sp)
    sw $v1, 0x20($sp)
    jal CoasterDrawPicture
     sw $zero, 0x24($sp)
    ori $a0, $zero, 0xB
    ori $a1, $zero, 0x12
    ori $a2, $zero, 0x56
    ori $a3, $zero, 0xC
    ori $v1, $zero, 0x8C
    ori $v0, $zero, 0x70
    sw $v0, 0x18($sp)
    ori $v0, $zero, 0xC
    sw $v1, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $v0, 0x1C($sp)
    sw $v1, 0x20($sp)
    jal CoasterDrawPicture
     sw $zero, 0x24($sp)
    jal CoasterDrawPowerGauge
     nop
    lw $v0, 0x0($s2)
    nop
    slti $v0, $v0, 0x4000
    beq $v0, $zero, .L800A06D0
     ori $v0, $zero, 0x7F
    lui $at, %hi(coaster_car_volume)
    sw $zero, %lo(coaster_car_volume)($at)
    j .L800A0720
     nop
.L800A06D0:
    lui $at, %hi(coaster_car_volume)
    sw $v0, %lo(coaster_car_volume)($at)
    j .L800A0720
     nop
.L800A06E0:
    ori $a1, $zero, 0xCA
    ori $a2, $zero, 0xC0
    ori $a3, $zero, 0x60
    ori $v0, $zero, 0x50
    sw $v0, 0x18($sp)
    ori $v0, $zero, 0x60
    sw $s0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $v0, 0x1C($sp)
    sw $s0, 0x20($sp)
    jal CoasterDrawPicture
     sw $zero, 0x24($sp)
    lui $at, %hi(coaster_car_volume)
    sw $zero, %lo(coaster_car_volume)($at)
    lui $at, %hi(coaster_beam_volume)
    sw $zero, %lo(coaster_beam_volume)($at)
.L800A0720:
    jal SetCoasterVolumes
     nop
    jal CoasterSetBlendPages
     nop
    ori $a0, $zero, 0xA
    ori $a1, $zero, 0xC8
    ori $a2, $zero, 0xC0
    ori $a3, $zero, 0x6F
    ori $v0, $zero, 0x1F
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x30
    sw $v0, 0x18($sp)
    ori $v0, $zero, 0x70
    sw $zero, 0x14($sp)
    sw $v0, 0x1C($sp)
    sw $s0, 0x20($sp)
    jal CoasterDrawPicture
     sw $zero, 0x24($sp)
    jal DrawSync
     addu $a0, $zero, $zero
    jal VSync
     addu $a0, $zero, $zero
    jal ResetGraph
     ori $a0, $zero, 0x1
    lw $a0, 0x0($s1)
    jal PutDrawEnv
     nop
    lw $a0, 0x0($s1)
    jal PutDispEnv
     addiu $a0, $a0, 0x5C
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lw $a0, 0x0($s1)
    jal ClearImage
     addu $a3, $zero, $zero
    lui $v0, %hi(coaster_picture_is_on)
    lbu $v0, %lo(coaster_picture_is_on)($v0)
    nop
    beq $v0, $zero, .L800A07D8
     nop
    lw $a0, 0x0($s1)
    jal DrawOTag
     addiu $a0, $a0, 0x406C
    lw $a0, 0x0($s1)
    jal DrawOTag
     addiu $a0, $a0, 0x4364
.L800A07D8:
    lui $a2, %hi(coaster_displays)
    addiu $a2, $a2, %lo(coaster_displays)
    lw $v1, 0x0($s1)
    lui $v0, %hi(coaster_zero_each_frame)
    addiu $v0, $v0, %lo(coaster_zero_each_frame)
    sw $zero, 0x0($v0)
    bne $v1, $a2, .L800A0804
     ori $a1, $zero, 0x1000
    lui $v0, 0x1
    ori $v0, $v0, 0x265C
    addu $a2, $a2, $v0
.L800A0804:
    addiu $a0, $a2, 0x70
    jal ClearOTagR
     sw $a2, 0x0($s1)
    lw $a0, 0x0($s1)
    ori $a1, $zero, 0xB4
    jal ClearOTagR
     addiu $a0, $a0, 0x4098
    lw $a0, 0x0($s1)
    jal CoasterResetPackets
     addiu $a0, $a0, 0x4368
    j .L800A0568
     nop
.L800A0834:
    ori $v0, $zero, 0xB8
.L800A0838:
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    lui $at, %hi(sound_first_value)
    sw $zero, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    lui $v0, %hi(coaster_score)
    lhu $v0, %lo(coaster_score)($v0)
    lw $ra, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop
