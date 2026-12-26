# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_knights 801BEB4C D_801BEB4C
.section .data.D_801BEB4C, "aw", @progbits
.globl D_801BEB4C
D_801BEB4C:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0xEB4C, 0x519C
.globl light_turning_model
light_turning_model:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x13CE8, 0x1604
.globl light_facing_model
light_facing_model:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x152EC, 0x23C4
.globl shell_mesh
shell_mesh:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x176B0, 0x4
.globl D_801C76B4
D_801C76B4:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x176B4, 0x1738
.globl D_801C8DEC
D_801C8DEC:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x18DEC, 0x188
.globl D_801C8F74
D_801C8F74:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x18F74, 0x2BB0
.globl knights_textures
knights_textures:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x1BB24, 0x4
.globl D_801CBB28
D_801CBB28:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x1BB28, 0x8
.globl D_801CBB30
D_801CBB30:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x1BB30, 0x4
.globl D_801CBB34
D_801CBB34:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x1BB34, 0x11FF0
.globl shell_memory
shell_memory:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x2DB24, 0xE800
.globl knight_file_places
knight_file_places:
    .word knights_textures
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C328, 0x4
.globl knights_space_turn
knights_space_turn:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C32C, 0x2
.globl D_801EC32E
D_801EC32E:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C32E, 0x6
.globl knights_space
knights_space:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C334, 0x14
.globl D_801EC348
D_801EC348:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C348, 0x4
.globl D_801EC34C
D_801EC34C:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C34C, 0x4
.globl D_801EC350
D_801EC350:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C350, 0x4
.globl knight_weapon_bones
knight_weapon_bones:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C354, 0x1C
.globl knight_table_colours
knight_table_colours:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C370, 0x34
.globl knight_views
knight_views:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C3A4, 0xD0
.globl knights_place_matrix
knights_place_matrix:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C474, 0x8
.globl D_801EC47C
D_801EC47C:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C47C, 0x8
.globl D_801EC484
D_801EC484:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C484, 0x8
.globl D_801EC48C
D_801EC48C:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C48C, 0x4
.globl D_801EC490
D_801EC490:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C490, 0x4
.globl tube_corners
tube_corners:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C494, 0x4
.globl shell_piece_work
shell_piece_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C498, 0x4
.globl tunnel_face_work
tunnel_face_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C49C, 0x4
.globl knights_ground_request
knights_ground_request:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C4A0, 0x1C
.globl D_801EC4BC
D_801EC4BC:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C4BC, 0x2
.globl D_801EC4BE
D_801EC4BE:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C4BE, 0x12
.globl D_801EC4D0
D_801EC4D0:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C4D0, 0xA
.globl D_801EC4DA
D_801EC4DA:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C4DA, 0x6
.globl D_801EC4E0
D_801EC4E0:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C4E0, 0x2
.globl D_801EC4E2
D_801EC4E2:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C4E2, 0x6
.globl knights_camera_script
knights_camera_script:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C4E8, 0x34C
.globl crater
crater:
    .word knights_textures
.globl ground_picture_view
ground_picture_view:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C838, 0x20
.globl ground_picture_place
ground_picture_place:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C858, 0x10
.globl D_801EC868
D_801EC868:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C868, 0xC
.globl D_801EC874
D_801EC874:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C874, 0x4
.globl ground_picture_area
ground_picture_area:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C878, 0x8
.globl crater_side
crater_side:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C880, 0x4
.globl crater_work
crater_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C884, 0x4
.globl tube_request
tube_request:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C888, 0xA
.globl D_801EC892
D_801EC892:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C892, 0xE
.globl D_801EC8A0
D_801EC8A0:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C8A0, 0x18
.globl tube_work
tube_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C8B8, 0x4
.globl ground_bit_work
ground_bit_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C8BC, 0x4
.globl ground_bits_sum
ground_bits_sum:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C8C0, 0x4
.globl target_shadow_request
target_shadow_request:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C8C4, 0x10
.globl target_work
target_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C8D4, 0x6
.globl D_801EC8DA
D_801EC8DA:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C8DA, 0x10
.globl D_801EC8EA
D_801EC8EA:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C8EA, 0x6
.globl sparkle_work
sparkle_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C8F0, 0x4
.globl knights_camera_space
knights_camera_space:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C8F4, 0x20
.globl trail_work
trail_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C914, 0xE
.globl D_801EC922
D_801EC922:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C922, 0x6
.globl knight_work
knight_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C928, 0x4
.globl knight_count
knight_count:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C92C, 0x4
.globl blow_target_place
blow_target_place:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C930, 0xC
.globl D_801EC93C
D_801EC93C:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C93C, 0xE
.globl D_801EC94A
D_801EC94A:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C94A, 0x6
.globl hit_model_work
hit_model_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C950, 0x4
.globl knight1_hit_model
knight1_hit_model:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C954, 0x20
.globl knight1_trail
knight1_trail:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C974, 0x14
.globl knight1_work
knight1_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C988, 0x4
.globl knight2_hit_model
knight2_hit_model:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C98C, 0x20
.globl knight2_trail_a
knight2_trail_a:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C9AC, 0x14
.globl knight2_trail_b
knight2_trail_b:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C9C0, 0x14
.globl knight2_work
knight2_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C9D4, 0xC
.globl D_801EC9E0
D_801EC9E0:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C9E0, 0x4
.globl knight3_burst_request
knight3_burst_request:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C9E4, 0x4
.globl D_801EC9E8
D_801EC9E8:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C9E8, 0x6
.globl D_801EC9EE
D_801EC9EE:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C9EE, 0x6
.globl burst_work
burst_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C9F4, 0x4
.globl cloud_ring_request
cloud_ring_request:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3C9F8, 0x8
.globl D_801ECA00
D_801ECA00:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CA00, 0x4
.globl cloud_ring_work
cloud_ring_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CA04, 0x4
.globl burst_places
burst_places:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CA08, 0x2
.globl D_801ECA0A
D_801ECA0A:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CA0A, 0x2
.globl D_801ECA0C
D_801ECA0C:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CA0C, 0x1C
.globl staff_cloud_work
staff_cloud_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CA28, 0x4
.globl knight3_trail_a
knight3_trail_a:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CA2C, 0x14
.globl knight3_trail_b
knight3_trail_b:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CA40, 0x14
.globl knight3_work
knight3_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CA54, 0x4
.globl knight4_hit_model
knight4_hit_model:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CA58, 0x20
.globl knight4_trail
knight4_trail:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CA78, 0x14
.globl knight4_work
knight4_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CA8C, 0x4
.globl knight5_hit_model
knight5_hit_model:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CA90, 0x20
.globl knight5_trail
knight5_trail:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CAB0, 0x18
.globl knight6_hit_model_a
knight6_hit_model_a:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CAC8, 0x20
.globl knight6_hit_model_b
knight6_hit_model_b:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CAE8, 0x20
.globl knight6_trail
knight6_trail:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CB08, 0x14
.globl knight6_work
knight6_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CB1C, 0x4
.globl knight7_flash_request
knight7_flash_request:
    .word light_facing_model
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CB24, 0xC
.globl knight7_flash_place
knight7_flash_place:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CB30, 0x8
.globl knight7_light_request
knight7_light_request:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CB38, 0x4
.globl D_801ECB3C
D_801ECB3C:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CB3C, 0x6
.globl D_801ECB42
D_801ECB42:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CB42, 0x6
.globl knight7_light_work
knight7_light_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CB48, 0x4
.globl knight7_circle_turn
knight7_circle_turn:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CB4C, 0x8
.globl knight7_trail_a
knight7_trail_a:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CB54, 0x14
.globl knight7_trail_b
knight7_trail_b:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CB68, 0x14
.globl knight7_work
knight7_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CB7C, 0x4
.globl knight8_hit_model
knight8_hit_model:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CB80, 0x20
.globl knight8_trail_a
knight8_trail_a:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CBA0, 0x14
.globl knight8_trail_b
knight8_trail_b:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CBB4, 0x14
.globl knight8_line_turn
knight8_line_turn:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CBC8, 0x8
.globl knight8_work
knight8_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CBD0, 0x4
.globl meteor_request
meteor_request:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CBD4, 0x10
.globl meteor_work
meteor_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CBE4, 0x4
.globl meteor_start
meteor_start:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CBE8, 0x8
.globl meteor_aim
meteor_aim:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CBF0, 0x8
.globl meteor_way
meteor_way:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CBF8, 0x4
.globl meteor_flash_request
meteor_flash_request:
    .word light_facing_model
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CC00, 0xC
.globl knight9_circle_turn
knight9_circle_turn:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CC0C, 0x8
.globl knight9_trail_a
knight9_trail_a:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CC14, 0x14
.globl knight9_trail_b
knight9_trail_b:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CC28, 0x14
.globl knight9_work
knight9_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CC3C, 0x4
.globl knight10_hit_model
knight10_hit_model:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CC40, 0x20
.globl knight10_circle_turn
knight10_circle_turn:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CC60, 0x8
.globl knight10_trail_a
knight10_trail_a:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CC68, 0x14
.globl knight10_trail_b
knight10_trail_b:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CC7C, 0x14
.globl knight10_work
knight10_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CC90, 0x4
.globl knight11_hit_model_a
knight11_hit_model_a:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CC94, 0x20
.globl knight11_hit_model_b
knight11_hit_model_b:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CCB4, 0x20
.globl knight11_place_model
knight11_place_model:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CCD4, 0x20
.globl knight11_model_place
knight11_model_place:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CCF4, 0x8
.globl knight11_trail
knight11_trail:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CCFC, 0x14
.globl knight11_work
knight11_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CD10, 0x4
.globl knight12_hit_model_a
knight12_hit_model_a:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CD14, 0x20
.globl knight12_hit_model_b
knight12_hit_model_b:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CD34, 0x20
.globl knight12_circle_turn
knight12_circle_turn:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CD54, 0x8
.globl knight12_trail
knight12_trail:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CD5C, 0x14
.globl knight12_work
knight12_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CD70, 0x4
.globl king_light_request
king_light_request:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CD74, 0x10
.globl king_light_matrix
king_light_matrix:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CD84, 0x8
.globl D_801ECD8C
D_801ECD8C:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CD8C, 0x8
.globl D_801ECD94
D_801ECD94:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CD94, 0x10
.globl king_hit_model
king_hit_model:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CDA4, 0x20
.globl king_glint_request
king_glint_request:
    .word light_facing_model
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CDC8, 0xC
.globl king_glint_place_a
king_glint_place_a:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CDD4, 0x8
.globl king_glint_place_b
king_glint_place_b:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CDDC, 0x8
.globl king_glint_size
king_glint_size:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CDE4, 0x8
.globl D_801ECDEC
D_801ECDEC:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CDEC, 0x8
.globl D_801ECDF4
D_801ECDF4:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CDF4, 0x10
.globl king_glint_work
king_glint_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CE04, 0x4
.globl king_trail
king_trail:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CE08, 0x28
.globl D_801ECE30
D_801ECE30:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CE30, 0x4
.globl D_801ECE34
D_801ECE34:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CE34, 0x4
.globl D_801ECE38
D_801ECE38:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CE38, 0x4
.globl tunnel_request_a
tunnel_request_a:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CE3C, 0x14
.globl tunnel_request_b
tunnel_request_b:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CE50, 0x14
.globl tunnel_request_c
tunnel_request_c:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CE64, 0x14
.globl tunnel_frame_work
tunnel_frame_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CE78, 0x4
.globl inward_ray_request
inward_ray_request:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CE7C, 0x10
.globl inward_ray_work
inward_ray_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CE8C, 0x4
.globl inward_rays_due
inward_rays_due:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CE90, 0x4
.globl outward_ray_request
outward_ray_request:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CE94, 0x10
.globl outward_ray_work
outward_ray_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CEA4, 0x4
.globl outward_rays_due
outward_rays_due:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CEA8, 0x4
.globl backdrop_picture
backdrop_picture:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CEAC, 0xC
.globl D_801ECEB8
D_801ECEB8:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CEB8, 0x1
.globl D_801ECEB9
D_801ECEB9:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CEB9, 0x1
.globl D_801ECEBA
D_801ECEBA:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CEBA, 0x6
.globl backdrop_scroll
backdrop_scroll:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CEC0, 0x4
.globl still_model_request
still_model_request:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CEC4, 0xA
.globl D_801ECECE
D_801ECECE:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CECE, 0x6
.globl still_model_work
still_model_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CED4, 0x4
.globl ball_request_a
ball_request_a:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CED8, 0x10
.globl ball_request_b
ball_request_b:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CEE8, 0x10
.globl ball_work
ball_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CEF8, 0x4
.globl beating_light_request
beating_light_request:
    .word light_turning_model
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CF00, 0x6
.globl D_801ECF06
D_801ECF06:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CF06, 0x6
.globl beating_light_work
beating_light_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CF0C, 0x4
.globl flight1_tunnels
flight1_tunnels:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CF10, 0x68
.globl flight2_tunnels
flight2_tunnels:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CF78, 0x68
.globl flight3_tunnel
flight3_tunnel:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3CFE0, 0x34
.globl flight4_tunnel
flight4_tunnel:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3D014, 0x68
.globl flight5_tunnel
flight5_tunnel:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3D07C, 0x34
.globl flight5_ball
flight5_ball:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3D0B0, 0x18
.globl flight6_ball
flight6_ball:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3D0C8, 0x18
.globl shell_wave_work
shell_wave_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3D0E0, 0x4
.globl shell_scatter_work
shell_scatter_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3D0E4, 0x4
.globl shell_request
shell_request:
    .word shell_mesh
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3D0EC, 0xC
.globl shell_side
shell_side:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3D0F8, 0x4
.globl shell_tiles
shell_tiles:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3D0FC, 0x4
.globl D_801ED100
D_801ED100:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3D100, 0x1C
.globl shell_work
shell_work:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3D11C, 0x4
.globl next_knight_slot
next_knight_slot:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3D120, 0x4
.globl tunnel_buffer_side
tunnel_buffer_side:
    .incbin "orig/psx-jp/MAGIC/KNIGHTS.BIN", 0x3D124, 0x4
