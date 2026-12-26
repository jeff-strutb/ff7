# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine highway 800AD0A4 ShareChaseFastRam
# WHAT IT DOES: gives out the fast RAM and sets up the camera's matrices.
# HOW: a place for each thing that is worked out there. All matrices begin without turn and move.
# Entry: nothing. Exit: the pointers into the fast RAM, chase_camera and its matrices, unit_matrix.
.section .text.ShareChaseFastRam, "ax", @progbits
.globl ShareChaseFastRam
ShareChaseFastRam:
    addiu $sp, $sp, -0x58
    lui $v1, 0x1F80
    ori $v1, $v1, 0xA8
    sw $v1, 0x10($sp)
    lui $v1, 0x1F80
    ori $v1, $v1, 0xC8
    sw $v1, 0x18($sp)
    lui $v1, 0x1F80
    ori $v1, $v1, 0x108
    sw $fp, 0x50($sp)
    lui $fp, 0x1F80
    ori $fp, $fp, 0x110
    lui $t9, 0x1F80
    ori $t9, $t9, 0x118
    lui $t8, 0x1F80
    ori $t8, $t8, 0x120
    sw $s7, 0x4C($sp)
    lui $s7, 0x1F80
    ori $s7, $s7, 0x128
    sw $s6, 0x48($sp)
    lui $s6, 0x1F80
    ori $s6, $s6, 0x130
    sw $s5, 0x44($sp)
    lui $s5, 0x1F80
    ori $s5, $s5, 0x138
    sw $s4, 0x40($sp)
    lui $s4, 0x1F80
    ori $s4, $s4, 0x140
    sw $s3, 0x3C($sp)
    lui $s3, 0x1F80
    ori $s3, $s3, 0x148
    sw $s2, 0x38($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x150
    sw $s1, 0x34($sp)
    lui $s1, 0x1F80
    ori $s1, $s1, 0x158
    lui $t7, 0x1F80
    ori $t7, $t7, 0x160
    lui $t6, 0x1F80
    ori $t6, $t6, 0x164
    lui $t5, 0x1F80
    ori $t5, $t5, 0x168
    lui $t4, 0x1F80
    ori $t4, $t4, 0x16C
    lui $t3, 0x1F80
    ori $t3, $t3, 0x170
    lui $t2, 0x1F80
    ori $t2, $t2, 0x174
    lui $t1, 0x1F80
    ori $t1, $t1, 0x178
    lui $t0, 0x1F80
    ori $t0, $t0, 0x17C
    lui $a3, 0x1F80
    ori $a3, $a3, 0x180
    lui $a2, 0x1F80
    sw $v1, 0x20($sp)
    lui $v1, 0x1F80
    ori $v1, $v1, 0x188
    sw $v1, 0x28($sp)
    lw $v1, 0x10($sp)
    ori $a2, $a2, 0x184
    sw $s0, 0x30($sp)
    lui $s0, %hi(chase_no_turn)
    addiu $s0, $s0, %lo(chase_no_turn)
    lui $at, %hi(chase_unread_matrix)
    sw $v1, %lo(chase_unread_matrix)($at)
    lw $v1, 0x18($sp)
    lui $a1, %hi(chase_camera_room)
    addiu $a1, $a1, %lo(chase_camera_room)
    lui $at, %hi(chase_work_matrix)
    sw $v1, %lo(chase_work_matrix)($at)
    lw $v1, 0x20($sp)
    lui $v0, 0x1F80
    sw $ra, 0x54($sp)
    lui $at, %hi(chase_camera)
    sw $a1, %lo(chase_camera)($at)
    lui $at, %hi(chase_work_ram)
    sw $v0, %lo(chase_work_ram)($at)
    lui $at, %hi(chase_fast_ram_copy)
    sw $v0, %lo(chase_fast_ram_copy)($at)
    lui $at, %hi(D_80116330)
    sw $fp, %lo(D_80116330)($at)
    lui $at, %hi(D_80116334)
    sw $t9, %lo(D_80116334)($at)
    lui $at, %hi(D_80116338)
    sw $t8, %lo(D_80116338)($at)
    lui $at, %hi(D_8011633C)
    sw $s7, %lo(D_8011633C)($at)
    lui $at, %hi(D_80116340)
    sw $s6, %lo(D_80116340)($at)
    lui $at, %hi(D_80116344)
    sw $s5, %lo(D_80116344)($at)
    lui $at, %hi(D_80116348)
    sw $s4, %lo(D_80116348)($at)
    lui $at, %hi(split_points)
    sw $v1, %lo(split_points)($at)
    lui $at, %hi(D_8011634C)
    sw $s3, %lo(D_8011634C)($at)
    lw $v1, 0x28($sp)
    lui $at, %hi(D_80116350)
    sw $s2, %lo(D_80116350)($at)
    lui $at, %hi(D_80116354)
    sw $s1, %lo(D_80116354)($at)
    lui $at, %hi(split_points_xy)
    sw $t7, %lo(split_points_xy)($at)
    lui $at, %hi(D_80116370)
    sw $t6, %lo(D_80116370)($at)
    lui $at, %hi(D_80116374)
    sw $t5, %lo(D_80116374)($at)
    lui $at, %hi(D_80116378)
    sw $t4, %lo(D_80116378)($at)
    lui $at, %hi(D_8011637C)
    sw $t3, %lo(D_8011637C)($at)
    lui $at, %hi(D_80116380)
    sw $t2, %lo(D_80116380)($at)
    lui $at, %hi(D_80116384)
    sw $t1, %lo(D_80116384)($at)
    lui $at, %hi(D_80116388)
    sw $t0, %lo(D_80116388)($at)
    lui $at, %hi(D_8011638C)
    sw $a3, %lo(D_8011638C)($at)
    lui $at, %hi(D_80116390)
    sw $a2, %lo(D_80116390)($at)
    lui $at, %hi(D_80116394)
    sw $v1, %lo(D_80116394)($at)
    jal RotMatrix
     addu $a0, $s0, $zero
    lui $a1, %hi(chase_camera)
    lw $a1, %lo(chase_camera)($a1)
    addu $a0, $s0, $zero
    jal RotMatrix
     addiu $a1, $a1, 0x20
    lui $a1, %hi(chase_camera)
    lw $a1, %lo(chase_camera)($a1)
    addu $a0, $s0, $zero
    jal RotMatrix
     addiu $a1, $a1, 0x40
    lui $s1, %hi(chase_no_move)
    addiu $s1, $s1, %lo(chase_no_move)
    lui $a0, %hi(chase_camera)
    lw $a0, %lo(chase_camera)($a0)
    jal TransMatrix
     addu $a1, $s1, $zero
    lui $a0, %hi(chase_camera)
    lw $a0, %lo(chase_camera)($a0)
    addu $a1, $s1, $zero
    jal TransMatrix
     addiu $a0, $a0, 0x20
    lui $a0, %hi(chase_camera)
    lw $a0, %lo(chase_camera)($a0)
    addu $a1, $s1, $zero
    jal TransMatrix
     addiu $a0, $a0, 0x40
    lui $a0, %hi(chase_camera)
    lw $a0, %lo(chase_camera)($a0)
    addu $a1, $s1, $zero
    jal TransMatrix
     addiu $a0, $a0, 0x60
    addu $a0, $s0, $zero
    lui $s0, %hi(unit_matrix)
    addiu $s0, $s0, %lo(unit_matrix)
    jal RotMatrix
     addu $a1, $s0, $zero
    addu $a0, $s0, $zero
    jal TransMatrix
     addu $a1, $s1, $zero
    lw $ra, 0x54($sp)
    lw $fp, 0x50($sp)
    lw $s7, 0x4C($sp)
    lw $s6, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine highway 800AD374 MakeHighwayBackdrop
# WHAT IT DOES: makes the four things that stand far away.
# HOW: four objects of the models 174, 165, 163 and 167 at the root's own place.
# Entry: nothing. Exit: backdrop_first, backdrop_second, backdrop_third, backdrop_fourth.
.section .text.MakeHighwayBackdrop, "ax", @progbits
.globl MakeHighwayBackdrop
MakeHighwayBackdrop:
    addiu $sp, $sp, -0x38
    ori $a0, $zero, 0xAE
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    sw $s0, 0x30($sp)
    lui $s0, %hi(chase_root_object)
    addiu $s0, $s0, %lo(chase_root_object)
    sw $ra, 0x34($sp)
    sw $s0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $zero, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $zero, 0x24($sp)
    jal MakeChaseObject
     sw $zero, 0x28($sp)
    ori $a0, $zero, 0xA5
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    lui $at, %hi(backdrop_first)
    sw $v0, %lo(backdrop_first)($at)
    sw $s0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $zero, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $zero, 0x24($sp)
    jal MakeChaseObject
     sw $zero, 0x28($sp)
    ori $a0, $zero, 0xA3
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    lui $at, %hi(backdrop_second)
    sw $v0, %lo(backdrop_second)($at)
    sw $s0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $zero, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $zero, 0x24($sp)
    jal MakeChaseObject
     sw $zero, 0x28($sp)
    ori $a0, $zero, 0xA7
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    lui $at, %hi(backdrop_third)
    sw $v0, %lo(backdrop_third)($at)
    sw $s0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $zero, 0x1C($sp)
    sw $zero, 0x20($sp)
    sw $zero, 0x24($sp)
    jal MakeChaseObject
     sw $zero, 0x28($sp)
    lui $at, %hi(backdrop_fourth)
    sw $v0, %lo(backdrop_fourth)($at)
    lw $ra, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine highway 800AD47C DrawChaseBackdrop
# WHAT IT DOES: draws the things far away that are to be seen.
# HOW: a switch for each. Three have textures, the last has none.
# Entry: frame = the frame. Exit: their packets.
.section .text.DrawChaseBackdrop, "ax", @progbits
.globl DrawChaseBackdrop
DrawChaseBackdrop:
    lui $v0, %hi(backdrop_first_shown)
    lbu $v0, %lo(backdrop_first_shown)($v0)
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    ori $s1, $zero, 0x1
    bne $v0, $s1, .L800AD4B0
     sw $ra, 0x18($sp)
    lui $a1, %hi(backdrop_first)
    lw $a1, %lo(backdrop_first)($a1)
    jal DrawChaseTown
     addiu $a2, $zero, -0x1F4
.L800AD4B0:
    lui $v0, %hi(backdrop_second_shown)
    lbu $v0, %lo(backdrop_second_shown)($v0)
    nop
    bne $v0, $s1, .L800AD4D4
     addu $a0, $s0, $zero
    lui $a1, %hi(backdrop_second)
    lw $a1, %lo(backdrop_second)($a1)
    jal DrawChaseTown
     addiu $a2, $zero, -0x12C
.L800AD4D4:
    lui $v0, %hi(backdrop_third_shown)
    lbu $v0, %lo(backdrop_third_shown)($v0)
    nop
    bne $v0, $s1, .L800AD4F8
     addu $a0, $s0, $zero
    lui $a1, %hi(backdrop_third)
    lw $a1, %lo(backdrop_third)($a1)
    jal DrawChaseTown
     addu $a2, $zero, $zero
.L800AD4F8:
    lui $v0, %hi(backdrop_fourth_shown)
    lbu $v0, %lo(backdrop_fourth_shown)($v0)
    nop
    bne $v0, $s1, .L800AD51C
     addu $a0, $s0, $zero
    lui $a1, %hi(backdrop_fourth)
    lw $a1, %lo(backdrop_fourth)($a1)
    jal DrawChaseSky
     addiu $a2, $zero, -0x1F4
.L800AD51C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine highway 800AD534 ResetHighwayGame
# WHAT IT DOES: sets the values a new chase begins with.
# HOW: the light, the mist, the speed, the counters, full strength for all five, the switches, the list of events.
#      The mist is set from the values before they are written.
# Entry: chase_in_arcade = the kind of chase. Exit: the values.
.section .text.ResetHighwayGame, "ax", @progbits
.globl ResetHighwayGame
ResetHighwayGame:
    addiu $sp, $sp, -0x38
    sw $ra, 0x30($sp)
    lui $a1, %hi(D_800A0050)
    addiu $a1, $a1, %lo(D_800A0050)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0x10($sp)
    sw $v1, 0x14($sp)
    sw $a0, 0x18($sp)
    lw $v0, 0xC($a1)
    lw $v1, 0x10($a1)
    lw $a0, 0x14($a1)
    sw $v0, 0x1C($sp)
    sw $v1, 0x20($sp)
    sw $a0, 0x24($sp)
    lw $v0, 0x18($a1)
    lw $v1, 0x1C($a1)
    sw $v0, 0x28($sp)
    sw $v1, 0x2C($sp)
    jal SetLightMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(mist_start)
    lw $a0, %lo(mist_start)($a0)
    lui $a1, %hi(chase_view_reach)
    lw $a1, %lo(chase_view_reach)($a1)
    jal SetFogNearFar
     ori $a2, $zero, 0x12C
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    addu $v1, $zero, $zero
    ori $v0, $zero, 0x1964
    lui $at, %hi(mist_start)
    sw $v0, %lo(mist_start)($at)
    ori $v0, $zero, 0x2CEC
    lui $at, %hi(chase_view_reach)
    sw $v0, %lo(chase_view_reach)($at)
    ori $v0, $zero, 0x41A0
    lui $at, %hi(chase_unread_near)
    sw $v0, %lo(chase_unread_near)($at)
    ori $v0, $zero, 0x4F4C
    lui $at, %hi(chase_unread_far)
    sw $v0, %lo(chase_unread_far)($at)
    ori $v0, $zero, 0x7A
    lui $at, %hi(chase_speed)
    sw $v0, %lo(chase_speed)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(chase_unread_128)
    sw $v0, %lo(chase_unread_128)($at)
    ori $v0, $zero, 0xFFFF
    lui $at, %hi(chase_over)
    sb $zero, %lo(chase_over)($at)
    lui $at, %hi(chase_start_zero_byte)
    sb $zero, %lo(chase_start_zero_byte)($at)
    lui $at, %hi(enemies_stopped)
    sb $zero, %lo(enemies_stopped)($at)
    lui $at, %hi(chase_way_ridden)
    sw $zero, %lo(chase_way_ridden)($at)
    lui $at, %hi(road_pieces_passed)
    sw $zero, %lo(road_pieces_passed)($at)
    lui $at, %hi(piece_part_passed)
    sw $zero, %lo(piece_part_passed)($at)
    lui $at, %hi(pieces_this_frame)
    sw $zero, %lo(pieces_this_frame)($at)
    lui $at, %hi(chase_start_zero_word)
    sw $zero, %lo(chase_start_zero_word)($at)
    lui $at, %hi(motorcycle_volume)
    sw $zero, %lo(motorcycle_volume)($at)
    lui $at, %hi(chase_unread_volume)
    sw $zero, %lo(chase_unread_volume)($at)
    lui $at, %hi(nearest_enemy_volume)
    sw $zero, %lo(nearest_enemy_volume)($at)
    lui $at, %hi(motorcycle_volume_copy)
    sw $zero, %lo(motorcycle_volume_copy)($at)
    lui $at, %hi(sound_first_kept)
    sh $zero, %lo(sound_first_kept)($at)
    lui $at, %hi(sound_second_kept)
    sh $zero, %lo(sound_second_kept)($at)
    lui $at, %hi(chase_strengths)
    sh $v0, %lo(chase_strengths)($at)
    lui $at, %hi(D_80110058)
    sh $v0, %lo(D_80110058)($at)
    lui $at, %hi(D_8011006C)
    sh $v0, %lo(D_8011006C)($at)
    lui $at, %hi(D_8011004E)
    sh $v0, %lo(D_8011004E)($at)
    lui $at, %hi(D_80110062)
    sh $v0, %lo(D_80110062)($at)
.L800AD694:
    lui $at, %hi(chase_strengths)
    addiu $at, $at, %lo(chase_strengths)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    addiu $a0, $a0, 0x1
    lui $at, %hi(D_80110048)
    addiu $at, $at, %lo(D_80110048)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_8011004A)
    addiu $at, $at, %lo(D_8011004A)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_8011004C)
    addiu $at, $at, %lo(D_8011004C)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_8011004D)
    addiu $at, $at, %lo(D_8011004D)
    addu $at, $at, $v1
    sb $a1, 0x0($at)
    lui $at, %hi(D_80110046)
    addiu $at, $at, %lo(D_80110046)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    slti $v0, $a0, 0x5
    bne $v0, $zero, .L800AD694
     addiu $v1, $v1, 0xA
    lui $v1, %hi(chase_in_arcade)
    lbu $v1, %lo(chase_in_arcade)($v1)
    ori $v0, $zero, 0x1
    lui $at, %hi(story_end_going)
    sw $zero, %lo(story_end_going)($at)
    lui $at, %hi(arcade_end_going)
    sw $zero, %lo(arcade_end_going)($at)
    lui $at, %hi(backdrop_first_shown)
    sb $zero, %lo(backdrop_first_shown)($at)
    lui $at, %hi(backdrop_second_shown)
    sb $zero, %lo(backdrop_second_shown)($at)
    lui $at, %hi(backdrop_third_shown)
    sb $zero, %lo(backdrop_third_shown)($at)
    lui $at, %hi(backdrop_fourth_shown)
    sb $zero, %lo(backdrop_fourth_shown)($at)
    lui $at, %hi(chase_camera_way)
    sb $zero, %lo(chase_camera_way)($at)
    lui $at, %hi(chase_fade_level)
    sb $zero, %lo(chase_fade_level)($at)
    lui $at, %hi(chase_fade)
    sb $v0, %lo(chase_fade)($at)
    lui $at, %hi(rider_order_shift)
    sw $zero, %lo(rider_order_shift)($at)
    bne $v1, $zero, .L800AD780
     ori $v0, $zero, 0x1
    lui $v0, %hi(story_chase_events)
    lw $v0, %lo(story_chase_events)($v0)
    nop
    lui $at, %hi(chase_events)
    sw $v0, %lo(chase_events)($at)
    ori $v0, $zero, 0x1
.L800AD780:
    bne $v1, $v0, .L800AD79C
     nop
    lui $v0, %hi(arcade_chase_events)
    lw $v0, %lo(arcade_chase_events)($v0)
    nop
    lui $at, %hi(chase_events)
    sw $v0, %lo(chase_events)($at)
.L800AD79C:
    lw $ra, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine highway 800AD7AC LoadChaseFiles
# WHAT IT DOES: loads the chase's three files.
# HOW: the first holds the pictures; they are taken into the picture memory before the last file comes to the same
#      place. The second holds the models that move.
# Entry: nothing. Exit: the models at 801A0000 and the last file at 80120000.
.section .text.LoadChaseFiles, "ax", @progbits
.globl LoadChaseFiles
LoadChaseFiles:
    addiu $sp, $sp, -0x18
    lui $a2, 0x8012
    lui $a0, %hi(chase_pictures_sector)
    lw $a0, %lo(chase_pictures_sector)($a0)
    lui $a1, %hi(chase_pictures_size)
    lw $a1, %lo(chase_pictures_size)($a1)
    sw $ra, 0x10($sp)
    jal DiscRead
     addu $a3, $zero, $zero
.L800AD7D0:
    jal DiscStep
     nop
    bne $v0, $zero, .L800AD7D0
     nop
    jal LoadChasePictures
     nop
    jal PlaceRoadPictures
     nop
    lui $a2, 0x801A
    lui $a0, %hi(rider_models_sector)
    lw $a0, %lo(rider_models_sector)($a0)
    lui $a1, %hi(rider_models_size)
    lw $a1, %lo(rider_models_size)($a1)
    jal DiscRead
     addu $a3, $zero, $zero
.L800AD80C:
    jal DiscStep
     nop
    bne $v0, $zero, .L800AD80C
     lui $a2, 0x8012
    lui $a0, %hi(chase_last_file_sector)
    lw $a0, %lo(chase_last_file_sector)($a0)
    lui $a1, %hi(chase_last_file_size)
    lw $a1, %lo(chase_last_file_size)($a1)
    jal DiscRead
     addu $a3, $zero, $zero
.L800AD834:
    jal DiscStep
     nop
    bne $v0, $zero, .L800AD834
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
