# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_chi 801B06D8 bloodfest_textures
.section .data.bloodfest_textures, "aw", @progbits
.globl bloodfest_textures
bloodfest_textures:
    .incbin "orig/psx-jp/MAGIC/CHI.BIN", 0x6D8, 0x4044
.globl bloodfest_burst_pictures
bloodfest_burst_pictures:
    .incbin "orig/psx-jp/MAGIC/CHI.BIN", 0x471C, 0xC4
.globl bloodfest_battle_data
bloodfest_battle_data:
    .incbin "orig/psx-jp/MAGIC/CHI.BIN", 0x47E0, 0x3854
.globl D_801B8034
D_801B8034:
    .incbin "orig/psx-jp/MAGIC/CHI.BIN", 0x8034, 0x4
.globl bloodfest_blow_frames
bloodfest_blow_frames:
    .incbin "orig/psx-jp/MAGIC/CHI.BIN", 0x8038, 0x18
.globl bloodfest_hit_frames
bloodfest_hit_frames:
    .incbin "orig/psx-jp/MAGIC/CHI.BIN", 0x8050, 0x14
.globl bloodfest_blow
bloodfest_blow:
    .incbin "orig/psx-jp/MAGIC/CHI.BIN", 0x8064, 0x2
.globl bloodfest_hit_countdown
bloodfest_hit_countdown:
    .incbin "orig/psx-jp/MAGIC/CHI.BIN", 0x8066, 0x2
.globl bloodfest_work_place
bloodfest_work_place:
    .incbin "orig/psx-jp/MAGIC/CHI.BIN", 0x8068, 0x2
.globl D_801B806A
D_801B806A:
    .incbin "orig/psx-jp/MAGIC/CHI.BIN", 0x806A, 0x6
.globl bloodfest_strike_place
bloodfest_strike_place:
    .incbin "orig/psx-jp/MAGIC/CHI.BIN", 0x8070, 0x2
.globl D_801B8072
D_801B8072:
    .incbin "orig/psx-jp/MAGIC/CHI.BIN", 0x8072, 0x2
.globl D_801B8074
D_801B8074:
    .incbin "orig/psx-jp/MAGIC/CHI.BIN", 0x8074, 0x4
.globl bloodfest_target
bloodfest_target:
    .incbin "orig/psx-jp/MAGIC/CHI.BIN", 0x8078, 0x4
.globl bloodfest_attacker
bloodfest_attacker:
    .incbin "orig/psx-jp/MAGIC/CHI.BIN", 0x807C, 0x4
.globl bloodfest_packet_buffers
bloodfest_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/CHI.BIN", 0x8080, 0x10000
.globl bloodfest_next_packet
bloodfest_next_packet:
    .incbin "orig/psx-jp/MAGIC/CHI.BIN", 0x18080, 0x4
.globl bloodfest_targets
bloodfest_targets:
    .incbin "orig/psx-jp/MAGIC/CHI.BIN", 0x18084, 0x4
.globl bloodfest_centre
bloodfest_centre:
    .incbin "orig/psx-jp/MAGIC/CHI.BIN", 0x18088, 0x8
