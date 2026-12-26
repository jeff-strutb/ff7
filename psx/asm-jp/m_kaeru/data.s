# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_kaeru 801B0DDC frog_song_textures
.section .data.frog_song_textures, "aw", @progbits
.globl frog_song_textures
frog_song_textures:
    .incbin "orig/psx-jp/MAGIC/KAERU.BIN", 0xDDC, 0xC48C
.globl frog_song_picture_request
frog_song_picture_request:
    .incbin "orig/psx-jp/MAGIC/KAERU.BIN", 0xD268, 0x8
.globl D_801BD270
D_801BD270:
    .incbin "orig/psx-jp/MAGIC/KAERU.BIN", 0xD270, 0x4
.globl frog_song_note_request
frog_song_note_request:
    .incbin "orig/psx-jp/MAGIC/KAERU.BIN", 0xD274, 0x4
.globl D_801BD278
D_801BD278:
    .incbin "orig/psx-jp/MAGIC/KAERU.BIN", 0xD278, 0x1
.globl D_801BD279
D_801BD279:
    .incbin "orig/psx-jp/MAGIC/KAERU.BIN", 0xD279, 0x1
.globl D_801BD27A
D_801BD27A:
    .incbin "orig/psx-jp/MAGIC/KAERU.BIN", 0xD27A, 0x6
.globl frog_song_facing
frog_song_facing:
    .incbin "orig/psx-jp/MAGIC/KAERU.BIN", 0xD280, 0x10
.globl frog_song_first_packet_buffer
frog_song_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/KAERU.BIN", 0xD290, 0xC000
.globl frog_song_second_packet_buffer
frog_song_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/KAERU.BIN", 0x19290, 0xC000
.globl frog_song_packet_pointer
frog_song_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/KAERU.BIN", 0x25290, 0x4
.globl frog_song_buffer_task
frog_song_buffer_task:
    .incbin "orig/psx-jp/MAGIC/KAERU.BIN", 0x25294, 0x4
.globl frog_song_target
frog_song_target:
    .incbin "orig/psx-jp/MAGIC/KAERU.BIN", 0x25298, 0x4
.globl frog_song_next_picture
frog_song_next_picture:
    .incbin "orig/psx-jp/MAGIC/KAERU.BIN", 0x2529C, 0x4
.globl frog_song_pictures
frog_song_pictures:
    .incbin "orig/psx-jp/MAGIC/KAERU.BIN", 0x252A0, 0x2
.globl D_801D52A2
D_801D52A2:
    .incbin "orig/psx-jp/MAGIC/KAERU.BIN", 0x252A2, 0x2
.globl D_801D52A4
D_801D52A4:
    .incbin "orig/psx-jp/MAGIC/KAERU.BIN", 0x252A4, 0x2
.globl D_801D52A6
D_801D52A6:
    .incbin "orig/psx-jp/MAGIC/KAERU.BIN", 0x252A6, 0x6EA
.globl frog_song_circle_matrix
frog_song_circle_matrix:
    .incbin "orig/psx-jp/MAGIC/KAERU.BIN", 0x25990, 0x20
