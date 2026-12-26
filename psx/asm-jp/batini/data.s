# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data batini 801B001C arenaStatuses
.section .data.arenaStatuses, "aw", @progbits
.globl arenaStatuses
arenaStatuses:
    .incbin "orig/psx-jp/img/BATINI.X", 0x1C, 0x10
.globl arenaHandicapEvents
arenaHandicapEvents:
    .incbin "orig/psx-jp/img/BATINI.X", 0x2C, 0x10
.globl battleAttackTypeTexts
battleAttackTypeTexts:
    .incbin "orig/psx-jp/img/BATINI.X", 0x3C, 0x8
.globl battleAttackTypes
battleAttackTypes:
    .incbin "orig/psx-jp/img/BATINI.X", 0x44, 0xC
