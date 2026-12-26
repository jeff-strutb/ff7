# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800A1D04 GetWorldViewMode
# WHAT IT DOES: Gives the way the map is looked at.
# HOW: Reads the global.
# Entry: nothing. Exit: 0 to 3; 3 is the view of a flying craft.
.section .text.GetWorldViewMode, "ax", @progbits
.globl GetWorldViewMode
GetWorldViewMode:
    lui $v0, %hi(world_view_mode)
    lw $v0, %lo(world_view_mode)($v0)
    jr $ra
     nop

# @routine world 800A1D14 GetWorldViewAngle
# WHAT IT DOES: Gives the angle the view is turned to.
# HOW: Takes the shown angle, not the one it turns to.
# Entry: nothing. Exit: the angle, 0 to 0xFFF.
.section .text.GetWorldViewAngle, "ax", @progbits
.globl GetWorldViewAngle
GetWorldViewAngle:
    lui $v0, %hi(world_view_angle)
    lw $v0, %lo(world_view_angle)($v0)
    jr $ra
     andi $v0, $v0, 0xFFF

# @routine world 800A1D24 SetWorldViewAngleTarget
# WHAT IT DOES: Sets the angle the view turns to.
# HOW: Keeps the lower 12 bits. The frame brings the shown angle there step by step.
# Entry: the angle. Exit: nothing.
.section .text.SetWorldViewAngleTarget, "ax", @progbits
.globl SetWorldViewAngleTarget
SetWorldViewAngleTarget:
    andi $a0, $a0, 0xFFF
    lui $at, %hi(world_view_angle_target)
    sw $a0, %lo(world_view_angle_target)($at)
    jr $ra
     nop

# @routine world 800A1D38 SetWorldViewAngle
# WHAT IT DOES: Turns the view at once.
# HOW: Sets the shown angle and the one it turns to.
# Entry: the angle. Exit: nothing.
.section .text.SetWorldViewAngle, "ax", @progbits
.globl SetWorldViewAngle
SetWorldViewAngle:
    andi $a0, $a0, 0xFFF
    lui $at, %hi(world_view_angle_target)
    sw $a0, %lo(world_view_angle_target)($at)
    lui $at, %hi(world_view_angle)
    sw $a0, %lo(world_view_angle)($at)
    jr $ra
     nop

# @routine world 800A1D54 SetWorldCameraMode
# WHAT IT DOES: Says who leads the camera: 0 the game, 1 the scripts, 2 nobody, so that the middle of the view stays.
# HOW: When the scripts take it, distance and slope begin with those of the present way of looking.
# Entry: who. Exit: nothing.
.section .text.SetWorldCameraMode, "ax", @progbits
.globl SetWorldCameraMode
SetWorldCameraMode:
    lui $at, %hi(world_camera_mode)
    sw $a0, %lo(world_camera_mode)($at)
    ori $v0, $zero, 0x1
    bne $a0, $v0, .L800A1DA8
     nop
    lui $v0, %hi(world_view_mode)
    lw $v0, %lo(world_view_mode)($v0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(view_mode_distances)
    addiu $at, $at, %lo(view_mode_distances)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    lui $at, %hi(view_mode_slopes)
    addiu $at, $at, %lo(view_mode_slopes)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    lui $at, %hi(world_fixed_distance)
    sw $v1, %lo(world_fixed_distance)($at)
    lui $at, %hi(world_fixed_slope)
    sw $v0, %lo(world_fixed_slope)($at)
.L800A1DA8:
    jr $ra
     nop

# @routine world 800A1DB0 GetWorldCameraMode
# WHAT IT DOES: Gives who leads the camera.
# HOW: Reads what SetWorldCameraMode kept.
# Entry: nothing. Exit: 0 the game, 1 the scripts, 2 nobody.
.section .text.GetWorldCameraMode, "ax", @progbits
.globl GetWorldCameraMode
GetWorldCameraMode:
    lui $v0, %hi(world_camera_mode)
    lw $v0, %lo(world_camera_mode)($v0)
    jr $ra
     nop

# @routine world 800A1DC0 GetWorldViewRoll
# WHAT IT DOES: Gives the roll of the view.
# HOW: Reads the global.
# Entry: nothing. Exit: the angle.
.section .text.GetWorldViewRoll, "ax", @progbits
.globl GetWorldViewRoll
GetWorldViewRoll:
    lui $v0, %hi(world_lean)
    lw $v0, %lo(world_lean)($v0)
    jr $ra
     nop

# @routine world 800A1DD0 SetWorldViewRoll
# WHAT IT DOES: Sets the roll of the view.
# HOW: Writes the global.
# Entry: the angle. Exit: nothing.
.section .text.SetWorldViewRoll, "ax", @progbits
.globl SetWorldViewRoll
SetWorldViewRoll:
    lui $at, %hi(world_lean)
    sw $a0, %lo(world_lean)($at)
    jr $ra
     nop

# @routine world 800A1DE0 GetWorldMapKind
# WHAT IT DOES: Gives which map is in use.
# HOW: Reads the global.
# Entry: nothing. Exit: 0 the overworld, 2 under water, 3 the snowfield.
.section .text.GetWorldMapKind, "ax", @progbits
.globl GetWorldMapKind
GetWorldMapKind:
    lui $v0, %hi(world_map_kind)
    lw $v0, %lo(world_map_kind)($v0)
    jr $ra
     nop

# @routine world 800A1DF0 MakeWorldViewMatrix
# WHAT IT DOES: Works the matrices of the view out for this frame.
# HOW: A point at the view's distance is turned by the slope to find how high the camera stands. Less the
#      height of the ground looked at, and divided by its distance, this gives the angle to look down at from
#      a table. The turn is put on that, and the roll on both.
# Entry: the angle the view is turned to. Exit: the turning, the matrix that moves, and the slope are set.
.section .text.MakeWorldViewMatrix, "ax", @progbits
.globl MakeWorldViewMatrix
MakeWorldViewMatrix:
    addiu $sp, $sp, -0x90
    sw $s2, 0x88($sp)
    addu $s2, $a0, $zero
    sw $ra, 0x8C($sp)
    sw $s1, 0x84($sp)
    jal UpdateWorldLift
     sw $s0, 0x80($sp)
    addiu $a0, $sp, 0x10
    addiu $s0, $sp, 0x38
    addu $a1, $s0, $zero
    sh $v0, 0x10($sp)
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $zero, 0x12($sp)
    addu $a0, $s0, $zero
    addiu $s1, $sp, 0x18
    addu $a1, $s1, $zero
    sw $zero, 0x20($sp)
    sw $zero, 0x1C($sp)
    jal TransMatrix
     sw $zero, 0x18($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x28
    lui $v0, %hi(world_view_distance)
    lhu $v0, %lo(world_view_distance)($v0)
    addiu $a2, $sp, 0x78
    sh $zero, 0x12($sp)
    sh $zero, 0x10($sp)
    jal RotTrans
     sh $v0, 0x14($sp)
    lui $a0, %hi(world_view_shift)
    addiu $a0, $a0, %lo(world_view_shift)
    lw $v0, 0x2C($sp)
    lui $v1, %hi(worldViewHeight)
    lw $v1, %lo(worldViewHeight)($v1)
    lui $a2, %hi(world_view_distance)
    lw $a2, %lo(world_view_distance)($a2)
    addu $a1, $s1, $zero
    sw $zero, 0x18($sp)
    sw $zero, 0x1C($sp)
    sll $v0, $v0, 4
    subu $v0, $v0, $v1
    sw $v0, 0x78($sp)
    jal TransMatrix
     sw $a2, 0x20($sp)
    lw $v1, 0x78($sp)
    lw $v0, 0x30($sp)
    sll $v1, $v1, 8
    sll $v0, $v0, 4
    div $zero, $v1, $v0
    bne $v0, $zero, .L800A1ED4
     nop
    break 7
.L800A1ED4:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A1EEC
     lui $at, 0x8000
    bne $v1, $at, .L800A1EEC
     nop
    break 6
.L800A1EEC:
    mflo $v1
    nop
    bgez $v1, .L800A1F04
     sw $v1, 0x78($sp)
    j .L800A1F18
     sw $zero, 0x78($sp)
.L800A1F04:
    slti $v0, $v1, 0x200
    bne $v0, $zero, .L800A1F1C
     addiu $a0, $sp, 0x10
    ori $v0, $zero, 0x1FF
    sw $v0, 0x78($sp)
.L800A1F18:
    addiu $a0, $sp, 0x10
.L800A1F1C:
    lw $v0, 0x78($sp)
    addiu $s1, $sp, 0x38
    sll $v0, $v0, 1
    lui $at, %hi(world_angle_table)
    addiu $at, $at, %lo(world_angle_table)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    sh $s2, 0x12($sp)
    sh $zero, 0x14($sp)
    addiu $v0, $v0, 0x800
    sh $v0, 0x10($sp)
    lui $at, %hi(world_view_look_down)
    sh $v0, %lo(world_view_look_down)($at)
    jal RotMatrix
     addu $a1, $s1, $zero
    addiu $a0, $sp, 0x10
    addiu $s0, $sp, 0x58
    lui $v0, %hi(world_lean)
    lhu $v0, %lo(world_lean)($v0)
    addu $a1, $s0, $zero
    sh $zero, 0x12($sp)
    sh $zero, 0x10($sp)
    jal RotMatrix
     sh $v0, 0x14($sp)
    addu $a0, $s0, $zero
    lui $a2, %hi(world_view_matrix)
    addiu $a2, $a2, %lo(world_view_matrix)
    jal MulMatrix0
     addu $a1, $s1, $zero
    lw $ra, 0x8C($sp)
    lw $s2, 0x88($sp)
    lw $s1, 0x84($sp)
    lw $s0, 0x80($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine world 800A1FAC SetWorldPointMatrix
# WHAT IT DOES: Loads the view's matrix, moved to a place, for what is drawn there.
# HOW: The height the view follows is taken off. The place is brought to the view, and the result is the new
#      translation.
# Entry: the place, counted from the middle of the view. Its height is not used. Exit: the geometry processor is set.
.section .text.SetWorldPointMatrix, "ax", @progbits
.globl SetWorldPointMatrix
SetWorldPointMatrix:
    addiu $sp, $sp, -0x58
    sw $ra, 0x54($sp)
    sw $s0, 0x50($sp)
    lwl $v0, 0x3($a0)
    lwr $v0, 0x0($a0)
    lwl $v1, 0x7($a0)
    lwr $v1, 0x4($a0)
    swl $v0, 0x33($sp)
    swr $v0, 0x30($sp)
    swl $v1, 0x37($sp)
    swr $v1, 0x34($sp)
    lui $v0, %hi(worldViewHeight)
    lhu $v0, %lo(worldViewHeight)($v0)
    lui $a0, %hi(world_view_matrix)
    addiu $a0, $a0, %lo(world_view_matrix)
    subu $v0, $zero, $v0
    jal SetRotMatrix
     sh $v0, 0x32($sp)
    lui $a0, %hi(world_view_shift)
    addiu $a0, $a0, %lo(world_view_shift)
    jal SetTransMatrix
     nop
    addiu $a0, $sp, 0x30
    addiu $s0, $sp, 0x38
    addu $a1, $s0, $zero
    jal RotTrans
     addiu $a2, $sp, 0x48
    addiu $a0, $sp, 0x10
    jal TransMatrix
     addu $a1, $s0, $zero
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lw $ra, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine world 800A2078 GetWorldViewPitch
# WHAT IT DOES: Gives the angle the view looks down at.
# HOW: Reads what MakeWorldViewMatrix worked out.
# Entry: nothing. Exit: the angle; 0x800 is level.
.section .text.GetWorldViewPitch, "ax", @progbits
.globl GetWorldViewPitch
GetWorldViewPitch:
    lui $v0, %hi(world_view_look_down)
    lh $v0, %lo(world_view_look_down)($v0)
    jr $ra
     nop

# @routine world 800A2088 SetWorldViewMode
# WHAT IT DOES: Chooses the way the map is looked at.
# HOW: Keeps the way before. With 0 and 1 north is always up, so the view turns back, but not on the
#      snowfield. The middle of the picture goes to line 120 for 0 and to 160 for the others.
# Entry: 0 to 3. Exit: nothing.
.section .text.SetWorldViewMode, "ax", @progbits
.globl SetWorldViewMode
SetWorldViewMode:
    lui $v0, %hi(world_view_mode)
    lw $v0, %lo(world_view_mode)($v0)
    lui $at, %hi(world_view_mode)
    sw $a0, %lo(world_view_mode)($at)
    sltiu $a0, $a0, 0x2
    lui $at, %hi(world_view_mode_before)
    sw $v0, %lo(world_view_mode_before)($at)
    beq $a0, $zero, .L800A20C8
     ori $v0, $zero, 0x3
    lui $v1, %hi(world_map_kind)
    lw $v1, %lo(world_map_kind)($v1)
    nop
    beq $v1, $v0, .L800A20C8
     nop
    lui $at, %hi(world_view_angle_target)
    sw $zero, %lo(world_view_angle_target)($at)
.L800A20C8:
    lui $v0, %hi(world_view_mode)
    lw $v0, %lo(world_view_mode)($v0)
    nop
    bne $v0, $zero, .L800A20E0
     ori $v1, $zero, 0xA0
    ori $v1, $zero, 0x78
.L800A20E0:
    xori $v0, $v0, 0x3
    sltu $v0, $zero, $v0
    subu $v0, $zero, $v0
    andi $v0, $v0, 0x78
    lui $at, %hi(world_middle_y_target)
    sw $v1, %lo(world_middle_y_target)($at)
    lui $at, %hi(world_view_roll)
    sw $v0, %lo(world_view_roll)($at)
    jr $ra
     nop

# @routine world 800A2108 SetWorldPlayerControl
# WHAT IT DOES: Gives or takes the player's control on behalf of one who asks for it.
# HOW: Only the one who took it can give it back, but what 6 took anybody can give. Then the view goes to the player,
#      softly except when 3 gives it.
# Entry: 1 to give, 0 to take; and who asks. Exit: nothing.
.section .text.SetWorldPlayerControl, "ax", @progbits
.globl SetWorldPlayerControl
SetWorldPlayerControl:
    addiu $sp, $sp, -0x28
    sw $s0, 0x20($sp)
    addu $s0, $a1, $zero
    beq $a0, $zero, .L800A2180
     sw $ra, 0x24($sp)
    lui $v1, %hi(world_control_owner)
    lw $v1, %lo(world_control_owner)($v1)
    nop
    beq $s0, $v1, .L800A2138
     ori $v0, $zero, 0x6
    bne $v1, $v0, .L800A2190
     nop
.L800A2138:
    ori $v0, $zero, 0x1
    lui $at, %hi(world_player_can_move)
    sw $v0, %lo(world_player_can_move)($at)
    jal GetPlayerEntityPosition
     addiu $a0, $sp, 0x10
    ori $v0, $zero, 0x3
    bne $s0, $v0, .L800A216C
     addu $a1, $zero, $zero
    lui $v1, %hi(world_control_owner)
    lw $v1, %lo(world_control_owner)($v1)
    ori $v0, $zero, 0x6
    bne $v1, $v0, .L800A2170
     nop
.L800A216C:
    ori $a1, $zero, 0x1
.L800A2170:
    jal MoveWorldViewCentre
     addiu $a0, $sp, 0x10
    j .L800A2190
     nop
.L800A2180:
    lui $at, %hi(world_player_can_move)
    sw $zero, %lo(world_player_can_move)($at)
    lui $at, %hi(world_control_owner)
    sw $s0, %lo(world_control_owner)($at)
.L800A2190:
    lw $ra, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine world 800A21A4 HasWorldPlayerControl
# WHAT IT DOES: Tells whether the player may move.
# HOW: Reads the global.
# Entry: nothing. Exit: 1 or 0.
.section .text.HasWorldPlayerControl, "ax", @progbits
.globl HasWorldPlayerControl
HasWorldPlayerControl:
    lui $v0, %hi(world_player_can_move)
    lw $v0, %lo(world_player_can_move)($v0)
    jr $ra
     nop
