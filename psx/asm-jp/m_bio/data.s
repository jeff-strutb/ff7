# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_bio 801B06C8 bio_textures
.section .data.bio_textures, "aw", @progbits
.globl bio_textures
bio_textures:
    .incbin "orig/psx-jp/MAGIC/BIO.BIN", 0x6C8, 0x71AC
.globl D_801B7874
D_801B7874:
    .incbin "orig/psx-jp/MAGIC/BIO.BIN", 0x7874, 0x1
.globl D_801B7875
D_801B7875:
    .incbin "orig/psx-jp/MAGIC/BIO.BIN", 0x7875, 0x1
.globl D_801B7876
D_801B7876:
    .incbin "orig/psx-jp/MAGIC/BIO.BIN", 0x7876, 0x1
.globl D_801B7877
D_801B7877:
    .incbin "orig/psx-jp/MAGIC/BIO.BIN", 0x7877, 0x1
.globl D_801B7878
D_801B7878:
    .incbin "orig/psx-jp/MAGIC/BIO.BIN", 0x7878, 0xC
.globl D_801B7884
D_801B7884:
    .incbin "orig/psx-jp/MAGIC/BIO.BIN", 0x7884, 0x4
