# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_matra 801B20D4 matra_magic_textures
.section .data.matra_magic_textures, "aw", @progbits
.globl matra_magic_textures
matra_magic_textures:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x20D4, 0x63FC
.globl matra_magic_missile_model
matra_magic_missile_model:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x84D0, 0x384
.globl matra_magic_missile_way
matra_magic_missile_way:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x8854, 0x10
.globl matra_magic_forward
matra_magic_forward:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x8864, 0x28
.globl D_801B888C
D_801B888C:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x888C, 0x4
.globl matra_magic_first_packet_buffer
matra_magic_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x8890, 0x12000
.globl matra_magic_second_packet_buffer
matra_magic_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x1A890, 0x12000
.globl matra_magic_packet_pointer
matra_magic_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2C890, 0x4
.globl matra_magic_packet_task
matra_magic_packet_task:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2C894, 0x4
.globl matra_magic_target_count
matra_magic_target_count:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2C898, 0x4
.globl matra_magic_attacker
matra_magic_attacker:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2C89C, 0x4
.globl matra_magic_end_frame
matra_magic_end_frame:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2C8A0, 0x4
.globl matra_magic_origin
matra_magic_origin:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2C8A4, 0x2
.globl D_801DC8A6
D_801DC8A6:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2C8A6, 0x2
.globl D_801DC8A8
D_801DC8A8:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2C8A8, 0x2
.globl D_801DC8AA
D_801DC8AA:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2C8AA, 0x2
.globl matra_magic_reach
matra_magic_reach:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2C8AC, 0x4
.globl matra_magic_missile_scale
matra_magic_missile_scale:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2C8B0, 0x4
.globl matra_magic_spare_a
matra_magic_spare_a:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2C8B4, 0x4
.globl matra_magic_spare_b
matra_magic_spare_b:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2C8B8, 0x4
.globl matra_magic_missiles
matra_magic_missiles:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2C8BC, 0x24
.globl D_801DC8E0
D_801DC8E0:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2C8E0, 0x8
.globl D_801DC8E8
D_801DC8E8:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2C8E8, 0x2
.globl D_801DC8EA
D_801DC8EA:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2C8EA, 0x2
.globl D_801DC8EC
D_801DC8EC:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2C8EC, 0x2
.globl D_801DC8EE
D_801DC8EE:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2C8EE, 0x3A
.globl D_801DC928
D_801DC928:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2C928, 0x4
.globl D_801DC92C
D_801DC92C:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2C92C, 0x4
.globl D_801DC930
D_801DC930:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2C930, 0xA
.globl D_801DC93A
D_801DC93A:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2C93A, 0x1722
.globl matra_magic_targets
matra_magic_targets:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2E05C, 0x4
.globl D_801DE060
D_801DE060:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2E060, 0x3
.globl D_801DE063
D_801DE063:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2E063, 0x1
.globl D_801DE064
D_801DE064:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2E064, 0x2
.globl D_801DE066
D_801DE066:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2E066, 0x1
.globl D_801DE067
D_801DE067:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2E067, 0x1
.globl D_801DE068
D_801DE068:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2E068, 0x6C
.globl matra_magic_target_order
matra_magic_target_order:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2E0D4, 0x4
.globl D_801DE0D8
D_801DE0D8:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2E0D8, 0x14
.globl matra_magic_order_at
matra_magic_order_at:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2E0EC, 0x4
.globl matra_magic_round
matra_magic_round:
    .incbin "orig/psx-jp/MAGIC/MATRA.BIN", 0x2E0F0, 0x8
