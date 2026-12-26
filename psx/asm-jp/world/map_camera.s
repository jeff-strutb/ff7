# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800A31E8 ShowsWorldPositionText
# WHAT IT DOES: Tells whether the usual work of the map is on. A frame of the ground then calls an empty routine.
# HOW: Tests the switch world_position_text_is_on, which only the loading of a map writes, with 0.
# Entry: nothing. Exit: 1 while it is 0.
.section .text.ShowsWorldPositionText, "ax", @progbits
.globl ShowsWorldPositionText
ShowsWorldPositionText:
    lui $v0, %hi(world_position_text_is_on)
    lw $v0, %lo(world_position_text_is_on)($v0)
    jr $ra
     sltiu $v0, $v0, 0x1

# @routine world 800A31F8 SetWorldFlightCamera
# WHAT IT DOES: Sets the picture for how far the airship is on its way up.
# HOW: With the height, from 0 to 256, the middle of the picture goes to line 90, the screen comes nearer, the
#      camera comes nearer, and the ground begins to curve sooner.
# Entry: nothing. Exit: the four globals are set.
.section .text.SetWorldFlightCamera, "ax", @progbits
.globl SetWorldFlightCamera
SetWorldFlightCamera:
    lui $v0, %hi(world_view_mode_before)
    lw $v0, %lo(world_view_mode_before)($v0)
    nop
    bne $v0, $zero, .L800A3230
     nop
    lui $v0, %hi(world_lift_done)
    lw $v0, %lo(world_lift_done)($v0)
    nop
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 1
    sra $v1, $v1, 8
    j .L800A3258
     ori $v0, $zero, 0x78
.L800A3230:
    lui $v0, %hi(world_lift_done)
    lw $v0, %lo(world_lift_done)($v0)
    nop
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $v1, $v1, 1
    sra $v1, $v1, 8
    ori $v0, $zero, 0xA0
.L800A3258:
    subu $v0, $v0, $v1
    lui $a1, %hi(world_lift_done)
    lw $a1, %lo(world_lift_done)($a1)
    ori $a0, $zero, 0x190
    lui $at, %hi(world_middle_y)
    sw $v0, %lo(world_middle_y)($at)
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 3
    sra $v0, $v0, 8
    subu $a0, $a0, $v0
    sll $v1, $v1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 4
    sra $v1, $v1, 8
    ori $v0, $zero, 0x2710
    subu $v0, $v0, $v1
    lui $at, %hi(world_view_distance)
    sw $v0, %lo(world_view_distance)($at)
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 4
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    sra $v0, $v0, 8
    ori $v1, $zero, 0x1388
    subu $v1, $v1, $v0
    lui $at, %hi(world_screen_distance)
    sw $a0, %lo(world_screen_distance)($at)
    lui $at, %hi(world_curve_start)
    sw $v1, %lo(world_curve_start)($at)
    jr $ra
     nop

# @routine world 800A32F4 GetWorldCurveStart
# WHAT IT DOES: Gives the distance from which the ground curves down.
# HOW: Reads the global.
# Entry: nothing. Exit: the distance.
.section .text.GetWorldCurveStart, "ax", @progbits
.globl GetWorldCurveStart
GetWorldCurveStart:
    lui $v0, %hi(world_curve_start)
    lw $v0, %lo(world_curve_start)($v0)
    jr $ra
     nop

# @routine world 800A3304 UpdateWorldLift
# WHAT IT DOES: Moves the camera for one frame, with the airship when it takes off or lands, and gives its slope.
# HOW: In the air the way up grows faster and faster to its middle and then slower and slower. The height goes
#      between the ground and the height of flight, or the one before, and in the views with north up the view
#      turns along. At the end of a landing the view before comes back. Slope and distance go to the ones of the way
#      of looking, or to the fixed ones, by a part of the way each frame.
# Entry: nothing. Exit: the slope, mixed with the one in flight.
.section .text.UpdateWorldLift, "ax", @progbits
.globl UpdateWorldLift
UpdateWorldLift:
    lui $v1, %hi(world_lift_direction)
    lw $v1, %lo(world_lift_direction)($v1)
    addiu $sp, $sp, -0x38
    beq $v1, $zero, .L800A3504
     sw $ra, 0x30($sp)
    lui $v0, %hi(world_lift_step)
    lw $v0, %lo(world_lift_step)($v0)
    nop
    bne $v0, $zero, .L800A3384
     nop
    blez $v1, .L800A335C
     nop
    jal SetWorldViewMode
     ori $a0, $zero, 0x3
    jal GetPlayerEntityModel
     nop
    ori $v1, $zero, 0x3
    bne $v0, $v1, .L800A3354
     ori $a0, $zero, 0x7D0
    ori $a0, $zero, 0xFA0
.L800A3354:
    lui $at, %hi(world_highest_place)
    sw $a0, %lo(world_highest_place)($at)
.L800A335C:
    lui $v1, %hi(world_view_angle_target)
    lw $v1, %lo(world_view_angle_target)($v1)
    nop
    slti $v0, $v1, 0x800
    lui $at, %hi(world_lift_angle)
    sw $v1, %lo(world_lift_angle)($at)
    bne $v0, $zero, .L800A3384
     addiu $v0, $v1, -0x1000
    lui $at, %hi(world_lift_angle)
    sw $v0, %lo(world_lift_angle)($at)
.L800A3384:
    lui $v0, %hi(world_lift_done)
    lw $v0, %lo(world_lift_done)($v0)
    nop
    slti $v0, $v0, 0x80
    beq $v0, $zero, .L800A33B4
     nop
    lui $v1, %hi(world_lift_step)
    lw $v1, %lo(world_lift_step)($v1)
    lui $v0, %hi(worldFrameStep)
    lw $v0, %lo(worldFrameStep)($v0)
    j .L800A33CC
     addu $v1, $v1, $v0
.L800A33B4:
    lui $v1, %hi(worldFrameStep)
    lw $v1, %lo(worldFrameStep)($v1)
    lui $v0, %hi(world_lift_step)
    lw $v0, %lo(world_lift_step)($v0)
    nop
    subu $v1, $v0, $v1
.L800A33CC:
    lui $at, %hi(world_lift_step)
    sw $v1, %lo(world_lift_step)($at)
    beq $v1, $zero, .L800A34CC
     nop
    lui $v0, %hi(world_lift_done)
    lw $v0, %lo(world_lift_done)($v0)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(world_lift_done)
    sw $v0, %lo(world_lift_done)($at)
    bgez $v0, .L800A340C
     slti $v0, $v0, 0x101
    lui $at, %hi(world_lift_done)
    sw $zero, %lo(world_lift_done)($at)
    j .L800A341C
     nop
.L800A340C:
    bne $v0, $zero, .L800A341C
     ori $v0, $zero, 0x100
    lui $at, %hi(world_lift_done)
    sw $v0, %lo(world_lift_done)($at)
.L800A341C:
    jal SetWorldFlightCamera
     nop
    jal GetPlayerEntityPosition
     addiu $a0, $sp, 0x10
    jal GetPlayerEntityLastPosition
     addiu $a0, $sp, 0x20
    jal GetPlayerGroundHeight
     nop
    lui $v1, %hi(world_lift_direction)
    lw $v1, %lo(world_lift_direction)($v1)
    nop
    blez $v1, .L800A3460
     addu $a0, $v0, $zero
    lui $v0, %hi(world_highest_place)
    lw $v0, %lo(world_highest_place)($v0)
    j .L800A3464
     nop
.L800A3460:
    lw $v0, 0x24($sp)
.L800A3464:
    lui $v1, %hi(world_lift_done)
    lw $v1, %lo(world_lift_done)($v1)
    subu $v0, $v0, $a0
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 8
    jal HoldPlayerEntityHeight
     addu $a0, $a0, $v0
    lui $v0, %hi(world_view_mode_before)
    lw $v0, %lo(world_view_mode_before)($v0)
    nop
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800A3504
     nop
    lui $v1, %hi(world_lift_done)
    lw $v1, %lo(world_lift_done)($v1)
    lui $v0, %hi(world_lift_angle)
    lw $v0, %lo(world_lift_angle)($v0)
    nop
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 8
    lui $at, %hi(world_view_angle_target)
    sw $v0, %lo(world_view_angle_target)($at)
    j .L800A3504
     nop
.L800A34CC:
    lui $v0, %hi(world_lift_direction)
    lw $v0, %lo(world_lift_direction)($v0)
    nop
    bgez $v0, .L800A34FC
     nop
    lui $a0, %hi(world_view_mode_before)
    lw $a0, %lo(world_view_mode_before)($a0)
    jal SetWorldViewMode
     nop
    addu $a0, $zero, $zero
    jal SetWorldPlayerControl
     ori $a1, $zero, 0x2
.L800A34FC:
    lui $at, %hi(world_lift_direction)
    sw $zero, %lo(world_lift_direction)($at)
.L800A3504:
    lui $v0, %hi(world_lift_direction)
    lw $v0, %lo(world_lift_direction)($v0)
    nop
    bgez $v0, .L800A352C
     nop
    lui $v0, %hi(world_view_mode_before)
    lw $v0, %lo(world_view_mode_before)($v0)
    nop
    beq $v0, $zero, .L800A3534
     addu $a1, $zero, $zero
.L800A352C:
    lui $a1, %hi(world_view_mode)
    lw $a1, %lo(world_view_mode)($a1)
.L800A3534:
    lui $a0, %hi(world_fixed_slope)
    lw $a0, %lo(world_fixed_slope)($a0)
    nop
    bne $a0, $zero, .L800A3568
     sll $v0, $a1, 2
    lui $at, %hi(view_mode_slopes)
    addiu $at, $at, %lo(view_mode_slopes)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    lui $v0, %hi(world_view_lift)
    lw $v0, %lo(world_view_lift)($v0)
    nop
    addu $a0, $v1, $v0
.L800A3568:
    lui $v1, %hi(worldFrameStep)
    lw $v1, %lo(worldFrameStep)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A359C
     nop
    lui $v1, %hi(world_view_slope)
    lw $v1, %lo(world_view_slope)($v1)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    addu $v0, $v0, $a0
    j .L800A35B8
     sra $v0, $v0, 3
.L800A359C:
    lui $v1, %hi(world_view_slope)
    lw $v1, %lo(world_view_slope)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    addu $v0, $v0, $a0
    sra $v0, $v0, 2
.L800A35B8:
    lui $a0, %hi(world_fixed_distance)
    lw $a0, %lo(world_fixed_distance)($a0)
    lui $at, %hi(world_view_slope)
    sw $v0, %lo(world_view_slope)($at)
    bne $a0, $zero, .L800A35E0
     sll $v0, $a1, 2
    lui $at, %hi(view_mode_distances)
    addiu $at, $at, %lo(view_mode_distances)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
.L800A35E0:
    lui $v1, %hi(worldFrameStep)
    lw $v1, %lo(worldFrameStep)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A3614
     nop
    lui $v1, %hi(world_view_distance)
    lw $v1, %lo(world_view_distance)($v1)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    addu $v0, $v0, $a0
    j .L800A3630
     sra $a2, $v0, 3
.L800A3614:
    lui $v1, %hi(world_view_distance)
    lw $v1, %lo(world_view_distance)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    addu $v0, $v0, $a0
    sra $a2, $v0, 2
.L800A3630:
    lui $v0, %hi(worldViewHeight)
    lw $v0, %lo(worldViewHeight)($v0)
    lui $a1, %hi(world_lift_done)
    lw $a1, %lo(world_lift_done)($a1)
    sra $v0, $v0, 5
    addiu $v0, $v0, 0x6D6
    mult $v0, $a1
    ori $v1, $zero, 0x100
    mflo $v0
    lui $a0, %hi(world_view_slope)
    lw $a0, %lo(world_view_slope)($a0)
    subu $v1, $v1, $a1
    mult $v1, $a0
    lui $at, %hi(world_view_distance)
    sw $a2, %lo(world_view_distance)($at)
    mflo $v1
    addu $v0, $v0, $v1
    sll $v0, $v0, 8
    sra $v0, $v0, 16
    lw $ra, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine world 800A368C SetWorldLiftDirection
# WHAT IT DOES: Lets the airship take off or land.
# HOW: Keeps the direction. The camera's routine does the rest.
# Entry: 1 for up, -1 for down. Exit: nothing.
.section .text.SetWorldLiftDirection, "ax", @progbits
.globl SetWorldLiftDirection
SetWorldLiftDirection:
    lui $at, %hi(world_lift_direction)
    sw $a0, %lo(world_lift_direction)($at)
    jr $ra
     nop

# @routine world 800A369C GetWorldLiftDirection
# WHAT IT DOES: Tells whether the airship takes off or lands.
# HOW: Reads the direction, which is 0 again at the end of the way.
# Entry: nothing. Exit: 1, -1 or 0.
.section .text.GetWorldLiftDirection, "ax", @progbits
.globl GetWorldLiftDirection
GetWorldLiftDirection:
    lui $v0, %hi(world_lift_direction)
    lw $v0, %lo(world_lift_direction)($v0)
    jr $ra
     nop

# @routine world 800A36AC PlaceWorldModelInView
# WHAT IT DOES: Makes the matrix a model on the world map is drawn with.
# HOW: Turns about x, z and y, then with the view. The model stands at a quarter of the view's distance. For
#      the 30 frames after a battle that was not allowed the player's model stands at an eighth, so it looks
#      twice as large, and at their end a sound comes. The model's own shift is added to the place and
#      cleared.
# Entry: the model, its angles, the matrix to fill, and whether it is the player's. Exit: the matrix is loaded.
.section .text.PlaceWorldModelInView, "ax", @progbits
.globl PlaceWorldModelInView
PlaceWorldModelInView:
    addiu $sp, $sp, -0x60
    sw $s1, 0x4C($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x48($sp)
    addu $s0, $a1, $zero
    sw $s2, 0x50($sp)
    addu $s2, $a2, $zero
    sw $s3, 0x54($sp)
    addu $s3, $a3, $zero
    ori $v0, $zero, 0x1000
    sw $ra, 0x58($sp)
    sh $v0, 0x20($sp)
    sh $v0, 0x18($sp)
    sh $v0, 0x10($sp)
    sh $zero, 0x1E($sp)
    sh $zero, 0x1C($sp)
    sh $zero, 0x1A($sp)
    sh $zero, 0x16($sp)
    sh $zero, 0x14($sp)
    sh $zero, 0x12($sp)
    lh $a0, 0x0($s0)
    jal RotMatrixX
     addiu $a1, $sp, 0x10
    lh $a0, 0x4($s0)
    jal RotMatrixZ
     addiu $a1, $sp, 0x10
    lh $a0, 0x2($s0)
    jal RotMatrixY
     addiu $a1, $sp, 0x10
    lui $s0, %hi(world_view_matrix)
    addiu $s0, $s0, %lo(world_view_matrix)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $s2, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    lui $a1, %hi(world_small_frames)
    lw $a1, %lo(world_small_frames)($a1)
    nop
    blez $a1, .L800A37D8
     nop
    beq $s3, $zero, .L800A37D8
     nop
    lui $v0, %hi(D_800E569C)
    lw $v0, %lo(D_800E569C)($v0)
    nop
    bgez $v0, .L800A3774
     nop
    addiu $v0, $v0, 0x7
.L800A3774:
    lui $a0, %hi(D_800E56A0)
    lw $a0, %lo(D_800E56A0)($a0)
    sra $v0, $v0, 3
    bgez $a0, .L800A378C
     sw $v0, 0x30($sp)
    addiu $a0, $a0, 0x7
.L800A378C:
    lui $v1, %hi(D_800E56A4)
    lw $v1, %lo(D_800E56A4)($v1)
    sra $v0, $a0, 3
    bgez $v1, .L800A37A4
     sw $v0, 0x34($sp)
    addiu $v1, $v1, 0x7
.L800A37A4:
    sra $v0, $v1, 3
    sw $v0, 0x38($sp)
    addiu $v0, $a1, -0x1
    lui $at, %hi(world_small_frames)
    sw $v0, %lo(world_small_frames)($at)
    bne $v0, $zero, .L800A3828
     nop
    lui $a0, %hi(previous_world_music)
    lw $a0, %lo(previous_world_music)($a0)
    jal PlayWorldMusic
     nop
    j .L800A382C
     addu $a0, $s2, $zero
.L800A37D8:
    lui $v0, %hi(D_800E569C)
    lw $v0, %lo(D_800E569C)($v0)
    nop
    bgez $v0, .L800A37F0
     nop
    addiu $v0, $v0, 0x3
.L800A37F0:
    lui $a0, %hi(D_800E56A0)
    lw $a0, %lo(D_800E56A0)($a0)
    sra $v0, $v0, 2
    bgez $a0, .L800A3808
     sw $v0, 0x30($sp)
    addiu $a0, $a0, 0x3
.L800A3808:
    lui $v1, %hi(D_800E56A4)
    lw $v1, %lo(D_800E56A4)($v1)
    sra $v0, $a0, 2
    bgez $v1, .L800A3820
     sw $v0, 0x34($sp)
    addiu $v1, $v1, 0x3
.L800A3820:
    sra $v0, $v1, 2
    sw $v0, 0x38($sp)
.L800A3828:
    addu $a0, $s2, $zero
.L800A382C:
    addiu $s0, $sp, 0x30
    jal TransMatrix
     addu $a1, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s2, $zero
    lhu $v0, 0x8($s1)
    nop
    sh $v0, 0x40($sp)
    lhu $v0, 0xC($s1)
    nop
    sh $v0, 0x42($sp)
    lhu $v0, 0x10($s1)
    nop
    sh $v0, 0x44($sp)
    addiu $v0, $sp, 0x40
    addu $t4, $v0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addu $t4, $s0, $zero
    swc2 $25, 0x0($t4)
    swc2 $26, 0x4($t4)
    swc2 $27, 0x8($t4)
    addu $a0, $s2, $zero
    addu $a1, $s0, $zero
    sw $zero, 0x10($s1)
    sw $zero, 0xC($s1)
    jal TransMatrix
     sw $zero, 0x8($s1)
    lw $ra, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop
