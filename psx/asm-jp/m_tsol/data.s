# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_tsol 801B0760 toy_soldiers_battle_data
.section .data.toy_soldiers_battle_data, "aw", @progbits
.globl toy_soldiers_battle_data
toy_soldiers_battle_data:
    .incbin "orig/psx-jp/MAGIC/TSOL.BIN", 0x760, 0x53F0
.globl D_801B5B50
D_801B5B50:
    .incbin "orig/psx-jp/MAGIC/TSOL.BIN", 0x5B50, 0xC
.globl toy_soldiers_gun_states
toy_soldiers_gun_states:
    .incbin "orig/psx-jp/MAGIC/TSOL.BIN", 0x5B5C, 0x18
.globl toy_soldiers_gun_places
toy_soldiers_gun_places:
    .incbin "orig/psx-jp/MAGIC/TSOL.BIN", 0x5B74, 0x2C
.globl D_801B5BA0
D_801B5BA0:
    .incbin "orig/psx-jp/MAGIC/TSOL.BIN", 0x5BA0, 0xC
.globl toy_soldiers_first_packet_buffer
toy_soldiers_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/TSOL.BIN", 0x5BAC, 0xC000
.globl toy_soldiers_second_packet_buffer
toy_soldiers_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/TSOL.BIN", 0x11BAC, 0xC000
.globl toy_soldiers_packet_pointer
toy_soldiers_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/TSOL.BIN", 0x1DBAC, 0x4
.globl toy_soldiers_packet_task
toy_soldiers_packet_task:
    .incbin "orig/psx-jp/MAGIC/TSOL.BIN", 0x1DBB0, 0x4
.globl toy_soldiers_targets
toy_soldiers_targets:
    .incbin "orig/psx-jp/MAGIC/TSOL.BIN", 0x1DBB4, 0x4
.globl toy_soldiers_attacker
toy_soldiers_attacker:
    .incbin "orig/psx-jp/MAGIC/TSOL.BIN", 0x1DBB8, 0x4
.globl toy_soldiers_target_middle
toy_soldiers_target_middle:
    .incbin "orig/psx-jp/MAGIC/TSOL.BIN", 0x1DBBC, 0x4
.globl D_801CDBC0
D_801CDBC0:
    .incbin "orig/psx-jp/MAGIC/TSOL.BIN", 0x1DBC0, 0x4
.globl toy_soldiers_attacker_middle
toy_soldiers_attacker_middle:
    .incbin "orig/psx-jp/MAGIC/TSOL.BIN", 0x1DBC4, 0x4
.globl D_801CDBC8
D_801CDBC8:
    .incbin "orig/psx-jp/MAGIC/TSOL.BIN", 0x1DBC8, 0x4
.globl toy_soldiers_matrix
toy_soldiers_matrix:
    .incbin "orig/psx-jp/MAGIC/TSOL.BIN", 0x1DBCC, 0x14
.globl D_801CDBE0
D_801CDBE0:
    .incbin "orig/psx-jp/MAGIC/TSOL.BIN", 0x1DBE0, 0x4
.globl D_801CDBE4
D_801CDBE4:
    .incbin "orig/psx-jp/MAGIC/TSOL.BIN", 0x1DBE4, 0x4
.globl D_801CDBE8
D_801CDBE8:
    .incbin "orig/psx-jp/MAGIC/TSOL.BIN", 0x1DBE8, 0x4
.globl toy_soldiers_view_matrix
toy_soldiers_view_matrix:
    .incbin "orig/psx-jp/MAGIC/TSOL.BIN", 0x1DBEC, 0x20
