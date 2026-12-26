# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_titan 801B5468 titan_textures
.section .data.titan_textures, "aw", @progbits
.globl titan_textures
titan_textures:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x5468, 0x8040
.globl titan_ground_mesh
titan_ground_mesh:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0xD4A8, 0x4
.globl titan_ground_corners
titan_ground_corners:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0xD4AC, 0xDE8
.globl titan_bulge_corners
titan_bulge_corners:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0xE294, 0x13C0
.globl titan_slab_mesh
titan_slab_mesh:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0xF654, 0x4
.globl titan_slab_corners
titan_slab_corners:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0xF658, 0x1050
.globl titan_pit_mesh
titan_pit_mesh:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x106A8, 0x4
.globl titan_pit_corners
titan_pit_corners:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x106AC, 0x380
.globl D_801C0A2C
D_801C0A2C:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x10A2C, 0xC8
.globl D_801C0AF4
D_801C0AF4:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x10AF4, 0x3D4
.globl titan_data
titan_data:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x10EC8, 0x126EC
.globl titan_scene_turn
titan_scene_turn:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x235B4, 0x2
.globl D_801D35B6
D_801D35B6:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x235B6, 0x6
.globl titan_piece_scale
titan_piece_scale:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x235BC, 0x10
.globl titan_camera_script_a
titan_camera_script_a:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x235CC, 0x10C
.globl titan_camera_script_b
titan_camera_script_b:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x236D8, 0x128
.globl titan_shake_task
titan_shake_task:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x23800, 0x4
.globl titan_stage_request
titan_stage_request:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x23804, 0x24
.globl D_801D3828
D_801D3828:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x23828, 0x4
.globl D_801D382C
D_801D382C:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x2382C, 0x4
.globl D_801D3830
D_801D3830:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x23830, 0x18
.globl D_801D3848
D_801D3848:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x23848, 0x4
.globl D_801D384C
D_801D384C:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x2384C, 0x4
.globl D_801D3850
D_801D3850:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x23850, 0x4
.globl titan_brightening_quad
titan_brightening_quad:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x23854, 0x34
.globl D_801D3888
D_801D3888:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x23888, 0x2
.globl D_801D388A
D_801D388A:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x2388A, 0x12
.globl D_801D389C
D_801D389C:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x2389C, 0x4
.globl titan_ground_request
titan_ground_request:
    .word titan_ground_mesh
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x238A4, 0xC
.globl titan_hollow_request
titan_hollow_request:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x238B0, 0x10
.globl titan_ground_matrix
titan_ground_matrix:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x238C0, 0x28
.globl D_801D38E8
D_801D38E8:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x238E8, 0x4
.globl titan_smoke_tilt
titan_smoke_tilt:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x238EC, 0x8
.globl titan_pit_angles
titan_pit_angles:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x238F4, 0x8
.globl titan_pit_scale
titan_pit_scale:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x238FC, 0x10
.globl titan_clod_request
titan_clod_request:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x2390C, 0x4
.globl D_801D3910
D_801D3910:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x23910, 0x6
.globl D_801D3916
D_801D3916:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x23916, 0x1A
.globl D_801D3930
D_801D3930:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x23930, 0x4
.globl D_801D3934
D_801D3934:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x23934, 0x4
.globl D_801D3938
D_801D3938:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x23938, 0x4
.globl titan_slab_request
titan_slab_request:
    .word titan_slab_mesh
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x23940, 0xC
.globl titan_pit_request
titan_pit_request:
    .word titan_pit_mesh
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x23950, 0x6
.globl D_801D3956
D_801D3956:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x23956, 0x6
.globl titan_slab_angles
titan_slab_angles:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x2395C, 0x8
.globl titan_pit_matrix
titan_pit_matrix:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x23964, 0x14
.globl D_801D3978
D_801D3978:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x23978, 0x4
.globl D_801D397C
D_801D397C:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x2397C, 0x4
.globl D_801D3980
D_801D3980:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x23980, 0x4
.globl titan_copy_area
titan_copy_area:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x23984, 0x8
.globl titan_view_a
titan_view_a:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x2398C, 0x8
.globl titan_view_b
titan_view_b:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x23994, 0x8
.globl titan_black_pixels
titan_black_pixels:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x2399C, 0x4
.globl titan_black_area
titan_black_area:
    .incbin "orig/psx-jp/MAGIC/TITAN.BIN", 0x239A0, 0x8
