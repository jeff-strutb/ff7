# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_phoenix 801B48FC phoenix_textures
.section .data.phoenix_textures, "aw", @progbits
.globl phoenix_textures
phoenix_textures:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x48FC, 0x200E0
.globl phoenix_fire_ring_model
phoenix_fire_ring_model:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x249DC, 0xC94
.globl phoenix_fire_ring_inner_model
phoenix_fire_ring_inner_model:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x25670, 0x4930
.globl D_801D9FA0
D_801D9FA0:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x29FA0, 0xE4
.globl phoenix_data
phoenix_data:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x2A084, 0x124A4
.globl phoenix_scene_matrix
phoenix_scene_matrix:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C528, 0x14
.globl D_801EC53C
D_801EC53C:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C53C, 0x8
.globl D_801EC544
D_801EC544:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C544, 0x4
.globl phoenix_scene_turn
phoenix_scene_turn:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C548, 0x2
.globl D_801EC54A
D_801EC54A:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C54A, 0x6
.globl phoenix_place
phoenix_place:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C550, 0x2
.globl D_801EC552
D_801EC552:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C552, 0x2
.globl D_801EC554
D_801EC554:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C554, 0x4
.globl phoenix_burst_lights
phoenix_burst_lights:
    .word phoenix_textures
.globl phoenix_camera_script_a
phoenix_camera_script_a:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C55C, 0xAC
.globl phoenix_camera_script_b
phoenix_camera_script_b:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C608, 0xAC
.globl phoenix_facing_matrix
phoenix_facing_matrix:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C6B4, 0x8
.globl D_801EC6BC
D_801EC6BC:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C6BC, 0x8
.globl D_801EC6C4
D_801EC6C4:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C6C4, 0x8
.globl D_801EC6CC
D_801EC6CC:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C6CC, 0x4
.globl D_801EC6D0
D_801EC6D0:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C6D0, 0xC
.globl D_801EC6DC
D_801EC6DC:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C6DC, 0x4
.globl phoenix_falling_light_request
phoenix_falling_light_request:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C6E0, 0xC
.globl phoenix_fire_ring_request
phoenix_fire_ring_request:
    .word phoenix_fire_ring_model
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C6F0, 0x6
.globl D_801EC6F6
D_801EC6F6:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C6F6, 0x6
.globl phoenix_rising_light_request
phoenix_rising_light_request:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C6FC, 0x4
.globl D_801EC700
D_801EC700:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C700, 0x1
.globl D_801EC701
D_801EC701:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C701, 0x1
.globl D_801EC702
D_801EC702:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C702, 0x6
.globl phoenix_beam_corners
phoenix_beam_corners:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C708, 0x2
.globl D_801EC70A
D_801EC70A:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C70A, 0x6
.globl D_801EC710
D_801EC710:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C710, 0x2
.globl D_801EC712
D_801EC712:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C712, 0x6
.globl D_801EC718
D_801EC718:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C718, 0x2
.globl D_801EC71A
D_801EC71A:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C71A, 0x6
.globl D_801EC720
D_801EC720:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C720, 0x2
.globl D_801EC722
D_801EC722:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C722, 0xA
.globl phoenix_beam_place
phoenix_beam_place:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C72C, 0x4
.globl phoenix_rainbow_request
phoenix_rainbow_request:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C730, 0xA
.globl D_801EC73A
D_801EC73A:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C73A, 0x6
.globl phoenix_stream_request
phoenix_stream_request:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C740, 0xA
.globl D_801EC74A
D_801EC74A:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C74A, 0x6
.globl phoenix_stream_end_request
phoenix_stream_end_request:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C750, 0xA
.globl D_801EC75A
D_801EC75A:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C75A, 0x6
.globl phoenix_stream_scale
phoenix_stream_scale:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C760, 0x10
.globl phoenix_stream_tilt
phoenix_stream_tilt:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C770, 0x8
.globl phoenix_stream_piece_step
phoenix_stream_piece_step:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C778, 0x8
.globl phoenix_ray_left
phoenix_ray_left:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C780, 0x8
.globl phoenix_ray_right
phoenix_ray_right:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C788, 0x8
.globl phoenix_ray_point
phoenix_ray_point:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C790, 0x8
.globl phoenix_ray_angle
phoenix_ray_angle:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C798, 0x4
.globl phoenix_flying_light_request
phoenix_flying_light_request:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C79C, 0xC
.globl phoenix_flying_light_tilt
phoenix_flying_light_tilt:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C7A8, 0x8
.globl phoenix_flying_light_work
phoenix_flying_light_work:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C7B0, 0x4
.globl phoenix_ground_picture_request
phoenix_ground_picture_request:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C7B4, 0x24
.globl D_801EC7D8
D_801EC7D8:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C7D8, 0x4
.globl D_801EC7DC
D_801EC7DC:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C7DC, 0x4
.globl D_801EC7E0
D_801EC7E0:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C7E0, 0x18
.globl D_801EC7F8
D_801EC7F8:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C7F8, 0x4
.globl D_801EC7FC
D_801EC7FC:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C7FC, 0x4
.globl D_801EC800
D_801EC800:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C800, 0x10
.globl D_801EC810
D_801EC810:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C810, 0x2
.globl D_801EC812
D_801EC812:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C812, 0x2
.globl phoenix_ground_side
phoenix_ground_side:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C814, 0x4
.globl phoenix_rise_work
phoenix_rise_work:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C818, 0x4
.globl phoenix_shine_request
phoenix_shine_request:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C81C, 0xA
.globl D_801EC826
D_801EC826:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C826, 0x6
.globl phoenix_shine_matrix
phoenix_shine_matrix:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C82C, 0x8
.globl D_801EC834
D_801EC834:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C834, 0xC
.globl D_801EC840
D_801EC840:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C840, 0x4
.globl D_801EC844
D_801EC844:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C844, 0x4
.globl D_801EC848
D_801EC848:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C848, 0x4
.globl phoenix_shine_work
phoenix_shine_work:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C84C, 0x4
.globl phoenix_burst_request
phoenix_burst_request:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C850, 0x4
.globl D_801EC854
D_801EC854:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C854, 0x1
.globl D_801EC855
D_801EC855:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C855, 0x1
.globl D_801EC856
D_801EC856:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C856, 0x8
.globl D_801EC85E
D_801EC85E:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C85E, 0x6
.globl phoenix_ground_picture_area
phoenix_ground_picture_area:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C864, 0x8
.globl phoenix_close_view
phoenix_close_view:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C86C, 0x10
.globl phoenix_scene_work
phoenix_scene_work:
    .incbin "orig/psx-jp/MAGIC/PHOENIX.BIN", 0x3C87C, 0x4
