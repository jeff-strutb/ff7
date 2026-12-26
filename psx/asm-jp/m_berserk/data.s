# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_berserk 801B0000 D_801B0000
.section .data.D_801B0000, "aw", @progbits
.globl D_801B0000
D_801B0000:
    .incbin "orig/psx-jp/MAGIC/BERSERK.BIN", 0x0, 0xC
.globl D_801B000C
D_801B000C:
    .incbin "orig/psx-jp/MAGIC/BERSERK.BIN", 0xC, 0xC

# @data m_berserk 801B0858 berserk_textures
.section .data.berserk_textures, "aw", @progbits
.globl berserk_textures
berserk_textures:
    .incbin "orig/psx-jp/MAGIC/BERSERK.BIN", 0x858, 0x20AC4
.globl berserk_aura_request
berserk_aura_request:
    .incbin "orig/psx-jp/MAGIC/BERSERK.BIN", 0x2131C, 0x8
.globl D_801D1324
D_801D1324:
    .incbin "orig/psx-jp/MAGIC/BERSERK.BIN", 0x21324, 0x2
.globl D_801D1326
D_801D1326:
    .incbin "orig/psx-jp/MAGIC/BERSERK.BIN", 0x21326, 0x2
.globl D_801D1328
D_801D1328:
    .incbin "orig/psx-jp/MAGIC/BERSERK.BIN", 0x21328, 0x4
.globl berserk_aura_turn
berserk_aura_turn:
    .incbin "orig/psx-jp/MAGIC/BERSERK.BIN", 0x2132C, 0x2
.globl D_801D132E
D_801D132E:
    .incbin "orig/psx-jp/MAGIC/BERSERK.BIN", 0x2132E, 0x6
