# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_kama2 801B0000 kama2_sickle_request
.section .data.kama2_sickle_request, "aw", @progbits
.globl kama2_sickle_request
kama2_sickle_request:
    .incbin "orig/psx-jp/MAGIC/KAMA2.BIN", 0x0, 0x10

# @data m_kama2 801B0A50 kama2_textures
.section .data.kama2_textures, "aw", @progbits
.globl kama2_textures
kama2_textures:
    .incbin "orig/psx-jp/MAGIC/KAMA2.BIN", 0xA50, 0x204E8
.globl kama2_puff_animation
kama2_puff_animation:
    .incbin "orig/psx-jp/MAGIC/KAMA2.BIN", 0x20F38, 0x3C4
.globl D_801D12FC
D_801D12FC:
    .incbin "orig/psx-jp/MAGIC/KAMA2.BIN", 0x212FC, 0x4
.globl kama2_spark_animations
kama2_spark_animations:
    .incbin "orig/psx-jp/MAGIC/KAMA2.BIN", 0x21300, 0x1C
.globl D_801D131C
D_801D131C:
    .incbin "orig/psx-jp/MAGIC/KAMA2.BIN", 0x2131C, 0x4
.globl kama2_sickle_scale
kama2_sickle_scale:
    .incbin "orig/psx-jp/MAGIC/KAMA2.BIN", 0x21320, 0x10
.globl kama2_packet_buffers
kama2_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/KAMA2.BIN", 0x21330, 0x18000
.globl kama2_packet_pointer
kama2_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/KAMA2.BIN", 0x39330, 0x4
