# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_queir 801B2E48 quake2_textures
.section .data.quake2_textures, "aw", @progbits
.globl quake2_textures
quake2_textures:
    .incbin "orig/psx-jp/MAGIC/QUEIR.BIN", 0x2E48, 0xF624
.globl quake2_sine_less_three_quarters
quake2_sine_less_three_quarters:
    .incbin "orig/psx-jp/MAGIC/QUEIR.BIN", 0x1246C, 0x800
.globl quake2_sine_less_half
quake2_sine_less_half:
    .incbin "orig/psx-jp/MAGIC/QUEIR.BIN", 0x12C6C, 0x27C
.globl quake2_first_ring_model
quake2_first_ring_model:
    .incbin "orig/psx-jp/MAGIC/QUEIR.BIN", 0x12EE8, 0x194
.globl quake2_second_ring_model
quake2_second_ring_model:
    .incbin "orig/psx-jp/MAGIC/QUEIR.BIN", 0x1307C, 0x194
.globl quake2_ground_model
quake2_ground_model:
    .incbin "orig/psx-jp/MAGIC/QUEIR.BIN", 0x13210, 0x25C
.globl quake2_sine_less_quarter
quake2_sine_less_quarter:
    .incbin "orig/psx-jp/MAGIC/QUEIR.BIN", 0x1346C, 0x800
.globl quake2_quarter_sine
quake2_quarter_sine:
    .incbin "orig/psx-jp/MAGIC/QUEIR.BIN", 0x13C6C, 0x808
.globl D_801C4474
D_801C4474:
    .incbin "orig/psx-jp/MAGIC/QUEIR.BIN", 0x14474, 0x4
.globl D_801C4478
D_801C4478:
    .incbin "orig/psx-jp/MAGIC/QUEIR.BIN", 0x14478, 0x8
.globl quake2_stone_matrix
quake2_stone_matrix:
    .incbin "orig/psx-jp/MAGIC/QUEIR.BIN", 0x14480, 0x8
.globl D_801C4488
D_801C4488:
    .incbin "orig/psx-jp/MAGIC/QUEIR.BIN", 0x14488, 0x18
.globl quake2_first_packet_buffer
quake2_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/QUEIR.BIN", 0x144A0, 0xC000
.globl quake2_second_packet_buffer
quake2_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/QUEIR.BIN", 0x204A0, 0xC000
.globl quake2_packet
quake2_packet:
    .incbin "orig/psx-jp/MAGIC/QUEIR.BIN", 0x2C4A0, 0x4
.globl quake2_packet_buffer_task
quake2_packet_buffer_task:
    .incbin "orig/psx-jp/MAGIC/QUEIR.BIN", 0x2C4A4, 0x4
.globl quake2_targets
quake2_targets:
    .incbin "orig/psx-jp/MAGIC/QUEIR.BIN", 0x2C4A8, 0x4
.globl quake2_pieces
quake2_pieces:
    .incbin "orig/psx-jp/MAGIC/QUEIR.BIN", 0x2C4AC, 0x2
.globl D_801DC4AE
D_801DC4AE:
    .incbin "orig/psx-jp/MAGIC/QUEIR.BIN", 0x2C4AE, 0x2
.globl D_801DC4B0
D_801DC4B0:
    .incbin "orig/psx-jp/MAGIC/QUEIR.BIN", 0x2C4B0, 0x2
.globl D_801DC4B2
D_801DC4B2:
    .incbin "orig/psx-jp/MAGIC/QUEIR.BIN", 0x2C4B2, 0x2
.globl D_801DC4B4
D_801DC4B4:
    .incbin "orig/psx-jp/MAGIC/QUEIR.BIN", 0x2C4B4, 0x4
.globl D_801DC4B8
D_801DC4B8:
    .incbin "orig/psx-jp/MAGIC/QUEIR.BIN", 0x2C4B8, 0x2
.globl D_801DC4BA
D_801DC4BA:
    .incbin "orig/psx-jp/MAGIC/QUEIR.BIN", 0x2C4BA, 0x2
.globl D_801DC4BC
D_801DC4BC:
    .incbin "orig/psx-jp/MAGIC/QUEIR.BIN", 0x2C4BC, 0x2
.globl D_801DC4BE
D_801DC4BE:
    .incbin "orig/psx-jp/MAGIC/QUEIR.BIN", 0x2C4BE, 0x2
.globl D_801DC4C0
D_801DC4C0:
    .incbin "orig/psx-jp/MAGIC/QUEIR.BIN", 0x2C4C0, 0x2
.globl D_801DC4C2
D_801DC4C2:
    .incbin "orig/psx-jp/MAGIC/QUEIR.BIN", 0x2C4C2, 0x8EA
