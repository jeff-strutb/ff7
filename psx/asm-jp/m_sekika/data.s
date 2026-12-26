# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_sekika 801B0000 D_801B0000
.section .data.D_801B0000, "aw", @progbits
.globl D_801B0000
D_801B0000:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x0, 0x4
.globl D_801B0004
D_801B0004:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x4, 0x4

# @data m_sekika 801B29BC petrify_ray_textures
.section .data.petrify_ray_textures, "aw", @progbits
.globl petrify_ray_textures
petrify_ray_textures:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x29BC, 0x180E0
.globl petrify_ray_model_odd
petrify_ray_model_odd:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x1AA9C, 0x2F4
.globl petrify_ray_model_even
petrify_ray_model_even:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x1AD90, 0x2924
.globl petrify_dust_frames
petrify_dust_frames:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x1D6B4, 0xC4
.globl petrify_ray_hit_request
petrify_ray_hit_request:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x1D778, 0x8
.globl D_801CD780
D_801CD780:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x1D780, 0xC
.globl D_801CD78C
D_801CD78C:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x1D78C, 0x4
.globl petrify_glimmer_animations
petrify_glimmer_animations:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x1D790, 0x14
.globl D_801CD7A4
D_801CD7A4:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x1D7A4, 0xC
.globl D_801CD7B0
D_801CD7B0:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x1D7B0, 0xE
.globl D_801CD7BE
D_801CD7BE:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x1D7BE, 0x6
.globl petrify_light_turn
petrify_light_turn:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x1D7C4, 0x8
.globl petrify_stone_turn
petrify_stone_turn:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x1D7CC, 0x8
.globl petrify_stone_scale
petrify_stone_scale:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x1D7D4, 0x10
.globl petrify_stone_request
petrify_stone_request:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x1D7E4, 0xA
.globl D_801CD7EE
D_801CD7EE:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x1D7EE, 0x6
.globl petrify_stone_models
petrify_stone_models:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x1D7F4, 0x20
.globl petrify_ray_level
petrify_ray_level:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x1D814, 0x4
.globl petrify_ray_request
petrify_ray_request:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x1D818, 0x2C
.globl petrify_ray_way
petrify_ray_way:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x1D844, 0x2
.globl D_801CD846
D_801CD846:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x1D846, 0x2
.globl D_801CD848
D_801CD848:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x1D848, 0x4
.globl petrify_ray_space
petrify_ray_space:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x1D84C, 0x20
.globl petrify_ray_packet_buffers
petrify_ray_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x1D86C, 0x18000
.globl petrify_ray_packet_pointer
petrify_ray_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x3586C, 0x4
.globl petrify_piece_places
petrify_piece_places:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x35870, 0x2
.globl D_801E5872
D_801E5872:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x35872, 0x2
.globl D_801E5874
D_801E5874:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x35874, 0x3FC
.globl petrify_piece_ways
petrify_piece_ways:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x35C70, 0x2
.globl D_801E5C72
D_801E5C72:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x35C72, 0x2
.globl D_801E5C74
D_801E5C74:
    .incbin "orig/psx-jp/MAGIC/SEKIKA.BIN", 0x35C74, 0x3FC
