# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800A0B40 ReportWorldError
# WHAT IT DOES: Takes the number of an error of the world map. The finished game does nothing with it.
# HOW: It is empty. Every place that calls it has a number of its own.
# Entry: the number. Exit: nothing.
.section .text.ReportWorldError, "ax", @progbits
.globl ReportWorldError
ReportWorldError:
    jr $ra
     nop

# @routine world 800A0B48 SwapWorldBuffers
# WHAT IT DOES: Goes over to the other picture buffer.
# HOW: Turns the buffer's number round and sets the ordering table, the drawing environment and the room for
#      packets that go with it. The number is also kept for the drawing of models.
# Entry: nothing. Exit: the globals of the buffer in use are set.
.section .text.SwapWorldBuffers, "ax", @progbits
.globl SwapWorldBuffers
SwapWorldBuffers:
    lui $v1, %hi(world_buffer_index)
    lw $v1, %lo(world_buffer_index)($v1)
    lui $a0, %hi(D_800C8534)
    addiu $a0, $a0, %lo(D_800C8534)
    sltiu $v1, $v1, 0x1
    sll $v0, $v1, 7
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(world_buffer_index)
    sw $v1, %lo(world_buffer_index)($at)
    addu $v1, $v0, $a0
    addiu $a0, $a0, -0x70
    lui $at, %hi(world_ordering_table)
    sw $v1, %lo(world_ordering_table)($at)
    lui $at, %hi(D_800CC534)
    addiu $at, $at, %lo(D_800CC534)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    lui $a1, %hi(world_buffer_index)
    lbu $a1, %lo(world_buffer_index)($a1)
    addu $v0, $v0, $a0
    lui $at, %hi(world_draw_env)
    sw $v0, %lo(world_draw_env)($at)
    lui $at, %hi(world_prims_start)
    sw $v1, %lo(world_prims_start)($at)
    lui $at, %hi(world_prims_next)
    sw $v1, %lo(world_prims_next)($at)
    lui $at, %hi(world_model_ordering)
    sb $a1, %lo(world_model_ordering)($at)
    jr $ra
     nop

# @routine world 800A0BD4 GetWorldBufferIndex
# WHAT IT DOES: Gives which of the two picture buffers is in use.
# HOW: Reads the number.
# Entry: nothing. Exit: 0 or 1.
.section .text.GetWorldBufferIndex, "ax", @progbits
.globl GetWorldBufferIndex
GetWorldBufferIndex:
    lui $v0, %hi(world_buffer_index)
    lw $v0, %lo(world_buffer_index)($v0)
    jr $ra
     nop

# @routine world 800A0BE4 AllocWorldPrims
# WHAT IT DOES: Gives room for a number of triangles with texture and three colours.
# HOW: Takes it from the packets of the buffer in use. When they are used up it reports error 1, and the
#      result is then not set.
# Entry: how many. Exit: the first one.
.section .text.AllocWorldPrims, "ax", @progbits
.globl AllocWorldPrims
AllocWorldPrims:
    addiu $sp, $sp, -0x18
    lui $a1, 0x2
    ori $a1, $a1, 0x800
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    lui $a0, %hi(world_prims_next)
    lw $a0, %lo(world_prims_next)($a0)
    lui $v0, %hi(world_prims_start)
    lw $v0, %lo(world_prims_start)($v0)
    sll $v1, $v1, 3
    sw $ra, 0x14($sp)
    addu $v1, $v1, $a0
    addu $v0, $v0, $a1
    sltu $v0, $v1, $v0
    beq $v0, $zero, .L800A0C34
     sw $s0, 0x10($sp)
    lui $at, %hi(world_prims_next)
    sw $v1, %lo(world_prims_next)($at)
    j .L800A0C3C
     addu $s0, $a0, $zero
.L800A0C34:
    jal ReportWorldError
     ori $a0, $zero, 0x1
.L800A0C3C:
    addu $v0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A0C54 ReadWorldFileSurely
# WHAT IT DOES: Reads from the disc and does not give up.
# HOW: Starts the read, then asks once a picture whether it is done. After 10000 pictures it resets the drive
#      and starts again. The same happens when the read could not be started.
# Entry: the sector, the number of bytes, where they go, and whether the data is unpacked on the way.
# Exit: nothing.
.section .text.ReadWorldFileSurely, "ax", @progbits
.globl ReadWorldFileSurely
ReadWorldFileSurely:
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $a2, $zero
    sw $s4, 0x20($sp)
    addu $s4, $a3, $zero
    sw $ra, 0x24($sp)
    sw $s0, 0x10($sp)
.L800A0C80:
    lui $v0, %hi(DiscRead)
    addiu $v0, $v0, %lo(DiscRead)
    beq $s4, $zero, .L800A0C98
     addu $a0, $s1, $zero
    lui $v0, %hi(DiscReadPacked)
    addiu $v0, $v0, %lo(DiscReadPacked)
.L800A0C98:
    addu $a1, $s2, $zero
    addu $a2, $s3, $zero
    jalr $v0
     addu $a3, $zero, $zero
    bne $v0, $zero, .L800A0CDC
     ori $s0, $zero, 0x2710
    addu $s0, $zero, $zero
.L800A0CB4:
    jal DiscStep
     nop
    beq $v0, $zero, .L800A0CE0
     slti $v0, $s0, 0x2710
    jal VSync
     addu $a0, $zero, $zero
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x2710
    bne $v0, $zero, .L800A0CB4
     nop
.L800A0CDC:
    slti $v0, $s0, 0x2710
.L800A0CE0:
    bne $v0, $zero, .L800A0CF8
     nop
    jal DiscStart
     nop
    j .L800A0C80
     nop
.L800A0CF8:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine world 800A0D1C ClearUnreadWorldValue
# WHAT IT DOES: Clears world_cleared_value. Nothing is known to call it.
# HOW: Writes 0. No other routine of the map is known to read it.
# Entry: nothing. Exit: nothing.
.section .text.ClearUnreadWorldValue, "ax", @progbits
.globl ClearUnreadWorldValue
ClearUnreadWorldValue:
    lui $at, %hi(world_cleared_value)
    sw $zero, %lo(world_cleared_value)($at)
    jr $ra
     nop

# @routine world 800A0D2C LoadWorldMapData
# WHAT IT DOES: Sets the picture buffers up, loads the file of a map and sets the globals of the main loop.
# HOW: The buffers lie one below the other in video memory. When the caller has the packed pictures in memory,
#      they are unpacked while the short file is read, and the parts are copied to where the long file has
#      them. Else the long file is read. It begins with the offsets of its parts: the table of angles with the
#      pictures behind it, the pictures that change with time, and the scripts go to their places, and the
#      rest is given to the routines for models and messages.
# Entry: the number of the file. Exit: the map's data is in memory.
.section .text.LoadWorldMapData, "ax", @progbits
.globl LoadWorldMapData
LoadWorldMapData:
    addiu $sp, $sp, -0x38
    sw $s2, 0x28($sp)
    addu $s2, $a0, $zero
    lui $v1, 0x801B
    ori $v1, $v1, 0xD800
    lui $v0, 0x801D
    ori $v0, $v0, 0xE000
    sw $s0, 0x20($sp)
    lui $s0, %hi(D_800CC534)
    addiu $s0, $s0, %lo(D_800CC534)
    addiu $a0, $s0, -0x4070
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x8
    ori $a3, $zero, 0x140
    sw $s1, 0x24($sp)
    ori $s1, $zero, 0xE0
    sw $ra, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $v1, 0x0($s0)
    lui $at, %hi(D_800D05A8)
    sw $v0, %lo(D_800D05A8)($at)
    jal SetDefDrawEnv
     sw $s1, 0x10($sp)
    addiu $a0, $s0, 0x4
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xF0
    ori $a3, $zero, 0x140
    jal SetDefDrawEnv
     sw $s1, 0x10($sp)
    addiu $a0, $s0, -0x4014
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xF0
    ori $a3, $zero, 0x140
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800CC550)
    sb $v0, %lo(D_800CC550)($at)
    lui $at, %hi(D_800C84DC)
    sb $v0, %lo(D_800C84DC)($at)
    lui $at, %hi(D_800C84DD)
    sb $zero, %lo(D_800C84DD)($at)
    lui $at, %hi(D_800C84DE)
    sb $zero, %lo(D_800C84DE)($at)
    lui $at, %hi(D_800C84DF)
    sb $zero, %lo(D_800C84DF)($at)
    lui $at, %hi(D_800CC551)
    sb $zero, %lo(D_800CC551)($at)
    lui $at, %hi(D_800CC552)
    sb $zero, %lo(D_800CC552)($at)
    lui $at, %hi(D_800CC553)
    sb $zero, %lo(D_800CC553)($at)
    jal SetDefDispEnv
     sw $s1, 0x10($sp)
    addiu $a0, $s0, 0x60
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x8
    ori $a3, $zero, 0x140
    jal SetDefDispEnv
     sw $s1, 0x10($sp)
    ori $v0, $zero, 0x8
    lui $at, %hi(D_800CC59E)
    sh $v0, %lo(D_800CC59E)($at)
    lui $at, %hi(D_800C852A)
    sh $v0, %lo(D_800C852A)($at)
    ori $v0, $zero, 0xE0
    addu $s3, $s2, $zero
    sll $s2, $s2, 16
    sra $s2, $s2, 16
    lui $at, %hi(D_800CC5A2)
    sh $v0, %lo(D_800CC5A2)($at)
    lui $at, %hi(D_800C852E)
    sh $v0, %lo(D_800C852E)($at)
    slti $v0, $s2, 0xB
    bne $v0, $zero, .L800A0E5C
     nop
    lui $at, %hi(world_packed_pictures)
    sw $zero, %lo(world_packed_pictures)($at)
.L800A0E5C:
    lui $a0, %hi(world_packed_pictures)
    lw $a0, %lo(world_packed_pictures)($a0)
    nop
    beq $a0, $zero, .L800A0F64
     lui $a1, 0x8011
    jal UnpackWorldMesh
     ori $a1, $a1, 0x7000
    lui $a2, 0x8019
    lui $v0, %hi(world_map_fast_files)
    addiu $v0, $v0, %lo(world_map_fast_files)
    sll $a1, $s2, 3
    addu $v1, $a1, $v0
    addu $v0, $v0, $a1
    lw $a0, 0x0($v1)
    lw $a1, 0x4($v0)
    jal ReadWorldFileSurely
     ori $a3, $zero, 0x1
.L800A0EA0:
    lui $v0, %hi(blank_picture)
    lhu $v0, %lo(blank_picture)($v0)
    nop
    bne $v0, $zero, .L800A0EA0
     lui $s0, 0x8011
    ori $s0, $s0, 0x7000
    lw $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L800A0EFC
     lui $s2, 0x8019
    addiu $a0, $s0, 0x4
.L800A0ECC:
    jal LoadImage
     addiu $a1, $s0, 0xC
    lw $v0, 0x0($s0)
    nop
    srl $v0, $v0, 2
    sll $v0, $v0, 2
    addu $s0, $s0, $v0
    lw $v0, 0x0($s0)
    nop
    bne $v0, $zero, .L800A0ECC
     addiu $a0, $s0, 0x4
    lui $s2, 0x8019
.L800A0EFC:
    ori $s2, $s2, 0x4
    lui $at, %hi(world_packed_pictures)
    sw $zero, %lo(world_packed_pictures)($at)
    jal DrawSync
     addu $a0, $zero, $zero
    lui $a0, 0x8013
    lw $v0, 0x0($s2)
    lui $v1, %hi(D_80190008)
    lw $v1, %lo(D_80190008)($v1)
    srl $v0, $v0, 2
    sll $v0, $v0, 2
    addu $s0, $v0, $s2
    srl $v1, $v1, 2
    sll $v1, $v1, 2
    addu $v1, $s0, $v1
    sltu $v0, $s0, $v1
    beq $v0, $zero, .L800A0FA8
     ori $a0, $a0, 0xA800
.L800A0F44:
    lw $v0, 0x0($s0)
    addiu $s0, $s0, 0x4
    sw $v0, 0x0($a0)
    sltu $v0, $s0, $v1
    bne $v0, $zero, .L800A0F44
     addiu $a0, $a0, 0x4
    j .L800A0FA8
     nop
.L800A0F64:
    lui $a2, 0x8013
    ori $a2, $a2, 0xA7CC
    lui $v0, %hi(world_map_files)
    addiu $v0, $v0, %lo(world_map_files)
    sll $a1, $s2, 3
    addu $v1, $a1, $v0
    addu $v0, $v0, $a1
    lw $a0, 0x0($v1)
    lw $a1, 0x4($v0)
    jal ReadWorldFileSurely
     ori $a3, $zero, 0x1
.L800A0F90:
    lui $v0, %hi(blank_picture)
    lhu $v0, %lo(blank_picture)($v0)
    nop
    bne $v0, $zero, .L800A0F90
     lui $s2, 0x8013
    ori $s2, $s2, 0xA7D0
.L800A0FA8:
    lw $v0, 0x8($s2)
    nop
    srl $v0, $v0, 2
    sll $v0, $v0, 2
    addu $s0, $s2, $v0
    ori $v0, $zero, 0x1
    beq $v0, $zero, .L800A1000
     nop
    lui $v1, %hi(world_ground_textures)
    addiu $v1, $v1, %lo(world_ground_textures)
.L800A0FD0:
    lw $v0, 0x0($s0)
    addiu $s0, $s0, 0x4
    sw $v0, 0x0($v1)
    lw $v0, 0x8($s2)
    nop
    srl $v0, $v0, 2
    sll $v0, $v0, 2
    addu $v0, $s2, $v0
    addiu $v0, $v0, 0x800
    sltu $v0, $s0, $v0
    bne $v0, $zero, .L800A0FD0
     addiu $v1, $v1, 0x4
.L800A1000:
    lw $v0, 0x8($s2)
    nop
    srl $v0, $v0, 2
    sll $v0, $v0, 2
    addiu $v0, $v0, 0x800
    addu $s0, $s2, $v0
    lw $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L800A105C
     addu $s1, $zero, $zero
    addiu $a0, $s0, 0x4
.L800A102C:
    jal LoadImage
     addiu $a1, $s0, 0xC
    lw $v0, 0x0($s0)
    nop
    srl $v0, $v0, 2
    sll $v0, $v0, 2
    addu $s0, $s0, $v0
    lw $v0, 0x0($s0)
    nop
    bne $v0, $zero, .L800A102C
     addiu $a0, $s0, 0x4
    addu $s1, $zero, $zero
.L800A105C:
    lw $v0, 0xC($s2)
    lui $v1, %hi(world_ground_animations)
    addiu $v1, $v1, %lo(world_ground_animations)
    srl $v0, $v0, 2
    sll $v0, $v0, 2
    addu $s0, $s2, $v0
.L800A1074:
    lw $v0, 0x0($s0)
    addiu $s0, $s0, 0x4
    addiu $s1, $s1, 0x1
    sw $v0, 0x0($v1)
    slti $v0, $s1, 0x3800
    bne $v0, $zero, .L800A1074
     addiu $v1, $v1, 0x4
    lui $v0, %hi(world_map_kind)
    lw $v0, %lo(world_map_kind)($v0)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L800A10B0
     addu $s1, $zero, $zero
    lui $at, %hi(world_ground_animations)
    sw $zero, %lo(world_ground_animations)($at)
.L800A10B0:
    lw $v0, 0x10($s2)
    lui $v1, %hi(world_script_code)
    addiu $v1, $v1, %lo(world_script_code)
    srl $v0, $v0, 2
    sll $v0, $v0, 2
    addu $s0, $s2, $v0
.L800A10C8:
    lw $v0, 0x0($s0)
    addiu $s0, $s0, 0x4
    addiu $s1, $s1, 0x1
    sw $v0, 0x0($v1)
    slti $v0, $s1, 0x1C00
    bne $v0, $zero, .L800A10C8
     addiu $v1, $v1, 0x4
    jal ResetWorldMusic
     addu $a0, $s2, $zero
    jal ResetWorldModels
     nop
    sll $a0, $s3, 16
    jal SetWorldModelSet
     sra $a0, $a0, 16
    lw $a0, 0x4($s2)
    nop
    srl $a0, $a0, 2
    sll $a0, $a0, 2
    jal ModelTexturesSend
     addu $a0, $s2, $a0
    addiu $a0, $sp, 0x18
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    ori $v0, $zero, 0x140
    sh $v0, 0x1C($sp)
    ori $v0, $zero, 0x1E0
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    jal ClearImage
     sh $v0, 0x1E($sp)
    lui $v1, %hi(world_map_kind)
    lw $v1, %lo(world_map_kind)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800A1180
     nop
    jal InitUnderwaterFog
     ori $s1, $zero, 0x1
.L800A1160:
    jal MakeUnderwaterFog
     addu $a0, $s1, $zero
    jal DrawSync
     addu $a0, $zero, $zero
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x10
    bne $v0, $zero, .L800A1160
     ori $v0, $zero, 0x2
.L800A1180:
    lui $at, %hi(worldFrameStep)
    sw $v0, %lo(worldFrameStep)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(world_player_can_move)
    sw $v0, %lo(world_player_can_move)($at)
    ori $v0, $zero, 0xA0
    lui $at, %hi(world_middle_y_target)
    sw $v0, %lo(world_middle_y_target)($at)
    lui $at, %hi(world_middle_y)
    sw $v0, %lo(world_middle_y)($at)
    ori $v0, $zero, 0x5DC
    lui $at, %hi(world_view_slope)
    sw $v0, %lo(world_view_slope)($at)
    ori $v0, $zero, 0x2710
    lui $at, %hi(world_view_distance)
    sw $v0, %lo(world_view_distance)($at)
    ori $v0, $zero, 0x1388
    lui $at, %hi(world_control_owner)
    sw $zero, %lo(world_control_owner)($at)
    lui $at, %hi(world_sky_is_on)
    sw $zero, %lo(world_sky_is_on)($at)
    lui $at, %hi(world_is_high)
    sw $zero, %lo(world_is_high)($at)
    lui $at, %hi(world_position_text_is_on)
    sw $zero, %lo(world_position_text_is_on)($at)
    lui $at, %hi(world_fixed_slope)
    sw $zero, %lo(world_fixed_slope)($at)
    lui $at, %hi(world_lift_direction)
    sw $zero, %lo(world_lift_direction)($at)
    lui $at, %hi(world_lift_step)
    sw $zero, %lo(world_lift_step)($at)
    lui $at, %hi(world_lift_done)
    sw $zero, %lo(world_lift_done)($at)
    lui $at, %hi(world_lean)
    sw $zero, %lo(world_lean)($at)
    lui $at, %hi(world_view_roll)
    sw $zero, %lo(world_view_roll)($at)
    lui $at, %hi(world_view_angle)
    sw $zero, %lo(world_view_angle)($at)
    lui $at, %hi(world_view_angle_target)
    sw $zero, %lo(world_view_angle_target)($at)
    lui $at, %hi(worldViewHeight)
    sw $zero, %lo(worldViewHeight)($at)
    lui $at, %hi(world_view_lift)
    sw $zero, %lo(world_view_lift)($at)
    lui $at, %hi(world_path_triangle)
    sw $zero, %lo(world_path_triangle)($at)
    lui $at, %hi(world_zoom_step)
    sw $zero, %lo(world_zoom_step)($at)
    lui $at, %hi(world_pitch_step)
    sw $zero, %lo(world_pitch_step)($at)
    lui $at, %hi(world_turn_step)
    sw $zero, %lo(world_turn_step)($at)
    lui $at, %hi(world_walk_angle)
    sw $zero, %lo(world_walk_angle)($at)
    lui $at, %hi(world_small_frames)
    sw $zero, %lo(world_small_frames)($at)
    lui $at, %hi(world_chocobo_colour)
    sw $zero, %lo(world_chocobo_colour)($at)
    lui $at, %hi(world_curve_start)
    sw $v0, %lo(world_curve_start)($at)
    lui $at, %hi(world_is_shaking)
    sw $zero, %lo(world_is_shaking)($at)
    lui $at, %hi(world_buffer_index)
    sw $zero, %lo(world_buffer_index)($at)
    lui $at, %hi(world_camera_mode)
    sw $zero, %lo(world_camera_mode)($at)
    lw $ra, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine world 800A12AC ResetWorldPrims
# WHAT IT DOES: Makes the packets of both picture buffers ready.
# HOW: Every one is a triangle with texture and three colours. Each buffer also gets a draw mode. Then the
#      polygon of the sky's colour is made.
# Entry: nothing. Exit: nothing.
.section .text.ResetWorldPrims, "ax", @progbits
.globl ResetWorldPrims
ResetWorldPrims:
    addiu $sp, $sp, -0x30
    sw $s2, 0x20($sp)
    addu $s2, $zero, $zero
    sw $s4, 0x28($sp)
    ori $s4, $zero, 0x9
    sw $s3, 0x24($sp)
    ori $s3, $zero, 0x34
    sw $s1, 0x1C($sp)
    addu $s1, $zero, $zero
    sw $s0, 0x18($sp)
    addu $s0, $zero, $zero
    sw $ra, 0x2C($sp)
.L800A12DC:
    addu $a0, $zero, $zero
    addu $v1, $zero, $zero
.L800A12E4:
    lui $at, %hi(D_800CC534)
    addiu $at, $at, %lo(D_800CC534)
    addu $at, $at, $s0
    lw $v0, 0x0($at)
    addiu $a0, $a0, 0x1
    addu $v0, $v1, $v0
    sb $s4, 0x3($v0)
    sb $s3, 0x7($v0)
    slti $v0, $a0, 0xD00
    bne $v0, $zero, .L800A12E4
     addiu $v1, $v1, 0x28
    sw $zero, 0x10($sp)
    lui $a0, %hi(world_draw_modes)
    addiu $a0, $a0, %lo(world_draw_modes)
    addu $a0, $s1, $a0
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    jal SetDrawMode
     addu $a3, $zero, $zero
    addiu $s1, $s1, 0xC
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x2
    bne $v0, $zero, .L800A12DC
     addiu $s0, $s0, 0x4074
    jal ResetWorldSky
     nop
    lw $ra, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine world 800A1370 SetWorldScreenOffset
# WHAT IT DOES: Begins a frame of the world map.
# HOW: Goes over to the other buffer and sets the middle of the picture and the screen's distance. While the
#      picture shakes, two random numbers from 0 to 3 are added to the middle, less 2. The ordering table is
#      cleared.
# Entry: nothing. Exit: the buffer is ready for drawing.
.section .text.SetWorldScreenOffset, "ax", @progbits
.globl SetWorldScreenOffset
SetWorldScreenOffset:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    jal SwapWorldBuffers
     sw $s0, 0x10($sp)
    lui $a0, %hi(world_screen_distance)
    lw $a0, %lo(world_screen_distance)($a0)
    jal SetGeomScreen
     nop
    lui $v0, %hi(world_is_shaking)
    lw $v0, %lo(world_is_shaking)($v0)
    nop
    beq $v0, $zero, .L800A13D4
     ori $a0, $zero, 0xA0
    jal GetWorldRandom
     nop
    sra $s0, $v0, 6
    jal GetWorldRandom
     addiu $s0, $s0, 0x9E
    addu $a0, $s0, $zero
    sra $v0, $v0, 6
    lui $a1, %hi(world_middle_y)
    lw $a1, %lo(world_middle_y)($a1)
    addiu $v0, $v0, -0x2
    j .L800A13DC
     addu $a1, $v0, $a1
.L800A13D4:
    lui $a1, %hi(world_middle_y)
    lw $a1, %lo(world_middle_y)($a1)
.L800A13DC:
    jal SetGeomOffset
     nop
    lui $a0, %hi(world_ordering_table)
    lw $a0, %lo(world_ordering_table)($a0)
    ori $v0, $zero, 0xC
    lui $at, %hi(D_800C74FD)
    sb $v0, %lo(D_800C74FD)($at)
    lui $at, %hi(model_ot)
    sw $a0, %lo(model_ot)($at)
    jal ClearOTagR
     ori $a1, $zero, 0x1000
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A141C EndWorldPicture
# WHAT IT DOES: Ends a frame of the world map: shows the last picture and has the new one drawn.
# HOW: The draw modes and the polygon of the sky go behind all else. The pictures of the ground that change
#      with time are sent to video memory, chosen by the time. Then it waits for the end of the picture's time
#      and starts the drawing. Of the ordering table only the entries up to the sky's are drawn.
# Entry: how many ticks a picture stays; with 1 it does not wait here. Exit: nothing.
.section .text.EndWorldPicture, "ax", @progbits
.globl EndWorldPicture
EndWorldPicture:
    addiu $sp, $sp, -0x38
    sw $s4, 0x28($sp)
    addu $s4, $a0, $zero
    sw $ra, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    jal GetWorldBufferIndex
     sw $s0, 0x18($sp)
    lui $s1, 0xFF
    ori $s1, $s1, 0xFFFF
    lui $s0, %hi(world_draw_modes)
    addiu $s0, $s0, %lo(world_draw_modes)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $s0
    lui $s2, 0xFF00
    lui $v0, %hi(world_ordering_table)
    lw $v0, %lo(world_ordering_table)($v0)
    lw $a0, 0x0($v1)
    lw $v0, 0x2710($v0)
    and $a0, $a0, $s2
    and $v0, $v0, $s1
    or $a0, $a0, $v0
    jal GetWorldBufferIndex
     sw $a0, 0x0($v1)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $s0
    and $v1, $v1, $s1
    lui $a1, %hi(world_ordering_table)
    lw $a1, %lo(world_ordering_table)($a1)
    ori $s5, $zero, 0x9C4
    lw $a0, 0x2710($a1)
    lui $v0, %hi(world_sky_is_on)
    lw $v0, %lo(world_sky_is_on)($v0)
    and $a0, $a0, $s2
    or $a0, $a0, $v1
    beq $v0, $zero, .L800A155C
     sw $a0, 0x2710($a1)
    jal GetWorldSkyPolygon
     nop
    lui $v1, %hi(world_ordering_table)
    lw $v1, %lo(world_ordering_table)($v1)
    lw $a0, 0x0($v0)
    lw $v1, 0x2710($v1)
    and $a0, $a0, $s2
    and $v1, $v1, $s1
    or $a0, $a0, $v1
    jal GetWorldSkyPolygon
     sw $a0, 0x0($v0)
    lui $a0, %hi(world_ordering_table)
    lw $a0, %lo(world_ordering_table)($a0)
    nop
    lw $v1, 0x2710($a0)
    and $v0, $v0, $s1
    and $v1, $v1, $s2
    or $v1, $v1, $v0
    jal SkyColourDrawMode
     sw $v1, 0x2710($a0)
    lui $v1, %hi(world_ordering_table)
    lw $v1, %lo(world_ordering_table)($v1)
    lw $a0, 0x0($v0)
    lw $v1, 0x2710($v1)
    and $a0, $a0, $s2
    and $v1, $v1, $s1
    or $a0, $a0, $v1
    jal SkyColourDrawMode
     sw $a0, 0x0($v0)
    lui $a0, %hi(world_ordering_table)
    lw $a0, %lo(world_ordering_table)($a0)
    nop
    lw $v1, 0x2710($a0)
    and $v0, $v0, $s1
    and $v1, $v1, $s2
    or $v1, $v1, $v0
    sw $v1, 0x2710($a0)
.L800A155C:
    jal VSync
     ori $a0, $zero, 0x1
    lui $s1, %hi(D_800D75C0)
    addiu $s1, $s1, %lo(D_800D75C0)
    lui $v0, %hi(world_ground_animations)
    lw $v0, %lo(world_ground_animations)($v0)
    nop
    beq $v0, $zero, .L800A164C
     addu $s2, $zero, $zero
    addiu $s3, $s1, -0x4
    addiu $s0, $s1, 0x6
.L800A1588:
    jal VSync
     addiu $a0, $zero, -0x1
    lbu $v1, 0x1($s0)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A15A8
     nop
    break 7
.L800A15A8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A15C0
     lui $at, 0x8000
    bne $v0, $at, .L800A15C0
     nop
    break 6
.L800A15C0:
    mflo $v0
    lbu $v1, 0x0($s0)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A15DC
     nop
    break 7
.L800A15DC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A15F4
     lui $at, 0x8000
    bne $v0, $at, .L800A15F4
     nop
    break 6
.L800A15F4:
    mfhi $v1
    lhu $v0, -0x2($s0)
    nop
    srl $v0, $v0, 2
    mult $v0, $v1
    lw $a1, 0x0($s1)
    addiu $s1, $s1, 0x8
    srl $a1, $a1, 2
    sll $a1, $a1, 2
    addiu $s0, $s0, 0x8
    mflo $v0
    sll $v0, $v0, 2
    addu $v0, $v0, $s3
    addu $a1, $a1, $v0
    addiu $a0, $a1, 0x4
    jal LoadImage
     addiu $a1, $a1, 0xC
    lw $v0, 0x0($s3)
    addiu $s2, $s2, 0x1
    sltu $v0, $s2, $v0
    bne $v0, $zero, .L800A1588
     nop
.L800A164C:
    jal DrawSync
     addu $a0, $zero, $zero
    sll $v0, $s4, 16
    sra $v0, $v0, 16
    xori $a0, $v0, 0x1
    sltiu $a0, $a0, 0x1
    jal VSync
     subu $a0, $v0, $a0
    jal ResetGraph
     ori $a0, $zero, 0x1
    lui $a0, %hi(world_draw_env)
    lw $a0, %lo(world_draw_env)($a0)
    jal PutDrawEnv
     nop
    lui $a0, %hi(world_draw_env)
    lw $a0, %lo(world_draw_env)($a0)
    jal PutDispEnv
     addiu $a0, $a0, 0x5C
    lui $v0, %hi(world_ordering_table)
    lw $v0, %lo(world_ordering_table)($v0)
    sll $a0, $s5, 2
    jal DrawOTag
     addu $a0, $a0, $v0
    lw $ra, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine world 800A16D0 SetWorldShake
# WHAT IT DOES: Has the picture shake or stand still.
# HOW: Keeps the switch for the start of the next frame.
# Entry: 0 for still. Exit: nothing.
.section .text.SetWorldShake, "ax", @progbits
.globl SetWorldShake
SetWorldShake:
    lui $at, %hi(world_is_shaking)
    sw $a0, %lo(world_is_shaking)($at)
    jr $ra
     nop

# @routine world 800A16E0 GetWorldSkyOrderEntry
# WHAT IT DOES: Gives the entry of the ordering table the sky goes into.
# HOW: Tells by the switch whether a sky is drawn at all.
# Entry: nothing. Exit: the entry, or NULL when no sky is drawn.
.section .text.GetWorldSkyOrderEntry, "ax", @progbits
.globl GetWorldSkyOrderEntry
GetWorldSkyOrderEntry:
    lui $v0, %hi(world_sky_is_on)
    lw $v0, %lo(world_sky_is_on)($v0)
    nop
    beq $v0, $zero, .L800A1704
     nop
    lui $v0, %hi(world_ordering_table)
    lw $v0, %lo(world_ordering_table)($v0)
    j .L800A1708
     addiu $v0, $v0, 0x2710
.L800A1704:
    addu $v0, $zero, $zero
.L800A1708:
    jr $ra
     nop
