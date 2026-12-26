# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine jet 800A2BE0 CoasterSetUpCamera
# WHAT IT DOES: Sets the camera up: its first place and the tracks it can ride on.
# HOW: Takes the tables of the loaded file over, chooses track 0 and switches the pad to playing.
# Entry: nothing. Exit: coaster_start_place, coaster_track_offsets, coaster_track_lengths and coaster_is_playing are set.
.section .text.CoasterSetUpCamera, "ax", @progbits
.globl CoasterSetUpCamera
CoasterSetUpCamera:
    addiu $sp, $sp, -0x18
    addiu $v0, $zero, -0x1B76
    lui $at, %hi(D_800A83CC)
    sw $v0, %lo(D_800A83CC)($at)
    ori $v0, $zero, 0xC8
    lui $v1, %hi(coaster_loaded_track_lengths)
    lw $v1, %lo(coaster_loaded_track_lengths)($v1)
    lui $a0, %hi(coaster_loaded_track_offsets)
    lw $a0, %lo(coaster_loaded_track_offsets)($a0)
    ori $a1, $zero, 0x3
    sw $ra, 0x10($sp)
    lui $at, %hi(coaster_start_place)
    sw $zero, %lo(coaster_start_place)($at)
    lui $at, %hi(D_800A83D0)
    sw $v0, %lo(D_800A83D0)($at)
    lui $at, %hi(coaster_track_offsets)
    sw $a0, %lo(coaster_track_offsets)($at)
    lui $at, %hi(coaster_track_lengths)
    sw $v1, %lo(coaster_track_lengths)($at)
    jal CoasterChooseTrack
     addu $a0, $zero, $zero
    ori $v0, $zero, 0x1
    lui $at, %hi(coaster_is_playing)
    sb $v0, %lo(coaster_is_playing)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine jet 800A2C50 CoasterMoveCar
# WHAT IT DOES: Moves the car on by one frame and lets the camera look along the track from it.
# HOW: The slope of the track changes the speed: it is slowed down above 43000 and gets faster below 120000. The
#      view's matrix is the turn of the track with the signs changed, then the car's lean to the side.
# Entry: nothing. Exit: coaster_car_position, coaster_speed, the car's place coaster_car_place, the camera's place coaster_camera and the view
#      coaster_view.
.section .text.CoasterMoveCar, "ax", @progbits
.globl CoasterMoveCar
CoasterMoveCar:
    addiu $sp, $sp, -0x48
    addiu $a1, $zero, -0x64
    addiu $a2, $sp, 0x10
    sw $s0, 0x38($sp)
    lui $s0, %hi(coaster_car_position)
    addiu $s0, $s0, %lo(coaster_car_position)
    sw $ra, 0x40($sp)
    sw $s1, 0x3C($sp)
    lw $a0, 0x0($s0)
    jal GetTrackPlace
     addiu $a3, $sp, 0x20
    lui $s1, %hi(coaster_speed)
    addiu $s1, $s1, %lo(coaster_speed)
    lw $v0, 0x0($s0)
    lw $v1, 0x0($s1)
    lw $a0, 0x10($sp)
    lw $a1, 0x14($sp)
    lw $a2, 0x18($sp)
    lh $a3, 0x20($sp)
    addu $v0, $v0, $v1
    sw $v0, 0x0($s0)
    lui $at, %hi(coaster_car_place)
    sw $a0, %lo(coaster_car_place)($at)
    lui $at, %hi(D_800A83BC)
    sw $a1, %lo(D_800A83BC)($at)
    lui $at, %hi(D_800A83C0)
    sw $a2, %lo(D_800A83C0)($at)
    bgez $a3, .L800A2CCC
     addu $v0, $a3, $zero
    addiu $v0, $v0, 0x1000
    sh $v0, 0x20($sp)
.L800A2CCC:
    lhu $v0, 0x24($sp)
    lh $a0, 0x20($sp)
    subu $v0, $zero, $v0
    lui $at, %hi(D_800A83A4)
    sh $v0, %lo(D_800A83A4)($at)
    jal rsin
     nop
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 3
    sra $v0, $v0, 31
    subu $v1, $v1, $v0
    blez $v1, .L800A2D28
     ori $v0, $zero, 0xA7F8
    lw $a0, 0x0($s1)
    nop
    slt $v0, $v0, $a0
    beq $v0, $zero, .L800A2D28
     subu $v0, $a0, $v1
    sw $v0, 0x0($s1)
.L800A2D28:
    bgez $v1, .L800A2D50
     lui $v0, 0x1
    lui $a1, %hi(coaster_speed)
    addiu $a1, $a1, %lo(coaster_speed)
    lw $a0, 0x0($a1)
    ori $v0, $v0, 0xD4BF
    slt $v0, $v0, $a0
    bne $v0, $zero, .L800A2D50
     subu $v0, $a0, $v1
    sw $v0, 0x0($a1)
.L800A2D50:
    lw $v0, 0x10($sp)
    lw $v1, 0x14($sp)
    lw $a2, 0x18($sp)
    addiu $a0, $sp, 0x28
    lui $at, %hi(coaster_camera)
    sw $v0, %lo(coaster_camera)($at)
    lhu $v0, 0x20($sp)
    lui $s1, %hi(coaster_view)
    addiu $s1, $s1, %lo(coaster_view)
    lui $at, %hi(D_800A83AC)
    sw $v1, %lo(D_800A83AC)($at)
    lhu $v1, 0x22($sp)
    addu $a1, $s1, $zero
    sh $zero, 0x2C($sp)
    lui $at, %hi(D_800A83B0)
    sw $a2, %lo(D_800A83B0)($at)
    subu $v0, $zero, $v0
    subu $v1, $zero, $v1
    sh $v0, 0x28($sp)
    jal RotMatrix
     sh $v1, 0x2A($sp)
    lui $a0, %hi(coaster_lean)
    addiu $a0, $a0, %lo(coaster_lean)
    lui $s0, %hi(coaster_lean_matrix)
    addiu $s0, $s0, %lo(coaster_lean_matrix)
    jal RotMatrix
     addu $a1, $s0, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    jal CompMatrix
     addu $a2, $a1, $zero
    lw $ra, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine jet 800A2DE4 CoasterChooseTrack
# WHAT IT DOES: Chooses one of the loaded tracks.
# HOW: The length is always that of the first track, whichever is chosen.
# Entry: the number of the track, and a value not used. Exit: coaster_chosen_track is its first place, coaster_track_length the length.
.section .text.CoasterChooseTrack, "ax", @progbits
.globl CoasterChooseTrack
CoasterChooseTrack:
    andi $a0, $a0, 0xFF
    lui $v0, %hi(coaster_track_offsets)
    lw $v0, %lo(coaster_track_offsets)($v0)
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    lw $v1, 0x0($a0)
    lui $v0, %hi(coaster_tracks)
    lw $v0, %lo(coaster_tracks)($v0)
    lui $a0, %hi(coaster_track_lengths)
    lw $a0, %lo(coaster_track_lengths)($a0)
    addu $v0, $v0, $v1
    lui $at, %hi(coaster_chosen_track)
    sw $v0, %lo(coaster_chosen_track)($at)
    lw $v0, 0x0($a0)
    nop
    lui $at, %hi(coaster_track_length)
    sw $v0, %lo(coaster_track_length)($at)
    jr $ra
     nop

# @routine jet 800A2E30 CoasterDoNothing
# WHAT IT DOES: Nothing; nothing calls it either.
# HOW: It is empty.
# Entry: nothing. Exit: nothing.
.section .text.CoasterDoNothing, "ax", @progbits
.globl CoasterDoNothing
CoasterDoNothing:
    jr $ra
     nop

# @routine jet 800A2E38 CoasterReadPad
# WHAT IT DOES: Reads the pad: it moves the sight, fires the beams and pauses the ride.
# HOW: The sight moves by 5 and stays within 320 by 240. The beams fire in every second frame while the button is held.
#      That costs power, which comes back while it is not. With coaster_is_playing at 0 the pad moves the fog, the point
#      coaster_test_point and the speed instead; nothing sets that. Start pauses or goes on, once for each press.
# Entry: nothing. Exit: the sight, coaster_is_firing, coaster_power, coaster_beam_phase and coaster_is_paused.
.section .text.CoasterReadPad, "ax", @progbits
.globl CoasterReadPad
CoasterReadPad:
    addiu $sp, $sp, -0x30
    ori $a0, $zero, 0x1
    sw $ra, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    jal PadReadBoth
     sw $s0, 0x20($sp)
    lui $v1, %hi(coaster_is_paused)
    lbu $v1, %lo(coaster_is_paused)($v1)
    nop
    bne $v1, $zero, .L800A32C0
     addu $s0, $v0, $zero
    lui $v1, %hi(coaster_pad_direction)
    addiu $v1, $v1, %lo(coaster_pad_direction)
    andi $a1, $s0, 0x8000
    sw $zero, 0x0($v1)
    lui $at, %hi(coaster_pad_unread)
    sw $zero, %lo(coaster_pad_unread)($at)
    beq $a1, $zero, .L800A2E90
     andi $a0, $s0, 0x2000
    ori $v0, $zero, 0x4
    sw $v0, 0x0($v1)
.L800A2E90:
    beq $a0, $zero, .L800A2E9C
     ori $v0, $zero, 0x6
    sw $v0, 0x0($v1)
.L800A2E9C:
    andi $v0, $s0, 0x1000
    beq $v0, $zero, .L800A2EC4
     ori $v0, $zero, 0x8
    beq $a1, $zero, .L800A2EB8
     sw $v0, 0x0($v1)
    ori $v0, $zero, 0x7
    sw $v0, 0x0($v1)
.L800A2EB8:
    beq $a0, $zero, .L800A2EC4
     ori $v0, $zero, 0x9
    sw $v0, 0x0($v1)
.L800A2EC4:
    andi $v0, $s0, 0x4000
    beq $v0, $zero, .L800A2EFC
     ori $v0, $zero, 0x2
    lui $v1, %hi(coaster_pad_direction)
    addiu $v1, $v1, %lo(coaster_pad_direction)
    sw $v0, 0x0($v1)
    andi $v0, $s0, 0x8000
    beq $v0, $zero, .L800A2EEC
     ori $v0, $zero, 0x1
    sw $v0, 0x0($v1)
.L800A2EEC:
    andi $v0, $s0, 0x2000
    beq $v0, $zero, .L800A2EFC
     ori $v0, $zero, 0x3
    sw $v0, 0x0($v1)
.L800A2EFC:
    lui $v1, %hi(coaster_is_playing)
    lbu $v1, %lo(coaster_is_playing)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A30DC
     andi $v0, $s0, 0x4000
    beq $v0, $zero, .L800A2F34
     andi $v0, $s0, 0x1000
    lui $v1, %hi(coaster_sight_y)
    addiu $v1, $v1, %lo(coaster_sight_y)
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x5
    sh $v0, 0x0($v1)
    andi $v0, $s0, 0x1000
.L800A2F34:
    beq $v0, $zero, .L800A2F58
     andi $v0, $s0, 0x8000
    lui $v1, %hi(coaster_sight_y)
    addiu $v1, $v1, %lo(coaster_sight_y)
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, -0x5
    sh $v0, 0x0($v1)
    andi $v0, $s0, 0x8000
.L800A2F58:
    beq $v0, $zero, .L800A2F7C
     andi $v0, $s0, 0x2000
    lui $v1, %hi(coaster_sight_x)
    addiu $v1, $v1, %lo(coaster_sight_x)
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, -0x5
    sh $v0, 0x0($v1)
    andi $v0, $s0, 0x2000
.L800A2F7C:
    beq $v0, $zero, .L800A2F9C
     nop
    lui $v1, %hi(coaster_sight_x)
    addiu $v1, $v1, %lo(coaster_sight_x)
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x5
    sh $v0, 0x0($v1)
.L800A2F9C:
    lui $s2, %hi(coaster_is_firing)
    addiu $s2, $s2, %lo(coaster_is_firing)
    andi $v0, $s0, 0x20
    beq $v0, $zero, .L800A3048
     sb $zero, 0x0($s2)
    lui $s1, %hi(coaster_power)
    addiu $s1, $s1, %lo(coaster_power)
    lbu $a0, 0x0($s1)
    jal SetBeamSound
     nop
    lh $v0, 0x0($s1)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x9
    bne $v0, $zero, .L800A2FE0
     addiu $v0, $v1, -0x1
    sh $v0, 0x0($s1)
.L800A2FE0:
    lui $v1, %hi(coaster_fire_delay)
    addiu $v1, $v1, %lo(coaster_fire_delay)
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800A3040
     addiu $v0, $v0, -0x1
    lui $v0, 0x8888
    lui $a1, %hi(coaster_beam_phase)
    addiu $a1, $a1, %lo(coaster_beam_phase)
    lbu $a0, 0x0($a1)
    ori $v0, $v0, 0x8889
    addiu $a0, $a0, 0x3
    andi $a0, $a0, 0xFF
    multu $a0, $v0
    ori $v0, $zero, 0x1
    sb $v0, 0x0($v1)
    sb $v0, 0x0($s2)
    mfhi $v1
    srl $v1, $v1, 3
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    subu $a0, $a0, $v0
    j .L800A3074
     sb $a0, 0x0($a1)
.L800A3040:
    j .L800A3074
     sb $v0, 0x0($v1)
.L800A3048:
    jal SetBeamSound
     addu $a0, $zero, $zero
    lui $a0, %hi(coaster_power)
    addiu $a0, $a0, %lo(coaster_power)
    lh $v0, 0x0($a0)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x80
    beq $v0, $zero, .L800A3074
     addiu $v0, $v1, 0x1
    sh $v0, 0x0($a0)
.L800A3074:
    lui $v1, %hi(coaster_sight_x)
    addiu $v1, $v1, %lo(coaster_sight_x)
    lh $v0, 0x0($v1)
    nop
    slti $v0, $v0, 0x141
    bne $v0, $zero, .L800A3094
     ori $v0, $zero, 0x140
    sh $v0, 0x0($v1)
.L800A3094:
    lh $v0, 0x0($v1)
    nop
    bgez $v0, .L800A30A8
     nop
    sh $zero, 0x0($v1)
.L800A30A8:
    lui $v1, %hi(coaster_sight_y)
    addiu $v1, $v1, %lo(coaster_sight_y)
    lh $v0, 0x0($v1)
    nop
    slti $v0, $v0, 0xF1
    bne $v0, $zero, .L800A30C8
     ori $v0, $zero, 0xF0
    sh $v0, 0x0($v1)
.L800A30C8:
    lh $v0, 0x0($v1)
    nop
    bgez $v0, .L800A30DC
     nop
    sh $zero, 0x0($v1)
.L800A30DC:
    lui $v0, %hi(coaster_is_playing)
    lbu $v0, %lo(coaster_is_playing)($v0)
    nop
    bne $v0, $zero, .L800A32C4
     andi $v0, $s0, 0x800
    andi $v0, $s0, 0x4000
    beq $v0, $zero, .L800A3118
     andi $v0, $s0, 0x1000
    lui $v1, %hi(coaster_fog_far)
    addiu $v1, $v1, %lo(coaster_fog_far)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, -0xA
    sw $v0, 0x0($v1)
    andi $v0, $s0, 0x1000
.L800A3118:
    beq $v0, $zero, .L800A313C
     andi $v0, $s0, 0x8000
    lui $v1, %hi(coaster_fog_far)
    addiu $v1, $v1, %lo(coaster_fog_far)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0xA
    sw $v0, 0x0($v1)
    andi $v0, $s0, 0x8000
.L800A313C:
    beq $v0, $zero, .L800A3160
     andi $v0, $s0, 0x2000
    lui $v1, %hi(coaster_fog_near)
    addiu $v1, $v1, %lo(coaster_fog_near)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, -0xA
    sw $v0, 0x0($v1)
    andi $v0, $s0, 0x2000
.L800A3160:
    beq $v0, $zero, .L800A3184
     andi $v0, $s0, 0x40
    lui $v1, %hi(coaster_fog_near)
    addiu $v1, $v1, %lo(coaster_fog_near)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0xA
    sw $v0, 0x0($v1)
    andi $v0, $s0, 0x40
.L800A3184:
    beq $v0, $zero, .L800A31A8
     andi $v0, $s0, 0x10
    lui $v0, %hi(D_800A83E0)
    lw $v0, %lo(D_800A83E0)($v0)
    nop
    addiu $v0, $v0, -0x64
    lui $at, %hi(D_800A83E0)
    sw $v0, %lo(D_800A83E0)($at)
    andi $v0, $s0, 0x10
.L800A31A8:
    beq $v0, $zero, .L800A31CC
     andi $v0, $s0, 0x80
    lui $v0, %hi(D_800A83E0)
    lw $v0, %lo(D_800A83E0)($v0)
    nop
    addiu $v0, $v0, 0x64
    lui $at, %hi(D_800A83E0)
    sw $v0, %lo(D_800A83E0)($at)
    andi $v0, $s0, 0x80
.L800A31CC:
    beq $v0, $zero, .L800A31F0
     andi $v0, $s0, 0x20
    lui $v1, %hi(coaster_test_point)
    addiu $v1, $v1, %lo(coaster_test_point)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, -0x64
    sw $v0, 0x0($v1)
    andi $v0, $s0, 0x20
.L800A31F0:
    beq $v0, $zero, .L800A3214
     andi $v0, $s0, 0x8
    lui $v1, %hi(coaster_test_point)
    addiu $v1, $v1, %lo(coaster_test_point)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x64
    sw $v0, 0x0($v1)
    andi $v0, $s0, 0x8
.L800A3214:
    beq $v0, $zero, .L800A3238
     andi $v0, $s0, 0x2
    lui $v0, %hi(D_800A83DC)
    lw $v0, %lo(D_800A83DC)($v0)
    nop
    addiu $v0, $v0, -0x64
    lui $at, %hi(D_800A83DC)
    sw $v0, %lo(D_800A83DC)($at)
    andi $v0, $s0, 0x2
.L800A3238:
    beq $v0, $zero, .L800A325C
     andi $v0, $s0, 0x4
    lui $v0, %hi(D_800A83DC)
    lw $v0, %lo(D_800A83DC)($v0)
    nop
    addiu $v0, $v0, 0x64
    lui $at, %hi(D_800A83DC)
    sw $v0, %lo(D_800A83DC)($at)
    andi $v0, $s0, 0x4
.L800A325C:
    beq $v0, $zero, .L800A3280
     andi $v0, $s0, 0x1
    lui $v1, %hi(coaster_speed)
    addiu $v1, $v1, %lo(coaster_speed)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x400
    sw $v0, 0x0($v1)
    andi $v0, $s0, 0x1
.L800A3280:
    beq $v0, $zero, .L800A32B0
     andi $v0, $s0, 0x800
    lui $a0, %hi(coaster_speed)
    addiu $a0, $a0, %lo(coaster_speed)
    lw $v1, 0x0($a0)
    nop
    slti $v0, $v1, 0x400
    bne $v0, $zero, .L800A32B0
     andi $v0, $s0, 0x800
    addiu $v0, $v1, -0x400
    sw $v0, 0x0($a0)
    andi $v0, $s0, 0x800
.L800A32B0:
    beq $v0, $zero, .L800A32E8
     nop
    lui $at, %hi(coaster_speed)
    sw $zero, %lo(coaster_speed)($at)
.L800A32C0:
    andi $v0, $s0, 0x800
.L800A32C4:
    beq $v0, $zero, .L800A32E8
     nop
    lui $v1, %hi(coaster_start_frames)
    addiu $v1, $v1, %lo(coaster_start_frames)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    j .L800A32F0
     sw $v0, 0x0($v1)
.L800A32E8:
    lui $at, %hi(coaster_start_frames)
    sw $zero, %lo(coaster_start_frames)($at)
.L800A32F0:
    lui $a0, %hi(coaster_start_frames)
    lw $a0, %lo(coaster_start_frames)($a0)
    ori $v0, $zero, 0x1
    bne $a0, $v0, .L800A3330
     nop
    lui $v1, %hi(coaster_is_paused)
    addiu $v1, $v1, %lo(coaster_is_paused)
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $a0, .L800A3324
     ori $v0, $zero, 0x1
    j .L800A3328
     sb $zero, 0x0($v1)
.L800A3324:
    sb $v0, 0x0($v1)
.L800A3328:
    jal PlayCoasterSound
     ori $a0, $zero, 0x3B
.L800A3330:
    lw $ra, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
