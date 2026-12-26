# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_veget 801B09B0 greens_textures
.section .data.greens_textures, "aw", @progbits
.globl greens_textures
greens_textures:
    .incbin "orig/psx-jp/MAGIC/VEGET.BIN", 0x9B0, 0x60A0
.globl gysahl_greens_model
gysahl_greens_model:
    .incbin "orig/psx-jp/MAGIC/VEGET.BIN", 0x6A50, 0x2A84
.globl krakka_greens_model
krakka_greens_model:
    .incbin "orig/psx-jp/MAGIC/VEGET.BIN", 0x94D4, 0x1A64
.globl tantal_greens_model
tantal_greens_model:
    .incbin "orig/psx-jp/MAGIC/VEGET.BIN", 0xAF38, 0x1A64
.globl pahsana_greens_model
pahsana_greens_model:
    .incbin "orig/psx-jp/MAGIC/VEGET.BIN", 0xC99C, 0x28A4
.globl curiel_greens_model
curiel_greens_model:
    .incbin "orig/psx-jp/MAGIC/VEGET.BIN", 0xF240, 0x1464
.globl mimett_greens_model
mimett_greens_model:
    .incbin "orig/psx-jp/MAGIC/VEGET.BIN", 0x106A4, 0x19AC
.globl reagan_greens_model
reagan_greens_model:
    .incbin "orig/psx-jp/MAGIC/VEGET.BIN", 0x12050, 0x165C
.globl sylkis_greens_model
sylkis_greens_model:
    .incbin "orig/psx-jp/MAGIC/VEGET.BIN", 0x136AC, 0xF24
.globl greens_request
greens_request:
    .word gysahl_greens_model
.globl D_801C45D4
D_801C45D4:
    .incbin "orig/psx-jp/MAGIC/VEGET.BIN", 0x145D4, 0x6
.globl D_801C45DA
D_801C45DA:
    .incbin "orig/psx-jp/MAGIC/VEGET.BIN", 0x145DA, 0x6
.globl greens_shadow_request
greens_shadow_request:
    .incbin "orig/psx-jp/MAGIC/VEGET.BIN", 0x145E0, 0xA
.globl D_801C45EA
D_801C45EA:
    .incbin "orig/psx-jp/MAGIC/VEGET.BIN", 0x145EA, 0x1A
.globl D_801C4604
D_801C4604:
    .incbin "orig/psx-jp/MAGIC/VEGET.BIN", 0x14604, 0x4
.globl D_801C4608
D_801C4608:
    .incbin "orig/psx-jp/MAGIC/VEGET.BIN", 0x14608, 0x4
.globl D_801C460C
D_801C460C:
    .incbin "orig/psx-jp/MAGIC/VEGET.BIN", 0x1460C, 0x4
.globl greens_work
greens_work:
    .incbin "orig/psx-jp/MAGIC/VEGET.BIN", 0x14610, 0x4
.globl greens_way
greens_way:
    .incbin "orig/psx-jp/MAGIC/VEGET.BIN", 0x14614, 0x4
