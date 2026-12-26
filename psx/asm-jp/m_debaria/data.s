# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_debaria 801B136C debarrier_wall_model
.section .data.debarrier_wall_model, "aw", @progbits
.globl debarrier_wall_model
debarrier_wall_model:
    .incbin "orig/psx-jp/MAGIC/DEBARIA.BIN", 0x136C, 0x65C
.globl debarrier_flash_model
debarrier_flash_model:
    .incbin "orig/psx-jp/MAGIC/DEBARIA.BIN", 0x19C8, 0x124
.globl debarrier_sine_less_quarter
debarrier_sine_less_quarter:
    .incbin "orig/psx-jp/MAGIC/DEBARIA.BIN", 0x1AEC, 0x800
.globl debarrier_sine_table
debarrier_sine_table:
    .incbin "orig/psx-jp/MAGIC/DEBARIA.BIN", 0x22EC, 0x804
.globl debarrier_piece_fades
debarrier_piece_fades:
    .incbin "orig/psx-jp/MAGIC/DEBARIA.BIN", 0x2AF0, 0x28
.globl debarrier_packet_buffer_a
debarrier_packet_buffer_a:
    .incbin "orig/psx-jp/MAGIC/DEBARIA.BIN", 0x2B18, 0xC000
.globl debarrier_packet_buffer_b
debarrier_packet_buffer_b:
    .incbin "orig/psx-jp/MAGIC/DEBARIA.BIN", 0xEB18, 0xC000
.globl debarrier_packet_pointer
debarrier_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/DEBARIA.BIN", 0x1AB18, 0x4
.globl debarrier_buffer_task
debarrier_buffer_task:
    .incbin "orig/psx-jp/MAGIC/DEBARIA.BIN", 0x1AB1C, 0x4
.globl debarrier_next_set
debarrier_next_set:
    .incbin "orig/psx-jp/MAGIC/DEBARIA.BIN", 0x1AB20, 0x4
.globl debarrier_pieces
debarrier_pieces:
    .incbin "orig/psx-jp/MAGIC/DEBARIA.BIN", 0x1AB24, 0x2
.globl D_801CAB26
D_801CAB26:
    .incbin "orig/psx-jp/MAGIC/DEBARIA.BIN", 0x1AB26, 0x2
.globl D_801CAB28
D_801CAB28:
    .incbin "orig/psx-jp/MAGIC/DEBARIA.BIN", 0x1AB28, 0x2
.globl D_801CAB2A
D_801CAB2A:
    .incbin "orig/psx-jp/MAGIC/DEBARIA.BIN", 0x1AB2A, 0x2
.globl D_801CAB2C
D_801CAB2C:
    .incbin "orig/psx-jp/MAGIC/DEBARIA.BIN", 0x1AB2C, 0x4
.globl D_801CAB30
D_801CAB30:
    .incbin "orig/psx-jp/MAGIC/DEBARIA.BIN", 0x1AB30, 0x2
.globl D_801CAB32
D_801CAB32:
    .incbin "orig/psx-jp/MAGIC/DEBARIA.BIN", 0x1AB32, 0x2
.globl D_801CAB34
D_801CAB34:
    .incbin "orig/psx-jp/MAGIC/DEBARIA.BIN", 0x1AB34, 0x2
.globl D_801CAB36
D_801CAB36:
    .incbin "orig/psx-jp/MAGIC/DEBARIA.BIN", 0x1AB36, 0x2
.globl D_801CAB38
D_801CAB38:
    .incbin "orig/psx-jp/MAGIC/DEBARIA.BIN", 0x1AB38, 0x2
.globl D_801CAB3A
D_801CAB3A:
    .incbin "orig/psx-jp/MAGIC/DEBARIA.BIN", 0x1AB3A, 0x2FEA
