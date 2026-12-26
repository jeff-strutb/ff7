# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_dethper 801B1DE4 despell_textures
.section .data.despell_textures, "aw", @progbits
.globl despell_textures
despell_textures:
    .incbin "orig/psx-jp/MAGIC/DETHPER.BIN", 0x1DE4, 0x4220
.globl despell_small_model
despell_small_model:
    .incbin "orig/psx-jp/MAGIC/DETHPER.BIN", 0x6004, 0xC4
.globl despell_model
despell_model:
    .incbin "orig/psx-jp/MAGIC/DETHPER.BIN", 0x60C8, 0x204
.globl despell_light_model
despell_light_model:
    .incbin "orig/psx-jp/MAGIC/DETHPER.BIN", 0x62CC, 0xDE0
.globl despell_model_direction
despell_model_direction:
    .incbin "orig/psx-jp/MAGIC/DETHPER.BIN", 0x70AC, 0x10
.globl despell_light_direction
despell_light_direction:
    .incbin "orig/psx-jp/MAGIC/DETHPER.BIN", 0x70BC, 0x10
.globl despell_small_model_direction
despell_small_model_direction:
    .incbin "orig/psx-jp/MAGIC/DETHPER.BIN", 0x70CC, 0x10
.globl despell_small_start_frames
despell_small_start_frames:
    .incbin "orig/psx-jp/MAGIC/DETHPER.BIN", 0x70DC, 0x8
.globl despell_first_packet_buffer
despell_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/DETHPER.BIN", 0x70E4, 0xC000
.globl despell_second_packet_buffer
despell_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/DETHPER.BIN", 0x130E4, 0xC000
.globl despell_packet_pointer
despell_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/DETHPER.BIN", 0x1F0E4, 0x4
.globl despell_packet_task
despell_packet_task:
    .incbin "orig/psx-jp/MAGIC/DETHPER.BIN", 0x1F0E8, 0x4
.globl despell_piece_set
despell_piece_set:
    .incbin "orig/psx-jp/MAGIC/DETHPER.BIN", 0x1F0EC, 0x4
.globl despell_pieces
despell_pieces:
    .incbin "orig/psx-jp/MAGIC/DETHPER.BIN", 0x1F0F0, 0x8
.globl D_801CF0F8
D_801CF0F8:
    .incbin "orig/psx-jp/MAGIC/DETHPER.BIN", 0x1F0F8, 0x2
.globl D_801CF0FA
D_801CF0FA:
    .incbin "orig/psx-jp/MAGIC/DETHPER.BIN", 0x1F0FA, 0x2
.globl D_801CF0FC
D_801CF0FC:
    .incbin "orig/psx-jp/MAGIC/DETHPER.BIN", 0x1F0FC, 0x4
.globl D_801CF100
D_801CF100:
    .incbin "orig/psx-jp/MAGIC/DETHPER.BIN", 0x1F100, 0x2
.globl D_801CF102
D_801CF102:
    .incbin "orig/psx-jp/MAGIC/DETHPER.BIN", 0x1F102, 0x2
.globl D_801CF104
D_801CF104:
    .incbin "orig/psx-jp/MAGIC/DETHPER.BIN", 0x1F104, 0x11EC
