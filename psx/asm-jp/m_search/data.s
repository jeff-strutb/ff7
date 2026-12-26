# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_search 801B0000 D_801B0000
.section .data.D_801B0000, "aw", @progbits
.globl D_801B0000
D_801B0000:
    .incbin "orig/psx-jp/MAGIC/SEARCH.BIN", 0x0, 0x20

# @data m_search 801B0954 search_beam_textures
.section .data.search_beam_textures, "aw", @progbits
.globl search_beam_textures
search_beam_textures:
    .incbin "orig/psx-jp/MAGIC/SEARCH.BIN", 0x954, 0x4040
.globl search_wide_beam_model
search_wide_beam_model:
    .incbin "orig/psx-jp/MAGIC/SEARCH.BIN", 0x4994, 0x3E4
.globl search_thin_beam_model
search_thin_beam_model:
    .incbin "orig/psx-jp/MAGIC/SEARCH.BIN", 0x4D78, 0x508
.globl search_beam_spark_frames
search_beam_spark_frames:
    .incbin "orig/psx-jp/MAGIC/SEARCH.BIN", 0x5280, 0x194
.globl D_801B5414
D_801B5414:
    .incbin "orig/psx-jp/MAGIC/SEARCH.BIN", 0x5414, 0x4
.globl search_beam_brightness
search_beam_brightness:
    .incbin "orig/psx-jp/MAGIC/SEARCH.BIN", 0x5418, 0x4
.globl search_beam_request
search_beam_request:
    .incbin "orig/psx-jp/MAGIC/SEARCH.BIN", 0x541C, 0x18
.globl search_beam_way
search_beam_way:
    .incbin "orig/psx-jp/MAGIC/SEARCH.BIN", 0x5434, 0x2
.globl D_801B5436
D_801B5436:
    .incbin "orig/psx-jp/MAGIC/SEARCH.BIN", 0x5436, 0x2
.globl D_801B5438
D_801B5438:
    .incbin "orig/psx-jp/MAGIC/SEARCH.BIN", 0x5438, 0x4
.globl search_beam_space
search_beam_space:
    .incbin "orig/psx-jp/MAGIC/SEARCH.BIN", 0x543C, 0x20
.globl search_beam_packet_buffers
search_beam_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/SEARCH.BIN", 0x545C, 0x18000
.globl search_packet_pointer
search_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/SEARCH.BIN", 0x1D45C, 0x4
