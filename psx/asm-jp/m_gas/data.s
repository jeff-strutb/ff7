# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_gas 801B0000 D_801B0000
.section .data.D_801B0000, "aw", @progbits
.globl D_801B0000
D_801B0000:
    .incbin "orig/psx-jp/MAGIC/GAS.BIN", 0x0, 0x10

# @data m_gas 801B0FF0 gas_shell_textures
.section .data.gas_shell_textures, "aw", @progbits
.globl gas_shell_textures
gas_shell_textures:
    .incbin "orig/psx-jp/MAGIC/GAS.BIN", 0xFF0, 0x22FA0
.globl gas_shell_cloud_sprite
gas_shell_cloud_sprite:
    .incbin "orig/psx-jp/MAGIC/GAS.BIN", 0x23F90, 0x8
.globl D_801D3F98
D_801D3F98:
    .incbin "orig/psx-jp/MAGIC/GAS.BIN", 0x23F98, 0x4
.globl gas_shell_cloud_animations
gas_shell_cloud_animations:
    .incbin "orig/psx-jp/MAGIC/GAS.BIN", 0x23F9C, 0x10
.globl D_801D3FAC
D_801D3FAC:
    .incbin "orig/psx-jp/MAGIC/GAS.BIN", 0x23FAC, 0x1
.globl D_801D3FAD
D_801D3FAD:
    .incbin "orig/psx-jp/MAGIC/GAS.BIN", 0x23FAD, 0x1
.globl D_801D3FAE
D_801D3FAE:
    .incbin "orig/psx-jp/MAGIC/GAS.BIN", 0x23FAE, 0x1
.globl D_801D3FAF
D_801D3FAF:
    .incbin "orig/psx-jp/MAGIC/GAS.BIN", 0x23FAF, 0x1
.globl D_801D3FB0
D_801D3FB0:
    .incbin "orig/psx-jp/MAGIC/GAS.BIN", 0x23FB0, 0x4
.globl gas_shell_model_turn
gas_shell_model_turn:
    .incbin "orig/psx-jp/MAGIC/GAS.BIN", 0x23FB4, 0x8
.globl gas_shell_model_request
gas_shell_model_request:
    .incbin "orig/psx-jp/MAGIC/GAS.BIN", 0x23FBC, 0x10
.globl gas_shell_glow_sprite
gas_shell_glow_sprite:
    .incbin "orig/psx-jp/MAGIC/GAS.BIN", 0x23FCC, 0xC
.globl gas_shell_models
gas_shell_models:
    .incbin "orig/psx-jp/MAGIC/GAS.BIN", 0x23FD8, 0x20
.globl gas_shell_packet_buffers
gas_shell_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/GAS.BIN", 0x23FF8, 0x18000
.globl gas_shell_packets
gas_shell_packets:
    .incbin "orig/psx-jp/MAGIC/GAS.BIN", 0x3BFF8, 0x4
