# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_sldfang 801B3118 fang_textures
.section .data.fang_textures, "aw", @progbits
.globl fang_textures
fang_textures:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x3118, 0x63BC
.globl fang_battle_data
fang_battle_data:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x94D4, 0x3778
.globl fang_back_axis
fang_back_axis:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0xCC4C, 0x10
.globl fang_look_axis
fang_look_axis:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0xCC5C, 0x14
.globl D_801BCC70
D_801BCC70:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0xCC70, 0x4
.globl D_801BCC74
D_801BCC74:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0xCC74, 0xBC
.globl D_801BCD30
D_801BCD30:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0xCD30, 0x4
.globl D_801BCD34
D_801BCD34:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0xCD34, 0x80
.globl D_801BCDB4
D_801BCDB4:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0xCDB4, 0x4
.globl fang_shard_request
fang_shard_request:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0xCDB8, 0x8
.globl D_801BCDC0
D_801BCDC0:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0xCDC0, 0x4
.globl fang_first_packet_buffer
fang_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0xCDC4, 0xC000
.globl fang_second_packet_buffer
fang_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x18DC4, 0xC000
.globl fang_packet_pointer
fang_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x24DC4, 0x4
.globl fang_packet_task
fang_packet_task:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x24DC8, 0x4
.globl fang_targets
fang_targets:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x24DCC, 0x4
.globl fang_target
fang_target:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x24DD0, 0x4
.globl fang_attacker
fang_attacker:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x24DD4, 0x4
.globl fang_next_shard
fang_next_shard:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x24DD8, 0x4
.globl fang_shards
fang_shards:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x24DDC, 0x4
.globl D_801D4DE0
D_801D4DE0:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x24DE0, 0x2
.globl D_801D4DE2
D_801D4DE2:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x24DE2, 0x2
.globl D_801D4DE4
D_801D4DE4:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x24DE4, 0x4
.globl D_801D4DE8
D_801D4DE8:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x24DE8, 0x2
.globl D_801D4DEA
D_801D4DEA:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x24DEA, 0x2
.globl D_801D4DEC
D_801D4DEC:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x24DEC, 0x6
.globl D_801D4DF2
D_801D4DF2:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x24DF2, 0x14BA
.globl fang_trails
fang_trails:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x262AC, 0x288
.globl fang_trail_points
fang_trail_points:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x26534, 0x2
.globl D_801D6536
D_801D6536:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x26536, 0x47E
.globl fang_trail_look
fang_trail_look:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x269B4, 0x1
.globl D_801D69B5
D_801D69B5:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x269B5, 0x1
.globl D_801D69B6
D_801D69B6:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x269B6, 0x2
.globl D_801D69B8
D_801D69B8:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x269B8, 0x1
.globl D_801D69B9
D_801D69B9:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x269B9, 0x1
.globl D_801D69BA
D_801D69BA:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x269BA, 0x2
.globl D_801D69BC
D_801D69BC:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x269BC, 0x4
.globl D_801D69C0
D_801D69C0:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x269C0, 0x4
.globl blood_fang_trail_look
blood_fang_trail_look:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x269C4, 0x1
.globl D_801D69C5
D_801D69C5:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x269C5, 0x1
.globl D_801D69C6
D_801D69C6:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x269C6, 0x2
.globl D_801D69C8
D_801D69C8:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x269C8, 0x1
.globl D_801D69C9
D_801D69C9:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x269C9, 0x1
.globl D_801D69CA
D_801D69CA:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x269CA, 0x2
.globl D_801D69CC
D_801D69CC:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x269CC, 0x4
.globl D_801D69D0
D_801D69D0:
    .incbin "orig/psx-jp/MAGIC/SLDFANG.BIN", 0x269D0, 0x4
