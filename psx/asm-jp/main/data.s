# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data main 80010014 D_80010014
.section .data.D_80010014, "aw", @progbits
.globl D_80010014
D_80010014:
    .incbin "orig/psx-jp/SLPS_010.57", 0x814, 0xC
.globl D_80010020
D_80010020:
    .incbin "orig/psx-jp/SLPS_010.57", 0x820, 0x8

# @data main 80010100 attack_kind_starts
.section .data.attack_kind_starts, "aw", @progbits
.globl attack_kind_starts
attack_kind_starts:
    .incbin "orig/psx-jp/SLPS_010.57", 0x900, 0xE
.globl D_8001010E
D_8001010E:
    .incbin "orig/psx-jp/SLPS_010.57", 0x90E, 0xA
.globl bag_text_kinds
bag_text_kinds:
    .incbin "orig/psx-jp/SLPS_010.57", 0x918, 0x8
.globl attack_text_starts
attack_text_starts:
    .incbin "orig/psx-jp/SLPS_010.57", 0x920, 0x4
.globl text_kind_sections
text_kind_sections:
    .incbin "orig/psx-jp/SLPS_010.57", 0x924, 0x14

# @data main 800101A4 D_800101A4
.section .data.D_800101A4, "aw", @progbits
.globl D_800101A4
D_800101A4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x9A4, 0x4

# @data main 800101C4 D_800101C4
.section .data.D_800101C4, "aw", @progbits
.globl D_800101C4
D_800101C4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x9C4, 0x4

# @data main 800101E4 D_800101E4
.section .data.D_800101E4, "aw", @progbits
.globl D_800101E4
D_800101E4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x9E4, 0x4

# @data main 8001021C D_8001021C
.section .data.D_8001021C, "aw", @progbits
.globl D_8001021C
D_8001021C:
    .incbin "orig/psx-jp/SLPS_010.57", 0xA1C, 0x4

# @data main 80010254 D_80010254
.section .data.D_80010254, "aw", @progbits
.globl D_80010254
D_80010254:
    .incbin "orig/psx-jp/SLPS_010.57", 0xA54, 0x4

# @data main 8001029C spell_group_orders
.section .data.spell_group_orders, "aw", @progbits
.globl spell_group_orders
spell_group_orders:
    .incbin "orig/psx-jp/SLPS_010.57", 0xA9C, 0x18

# @data main 80010340 D_80010340
.section .data.D_80010340, "aw", @progbits
.globl D_80010340
D_80010340:
    .incbin "orig/psx-jp/SLPS_010.57", 0xB40, 0x4

# @data main 80010374 D_80010374
.section .data.D_80010374, "aw", @progbits
.globl D_80010374
D_80010374:
    .incbin "orig/psx-jp/SLPS_010.57", 0xB74, 0x4

# @data main 80010438 D_80010438
.section .data.D_80010438, "aw", @progbits
.globl D_80010438
D_80010438:
    .incbin "orig/psx-jp/SLPS_010.57", 0xC38, 0x18

# @data main 8001049C D_8001049C
.section .data.D_8001049C, "aw", @progbits
.globl D_8001049C
D_8001049C:
    .incbin "orig/psx-jp/SLPS_010.57", 0xC9C, 0x18
.globl D_800104B4
D_800104B4:
    .incbin "orig/psx-jp/SLPS_010.57", 0xCB4, 0x10
.globl D_800104C4
D_800104C4:
    .incbin "orig/psx-jp/SLPS_010.57", 0xCC4, 0x10
.globl D_800104D4
D_800104D4:
    .incbin "orig/psx-jp/SLPS_010.57", 0xCD4, 0x14
.globl D_800104E8
D_800104E8:
    .incbin "orig/psx-jp/SLPS_010.57", 0xCE8, 0x14
.globl D_800104FC
D_800104FC:
    .incbin "orig/psx-jp/SLPS_010.57", 0xCFC, 0x10
.globl D_8001050C
D_8001050C:
    .incbin "orig/psx-jp/SLPS_010.57", 0xD0C, 0x10
.globl D_8001051C
D_8001051C:
    .incbin "orig/psx-jp/SLPS_010.57", 0xD1C, 0x10

# @data main 80010588 D_80010588
.section .data.D_80010588, "aw", @progbits
.globl D_80010588
D_80010588:
    .incbin "orig/psx-jp/SLPS_010.57", 0xD88, 0x4

# @data main 800105A8 D_800105A8
.section .data.D_800105A8, "aw", @progbits
.globl D_800105A8
D_800105A8:
    .incbin "orig/psx-jp/SLPS_010.57", 0xDA8, 0x44
.globl D_800105EC
D_800105EC:
    .incbin "orig/psx-jp/SLPS_010.57", 0xDEC, 0x1C
.globl D_80010608
D_80010608:
    .incbin "orig/psx-jp/SLPS_010.57", 0xE08, 0x1C
.globl D_80010624
D_80010624:
    .incbin "orig/psx-jp/SLPS_010.57", 0xE24, 0x1C
.globl D_80010640
D_80010640:
    .incbin "orig/psx-jp/SLPS_010.57", 0xE40, 0x10
.globl D_80010650
D_80010650:
    .incbin "orig/psx-jp/SLPS_010.57", 0xE50, 0x18
.globl D_80010668
D_80010668:
    .incbin "orig/psx-jp/SLPS_010.57", 0xE68, 0x144
.globl D_800107AC
D_800107AC:
    .incbin "orig/psx-jp/SLPS_010.57", 0xFAC, 0x10
.globl D_800107BC
D_800107BC:
    .incbin "orig/psx-jp/SLPS_010.57", 0xFBC, 0x1C
.globl D_800107D8
D_800107D8:
    .incbin "orig/psx-jp/SLPS_010.57", 0xFD8, 0xC
.globl D_800107E4
D_800107E4:
    .incbin "orig/psx-jp/SLPS_010.57", 0xFE4, 0x1C
.globl D_80010800
D_80010800:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1000, 0x14
.globl D_80010814
D_80010814:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1014, 0xC

# @data main 80010834 D_80010834
.section .data.D_80010834, "aw", @progbits
.globl D_80010834
D_80010834:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1034, 0x8
.globl D_8001083C
D_8001083C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x103C, 0xC
.globl D_80010848
D_80010848:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1048, 0x8
.globl D_80010850
D_80010850:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1050, 0x10
.globl D_80010860
D_80010860:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1060, 0x3C
.globl D_8001089C
D_8001089C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x109C, 0xC
.globl D_800108A8
D_800108A8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x10A8, 0xC
.globl D_800108B4
D_800108B4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x10B4, 0xC
.globl D_800108C0
D_800108C0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x10C0, 0x1C
.globl D_800108DC
D_800108DC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x10DC, 0x18
.globl D_800108F4
D_800108F4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x10F4, 0x1C
.globl D_80010910
D_80010910:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1110, 0x20
.globl D_80010930
D_80010930:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1130, 0xC
.globl D_8001093C
D_8001093C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x113C, 0x10
.globl D_8001094C
D_8001094C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x114C, 0x2C
.globl D_80010978
D_80010978:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1178, 0x8
.globl D_80010980
D_80010980:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1180, 0x30
.globl D_800109B0
D_800109B0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x11B0, 0x24
.globl D_800109D4
D_800109D4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x11D4, 0x20
.globl D_800109F4
D_800109F4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x11F4, 0x14
.globl D_80010A08
D_80010A08:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1208, 0x24
.globl D_80010A2C
D_80010A2C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x122C, 0x20
.globl D_80010A4C
D_80010A4C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x124C, 0x1C
.globl D_80010A68
D_80010A68:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1268, 0x4
.globl D_80010A6C
D_80010A6C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x126C, 0x2
.globl D_80010A6E
D_80010A6E:
    .incbin "orig/psx-jp/SLPS_010.57", 0x126E, 0x2
.globl D_80010A70
D_80010A70:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1270, 0x1C
.globl D_80010A8C
D_80010A8C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x128C, 0x20
.globl D_80010AAC
D_80010AAC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x12AC, 0x8
.globl D_80010AB4
D_80010AB4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x12B4, 0x18
.globl D_80010ACC
D_80010ACC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x12CC, 0x18
.globl D_80010AE4
D_80010AE4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x12E4, 0x18
.globl D_80010AFC
D_80010AFC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x12FC, 0x14
.globl D_80010B10
D_80010B10:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1310, 0x1C
.globl D_80010B2C
D_80010B2C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x132C, 0x10
.globl D_80010B3C
D_80010B3C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x133C, 0x10
.globl D_80010B4C
D_80010B4C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x134C, 0x28
.globl D_80010B74
D_80010B74:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1374, 0x38
.globl D_80010BAC
D_80010BAC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x13AC, 0x10
.globl D_80010BBC
D_80010BBC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x13BC, 0x14
.globl D_80010BD0
D_80010BD0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x13D0, 0x14

# @data main 80010C98 D_80010C98
.section .data.D_80010C98, "aw", @progbits
.globl D_80010C98
D_80010C98:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1498, 0x34
.globl D_80010CCC
D_80010CCC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x14CC, 0x20
.globl D_80010CEC
D_80010CEC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x14EC, 0x14
.globl D_80010D00
D_80010D00:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1500, 0x18
.globl D_80010D18
D_80010D18:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1518, 0x2C
.globl D_80010D44
D_80010D44:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1544, 0x14
.globl D_80010D58
D_80010D58:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1558, 0x1C
.globl D_80010D74
D_80010D74:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1574, 0x14
.globl D_80010D88
D_80010D88:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1588, 0x14
.globl D_80010D9C
D_80010D9C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x159C, 0xC
.globl D_80010DA8
D_80010DA8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x15A8, 0x14
.globl D_80010DBC
D_80010DBC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x15BC, 0x4
.globl D_80010DC0
D_80010DC0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x15C0, 0xC
.globl D_80010DCC
D_80010DCC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x15CC, 0xC
.globl D_80010DD8
D_80010DD8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x15D8, 0xC
.globl D_80010DE4
D_80010DE4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x15E4, 0xC
.globl D_80010DF0
D_80010DF0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x15F0, 0x18
.globl D_80010E08
D_80010E08:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1608, 0x18
.globl D_80010E20
D_80010E20:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1620, 0x14
.globl D_80010E34
D_80010E34:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1634, 0x18
.globl D_80010E4C
D_80010E4C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x164C, 0x18
.globl D_80010E64
D_80010E64:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1664, 0x34
.globl D_80010E98
D_80010E98:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1698, 0x18
.globl D_80010EB0
D_80010EB0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x16B0, 0x18
.globl D_80010EC8
D_80010EC8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x16C8, 0x10
.globl D_80010ED8
D_80010ED8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x16D8, 0x18
.globl D_80010EF0
D_80010EF0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x16F0, 0x10
.globl D_80010F00
D_80010F00:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1700, 0x18
.globl D_80010F18
D_80010F18:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1718, 0xC
.globl D_80010F24
D_80010F24:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1724, 0xC
.globl D_80010F30
D_80010F30:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1730, 0x1C
.globl D_80010F4C
D_80010F4C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x174C, 0x1C
.globl D_80010F68
D_80010F68:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1768, 0xC
.globl D_80010F74
D_80010F74:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1774, 0xC
.globl D_80010F80
D_80010F80:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1780, 0xC
.globl D_80010F8C
D_80010F8C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x178C, 0xC
.globl D_80010F98
D_80010F98:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1798, 0x10
.globl D_80010FA8
D_80010FA8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x17A8, 0x14
.globl D_80010FBC
D_80010FBC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x17BC, 0x28
.globl D_80010FE4
D_80010FE4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x17E4, 0x18
.globl D_80010FFC
D_80010FFC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x17FC, 0x18
.globl D_80011014
D_80011014:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1814, 0x18
.globl D_8001102C
D_8001102C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x182C, 0x8
.globl D_80011034
D_80011034:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1834, 0x8
.globl D_8001103C
D_8001103C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x183C, 0x8
.globl D_80011044
D_80011044:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1844, 0x8
.globl D_8001104C
D_8001104C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x184C, 0x4
.globl D_80011050
D_80011050:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1850, 0x4
.globl D_80011054
D_80011054:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1854, 0x8
.globl D_8001105C
D_8001105C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x185C, 0x8
.globl D_80011064
D_80011064:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1864, 0x8
.globl D_8001106C
D_8001106C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x186C, 0x8
.globl D_80011074
D_80011074:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1874, 0x8
.globl D_8001107C
D_8001107C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x187C, 0x8
.globl D_80011084
D_80011084:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1884, 0x4
.globl D_80011088
D_80011088:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1888, 0x4
.globl D_8001108C
D_8001108C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x188C, 0x8
.globl D_80011094
D_80011094:
    .incbin "orig/psx-jp/SLPS_010.57", 0x1894, 0x8
.globl D_8001109C
D_8001109C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x189C, 0x1C

# @data main 8001116C ram_size
.section .data.ram_size, "aw", @progbits
.globl ram_size
ram_size:
    .incbin "orig/psx-jp/SLPS_010.57", 0x196C, 0x10

# @data main 80034C38 unpack_state
.section .data.unpack_state, "aw", @progbits
.globl unpack_state
unpack_state:
    .incbin "orig/psx-jp/SLPS_010.57", 0x25438, 0x4
.globl D_80034C3C
D_80034C3C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2543C, 0x4
.globl D_80034C40
D_80034C40:
    .incbin "orig/psx-jp/SLPS_010.57", 0x25440, 0x4
.globl D_80034C44
D_80034C44:
    .incbin "orig/psx-jp/SLPS_010.57", 0x25444, 0x4
.globl D_80034C48
D_80034C48:
    .incbin "orig/psx-jp/SLPS_010.57", 0x25448, 0x4
.globl D_80034C4C
D_80034C4C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2544C, 0x4
.globl D_80034C50
D_80034C50:
    .incbin "orig/psx-jp/SLPS_010.57", 0x25450, 0x8
.globl D_80034C58
D_80034C58:
    .incbin "orig/psx-jp/SLPS_010.57", 0x25458, 0x4
.globl D_80034C5C
D_80034C5C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2545C, 0x4

# @data main 80036074 found_cel
.section .data.found_cel, "aw", @progbits
.globl found_cel
found_cel:
    .incbin "orig/psx-jp/SLPS_010.57", 0x26874, 0x4
.globl found_cel_parts
found_cel_parts:
    .incbin "orig/psx-jp/SLPS_010.57", 0x26878, 0x4

# @data main 80039E18 D_80039E18
.section .data.D_80039E18, "aw", @progbits
.globl D_80039E18
D_80039E18:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2A618, 0xC

# @data main 8003A0C0 D_8003A0C0
.section .data.D_8003A0C0, "aw", @progbits
.globl D_8003A0C0
D_8003A0C0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2A8C0, 0x4

# @data main 8003A3D0 D_8003A3D0
.section .data.D_8003A3D0, "aw", @progbits
.globl D_8003A3D0
D_8003A3D0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2ABD0, 0x4

# @data main 8003A468 D_8003A468
.section .data.D_8003A468, "aw", @progbits
.globl D_8003A468
D_8003A468:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2AC68, 0xC

# @data main 8003AE88 D_8003AE88
.section .data.D_8003AE88, "aw", @progbits
.globl D_8003AE88
D_8003AE88:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2B688, 0xC

# @data main 8003AFA0 D_8003AFA0
.section .data.D_8003AFA0, "aw", @progbits
.globl D_8003AFA0
D_8003AFA0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2B7A0, 0x4

# @data main 8003B0B0 D_8003B0B0
.section .data.D_8003B0B0, "aw", @progbits
.globl D_8003B0B0
D_8003B0B0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2B8B0, 0x4

# @data main 8003B160 D_8003B160
.section .data.D_8003B160, "aw", @progbits
.globl D_8003B160
D_8003B160:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2B960, 0x4

# @data main 8003B188 D_8003B188
.section .data.D_8003B188, "aw", @progbits
.globl D_8003B188
D_8003B188:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2B988, 0xC

# @data main 8003B2B8 D_8003B2B8
.section .data.D_8003B2B8, "aw", @progbits
.globl D_8003B2B8
D_8003B2B8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2BAB8, 0xC

# @data main 8003B4B0 D_8003B4B0
.section .data.D_8003B4B0, "aw", @progbits
.globl D_8003B4B0
D_8003B4B0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2BCB0, 0x4

# @data main 8003B50C D_8003B50C
.section .data.D_8003B50C, "aw", @progbits
.globl D_8003B50C
D_8003B50C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2BD0C, 0x8

# @data main 8003B520 D_8003B520
.section .data.D_8003B520, "aw", @progbits
.globl D_8003B520
D_8003B520:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2BD20, 0x4

# @data main 8003B6F8 D_8003B6F8
.section .data.D_8003B6F8, "aw", @progbits
.globl D_8003B6F8
D_8003B6F8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2BEF8, 0xC

# @data main 8003B910 D_8003B910
.section .data.D_8003B910, "aw", @progbits
.globl D_8003B910
D_8003B910:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2C110, 0x4

# @data main 8003BA40 D_8003BA40
.section .data.D_8003BA40, "aw", @progbits
.globl D_8003BA40
D_8003BA40:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2C240, 0x4

# @data main 8003BA98 D_8003BA98
.section .data.D_8003BA98, "aw", @progbits
.globl D_8003BA98
D_8003BA98:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2C298, 0xC

# @data main 8003BACC D_8003BACC
.section .data.D_8003BACC, "aw", @progbits
.globl D_8003BACC
D_8003BACC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2C2CC, 0x8

# @data main 8003BB4C D_8003BB4C
.section .data.D_8003BB4C, "aw", @progbits
.globl D_8003BB4C
D_8003BB4C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2C34C, 0x8

# @data main 8003BBAC D_8003BBAC
.section .data.D_8003BBAC, "aw", @progbits
.globl D_8003BBAC
D_8003BBAC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2C3AC, 0x8

# @data main 8003BC30 D_8003BC30
.section .data.D_8003BC30, "aw", @progbits
.globl D_8003BC30
D_8003BC30:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2C430, 0x4

# @data main 8003BCBC D_8003BCBC
.section .data.D_8003BCBC, "aw", @progbits
.globl D_8003BCBC
D_8003BCBC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2C4BC, 0x8

# @data main 8003C050 D_8003C050
.section .data.D_8003C050, "aw", @progbits
.globl D_8003C050
D_8003C050:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2C850, 0x4

# @data main 8003C2E0 D_8003C2E0
.section .data.D_8003C2E0, "aw", @progbits
.globl D_8003C2E0
D_8003C2E0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2CAE0, 0x4

# @data main 8003C570 D_8003C570
.section .data.D_8003C570, "aw", @progbits
.globl D_8003C570
D_8003C570:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2CD70, 0x4

# @data main 8003C70C D_8003C70C
.section .data.D_8003C70C, "aw", @progbits
.globl D_8003C70C
D_8003C70C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2CF0C, 0x8

# @data main 8003C8AC D_8003C8AC
.section .data.D_8003C8AC, "aw", @progbits
.globl D_8003C8AC
D_8003C8AC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2D0AC, 0x8

# @data main 8003CA4C D_8003CA4C
.section .data.D_8003CA4C, "aw", @progbits
.globl D_8003CA4C
D_8003CA4C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2D24C, 0x8

# @data main 8003CC3C D_8003CC3C
.section .data.D_8003CC3C, "aw", @progbits
.globl D_8003CC3C
D_8003CC3C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x2D43C, 0x8

# @data main 80042430 D_80042430
.section .data.D_80042430, "aw", @progbits
.globl D_80042430
D_80042430:
    .incbin "orig/psx-jp/SLPS_010.57", 0x32C30, 0x4

# @data main 800427A4 D_800427A4
.section .data.D_800427A4, "aw", @progbits
.globl D_800427A4
D_800427A4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x32FA4, 0x24

# @data main 800427D4 D_800427D4
.section .data.D_800427D4, "aw", @progbits
.globl D_800427D4
D_800427D4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x32FD4, 0x4

# @data main 800427E4 D_800427E4
.section .data.D_800427E4, "aw", @progbits
.globl D_800427E4
D_800427E4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x32FE4, 0x8

# @data main 800427F4 D_800427F4
.section .data.D_800427F4, "aw", @progbits
.globl D_800427F4
D_800427F4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x32FF4, 0x4

# @data main 80042804 D_80042804
.section .data.D_80042804, "aw", @progbits
.globl D_80042804
D_80042804:
    .incbin "orig/psx-jp/SLPS_010.57", 0x33004, 0x4

# @data main 80042814 D_80042814
.section .data.D_80042814, "aw", @progbits
.globl D_80042814
D_80042814:
    .incbin "orig/psx-jp/SLPS_010.57", 0x33014, 0x8

# @data main 80042824 D_80042824
.section .data.D_80042824, "aw", @progbits
.globl D_80042824
D_80042824:
    .incbin "orig/psx-jp/SLPS_010.57", 0x33024, 0x4

# @data main 80042834 D_80042834
.section .data.D_80042834, "aw", @progbits
.globl D_80042834
D_80042834:
    .incbin "orig/psx-jp/SLPS_010.57", 0x33034, 0x4

# @data main 80042844 D_80042844
.section .data.D_80042844, "aw", @progbits
.globl D_80042844
D_80042844:
    .incbin "orig/psx-jp/SLPS_010.57", 0x33044, 0x4

# @data main 80042854 D_80042854
.section .data.D_80042854, "aw", @progbits
.globl D_80042854
D_80042854:
    .incbin "orig/psx-jp/SLPS_010.57", 0x33054, 0x4

# @data main 80042864 D_80042864
.section .data.D_80042864, "aw", @progbits
.globl D_80042864
D_80042864:
    .incbin "orig/psx-jp/SLPS_010.57", 0x33064, 0x8

# @data main 80042874 D_80042874
.section .data.D_80042874, "aw", @progbits
.globl D_80042874
D_80042874:
    .incbin "orig/psx-jp/SLPS_010.57", 0x33074, 0x4

# @data main 80042884 D_80042884
.section .data.D_80042884, "aw", @progbits
.globl D_80042884
D_80042884:
    .incbin "orig/psx-jp/SLPS_010.57", 0x33084, 0x4

# @data main 80042894 D_80042894
.section .data.D_80042894, "aw", @progbits
.globl D_80042894
D_80042894:
    .incbin "orig/psx-jp/SLPS_010.57", 0x33094, 0x4

# @data main 800428A4 D_800428A4
.section .data.D_800428A4, "aw", @progbits
.globl D_800428A4
D_800428A4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x330A4, 0x4

# @data main 800428B4 D_800428B4
.section .data.D_800428B4, "aw", @progbits
.globl D_800428B4
D_800428B4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x330B4, 0x4

# @data main 800428C4 D_800428C4
.section .data.D_800428C4, "aw", @progbits
.globl D_800428C4
D_800428C4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x330C4, 0x4

# @data main 800428D4 D_800428D4
.section .data.D_800428D4, "aw", @progbits
.globl D_800428D4
D_800428D4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x330D4, 0x4

# @data main 800428E4 D_800428E4
.section .data.D_800428E4, "aw", @progbits
.globl D_800428E4
D_800428E4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x330E4, 0x4

# @data main 800428F4 D_800428F4
.section .data.D_800428F4, "aw", @progbits
.globl D_800428F4
D_800428F4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x330F4, 0x4

# @data main 80042904 D_80042904
.section .data.D_80042904, "aw", @progbits
.globl D_80042904
D_80042904:
    .incbin "orig/psx-jp/SLPS_010.57", 0x33104, 0x4

# @data main 80042914 D_80042914
.section .data.D_80042914, "aw", @progbits
.globl D_80042914
D_80042914:
    .incbin "orig/psx-jp/SLPS_010.57", 0x33114, 0x4

# @data main 80042924 D_80042924
.section .data.D_80042924, "aw", @progbits
.globl D_80042924
D_80042924:
    .incbin "orig/psx-jp/SLPS_010.57", 0x33124, 0x4

# @data main 80042954 D_80042954
.section .data.D_80042954, "aw", @progbits
.globl D_80042954
D_80042954:
    .incbin "orig/psx-jp/SLPS_010.57", 0x33154, 0x8

# @data main 80042964 D_80042964
.section .data.D_80042964, "aw", @progbits
.globl D_80042964
D_80042964:
    .incbin "orig/psx-jp/SLPS_010.57", 0x33164, 0x8

# @data main 80042974 D_80042974
.section .data.D_80042974, "aw", @progbits
.globl D_80042974
D_80042974:
    .incbin "orig/psx-jp/SLPS_010.57", 0x33174, 0x8

# @data main 80042984 D_80042984
.section .data.D_80042984, "aw", @progbits
.globl D_80042984
D_80042984:
    .incbin "orig/psx-jp/SLPS_010.57", 0x33184, 0x8

# @data main 80042994 D_80042994
.section .data.D_80042994, "aw", @progbits
.globl D_80042994
D_80042994:
    .incbin "orig/psx-jp/SLPS_010.57", 0x33194, 0x8

# @data main 800429A4 D_800429A4
.section .data.D_800429A4, "aw", @progbits
.globl D_800429A4
D_800429A4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x331A4, 0x8

# @data main 800429B4 D_800429B4
.section .data.D_800429B4, "aw", @progbits
.globl D_800429B4
D_800429B4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x331B4, 0x8

# @data main 800429C4 D_800429C4
.section .data.D_800429C4, "aw", @progbits
.globl D_800429C4
D_800429C4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x331C4, 0x8

# @data main 800429D4 D_800429D4
.section .data.D_800429D4, "aw", @progbits
.globl D_800429D4
D_800429D4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x331D4, 0x4

# @data main 800429E4 D_800429E4
.section .data.D_800429E4, "aw", @progbits
.globl D_800429E4
D_800429E4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x331E4, 0x4

# @data main 800429F4 D_800429F4
.section .data.D_800429F4, "aw", @progbits
.globl D_800429F4
D_800429F4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x331F4, 0x4

# @data main 80042B7C D_80042B7C
.section .data.D_80042B7C, "aw", @progbits
.globl D_80042B7C
D_80042B7C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3337C, 0x4

# @data main 80042B8C D_80042B8C
.section .data.D_80042B8C, "aw", @progbits
.globl D_80042B8C
D_80042B8C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3338C, 0x4

# @data main 80042B9C D_80042B9C
.section .data.D_80042B9C, "aw", @progbits
.globl D_80042B9C
D_80042B9C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3339C, 0x4

# @data main 80042BAC D_80042BAC
.section .data.D_80042BAC, "aw", @progbits
.globl D_80042BAC
D_80042BAC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x333AC, 0x4

# @data main 80042BBC D_80042BBC
.section .data.D_80042BBC, "aw", @progbits
.globl D_80042BBC
D_80042BBC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x333BC, 0x8

# @data main 80042BCC D_80042BCC
.section .data.D_80042BCC, "aw", @progbits
.globl D_80042BCC
D_80042BCC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x333CC, 0x4

# @data main 80042BDC D_80042BDC
.section .data.D_80042BDC, "aw", @progbits
.globl D_80042BDC
D_80042BDC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x333DC, 0x8

# @data main 80042BEC D_80042BEC
.section .data.D_80042BEC, "aw", @progbits
.globl D_80042BEC
D_80042BEC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x333EC, 0x8

# @data main 80042BFC D_80042BFC
.section .data.D_80042BFC, "aw", @progbits
.globl D_80042BFC
D_80042BFC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x333FC, 0x4

# @data main 80042C0C D_80042C0C
.section .data.D_80042C0C, "aw", @progbits
.globl D_80042C0C
D_80042C0C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3340C, 0x4

# @data main 80043478 D_80043478
.section .data.D_80043478, "aw", @progbits
.globl D_80043478
D_80043478:
    .incbin "orig/psx-jp/SLPS_010.57", 0x33C78, 0x4

# @data main 80043488 D_80043488
.section .data.D_80043488, "aw", @progbits
.globl D_80043488
D_80043488:
    .incbin "orig/psx-jp/SLPS_010.57", 0x33C88, 0x4

# @data main 800463A0 D_800463A0
.section .data.D_800463A0, "aw", @progbits
.globl D_800463A0
D_800463A0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x36BA0, 0x4

# @data main 800482DC D_800482DC
.section .data.D_800482DC, "aw", @progbits
.globl D_800482DC
D_800482DC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x38ADC, 0x4

# @data main 800487AC D_800487AC
.section .data.D_800487AC, "aw", @progbits
.globl D_800487AC
D_800487AC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x38FAC, 0x8

# @data main 800487BC D_800487BC
.section .data.D_800487BC, "aw", @progbits
.globl D_800487BC
D_800487BC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x38FBC, 0x8

# @data main 800487CC D_800487CC
.section .data.D_800487CC, "aw", @progbits
.globl D_800487CC
D_800487CC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x38FCC, 0x4

# @data main 80048814 D_80048814
.section .data.D_80048814, "aw", @progbits
.globl D_80048814
D_80048814:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39014, 0x4

# @data main 80048824 D_80048824
.section .data.D_80048824, "aw", @progbits
.globl D_80048824
D_80048824:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39024, 0x4

# @data main 800488F0 D_800488F0
.section .data.D_800488F0, "aw", @progbits
.globl D_800488F0
D_800488F0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x390F0, 0x4

# @data main 80048900 D_80048900
.section .data.D_80048900, "aw", @progbits
.globl D_80048900
D_80048900:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39100, 0x4

# @data main 80048910 D_80048910
.section .data.D_80048910, "aw", @progbits
.globl D_80048910
D_80048910:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39110, 0x4

# @data main 80048924 D_80048924
.section .data.D_80048924, "aw", @progbits
.globl D_80048924
D_80048924:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39124, 0x4

# @data main 80048AA8 D_80048AA8
.section .data.D_80048AA8, "aw", @progbits
.globl D_80048AA8
D_80048AA8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x392A8, 0xC

# @data main 80048B1C D_80048B1C
.section .data.D_80048B1C, "aw", @progbits
.globl D_80048B1C
D_80048B1C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3931C, 0xC
.globl D_80048B28
D_80048B28:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39328, 0xC
.globl program_files
program_files:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39334, 0x4
.globl D_80048B38
D_80048B38:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39338, 0x4
.globl D_80048B3C
D_80048B3C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3933C, 0x4
.globl D_80048B40
D_80048B40:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39340, 0x4
.globl D_80048B44
D_80048B44:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39344, 0x4
.globl D_80048B48
D_80048B48:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39348, 0x4
.globl D_80048B4C
D_80048B4C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3934C, 0x4
.globl D_80048B50
D_80048B50:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39350, 0x4
.globl D_80048B54
D_80048B54:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39354, 0x4
.globl D_80048B58
D_80048B58:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39358, 0x4
.globl D_80048B5C
D_80048B5C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3935C, 0x4
.globl D_80048B60
D_80048B60:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39360, 0x4
.globl D_80048B64
D_80048B64:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39364, 0x4
.globl D_80048B68
D_80048B68:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39368, 0x4
.globl D_80048B6C
D_80048B6C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3936C, 0x4
.globl D_80048B70
D_80048B70:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39370, 0x4
.globl D_80048B74
D_80048B74:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39374, 0x4
.globl D_80048B78
D_80048B78:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39378, 0x4
.globl D_80048B7C
D_80048B7C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3937C, 0x4
.globl D_80048B80
D_80048B80:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39380, 0x4
.globl D_80048B84
D_80048B84:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39384, 0x4
.globl D_80048B88
D_80048B88:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39388, 0x4
.globl D_80048B8C
D_80048B8C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3938C, 0x4
.globl D_80048B90
D_80048B90:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39390, 0x4
.globl D_80048B94
D_80048B94:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39394, 0x4
.globl D_80048B98
D_80048B98:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39398, 0x4
.globl D_80048B9C
D_80048B9C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3939C, 0x4
.globl D_80048BA0
D_80048BA0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x393A0, 0x4
.globl D_80048BA4
D_80048BA4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x393A4, 0x4
.globl D_80048BA8
D_80048BA8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x393A8, 0x4
.globl D_80048BAC
D_80048BAC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x393AC, 0x4
.globl D_80048BB0
D_80048BB0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x393B0, 0xC
.globl battle_files
battle_files:
    .incbin "orig/psx-jp/SLPS_010.57", 0x393BC, 0x4
.globl D_80048BC0
D_80048BC0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x393C0, 0x4C
.globl kernel_table_places
kernel_table_places:
    .word commandRecords
    .word attackRecords
    .incbin "orig/psx-jp/SLPS_010.57", 0x39414, 0x1C
.globl inflate_order_lengths
inflate_order_lengths:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39430, 0x4C
.globl inflate_length_bases
inflate_length_bases:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3947C, 0x40
.globl inflate_length_extras
inflate_length_extras:
    .incbin "orig/psx-jp/SLPS_010.57", 0x394BC, 0x40
.globl inflate_distance_bases
inflate_distance_bases:
    .incbin "orig/psx-jp/SLPS_010.57", 0x394FC, 0x3C
.globl inflate_distance_extras
inflate_distance_extras:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39538, 0x3C
.globl inflate_bit_masks
inflate_bit_masks:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39574, 0x24
.globl menu_program_files
menu_program_files:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39598, 0x88
.globl portrait_files
portrait_files:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39620, 0x78
.globl materia_stat_changes
materia_stat_changes:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39698, 0x2
.globl D_80048E9A
D_80048E9A:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3969A, 0x2
.globl D_80048E9C
D_80048E9C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3969C, 0x2
.globl D_80048E9E
D_80048E9E:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3969E, 0x2
.globl D_80048EA0
D_80048EA0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x396A0, 0x2
.globl D_80048EA2
D_80048EA2:
    .incbin "orig/psx-jp/SLPS_010.57", 0x396A2, 0x2
.globl D_80048EA4
D_80048EA4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x396A4, 0x2
.globl D_80048EA6
D_80048EA6:
    .incbin "orig/psx-jp/SLPS_010.57", 0x396A6, 0x142
.globl element_bits
element_bits:
    .incbin "orig/psx-jp/SLPS_010.57", 0x397E8, 0x20
.globl characterRecordNumbers
characterRecordNumbers:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39808, 0x38
.globl window_colours
window_colours:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39840, 0x1
.globl chosenWindowGreen
chosenWindowGreen:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39841, 0x1
.globl chosenWindowBlue
chosenWindowBlue:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39842, 0x1
.globl D_80049043
D_80049043:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39843, 0x1
.globl D_80049044
D_80049044:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39844, 0x1
.globl D_80049045
D_80049045:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39845, 0x1
.globl D_80049046
D_80049046:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39846, 0x1
.globl D_80049047
D_80049047:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39847, 0x1
.globl D_80049048
D_80049048:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39848, 0x1
.globl D_80049049
D_80049049:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39849, 0x1
.globl D_8004904A
D_8004904A:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3984A, 0x1
.globl D_8004904B
D_8004904B:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3984B, 0x1
.globl clock_digits
clock_digits:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3984C, 0x10
.globl powers_of_ten
powers_of_ten:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3985C, 0x24
.globl main_menu_titles
main_menu_titles:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39880, 0xA8
.globl time_and_gil_labels
time_and_gil_labels:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39928, 0x18
.globl next_and_limit_labels
next_and_limit_labels:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39940, 0xC
.globl limit_level_text
limit_level_text:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3994C, 0xC
.globl main_menu_message
main_menu_message:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39958, 0x18
.globl level_up_text
level_up_text:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39970, 0xC
.globl fury_text
fury_text:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3997C, 0xC
.globl sadness_text
sadness_text:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39988, 0xC
.globl limit_learned_text
limit_learned_text:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39994, 0xC
.globl materia_born_text
materia_born_text:
    .incbin "orig/psx-jp/SLPS_010.57", 0x399A0, 0x34
.globl menu_message_colours
menu_message_colours:
    .incbin "orig/psx-jp/SLPS_010.57", 0x399D4, 0xC
.globl hp_signs
hp_signs:
    .incbin "orig/psx-jp/SLPS_010.57", 0x399E0, 0x8
.globl mp_signs
mp_signs:
    .incbin "orig/psx-jp/SLPS_010.57", 0x399E8, 0x8
.globl level_signs
level_signs:
    .incbin "orig/psx-jp/SLPS_010.57", 0x399F0, 0x8
.globl menu_screen_starts
menu_screen_starts:
    .word OpenMainMenu
    .incbin "orig/psx-jp/SLPS_010.57", 0x399FC, 0x50
.globl menu_screen_runs
menu_screen_runs:
    .word RunMainMenuScreen
    .incbin "orig/psx-jp/SLPS_010.57", 0x39A50, 0x50
.globl main_menu_line_screens
main_menu_line_screens:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39AA0, 0xC
.globl main_menu_line_kinds
main_menu_line_kinds:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39AAC, 0x14
.globl results_hand_take_all_y
results_hand_take_all_y:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39AC0, 0x1
.globl results_hand_items_y
results_hand_items_y:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39AC1, 0x1
.globl results_hand_leave_y
results_hand_leave_y:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39AC2, 0x2
.globl seconds_in_ten_hours
seconds_in_ten_hours:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39AC4, 0x4
.globl seconds_in_hour
seconds_in_hour:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39AC8, 0x4
.globl seconds_in_ten_minutes
seconds_in_ten_minutes:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39ACC, 0x4
.globl seconds_in_minute
seconds_in_minute:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39AD0, 0x4
.globl seconds_in_ten
seconds_in_ten:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39AD4, 0x4
.globl seconds_in_one
seconds_in_one:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39AD8, 0x4
.globl limit_gauge_colours
limit_gauge_colours:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39ADC, 0x1
.globl D_800492DD
D_800492DD:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39ADD, 0x1
.globl D_800492DE
D_800492DE:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39ADE, 0x4
.globl D_800492E2
D_800492E2:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39AE2, 0x1
.globl D_800492E3
D_800492E3:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39AE3, 0x1
.globl D_800492E4
D_800492E4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39AE4, 0x10
.globl materia_worth
materia_worth:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39AF4, 0x5C
.globl stored_level_characters
stored_level_characters:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39B50, 0x20
.globl materia_kind_colours
materia_kind_colours:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39B70, 0x8
.globl materia_type_kinds
materia_type_kinds:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39B78, 0x10
.globl driver_time_first
driver_time_first:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39B88, 0x4
.globl driver_time_second
driver_time_second:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39B8C, 0x4
.globl driver_time_third
driver_time_third:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39B90, 0x4
.globl driver_time_last
driver_time_last:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39B94, 0x4
.globl sound_command_table
sound_command_table:
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandSongPlay
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandSongPlayKeep
    .word CommandSongSwap
    .word CommandNothing
    .word CommandNothing
    .word CommandSongPlayFade
    .word CommandSongPlayKeepFade
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandEffectChannel1
    .word CommandEffectTwo
    .word CommandEffectThree
    .word CommandEffectFour
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandEffectChannel1
    .word CommandEffectChannel2
    .word CommandEffectChannel3
    .word CommandEffectChannel4
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandEffectMenu
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandEffectOfScripts
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
.globl D_800494A4
D_800494A4:
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandStereo
    .word CommandMono
    .word CommandSurround
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandMuteVoices
    .word CommandNothing
    .word CommandSongCondition
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
.globl D_80049600
D_80049600:
    .word CommandSongGoOn
.globl D_80049604
D_80049604:
    .word CommandSongPause
    .word CommandEffectsGoOn
    .word CommandEffectsPause
    .word CommandNothing
    .word CommandNothing
    .word CommandVolume1
    .word CommandVolume2
    .word CommandVolume3
    .word CommandVolume4
    .word CommandVolumeSlide1
    .word CommandVolumeSlide2
    .word CommandVolumeSlide3
    .word CommandVolumeSlide4
    .word CommandPan1
    .word CommandPan2
    .word CommandPan3
    .word CommandPan4
    .word CommandPanSlide1
    .word CommandPanSlide2
    .word CommandPanSlide3
    .word CommandPanSlide4
    .word CommandPitch1
    .word CommandPitch2
    .word CommandPitch3
    .word CommandPitch4
    .word CommandPitchSlide1
    .word CommandPitchSlide2
    .word CommandPitchSlide3
    .word CommandPitchSlide4
.globl track_order_table
track_order_table:
    .word CommandVolumeAll
    .word CommandVolumeSlideAll
    .word CommandPanAll
    .word CommandPanSlideAll
    .word CommandPitchAll
    .word CommandPitchSlideAll
    .word CommandNothing
    .word CommandNothing
    .word CommandSongVolume
    .word CommandSongVolumeSlide
    .word CommandSongVolumeFromTo
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandDiscVolume
    .word CommandDiscVolumeSlide
    .word CommandDiscVolumeFromTo
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
.globl D_800496D8
D_800496D8:
    .word CommandSongTempo
.globl D_800496DC
D_800496DC:
    .word CommandSongTempoSlide
.globl D_800496E0
D_800496E0:
    .word CommandSongTempoFromTo
    .word CommandNothing
    .word CommandSongPitch
    .word CommandSongPitchSlide
    .word CommandSongPitchFromTo
    .word CommandNothing
.globl order_sizes_to_note
order_sizes_to_note:
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandReverbBalance
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandReverbAmount
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandSongStop
    .word CommandEffectsStop
    .word CommandForgetSong
    .word CommandForgetBattleSong
    .word CommandEffectsPutAside
    .word CommandEffectsBringBack
    .word CommandNothing
    .word CommandNothing
    .word CommandStreamPlay
    .word CommandStreamPlayReverb
    .word CommandStreamStop
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .word CommandNothing
    .incbin "orig/psx-jp/SLPS_010.57", 0x39F98, 0x60
.globl order_sizes_to_end
order_sizes_to_end:
    .incbin "orig/psx-jp/SLPS_010.57", 0x39FF8, 0x100
    .word OrderEnd
    .word OrderInstrument
    .word OrderNextLength
    .word OrderInstrumentVolume
    .word OrderPitchSlide
    .word OrderOctave
    .word OrderOctaveUp
    .word OrderOctaveDown
    .word OrderVolume
    .word OrderVolumeSlide
    .word OrderPan
    .word OrderPanSlide
    .word OrderNoiseClock
    .word OrderAttackRate
    .word OrderDecayRate
    .word OrderSustainLevel
    .word OrderDecayAndSustain
    .word OrderSustainRate
    .word OrderReleaseRate
    .word OrderEnvelopeReset
    .word OrderVibratoOn
    .word OrderVibratoDepth
    .word OrderVibratoOff
    .word OrderAttackMode
    .word OrderTremoloOn
    .word OrderTremoloDepth
    .word OrderTremoloOff
    .word OrderSustainMode
    .word OrderPanSwingOn
    .word OrderPanSwingDepth
    .word OrderPanSwingOff
    .word OrderReleaseMode
    .word OrderTranspose
    .word OrderTransposeAdd
    .word OrderReverbOn
    .word OrderReverbOff
    .word OrderNoiseOn
    .word OrderNoiseOff
    .word OrderModulationOn
    .word OrderModulationOff
    .word OrderLoopStart
    .word OrderLoopEnd
    .word OrderLoopForever
    .word OrderEffectsOff
    .word OrderSlurOn
    .word OrderSlurOff
    .word OrderNoiseOnTimed
    .word OrderNoiseSwitchTimed
    .word OrderFullLengthOn
    .word OrderFullLengthOff
    .word OrderModulationOnTimed
    .word OrderModulationSwitchTimed
    .word OrderPitchFromLastOn
    .word OrderPitchFromLastOff
    .word OrderVolumeFromLastOn
    .word OrderVolumeFromLastOff
    .word OrderFineTune
    .word OrderFineTuneAdd
    .word OrderPortamentoOn
    .word OrderPortamentoOff
    .word OrderFixedLength
    .word OrderVibratoDepthSlide
    .word OrderTremoloDepthSlide
    .word OrderPanSwingDepthSlide
    .word OrderUnused
    .word OrderUnused
    .word OrderUnused
    .word OrderUnused
    .word OrderUnused
    .word OrderUnused
    .word OrderUnused
    .word OrderUnused
    .word OrderTempo
    .word OrderTempoSlide
    .word OrderReverbDepth
    .word OrderReverbDepthSlide
    .word OrderDrumsOn
    .word OrderDrumsOff
    .word OrderJump
    .word OrderJumpOnCondition
    .word OrderLoopJump
    .word OrderLoopLeave
    .word OrderInstrumentStreamed
    .word OrderMusicPause
    .word OrderOverlayOn
    .word OrderOverlayOff
    .word OrderBalance
    .word OrderBalanceSlide
    .word OrderAlternateOn
    .word OrderAlternateOff
    .word OrderUnused
    .word OrderUnused
    .word OrderUnused
    .word OrderBeat
    .word OrderMeasure
    .word OrderUnused
.globl note_lengths
note_lengths:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3A278, 0x18
.globl track_end_script
track_end_script:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3A290, 0x4
.globl pan_left
pan_left:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3A294, 0x80
.globl D_80049B14
D_80049B14:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3A314, 0x180
.globl pan_right
pan_right:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3A494, 0x10
.globl D_80049CA4
D_80049CA4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3A4A4, 0x778
.globl swing_waves
swing_waves:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3AC1C, 0x40
.globl silent_samples
silent_samples:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3AC5C, 0x20
.globl model_set
model_set:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3AC7C, 0x4
.globl script_random_step
script_random_step:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3AC80, 0x4
.globl disc_step_table
disc_step_table:
    .word DiscStepNothing
    .word DiscStepSeek
    .word DiscStepSeekWait
    .word DiscStepReadSeek
    .word DiscStepReadSeekWait
    .word DiscStepRead
    .word DiscStepReadWait
    .word DiscStepChange
.globl D_8004A4A4
D_8004A4A4:
    .word MovieStepPlay
    .word MovieStepWait
    .word DiscStepNothing
    .word DiscStepPackedSeek
    .word DiscStepPackedSeekWait
    .word DiscStepPackedRead
    .word DiscStepPackedReadWait
    .word DiscStepNothing
    .word DiscStepEnd
    .word DiscStepDone
    .word DiscStepNothing
    .word DiscStepStop
    .word DiscStepStopWait
.globl D_8004A4D8
D_8004A4D8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3ACD8, 0x4
.globl D_8004A4DC
D_8004A4DC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3ACDC, 0x4
.globl D_8004A4E0
D_8004A4E0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3ACE0, 0x4
.globl D_8004A4E4
D_8004A4E4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3ACE4, 0x4
.globl D_8004A4E8
D_8004A4E8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3ACE8, 0x4
.globl D_8004A4EC
D_8004A4EC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3ACEC, 0x8
.globl D_8004A4F4
D_8004A4F4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3ACF4, 0x4
.globl D_8004A4F8
D_8004A4F8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3ACF8, 0x2
.globl D_8004A4FA
D_8004A4FA:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3ACFA, 0x2
.globl D_8004A4FC
D_8004A4FC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3ACFC, 0x4
.globl D_8004A500
D_8004A500:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3AD00, 0x4
.globl D_8004A504
D_8004A504:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3AD04, 0x4
.globl D_8004A508
D_8004A508:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3AD08, 0x32
.globl D_8004A53A
D_8004A53A:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3AD3A, 0x2
.globl D_8004A53C
D_8004A53C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3AD3C, 0x400
.globl D_8004A93C
D_8004A93C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3B13C, 0x4
.globl D_8004A940
D_8004A940:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3B140, 0x4
.globl D_8004A944
D_8004A944:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3B144, 0x4
.globl D_8004A948
D_8004A948:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3B148, 0x4
.globl D_8004A94C
D_8004A94C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3B14C, 0x4
.globl D_8004A950
D_8004A950:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3B150, 0x4
.globl D_8004A954
D_8004A954:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3B154, 0x4
.globl D_8004A958
D_8004A958:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3B158, 0x4
.globl D_8004A95C
D_8004A95C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3B15C, 0x4
.globl D_8004A960
D_8004A960:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3B160, 0x4
.globl D_8004A964
D_8004A964:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3B164, 0x4
.globl D_8004A968
D_8004A968:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3B168, 0x4
.globl D_8004A96C
D_8004A96C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3B16C, 0x4
.globl D_8004A970
D_8004A970:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3B170, 0x4
.globl D_8004A974
D_8004A974:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3B174, 0x4
.globl D_8004A978
D_8004A978:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3B178, 0x4
.globl D_8004A97C
D_8004A97C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3B17C, 0x4
.globl D_8004A980
D_8004A980:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3B180, 0x4
.globl D_8004A984
D_8004A984:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3B184, 0x10
.globl D_8004A994
D_8004A994:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3B194, 0x4
.globl D_8004A998
D_8004A998:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3B198, 0x4
.globl D_8004A99C
D_8004A99C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3B19C, 0x4
.globl D_8004A9A0
D_8004A9A0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3B1A0, 0x4
.globl D_8004A9A4
D_8004A9A4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3B1A4, 0x4
.globl D_8004A9A8
D_8004A9A8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3B1A8, 0x4
.globl D_8004A9AC
D_8004A9AC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3B1AC, 0x50
.globl D_8004A9FC
D_8004A9FC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3B1FC, 0x2A8
.globl D_8004ACA4
D_8004ACA4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3B4A4, 0x804
.globl D_8004B4A8
D_8004B4A8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3BCA8, 0x10
.globl D_8004B4B8
D_8004B4B8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3BCB8, 0x194
.globl D_8004B64C
D_8004B64C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3BE4C, 0x18C
.globl D_8004B7D8
D_8004B7D8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3BFD8, 0xC
.globl D_8004B7E4
D_8004B7E4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3BFE4, 0x4
.globl D_8004B7E8
D_8004B7E8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3BFE8, 0x280
.globl D_8004BA68
D_8004BA68:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3C268, 0x31
.globl D_8004BA99
D_8004BA99:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3C299, 0x4F
.globl sin_cos_rows
sin_cos_rows:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3C2E8, 0x400
.globl D_8004BEE8
D_8004BEE8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3C6E8, 0x2
.globl D_8004BEEA
D_8004BEEA:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3C6EA, 0x37FE
.globl D_8004F6E8
D_8004F6E8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3FEE8, 0x2
.globl D_8004F6EA
D_8004F6EA:
    .incbin "orig/psx-jp/SLPS_010.57", 0x3FEEA, 0x3FE
.globl arctangents
arctangents:
    .incbin "orig/psx-jp/SLPS_010.57", 0x402E8, 0x804
.globl D_800502EC
D_800502EC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x40AEC, 0x4
.globl D_800502F0
D_800502F0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x40AF0, 0x4
.globl D_800502F4
D_800502F4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x40AF4, 0x4
.globl D_800502F8
D_800502F8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x40AF8, 0x4
.globl D_800502FC
D_800502FC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x40AFC, 0x2
.globl D_800502FE
D_800502FE:
    .incbin "orig/psx-jp/SLPS_010.57", 0x40AFE, 0x2
.globl D_80050300
D_80050300:
    .incbin "orig/psx-jp/SLPS_010.57", 0x40B00, 0x2C
.globl D_8005032C
D_8005032C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x40B2C, 0x2
.globl D_8005032E
D_8005032E:
    .incbin "orig/psx-jp/SLPS_010.57", 0x40B2E, 0x2
.globl D_80050330
D_80050330:
    .incbin "orig/psx-jp/SLPS_010.57", 0x40B30, 0x8
.globl D_80050338
D_80050338:
    .incbin "orig/psx-jp/SLPS_010.57", 0x40B38, 0x1034
    .word setIntr
    .word startIntr
    .word stopIntr
    .incbin "orig/psx-jp/SLPS_010.57", 0x41B78, 0x4
    .word restartIntr
    .word D_800502FC
.globl D_80051384
D_80051384:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41B84, 0x4
.globl D_80051388
D_80051388:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41B88, 0x4
.globl D_8005138C
D_8005138C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41B8C, 0x4
.globl D_80051390
D_80051390:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41B90, 0x4
.globl D_80051394
D_80051394:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41B94, 0x4
.globl D_80051398
D_80051398:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41B98, 0x20
.globl D_800513B8
D_800513B8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41BB8, 0x4
.globl D_800513BC
D_800513BC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41BBC, 0x4
.globl D_800513C0
D_800513C0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41BC0, 0x4
.globl D_800513C4
D_800513C4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41BC4, 0x20
.globl D_800513E4
D_800513E4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41BE4, 0x14
.globl D_800513F8
D_800513F8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41BF8, 0x80
.globl D_80051478
D_80051478:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41C78, 0x4
.globl D_8005147C
D_8005147C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41C7C, 0x8
.globl D_80051484
D_80051484:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41C84, 0x4
.globl D_80051488
D_80051488:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41C88, 0x4
.globl D_8005148C
D_8005148C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41C8C, 0x4
.globl D_80051490
D_80051490:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41C90, 0x4
.globl D_80051494
D_80051494:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41C94, 0x4
.globl D_80051498
D_80051498:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41C98, 0x1
.globl D_80051499
D_80051499:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41C99, 0x3
.globl D_8005149C
D_8005149C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41C9C, 0x80
.globl D_8005151C
D_8005151C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41D1C, 0x20
.globl D_8005153C
D_8005153C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41D3C, 0x80
.globl D_800515BC
D_800515BC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41DBC, 0x80
.globl D_8005163C
D_8005163C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41E3C, 0x80
.globl D_800516BC
D_800516BC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41EBC, 0x64
.globl D_80051720
D_80051720:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41F20, 0x1C
.globl D_8005173C
D_8005173C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41F3C, 0x4
.globl D_80051740
D_80051740:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41F40, 0x4
.globl D_80051744
D_80051744:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41F44, 0x4
.globl D_80051748
D_80051748:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41F48, 0x4
.globl D_8005174C
D_8005174C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41F4C, 0x4
.globl D_80051750
D_80051750:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41F50, 0x4
.globl D_80051754
D_80051754:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41F54, 0x1
.globl D_80051755
D_80051755:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41F55, 0x1
.globl D_80051756
D_80051756:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41F56, 0x2
.globl D_80051758
D_80051758:
    .word D_80051754
    .word D_8006DF88
    .word D_80051499
    .word D_80051488
    .word D_80051494
    .incbin "orig/psx-jp/SLPS_010.57", 0x41F6C, 0x4
.globl D_80051770
D_80051770:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41F70, 0x4
.globl D_80051774
D_80051774:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41F74, 0x4
.globl D_80051778
D_80051778:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41F78, 0x4
.globl D_8005177C
D_8005177C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41F7C, 0x4
.globl D_80051780
D_80051780:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41F80, 0x4
.globl D_80051784
D_80051784:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41F84, 0x4
.globl D_80051788
D_80051788:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41F88, 0x14
.globl D_8005179C
D_8005179C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41F9C, 0xC
.globl D_800517A8
D_800517A8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x41FA8, 0x64
.globl D_8005180C
D_8005180C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x4200C, 0x8
.globl D_80051814
D_80051814:
    .incbin "orig/psx-jp/SLPS_010.57", 0x42014, 0x4
.globl D_80051818
D_80051818:
    .incbin "orig/psx-jp/SLPS_010.57", 0x42018, 0x4
.globl D_8005181C
D_8005181C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x4201C, 0x4
.globl D_80051820
D_80051820:
    .incbin "orig/psx-jp/SLPS_010.57", 0x42020, 0x4
.globl D_80051824
D_80051824:
    .incbin "orig/psx-jp/SLPS_010.57", 0x42024, 0x4
.globl D_80051828
D_80051828:
    .incbin "orig/psx-jp/SLPS_010.57", 0x42028, 0x4
.globl D_8005182C
D_8005182C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x4202C, 0x10
.globl D_8005183C
D_8005183C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x4203C, 0x18
.globl D_80051854
D_80051854:
    .incbin "orig/psx-jp/SLPS_010.57", 0x42054, 0x18
.globl D_8005186C
D_8005186C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x4206C, 0x4
.globl D_80051870
D_80051870:
    .incbin "orig/psx-jp/SLPS_010.57", 0x42070, 0x4
.globl D_80051874
D_80051874:
    .incbin "orig/psx-jp/SLPS_010.57", 0x42074, 0x4
.globl D_80051878
D_80051878:
    .incbin "orig/psx-jp/SLPS_010.57", 0x42078, 0x4
.globl D_8005187C
D_8005187C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x4207C, 0x4
.globl D_80051880
D_80051880:
    .incbin "orig/psx-jp/SLPS_010.57", 0x42080, 0x4
.globl D_80051884
D_80051884:
    .incbin "orig/psx-jp/SLPS_010.57", 0x42084, 0x4
.globl D_80051888
D_80051888:
    .incbin "orig/psx-jp/SLPS_010.57", 0x42088, 0x4
.globl D_8005188C
D_8005188C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x4208C, 0x4
.globl D_80051890
D_80051890:
    .incbin "orig/psx-jp/SLPS_010.57", 0x42090, 0x4
.globl D_80051894
D_80051894:
    .incbin "orig/psx-jp/SLPS_010.57", 0x42094, 0x4
.globl D_80051898
D_80051898:
    .incbin "orig/psx-jp/SLPS_010.57", 0x42098, 0x4
.globl D_8005189C
D_8005189C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x4209C, 0x4
.globl D_800518A0
D_800518A0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x420A0, 0x40
.globl D_800518E0
D_800518E0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x420E0, 0x40
.globl D_80051920
D_80051920:
    .incbin "orig/psx-jp/SLPS_010.57", 0x42120, 0x4
.globl D_80051924
D_80051924:
    .incbin "orig/psx-jp/SLPS_010.57", 0x42124, 0x80
.globl D_800519A4
D_800519A4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x421A4, 0x4
.globl D_800519A8
D_800519A8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x421A8, 0x4
.globl D_800519AC
D_800519AC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x421AC, 0x4
.globl D_800519B0
D_800519B0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x421B0, 0x4
.globl D_800519B4
D_800519B4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x421B4, 0x4
.globl D_800519B8
D_800519B8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x421B8, 0x1C
.globl D_800519D4
D_800519D4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x421D4, 0x4
.globl D_800519D8
D_800519D8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x421D8, 0x4
.globl D_800519DC
D_800519DC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x421DC, 0x804
.globl D_800521E0
D_800521E0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x429E0, 0x10000
.globl D_800621E0
D_800621E0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x529E0, 0x800
.globl D_800629E0
D_800629E0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x531E0, 0x4
.globl D_800629E4
D_800629E4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x531E4, 0x4
.globl D_800629E8
D_800629E8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x531E8, 0x10
.globl D_800629F8
D_800629F8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x531F8, 0xC
.globl D_80062A04
D_80062A04:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53204, 0x4
.globl D_80062A08
D_80062A08:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53208, 0x4
    .word _addque
    .word _addque2
    .word _clr
    .word _ctl
    .word _cwb
    .word _cwc
    .word _drs
    .word _dws
    .word _exeque
    .word _getctl
    .word _otc
    .word _param
    .word _reset
    .word _status
    .word _sync
.globl D_80062A48
D_80062A48:
    .word D_80062A08
.globl D_80062A4C
D_80062A4C:
    .word printf
.globl D_80062A50
D_80062A50:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53250, 0x1
.globl D_80062A51
D_80062A51:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53251, 0x1
.globl D_80062A52
D_80062A52:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53252, 0x1
.globl D_80062A53
D_80062A53:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53253, 0x1
.globl D_80062A54
D_80062A54:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53254, 0x2
.globl D_80062A56
D_80062A56:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53256, 0x2
.globl D_80062A58
D_80062A58:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53258, 0x4
.globl D_80062A5C
D_80062A5C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5325C, 0x4
.globl D_80062A60
D_80062A60:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53260, 0x5C
.globl D_80062ABC
D_80062ABC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x532BC, 0x4
.globl D_80062AC0
D_80062AC0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x532C0, 0x4
.globl D_80062AC4
D_80062AC4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x532C4, 0x4
.globl D_80062AC8
D_80062AC8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x532C8, 0x4
.globl D_80062ACC
D_80062ACC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x532CC, 0x4
.globl D_80062AD0
D_80062AD0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x532D0, 0x14
.globl D_80062AE4
D_80062AE4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x532E4, 0x1C
.globl D_80062B00
D_80062B00:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53300, 0x4
.globl D_80062B04
D_80062B04:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53304, 0x4
.globl D_80062B08
D_80062B08:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53308, 0x4
.globl D_80062B0C
D_80062B0C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5330C, 0x14
.globl D_80062B20
D_80062B20:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53320, 0x4
.globl D_80062B24
D_80062B24:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53324, 0x4
.globl D_80062B28
D_80062B28:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53328, 0x4
.globl D_80062B2C
D_80062B2C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5332C, 0x4
.globl D_80062B30
D_80062B30:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53330, 0x4
.globl D_80062B34
D_80062B34:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53334, 0x4
.globl D_80062B38
D_80062B38:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53338, 0x4
.globl D_80062B3C
D_80062B3C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5333C, 0x4
.globl D_80062B40
D_80062B40:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53340, 0x4
.globl D_80062B44
D_80062B44:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53344, 0x4
.globl D_80062B48
D_80062B48:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53348, 0x4
.globl D_80062B4C
D_80062B4C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5334C, 0x8
.globl D_80062B54
D_80062B54:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53354, 0x4
.globl D_80062B58
D_80062B58:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53358, 0x4
.globl D_80062B5C
D_80062B5C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5335C, 0x4
.globl D_80062B60
D_80062B60:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53360, 0x4
.globl D_80062B64
D_80062B64:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53364, 0x4
.globl D_80062B68
D_80062B68:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53368, 0x4
.globl D_80062B6C
D_80062B6C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5336C, 0x4
.globl D_80062B70
D_80062B70:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53370, 0x4
.globl D_80062B74
D_80062B74:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53374, 0x4
.globl D_80062B78
D_80062B78:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53378, 0x4
.globl D_80062B7C
D_80062B7C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5337C, 0x4
.globl D_80062B80
D_80062B80:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53380, 0x4
.globl stack_size
stack_size:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53384, 0x10
.globl swirl_copy_area
swirl_copy_area:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53394, 0x8
.globl random_word_count
random_word_count:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5339C, 0x4
.globl no_text
no_text:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533A0, 0x4
.globl inflate_memory_used
inflate_memory_used:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533A4, 0x4
.globl inflate_length_bits
inflate_length_bits:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533A8, 0x4
.globl inflate_distance_bits
inflate_distance_bits:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533AC, 0x4
.globl menu_pad_repeating
menu_pad_repeating:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533B0, 0x2
.globl menu_pad2_repeating
menu_pad2_repeating:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533B2, 0x2
.globl menu_pad_wait
menu_pad_wait:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533B4, 0x2
.globl menu_pad2_wait
menu_pad2_wait:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533B6, 0x2
.globl battle_pad_repeating
battle_pad_repeating:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533B8, 0x2
.globl battle_pad2_repeating
battle_pad2_repeating:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533BA, 0x2
.globl battle_pad_wait
battle_pad_wait:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533BC, 0x2
.globl battle_pad2_wait
battle_pad2_wait:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533BE, 0x2
.globl pads_started
pads_started:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533C0, 0x1
.globl button_script_text_open
button_script_text_open:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533C1, 0x1
.globl button_script_text_x
button_script_text_x:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533C2, 0x2
.globl button_script_text_y
button_script_text_y:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533C4, 0x4
.globl heldButtons
heldButtons:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533C8, 0x2
.globl menu_pad_before
menu_pad_before:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533CA, 0x2
.globl menu_pad_pressed
menu_pad_pressed:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533CC, 0x2
.globl menu_pad_repeated
menu_pad_repeated:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533CE, 0x2
.globl menu_pad2_held
menu_pad2_held:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533D0, 0x2
.globl menu_pad2_before
menu_pad2_before:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533D2, 0x2
.globl menu_pad2_pressed
menu_pad2_pressed:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533D4, 0x2
.globl menu_pad2_repeated
menu_pad2_repeated:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533D6, 0x2
.globl battle_pad_held
battle_pad_held:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533D8, 0x2
.globl battle_pad_before
battle_pad_before:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533DA, 0x2
.globl battle_pad_pressed
battle_pad_pressed:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533DC, 0x2
.globl battle_pad_repeated
battle_pad_repeated:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533DE, 0x2
.globl battle_pad2_held
battle_pad2_held:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533E0, 0x2
.globl battle_pad2_before
battle_pad2_before:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533E2, 0x2
.globl battle_pad2_pressed
battle_pad2_pressed:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533E4, 0x2
.globl battle_pad2_repeated
battle_pad2_repeated:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533E6, 0x2
.globl battle_paused
battle_paused:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533E8, 0x1
.globl isBattlePaused
isBattlePaused:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533E9, 0x3
.globl materia_menu_is_open
materia_menu_is_open:
    .incbin "orig/psx-jp/SLPS_010.57", 0x533EC, 0x18
.globl window_text_colour
window_text_colour:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53404, 0x2
.globl window_text_blinks
window_text_blinks:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53406, 0x2
.globl window_text_rainbow
window_text_rainbow:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53408, 0x2
.globl window_frame_count
window_frame_count:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5340A, 0x2
.globl window_letters_left
window_letters_left:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5340C, 0x4
.globl window_text_see_through
window_text_see_through:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53410, 0x4
.globl window_text_equal_width
window_text_equal_width:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53414, 0x4
.globl window_ground_see_through
window_ground_see_through:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53418, 0x4
.globl card_events_open
card_events_open:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5341C, 0x4
.globl last_menu_screen
last_menu_screen:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53420, 0x4
.globl menu_screen
menu_screen:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53424, 0x4
.globl results_state
results_state:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53428, 0x2
.globl results_counting
results_counting:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5342A, 0x1
.globl menu_message_state
menu_message_state:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5342B, 0x1
.globl menu_message_text_colour
menu_message_text_colour:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5342C, 0x4
.globl menu_message_time
menu_message_time:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53430, 0x4
.globl menu_message_has_place
menu_message_has_place:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53434, 0x1
.globl menu_message_step
menu_message_step:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53435, 0x1
.globl menu_message_x
menu_message_x:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53436, 0x2
.globl menu_message_y
menu_message_y:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53438, 0x4
.globl menu_program_place
menu_program_place:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5343C, 0x4
.globl menu_title_height
menu_title_height:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53440, 0x8
.globl menu_transition
menu_transition:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53448, 0x4
.globl most_letters
most_letters:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5344C, 0x1
.globl menu_draw_flag
menu_draw_flag:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5344D, 0x3
.globl driver_timer_event
driver_timer_event:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53450, 0x4
.globl driver_time_sum
driver_time_sum:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53454, 0x4
.globl samples_under_way
samples_under_way:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53458, 0x2
.globl driver_tick_count
driver_tick_count:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5345A, 0x2
.globl cleared_memory
cleared_memory:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5345C, 0x4
.globl random_places
random_places:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53460, 0x8
.globl random_place
random_place:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53468, 0x4
.globl text_section_count
text_section_count:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5346C, 0x4
.globl text_memory_used
text_memory_used:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53470, 0x4
.globl experience_count_steps
experience_count_steps:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53474, 0x4
.globl experience_count_done
experience_count_done:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53478, 0x4
.globl experience_hidden_levels
experience_hidden_levels:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5347C, 0x4
.globl archive_next
archive_next:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53480, 0x4
.globl inflate_written
inflate_written:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53484, 0x4
.globl inflate_read
inflate_read:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53488, 0x4
.globl inflate_source
inflate_source:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5348C, 0x4
.globl inflate_target
inflate_target:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53490, 0x4
.globl inflate_memory
inflate_memory:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53494, 0x4
.globl inflate_bits
inflate_bits:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53498, 0x4
.globl inflate_bit_count
inflate_bit_count:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5349C, 0x4
.globl inflate_table_entries
inflate_table_entries:
    .incbin "orig/psx-jp/SLPS_010.57", 0x534A0, 0x3
.globl D_80062CA3
D_80062CA3:
    .incbin "orig/psx-jp/SLPS_010.57", 0x534A3, 0x1
.globl support_level_values
support_level_values:
    .incbin "orig/psx-jp/SLPS_010.57", 0x534A4, 0x8
.globl preemptive_at_top_level
preemptive_at_top_level:
    .incbin "orig/psx-jp/SLPS_010.57", 0x534AC, 0x4
.globl member_stats
member_stats:
    .incbin "orig/psx-jp/SLPS_010.57", 0x534B0, 0x4
.globl new_command_count
new_command_count:
    .incbin "orig/psx-jp/SLPS_010.57", 0x534B4, 0x4
.globl new_spell_count
new_spell_count:
    .incbin "orig/psx-jp/SLPS_010.57", 0x534B8, 0x4
.globl materia_party_bonuses
materia_party_bonuses:
    .incbin "orig/psx-jp/SLPS_010.57", 0x534BC, 0x2
.globl D_80062CBE
D_80062CBE:
    .incbin "orig/psx-jp/SLPS_010.57", 0x534BE, 0x2
.globl D_80062CC0
D_80062CC0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x534C0, 0x2
.globl D_80062CC2
D_80062CC2:
    .incbin "orig/psx-jp/SLPS_010.57", 0x534C2, 0x2
.globl materia_encounter_less
materia_encounter_less:
    .incbin "orig/psx-jp/SLPS_010.57", 0x534C4, 0x4
.globl support_link_bit
support_link_bit:
    .incbin "orig/psx-jp/SLPS_010.57", 0x534C8, 0x4
.globl menu_command_count
menu_command_count:
    .incbin "orig/psx-jp/SLPS_010.57", 0x534CC, 0x4
.globl reaction_count
reaction_count:
    .incbin "orig/psx-jp/SLPS_010.57", 0x534D0, 0x4
.globl reaction_event
reaction_event:
    .incbin "orig/psx-jp/SLPS_010.57", 0x534D4, 0x4
.globl reaction_event_step
reaction_event_step:
    .incbin "orig/psx-jp/SLPS_010.57", 0x534D8, 0x4
.globl magic_command_state
magic_command_state:
    .incbin "orig/psx-jp/SLPS_010.57", 0x534DC, 0x4
.globl summon_command_state
summon_command_state:
    .incbin "orig/psx-jp/SLPS_010.57", 0x534E0, 0x4
.globl button_script_wait
button_script_wait:
    .incbin "orig/psx-jp/SLPS_010.57", 0x534E4, 0x8
.globl button_script
button_script:
    .incbin "orig/psx-jp/SLPS_010.57", 0x534EC, 0x4
.globl items_were_won
items_were_won:
    .incbin "orig/psx-jp/SLPS_010.57", 0x534F0, 0x4
.globl menu_picture_draw_list
menu_picture_draw_list:
    .incbin "orig/psx-jp/SLPS_010.57", 0x534F4, 0x4
.globl menu_slide
menu_slide:
    .incbin "orig/psx-jp/SLPS_010.57", 0x534F8, 0x4
.globl results_shade
results_shade:
    .incbin "orig/psx-jp/SLPS_010.57", 0x534FC, 0x4
.globl results_first_picture_done
results_first_picture_done:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53500, 0x4
.globl results_exp_left
results_exp_left:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53504, 0x4
.globl menu_message_text
menu_message_text:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53508, 0x4
.globl new_materia_count
new_materia_count:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5350C, 0x4
.globl new_materia_shown
new_materia_shown:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53510, 0x4
.globl new_materia_next
new_materia_next:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53514, 0x4
.globl new_materia_time
new_materia_time:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53518, 0x4
.globl title_return_step
title_return_step:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5351C, 0x4
.globl disc_volume_sides
disc_volume_sides:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53520, 0x1
.globl D_80062D21
D_80062D21:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53521, 0x1
.globl D_80062D22
D_80062D22:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53522, 0x1
.globl D_80062D23
D_80062D23:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53523, 0x1
.globl packed_sector
packed_sector:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53524, 0x4
.globl seek_errors
seek_errors:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53528, 0x4
.globl movie_file
movie_file:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5352C, 0x4
.globl movie_colours_now
movie_colours_now:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53530, 0x4
.globl movie_colours_next
movie_colours_next:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53534, 0x4
.globl movie_colours_change
movie_colours_change:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53538, 0x4
.globl movie_sound_fades
movie_sound_fades:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5353C, 0x4
.globl movie_file_frame
movie_file_frame:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53540, 0x4
.globl movie_last_frame
movie_last_frame:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53544, 0x4
.globl movie_strips_done
movie_strips_done:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53548, 0x4
.globl D_80062D4C
D_80062D4C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5354C, 0x10
.globl D_80062D5C
D_80062D5C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5355C, 0x4
.globl D_80062D60
D_80062D60:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53560, 0xC
.globl D_80062D6C
D_80062D6C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5356C, 0x10
.globl stream_voices
stream_voices:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5357C, 0x4
.globl second_music_runs
second_music_runs:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53580, 0x4
.globl stream_loop_size
stream_loop_size:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53584, 0x4
.globl last_menu_title
last_menu_title:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53588, 0x4
.globl materia_ap_missing
materia_ap_missing:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5358C, 0x4
.globl battle_error
battle_error:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53590, 0x4
.globl gil_bonus
gil_bonus:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53594, 0x1
.globl encounter_rate
encounter_rate:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53595, 0x1
.globl chocobo_bonus
chocobo_bonus:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53596, 0x1
.globl preemptive_bonus
preemptive_bonus:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53597, 0x1
.globl movie_frame_head
movie_frame_head:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53598, 0x4
.globl stream_flags
stream_flags:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5359C, 0x2
.globl D_80062D9E
D_80062D9E:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5359E, 0x2
.globl menu_transition_step
menu_transition_step:
    .incbin "orig/psx-jp/SLPS_010.57", 0x535A0, 0x4
.globl next_packet
next_packet:
    .incbin "orig/psx-jp/SLPS_010.57", 0x535A4, 0x4
.globl music_pitch_step
music_pitch_step:
    .incbin "orig/psx-jp/SLPS_010.57", 0x535A8, 0x4
.globl music_volume_step
music_volume_step:
    .incbin "orig/psx-jp/SLPS_010.57", 0x535AC, 0x4
.globl music_tempo_step
music_tempo_step:
    .incbin "orig/psx-jp/SLPS_010.57", 0x535B0, 0x4
.globl raised_materia
raised_materia:
    .incbin "orig/psx-jp/SLPS_010.57", 0x535B4, 0x8
.globl used_save_files
used_save_files:
    .incbin "orig/psx-jp/SLPS_010.57", 0x535BC, 0x4
.globl music_pitch_time
music_pitch_time:
    .incbin "orig/psx-jp/SLPS_010.57", 0x535C0, 0x4
.globl music_volume_time
music_volume_time:
    .incbin "orig/psx-jp/SLPS_010.57", 0x535C4, 0x4
.globl music_tempo_time
music_tempo_time:
    .incbin "orig/psx-jp/SLPS_010.57", 0x535C8, 0x4
.globl visible_menu_items
visible_menu_items:
    .incbin "orig/psx-jp/SLPS_010.57", 0x535CC, 0x4
.globl locked_menu_items
locked_menu_items:
    .incbin "orig/psx-jp/SLPS_010.57", 0x535D0, 0x4
.globl currentBattleFormation
currentBattleFormation:
    .incbin "orig/psx-jp/SLPS_010.57", 0x535D4, 0x4
.globl menu_picture
menu_picture:
    .incbin "orig/psx-jp/SLPS_010.57", 0x535D8, 0x4
.globl music_volume
music_volume:
    .incbin "orig/psx-jp/SLPS_010.57", 0x535DC, 0x2
.globl D_80062DDE
D_80062DDE:
    .incbin "orig/psx-jp/SLPS_010.57", 0x535DE, 0x2
.globl shown_scene_area
shown_scene_area:
    .incbin "orig/psx-jp/SLPS_010.57", 0x535E0, 0x4
.globl battle_error_text_time
battle_error_text_time:
    .incbin "orig/psx-jp/SLPS_010.57", 0x535E4, 0x4
.globl main_menu_cursor
main_menu_cursor:
    .incbin "orig/psx-jp/SLPS_010.57", 0x535E8, 0x4
.globl shown_display
shown_display:
    .incbin "orig/psx-jp/SLPS_010.57", 0x535EC, 0x4
.globl second_music_voices
second_music_voices:
    .incbin "orig/psx-jp/SLPS_010.57", 0x535F0, 0x4
.globl menu_member
menu_member:
    .incbin "orig/psx-jp/SLPS_010.57", 0x535F4, 0x4
.globl reverb_balance
reverb_balance:
    .incbin "orig/psx-jp/SLPS_010.57", 0x535F8, 0x4
.globl effect_offsets
effect_offsets:
    .incbin "orig/psx-jp/SLPS_010.57", 0x535FC, 0x4
.globl driver_last_frame
driver_last_frame:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53600, 0x4
.globl materia_info
materia_info:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53604, 0x4
.globl order_member_picked
order_member_picked:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53608, 0x4
.globl effect_scripts
effect_scripts:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5360C, 0x4
.globl multiPartyBattleFlags
multiPartyBattleFlags:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53610, 0x4
.globl movie_kept_head_pointer
movie_kept_head_pointer:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53614, 0x4
.globl sound_queue_locked
sound_queue_locked:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53618, 0x4
.globl party_limits_stale
party_limits_stale:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5361C, 0x4
.globl menu_title
menu_title:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53620, 0x4
.globl results_done
results_done:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53624, 0x4
.globl window_text_lines
window_text_lines:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53628, 0x4
.globl button_script_running
button_script_running:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5362C, 0x4
.globl materia_menu_allowed
materia_menu_allowed:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53630, 0x8
.globl stream_volume
stream_volume:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53638, 0x4
.globl stream_pan
stream_pan:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5363C, 0x4
.globl disc_volume_step
disc_volume_step:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53640, 0x4
.globl reverb_amount
reverb_amount:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53644, 0x4
.globl materia_level_count
materia_level_count:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53648, 0x4
.globl main_menu_state
main_menu_state:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5364C, 0x4
.globl movie_from_memory
movie_from_memory:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53650, 0x4
.globl menu_draw_list
menu_draw_list:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53654, 0x4
.globl music_fade_ticks
music_fade_ticks:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53658, 0x4
.globl disc_volume_time
disc_volume_time:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5365C, 0x8
.globl disc_volume
disc_volume:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53664, 0x2
.globl D_80062E66
D_80062E66:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53666, 0x2
.globl muted_voices
muted_voices:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53668, 0x4
.globl battle_picture_changed
battle_picture_changed:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5366C, 0x4
.globl stream_data
stream_data:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53670, 0x4
.globl movie_from_memory_too
movie_from_memory_too:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53674, 0x4
.globl music_pitch_change
music_pitch_change:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53678, 0x2
.globl D_80062E7A
D_80062E7A:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5367A, 0x2
.globl music_tempo_change
music_tempo_change:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5367C, 0x2
.globl D_80062E7E
D_80062E7E:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5367E, 0x2
.globl results_picture_count
results_picture_count:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53680, 0x4
.globl window_letters_read
window_letters_read:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53684, 0x4
.globl menu_slide_speed
menu_slide_speed:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53688, 0x4
.globl sound_driver_flags
sound_driver_flags:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5368C, 0x4
.globl materia_effect_kind
materia_effect_kind:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53690, 0x4
.globl stream_loop_data
stream_loop_data:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53694, 0x4
.globl stream_left
stream_left:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53698, 0x4
.globl kept_packet_place
kept_packet_place:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5369C, 0x4
.globl kept_draw_list
kept_draw_list:
    .incbin "orig/psx-jp/SLPS_010.57", 0x536A0, 0x4
.globl sound_queue_count
sound_queue_count:
    .incbin "orig/psx-jp/SLPS_010.57", 0x536A4, 0x4
.globl currentAttack
currentAttack:
    .incbin "orig/psx-jp/SLPS_010.57", 0x536A8, 0x4
.globl results_shade_speed
results_shade_speed:
    .incbin "orig/psx-jp/SLPS_010.57", 0x536AC, 0x4
.globl order_picked_member
order_picked_member:
    .incbin "orig/psx-jp/SLPS_010.57", 0x536B0, 0x4
.globl materia_info_only
materia_info_only:
    .incbin "orig/psx-jp/SLPS_010.57", 0x536B4, 0x4
.globl materia_menu_visible
materia_menu_visible:
    .incbin "orig/psx-jp/SLPS_010.57", 0x536B8, 0x4
.globl swirl_matrix
swirl_matrix:
    .incbin "orig/psx-jp/SLPS_010.57", 0x536BC, 0x20
.globl letter_width_table
letter_width_table:
    .incbin "orig/psx-jp/SLPS_010.57", 0x536DC, 0x518
.globl unpacked_text
unpacked_text:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53BF4, 0x100
.globl enemy_name_text
enemy_name_text:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53CF4, 0x30
.globl text_memory
text_memory:
    .incbin "orig/psx-jp/SLPS_010.57", 0x53D24, 0x5DEC
.globl D_80069310
D_80069310:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59B10, 0x10
.globl D_80069320
D_80069320:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59B20, 0x4
.globl text_sections
text_sections:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59B24, 0xC
.globl D_80069330
D_80069330:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59B30, 0x18
.globl summon_uses
summon_uses:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59B48, 0xF
.globl D_80069357
D_80069357:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59B57, 0x1
.globl summon_quadra_times
summon_quadra_times:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59B58, 0x10
.globl summon_quadra_uses
summon_quadra_uses:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59B68, 0x10
.globl stat_percents
stat_percents:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59B78, 0x2
.globl D_8006937A
D_8006937A:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59B7A, 0x2
.globl D_8006937C
D_8006937C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59B7C, 0x2
.globl D_8006937E
D_8006937E:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59B7E, 0x2
.globl D_80069380
D_80069380:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59B80, 0x2
.globl D_80069382
D_80069382:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59B82, 0x2
.globl D_80069384
D_80069384:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59B84, 0x2
.globl D_80069386
D_80069386:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59B86, 0x2
.globl D_80069388
D_80069388:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59B88, 0x2
.globl D_8006938A
D_8006938A:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59B8A, 0x2
.globl D_8006938C
D_8006938C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59B8C, 0x2
.globl D_8006938E
D_8006938E:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59B8E, 0x2
.globl stat_changes
stat_changes:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59B90, 0x2
.globl D_80069392
D_80069392:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59B92, 0x2
.globl D_80069394
D_80069394:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59B94, 0x2
.globl D_80069396
D_80069396:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59B96, 0x2
.globl D_80069398
D_80069398:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59B98, 0x2
.globl D_8006939A
D_8006939A:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59B9A, 0x2
.globl new_commands
new_commands:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59B9C, 0x1
.globl D_8006939D
D_8006939D:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59B9D, 0x1
.globl D_8006939E
D_8006939E:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59B9E, 0x2E
.globl bonuses_before_materia
bonuses_before_materia:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59BCC, 0x2
.globl D_800693CE
D_800693CE:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59BCE, 0x2
.globl stats_before_materia
stats_before_materia:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59BD0, 0x2
.globl D_800693D2
D_800693D2:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59BD2, 0x2
.globl D_800693D4
D_800693D4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59BD4, 0x2
.globl D_800693D6
D_800693D6:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59BD6, 0x2
.globl D_800693D8
D_800693D8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59BD8, 0x2
.globl D_800693DA
D_800693DA:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59BDA, 0x2
.globl equipment_strengths
equipment_strengths:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59BDC, 0x2
.globl D_800693DE
D_800693DE:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59BDE, 0x2
.globl D_800693E0
D_800693E0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59BE0, 0x2
.globl D_800693E2
D_800693E2:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59BE2, 0x2
.globl D_800693E4
D_800693E4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59BE4, 0x2
.globl D_800693E6
D_800693E6:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59BE6, 0x2
.globl new_spells
new_spells:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59BE8, 0x1
.globl D_800693E9
D_800693E9:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59BE9, 0x1
.globl D_800693EA
D_800693EA:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59BEA, 0x1
.globl D_800693EB
D_800693EB:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59BEB, 0x1
.globl D_800693EC
D_800693EC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59BEC, 0x114
.globl worn_materia
worn_materia:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59D00, 0x20
.globl D_80069520
D_80069520:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59D20, 0x20
.globl pad_buffers
pad_buffers:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59D40, 0x1
.globl D_80069541
D_80069541:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59D41, 0x1
.globl D_80069542
D_80069542:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59D42, 0x1
.globl D_80069543
D_80069543:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59D43, 0x1F
.globl D_80069562
D_80069562:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59D62, 0x1
.globl D_80069563
D_80069563:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59D63, 0x1
.globl D_80069564
D_80069564:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59D64, 0x1
.globl D_80069565
D_80069565:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59D65, 0x1F
.globl kept_window_colours
kept_window_colours:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59D84, 0xC
.globl shade_tiles
shade_tiles:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59D90, 0x50
.globl results_draw_lists
results_draw_lists:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59DE0, 0xA0
.globl results_cursor
results_cursor:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59E80, 0x2
.globl D_80069682
D_80069682:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59E82, 0x2
.globl D_80069684
D_80069684:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59E84, 0x2
.globl D_80069686
D_80069686:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59E86, 0x2
.globl D_80069688
D_80069688:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59E88, 0x2
.globl D_8006968A
D_8006968A:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59E8A, 0x1
.globl D_8006968B
D_8006968B:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59E8B, 0x1
.globl D_8006968C
D_8006968C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59E8C, 0x1
.globl D_8006968D
D_8006968D:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59E8D, 0x1
.globl D_8006968E
D_8006968E:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59E8E, 0x1
.globl D_8006968F
D_8006968F:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59E8F, 0x1
.globl D_80069690
D_80069690:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59E90, 0x1
.globl D_80069691
D_80069691:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59E91, 0x3
.globl new_materia
new_materia:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59E94, 0x30
.globl results_news_shown
results_news_shown:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59EC4, 0x1
.globl D_800696C5
D_800696C5:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59EC5, 0x1
.globl D_800696C6
D_800696C6:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59EC6, 0x1
.globl D_800696C7
D_800696C7:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59EC7, 0x1
.globl D_800696C8
D_800696C8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59EC8, 0x1
.globl D_800696C9
D_800696C9:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59EC9, 0xF
.globl main_menu_draw_lists
main_menu_draw_lists:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59ED8, 0xA0
.globl packed_part
packed_part:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59F78, 0x7
.globl D_8006977F
D_8006977F:
    .incbin "orig/psx-jp/SLPS_010.57", 0x59F7F, 0x47F9
.globl disc_last_look
disc_last_look:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5E778, 0x4
.globl disc_wait_count
disc_wait_count:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5E77C, 0x4
.globl packed_part_sectors
packed_part_sectors:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5E780, 0x4
.globl D_8006DF84
D_8006DF84:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5E784, 0x4
.globl D_8006DF88
D_8006DF88:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5E788, 0x8
.globl D_8006DF90
D_8006DF90:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5E790, 0x8
.globl D_8006DF98
D_8006DF98:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5E798, 0x8
.globl D_8006DFA0
D_8006DFA0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5E7A0, 0x4
.globl D_8006DFA4
D_8006DFA4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5E7A4, 0x4
.globl D_8006DFA8
D_8006DFA8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5E7A8, 0x4
.globl D_8006DFAC
D_8006DFAC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5E7AC, 0x1
.globl D_8006DFAD
D_8006DFAD:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5E7AD, 0x1
.globl D_8006DFAE
D_8006DFAE:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5E7AE, 0x2
.globl D_8006DFB0
D_8006DFB0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5E7B0, 0x4
.globl D_8006DFB4
D_8006DFB4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5E7B4, 0x5D4
.globl D_8006E588
D_8006E588:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5ED88, 0x24
.globl D_8006E5AC
D_8006E5AC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5EDAC, 0x4
.globl D_8006E5B0
D_8006E5B0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5EDB0, 0x4
.globl D_8006E5B4
D_8006E5B4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5EDB4, 0x4
.globl D_8006E5B8
D_8006E5B8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x5EDB8, 0x12FD
.globl D_8006F8B5
D_8006F8B5:
    .incbin "orig/psx-jp/SLPS_010.57", 0x600B5, 0x2F7
.globl D_8006FBAC
D_8006FBAC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x603AC, 0x8C
.globl D_8006FC38
D_8006FC38:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60438, 0x774
.globl D_800703AC
D_800703AC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60BAC, 0x4
.globl D_800703B0
D_800703B0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60BB0, 0x4
.globl D_800703B4
D_800703B4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60BB4, 0x4
.globl D_800703B8
D_800703B8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60BB8, 0x4
.globl D_800703BC
D_800703BC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60BBC, 0x4
.globl D_800703C0
D_800703C0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60BC0, 0x4
.globl D_800703C4
D_800703C4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60BC4, 0x4
.globl D_800703C8
D_800703C8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60BC8, 0x4
.globl D_800703CC
D_800703CC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60BCC, 0x4
.globl D_800703D0
D_800703D0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60BD0, 0x4
.globl D_800703D4
D_800703D4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60BD4, 0x4
.globl D_800703D8
D_800703D8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60BD8, 0x4
.globl D_800703DC
D_800703DC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60BDC, 0x4
.globl D_800703E0
D_800703E0:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60BE0, 0x4
.globl D_800703E4
D_800703E4:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60BE4, 0x14
.globl D_800703F8
D_800703F8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60BF8, 0x100
.globl D_800704F8
D_800704F8:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60CF8, 0x4
.globl D_800704FC
D_800704FC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60CFC, 0x4
.globl D_80070500
D_80070500:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60D00, 0x4
.globl D_80070504
D_80070504:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60D04, 0x4
.globl D_80070508
D_80070508:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60D08, 0x4
.globl menu_draw_envs
menu_draw_envs:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60D0C, 0x5C
.globl D_80070568
D_80070568:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60D68, 0x5C
.globl menu_display_envs
menu_display_envs:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60DC4, 0x28
.globl model_section
model_section:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60DEC, 0x8
.globl entityLine
entityLine:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60DF4, 0x30
.globl battleRequest
battleRequest:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60E24, 0x2
.globl battleExitFlags
battleExitFlags:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60E26, 0x2
.globl letter_widths
letter_widths:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60E28, 0x4
.globl commandRecords
commandRecords:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60E2C, 0x1
.globl D_8007062D
D_8007062D:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60E2D, 0x3
.globl D_80070630
D_80070630:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60E30, 0x2
.globl D_80070632
D_80070632:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60E32, 0x9A
.globl D_800706CC
D_800706CC:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60ECC, 0x1
.globl D_800706CD
D_800706CD:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60ECD, 0x5F
.globl attackRecords
attackRecords:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60F2C, 0x4
.globl D_80070730
D_80070730:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60F30, 0x8
.globl D_80070738
D_80070738:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60F38, 0x1
.globl D_80070739
D_80070739:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60F39, 0x3
.globl D_8007073C
D_8007073C:
    .incbin "orig/psx-jp/SLPS_010.57", 0x60F3C, 0xC4
