# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine jet 800A2214 SetUpCoasterGame
# WHAT IT DOES: Sets everything up for a new ride.
# HOW: Lays the work places out in the fast RAM, among them a matrix that turns nothing. Then it sets the displays,
#      loads the files, empties the lists, makes the 100 models from the loaded table and gives the counters, the speed
#      and the fog their first values.
# Entry: nothing. Exit: the globals of the game.
.section .text.SetUpCoasterGame, "ax", @progbits
.globl SetUpCoasterGame
SetUpCoasterGame:
    addiu $sp, $sp, -0x20
    lui $t0, 0x1F80
    ori $t0, $t0, 0x10
    lui $a2, 0x1F80
    ori $a2, $a2, 0x30
    lui $a3, 0x1F80
    ori $a3, $a3, 0x50
    lui $a1, 0x1F80
    ori $a1, $a1, 0x58
    lui $a0, 0x1F80
    ori $a0, $a0, 0x60
    lui $v1, 0x1F80
    ori $v1, $v1, 0x64
    sw $s0, 0x10($sp)
    lui $s0, %hi(coaster_load_stage)
    addiu $s0, $s0, %lo(coaster_load_stage)
    lui $v0, 0x1F80
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $zero, 0x0($s0)
    lui $at, %hi(coaster_fast_ram_copy)
    sw $v0, %lo(coaster_fast_ram_copy)($at)
    lui $at, %hi(coaster_fast_ram)
    sw $v0, %lo(coaster_fast_ram)($at)
    ori $v0, $zero, 0x1000
    lui $at, %hi(coaster_is_paused)
    sb $zero, %lo(coaster_is_paused)($at)
    lui $at, %hi(coaster_work_matrix)
    sw $t0, %lo(coaster_work_matrix)($at)
    lui $at, %hi(coaster_plain_matrix)
    sw $a2, %lo(coaster_plain_matrix)($at)
    lui $at, %hi(coaster_work_vector)
    sw $a3, %lo(coaster_work_vector)($at)
    lui $at, %hi(coaster_second_work_vector)
    sw $a1, %lo(coaster_second_work_vector)($at)
    lui $at, %hi(coaster_work_point)
    sw $a0, %lo(coaster_work_point)($at)
    lui $at, %hi(coaster_second_work_point)
    sw $v1, %lo(coaster_second_work_point)($at)
    sh $v0, 0x0($a2)
    lui $at, %hi(D_1F800032)
    sh $zero, %lo(D_1F800032)($at)
    lui $at, %hi(D_1F800034)
    sh $zero, %lo(D_1F800034)($at)
    lui $at, %hi(D_1F800036)
    sh $zero, %lo(D_1F800036)($at)
    lui $at, %hi(D_1F800038)
    sh $v0, %lo(D_1F800038)($at)
    lui $at, %hi(D_1F80003A)
    sh $zero, %lo(D_1F80003A)($at)
    lui $at, %hi(D_1F80003C)
    sh $zero, %lo(D_1F80003C)($at)
    lui $at, %hi(D_1F80003E)
    sh $zero, %lo(D_1F80003E)($at)
    lui $at, %hi(D_1F800040)
    sh $v0, %lo(D_1F800040)($at)
    jal CoasterSetUpDisplays
     nop
    jal CoasterLoadFiles
     nop
    ori $v0, $zero, 0x99
    sw $v0, 0x0($s0)
    jal SetUpCoasterScenery
     addu $s0, $zero, $zero
    jal SetUpCoasterInstances
     nop
    jal SetUpCoasterModels
     nop
    jal CoasterSetUpCamera
     nop
    jal SetUpCoasterTargets
     nop
    jal CoasterMakeViewPlanes
     nop
    lui $s1, %hi(coaster_model_by_number)
    addiu $s1, $s1, %lo(coaster_model_by_number)
.L800A2344:
    jal CreateCoasterModel
     addu $a0, $s0, $zero
    sw $v0, 0x0($s1)
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x64
    bne $v0, $zero, .L800A2344
     addiu $s1, $s1, 0x4
    ori $v0, $zero, 0x2710
    lui $at, %hi(coaster_speed)
    sw $v0, %lo(coaster_speed)($at)
    ori $v0, $zero, 0x28AA
    lui $at, %hi(coaster_fog_near)
    sw $v0, %lo(coaster_fog_near)($at)
    ori $v0, $zero, 0x37DC
    lui $at, %hi(coaster_fog_far)
    sw $v0, %lo(coaster_fog_far)($at)
    ori $v0, $zero, 0x7F
    lui $at, %hi(coaster_step)
    sw $zero, %lo(coaster_step)($at)
    lui $at, %hi(coaster_car_position)
    sw $zero, %lo(coaster_car_position)($at)
    lui $at, %hi(coaster_score)
    sw $zero, %lo(coaster_score)($at)
    lui $at, %hi(coaster_picture_is_on)
    sb $zero, %lo(coaster_picture_is_on)($at)
    lui $at, %hi(coaster_is_over)
    sb $zero, %lo(coaster_is_over)($at)
    lui $at, %hi(coaster_shot_model)
    sh $zero, %lo(coaster_shot_model)($at)
    lui $at, %hi(coaster_shot_is_shown)
    sb $zero, %lo(coaster_shot_is_shown)($at)
    lui $at, %hi(coaster_shot_turn)
    sh $zero, %lo(coaster_shot_turn)($at)
    lui $at, %hi(D_800EE18E)
    sh $zero, %lo(D_800EE18E)($at)
    lui $at, %hi(D_800EE190)
    sh $zero, %lo(D_800EE190)($at)
    lui $at, %hi(coaster_sound_channel)
    sb $zero, %lo(coaster_sound_channel)($at)
    lui $at, %hi(coaster_unread_volume)
    sw $v0, %lo(coaster_unread_volume)($at)
    lui $at, %hi(coaster_second_unread_volume)
    sw $v0, %lo(coaster_second_unread_volume)($at)
    lui $at, %hi(coaster_car_volume)
    sw $zero, %lo(coaster_car_volume)($at)
    lui $at, %hi(coaster_beam_volume)
    sw $zero, %lo(coaster_beam_volume)($at)
    lui $at, %hi(coaster_shot_frames)
    sh $zero, %lo(coaster_shot_frames)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine jet 800A2420 CoasterLoadFiles
# WHAT IT DOES: Loads the four files of the ride from the disc.
# HOW: Two of them are tables of addresses, which say where the parts of the file behind them lie. The first pair are
#      the pictures, which go to the graphics memory before the second pair, the track and its targets, takes their
#      place at 800F0000. The last file is packed.
# Entry: nothing. Exit: coaster_picture_files and the pointers from coaster_song on are set.
.section .text.CoasterLoadFiles, "ax", @progbits
.globl CoasterLoadFiles
CoasterLoadFiles:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    lui $a1, %hi(D_800A0000)
    addiu $a1, $a1, %lo(D_800A0000)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x13($sp)
    swr $v0, 0x10($sp)
    swl $v1, 0x17($sp)
    swr $v1, 0x14($sp)
    lui $a2, %hi(coaster_picture_files)
    addiu $a2, $a2, %lo(coaster_picture_files)
    lui $a0, %hi(coaster_files)
    lw $a0, %lo(coaster_files)($a0)
    lui $a1, %hi(D_800A8314)
    lw $a1, %lo(D_800A8314)($a1)
    jal DiscRead
     addu $a3, $zero, $zero
.L800A2470:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A2470
     lui $a2, 0x800F
    lui $a0, %hi(D_800A8318)
    lw $a0, %lo(D_800A8318)($a0)
    lui $a1, %hi(D_800A831C)
    lw $a1, %lo(D_800A831C)($a1)
    jal DiscRead
     addu $a3, $zero, $zero
.L800A2498:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A2498
     nop
    jal CoasterLoadPictures
     nop
    lui $a2, %hi(coaster_song)
    addiu $a2, $a2, %lo(coaster_song)
    lui $a0, %hi(D_800A8320)
    lw $a0, %lo(D_800A8320)($a0)
    lui $a1, %hi(D_800A8324)
    lw $a1, %lo(D_800A8324)($a1)
    jal DiscRead
     addu $a3, $zero, $zero
.L800A24D0:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A24D0
     lui $a2, 0x800F
    lui $a0, %hi(D_800A8328)
    lw $a0, %lo(D_800A8328)($a0)
    lui $a1, %hi(D_800A832C)
    lw $a1, %lo(D_800A832C)($a1)
    jal DiscReadPacked
     addu $a3, $zero, $zero
.L800A24F8:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A24F8
     nop
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine jet 800A2518 CoasterLoadPictures
# WHAT IT DOES: Puts the nine loaded pictures into the graphics memory and notes where each picture of the screen is
#      found there.
# HOW: The texture pages go to coaster_picture_pages and the places of the colours to coaster_picture_colours, by the number the drawing
#      routines use: 0 the sight, 1 the beams, 7 and 9 to 11 words and frames, 8 the digits.
# Entry: nothing. Exit: both tables, and coaster_fade_page and coaster_fade_colours for the picture's fading.
.section .text.CoasterLoadPictures, "ax", @progbits
.globl CoasterLoadPictures
CoasterLoadPictures:
    addiu $sp, $sp, -0x38
    sw $s2, 0x30($sp)
    addu $s2, $zero, $zero
    sw $s1, 0x2C($sp)
    lui $s1, %hi(coaster_picture_files)
    addiu $s1, $s1, %lo(coaster_picture_files)
    sw $ra, 0x34($sp)
    sw $s0, 0x28($sp)
.L800A2538:
    lw $s0, 0x0($s1)
    addiu $s1, $s1, 0x4
    addiu $s2, $s2, 0x1
    jal LoadCoasterPictureFile
     addu $a0, $s0, $zero
    jal OpenTIM
     addu $a0, $s0, $zero
    jal ReadTIM
     addiu $a0, $sp, 0x10
    slti $v0, $s2, 0x9
    bne $v0, $zero, .L800A2538
     addu $a0, $zero, $zero
    ori $a1, $zero, 0x2
    ori $a2, $zero, 0x280
    jal GetTPage
     addu $a3, $zero, $zero
    addu $a0, $zero, $zero
    lui $at, %hi(coaster_fade_page)
    sh $v0, %lo(coaster_fade_page)($at)
    jal GetClut
     ori $a1, $zero, 0x1E0
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x280
    lui $at, %hi(coaster_fade_colours)
    sh $v0, %lo(coaster_fade_colours)($at)
    jal GetTPage
     addu $a3, $zero, $zero
    addu $a0, $zero, $zero
    lui $at, %hi(coaster_picture_pages)
    sh $v0, %lo(coaster_picture_pages)($at)
    jal GetClut
     ori $a1, $zero, 0x1E0
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x2C0
    lui $at, %hi(coaster_picture_colours)
    sh $v0, %lo(coaster_picture_colours)($at)
    jal GetTPage
     addu $a3, $zero, $zero
    addu $a0, $zero, $zero
    lui $at, %hi(D_800A8992)
    sh $v0, %lo(D_800A8992)($at)
    jal GetClut
     ori $a1, $zero, 0x1E1
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x2D0
    lui $at, %hi(D_800EE19A)
    sh $v0, %lo(D_800EE19A)($at)
    jal GetTPage
     addu $a3, $zero, $zero
    addu $a0, $zero, $zero
    lui $at, %hi(D_800A8994)
    sh $v0, %lo(D_800A8994)($at)
    jal GetClut
     ori $a1, $zero, 0x1E1
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x2E0
    lui $at, %hi(D_800EE19C)
    sh $v0, %lo(D_800EE19C)($at)
    jal GetTPage
     addu $a3, $zero, $zero
    addu $a0, $zero, $zero
    lui $at, %hi(D_800A8996)
    sh $v0, %lo(D_800A8996)($at)
    jal GetClut
     ori $a1, $zero, 0x1E1
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x280
    lui $at, %hi(D_800EE19E)
    sh $v0, %lo(D_800EE19E)($at)
    jal GetTPage
     ori $a3, $zero, 0x100
    addu $a0, $zero, $zero
    lui $at, %hi(D_800A8998)
    sh $v0, %lo(D_800A8998)($at)
    jal GetClut
     ori $a1, $zero, 0x1FF
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x280
    lui $at, %hi(D_800EE1A0)
    sh $v0, %lo(D_800EE1A0)($at)
    jal GetTPage
     ori $a3, $zero, 0x100
    addu $a0, $zero, $zero
    lui $at, %hi(D_800A899A)
    sh $v0, %lo(D_800A899A)($at)
    jal GetClut
     ori $a1, $zero, 0x1FE
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x300
    lui $at, %hi(D_800EE1A2)
    sh $v0, %lo(D_800EE1A2)($at)
    jal GetTPage
     addu $a3, $zero, $zero
    ori $a0, $zero, 0x10
    lui $at, %hi(D_800A899C)
    sh $v0, %lo(D_800A899C)($at)
    jal GetClut
     ori $a1, $zero, 0x1E0
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x240
    lui $at, %hi(D_800EE1A4)
    sh $v0, %lo(D_800EE1A4)($at)
    jal GetTPage
     addu $a3, $zero, $zero
    ori $a0, $zero, 0x40
    lui $at, %hi(D_800A899E)
    sh $v0, %lo(D_800A899E)($at)
    jal GetClut
     ori $a1, $zero, 0x1E0
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x240
    lui $at, %hi(D_800EE1A6)
    sh $v0, %lo(D_800EE1A6)($at)
    jal GetTPage
     ori $a3, $zero, 0x18
    ori $a0, $zero, 0x30
    lui $at, %hi(D_800A89A0)
    sh $v0, %lo(D_800A89A0)($at)
    jal GetClut
     ori $a1, $zero, 0x1E0
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x240
    lui $at, %hi(D_800EE1A8)
    sh $v0, %lo(D_800EE1A8)($at)
    jal GetTPage
     ori $a3, $zero, 0x50
    ori $a0, $zero, 0x50
    lui $at, %hi(D_800A89A2)
    sh $v0, %lo(D_800A89A2)($at)
    jal GetClut
     ori $a1, $zero, 0x1E0
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x240
    lui $at, %hi(D_800EE1AA)
    sh $v0, %lo(D_800EE1AA)($at)
    jal GetTPage
     ori $a3, $zero, 0x30
    ori $a0, $zero, 0x20
    lui $at, %hi(D_800A89A4)
    sh $v0, %lo(D_800A89A4)($at)
    jal GetClut
     ori $a1, $zero, 0x1E0
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x240
    lui $at, %hi(D_800EE1AC)
    sh $v0, %lo(D_800EE1AC)($at)
    jal GetTPage
     addu $a3, $zero, $zero
    ori $a0, $zero, 0x60
    lui $at, %hi(D_800A89A6)
    sh $v0, %lo(D_800A89A6)($at)
    jal GetClut
     ori $a1, $zero, 0x1E0
    lui $at, %hi(D_800EE1AE)
    sh $v0, %lo(D_800EE1AE)($at)
    lw $ra, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
