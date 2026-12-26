# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_faiga 801B0FC0 fire3_textures
.section .data.fire3_textures, "aw", @progbits
.globl fire3_textures
fire3_textures:
    .incbin "orig/psx-jp/MAGIC/FAIGA.BIN", 0xFC0, 0x183A4
.globl fire3_inner_flames_model
fire3_inner_flames_model:
    .incbin "orig/psx-jp/MAGIC/FAIGA.BIN", 0x19364, 0xA24
.globl fire3_outer_flames_model
fire3_outer_flames_model:
    .incbin "orig/psx-jp/MAGIC/FAIGA.BIN", 0x19D88, 0x1224
.globl fire3_flash_request
fire3_flash_request:
    .incbin "orig/psx-jp/MAGIC/FAIGA.BIN", 0x1AFAC, 0x14
.globl D_801CAFC0
D_801CAFC0:
    .incbin "orig/psx-jp/MAGIC/FAIGA.BIN", 0x1AFC0, 0x4
.globl fire3_first_packet_buffer
fire3_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/FAIGA.BIN", 0x1AFC4, 0xC000
.globl fire3_second_packet_buffer
fire3_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/FAIGA.BIN", 0x26FC4, 0xC000
.globl fire3_packet_pointer
fire3_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/FAIGA.BIN", 0x32FC4, 0x4
.globl fire3_packet_task
fire3_packet_task:
    .incbin "orig/psx-jp/MAGIC/FAIGA.BIN", 0x32FC8, 0x4
.globl fire3_targets
fire3_targets:
    .incbin "orig/psx-jp/MAGIC/FAIGA.BIN", 0x32FCC, 0x4
