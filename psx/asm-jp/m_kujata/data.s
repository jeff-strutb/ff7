# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_kujata 801B89E0 kjata_textures
.section .data.kjata_textures, "aw", @progbits
.globl kjata_textures
kjata_textures:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x89E0, 0x8C0
.globl shell_ways
shell_ways:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x92A0, 0x22850
.globl shell_points_size
shell_points_size:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x2BAF0, 0x4
.globl shell_points
shell_points:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x2BAF4, 0x2164
.globl D_801DDC58
D_801DDC58:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x2DC58, 0xC4
.globl kjata_data
kjata_data:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x2DD1C, 0x11F2C
.globl trail_light_pictures
trail_light_pictures:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x3FC48, 0x40
.globl summon_space
summon_space:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x3FC88, 0x14
.globl D_801EFC9C
D_801EFC9C:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x3FC9C, 0x8
.globl D_801EFCA4
D_801EFCA4:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x3FCA4, 0x4
.globl summon_turn
summon_turn:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x3FCA8, 0x2
.globl D_801EFCAA
D_801EFCAA:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x3FCAA, 0x6
.globl shell_request
shell_request:
    .word shell_points_size
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x3FCB4, 0xC
.globl shell_place
shell_place:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x3FCC0, 0x20
.globl kjata_billboard_matrix
kjata_billboard_matrix:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x3FCE0, 0x8
.globl D_801EFCE8
D_801EFCE8:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x3FCE8, 0x8
.globl D_801EFCF0
D_801EFCF0:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x3FCF0, 0x8
.globl D_801EFCF8
D_801EFCF8:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x3FCF8, 0x4
.globl D_801EFCFC
D_801EFCFC:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x3FCFC, 0x4
.globl shell_burst_light_sprite
shell_burst_light_sprite:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x3FD00, 0xC
.globl picture_ground_request
picture_ground_request:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x3FD0C, 0x10
.globl picture_model_request
picture_model_request:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x3FD1C, 0x1C
.globl D_801EFD38
D_801EFD38:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x3FD38, 0x2
.globl D_801EFD3A
D_801EFD3A:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x3FD3A, 0x2
.globl picture_summon_place
picture_summon_place:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x3FD3C, 0x1C
.globl D_801EFD58
D_801EFD58:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x3FD58, 0x2C
.globl kjata_camera_script_a
kjata_camera_script_a:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x3FD84, 0x184
.globl kjata_camera_script_b
kjata_camera_script_b:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x3FF08, 0x188
.globl lightning_piece_count
lightning_piece_count:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x40090, 0x4
.globl lightning_trunk_count
lightning_trunk_count:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x40094, 0xC
.globl D_801F00A0
D_801F00A0:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x400A0, 0x14
.globl lightning_pictures
lightning_pictures:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x400B4, 0x2
.globl D_801F00B6
D_801F00B6:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x400B6, 0x2
.globl D_801F00B8
D_801F00B8:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x400B8, 0x2
.globl D_801F00BA
D_801F00BA:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x400BA, 0xFA
.globl lightning_draw_work
lightning_draw_work:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x401B4, 0x4
.globl lightning_grow_work
lightning_grow_work:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x401B8, 0x4
.globl lightning_cut_corners
lightning_cut_corners:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x401BC, 0x18
.globl lightning_shell_work
lightning_shell_work:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x401D4, 0x4
.globl screen_flash_request
screen_flash_request:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x401D8, 0xA
.globl D_801F01E2
D_801F01E2:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x401E2, 0x6
.globl screen_flash_matrix
screen_flash_matrix:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x401E8, 0x8
.globl D_801F01F0
D_801F01F0:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x401F0, 0x8
.globl D_801F01F8
D_801F01F8:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x401F8, 0x4
.globl D_801F01FC
D_801F01FC:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x401FC, 0x4
.globl D_801F0200
D_801F0200:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x40200, 0x8
.globl shell_normal_work
shell_normal_work:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x40208, 0x4
.globl shell_work
shell_work:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x4020C, 0x4
.globl shell_ray_request
shell_ray_request:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x40210, 0xA
.globl D_801F021A
D_801F021A:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x4021A, 0x6
.globl shell_ray_work
shell_ray_work:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x40220, 0xE
.globl D_801F022E
D_801F022E:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x4022E, 0x6
.globl gathering_light_sprite
gathering_light_sprite:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x40234, 0xC
.globl gathering_light_work
gathering_light_work:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x40240, 0x4
.globl ground_glow_request
ground_glow_request:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x40244, 0xA
.globl D_801F024E
D_801F024E:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x4024E, 0x6
.globl ground_glow_work
ground_glow_work:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x40254, 0x4
.globl ground_burst_request
ground_burst_request:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x40258, 0xA
.globl D_801F0262
D_801F0262:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x40262, 0x6
.globl ground_burst_work
ground_burst_work:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x40268, 0x4
.globl next_trail_light
next_trail_light:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x4026C, 0x8
.globl trail_light_work
trail_light_work:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x40274, 0x4
.globl jumping_light_sprite
jumping_light_sprite:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x40278, 0xC
.globl jumping_light_work
jumping_light_work:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x40284, 0xE
.globl D_801F0292
D_801F0292:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x40292, 0x10
.globl D_801F02A2
D_801F02A2:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x402A2, 0x6
.globl circle_ring_place
circle_ring_place:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x402A8, 0x20
.globl circle_other_ring_place
circle_other_ring_place:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x402C8, 0x20
.globl circle_still_place
circle_still_place:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x402E8, 0x20
.globl circle_work
circle_work:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x40308, 0x4
.globl circle_ray_request
circle_ray_request:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x4030C, 0xA
.globl D_801F0316
D_801F0316:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x40316, 0x6
.globl circle_ray_work
circle_ray_work:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x4031C, 0x4
.globl glint_request
glint_request:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x40320, 0xA
.globl D_801F032A
D_801F032A:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x4032A, 0x6
.globl wave_mesh
wave_mesh:
    .word kjata_textures
.globl ground_picture_view
ground_picture_view:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x40334, 0x20
.globl ground_picture_place
ground_picture_place:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x40354, 0x10
.globl D_801F0364
D_801F0364:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x40364, 0xC
.globl D_801F0370
D_801F0370:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x40370, 0x4
.globl ground_picture_area
ground_picture_area:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x40374, 0x8
.globl wave_packet_set
wave_packet_set:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x4037C, 0x4
.globl wave_colour
wave_colour:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x40380, 0x4
.globl wave_work
wave_work:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x40384, 0x4
.globl wave_rider_work
wave_rider_work:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x40388, 0x4
.globl still_model_request
still_model_request:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x4038C, 0x10
.globl still_model_place
still_model_place:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x4039C, 0x20
.globl still_model_view
still_model_view:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x403BC, 0x4
.globl stage_shell_colour
stage_shell_colour:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x403C0, 0x4
.globl stage_gathering_colour
stage_gathering_colour:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x403C4, 0x4
.globl stage_jump_colour
stage_jump_colour:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x403C8, 0x4
.globl kjata_place
kjata_place:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x403CC, 0x8
.globl kjata_place_work
kjata_place_work:
    .incbin "orig/psx-jp/MAGIC/KUJATA.BIN", 0x403D4, 0x1F
