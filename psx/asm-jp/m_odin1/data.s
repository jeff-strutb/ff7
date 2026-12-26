# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_odin1 801B0024 D_801B0024
.section .data.D_801B0024, "aw", @progbits
.globl D_801B0024
D_801B0024:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x24, 0x4

# @data m_odin1 801B67C8 odin_lance_textures
.section .data.odin_lance_textures, "aw", @progbits
.globl odin_lance_textures
odin_lance_textures:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x67C8, 0x20400
.globl odin_lance_left_sky_mesh
odin_lance_left_sky_mesh:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x26BC8, 0x15D4
.globl odin_lance_right_sky_mesh
odin_lance_right_sky_mesh:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x2819C, 0x2CF8
.globl odin_lance_left_sky_shape
odin_lance_left_sky_shape:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x2AE94, 0x6C0
.globl odin_lance_right_sky_shape
odin_lance_right_sky_shape:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x2B554, 0x84C
.globl D_801DBDA0
D_801DBDA0:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x2BDA0, 0x188
.globl D_801DBF28
D_801DBF28:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x2BF28, 0x16F0
.globl odin_lance_summon_turn
odin_lance_summon_turn:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x2D618, 0x2
.globl D_801DD61A
D_801DD61A:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x2D61A, 0x6
.globl odin_lance_summon_matrix
odin_lance_summon_matrix:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x2D620, 0x14
.globl D_801DD634
D_801DD634:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x2D634, 0x4
.globl D_801DD638
D_801DD638:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x2D638, 0x4
.globl D_801DD63C
D_801DD63C:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x2D63C, 0x4
.globl odin_lance_battle_data
odin_lance_battle_data:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x2D640, 0x14F0C
.globl odin_lance_flat_sprite_work
odin_lance_flat_sprite_work:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x4254C, 0x4
.globl odin_lance_stretched_sprite_work
odin_lance_stretched_sprite_work:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42550, 0x4
.globl odin_lance_camera_script_1
odin_lance_camera_script_1:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42554, 0x14C
.globl odin_lance_camera_script_2
odin_lance_camera_script_2:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x426A0, 0x14C
.globl odin_lance_puff_list
odin_lance_puff_list:
    .word odin_lance_textures
.globl odin_lance_billboard_matrix
odin_lance_billboard_matrix:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x427F0, 0x8
.globl D_801F27F8
D_801F27F8:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x427F8, 0x8
.globl D_801F2800
D_801F2800:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42800, 0x8
.globl D_801F2808
D_801F2808:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42808, 0x4
.globl D_801F280C
D_801F280C:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x4280C, 0x30
.globl odin_lance_rain_work
odin_lance_rain_work:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x4283C, 0x4
.globl odin_lance_next_drop
odin_lance_next_drop:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42840, 0x8
.globl D_801F2848
D_801F2848:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42848, 0x1
.globl D_801F2849
D_801F2849:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42849, 0x1
.globl D_801F284A
D_801F284A:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x4284A, 0x2
.globl D_801F284C
D_801F284C:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x4284C, 0x18
.globl D_801F2864
D_801F2864:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42864, 0x8
.globl D_801F286C
D_801F286C:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x4286C, 0x4
.globl odin_lance_whirl_work
odin_lance_whirl_work:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42870, 0xC
.globl D_801F287C
D_801F287C:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x4287C, 0x18
.globl D_801F2894
D_801F2894:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42894, 0x8
.globl D_801F289C
D_801F289C:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x4289C, 0x4
.globl odin_lance_vapour_work
odin_lance_vapour_work:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x428A0, 0xC
.globl D_801F28AC
D_801F28AC:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x428AC, 0x18
.globl D_801F28C4
D_801F28C4:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x428C4, 0x8
.globl D_801F28CC
D_801F28CC:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x428CC, 0x4
.globl odin_lance_dust_work
odin_lance_dust_work:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x428D0, 0x4
.globl odin_lance_left_sky_request
odin_lance_left_sky_request:
    .word odin_lance_left_sky_mesh
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x428D8, 0x6
.globl D_801F28DE
D_801F28DE:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x428DE, 0x6
.globl odin_lance_right_sky_request
odin_lance_right_sky_request:
    .word odin_lance_right_sky_mesh
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x428E8, 0x6
.globl D_801F28EE
D_801F28EE:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x428EE, 0x6
.globl odin_lance_left_sky_matrix
odin_lance_left_sky_matrix:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x428F4, 0x20
.globl odin_lance_right_sky_matrix
odin_lance_right_sky_matrix:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42914, 0x14
.globl D_801F2928
D_801F2928:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42928, 0xC
.globl odin_lance_sky_tiles
odin_lance_sky_tiles:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42934, 0x4
.globl D_801F2938
D_801F2938:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42938, 0x1C
.globl odin_lance_sky_colour
odin_lance_sky_colour:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42954, 0x3
.globl D_801F2957
D_801F2957:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42957, 0x5
.globl odin_lance_sky_side
odin_lance_sky_side:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x4295C, 0x4
.globl odin_lance_wind_request
odin_lance_wind_request:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42960, 0xA
.globl D_801F296A
D_801F296A:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x4296A, 0x6
.globl odin_lance_ring_request
odin_lance_ring_request:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42970, 0xA
.globl D_801F297A
D_801F297A:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x4297A, 0x6
.globl odin_lance_ring_matrix
odin_lance_ring_matrix:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42980, 0x8
.globl D_801F2988
D_801F2988:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42988, 0x8
.globl D_801F2990
D_801F2990:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42990, 0x10
.globl odin_lance_flash_request
odin_lance_flash_request:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x429A0, 0xA
.globl D_801F29AA
D_801F29AA:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x429AA, 0x6
.globl odin_lance_centre_request
odin_lance_centre_request:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x429B0, 0x10
.globl odin_lance_centre_matrix
odin_lance_centre_matrix:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x429C0, 0x8
.globl D_801F29C8
D_801F29C8:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x429C8, 0x8
.globl D_801F29D0
D_801F29D0:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x429D0, 0x10
.globl odin_lance_centre_work
odin_lance_centre_work:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x429E0, 0x4
.globl odin_lance_sky_ray_corners
odin_lance_sky_ray_corners:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x429E4, 0x20
.globl odin_lance_sky_ray_work
odin_lance_sky_ray_work:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42A04, 0x10
.globl D_801F2A14
D_801F2A14:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42A14, 0x8
.globl D_801F2A1C
D_801F2A1C:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42A1C, 0x4
.globl odin_lance_fall_ray_work
odin_lance_fall_ray_work:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42A20, 0xC
.globl D_801F2A2C
D_801F2A2C:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42A2C, 0x4
.globl odin_lance_lightning_times
odin_lance_lightning_times:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42A30, 0x10
.globl odin_lance_lightning_tiles
odin_lance_lightning_tiles:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42A40, 0x4
.globl D_801F2A44
D_801F2A44:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42A44, 0x1C
.globl odin_lance_lightning_side
odin_lance_lightning_side:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42A60, 0x4
.globl odin_lance_lightning_brightness
odin_lance_lightning_brightness:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42A64, 0x4
.globl odin_lance_first_request
odin_lance_first_request:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42A68, 0x10
.globl odin_lance_second_request
odin_lance_second_request:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42A78, 0x10
.globl odin_lance_matrix
odin_lance_matrix:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42A88, 0x14
.globl D_801F2A9C
D_801F2A9C:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42A9C, 0x4
.globl D_801F2AA0
D_801F2AA0:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42AA0, 0x4
.globl D_801F2AA4
D_801F2AA4:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42AA4, 0x1C
.globl D_801F2AC0
D_801F2AC0:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42AC0, 0x8
.globl odin_lance_trail_ends
odin_lance_trail_ends:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42AC8, 0x10
.globl odin_lance_trail_side
odin_lance_trail_side:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42AD8, 0x4
.globl odin_lance_trail_begun
odin_lance_trail_begun:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42ADC, 0x4
.globl odin_lance_work
odin_lance_work:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42AE0, 0x4
.globl odin_lance_rider_place
odin_lance_rider_place:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42AE4, 0x2
.globl D_801F2AE6
D_801F2AE6:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42AE6, 0x2
.globl D_801F2AE8
D_801F2AE8:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42AE8, 0x4
.globl odin_lance_rider_work
odin_lance_rider_work:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42AEC, 0x4
.globl odin_lance_wind_places
odin_lance_wind_places:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42AF0, 0x20
.globl odin_lance_wind_sizes
odin_lance_wind_sizes:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42B10, 0x8
.globl odin_lance_ray_angle
odin_lance_ray_angle:
    .incbin "orig/psx-jp/MAGIC/ODIN1.BIN", 0x42B18, 0x4
