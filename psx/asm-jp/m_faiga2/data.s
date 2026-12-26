# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_faiga2 801B1808 fire3_all_textures
.section .data.fire3_all_textures, "aw", @progbits
.globl fire3_all_textures
fire3_all_textures:
    .incbin "orig/psx-jp/MAGIC/FAIGA2.BIN", 0x1808, 0x10120
.globl fire3_all_blast_model
fire3_all_blast_model:
    .incbin "orig/psx-jp/MAGIC/FAIGA2.BIN", 0x11928, 0x13DC
.globl fire3_all_light_model
fire3_all_light_model:
    .incbin "orig/psx-jp/MAGIC/FAIGA2.BIN", 0x12D04, 0x5DC
.globl fire3_all_ground_light_model
fire3_all_ground_light_model:
    .incbin "orig/psx-jp/MAGIC/FAIGA2.BIN", 0x132E0, 0x7DC
.globl fire3_all_first_packet_buffer
fire3_all_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/FAIGA2.BIN", 0x13ABC, 0xC000
.globl fire3_all_second_packet_buffer
fire3_all_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/FAIGA2.BIN", 0x1FABC, 0xC000
.globl fire3_all_packet_pointer
fire3_all_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/FAIGA2.BIN", 0x2BABC, 0x4
.globl fire3_all_packet_task
fire3_all_packet_task:
    .incbin "orig/psx-jp/MAGIC/FAIGA2.BIN", 0x2BAC0, 0x4
.globl fire3_all_targets
fire3_all_targets:
    .incbin "orig/psx-jp/MAGIC/FAIGA2.BIN", 0x2BAC4, 0x4
