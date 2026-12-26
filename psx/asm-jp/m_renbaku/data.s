# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_renbaku 801B0948 chain_explosion_textures
.section .data.chain_explosion_textures, "aw", @progbits
.globl chain_explosion_textures
chain_explosion_textures:
    .incbin "orig/psx-jp/MAGIC/RENBAKU.BIN", 0x948, 0x10818
.globl chain_explosion_request
chain_explosion_request:
    .incbin "orig/psx-jp/MAGIC/RENBAKU.BIN", 0x11160, 0x8
.globl D_801C1168
D_801C1168:
    .incbin "orig/psx-jp/MAGIC/RENBAKU.BIN", 0x11168, 0x4
.globl chain_explosion_first_packet_buffer
chain_explosion_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/RENBAKU.BIN", 0x1116C, 0xC000
.globl chain_explosion_second_packet_buffer
chain_explosion_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/RENBAKU.BIN", 0x1D16C, 0xC000
.globl chain_explosion_packets
chain_explosion_packets:
    .incbin "orig/psx-jp/MAGIC/RENBAKU.BIN", 0x2916C, 0x4
.globl chain_explosion_packet_buffer_task
chain_explosion_packet_buffer_task:
    .incbin "orig/psx-jp/MAGIC/RENBAKU.BIN", 0x29170, 0x4
.globl chain_explosion_targets
chain_explosion_targets:
    .incbin "orig/psx-jp/MAGIC/RENBAKU.BIN", 0x29174, 0x4
.globl chain_explosion_next
chain_explosion_next:
    .incbin "orig/psx-jp/MAGIC/RENBAKU.BIN", 0x29178, 0x4
.globl chain_explosion_places
chain_explosion_places:
    .incbin "orig/psx-jp/MAGIC/RENBAKU.BIN", 0x2917C, 0x2
.globl D_801D917E
D_801D917E:
    .incbin "orig/psx-jp/MAGIC/RENBAKU.BIN", 0x2917E, 0x2
.globl D_801D9180
D_801D9180:
    .incbin "orig/psx-jp/MAGIC/RENBAKU.BIN", 0x29180, 0x2
.globl D_801D9182
D_801D9182:
    .incbin "orig/psx-jp/MAGIC/RENBAKU.BIN", 0x29182, 0x9B2
.globl chain_explosion_point
chain_explosion_point:
    .incbin "orig/psx-jp/MAGIC/RENBAKU.BIN", 0x29B34, 0x8
.globl chain_explosion_line_point
chain_explosion_line_point:
    .incbin "orig/psx-jp/MAGIC/RENBAKU.BIN", 0x29B3C, 0x2
.globl D_801D9B3E
D_801D9B3E:
    .incbin "orig/psx-jp/MAGIC/RENBAKU.BIN", 0x29B3E, 0x2
.globl D_801D9B40
D_801D9B40:
    .incbin "orig/psx-jp/MAGIC/RENBAKU.BIN", 0x29B40, 0x4
.globl chain_explosion_way
chain_explosion_way:
    .incbin "orig/psx-jp/MAGIC/RENBAKU.BIN", 0x29B44, 0x4
.globl D_801D9B48
D_801D9B48:
    .incbin "orig/psx-jp/MAGIC/RENBAKU.BIN", 0x29B48, 0x4
.globl D_801D9B4C
D_801D9B4C:
    .incbin "orig/psx-jp/MAGIC/RENBAKU.BIN", 0x29B4C, 0x8
.globl chain_explosion_side
chain_explosion_side:
    .incbin "orig/psx-jp/MAGIC/RENBAKU.BIN", 0x29B54, 0x4
.globl D_801D9B58
D_801D9B58:
    .incbin "orig/psx-jp/MAGIC/RENBAKU.BIN", 0x29B58, 0x4
.globl D_801D9B5C
D_801D9B5C:
    .incbin "orig/psx-jp/MAGIC/RENBAKU.BIN", 0x29B5C, 0x8
.globl chain_explosion_step
chain_explosion_step:
    .incbin "orig/psx-jp/MAGIC/RENBAKU.BIN", 0x29B64, 0x4
.globl D_801D9B68
D_801D9B68:
    .incbin "orig/psx-jp/MAGIC/RENBAKU.BIN", 0x29B68, 0x4
.globl D_801D9B6C
D_801D9B6C:
    .incbin "orig/psx-jp/MAGIC/RENBAKU.BIN", 0x29B6C, 0x8
