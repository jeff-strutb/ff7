# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_seald 801B0F64 shield_textures
.section .data.shield_textures, "aw", @progbits
.globl shield_textures
shield_textures:
    .incbin "orig/psx-jp/MAGIC/SEALD.BIN", 0xF64, 0x10120
.globl shield_shell_model
shield_shell_model:
    .incbin "orig/psx-jp/MAGIC/SEALD.BIN", 0x11084, 0x1224
.globl shield_burst_model
shield_burst_model:
    .incbin "orig/psx-jp/MAGIC/SEALD.BIN", 0x122A8, 0x1104
.globl shield_first_packet_buffer
shield_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/SEALD.BIN", 0x133AC, 0xC000
.globl shield_second_packet_buffer
shield_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/SEALD.BIN", 0x1F3AC, 0xC000
.globl shield_packet_pointer
shield_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/SEALD.BIN", 0x2B3AC, 0x4
.globl shield_packet_task
shield_packet_task:
    .incbin "orig/psx-jp/MAGIC/SEALD.BIN", 0x2B3B0, 0x4
.globl shield_target
shield_target:
    .incbin "orig/psx-jp/MAGIC/SEALD.BIN", 0x2B3B4, 0xC
.globl shield_pieces
shield_pieces:
    .incbin "orig/psx-jp/MAGIC/SEALD.BIN", 0x2B3C0, 0x2
.globl D_801DB3C2
D_801DB3C2:
    .incbin "orig/psx-jp/MAGIC/SEALD.BIN", 0x2B3C2, 0x2
.globl D_801DB3C4
D_801DB3C4:
    .incbin "orig/psx-jp/MAGIC/SEALD.BIN", 0x2B3C4, 0x4
.globl D_801DB3C8
D_801DB3C8:
    .incbin "orig/psx-jp/MAGIC/SEALD.BIN", 0x2B3C8, 0x2
.globl D_801DB3CA
D_801DB3CA:
    .incbin "orig/psx-jp/MAGIC/SEALD.BIN", 0x2B3CA, 0x2
.globl D_801DB3CC
D_801DB3CC:
    .incbin "orig/psx-jp/MAGIC/SEALD.BIN", 0x2B3CC, 0x17EC
