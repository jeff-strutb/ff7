# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_kama 801B0000 kama_sickle_request
.section .data.kama_sickle_request, "aw", @progbits
.globl kama_sickle_request
kama_sickle_request:
    .incbin "orig/psx-jp/MAGIC/KAMA.BIN", 0x0, 0x10

# @data m_kama 801B0A40 kama_textures
.section .data.kama_textures, "aw", @progbits
.globl kama_textures
kama_textures:
    .incbin "orig/psx-jp/MAGIC/KAMA.BIN", 0xA40, 0x18488
.globl kama_puff_animation
kama_puff_animation:
    .incbin "orig/psx-jp/MAGIC/KAMA.BIN", 0x18EC8, 0x3C4
.globl D_801C928C
D_801C928C:
    .incbin "orig/psx-jp/MAGIC/KAMA.BIN", 0x1928C, 0x4
.globl kama_spark_animations
kama_spark_animations:
    .incbin "orig/psx-jp/MAGIC/KAMA.BIN", 0x19290, 0x1C
.globl D_801C92AC
D_801C92AC:
    .incbin "orig/psx-jp/MAGIC/KAMA.BIN", 0x192AC, 0x4
.globl kama_sickle_scale
kama_sickle_scale:
    .incbin "orig/psx-jp/MAGIC/KAMA.BIN", 0x192B0, 0x10
.globl kama_packet_buffers
kama_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/KAMA.BIN", 0x192C0, 0x18000
.globl kama_packet_pointer
kama_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/KAMA.BIN", 0x312C0, 0x4
