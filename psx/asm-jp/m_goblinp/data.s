# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_goblinp 801B0F38 goblin_punch_textures
.section .data.goblin_punch_textures, "aw", @progbits
.globl goblin_punch_textures
goblin_punch_textures:
    .incbin "orig/psx-jp/MAGIC/GOBLINP.BIN", 0xF38, 0x9478
.globl goblin_punch_spark_sprite
goblin_punch_spark_sprite:
    .incbin "orig/psx-jp/MAGIC/GOBLINP.BIN", 0xA3B0, 0x14
.globl D_801BA3C4
D_801BA3C4:
    .incbin "orig/psx-jp/MAGIC/GOBLINP.BIN", 0xA3C4, 0x4
.globl goblin_punch_first_packet_buffer
goblin_punch_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/GOBLINP.BIN", 0xA3C8, 0xC000
.globl goblin_punch_second_packet_buffer
goblin_punch_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/GOBLINP.BIN", 0x163C8, 0xC000
.globl goblin_punch_packets
goblin_punch_packets:
    .incbin "orig/psx-jp/MAGIC/GOBLINP.BIN", 0x223C8, 0x4
.globl goblin_punch_packet_task
goblin_punch_packet_task:
    .incbin "orig/psx-jp/MAGIC/GOBLINP.BIN", 0x223CC, 0x4
.globl goblin_punch_target
goblin_punch_target:
    .incbin "orig/psx-jp/MAGIC/GOBLINP.BIN", 0x223D0, 0x4
.globl goblin_punch_next_shard
goblin_punch_next_shard:
    .incbin "orig/psx-jp/MAGIC/GOBLINP.BIN", 0x223D4, 0x4
.globl goblin_punch_shards
goblin_punch_shards:
    .incbin "orig/psx-jp/MAGIC/GOBLINP.BIN", 0x223D8, 0x3
.globl D_801D23DB
D_801D23DB:
    .incbin "orig/psx-jp/MAGIC/GOBLINP.BIN", 0x223DB, 0x1
.globl D_801D23DC
D_801D23DC:
    .incbin "orig/psx-jp/MAGIC/GOBLINP.BIN", 0x223DC, 0x3
.globl D_801D23DF
D_801D23DF:
    .incbin "orig/psx-jp/MAGIC/GOBLINP.BIN", 0x223DF, 0x1
.globl D_801D23E0
D_801D23E0:
    .incbin "orig/psx-jp/MAGIC/GOBLINP.BIN", 0x223E0, 0x2
.globl D_801D23E2
D_801D23E2:
    .incbin "orig/psx-jp/MAGIC/GOBLINP.BIN", 0x223E2, 0x2
.globl D_801D23E4
D_801D23E4:
    .incbin "orig/psx-jp/MAGIC/GOBLINP.BIN", 0x223E4, 0x4
.globl D_801D23E8
D_801D23E8:
    .incbin "orig/psx-jp/MAGIC/GOBLINP.BIN", 0x223E8, 0x2
.globl D_801D23EA
D_801D23EA:
    .incbin "orig/psx-jp/MAGIC/GOBLINP.BIN", 0x223EA, 0x2
.globl D_801D23EC
D_801D23EC:
    .incbin "orig/psx-jp/MAGIC/GOBLINP.BIN", 0x223EC, 0x14BC
