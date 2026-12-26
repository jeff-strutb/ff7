# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_kusai 801B0584 bad_breath_textures
.section .data.bad_breath_textures, "aw", @progbits
.globl bad_breath_textures
bad_breath_textures:
    .incbin "orig/psx-jp/MAGIC/KUSAI.BIN", 0x584, 0x63FC
.globl bad_breath_cloud_request
bad_breath_cloud_request:
    .incbin "orig/psx-jp/MAGIC/KUSAI.BIN", 0x6980, 0x8
.globl D_801B6988
D_801B6988:
    .incbin "orig/psx-jp/MAGIC/KUSAI.BIN", 0x6988, 0x4
.globl bad_breath_first_packet_buffer
bad_breath_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/KUSAI.BIN", 0x698C, 0xC000
.globl bad_breath_second_packet_buffer
bad_breath_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/KUSAI.BIN", 0x1298C, 0xC000
.globl bad_breath_packet_pointer
bad_breath_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/KUSAI.BIN", 0x1E98C, 0x4
.globl bad_breath_packet_task
bad_breath_packet_task:
    .incbin "orig/psx-jp/MAGIC/KUSAI.BIN", 0x1E990, 0x4
.globl bad_breath_targets
bad_breath_targets:
    .incbin "orig/psx-jp/MAGIC/KUSAI.BIN", 0x1E994, 0x4
.globl bad_breath_next_cloud
bad_breath_next_cloud:
    .incbin "orig/psx-jp/MAGIC/KUSAI.BIN", 0x1E998, 0x4
.globl bad_breath_clouds
bad_breath_clouds:
    .incbin "orig/psx-jp/MAGIC/KUSAI.BIN", 0x1E99C, 0x2
.globl D_801CE99E
D_801CE99E:
    .incbin "orig/psx-jp/MAGIC/KUSAI.BIN", 0x1E99E, 0x2
.globl D_801CE9A0
D_801CE9A0:
    .incbin "orig/psx-jp/MAGIC/KUSAI.BIN", 0x1E9A0, 0x4
.globl D_801CE9A4
D_801CE9A4:
    .incbin "orig/psx-jp/MAGIC/KUSAI.BIN", 0x1E9A4, 0xDD8
