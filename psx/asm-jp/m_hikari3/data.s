# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_hikari3 801B08A8 red_glow_textures_1
.section .data.red_glow_textures_1, "aw", @progbits
.globl red_glow_textures_1
red_glow_textures_1:
    .incbin "orig/psx-jp/MAGIC/HIKARI3.BIN", 0x8A8, 0x4044
.globl red_glow_flash_frames
red_glow_flash_frames:
    .incbin "orig/psx-jp/MAGIC/HIKARI3.BIN", 0x48EC, 0x94
.globl red_glow_textures_2
red_glow_textures_2:
    .incbin "orig/psx-jp/MAGIC/HIKARI3.BIN", 0x4980, 0x4044
.globl red_glow_explosion_frames
red_glow_explosion_frames:
    .incbin "orig/psx-jp/MAGIC/HIKARI3.BIN", 0x89C4, 0xC4
.globl red_glow_level
red_glow_level:
    .incbin "orig/psx-jp/MAGIC/HIKARI3.BIN", 0x8A88, 0x2
.globl red_glow_step
red_glow_step:
    .incbin "orig/psx-jp/MAGIC/HIKARI3.BIN", 0x8A8A, 0xA
.globl D_801B8A94
D_801B8A94:
    .incbin "orig/psx-jp/MAGIC/HIKARI3.BIN", 0x8A94, 0xC
.globl D_801B8AA0
D_801B8AA0:
    .incbin "orig/psx-jp/MAGIC/HIKARI3.BIN", 0x8AA0, 0x4
.globl red_glow_packet_buffers
red_glow_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/HIKARI3.BIN", 0x8AA4, 0x18000
.globl red_glow_packet_pointer
red_glow_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/HIKARI3.BIN", 0x20AA4, 0x4
.globl red_glow_display_flags
red_glow_display_flags:
    .incbin "orig/psx-jp/MAGIC/HIKARI3.BIN", 0x20AA8, 0x14
