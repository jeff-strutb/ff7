# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_conf 801B001C D_801B001C
.section .data.D_801B001C, "aw", @progbits
.globl D_801B001C
D_801B001C:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x1C, 0x10

# @data m_conf 801B26C0 confusion_textures
.section .data.confusion_textures, "aw", @progbits
.globl confusion_textures
confusion_textures:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x26C0, 0x948C
.globl confusion_creature_data
confusion_creature_data:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0xBB4C, 0xB8E8
.globl chocobuckle_forward
chocobuckle_forward:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x17434, 0x10
.globl chocobuckle_creature_forward
chocobuckle_creature_forward:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x17444, 0x4
.globl D_801C7448
D_801C7448:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x17448, 0x4
.globl D_801C744C
D_801C744C:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x1744C, 0x10
.globl D_801C745C
D_801C745C:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x1745C, 0x8
.globl D_801C7464
D_801C7464:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x17464, 0x1
.globl D_801C7465
D_801C7465:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x17465, 0x1
.globl D_801C7466
D_801C7466:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x17466, 0xA
.globl D_801C7470
D_801C7470:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x17470, 0x1
.globl D_801C7471
D_801C7471:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x17471, 0x1
.globl D_801C7472
D_801C7472:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x17472, 0xA
.globl D_801C747C
D_801C747C:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x1747C, 0x1
.globl D_801C747D
D_801C747D:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x1747D, 0x1
.globl D_801C747E
D_801C747E:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x1747E, 0x6
.globl confusion_packets_1
confusion_packets_1:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x17484, 0xC000
.globl confusion_packets_2
confusion_packets_2:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x23484, 0xC000
.globl confusion_packet_pointer
confusion_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x2F484, 0x4
.globl confusion_packet_task
confusion_packet_task:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x2F488, 0x4
.globl confusion_targets
confusion_targets:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x2F48C, 0x4
.globl chocobuckle_target
chocobuckle_target:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x2F490, 0x4
.globl confusion_attacker
confusion_attacker:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x2F494, 0x4
.globl chocobuckle_target_place
chocobuckle_target_place:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x2F498, 0x2
.globl D_801DF49A
D_801DF49A:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x2F49A, 0x2
.globl D_801DF49C
D_801DF49C:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x2F49C, 0x4
.globl chocobuckle_spin
chocobuckle_spin:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x2F4A0, 0x4
.globl D_801DF4A4
D_801DF4A4:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x2F4A4, 0x4
.globl chocobuckle_run_speed
chocobuckle_run_speed:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x2F4A8, 0x4
.globl chocobuckle_way
chocobuckle_way:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x2F4AC, 0x4
.globl D_801DF4B0
D_801DF4B0:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x2F4B0, 0x4
.globl D_801DF4B4
D_801DF4B4:
    .incbin "orig/psx-jp/MAGIC/CONF.BIN", 0x2F4B4, 0x8
