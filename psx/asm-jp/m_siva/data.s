# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_siva 801B4B1C shiva_textures
.section .data.shiva_textures, "aw", @progbits
.globl shiva_textures
shiva_textures:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x4B1C, 0x25110
.globl D_801D9C2C
D_801D9C2C:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x29C2C, 0xC8
.globl D_801D9CF4
D_801D9CF4:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x29CF4, 0x1A4
.globl shiva_data
shiva_data:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x29E98, 0x16170
.globl shiva_ice_meshes
shiva_ice_meshes:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40008, 0x10
.globl shiva_turn
shiva_turn:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40018, 0x2
.globl D_801F001A
D_801F001A:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x4001A, 0x6
.globl shiva_matrix
shiva_matrix:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40020, 0x14
.globl D_801F0034
D_801F0034:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40034, 0x4
.globl D_801F0038
D_801F0038:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40038, 0x4
.globl D_801F003C
D_801F003C:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x4003C, 0x4
.globl shiva_billboard_matrix
shiva_billboard_matrix:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40040, 0x8
.globl D_801F0048
D_801F0048:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40048, 0x8
.globl D_801F0050
D_801F0050:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40050, 0x8
.globl D_801F0058
D_801F0058:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40058, 0x4
.globl D_801F005C
D_801F005C:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x4005C, 0x4
.globl shiva_camera_script
shiva_camera_script:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40060, 0xD4
.globl shiva_other_camera_script
shiva_other_camera_script:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40134, 0xD4
.globl shiva_ice_face_work
shiva_ice_face_work:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40208, 0x4
.globl shiva_falling_forces
shiva_falling_forces:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x4020C, 0x28
.globl shiva_swirl_forces
shiva_swirl_forces:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40234, 0x3C
.globl shiva_breath_forces
shiva_breath_forces:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40270, 0x28
.globl shiva_flake_request
shiva_flake_request:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40298, 0xC
.globl shiva_flake_start_step
shiva_flake_start_step:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x402A4, 0x8
.globl shiva_flake_place_work
shiva_flake_place_work:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x402AC, 0x4
.globl shiva_spotlight_request
shiva_spotlight_request:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x402B0, 0xA
.globl D_801F02BA
D_801F02BA:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x402BA, 0x6
.globl shiva_cold_ball_request
shiva_cold_ball_request:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x402C0, 0xA
.globl D_801F02CA
D_801F02CA:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x402CA, 0x6
.globl shiva_cold_shell_request
shiva_cold_shell_request:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x402D0, 0xA
.globl D_801F02DA
D_801F02DA:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x402DA, 0x6
.globl shiva_cold_shell_work
shiva_cold_shell_work:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x402E0, 0x4
.globl shiva_glitter_owed
shiva_glitter_owed:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x402E4, 0xC
.globl D_801F02F0
D_801F02F0:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x402F0, 0x4
.globl shiva_breath_request
shiva_breath_request:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x402F4, 0x10
.globl shiva_breath_work
shiva_breath_work:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40304, 0x4
.globl shiva_next_breath_matrix
shiva_next_breath_matrix:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40308, 0x4
.globl shiva_breath_start_work
shiva_breath_start_work:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x4030C, 0x4
.globl shiva_ice_places
shiva_ice_places:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40310, 0x2
.globl D_801F0312
D_801F0312:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40312, 0x2
.globl D_801F0314
D_801F0314:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40314, 0x1C
.globl shiva_ice_side_work
shiva_ice_side_work:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40330, 0x8
.globl shiva_ice_request
shiva_ice_request:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40338, 0xA
.globl D_801F0342
D_801F0342:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40342, 0x6
.globl shiva_ice_block_work
shiva_ice_block_work:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40348, 0xC
.globl D_801F0354
D_801F0354:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40354, 0x4
.globl shiva_smoke_work
shiva_smoke_work:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40358, 0x4
.globl shiva_smoke_count
shiva_smoke_count:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x4035C, 0x4
.globl shiva_smoke_turn
shiva_smoke_turn:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40360, 0x8
.globl shiva_smoke_start_work
shiva_smoke_start_work:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40368, 0x4
.globl shiva_swirl_axis
shiva_swirl_axis:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x4036C, 0x8
.globl shiva_swirl_matrix_work
shiva_swirl_matrix_work:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40374, 0x8
.globl shiva_hand_offset
shiva_hand_offset:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x4037C, 0x8
.globl shiva_hand_work
shiva_hand_work:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40384, 0x4
.globl shiva_own_place
shiva_own_place:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40388, 0x2
.globl D_801F038A
D_801F038A:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x4038A, 0x6
.globl shiva_own_place_work
shiva_own_place_work:
    .incbin "orig/psx-jp/MAGIC/SIVA.BIN", 0x40390, 0x4
