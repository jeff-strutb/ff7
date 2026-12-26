# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine chocobo 800A02D0 RunRaceStage
# WHAT IT DOES: runs a chocobo race: loading, betting, the race itself and the result.
# HOW: loads the course, sets up the racers and lets the player bet if the race is a public one. Then one turn of the
#      loop is one frame: moves the racers, builds the picture, waits for the screen and shows it. The race ends when the
#      screen has gone dark. Racers still under way then get the places that are left, in the order of how far they came.
#      Buttons 8 and 2 in turn, eleven times, give a player a little stamina back.
# Entry: nothing. Exit: nothing; the player's place, 0 for the winner, is in the entry record.
.section .text.RunRaceStage, "ax", @progbits
.globl RunRaceStage
RunRaceStage:
    addiu $sp, $sp, -0xD0
    lui $v0, %hi(D_800A0000)
    addiu $v0, $v0, %lo(D_800A0000)
    sw $ra, 0xCC($sp)
    sw $fp, 0xC8($sp)
    sw $s7, 0xC4($sp)
    sw $s6, 0xC0($sp)
    sw $s5, 0xBC($sp)
    sw $s4, 0xB8($sp)
    sw $s3, 0xB4($sp)
    sw $s2, 0xB0($sp)
    sw $s1, 0xAC($sp)
    sw $s0, 0xA8($sp)
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x13($sp)
    swr $v1, 0x10($sp)
    swl $a0, 0x17($sp)
    swr $a0, 0x14($sp)
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x1B($sp)
    swr $v1, 0x18($sp)
    swl $a0, 0x1F($sp)
    swr $a0, 0x1C($sp)
    lui $a1, %hi(D_800A0008)
    addiu $a1, $a1, %lo(D_800A0008)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0x20($sp)
    sw $v1, 0x24($sp)
    sw $a0, 0x28($sp)
    lw $v0, 0xC($a1)
    nop
    sw $v0, 0x2C($sp)
    jal LoadRace
     sw $zero, 0x78($sp)
    lui $v0, %hi(race_frame_buffers)
    addiu $v0, $v0, %lo(race_frame_buffers)
    lui $at, %hi(race_frame)
    sw $v0, %lo(race_frame)($at)
    jal DrawSync
     addu $a0, $zero, $zero
    jal ReadRaceSettings
     nop
    jal SetUpRacers
     nop
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal PlaceCameraRacer
     addu $a2, $zero, $zero
    jal StopRaceSounds
     nop
    addiu $v0, $zero, 0xC0
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    addiu $v0, $zero, 0x7F
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    lui $v0, %hi(D_8009CAE0)
    lbu $v0, %lo(D_8009CAE0)($v0)
    nop
    bne $v0, $zero, .L800A03F4
     sw $zero, 0x80($sp)
    jal RunBettingScreen
     nop
.L800A03F4:
    jal ResetRacerModelAngles
     nop
    addu $t0, $zero, $zero
    lui $a1, %hi(player_takes_part)
    addiu $a1, $a1, %lo(player_takes_part)
    lui $a0, %hi(racers)
    addiu $a0, $a0, %lo(racers)
    addiu $v0, $zero, 0xFF
    lui $at, %hi(screen_darkness)
    sw $v0, %lo(screen_darkness)($at)
    addiu $v0, $zero, -0x10
    lui $at, %hi(followed_racer)
    sw $zero, %lo(followed_racer)($at)
    lui $at, %hi(screen_darkness_step)
    sw $v0, %lo(screen_darkness_step)($at)
.L800A0430:
    lw $v0, 0x0($a1)
    nop
    beq $v0, $zero, .L800A0450
     nop
    lh $v0, 0x92($a0)
    nop
    beq $v0, $zero, .L800A0468
     nop
.L800A0450:
    lw $v0, 0x68($a0)
    lw $v1, 0x6C($a0)
    sll $v0, $v0, 1
    sll $v1, $v1, 1
    sw $v0, 0x68($a0)
    sw $v1, 0x6C($a0)
.L800A0468:
    lw $v0, 0x0($a1)
    nop
    beq $v0, $zero, .L800A0488
     addiu $a0, $a0, 0xA4
    lh $v0, 0x92($a0)
    nop
    beq $v0, $zero, .L800A04A0
     nop
.L800A0488:
    lw $v0, 0x68($a0)
    lw $v1, 0x6C($a0)
    sll $v0, $v0, 1
    sll $v1, $v1, 1
    sw $v0, 0x68($a0)
    sw $v1, 0x6C($a0)
.L800A04A0:
    lw $v0, 0x0($a1)
    nop
    beq $v0, $zero, .L800A04C0
     addiu $a0, $a0, 0xA4
    lh $v0, 0x92($a0)
    nop
    beq $v0, $zero, .L800A04D8
     nop
.L800A04C0:
    lw $v0, 0x68($a0)
    lw $v1, 0x6C($a0)
    sll $v0, $v0, 1
    sll $v1, $v1, 1
    sw $v0, 0x68($a0)
    sw $v1, 0x6C($a0)
.L800A04D8:
    addiu $t0, $t0, 0x3
    slti $v0, $t0, 0x6
    bne $v0, $zero, .L800A0430
     addiu $a0, $a0, 0xA4
    lui $s0, %hi(sound_command)
    addiu $s0, $s0, %lo(sound_command)
    addiu $v0, $zero, 0x10
    sh $v0, 0x0($s0)
    lui $v0, %hi(race_song)
    addiu $v0, $v0, %lo(race_song)
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    sw $zero, 0x70($sp)
    sw $zero, 0x68($sp)
    lui $at, %hi(race_frames)
    sw $zero, %lo(race_frames)($at)
    jal VSync
     addiu $a0, $zero, 0x2
.L800A0528:
    lui $v0, %hi(standing_racer_frames)
    lw $v0, %lo(standing_racer_frames)($v0)
    nop
    slti $v0, $v0, 0xBB9
    bne $v0, $zero, .L800A0570
     addiu $v0, $zero, 0x10
    lui $at, %hi(screen_darkness_step)
    sw $v0, %lo(screen_darkness_step)($at)
    addiu $v0, $zero, 0xC1
    addiu $t6, $zero, 0x3C
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    lui $at, %hi(sound_first_value)
    sw $t6, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
.L800A0570:
    lui $a1, %hi(race_frame_buffers)
    addiu $a1, $a1, %lo(race_frame_buffers)
    lui $v0, %hi(picture_number)
    addiu $v0, $v0, %lo(picture_number)
    lui $at, %hi(drawn_model_count)
    sw $zero, %lo(drawn_model_count)($at)
    lbu $v1, 0x0($v0)
    lui $a0, %hi(race_frame)
    lw $a0, %lo(race_frame)($a0)
    xori $v1, $v1, 0x1
    bne $a0, $a1, .L800A05AC
     sb $v1, 0x0($v0)
    lui $v0, 0x1
    ori $v0, $v0, 0xEAE0
    addu $a1, $a1, $v0
.L800A05AC:
    addu $a0, $a1, $zero
    lui $at, %hi(race_frame)
    sw $a0, %lo(race_frame)($at)
    jal ClearOTagR
     addiu $a1, $zero, 0x1000
    lui $v0, %hi(race_frame)
    lw $v0, %lo(race_frame)($v0)
    lui $t6, 0x1F80
    ori $t6, $t6, 0x3FC
    lui $at, %hi(model_frame)
    sw $v0, %lo(model_frame)($at)
    addu $t0, $t6, $zero
    sw $sp, 0x0($t0)
    addiu $t0, $t0, -0x4
    addu $sp, $t0, $zero
    jal UpdateRaceCamera
     nop
    addiu $sp, $sp, 0x4
    lw $sp, 0x0($sp)
    lui $v1, %hi(followed_racer)
    lw $v1, %lo(followed_racer)($v1)
    lui $t6, %hi(racers)
    addiu $t6, $t6, %lo(racers)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $t6
    lh $v1, 0x0($v0)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $v1, %hi(course_segments)
    lw $v1, %lo(course_segments)($v1)
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    sw $v1, 0x60($sp)
    lbu $v0, 0x17($v1)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A0698
     lui $v0, 0x1
    ori $v0, $v0, 0xC7E8
    lui $a0, %hi(race_frame)
    lw $a0, %lo(race_frame)($a0)
    addiu $a1, $zero, 0x4
    jal ClearOTag
     addu $a0, $a0, $v0
    lui $t6, 0x1F80
    ori $t6, $t6, 0x3FC
    addu $t0, $t6, $zero
    sw $sp, 0x0($t0)
    addiu $t0, $t0, -0x4
    addu $sp, $t0, $zero
    jal BuildBackdropTriangles
     nop
    addiu $sp, $sp, 0x4
    lw $sp, 0x0($sp)
.L800A0698:
    nop
    lw $t6, 0x60($sp)
    nop
    lbu $v0, 0x17($t6)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800A0748
     lui $a0, 0x1
    lui $v1, %hi(race_frame)
    lw $v1, %lo(race_frame)($v1)
    lbu $v0, 0x14($t6)
    ori $a0, $a0, 0xE350
    lui $at, 0x2
    addu $at, $v1, $at
    sb $v0, -0x1CAC($at)
    lui $v1, %hi(race_frame)
    lw $v1, %lo(race_frame)($v1)
    lbu $v0, 0x15($t6)
    lui $a2, 0xFF
    lui $at, 0x2
    addu $at, $v1, $at
    sb $v0, -0x1CAB($at)
    lui $v1, %hi(race_frame)
    lw $v1, %lo(race_frame)($v1)
    lbu $v0, 0x16($t6)
    ori $a2, $a2, 0xFFFF
    lui $at, 0x2
    addu $at, $v1, $at
    sb $v0, -0x1CAA($at)
    lui $a1, %hi(race_frame)
    lw $a1, %lo(race_frame)($a1)
    lui $a3, 0xFF00
    addu $a0, $a1, $a0
    lw $v1, 0x0($a0)
    lw $v0, 0x28($a1)
    and $v1, $v1, $a3
    and $v0, $v0, $a2
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    lw $v0, 0x28($a1)
    and $a0, $a0, $a2
    and $v0, $v0, $a3
    or $v0, $v0, $a0
    sw $v0, 0x28($a1)
.L800A0748:
    lui $t6, 0x1F80
    ori $t6, $t6, 0x3FC
    addu $t0, $t6, $zero
    sw $sp, 0x0($t0)
    addiu $t0, $t0, -0x4
    addu $sp, $t0, $zero
    jal MoveRacers
     nop
    jal DrawCourseInView
     nop
    addiu $sp, $sp, 0x4
    lw $sp, 0x0($sp)
    jal DrawCourseModelsInView
     addu $s3, $zero, $zero
    addiu $fp, $zero, 0x3
    lui $s7, %hi(race_models)
    addiu $s7, $s7, %lo(race_models)
    lui $s6, %hi(race_view)
    addiu $s6, $s6, %lo(race_view)
    lui $s5, %hi(racers)
    addiu $s5, $s5, %lo(racers)
    lui $s4, %hi(racers_seen)
    addiu $s4, $s4, %lo(racers_seen)
.L800A07A4:
    lw $v0, 0x0($s4)
    nop
    beq $v0, $zero, .L800A082C
     addu $s1, $s5, $zero
    lh $s2, 0x80($s1)
    lhu $s0, 0x72($s1)
    addu $a1, $s6, $zero
    lui $at, %hi(D_1F800000)
    sw $fp, %lo(D_1F800000)($at)
    lh $v0, 0x90($s1)
    lw $v1, 0x0($s7)
    addu $a2, $s2, $zero
    sll $s0, $s0, 16
    sra $s0, $s0, 24
    addu $a3, $s0, $zero
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    lw $v0, 0x4($v1)
    sll $a0, $a0, 2
    jal ModelPose
     addu $a0, $v0, $a0
    addu $a1, $s6, $zero
    addu $a2, $s2, $zero
    addu $a3, $s0, $zero
    lui $at, %hi(D_1F800000)
    sw $fp, %lo(D_1F800000)($at)
    lh $v0, 0x92($s1)
    lw $v1, 0x0($s7)
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    lw $v0, 0x4($v1)
    sll $a0, $a0, 2
    jal ModelPose
     addu $a0, $v0, $a0
.L800A082C:
    addiu $s5, $s5, 0xA4
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x6
    bne $v0, $zero, .L800A07A4
     addiu $s4, $s4, 0x4
    addu $s3, $zero, $zero
    lui $t2, %hi(drawn_model_count)
    addiu $t2, $t2, %lo(drawn_model_count)
    lui $t3, %hi(drawn_models)
    addiu $t3, $t3, %lo(drawn_models)
    lui $t4, %hi(race_models)
    addiu $t4, $t4, %lo(race_models)
    lui $t0, %hi(racers)
    addiu $t0, $t0, %lo(racers)
    lui $t1, %hi(racers_seen)
    addiu $t1, $t1, %lo(racers_seen)
.L800A086C:
    lw $v0, 0x0($t1)
    nop
    beq $v0, $zero, .L800A08E0
     nop
    lw $a0, 0x0($t2)
    nop
    addiu $a2, $a0, 0x1
    sll $a1, $a0, 2
    addu $a1, $a1, $t3
    addiu $a0, $a0, 0x2
    sw $a2, 0x0($t2)
    sll $a2, $a2, 2
    lh $v1, 0x90($t0)
    lw $a3, 0x0($t4)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    lw $v1, 0x4($a3)
    sll $v0, $v0, 2
    addu $v1, $v1, $v0
    sw $v1, 0x0($a1)
    sw $a0, 0x0($t2)
    lh $v1, 0x92($t0)
    addu $a2, $a2, $t3
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    lw $v1, 0x4($a3)
    sll $v0, $v0, 2
    addu $v1, $v1, $v0
    sw $v1, 0x0($a2)
.L800A08E0:
    lw $v0, 0x4($t1)
    nop
    beq $v0, $zero, .L800A0954
     addiu $t0, $t0, 0xA4
    lw $a0, 0x0($t2)
    nop
    addiu $a2, $a0, 0x1
    sll $a1, $a0, 2
    addu $a1, $a1, $t3
    addiu $a0, $a0, 0x2
    sw $a2, 0x0($t2)
    sll $a2, $a2, 2
    lh $v1, 0x90($t0)
    lw $a3, 0x0($t4)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    lw $v1, 0x4($a3)
    sll $v0, $v0, 2
    addu $v1, $v1, $v0
    sw $v1, 0x0($a1)
    sw $a0, 0x0($t2)
    lh $v1, 0x92($t0)
    addu $a2, $a2, $t3
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    lw $v1, 0x4($a3)
    sll $v0, $v0, 2
    addu $v1, $v1, $v0
    sw $v1, 0x0($a2)
.L800A0954:
    addiu $t0, $t0, 0xA4
    addiu $s3, $s3, 0x2
    slti $v0, $s3, 0x6
    bne $v0, $zero, .L800A086C
     addiu $t1, $t1, 0x8
    lui $v0, %hi(drawn_model_count)
    lw $v0, %lo(drawn_model_count)($v0)
    nop
    blez $v0, .L800A09A8
     addu $s3, $zero, $zero
    lui $s0, %hi(drawn_models)
    addiu $s0, $s0, %lo(drawn_models)
.L800A0984:
    lw $a0, 0x0($s0)
    jal ModelDraw
     addiu $s0, $s0, 0x4
    lui $v0, %hi(drawn_model_count)
    lw $v0, %lo(drawn_model_count)($v0)
    addiu $s3, $s3, 0x1
    slt $v0, $s3, $v0
    bne $v0, $zero, .L800A0984
     nop
.L800A09A8:
    lui $v1, %hi(frames_since_start)
    addiu $v1, $v1, %lo(frames_since_start)
    lw $v0, 0x0($v1)
    addiu $t6, $zero, 0x3C
    addiu $v0, $v0, 0x1
    bne $v0, $t6, .L800A0A44
     sw $v0, 0x0($v1)
    addiu $v0, $zero, -0x1
    lui $at, %hi(race_has_started)
    sw $v0, %lo(race_has_started)($at)
    addu $t0, $zero, $zero
    addiu $a0, $zero, 0xA
    lui $v1, %hi(racers)
    addiu $v1, $v1, %lo(racers)
.L800A09E0:
    lh $v0, 0xA0($v1)
    nop
    beq $v0, $zero, .L800A09F8
     addiu $t6, $zero, 0x3C
    j .L800A09FC
     sh $t6, 0x48($v1)
.L800A09F8:
    sh $a0, 0x48($v1)
.L800A09FC:
    lh $v0, 0x144($v1)
    nop
    beq $v0, $zero, .L800A0A14
     addiu $t6, $zero, 0x3C
    j .L800A0A18
     sh $t6, 0xEC($v1)
.L800A0A14:
    sh $a0, 0xEC($v1)
.L800A0A18:
    lh $v0, 0x1E8($v1)
    nop
    beq $v0, $zero, .L800A0A30
     addiu $t6, $zero, 0x3C
    j .L800A0A34
     sh $t6, 0x190($v1)
.L800A0A30:
    sh $a0, 0x190($v1)
.L800A0A34:
    addiu $t0, $t0, 0x3
    slti $v0, $t0, 0x6
    bne $v0, $zero, .L800A09E0
     addiu $v1, $v1, 0x1EC
.L800A0A44:
    lui $v0, %hi(race_buttons)
    lw $v0, %lo(race_buttons)($v0)
    lui $at, %hi(race_buttons_before)
    sw $v0, %lo(race_buttons_before)($at)
    andi $v0, $v0, 0x800
    beq $v0, $zero, .L800A0AA4
     nop
    lui $v0, %hi(second_place_taken)
    lw $v0, %lo(second_place_taken)($v0)
    nop
    beq $v0, $zero, .L800A0AA4
     addiu $v0, $zero, 0x10
    lui $at, %hi(screen_darkness_step)
    sw $v0, %lo(screen_darkness_step)($at)
    addiu $v0, $zero, 0xC1
    addiu $t6, $zero, 0x3C
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    lui $at, %hi(sound_first_value)
    sw $t6, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
.L800A0AA4:
    jal PadReadBoth
     nop
    lui $v1, %hi(race_buttons_before)
    lw $v1, %lo(race_buttons_before)($v1)
    addu $a0, $v0, $zero
    lui $at, %hi(race_buttons)
    sw $a0, %lo(race_buttons)($at)
    beq $v1, $a0, .L800A0AFC
     nop
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    beq $v0, $zero, .L800A0AFC
     andi $v0, $a0, 0x100
    beq $v0, $zero, .L800A0AFC
     nop
    lui $v0, %hi(D_800B7F88)
    lh $v0, %lo(D_800B7F88)($v0)
    nop
    sltiu $v0, $v0, 0x1
    lui $at, %hi(D_800B7F88)
    sh $v0, %lo(D_800B7F88)($at)
.L800A0AFC:
    jal VSync
     addiu $a0, $zero, 0x1
    addu $a0, $zero, $zero
    lui $s0, %hi(frame_work_lines)
    addiu $s0, $s0, %lo(frame_work_lines)
    jal DrawSync
     sh $v0, 0x0($s0)
    jal VSync
     addiu $a0, $zero, 0x1
    lh $a0, 0x0($s0)
    lw $t6, 0x68($sp)
    addu $v1, $v0, $zero
    lui $at, %hi(frame_drawing_lines)
    sh $v1, %lo(frame_drawing_lines)($at)
    slt $v0, $t6, $a0
    beq $v0, $zero, .L800A0B44
     sll $v0, $v1, 16
    sw $a0, 0x68($sp)
.L800A0B44:
    lw $t6, 0x70($sp)
    sra $v1, $v0, 16
    slt $v0, $t6, $v1
    beq $v0, $zero, .L800A0B5C
     nop
    sw $v1, 0x70($sp)
.L800A0B5C:
    lw $t6, 0x78($sp)
    nop
    beq $t6, $zero, .L800A0B8C
     nop
    lui $v0, %hi(race_buttons)
    lw $v0, %lo(race_buttons)($v0)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L800A0BBC
     nop
    j .L800A0BA8
     sltiu $t6, $t6, 0x1
.L800A0B8C:
    lui $v0, %hi(race_buttons)
    lw $v0, %lo(race_buttons)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800A0BBC
     nop
    addiu $t6, $zero, 0x1
.L800A0BA8:
    sw $t6, 0x78($sp)
    lw $t6, 0x80($sp)
    nop
    addiu $t6, $t6, 0x1
    sw $t6, 0x80($sp)
.L800A0BBC:
    lui $v0, %hi(player_takes_part)
    lw $v0, %lo(player_takes_part)($v0)
    nop
    beq $v0, $zero, .L800A0C30
     nop
    lw $t6, 0x80($sp)
    nop
    slti $v0, $t6, 0xB
    bne $v0, $zero, .L800A0C30
     lui $v0, 0x1B4E
    lui $a1, %hi(D_800B7F94)
    lw $a1, %lo(D_800B7F94)($a1)
    ori $v0, $v0, 0x81B5
    mult $a1, $v0
    sra $a0, $a1, 31
    lui $v0, %hi(D_800B7F90)
    lw $v0, %lo(D_800B7F90)($v0)
    mfhi $t6
    sra $v1, $t6, 4
    subu $v1, $v1, $a0
    addu $v0, $v0, $v1
    lui $at, %hi(D_800B7F90)
    sw $v0, %lo(D_800B7F90)($at)
    slt $v0, $a1, $v0
    beq $v0, $zero, .L800A0C2C
     nop
    lui $at, %hi(D_800B7F90)
    sw $a1, %lo(D_800B7F90)($at)
.L800A0C2C:
    sw $zero, 0x80($sp)
.L800A0C30:
    lui $v0, %hi(screen_darkness)
    lw $v0, %lo(screen_darkness)($v0)
    nop
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L800A0C68
     addiu $a0, $zero, 0x2
    lui $v1, %hi(screen_darkness_step)
    addiu $v1, $v1, %lo(screen_darkness_step)
    lw $v0, 0x0($v1)
    nop
    blez $v0, .L800A0C68
     nop
    j .L800A0D70
     sw $zero, 0x0($v1)
.L800A0C68:
    lui $v0, %hi(D_800B7FBC)
    lhu $v0, %lo(D_800B7FBC)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_800B7FBC)
    sh $v0, %lo(D_800B7FBC)($at)
    jal VSync
     lui $s0, 0x1
    lui $v1, %hi(race_frames)
    addiu $v1, $v1, %lo(race_frames)
    lw $v0, 0x0($v1)
    addiu $a0, $zero, 0x1
    addiu $v0, $v0, 0x1
    jal VSync
     sw $v0, 0x0($v1)
    lui $a0, %hi(race_frame)
    lw $a0, %lo(race_frame)($a0)
    ori $s0, $s0, 0xEA70
    lui $at, %hi(frame_start_lines)
    sh $v0, %lo(frame_start_lines)($at)
    jal PutDrawEnv
     addu $a0, $a0, $s0
    lui $v0, 0x1
    lui $a0, %hi(race_frame)
    lw $a0, %lo(race_frame)($a0)
    ori $v0, $v0, 0xEACC
    jal PutDispEnv
     addu $a0, $a0, $v0
    lw $t6, 0x60($sp)
    lui $a0, %hi(race_frame)
    lw $a0, %lo(race_frame)($a0)
    lbu $a1, 0x14($t6)
    lbu $a2, 0x15($t6)
    lbu $a3, 0x16($t6)
    jal ClearImage
     addu $a0, $a0, $s0
    lw $t6, 0x60($sp)
    nop
    lbu $v0, 0x17($t6)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A0D28
     lui $v0, 0x1
    lui $a0, %hi(race_frame)
    lw $a0, %lo(race_frame)($a0)
    ori $v0, $v0, 0xC7E8
    jal DrawOTag
     addu $a0, $a0, $v0
.L800A0D28:
    lui $t6, 0x1F80
    ori $t6, $t6, 0x3FC
    addu $t0, $t6, $zero
    sw $sp, 0x0($t0)
    addiu $t0, $t0, -0x4
    addu $sp, $t0, $zero
    jal DrawRaceStandings
     nop
    addiu $sp, $sp, 0x4
    lw $sp, 0x0($sp)
    lui $a0, %hi(race_frame)
    lw $a0, %lo(race_frame)($a0)
    jal DrawOTag
     addiu $a0, $a0, 0x3FFC
    jal FadeRaceScreen
     nop
    j .L800A0528
     nop
.L800A0D70:
    addu $t3, $zero, $zero
    lui $v0, %hi(D_800B7F98)
    lh $v0, %lo(D_800B7F98)($v0)
    lui $a0, %hi(D_800B803C)
    lh $a0, %lo(D_800B803C)($a0)
    slt $v1, $t3, $v0
    subu $v1, $zero, $v1
    and $t1, $v0, $v1
    slt $v0, $t1, $a0
    beq $v0, $zero, .L800A0DA0
     nop
    addu $t1, $a0, $zero
.L800A0DA0:
    lui $v1, %hi(D_800B80E0)
    lh $v1, %lo(D_800B80E0)($v1)
    nop
    slt $v0, $t1, $v1
    beq $v0, $zero, .L800A0DBC
     nop
    addu $t1, $v1, $zero
.L800A0DBC:
    lui $v1, %hi(D_800B8184)
    lh $v1, %lo(D_800B8184)($v1)
    nop
    slt $v0, $t1, $v1
    beq $v0, $zero, .L800A0DD8
     nop
    addu $t1, $v1, $zero
.L800A0DD8:
    lui $v1, %hi(D_800B8228)
    lh $v1, %lo(D_800B8228)($v1)
    nop
    slt $v0, $t1, $v1
    beq $v0, $zero, .L800A0DF4
     nop
    addu $t1, $v1, $zero
.L800A0DF4:
    lui $v1, %hi(D_800B82CC)
    lh $v1, %lo(D_800B82CC)($v1)
    nop
    slt $v0, $t1, $v1
    beq $v0, $zero, .L800A0E14
     addiu $t1, $t1, 0x1
    addu $t1, $v1, $zero
    addiu $t1, $t1, 0x1
.L800A0E14:
    addu $t0, $zero, $zero
    lui $a1, %hi(racers)
    addiu $a1, $a1, %lo(racers)
    addiu $v1, $sp, 0x10
    addu $a2, $a1, $zero
.L800A0E28:
    lh $v0, 0x70($a1)
    nop
    bne $v0, $zero, .L800A0E4C
     nop
    sw $t0, 0x20($v1)
    lh $v0, 0x0($a2)
    addiu $t3, $t3, 0x1
    sw $v0, 0x38($v1)
    addiu $v1, $v1, 0x4
.L800A0E4C:
    lh $v0, 0x114($a1)
    nop
    bne $v0, $zero, .L800A0E70
     addiu $a0, $t0, 0x1
    sw $a0, 0x20($v1)
    lh $v0, 0xA4($a2)
    addiu $t3, $t3, 0x1
    sw $v0, 0x38($v1)
    addiu $v1, $v1, 0x4
.L800A0E70:
    lh $v0, 0x1B8($a1)
    nop
    bne $v0, $zero, .L800A0E94
     addiu $a0, $t0, 0x2
    sw $a0, 0x20($v1)
    lh $v0, 0x148($a2)
    addiu $t3, $t3, 0x1
    sw $v0, 0x38($v1)
    addiu $v1, $v1, 0x4
.L800A0E94:
    addiu $a2, $a2, 0x1EC
    addiu $t0, $t0, 0x3
    slti $v0, $t0, 0x6
    bne $v0, $zero, .L800A0E28
     addiu $a1, $a1, 0x1EC
    blez $t3, .L800A107C
     addu $t0, $zero, $zero
    addiu $t2, $sp, 0x10
    addu $t5, $t2, $zero
.L800A0EB8:
    addiu $v0, $t3, -0x1
    blez $v0, .L800A106C
     addu $a3, $zero, $zero
    addu $a0, $t5, $zero
    addu $t4, $v0, $zero
    andi $v1, $t4, 0x3
    beq $v1, $zero, .L800A0F9C
     addu $a2, $t2, $zero
    slti $v0, $v1, 0x2
    bne $v0, $zero, .L800A0F5C
     slti $v0, $v1, 0x3
    bne $v0, $zero, .L800A0F24
     nop
    lw $a1, 0x38($a0)
    lw $v1, 0x38($t2)
    nop
    slt $v0, $a1, $v1
    beq $v0, $zero, .L800A0F1C
     nop
    sw $v1, 0x38($a0)
    lw $v0, 0x20($t2)
    sw $a1, 0x38($t2)
    lw $v1, 0x20($a0)
    sw $v0, 0x20($a0)
    sw $v1, 0x20($t2)
.L800A0F1C:
    addiu $a0, $a0, 0x4
    addiu $a3, $zero, 0x1
.L800A0F24:
    lw $a1, 0x38($a0)
    lw $v1, 0x38($a2)
    nop
    slt $v0, $a1, $v1
    beq $v0, $zero, .L800A0F54
     nop
    sw $v1, 0x38($a0)
    lw $v0, 0x20($a2)
    sw $a1, 0x38($a2)
    lw $v1, 0x20($a0)
    sw $v0, 0x20($a0)
    sw $v1, 0x20($a2)
.L800A0F54:
    addiu $a0, $a0, 0x4
    addiu $a3, $a3, 0x1
.L800A0F5C:
    lw $a1, 0x38($a0)
    lw $v1, 0x38($a2)
    nop
    slt $v0, $a1, $v1
    beq $v0, $zero, .L800A0F8C
     nop
    sw $v1, 0x38($a0)
    lw $v0, 0x20($a2)
    sw $a1, 0x38($a2)
    lw $v1, 0x20($a0)
    sw $v0, 0x20($a0)
    sw $v1, 0x20($a2)
.L800A0F8C:
    addiu $a3, $a3, 0x1
    slt $v0, $a3, $t4
    beq $v0, $zero, .L800A106C
     addiu $a0, $a0, 0x4
.L800A0F9C:
    lw $a1, 0x38($a0)
    lw $v1, 0x38($a2)
    nop
    slt $v0, $a1, $v1
    beq $v0, $zero, .L800A0FCC
     nop
    sw $v1, 0x38($a0)
    lw $v0, 0x20($a2)
    sw $a1, 0x38($a2)
    lw $v1, 0x20($a0)
    sw $v0, 0x20($a0)
    sw $v1, 0x20($a2)
.L800A0FCC:
    lw $a1, 0x3C($a0)
    lw $v1, 0x38($a2)
    nop
    slt $v0, $a1, $v1
    beq $v0, $zero, .L800A0FFC
     nop
    sw $v1, 0x3C($a0)
    lw $v0, 0x20($a2)
    sw $a1, 0x38($a2)
    lw $v1, 0x24($a0)
    sw $v0, 0x24($a0)
    sw $v1, 0x20($a2)
.L800A0FFC:
    lw $a1, 0x40($a0)
    lw $v1, 0x38($a2)
    nop
    slt $v0, $a1, $v1
    beq $v0, $zero, .L800A102C
     nop
    sw $v1, 0x40($a0)
    lw $v0, 0x20($a2)
    sw $a1, 0x38($a2)
    lw $v1, 0x28($a0)
    sw $v0, 0x28($a0)
    sw $v1, 0x20($a2)
.L800A102C:
    lw $a1, 0x44($a0)
    lw $v1, 0x38($a2)
    nop
    slt $v0, $a1, $v1
    beq $v0, $zero, .L800A105C
     nop
    sw $v1, 0x44($a0)
    lw $v0, 0x20($a2)
    sw $a1, 0x38($a2)
    lw $v1, 0x2C($a0)
    sw $v0, 0x2C($a0)
    sw $v1, 0x20($a2)
.L800A105C:
    addiu $a3, $a3, 0x4
    slt $v0, $a3, $t4
    bne $v0, $zero, .L800A0F9C
     addiu $a0, $a0, 0x10
.L800A106C:
    addiu $t0, $t0, 0x1
    slt $v0, $t0, $t3
    bne $v0, $zero, .L800A0EB8
     addiu $t2, $t2, 0x4
.L800A107C:
    blez $t3, .L800A11D8
     addu $t0, $zero, $zero
    lui $t4, %hi(racers)
    addiu $t4, $t4, %lo(racers)
    andi $v1, $t3, 0x3
    beq $v1, $zero, .L800A1138
     addiu $a3, $sp, 0x10
    slti $v0, $v1, 0x2
    bne $v0, $zero, .L800A1104
     slti $v0, $v1, 0x3
    bne $v0, $zero, .L800A10D8
     nop
    addiu $a3, $sp, 0x14
    lw $v1, 0x30($sp)
    addiu $t0, $zero, 0x1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $t4
    sh $t1, 0x70($v0)
    addiu $t1, $t1, 0x1
.L800A10D8:
    lw $v1, 0x20($a3)
    addiu $a3, $a3, 0x4
    addiu $t0, $t0, 0x1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $t4
    sh $t1, 0x70($v0)
    addiu $t1, $t1, 0x1
.L800A1104:
    lw $v1, 0x20($a3)
    addiu $a3, $a3, 0x4
    addiu $t0, $t0, 0x1
    slt $t2, $t0, $t3
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $t4
    sh $t1, 0x70($v0)
    beq $t2, $zero, .L800A11D8
     addiu $t1, $t1, 0x1
.L800A1138:
    addiu $a0, $t1, 0x1
    addiu $a1, $t1, 0x2
    addiu $a2, $t1, 0x3
    lw $v1, 0x20($a3)
    addiu $t0, $t0, 0x4
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $t4
    sh $t1, 0x70($v0)
    lw $v1, 0x24($a3)
    slt $t2, $t0, $t3
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $t4
    sh $a0, 0x70($v0)
    lw $v1, 0x28($a3)
    addiu $t1, $t1, 0x4
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $t4
    sh $a1, 0x70($v0)
    lw $v1, 0x2C($a3)
    addiu $a3, $a3, 0x10
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $t4
    bne $t2, $zero, .L800A1138
     sh $a2, 0x70($v0)
.L800A11D8:
    addiu $v0, $zero, 0xE4
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    addiu $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    lui $v0, %hi(D_8009CAE0)
    lbu $v0, %lo(D_8009CAE0)($v0)
    nop
    bne $v0, $zero, .L800A1214
     nop
    jal RunResultScreen
     nop
.L800A1214:
    lui $v0, %hi(D_800B7F98)
    lbu $v0, %lo(D_800B7F98)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_8009CAF1)
    sb $v0, %lo(D_8009CAF1)($at)
    lw $ra, 0xCC($sp)
    lw $fp, 0xC8($sp)
    lw $s7, 0xC4($sp)
    lw $s6, 0xC0($sp)
    lw $s5, 0xBC($sp)
    lw $s4, 0xB8($sp)
    lw $s3, 0xB4($sp)
    lw $s2, 0xB0($sp)
    lw $s1, 0xAC($sp)
    lw $s0, 0xA8($sp)
    addiu $sp, $sp, 0xD0
    jr $ra
     nop

# @routine chocobo 800A1260 DrawCourseModelsInView
# WHAT IT DOES: draws the models that stand along the part of the course in view.
# HOW: the course is a ring, so a view over its end is drawn in two parts.
# Entry: nothing. Exit: nothing.
.section .text.DrawCourseModelsInView, "ax", @progbits
.globl DrawCourseModelsInView
DrawCourseModelsInView:
    lui $v0, %hi(race_course)
    lw $v0, %lo(race_course)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $s0, 0x0($v0)
    lui $v0, %hi(view_first_segment)
    lw $v0, %lo(view_first_segment)($v0)
    nop
    addu $v0, $v0, $s0
    div $zero, $v0, $s0
    bne $s0, $zero, .L800A12A0
     nop
    break 7
.L800A12A0:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L800A12B8
     lui $at, 0x8000
    bne $v0, $at, .L800A12B8
     nop
    break 6
.L800A12B8:
    mfhi $s2
    lui $v0, %hi(view_last_segment)
    lw $v0, %lo(view_last_segment)($v0)
    nop
    addu $v0, $v0, $s0
    div $zero, $v0, $s0
    bne $s0, $zero, .L800A12DC
     nop
    break 7
.L800A12DC:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L800A12F4
     lui $at, 0x8000
    bne $v0, $at, .L800A12F4
     nop
    break 6
.L800A12F4:
    mfhi $s1
    jal PushMatrix
     nop
    slt $v0, $s1, $s2
    beq $v0, $zero, .L800A1320
     addu $a0, $zero, $zero
    jal DrawCourseModels
     addu $a1, $s1, $zero
    addu $a0, $s2, $zero
    j .L800A1328
     addu $a1, $s0, $zero
.L800A1320:
    addu $a0, $s2, $zero
    addu $a1, $s1, $zero
.L800A1328:
    jal DrawCourseModels
     nop
    jal PopMatrix
     nop
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine chocobo 800A1354 DrawCourseModels
# WHAT IT DOES: puts the standing models of some steps of the course on the list of models to draw, and moves them on.
# HOW: one that the geometry processor cannot place on the screen is left out, and its animation waits. At the end of its
#      animation a model begins again or keeps its last picture, as its flags say.
# Entry: the first step and the one after the last. Exit: nothing.
.section .text.DrawCourseModels, "ax", @progbits
.globl DrawCourseModels
DrawCourseModels:
    addiu $sp, $sp, -0x38
    sw $s5, 0x2C($sp)
    addu $s5, $a1, $zero
    sw $s2, 0x20($sp)
    addu $s2, $a0, $zero
    slt $v0, $s2, $s5
    sw $ra, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s1, 0x1C($sp)
    beq $v0, $zero, .L800A1550
     sw $s0, 0x18($sp)
    lui $s6, %hi(race_models)
    addiu $s6, $s6, %lo(race_models)
    sll $v0, $s2, 1
    addu $v0, $v0, $s2
    sll $s4, $v0, 3
.L800A139C:
    lui $v0, %hi(course_segments)
    lw $v0, %lo(course_segments)($v0)
    nop
    addu $v0, $s4, $v0
    lbu $v0, 0x11($v0)
    nop
    beq $v0, $zero, .L800A1540
     sll $v0, $v0, 4
    lui $v1, %hi(race_course)
    lw $v1, %lo(race_course)($v1)
    nop
    lw $v1, 0x40($v1)
    addiu $v0, $v0, -0x10
    addu $s0, $v1, $v0
    lbu $a0, 0xF($s0)
    lwc2 $0, 0x0($s0)
    lwc2 $1, 0x4($s0)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    lw $v1, 0x0($s6)
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    lw $v1, 0x4($v1)
    sll $s1, $v0, 2
    addu $a0, $v1, $s1
    lhu $v1, 0x1A($a0)
    lw $v0, 0x1C($a0)
    nop
    addu $s3, $v0, $v1
    addiu $v0, $sp, 0x10
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($v0)
    lw $v0, 0x10($sp)
    nop
    bltz $v0, .L800A1540
     nop
    lh $v0, 0x0($s0)
    nop
    sw $v0, 0x8($a0)
    lh $v0, 0x2($s0)
    nop
    sw $v0, 0xC($a0)
    lh $v0, 0x4($s0)
    nop
    sw $v0, 0x10($a0)
    lbu $v0, 0xC($s0)
    nop
    sb $v0, 0x5($a0)
    lbu $v0, 0xD($s0)
    nop
    sb $v0, 0x6($a0)
    lbu $v0, 0xE($s0)
    jal PushMatrix
     sb $v0, 0x7($a0)
    lui $a1, %hi(race_view)
    addiu $a1, $a1, %lo(race_view)
    addu $a2, $zero, $zero
    lw $v0, 0x0($s6)
    lh $a3, 0xA($s0)
    lw $a0, 0x4($v0)
    addiu $v0, $zero, 0x3
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    jal ModelPose
     addu $a0, $a0, $s1
    lui $a0, %hi(drawn_model_count)
    addiu $a0, $a0, %lo(drawn_model_count)
    lw $v1, 0x0($a0)
    lw $a1, 0x0($s6)
    addiu $v0, $v1, 0x1
    sw $v0, 0x0($a0)
    lw $v0, 0x4($a1)
    sll $v1, $v1, 2
    addu $v0, $v0, $s1
    lui $at, %hi(drawn_models)
    addu $at, $at, $v1
    sw $v0, %lo(drawn_models)($at)
    jal PopMatrix
     nop
    lhu $v0, 0xA($s0)
    lhu $v1, 0x8($s0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0xA($s0)
    sll $v0, $v0, 16
    lhu $v1, 0x0($s3)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A152C
     nop
    lhu $v0, 0x6($s0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800A1528
     addiu $v0, $v1, -0x1
    j .L800A152C
     sh $zero, 0xA($s0)
.L800A1528:
    sh $v0, 0xA($s0)
.L800A152C:
    lh $v0, 0xA($s0)
    nop
    bgez $v0, .L800A1540
     nop
    sh $zero, 0xA($s0)
.L800A1540:
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $s5
    bne $v0, $zero, .L800A139C
     addiu $s4, $s4, 0x18
.L800A1550:
    lw $ra, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine chocobo 800A157C ResetRacerModelAngles
# WHAT IT DOES: turns the models of the six racers and their riders the way they stand at the start.
# HOW: writes the three angles of both models of each racer.
# Entry: nothing. Exit: nothing.
.section .text.ResetRacerModelAngles, "ax", @progbits
.globl ResetRacerModelAngles
ResetRacerModelAngles:
    addu $a3, $zero, $zero
    lui $t0, %hi(race_models)
    addiu $t0, $t0, %lo(race_models)
    addiu $t2, $zero, 0xC0
    addiu $t1, $zero, 0x80
    lui $a2, %hi(racers)
    addiu $a2, $a2, %lo(racers)
.L800A1598:
    addiu $a3, $a3, 0x1
    lh $v0, 0x92($a2)
    lh $v1, 0x90($a2)
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    lw $v0, 0x0($t0)
    sll $a0, $a0, 2
    lw $a1, 0x4($v0)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a0, $a1, $a0
    addu $v0, $v0, $a1
    sb $t2, 0x5($a0)
    sb $t2, 0x5($v0)
    lw $v0, 0x0($t0)
    lh $v1, 0x90($a2)
    lw $a1, 0x4($v0)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    sb $zero, 0x6($a0)
    addu $v0, $v0, $a1
    sb $zero, 0x6($v0)
    lw $v0, 0x0($t0)
    lh $v1, 0x90($a2)
    lw $a1, 0x4($v0)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    sb $t1, 0x7($a0)
    addu $v0, $v0, $a1
    sb $t1, 0x7($v0)
    slti $v0, $a3, 0x6
    bne $v0, $zero, .L800A1598
     addiu $a2, $a2, 0xA4
    jr $ra
     nop
