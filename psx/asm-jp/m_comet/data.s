# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_comet 801B13E8 comet_textures
.section .data.comet_textures, "aw", @progbits
.globl comet_textures
comet_textures:
    .incbin "orig/psx-jp/MAGIC/COMET.BIN", 0x13E8, 0x20EA0
.globl comet_blast_model_1
comet_blast_model_1:
    .incbin "orig/psx-jp/MAGIC/COMET.BIN", 0x22288, 0xA6C
.globl comet_blast_model_2
comet_blast_model_2:
    .incbin "orig/psx-jp/MAGIC/COMET.BIN", 0x22CF4, 0x2B4
.globl comet_stone_model_1
comet_stone_model_1:
    .incbin "orig/psx-jp/MAGIC/COMET.BIN", 0x22FA8, 0x1B4
.globl comet_stone_model_2
comet_stone_model_2:
    .incbin "orig/psx-jp/MAGIC/COMET.BIN", 0x2315C, 0x1B8
.globl D_801D3314
D_801D3314:
    .incbin "orig/psx-jp/MAGIC/COMET.BIN", 0x23314, 0xC4
.globl comet_rock_request
comet_rock_request:
    .incbin "orig/psx-jp/MAGIC/COMET.BIN", 0x233D8, 0x10
.globl comet_fire_request
comet_fire_request:
    .incbin "orig/psx-jp/MAGIC/COMET.BIN", 0x233E8, 0x8
.globl D_801D33F0
D_801D33F0:
    .incbin "orig/psx-jp/MAGIC/COMET.BIN", 0x233F0, 0x8
.globl comet_rock_turn
comet_rock_turn:
    .incbin "orig/psx-jp/MAGIC/COMET.BIN", 0x233F8, 0x2
.globl D_801D33FA
D_801D33FA:
    .incbin "orig/psx-jp/MAGIC/COMET.BIN", 0x233FA, 0x2
.globl D_801D33FC
D_801D33FC:
    .incbin "orig/psx-jp/MAGIC/COMET.BIN", 0x233FC, 0x4
.globl comet_rock_scale
comet_rock_scale:
    .incbin "orig/psx-jp/MAGIC/COMET.BIN", 0x23400, 0x24
.globl D_801D3424
D_801D3424:
    .incbin "orig/psx-jp/MAGIC/COMET.BIN", 0x23424, 0x8
.globl D_801D342C
D_801D342C:
    .incbin "orig/psx-jp/MAGIC/COMET.BIN", 0x2342C, 0x4
.globl comet_rock_shadow_request
comet_rock_shadow_request:
    .incbin "orig/psx-jp/MAGIC/COMET.BIN", 0x23430, 0x10
.globl comet_blast_request
comet_blast_request:
    .word comet_blast_model_1
.globl D_801D3444
D_801D3444:
    .incbin "orig/psx-jp/MAGIC/COMET.BIN", 0x23444, 0x6
.globl D_801D344A
D_801D344A:
    .incbin "orig/psx-jp/MAGIC/COMET.BIN", 0x2344A, 0x6
.globl comet_blast_matrix
comet_blast_matrix:
    .incbin "orig/psx-jp/MAGIC/COMET.BIN", 0x23450, 0x8
.globl D_801D3458
D_801D3458:
    .incbin "orig/psx-jp/MAGIC/COMET.BIN", 0x23458, 0x8
.globl D_801D3460
D_801D3460:
    .incbin "orig/psx-jp/MAGIC/COMET.BIN", 0x23460, 0x4
.globl D_801D3464
D_801D3464:
    .incbin "orig/psx-jp/MAGIC/COMET.BIN", 0x23464, 0x8
.globl D_801D346C
D_801D346C:
    .incbin "orig/psx-jp/MAGIC/COMET.BIN", 0x2346C, 0x4
.globl comet_stone_request
comet_stone_request:
    .word comet_stone_model_1
.globl D_801D3474
D_801D3474:
    .incbin "orig/psx-jp/MAGIC/COMET.BIN", 0x23474, 0x6
.globl D_801D347A
D_801D347A:
    .incbin "orig/psx-jp/MAGIC/COMET.BIN", 0x2347A, 0x1A
.globl D_801D3494
D_801D3494:
    .incbin "orig/psx-jp/MAGIC/COMET.BIN", 0x23494, 0x4
.globl D_801D3498
D_801D3498:
    .incbin "orig/psx-jp/MAGIC/COMET.BIN", 0x23498, 0x4
.globl D_801D349C
D_801D349C:
    .incbin "orig/psx-jp/MAGIC/COMET.BIN", 0x2349C, 0x4
.globl comet_stone_shadow_request
comet_stone_shadow_request:
    .incbin "orig/psx-jp/MAGIC/COMET.BIN", 0x234A0, 0x18
.globl D_801D34B8
D_801D34B8:
    .incbin "orig/psx-jp/MAGIC/COMET.BIN", 0x234B8, 0x4
