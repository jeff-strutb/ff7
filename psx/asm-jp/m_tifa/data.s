# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_tifa 801BCF88 D_801BCF88
.section .data.D_801BCF88, "aw", @progbits
.globl D_801BCF88
D_801BCF88:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0xCF88, 0x1B0
.globl dolphin_model
dolphin_model:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0xD138, 0xA5B4
.globl meteor_strike_wave_model
meteor_strike_wave_model:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x176EC, 0xCEC
.globl hit_flash_model
hit_flash_model:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x183D8, 0x8BC
.globl meteor_strike_flame_model
meteor_strike_flame_model:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x18C94, 0x1A9C
.globl ground_wave_model
ground_wave_model:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x1A730, 0x614
.globl meteor_strike_pool_model
meteor_strike_pool_model:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x1AD44, 0x394
.globl dolphin_water_column_model
dolphin_water_column_model:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x1B0D8, 0x394
.globl dolphin_pool_model
dolphin_pool_model:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x1B46C, 0x6B4
.globl final_heaven_blast_model
final_heaven_blast_model:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x1BB20, 0x794
.globl final_heaven_ring_model
final_heaven_ring_model:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x1C2B4, 0x196C
.globl tifa_battle_data
tifa_battle_data:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x1DC20, 0x5CE0
.globl tifa_big_buffer
tifa_big_buffer:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x23900, 0x20200
.globl dolphin_shapes
dolphin_shapes:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43B00, 0x34
.globl tifa_ground_picture_cover
tifa_ground_picture_cover:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43B34, 0x28
.globl tifa_ground_picture_clear
tifa_ground_picture_clear:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43B5C, 0x20
.globl D_801F3B7C
D_801F3B7C:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43B7C, 0x2
.globl D_801F3B7E
D_801F3B7E:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43B7E, 0xA
.globl D_801F3B88
D_801F3B88:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43B88, 0x2
.globl D_801F3B8A
D_801F3B8A:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43B8A, 0xA
.globl D_801F3B94
D_801F3B94:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43B94, 0x2
.globl D_801F3B96
D_801F3B96:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43B96, 0x2
.globl hit_flash_sizes
hit_flash_sizes:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43B98, 0x14
.globl hit_short_flash_sizes
hit_short_flash_sizes:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43BAC, 0x10
.globl D_801F3BBC
D_801F3BBC:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43BBC, 0x1
.globl D_801F3BBD
D_801F3BBD:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43BBD, 0x1
.globl D_801F3BBE
D_801F3BBE:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43BBE, 0x6
.globl dolphin_flash_frames
dolphin_flash_frames:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43BC4, 0x14
.globl D_801F3BD8
D_801F3BD8:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43BD8, 0x4
.globl dolphin_flash_heights
dolphin_flash_heights:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43BDC, 0x18
.globl meteor_strike_up
meteor_strike_up:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43BF4, 0x10
.globl rock_models
rock_models:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43C04, 0xC
.globl tifa_ground_picture_area
tifa_ground_picture_area:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43C10, 0x8
.globl rock_model_sizes
rock_model_sizes:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43C18, 0xC
.globl rock_sizes
rock_sizes:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43C24, 0x6C
.globl single_pixels
single_pixels:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43C90, 0x4
.globl single_pixels_area
single_pixels_area:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43C94, 0x8
.globl ground_picture_environment
ground_picture_environment:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43C9C, 0x40
.globl ground_picture_area_command
ground_picture_area_command:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43CDC, 0xC
.globl ground_picture_offset_command
ground_picture_offset_command:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43CE8, 0xC
.globl tifa_ground_picture_offset
tifa_ground_picture_offset:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43CF4, 0x2
.globl D_801F3CF6
D_801F3CF6:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43CF6, 0x2
.globl meteodrive_upright
meteodrive_upright:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43CF8, 0x4
.globl D_801F3CFC
D_801F3CFC:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43CFC, 0x4
.globl D_801F3D00
D_801F3D00:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43D00, 0x8
.globl meteodrive_way_to_tifa
meteodrive_way_to_tifa:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43D08, 0x4
.globl D_801F3D0C
D_801F3D0C:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43D0C, 0x4
.globl D_801F3D10
D_801F3D10:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43D10, 0x8
.globl meteodrive_direction_to_tifa
meteodrive_direction_to_tifa:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43D18, 0x10
.globl meteodrive_way_to_grip
meteodrive_way_to_grip:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43D28, 0x4
.globl D_801F3D2C
D_801F3D2C:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43D2C, 0x4
.globl D_801F3D30
D_801F3D30:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43D30, 0x8
.globl meteodrive_direction_to_grip
meteodrive_direction_to_grip:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43D38, 0x10
.globl hit_sparks
hit_sparks:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43D48, 0x4
.globl tifa_buffer_address
tifa_buffer_address:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43D4C, 0x4
.globl tifa_next_packet
tifa_next_packet:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43D50, 0x4
.globl tifa_packet_buffer_task
tifa_packet_buffer_task:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43D54, 0x4
.globl tifa_targets
tifa_targets:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43D58, 0x4
.globl tifa_actor
tifa_actor:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43D5C, 0x4
.globl rays_middle
rays_middle:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43D60, 0x2
.globl D_801F3D62
D_801F3D62:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43D62, 0x2
.globl D_801F3D64
D_801F3D64:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43D64, 0x4
.globl tifa_place
tifa_place:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43D68, 0x2
.globl D_801F3D6A
D_801F3D6A:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43D6A, 0x2
.globl D_801F3D6C
D_801F3D6C:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43D6C, 0x4
.globl trail_next_line
trail_next_line:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43D70, 0x4
.globl trail_lines
trail_lines:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43D74, 0xC
.globl D_801F3D80
D_801F3D80:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x43D80, 0x6B4
.globl trail_line_points
trail_line_points:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x44434, 0xC00
.globl light_disc_points
light_disc_points:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x45034, 0x2
.globl D_801F5036
D_801F5036:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x45036, 0x2
.globl D_801F5038
D_801F5038:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x45038, 0xFC
.globl light_ring_outer_points
light_ring_outer_points:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x45134, 0x100
.globl light_ring_inner_points
light_ring_inner_points:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x45234, 0x100
.globl target_own_place
target_own_place:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x45334, 0x2
.globl D_801F5336
D_801F5336:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x45336, 0x2
.globl D_801F5338
D_801F5338:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x45338, 0x4
.globl target_own_turn
target_own_turn:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x4533C, 0x8
.globl target_own_display_flags
target_own_display_flags:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x45344, 0x4
.globl target_top
target_top:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x45348, 0x2
.globl D_801F534A
D_801F534A:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x4534A, 0x2
.globl D_801F534C
D_801F534C:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x4534C, 0x4
.globl target_bottom
target_bottom:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x45350, 0x2
.globl D_801F5352
D_801F5352:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x45352, 0x6
.globl target_center
target_center:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x45358, 0x2
.globl D_801F535A
D_801F535A:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x4535A, 0x2
.globl D_801F535C
D_801F535C:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x4535C, 0x4
.globl tifa_fist
tifa_fist:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x45360, 0x2
.globl D_801F5362
D_801F5362:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x45362, 0x2
.globl D_801F5364
D_801F5364:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x45364, 0x4
.globl target_step
target_step:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x45368, 0x2
.globl D_801F536A
D_801F536A:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x4536A, 0x2
.globl D_801F536C
D_801F536C:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x4536C, 0x2
.globl D_801F536E
D_801F536E:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x4536E, 0x2
.globl tifa_step
tifa_step:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x45370, 0x4
.globl D_801F5374
D_801F5374:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x45374, 0x4
.globl meteodrive_axis
meteodrive_axis:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x45378, 0x4
.globl D_801F537C
D_801F537C:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x4537C, 0x4
.globl D_801F5380
D_801F5380:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x45380, 0x8
.globl follower_actors
follower_actors:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x45388, 0x28
.globl follower_count
follower_count:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x453B0, 0x4
.globl follower_display_flags
follower_display_flags:
    .incbin "orig/psx-jp/MAGIC/TIFA.BIN", 0x453B4, 0xC
