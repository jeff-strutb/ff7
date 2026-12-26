# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_freeze 801B1840 freeze_textures
.section .data.freeze_textures, "aw", @progbits
.globl freeze_textures
freeze_textures:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x1840, 0x238D4
.globl D_801D5114
D_801D5114:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25114, 0xD14
.globl freeze_snowflake_request
freeze_snowflake_request:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25E28, 0x4
.globl D_801D5E2C
D_801D5E2C:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25E2C, 0x1
.globl D_801D5E2D
D_801D5E2D:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25E2D, 0x1
.globl D_801D5E2E
D_801D5E2E:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25E2E, 0x6
.globl freeze_ice_block_request
freeze_ice_block_request:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25E34, 0x4
.globl D_801D5E38
D_801D5E38:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25E38, 0x6
.globl D_801D5E3E
D_801D5E3E:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25E3E, 0x1A
.globl D_801D5E58
D_801D5E58:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25E58, 0x4
.globl D_801D5E5C
D_801D5E5C:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25E5C, 0x4
.globl D_801D5E60
D_801D5E60:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25E60, 0x4
.globl freeze_flash_request
freeze_flash_request:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25E64, 0xA
.globl D_801D5E6E
D_801D5E6E:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25E6E, 0xE
.globl D_801D5E7C
D_801D5E7C:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25E7C, 0x8
.globl D_801D5E84
D_801D5E84:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25E84, 0x4
.globl D_801D5E88
D_801D5E88:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25E88, 0x4
.globl D_801D5E8C
D_801D5E8C:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25E8C, 0x4
.globl D_801D5E90
D_801D5E90:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25E90, 0x4
.globl freeze_breeze_request
freeze_breeze_request:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25E94, 0xA
.globl D_801D5E9E
D_801D5E9E:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25E9E, 0x6
.globl freeze_breeze_matrix
freeze_breeze_matrix:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25EA4, 0x8
.globl D_801D5EAC
D_801D5EAC:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25EAC, 0x8
.globl D_801D5EB4
D_801D5EB4:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25EB4, 0x4
.globl D_801D5EB8
D_801D5EB8:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25EB8, 0x4
.globl D_801D5EBC
D_801D5EBC:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25EBC, 0x4
.globl D_801D5EC0
D_801D5EC0:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25EC0, 0x4
.globl freeze_ice_base_request
freeze_ice_base_request:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25EC4, 0x4
.globl D_801D5EC8
D_801D5EC8:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25EC8, 0x6
.globl D_801D5ECE
D_801D5ECE:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25ECE, 0x6
.globl freeze_ice_base_matrix
freeze_ice_base_matrix:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25ED4, 0x8
.globl D_801D5EDC
D_801D5EDC:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25EDC, 0x8
.globl D_801D5EE4
D_801D5EE4:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25EE4, 0x4
.globl D_801D5EE8
D_801D5EE8:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25EE8, 0x4
.globl D_801D5EEC
D_801D5EEC:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25EEC, 0x4
.globl D_801D5EF0
D_801D5EF0:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25EF0, 0x4
.globl freeze_ring_request
freeze_ring_request:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25EF4, 0xA
.globl D_801D5EFE
D_801D5EFE:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25EFE, 0x6
.globl freeze_ring_matrix
freeze_ring_matrix:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25F04, 0x10
.globl D_801D5F14
D_801D5F14:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25F14, 0x4
.globl D_801D5F18
D_801D5F18:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25F18, 0x4
.globl D_801D5F1C
D_801D5F1C:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25F1C, 0x4
.globl D_801D5F20
D_801D5F20:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25F20, 0xC
.globl D_801D5F2C
D_801D5F2C:
    .incbin "orig/psx-jp/MAGIC/FREEZE.BIN", 0x25F2C, 0x4
