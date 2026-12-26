# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_hatena 801B1128 question_marks_textures
.section .data.question_marks_textures, "aw", @progbits
.globl question_marks_textures
question_marks_textures:
    .incbin "orig/psx-jp/MAGIC/HATENA.BIN", 0x1128, 0x941C
.globl question_marks_model
question_marks_model:
    .incbin "orig/psx-jp/MAGIC/HATENA.BIN", 0xA544, 0xCBC
.globl D_801BB200
D_801BB200:
    .incbin "orig/psx-jp/MAGIC/HATENA.BIN", 0xB200, 0x4
.globl question_marks_first_packet_buffer
question_marks_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/HATENA.BIN", 0xB204, 0xC000
.globl question_marks_second_packet_buffer
question_marks_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/HATENA.BIN", 0x17204, 0xC000
.globl question_marks_packet_pointer
question_marks_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/HATENA.BIN", 0x23204, 0x4
.globl question_marks_packet_task
question_marks_packet_task:
    .incbin "orig/psx-jp/MAGIC/HATENA.BIN", 0x23208, 0x4
.globl question_marks_target
question_marks_target:
    .incbin "orig/psx-jp/MAGIC/HATENA.BIN", 0x2320C, 0x4
