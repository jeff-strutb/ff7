# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_hikari2 801B08E8 blue_glow_textures_1
.section .data.blue_glow_textures_1, "aw", @progbits
.globl blue_glow_textures_1
blue_glow_textures_1:
    .incbin "orig/psx-jp/MAGIC/HIKARI2.BIN", 0x8E8, 0x4044
.globl blue_glow_flash_frames
blue_glow_flash_frames:
    .incbin "orig/psx-jp/MAGIC/HIKARI2.BIN", 0x492C, 0x94
.globl blue_glow_textures_2
blue_glow_textures_2:
    .incbin "orig/psx-jp/MAGIC/HIKARI2.BIN", 0x49C0, 0x4044
.globl blue_glow_explosion_frames
blue_glow_explosion_frames:
    .incbin "orig/psx-jp/MAGIC/HIKARI2.BIN", 0x8A04, 0xC4
.globl blue_glow_level
blue_glow_level:
    .incbin "orig/psx-jp/MAGIC/HIKARI2.BIN", 0x8AC8, 0x2
.globl blue_glow_step
blue_glow_step:
    .incbin "orig/psx-jp/MAGIC/HIKARI2.BIN", 0x8ACA, 0xA
.globl D_801B8AD4
D_801B8AD4:
    .incbin "orig/psx-jp/MAGIC/HIKARI2.BIN", 0x8AD4, 0xC
.globl D_801B8AE0
D_801B8AE0:
    .incbin "orig/psx-jp/MAGIC/HIKARI2.BIN", 0x8AE0, 0x4
.globl blue_glow_packet_buffers
blue_glow_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/HIKARI2.BIN", 0x8AE4, 0x18000
.globl blue_glow_packet_pointer
blue_glow_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/HIKARI2.BIN", 0x20AE4, 0x4
.globl blue_glow_display_flags
blue_glow_display_flags:
    .incbin "orig/psx-jp/MAGIC/HIKARI2.BIN", 0x20AE8, 0x14
