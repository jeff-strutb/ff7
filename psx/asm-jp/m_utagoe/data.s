# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_utagoe 801B0794 song_textures
.section .data.song_textures, "aw", @progbits
.globl song_textures
song_textures:
    .incbin "orig/psx-jp/MAGIC/UTAGOE.BIN", 0x794, 0x40A0
.globl D_801B4834
D_801B4834:
    .incbin "orig/psx-jp/MAGIC/UTAGOE.BIN", 0x4834, 0x1
.globl D_801B4835
D_801B4835:
    .incbin "orig/psx-jp/MAGIC/UTAGOE.BIN", 0x4835, 0x1
.globl D_801B4836
D_801B4836:
    .incbin "orig/psx-jp/MAGIC/UTAGOE.BIN", 0x4836, 0x6
.globl song_first_packet_buffer
song_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/UTAGOE.BIN", 0x483C, 0xC000
.globl song_second_packet_buffer
song_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/UTAGOE.BIN", 0x1083C, 0xC000
.globl song_packet_pointer
song_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/UTAGOE.BIN", 0x1C83C, 0x4
.globl song_packet_buffer_task
song_packet_buffer_task:
    .incbin "orig/psx-jp/MAGIC/UTAGOE.BIN", 0x1C840, 0x4
.globl song_targets
song_targets:
    .incbin "orig/psx-jp/MAGIC/UTAGOE.BIN", 0x1C844, 0x4
.globl song_singer
song_singer:
    .incbin "orig/psx-jp/MAGIC/UTAGOE.BIN", 0x1C848, 0x4
.globl song_singer_middle
song_singer_middle:
    .incbin "orig/psx-jp/MAGIC/UTAGOE.BIN", 0x1C84C, 0x8
