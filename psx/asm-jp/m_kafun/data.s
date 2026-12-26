# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_kafun 801B0000 D_801B0000
.section .data.D_801B0000, "aw", @progbits
.globl D_801B0000
D_801B0000:
    .incbin "orig/psx-jp/MAGIC/KAFUN.BIN", 0x0, 0x20

# @data m_kafun 801B101C D_801B101C
.section .data.D_801B101C, "aw", @progbits
.globl D_801B101C
D_801B101C:
    .incbin "orig/psx-jp/MAGIC/KAFUN.BIN", 0x101C, 0x444
.globl kahun_textures
kahun_textures:
    .incbin "orig/psx-jp/MAGIC/KAFUN.BIN", 0x1460, 0x200A4
.globl kahun_puff_frames
kahun_puff_frames:
    .incbin "orig/psx-jp/MAGIC/KAFUN.BIN", 0x21504, 0x1A4
.globl kahun_attacker_part
kahun_attacker_part:
    .incbin "orig/psx-jp/MAGIC/KAFUN.BIN", 0x216A8, 0xC
.globl D_801D16B4
D_801D16B4:
    .incbin "orig/psx-jp/MAGIC/KAFUN.BIN", 0x216B4, 0x8
.globl D_801D16BC
D_801D16BC:
    .incbin "orig/psx-jp/MAGIC/KAFUN.BIN", 0x216BC, 0x1
.globl D_801D16BD
D_801D16BD:
    .incbin "orig/psx-jp/MAGIC/KAFUN.BIN", 0x216BD, 0x1
.globl D_801D16BE
D_801D16BE:
    .incbin "orig/psx-jp/MAGIC/KAFUN.BIN", 0x216BE, 0x6
.globl kahun_cone_light
kahun_cone_light:
    .incbin "orig/psx-jp/MAGIC/KAFUN.BIN", 0x216C4, 0x8
.globl D_801D16CC
D_801D16CC:
    .incbin "orig/psx-jp/MAGIC/KAFUN.BIN", 0x216CC, 0x4
.globl D_801D16D0
D_801D16D0:
    .incbin "orig/psx-jp/MAGIC/KAFUN.BIN", 0x216D0, 0x12
.globl D_801D16E2
D_801D16E2:
    .incbin "orig/psx-jp/MAGIC/KAFUN.BIN", 0x216E2, 0x6
.globl kahun_grains
kahun_grains:
    .incbin "orig/psx-jp/MAGIC/KAFUN.BIN", 0x216E8, 0x2
.globl D_801D16EA
D_801D16EA:
    .incbin "orig/psx-jp/MAGIC/KAFUN.BIN", 0x216EA, 0x2
.globl D_801D16EC
D_801D16EC:
    .incbin "orig/psx-jp/MAGIC/KAFUN.BIN", 0x216EC, 0x2
.globl D_801D16EE
D_801D16EE:
    .incbin "orig/psx-jp/MAGIC/KAFUN.BIN", 0x216EE, 0x63A
.globl kahun_packet_buffers
kahun_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/KAFUN.BIN", 0x21D28, 0x18000
.globl kahun_packet_pointer
kahun_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/KAFUN.BIN", 0x39D28, 0x4
