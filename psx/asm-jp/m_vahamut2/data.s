# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_vahamut2 801B7DD4 neo_bahamut_textures
.section .data.neo_bahamut_textures, "aw", @progbits
.globl neo_bahamut_textures
neo_bahamut_textures:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x7DD4, 0x4
.globl D_801B7DD8
D_801B7DD8:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x7DD8, 0x4
.globl D_801B7DDC
D_801B7DDC:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x7DDC, 0x15314
.globl ground_block_points_size
ground_block_points_size:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x1D0F0, 0x4
.globl ground_block_points
ground_block_points:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x1D0F4, 0xBB38
.globl D_801D8C2C
D_801D8C2C:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x28C2C, 0x1B0
.globl D_801D8DDC
D_801D8DDC:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x28DDC, 0xC4
.globl stone_models
stone_models:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x28EA0, 0xC
.globl neo_bahamut_data
neo_bahamut_data:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x28EAC, 0x15288
    .word CloseEvent
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3E138, 0xC98
.globl neo_bahamut_turn
neo_bahamut_turn:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3EDD0, 0x2
.globl D_801EEDD2
D_801EEDD2:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3EDD2, 0x6
.globl neo_bahamut_space
neo_bahamut_space:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3EDD8, 0x14
.globl D_801EEDEC
D_801EEDEC:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3EDEC, 0x4
.globl D_801EEDF0
D_801EEDF0:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3EDF0, 0x4
.globl D_801EEDF4
D_801EEDF4:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3EDF4, 0x4
.globl neo_bahamut_mouth
neo_bahamut_mouth:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3EDF8, 0x2
.globl D_801EEDFA
D_801EEDFA:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3EDFA, 0x2
.globl D_801EEDFC
D_801EEDFC:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3EDFC, 0x4
.globl neo_bahamut_billboard_matrix
neo_bahamut_billboard_matrix:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3EE00, 0x8
.globl D_801EEE08
D_801EEE08:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3EE08, 0x8
.globl D_801EEE10
D_801EEE10:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3EE10, 0x8
.globl D_801EEE18
D_801EEE18:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3EE18, 0x4
.globl D_801EEE1C
D_801EEE1C:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3EE1C, 0x4
.globl neo_bahamut_ground_picture_request
neo_bahamut_ground_picture_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3EE20, 0x1C
.globl D_801EEE3C
D_801EEE3C:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3EE3C, 0x2
.globl D_801EEE3E
D_801EEE3E:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3EE3E, 0x12
.globl D_801EEE50
D_801EEE50:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3EE50, 0xA
.globl D_801EEE5A
D_801EEE5A:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3EE5A, 0x6
.globl D_801EEE60
D_801EEE60:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3EE60, 0x2
.globl D_801EEE62
D_801EEE62:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3EE62, 0x6
.globl block_piece_work
block_piece_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3EE68, 0x4
.globl first_camera_script
first_camera_script:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3EE6C, 0x154
.globl second_camera_script
second_camera_script:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3EFC0, 0x154
.globl ground_picture_view
ground_picture_view:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F114, 0x20
.globl ground_picture_place
ground_picture_place:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F134, 0x10
.globl D_801EF144
D_801EF144:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F144, 0xC
.globl D_801EF150
D_801EF150:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F150, 0x4
.globl ground_picture_area
ground_picture_area:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F154, 0x8
.globl mesh_matrix_work
mesh_matrix_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F15C, 0x4
.globl ground_block_request
ground_block_request:
    .word ground_block_points_size
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F164, 0x6
.globl D_801EF16A
D_801EF16A:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F16A, 0x6
.globl ground_block_matrix
ground_block_matrix:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F170, 0x8
.globl D_801EF178
D_801EF178:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F178, 0x8
.globl D_801EF180
D_801EF180:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F180, 0x4
.globl D_801EF184
D_801EF184:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F184, 0x4
.globl D_801EF188
D_801EF188:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F188, 0x4
.globl D_801EF18C
D_801EF18C:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F18C, 0x4
.globl ground_block_work
ground_block_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F190, 0xC
.globl D_801EF19C
D_801EF19C:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F19C, 0xC
.globl D_801EF1A8
D_801EF1A8:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F1A8, 0x4
.globl crumbling_stone_request
crumbling_stone_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F1AC, 0x4
.globl D_801EF1B0
D_801EF1B0:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F1B0, 0x6
.globl D_801EF1B6
D_801EF1B6:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F1B6, 0x6
.globl crumbling_stone_work
crumbling_stone_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F1BC, 0x4
.globl crumbling_stone_place
crumbling_stone_place:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F1C0, 0x4
.globl first_clouds_request
first_clouds_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F1C4, 0xA
.globl D_801EF1CE
D_801EF1CE:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F1CE, 0x6
.globl first_clouds_matrix
first_clouds_matrix:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F1D4, 0x20
.globl first_clouds_work
first_clouds_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F1F4, 0x4
.globl left_clouds_request
left_clouds_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F1F8, 0xA
.globl D_801EF202
D_801EF202:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F202, 0x6
.globl right_clouds_request
right_clouds_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F208, 0xA
.globl D_801EF212
D_801EF212:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F212, 0x6
.globl cloud_tile_side
cloud_tile_side:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F218, 0x4
.globl cloud_tiles
cloud_tiles:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F21C, 0x8
.globl D_801EF224
D_801EF224:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F224, 0x4
.globl D_801EF228
D_801EF228:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F228, 0xC
.globl D_801EF234
D_801EF234:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F234, 0x4
.globl D_801EF238
D_801EF238:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F238, 0x4
.globl parting_clouds_work
parting_clouds_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F23C, 0x4
.globl sky_mask_request
sky_mask_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F240, 0x10
.globl sky_mask_matrix
sky_mask_matrix:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F250, 0xA
.globl D_801EF25A
D_801EF25A:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F25A, 0x4
.globl D_801EF25E
D_801EF25E:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F25E, 0x12
.globl light_line_request
light_line_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F270, 0xA
.globl D_801EF27A
D_801EF27A:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F27A, 0x6
.globl neo_bahamut_light_line_work
neo_bahamut_light_line_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F280, 0x4
.globl cloud_sea_request
cloud_sea_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F284, 0xA
.globl D_801EF28E
D_801EF28E:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F28E, 0x6
.globl cloud_sea_sun_request
cloud_sea_sun_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F294, 0x10
.globl cloud_sea_sun_matrix
cloud_sea_sun_matrix:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F2A4, 0x20
.globl cloud_sea_work
cloud_sea_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F2C4, 0x4
.globl horizon_sky_tiles
horizon_sky_tiles:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F2C8, 0x4
.globl D_801EF2CC
D_801EF2CC:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F2CC, 0x3C
.globl horizon_upper_shades
horizon_upper_shades:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F308, 0xA
.globl D_801EF312
D_801EF312:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F312, 0xA
.globl D_801EF31C
D_801EF31C:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F31C, 0x6
.globl D_801EF322
D_801EF322:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F322, 0x2E
.globl horizon_lower_shades
horizon_lower_shades:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F350, 0x4
.globl D_801EF354
D_801EF354:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F354, 0x6
.globl D_801EF35A
D_801EF35A:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F35A, 0x10
.globl D_801EF36A
D_801EF36A:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F36A, 0x2E
.globl horizon_sky_colour
horizon_sky_colour:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F398, 0x4
.globl horizon_light_colour
horizon_light_colour:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F39C, 0x4
.globl horizon_side
horizon_side:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F3A0, 0x4
.globl horizon_middle
horizon_middle:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F3A4, 0x8
.globl horizon_top
horizon_top:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F3AC, 0x8
.globl horizon_bottom
horizon_bottom:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F3B4, 0x8
.globl horizon_work
horizon_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F3BC, 0x4
.globl gathering_light_request
gathering_light_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F3C0, 0x4
.globl D_801EF3C4
D_801EF3C4:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F3C4, 0x8
.globl gathering_light_colour
gathering_light_colour:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F3CC, 0x4
.globl neo_bahamut_gathering_light_work
neo_bahamut_gathering_light_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F3D0, 0x4
.globl breath_glow_request
breath_glow_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F3D4, 0x10
.globl neo_bahamut_ray_corners
neo_bahamut_ray_corners:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F3E4, 0x18
.globl blue_ray_work
blue_ray_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F3FC, 0x4
.globl breath_ring_request
breath_ring_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F400, 0xA
.globl D_801EF40A
D_801EF40A:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F40A, 0x6
.globl breath_ring_work
breath_ring_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F410, 0x4
.globl breath_beam_request
breath_beam_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F414, 0x10
.globl breath_beam_matrix
breath_beam_matrix:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F424, 0x8
.globl D_801EF42C
D_801EF42C:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F42C, 0x8
.globl D_801EF434
D_801EF434:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F434, 0x10
.globl breath_beam_work
breath_beam_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F444, 0x4
.globl blown_stone_request
blown_stone_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F448, 0xA
.globl D_801EF452
D_801EF452:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F452, 0x6
.globl blown_stone_work
blown_stone_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F458, 0x4
.globl blown_stone_shape
blown_stone_shape:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F45C, 0x4
.globl blown_stone_way
blown_stone_way:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F460, 0x4
.globl neo_bahamut_blast_flash_request
neo_bahamut_blast_flash_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F464, 0xA
.globl D_801EF46E
D_801EF46E:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F46E, 0x6
.globl blast_flash_place
blast_flash_place:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F474, 0x8
.globl falling_stone_request
falling_stone_request:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F47C, 0x10
.globl falling_stone_work
falling_stone_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F48C, 0x4
.globl target_ride_place
target_ride_place:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F490, 0x4
.globl yellow_ray_work
yellow_ray_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F494, 0x4
.globl target_shadows_hidden
target_shadows_hidden:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F498, 0x4
.globl neo_bahamut_flight_place
neo_bahamut_flight_place:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F49C, 0x2
.globl D_801EF49E
D_801EF49E:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F49E, 0x2
.globl D_801EF4A0
D_801EF4A0:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F4A0, 0x4
.globl neo_bahamut_actor
neo_bahamut_actor:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F4A4, 0x4
.globl neo_bahamut_flight_work
neo_bahamut_flight_work:
    .incbin "orig/psx-jp/MAGIC/VAHAMUT2.BIN", 0x3F4A8, 0x4
