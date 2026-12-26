# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_daisenp 801B0ED8 whirlwind_textures
.section .data.whirlwind_textures, "aw", @progbits
.globl whirlwind_textures
whirlwind_textures:
    .incbin "orig/psx-jp/MAGIC/DAISENP.BIN", 0xED8, 0x6404
.globl D_801B72DC
D_801B72DC:
    .incbin "orig/psx-jp/MAGIC/DAISENP.BIN", 0x72DC, 0x4
.globl whirlwind_grain_request
whirlwind_grain_request:
    .incbin "orig/psx-jp/MAGIC/DAISENP.BIN", 0x72E0, 0x8
.globl D_801B72E8
D_801B72E8:
    .incbin "orig/psx-jp/MAGIC/DAISENP.BIN", 0x72E8, 0x4
.globl whirlwind_first_packet_buffer
whirlwind_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/DAISENP.BIN", 0x72EC, 0xC000
.globl whirlwind_second_packet_buffer
whirlwind_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/DAISENP.BIN", 0x132EC, 0xC000
.globl whirlwind_packet_pointer
whirlwind_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/DAISENP.BIN", 0x1F2EC, 0x4
.globl whirlwind_packet_task
whirlwind_packet_task:
    .incbin "orig/psx-jp/MAGIC/DAISENP.BIN", 0x1F2F0, 0x4
.globl whirlwind_crosses_field
whirlwind_crosses_field:
    .incbin "orig/psx-jp/MAGIC/DAISENP.BIN", 0x1F2F4, 0x4
.globl whirlwind_targets
whirlwind_targets:
    .incbin "orig/psx-jp/MAGIC/DAISENP.BIN", 0x1F2F8, 0x4
.globl whirlwind_next_grain
whirlwind_next_grain:
    .incbin "orig/psx-jp/MAGIC/DAISENP.BIN", 0x1F2FC, 0x4
.globl whirlwind_grains
whirlwind_grains:
    .incbin "orig/psx-jp/MAGIC/DAISENP.BIN", 0x1F300, 0x2
.globl D_801CF302
D_801CF302:
    .incbin "orig/psx-jp/MAGIC/DAISENP.BIN", 0x1F302, 0x2
.globl D_801CF304
D_801CF304:
    .incbin "orig/psx-jp/MAGIC/DAISENP.BIN", 0x1F304, 0x2
.globl D_801CF306
D_801CF306:
    .incbin "orig/psx-jp/MAGIC/DAISENP.BIN", 0x1F306, 0x9B2
.globl whirlwind_place
whirlwind_place:
    .incbin "orig/psx-jp/MAGIC/DAISENP.BIN", 0x1FCB8, 0x8
.globl whirlwind_path_place
whirlwind_path_place:
    .incbin "orig/psx-jp/MAGIC/DAISENP.BIN", 0x1FCC0, 0x2
.globl D_801CFCC2
D_801CFCC2:
    .incbin "orig/psx-jp/MAGIC/DAISENP.BIN", 0x1FCC2, 0x2
.globl D_801CFCC4
D_801CFCC4:
    .incbin "orig/psx-jp/MAGIC/DAISENP.BIN", 0x1FCC4, 0x4
.globl whirlwind_way
whirlwind_way:
    .incbin "orig/psx-jp/MAGIC/DAISENP.BIN", 0x1FCC8, 0x4
.globl D_801CFCCC
D_801CFCCC:
    .incbin "orig/psx-jp/MAGIC/DAISENP.BIN", 0x1FCCC, 0x4
.globl D_801CFCD0
D_801CFCD0:
    .incbin "orig/psx-jp/MAGIC/DAISENP.BIN", 0x1FCD0, 0x8
.globl whirlwind_side
whirlwind_side:
    .incbin "orig/psx-jp/MAGIC/DAISENP.BIN", 0x1FCD8, 0x4
.globl D_801CFCDC
D_801CFCDC:
    .incbin "orig/psx-jp/MAGIC/DAISENP.BIN", 0x1FCDC, 0x4
.globl D_801CFCE0
D_801CFCE0:
    .incbin "orig/psx-jp/MAGIC/DAISENP.BIN", 0x1FCE0, 0x8
.globl whirlwind_step
whirlwind_step:
    .incbin "orig/psx-jp/MAGIC/DAISENP.BIN", 0x1FCE8, 0x4
.globl D_801CFCEC
D_801CFCEC:
    .incbin "orig/psx-jp/MAGIC/DAISENP.BIN", 0x1FCEC, 0x4
.globl D_801CFCF0
D_801CFCF0:
    .incbin "orig/psx-jp/MAGIC/DAISENP.BIN", 0x1FCF0, 0x8
