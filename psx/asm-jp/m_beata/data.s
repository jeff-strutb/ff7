# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_beata 801B121C beta_textures
.section .data.beta_textures, "aw", @progbits
.globl beta_textures
beta_textures:
    .incbin "orig/psx-jp/MAGIC/BEATA.BIN", 0x121C, 0x10120
.globl beta_first_model
beta_first_model:
    .incbin "orig/psx-jp/MAGIC/BEATA.BIN", 0x1133C, 0xDF4
.globl beta_second_model
beta_second_model:
    .incbin "orig/psx-jp/MAGIC/BEATA.BIN", 0x12130, 0xAFC
.globl beta_wind
beta_wind:
    .incbin "orig/psx-jp/MAGIC/BEATA.BIN", 0x12C2C, 0x2
.globl D_801C2C2E
D_801C2C2E:
    .incbin "orig/psx-jp/MAGIC/BEATA.BIN", 0x12C2E, 0x2
.globl D_801C2C30
D_801C2C30:
    .incbin "orig/psx-jp/MAGIC/BEATA.BIN", 0x12C30, 0x4
.globl D_801C2C34
D_801C2C34:
    .incbin "orig/psx-jp/MAGIC/BEATA.BIN", 0x12C34, 0x2
.globl D_801C2C36
D_801C2C36:
    .incbin "orig/psx-jp/MAGIC/BEATA.BIN", 0x12C36, 0x2
.globl D_801C2C38
D_801C2C38:
    .incbin "orig/psx-jp/MAGIC/BEATA.BIN", 0x12C38, 0xF4
.globl beta_stage_level
beta_stage_level:
    .incbin "orig/psx-jp/MAGIC/BEATA.BIN", 0x12D2C, 0x4
.globl beta_first_packet_buffer
beta_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/BEATA.BIN", 0x12D30, 0xC000
.globl beta_second_packet_buffer
beta_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/BEATA.BIN", 0x1ED30, 0xC000
.globl beta_packet_pointer
beta_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/BEATA.BIN", 0x2AD30, 0x4
.globl beta_packet_task
beta_packet_task:
    .incbin "orig/psx-jp/MAGIC/BEATA.BIN", 0x2AD34, 0x4
.globl beta_embers
beta_embers:
    .incbin "orig/psx-jp/MAGIC/BEATA.BIN", 0x2AD38, 0x4
.globl D_801DAD3C
D_801DAD3C:
    .incbin "orig/psx-jp/MAGIC/BEATA.BIN", 0x2AD3C, 0x2
.globl D_801DAD3E
D_801DAD3E:
    .incbin "orig/psx-jp/MAGIC/BEATA.BIN", 0x2AD3E, 0x2
.globl D_801DAD40
D_801DAD40:
    .incbin "orig/psx-jp/MAGIC/BEATA.BIN", 0x2AD40, 0x4
.globl D_801DAD44
D_801DAD44:
    .incbin "orig/psx-jp/MAGIC/BEATA.BIN", 0x2AD44, 0x10
.globl D_801DAD54
D_801DAD54:
    .incbin "orig/psx-jp/MAGIC/BEATA.BIN", 0x2AD54, 0xEE4
.globl beta_targets
beta_targets:
    .incbin "orig/psx-jp/MAGIC/BEATA.BIN", 0x2BC38, 0x4
.globl beta_center
beta_center:
    .incbin "orig/psx-jp/MAGIC/BEATA.BIN", 0x2BC3C, 0x4
.globl D_801DBC40
D_801DBC40:
    .incbin "orig/psx-jp/MAGIC/BEATA.BIN", 0x2BC40, 0x4
