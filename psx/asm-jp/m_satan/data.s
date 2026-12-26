# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_satan 801B006C D_801B006C
.section .data.D_801B006C, "aw", @progbits
.globl D_801B006C
D_801B006C:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x6C, 0x4

# @data m_satan 801B67C8 satan_textures
.section .data.satan_textures, "aw", @progbits
.globl satan_textures
satan_textures:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x67C8, 0x81C8
.globl satan_flash_model
satan_flash_model:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0xE990, 0x5BC
.globl satan_ghost_model
satan_ghost_model:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0xEF4C, 0xA34
.globl satan_ground_mesh
satan_ground_mesh:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0xF980, 0x4
.globl D_801BF984
D_801BF984:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0xF984, 0x2B90
.globl D_801C2514
D_801C2514:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x12514, 0x33B4
.globl D_801C58C8
D_801C58C8:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x158C8, 0x2B90
.globl D_801C8458
D_801C8458:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x18458, 0x10
.globl D_801C8468
D_801C8468:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x18468, 0x18
.globl D_801C8480
D_801C8480:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x18480, 0x4
.globl D_801C8484
D_801C8484:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x18484, 0x4
.globl D_801C8488
D_801C8488:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x18488, 0x18C
.globl satan_ghost_front
satan_ghost_front:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x18614, 0x10
.globl satan_camera_script
satan_camera_script:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x18624, 0x70
.globl D_801C8694
D_801C8694:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x18694, 0x1
.globl D_801C8695
D_801C8695:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x18695, 0x1
.globl D_801C8696
D_801C8696:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x18696, 0x6
.globl satan_ground_cover
satan_ground_cover:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x1869C, 0x28
.globl satan_ground_clear
satan_ground_clear:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x186C4, 0x18
.globl satan_picture_area
satan_picture_area:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x186DC, 0x8
.globl satan_palette
satan_palette:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x186E4, 0x4
.globl satan_palette_area
satan_palette_area:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x186E8, 0x8
.globl satan_camera_eye
satan_camera_eye:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x186F0, 0x2
.globl D_801C86F2
D_801C86F2:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x186F2, 0xA
.globl D_801C86FC
D_801C86FC:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x186FC, 0x2
.globl D_801C86FE
D_801C86FE:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x186FE, 0x2
.globl D_801C8700
D_801C8700:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x18700, 0x1C
.globl satan_camera_aim
satan_camera_aim:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x1871C, 0x2
.globl D_801C871E
D_801C871E:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x1871E, 0xA
.globl D_801C8728
D_801C8728:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x18728, 0x2
.globl D_801C872A
D_801C872A:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x1872A, 0x2
.globl D_801C872C
D_801C872C:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x1872C, 0x1C
.globl satan_camera_point
satan_camera_point:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x18748, 0x4
.globl satan_camera_other_point
satan_camera_other_point:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x1874C, 0x4
.globl satan_draw_settings
satan_draw_settings:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x18750, 0x40
.globl satan_draw_area
satan_draw_area:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x18790, 0xC
.globl satan_draw_offset
satan_draw_offset:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x1879C, 0xC
.globl satan_draw_corner
satan_draw_corner:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x187A8, 0x2
.globl D_801C87AA
D_801C87AA:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x187AA, 0x2
.globl satan_packets_a
satan_packets_a:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x187AC, 0xC000
.globl satan_packets_b
satan_packets_b:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x247AC, 0xC000
.globl satan_packet_pointer
satan_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x307AC, 0x4
.globl satan_packet_task
satan_packet_task:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x307B0, 0x4
.globl satan_targets
satan_targets:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x307B4, 0x4
.globl satan_attacker
satan_attacker:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x307B8, 0xC
.globl satan_turned_round
satan_turned_round:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x307C4, 0x4
.globl satan_actor_places
satan_actor_places:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x307C8, 0x2
.globl D_801E07CA
D_801E07CA:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x307CA, 0x4E
.globl satan_actor_flags
satan_actor_flags:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x30818, 0xC
.globl satan_ground_space
satan_ground_space:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x30824, 0x14
.globl D_801E0838
D_801E0838:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x30838, 0x4
.globl D_801E083C
D_801E083C:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x3083C, 0x4
.globl D_801E0840
D_801E0840:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x30840, 0x4
.globl satan_point_moves
satan_point_moves:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x30844, 0x9A8
.globl satan_ghost_count
satan_ghost_count:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x311EC, 0x4
.globl satan_ghosts
satan_ghosts:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x311F0, 0x4
.globl D_801E11F4
D_801E11F4:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x311F4, 0x2
.globl D_801E11F6
D_801E11F6:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x311F6, 0x2
.globl D_801E11F8
D_801E11F8:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x311F8, 0xC
.globl D_801E1204
D_801E1204:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31204, 0x20
.globl D_801E1224
D_801E1224:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31224, 0x2
.globl D_801E1226
D_801E1226:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31226, 0x2
.globl D_801E1228
D_801E1228:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31228, 0x14
.globl D_801E123C
D_801E123C:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x3123C, 0xC
.globl D_801E1248
D_801E1248:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31248, 0xC
.globl D_801E1254
D_801E1254:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31254, 0x45C
.globl satan_ghost_trails
satan_ghost_trails:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x316B0, 0x160
.globl satan_trail_places
satan_trail_places:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31810, 0x200
.globl satan_state
satan_state:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A10, 0x4
.globl satan_hand_camera
satan_hand_camera:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A14, 0x4
.globl D_801E1A18
D_801E1A18:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A18, 0x4
.globl D_801E1A1C
D_801E1A1C:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A1C, 0x8
.globl D_801E1A24
D_801E1A24:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A24, 0x2
.globl D_801E1A26
D_801E1A26:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A26, 0x2
.globl D_801E1A28
D_801E1A28:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A28, 0x4
.globl D_801E1A2C
D_801E1A2C:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A2C, 0x2
.globl D_801E1A2E
D_801E1A2E:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A2E, 0x2
.globl D_801E1A30
D_801E1A30:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A30, 0x2
.globl D_801E1A32
D_801E1A32:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A32, 0x2
.globl D_801E1A34
D_801E1A34:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A34, 0x2
.globl D_801E1A36
D_801E1A36:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A36, 0x2
.globl D_801E1A38
D_801E1A38:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A38, 0x4
.globl D_801E1A3C
D_801E1A3C:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A3C, 0x2
.globl D_801E1A3E
D_801E1A3E:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A3E, 0x2
.globl D_801E1A40
D_801E1A40:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A40, 0x4
.globl D_801E1A44
D_801E1A44:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A44, 0x2
.globl D_801E1A46
D_801E1A46:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A46, 0x2
.globl D_801E1A48
D_801E1A48:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A48, 0x2
.globl D_801E1A4A
D_801E1A4A:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A4A, 0x2
.globl D_801E1A4C
D_801E1A4C:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A4C, 0x2
.globl D_801E1A4E
D_801E1A4E:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A4E, 0x2
.globl D_801E1A50
D_801E1A50:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A50, 0x4
.globl D_801E1A54
D_801E1A54:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A54, 0x4
.globl D_801E1A58
D_801E1A58:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A58, 0x6
.globl D_801E1A5E
D_801E1A5E:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A5E, 0x4
.globl D_801E1A62
D_801E1A62:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A62, 0x4
.globl D_801E1A66
D_801E1A66:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A66, 0x6
.globl satan_pieces
satan_pieces:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A6C, 0x2
.globl D_801E1A6E
D_801E1A6E:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A6E, 0x2
.globl D_801E1A70
D_801E1A70:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A70, 0x2
.globl D_801E1A72
D_801E1A72:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A72, 0x2
.globl D_801E1A74
D_801E1A74:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A74, 0x4
.globl D_801E1A78
D_801E1A78:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A78, 0x2
.globl D_801E1A7A
D_801E1A7A:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A7A, 0x2
.globl D_801E1A7C
D_801E1A7C:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A7C, 0x2
.globl D_801E1A7E
D_801E1A7E:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A7E, 0x2
.globl D_801E1A80
D_801E1A80:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A80, 0x2
.globl D_801E1A82
D_801E1A82:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x31A82, 0x30C2
.globl satan_squares
satan_squares:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x34B44, 0x1F8
.globl satan_square_face_count
satan_square_face_count:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x34D3C, 0x4
.globl satan_square_faces
satan_square_faces:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x34D40, 0x4
.globl D_801E4D44
D_801E4D44:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x34D44, 0x4
.globl D_801E4D48
D_801E4D48:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x34D48, 0x30CE
.globl camera_script_variables
camera_script_variables:
    .incbin "orig/psx-jp/MAGIC/SATAN.BIN", 0x37E16, 0x16
