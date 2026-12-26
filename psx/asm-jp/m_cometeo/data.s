# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_cometeo 801B154C comet2_textures
.section .data.comet2_textures, "aw", @progbits
.globl comet2_textures
comet2_textures:
    .incbin "orig/psx-jp/MAGIC/COMETEO.BIN", 0x154C, 0x20EA0
.globl comet2_blast_model_1
comet2_blast_model_1:
    .incbin "orig/psx-jp/MAGIC/COMETEO.BIN", 0x223EC, 0x169C
.globl comet2_blast_model_2
comet2_blast_model_2:
    .incbin "orig/psx-jp/MAGIC/COMETEO.BIN", 0x23A88, 0x2B4
.globl comet2_stone_model_1
comet2_stone_model_1:
    .incbin "orig/psx-jp/MAGIC/COMETEO.BIN", 0x23D3C, 0x1B4
.globl comet2_stone_model_2
comet2_stone_model_2:
    .incbin "orig/psx-jp/MAGIC/COMETEO.BIN", 0x23EF0, 0x1B8
.globl D_801D40A8
D_801D40A8:
    .incbin "orig/psx-jp/MAGIC/COMETEO.BIN", 0x240A8, 0xC4
.globl comet2_rock_request
comet2_rock_request:
    .incbin "orig/psx-jp/MAGIC/COMETEO.BIN", 0x2416C, 0x10
.globl comet2_fire_request
comet2_fire_request:
    .incbin "orig/psx-jp/MAGIC/COMETEO.BIN", 0x2417C, 0x8
.globl D_801D4184
D_801D4184:
    .incbin "orig/psx-jp/MAGIC/COMETEO.BIN", 0x24184, 0x8
.globl comet2_rock_turn
comet2_rock_turn:
    .incbin "orig/psx-jp/MAGIC/COMETEO.BIN", 0x2418C, 0x2
.globl D_801D418E
D_801D418E:
    .incbin "orig/psx-jp/MAGIC/COMETEO.BIN", 0x2418E, 0x2
.globl D_801D4190
D_801D4190:
    .incbin "orig/psx-jp/MAGIC/COMETEO.BIN", 0x24190, 0x4
.globl comet2_rock_scale
comet2_rock_scale:
    .incbin "orig/psx-jp/MAGIC/COMETEO.BIN", 0x24194, 0x24
.globl D_801D41B8
D_801D41B8:
    .incbin "orig/psx-jp/MAGIC/COMETEO.BIN", 0x241B8, 0x8
.globl D_801D41C0
D_801D41C0:
    .incbin "orig/psx-jp/MAGIC/COMETEO.BIN", 0x241C0, 0x4
.globl comet2_rock_shadow_request
comet2_rock_shadow_request:
    .incbin "orig/psx-jp/MAGIC/COMETEO.BIN", 0x241C4, 0x10
.globl comet2_blast_request
comet2_blast_request:
    .word comet2_blast_model_1
.globl D_801D41D8
D_801D41D8:
    .incbin "orig/psx-jp/MAGIC/COMETEO.BIN", 0x241D8, 0x6
.globl D_801D41DE
D_801D41DE:
    .incbin "orig/psx-jp/MAGIC/COMETEO.BIN", 0x241DE, 0x6
.globl comet2_blast_matrix
comet2_blast_matrix:
    .incbin "orig/psx-jp/MAGIC/COMETEO.BIN", 0x241E4, 0x8
.globl D_801D41EC
D_801D41EC:
    .incbin "orig/psx-jp/MAGIC/COMETEO.BIN", 0x241EC, 0x8
.globl D_801D41F4
D_801D41F4:
    .incbin "orig/psx-jp/MAGIC/COMETEO.BIN", 0x241F4, 0x4
.globl D_801D41F8
D_801D41F8:
    .incbin "orig/psx-jp/MAGIC/COMETEO.BIN", 0x241F8, 0x8
.globl D_801D4200
D_801D4200:
    .incbin "orig/psx-jp/MAGIC/COMETEO.BIN", 0x24200, 0x4
.globl comet2_stone_request
comet2_stone_request:
    .word comet2_stone_model_1
.globl D_801D4208
D_801D4208:
    .incbin "orig/psx-jp/MAGIC/COMETEO.BIN", 0x24208, 0x6
.globl D_801D420E
D_801D420E:
    .incbin "orig/psx-jp/MAGIC/COMETEO.BIN", 0x2420E, 0x1A
.globl D_801D4228
D_801D4228:
    .incbin "orig/psx-jp/MAGIC/COMETEO.BIN", 0x24228, 0x4
.globl D_801D422C
D_801D422C:
    .incbin "orig/psx-jp/MAGIC/COMETEO.BIN", 0x2422C, 0x4
.globl D_801D4230
D_801D4230:
    .incbin "orig/psx-jp/MAGIC/COMETEO.BIN", 0x24230, 0x4
.globl comet2_stone_shadow_request
comet2_stone_shadow_request:
    .incbin "orig/psx-jp/MAGIC/COMETEO.BIN", 0x24234, 0x18
.globl D_801D424C
D_801D424C:
    .incbin "orig/psx-jp/MAGIC/COMETEO.BIN", 0x2424C, 0x4
