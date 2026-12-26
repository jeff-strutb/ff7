# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_alex 801B0024 D_801B0024
.section .data.D_801B0024, "aw", @progbits
.globl D_801B0024
D_801B0024:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x24, 0x4

# @data m_alex 801B6BEC alexander_textures
.section .data.alexander_textures, "aw", @progbits
.globl alexander_textures
alexander_textures:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x6BEC, 0x8060
.globl alexander_light_textures
alexander_light_textures:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0xEC4C, 0x81A0
.globl ground_mesh
ground_mesh:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x16DEC, 0x17C54
.globl D_801DEA40
D_801DEA40:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x2EA40, 0x304
.globl alexander_data
alexander_data:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x2ED44, 0xEDEC
.globl summon_space
summon_space:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DB30, 0x1C
.globl D_801EDB4C
D_801EDB4C:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DB4C, 0x4
.globl summon_turn
summon_turn:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DB50, 0x2
.globl D_801EDB52
D_801EDB52:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DB52, 0x6
.globl ground_picture_request
ground_picture_request:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DB58, 0xA
.globl D_801EDB62
D_801EDB62:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DB62, 0x12
.globl D_801EDB74
D_801EDB74:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DB74, 0x2
.globl D_801EDB76
D_801EDB76:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DB76, 0x12
.globl D_801EDB88
D_801EDB88:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DB88, 0xA
.globl D_801EDB92
D_801EDB92:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DB92, 0x6
.globl D_801EDB98
D_801EDB98:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DB98, 0x2
.globl D_801EDB9A
D_801EDB9A:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DB9A, 0x6
.globl alexander_camera_script_a
alexander_camera_script_a:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DBA0, 0x120
.globl alexander_camera_script_b
alexander_camera_script_b:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DCC0, 0x12C
.globl alexander_billboard_matrix
alexander_billboard_matrix:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DDEC, 0x8
.globl D_801EDDF4
D_801EDDF4:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DDF4, 0x8
.globl D_801EDDFC
D_801EDDFC:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DDFC, 0x8
.globl D_801EDE04
D_801EDE04:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DE04, 0x4
.globl D_801EDE08
D_801EDE08:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DE08, 0x4
.globl ground_picture_view
ground_picture_view:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DE0C, 0x20
.globl ground_picture_place
ground_picture_place:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DE2C, 0x10
.globl D_801EDE3C
D_801EDE3C:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DE3C, 0xC
.globl D_801EDE48
D_801EDE48:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DE48, 0x4
.globl ground_picture_area
ground_picture_area:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DE4C, 0x8
.globl ground_mesh_request
ground_mesh_request:
    .word ground_mesh
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DE58, 0xC
.globl ground_mesh_matrix
ground_mesh_matrix:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DE64, 0x20
.globl ground_shapes
ground_shapes:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DE84, 0x28
.globl ground_side
ground_side:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DEAC, 0x24
.globl ground_quads
ground_quads:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DED0, 0xC0
.globl ground_work
ground_work:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DF90, 0xC
.globl D_801EDF9C
D_801EDF9C:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DF9C, 0x8
.globl falling_piece_request
falling_piece_request:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DFA4, 0x4
.globl D_801EDFA8
D_801EDFA8:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DFA8, 0x6
.globl D_801EDFAE
D_801EDFAE:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DFAE, 0x6
.globl falling_piece_models
falling_piece_models:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DFB4, 0xC
.globl falling_piece_work
falling_piece_work:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DFC0, 0x10
.globl D_801EDFD0
D_801EDFD0:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DFD0, 0x4
.globl puff_jet_origin
puff_jet_origin:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DFD4, 0x8
.globl puff_jet_work
puff_jet_work:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DFDC, 0x4
.globl light_ray_sources
light_ray_sources:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DFE0, 0x10
.globl light_ray_work
light_ray_work:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DFF0, 0x4
.globl light_line_work
light_line_work:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DFF4, 0x4
.globl light_sweep_work
light_sweep_work:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DFF8, 0x4
.globl blast_flash_request
blast_flash_request:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3DFFC, 0xA
.globl D_801EE006
D_801EE006:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3E006, 0x9A
.globl blast_spoke_request
blast_spoke_request:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3E0A0, 0xA
.globl D_801EE0AA
D_801EE0AA:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3E0AA, 0x6
.globl blast_spoke_work
blast_spoke_work:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3E0B0, 0x4
.globl blast_dome_request
blast_dome_request:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3E0B4, 0xA
.globl D_801EE0BE
D_801EE0BE:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3E0BE, 0x6
.globl blast_dome_matrix
blast_dome_matrix:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3E0C4, 0x8
.globl D_801EE0CC
D_801EE0CC:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3E0CC, 0x8
.globl D_801EE0D4
D_801EE0D4:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3E0D4, 0x10
.globl blast_dome_work
blast_dome_work:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3E0E4, 0x4
.globl blast_sprite_frames
blast_sprite_frames:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3E0E8, 0x30
.globl blast_sprite_request
blast_sprite_request:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3E118, 0xC
.globl blast_sprite_matrix
blast_sprite_matrix:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3E124, 0x20
.globl blast_piece_request
blast_piece_request:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3E144, 0x4
.globl D_801EE148
D_801EE148:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3E148, 0x6
.globl D_801EE14E
D_801EE14E:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3E14E, 0x6
.globl blast_piece_models
blast_piece_models:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3E154, 0xC
.globl blast_piece_work
blast_piece_work:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3E160, 0x4
.globl ground_crack_work
ground_crack_work:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3E164, 0x4
.globl landing_puff_places
landing_puff_places:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3E168, 0x4
.globl D_801EE16C
D_801EE16C:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3E16C, 0xC
.globl ground_crack_middle
ground_crack_middle:
    .incbin "orig/psx-jp/MAGIC/ALEX.BIN", 0x3E178, 0x4
