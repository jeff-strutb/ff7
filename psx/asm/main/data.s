# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data main 80010014 D_80010014
.section .data.D_80010014, "aw", @progbits
.globl D_80010014
D_80010014:
    .incbin "orig/psx/SCUS_941.63", 0x814, 0xC
.globl D_80010020
D_80010020:
    .incbin "orig/psx/SCUS_941.63", 0x820, 0x8

# @data main 80010100 attack_kind_starts
.section .data.attack_kind_starts, "aw", @progbits
.globl attack_kind_starts
attack_kind_starts:
    .incbin "orig/psx/SCUS_941.63", 0x900, 0xE
.globl D_8001010E
D_8001010E:
    .incbin "orig/psx/SCUS_941.63", 0x90E, 0xA
.globl bag_text_kinds
bag_text_kinds:
    .incbin "orig/psx/SCUS_941.63", 0x918, 0x8
.globl attack_text_starts
attack_text_starts:
    .incbin "orig/psx/SCUS_941.63", 0x920, 0x4
.globl text_kind_sections
text_kind_sections:
    .incbin "orig/psx/SCUS_941.63", 0x924, 0x14

# @data main 800101A4 D_800101A4
.section .data.D_800101A4, "aw", @progbits
.globl D_800101A4
D_800101A4:
    .incbin "orig/psx/SCUS_941.63", 0x9A4, 0x4

# @data main 800101C4 D_800101C4
.section .data.D_800101C4, "aw", @progbits
.globl D_800101C4
D_800101C4:
    .incbin "orig/psx/SCUS_941.63", 0x9C4, 0x4

# @data main 800101E4 D_800101E4
.section .data.D_800101E4, "aw", @progbits
.globl D_800101E4
D_800101E4:
    .incbin "orig/psx/SCUS_941.63", 0x9E4, 0x4

# @data main 8001021C D_8001021C
.section .data.D_8001021C, "aw", @progbits
.globl D_8001021C
D_8001021C:
    .incbin "orig/psx/SCUS_941.63", 0xA1C, 0x4

# @data main 80010254 D_80010254
.section .data.D_80010254, "aw", @progbits
.globl D_80010254
D_80010254:
    .incbin "orig/psx/SCUS_941.63", 0xA54, 0x4

# @data main 8001029C spell_group_orders
.section .data.spell_group_orders, "aw", @progbits
.globl spell_group_orders
spell_group_orders:
    .incbin "orig/psx/SCUS_941.63", 0xA9C, 0x18

# @data main 80010340 D_80010340
.section .data.D_80010340, "aw", @progbits
.globl D_80010340
D_80010340:
    .incbin "orig/psx/SCUS_941.63", 0xB40, 0x4

# @data main 80010374 D_80010374
.section .data.D_80010374, "aw", @progbits
.globl D_80010374
D_80010374:
    .incbin "orig/psx/SCUS_941.63", 0xB74, 0x4

# @data main 80010484 D_80010484
.section .data.D_80010484, "aw", @progbits
.globl D_80010484
D_80010484:
    .incbin "orig/psx/SCUS_941.63", 0xC84, 0x18
.globl D_8001049C
D_8001049C:
    .incbin "orig/psx/SCUS_941.63", 0xC9C, 0x18
.globl D_800104B4
D_800104B4:
    .incbin "orig/psx/SCUS_941.63", 0xCB4, 0x10
.globl D_800104C4
D_800104C4:
    .incbin "orig/psx/SCUS_941.63", 0xCC4, 0x10
.globl D_800104D4
D_800104D4:
    .incbin "orig/psx/SCUS_941.63", 0xCD4, 0x14
.globl D_800104E8
D_800104E8:
    .incbin "orig/psx/SCUS_941.63", 0xCE8, 0x14
.globl D_800104FC
D_800104FC:
    .incbin "orig/psx/SCUS_941.63", 0xCFC, 0x10
.globl D_8001050C
D_8001050C:
    .incbin "orig/psx/SCUS_941.63", 0xD0C, 0x10
.globl D_8001051C
D_8001051C:
    .incbin "orig/psx/SCUS_941.63", 0xD1C, 0x10

# @data main 80010588 D_80010588
.section .data.D_80010588, "aw", @progbits
.globl D_80010588
D_80010588:
    .incbin "orig/psx/SCUS_941.63", 0xD88, 0x4

# @data main 800105A8 D_800105A8
.section .data.D_800105A8, "aw", @progbits
.globl D_800105A8
D_800105A8:
    .incbin "orig/psx/SCUS_941.63", 0xDA8, 0x44
.globl D_800105EC
D_800105EC:
    .incbin "orig/psx/SCUS_941.63", 0xDEC, 0x1C
.globl D_80010608
D_80010608:
    .incbin "orig/psx/SCUS_941.63", 0xE08, 0x1C
.globl D_80010624
D_80010624:
    .incbin "orig/psx/SCUS_941.63", 0xE24, 0x1C
.globl D_80010640
D_80010640:
    .incbin "orig/psx/SCUS_941.63", 0xE40, 0x10
.globl D_80010650
D_80010650:
    .incbin "orig/psx/SCUS_941.63", 0xE50, 0x18
.globl D_80010668
D_80010668:
    .incbin "orig/psx/SCUS_941.63", 0xE68, 0x144
.globl D_800107AC
D_800107AC:
    .incbin "orig/psx/SCUS_941.63", 0xFAC, 0x10
.globl D_800107BC
D_800107BC:
    .incbin "orig/psx/SCUS_941.63", 0xFBC, 0x1C
.globl D_800107D8
D_800107D8:
    .incbin "orig/psx/SCUS_941.63", 0xFD8, 0xC
.globl D_800107E4
D_800107E4:
    .incbin "orig/psx/SCUS_941.63", 0xFE4, 0x1C
.globl D_80010800
D_80010800:
    .incbin "orig/psx/SCUS_941.63", 0x1000, 0x14
.globl D_80010814
D_80010814:
    .incbin "orig/psx/SCUS_941.63", 0x1014, 0xC

# @data main 80010834 D_80010834
.section .data.D_80010834, "aw", @progbits
.globl D_80010834
D_80010834:
    .incbin "orig/psx/SCUS_941.63", 0x1034, 0x8
.globl D_8001083C
D_8001083C:
    .incbin "orig/psx/SCUS_941.63", 0x103C, 0xC
.globl D_80010848
D_80010848:
    .incbin "orig/psx/SCUS_941.63", 0x1048, 0x8
.globl D_80010850
D_80010850:
    .incbin "orig/psx/SCUS_941.63", 0x1050, 0x10
.globl D_80010860
D_80010860:
    .incbin "orig/psx/SCUS_941.63", 0x1060, 0x3C
.globl D_8001089C
D_8001089C:
    .incbin "orig/psx/SCUS_941.63", 0x109C, 0xC
.globl D_800108A8
D_800108A8:
    .incbin "orig/psx/SCUS_941.63", 0x10A8, 0xC
.globl D_800108B4
D_800108B4:
    .incbin "orig/psx/SCUS_941.63", 0x10B4, 0xC
.globl D_800108C0
D_800108C0:
    .incbin "orig/psx/SCUS_941.63", 0x10C0, 0x1C
.globl D_800108DC
D_800108DC:
    .incbin "orig/psx/SCUS_941.63", 0x10DC, 0x18
.globl D_800108F4
D_800108F4:
    .incbin "orig/psx/SCUS_941.63", 0x10F4, 0x1C
.globl D_80010910
D_80010910:
    .incbin "orig/psx/SCUS_941.63", 0x1110, 0x20
.globl D_80010930
D_80010930:
    .incbin "orig/psx/SCUS_941.63", 0x1130, 0xC
.globl D_8001093C
D_8001093C:
    .incbin "orig/psx/SCUS_941.63", 0x113C, 0x10
.globl D_8001094C
D_8001094C:
    .incbin "orig/psx/SCUS_941.63", 0x114C, 0x2C
.globl D_80010978
D_80010978:
    .incbin "orig/psx/SCUS_941.63", 0x1178, 0x8
.globl D_80010980
D_80010980:
    .incbin "orig/psx/SCUS_941.63", 0x1180, 0x30
.globl D_800109B0
D_800109B0:
    .incbin "orig/psx/SCUS_941.63", 0x11B0, 0x24
.globl D_800109D4
D_800109D4:
    .incbin "orig/psx/SCUS_941.63", 0x11D4, 0x20
.globl D_800109F4
D_800109F4:
    .incbin "orig/psx/SCUS_941.63", 0x11F4, 0x14
.globl D_80010A08
D_80010A08:
    .incbin "orig/psx/SCUS_941.63", 0x1208, 0x24
.globl D_80010A2C
D_80010A2C:
    .incbin "orig/psx/SCUS_941.63", 0x122C, 0x20
.globl D_80010A4C
D_80010A4C:
    .incbin "orig/psx/SCUS_941.63", 0x124C, 0x1C
.globl D_80010A68
D_80010A68:
    .incbin "orig/psx/SCUS_941.63", 0x1268, 0x4
.globl D_80010A6C
D_80010A6C:
    .incbin "orig/psx/SCUS_941.63", 0x126C, 0x2
.globl D_80010A6E
D_80010A6E:
    .incbin "orig/psx/SCUS_941.63", 0x126E, 0x2
.globl D_80010A70
D_80010A70:
    .incbin "orig/psx/SCUS_941.63", 0x1270, 0x1C
.globl D_80010A8C
D_80010A8C:
    .incbin "orig/psx/SCUS_941.63", 0x128C, 0x20
.globl D_80010AAC
D_80010AAC:
    .incbin "orig/psx/SCUS_941.63", 0x12AC, 0x8
.globl D_80010AB4
D_80010AB4:
    .incbin "orig/psx/SCUS_941.63", 0x12B4, 0x18
.globl D_80010ACC
D_80010ACC:
    .incbin "orig/psx/SCUS_941.63", 0x12CC, 0x18
.globl D_80010AE4
D_80010AE4:
    .incbin "orig/psx/SCUS_941.63", 0x12E4, 0x18
.globl D_80010AFC
D_80010AFC:
    .incbin "orig/psx/SCUS_941.63", 0x12FC, 0x14
.globl D_80010B10
D_80010B10:
    .incbin "orig/psx/SCUS_941.63", 0x1310, 0x1C
.globl D_80010B2C
D_80010B2C:
    .incbin "orig/psx/SCUS_941.63", 0x132C, 0x10
.globl D_80010B3C
D_80010B3C:
    .incbin "orig/psx/SCUS_941.63", 0x133C, 0x10
.globl D_80010B4C
D_80010B4C:
    .incbin "orig/psx/SCUS_941.63", 0x134C, 0x28
.globl D_80010B74
D_80010B74:
    .incbin "orig/psx/SCUS_941.63", 0x1374, 0x38
.globl D_80010BAC
D_80010BAC:
    .incbin "orig/psx/SCUS_941.63", 0x13AC, 0x10
.globl D_80010BBC
D_80010BBC:
    .incbin "orig/psx/SCUS_941.63", 0x13BC, 0x14
.globl D_80010BD0
D_80010BD0:
    .incbin "orig/psx/SCUS_941.63", 0x13D0, 0x14

# @data main 80010C98 D_80010C98
.section .data.D_80010C98, "aw", @progbits
.globl D_80010C98
D_80010C98:
    .incbin "orig/psx/SCUS_941.63", 0x1498, 0x34
.globl D_80010CCC
D_80010CCC:
    .incbin "orig/psx/SCUS_941.63", 0x14CC, 0x20
.globl D_80010CEC
D_80010CEC:
    .incbin "orig/psx/SCUS_941.63", 0x14EC, 0x14
.globl D_80010D00
D_80010D00:
    .incbin "orig/psx/SCUS_941.63", 0x1500, 0x18
.globl D_80010D18
D_80010D18:
    .incbin "orig/psx/SCUS_941.63", 0x1518, 0x2C
.globl D_80010D44
D_80010D44:
    .incbin "orig/psx/SCUS_941.63", 0x1544, 0x14
.globl D_80010D58
D_80010D58:
    .incbin "orig/psx/SCUS_941.63", 0x1558, 0x1C
.globl D_80010D74
D_80010D74:
    .incbin "orig/psx/SCUS_941.63", 0x1574, 0x14
.globl D_80010D88
D_80010D88:
    .incbin "orig/psx/SCUS_941.63", 0x1588, 0x14
.globl D_80010D9C
D_80010D9C:
    .incbin "orig/psx/SCUS_941.63", 0x159C, 0xC
.globl D_80010DA8
D_80010DA8:
    .incbin "orig/psx/SCUS_941.63", 0x15A8, 0x14
.globl D_80010DBC
D_80010DBC:
    .incbin "orig/psx/SCUS_941.63", 0x15BC, 0x4
.globl D_80010DC0
D_80010DC0:
    .incbin "orig/psx/SCUS_941.63", 0x15C0, 0xC
.globl D_80010DCC
D_80010DCC:
    .incbin "orig/psx/SCUS_941.63", 0x15CC, 0xC
.globl D_80010DD8
D_80010DD8:
    .incbin "orig/psx/SCUS_941.63", 0x15D8, 0xC
.globl D_80010DE4
D_80010DE4:
    .incbin "orig/psx/SCUS_941.63", 0x15E4, 0xC
.globl D_80010DF0
D_80010DF0:
    .incbin "orig/psx/SCUS_941.63", 0x15F0, 0x18
.globl D_80010E08
D_80010E08:
    .incbin "orig/psx/SCUS_941.63", 0x1608, 0x18
.globl D_80010E20
D_80010E20:
    .incbin "orig/psx/SCUS_941.63", 0x1620, 0x14
.globl D_80010E34
D_80010E34:
    .incbin "orig/psx/SCUS_941.63", 0x1634, 0x18
.globl D_80010E4C
D_80010E4C:
    .incbin "orig/psx/SCUS_941.63", 0x164C, 0x18
.globl D_80010E64
D_80010E64:
    .incbin "orig/psx/SCUS_941.63", 0x1664, 0x34
.globl D_80010E98
D_80010E98:
    .incbin "orig/psx/SCUS_941.63", 0x1698, 0x18
.globl D_80010EB0
D_80010EB0:
    .incbin "orig/psx/SCUS_941.63", 0x16B0, 0x18
.globl D_80010EC8
D_80010EC8:
    .incbin "orig/psx/SCUS_941.63", 0x16C8, 0x10
.globl D_80010ED8
D_80010ED8:
    .incbin "orig/psx/SCUS_941.63", 0x16D8, 0x18
.globl D_80010EF0
D_80010EF0:
    .incbin "orig/psx/SCUS_941.63", 0x16F0, 0x10
.globl D_80010F00
D_80010F00:
    .incbin "orig/psx/SCUS_941.63", 0x1700, 0x18
.globl D_80010F18
D_80010F18:
    .incbin "orig/psx/SCUS_941.63", 0x1718, 0xC
.globl D_80010F24
D_80010F24:
    .incbin "orig/psx/SCUS_941.63", 0x1724, 0xC
.globl D_80010F30
D_80010F30:
    .incbin "orig/psx/SCUS_941.63", 0x1730, 0x1C
.globl D_80010F4C
D_80010F4C:
    .incbin "orig/psx/SCUS_941.63", 0x174C, 0x1C
.globl D_80010F68
D_80010F68:
    .incbin "orig/psx/SCUS_941.63", 0x1768, 0xC
.globl D_80010F74
D_80010F74:
    .incbin "orig/psx/SCUS_941.63", 0x1774, 0xC
.globl D_80010F80
D_80010F80:
    .incbin "orig/psx/SCUS_941.63", 0x1780, 0xC
.globl D_80010F8C
D_80010F8C:
    .incbin "orig/psx/SCUS_941.63", 0x178C, 0xC
.globl D_80010F98
D_80010F98:
    .incbin "orig/psx/SCUS_941.63", 0x1798, 0x10
.globl D_80010FA8
D_80010FA8:
    .incbin "orig/psx/SCUS_941.63", 0x17A8, 0x14
.globl D_80010FBC
D_80010FBC:
    .incbin "orig/psx/SCUS_941.63", 0x17BC, 0x28
.globl D_80010FE4
D_80010FE4:
    .incbin "orig/psx/SCUS_941.63", 0x17E4, 0x18
.globl D_80010FFC
D_80010FFC:
    .incbin "orig/psx/SCUS_941.63", 0x17FC, 0x18
.globl D_80011014
D_80011014:
    .incbin "orig/psx/SCUS_941.63", 0x1814, 0x18
.globl D_8001102C
D_8001102C:
    .incbin "orig/psx/SCUS_941.63", 0x182C, 0x8
.globl D_80011034
D_80011034:
    .incbin "orig/psx/SCUS_941.63", 0x1834, 0x8
.globl D_8001103C
D_8001103C:
    .incbin "orig/psx/SCUS_941.63", 0x183C, 0x8
.globl D_80011044
D_80011044:
    .incbin "orig/psx/SCUS_941.63", 0x1844, 0x8
.globl D_8001104C
D_8001104C:
    .incbin "orig/psx/SCUS_941.63", 0x184C, 0x4
.globl D_80011050
D_80011050:
    .incbin "orig/psx/SCUS_941.63", 0x1850, 0x4
.globl D_80011054
D_80011054:
    .incbin "orig/psx/SCUS_941.63", 0x1854, 0x8
.globl D_8001105C
D_8001105C:
    .incbin "orig/psx/SCUS_941.63", 0x185C, 0x8
.globl D_80011064
D_80011064:
    .incbin "orig/psx/SCUS_941.63", 0x1864, 0x8
.globl D_8001106C
D_8001106C:
    .incbin "orig/psx/SCUS_941.63", 0x186C, 0x8
.globl D_80011074
D_80011074:
    .incbin "orig/psx/SCUS_941.63", 0x1874, 0x8
.globl D_8001107C
D_8001107C:
    .incbin "orig/psx/SCUS_941.63", 0x187C, 0x8
.globl D_80011084
D_80011084:
    .incbin "orig/psx/SCUS_941.63", 0x1884, 0x4
.globl D_80011088
D_80011088:
    .incbin "orig/psx/SCUS_941.63", 0x1888, 0x4
.globl D_8001108C
D_8001108C:
    .incbin "orig/psx/SCUS_941.63", 0x188C, 0x8
.globl D_80011094
D_80011094:
    .incbin "orig/psx/SCUS_941.63", 0x1894, 0x8
.globl D_8001109C
D_8001109C:
    .incbin "orig/psx/SCUS_941.63", 0x189C, 0x1C

# @data main 8001116C ram_size
.section .data.ram_size, "aw", @progbits
.globl ram_size
ram_size:
    .incbin "orig/psx/SCUS_941.63", 0x196C, 0x10

# @data main 80034CF0 unpack_state
.section .data.unpack_state, "aw", @progbits
.globl unpack_state
unpack_state:
    .incbin "orig/psx/SCUS_941.63", 0x254F0, 0x4
.globl D_80034CF4
D_80034CF4:
    .incbin "orig/psx/SCUS_941.63", 0x254F4, 0x4
.globl D_80034CF8
D_80034CF8:
    .incbin "orig/psx/SCUS_941.63", 0x254F8, 0x4
.globl D_80034CFC
D_80034CFC:
    .incbin "orig/psx/SCUS_941.63", 0x254FC, 0x4
.globl D_80034D00
D_80034D00:
    .incbin "orig/psx/SCUS_941.63", 0x25500, 0x4
.globl D_80034D04
D_80034D04:
    .incbin "orig/psx/SCUS_941.63", 0x25504, 0x4
.globl D_80034D08
D_80034D08:
    .incbin "orig/psx/SCUS_941.63", 0x25508, 0x8
.globl D_80034D10
D_80034D10:
    .incbin "orig/psx/SCUS_941.63", 0x25510, 0x4
.globl D_80034D14
D_80034D14:
    .incbin "orig/psx/SCUS_941.63", 0x25514, 0x4

# @data main 8003623C found_cel
.section .data.found_cel, "aw", @progbits
.globl found_cel
found_cel:
    .incbin "orig/psx/SCUS_941.63", 0x26A3C, 0x4
.globl found_cel_parts
found_cel_parts:
    .incbin "orig/psx/SCUS_941.63", 0x26A40, 0x4

# @data main 80039FE0 D_80039FE0
.section .data.D_80039FE0, "aw", @progbits
.globl D_80039FE0
D_80039FE0:
    .incbin "orig/psx/SCUS_941.63", 0x2A7E0, 0xC

# @data main 8003A288 D_8003A288
.section .data.D_8003A288, "aw", @progbits
.globl D_8003A288
D_8003A288:
    .incbin "orig/psx/SCUS_941.63", 0x2AA88, 0x4

# @data main 8003A598 D_8003A598
.section .data.D_8003A598, "aw", @progbits
.globl D_8003A598
D_8003A598:
    .incbin "orig/psx/SCUS_941.63", 0x2AD98, 0x4

# @data main 8003A630 D_8003A630
.section .data.D_8003A630, "aw", @progbits
.globl D_8003A630
D_8003A630:
    .incbin "orig/psx/SCUS_941.63", 0x2AE30, 0xC

# @data main 8003B050 D_8003B050
.section .data.D_8003B050, "aw", @progbits
.globl D_8003B050
D_8003B050:
    .incbin "orig/psx/SCUS_941.63", 0x2B850, 0xC

# @data main 8003B168 D_8003B168
.section .data.D_8003B168, "aw", @progbits
.globl D_8003B168
D_8003B168:
    .incbin "orig/psx/SCUS_941.63", 0x2B968, 0x4

# @data main 8003B278 D_8003B278
.section .data.D_8003B278, "aw", @progbits
.globl D_8003B278
D_8003B278:
    .incbin "orig/psx/SCUS_941.63", 0x2BA78, 0x4

# @data main 8003B328 D_8003B328
.section .data.D_8003B328, "aw", @progbits
.globl D_8003B328
D_8003B328:
    .incbin "orig/psx/SCUS_941.63", 0x2BB28, 0x4

# @data main 8003B350 D_8003B350
.section .data.D_8003B350, "aw", @progbits
.globl D_8003B350
D_8003B350:
    .incbin "orig/psx/SCUS_941.63", 0x2BB50, 0xC

# @data main 8003B480 D_8003B480
.section .data.D_8003B480, "aw", @progbits
.globl D_8003B480
D_8003B480:
    .incbin "orig/psx/SCUS_941.63", 0x2BC80, 0xC

# @data main 8003B678 D_8003B678
.section .data.D_8003B678, "aw", @progbits
.globl D_8003B678
D_8003B678:
    .incbin "orig/psx/SCUS_941.63", 0x2BE78, 0x4

# @data main 8003B6D4 D_8003B6D4
.section .data.D_8003B6D4, "aw", @progbits
.globl D_8003B6D4
D_8003B6D4:
    .incbin "orig/psx/SCUS_941.63", 0x2BED4, 0x8

# @data main 8003B6E8 D_8003B6E8
.section .data.D_8003B6E8, "aw", @progbits
.globl D_8003B6E8
D_8003B6E8:
    .incbin "orig/psx/SCUS_941.63", 0x2BEE8, 0x4

# @data main 8003B8C0 D_8003B8C0
.section .data.D_8003B8C0, "aw", @progbits
.globl D_8003B8C0
D_8003B8C0:
    .incbin "orig/psx/SCUS_941.63", 0x2C0C0, 0xC

# @data main 8003BAD8 D_8003BAD8
.section .data.D_8003BAD8, "aw", @progbits
.globl D_8003BAD8
D_8003BAD8:
    .incbin "orig/psx/SCUS_941.63", 0x2C2D8, 0x4

# @data main 8003BC08 D_8003BC08
.section .data.D_8003BC08, "aw", @progbits
.globl D_8003BC08
D_8003BC08:
    .incbin "orig/psx/SCUS_941.63", 0x2C408, 0x4

# @data main 8003BC60 D_8003BC60
.section .data.D_8003BC60, "aw", @progbits
.globl D_8003BC60
D_8003BC60:
    .incbin "orig/psx/SCUS_941.63", 0x2C460, 0xC

# @data main 8003BC94 D_8003BC94
.section .data.D_8003BC94, "aw", @progbits
.globl D_8003BC94
D_8003BC94:
    .incbin "orig/psx/SCUS_941.63", 0x2C494, 0x8

# @data main 8003BD14 D_8003BD14
.section .data.D_8003BD14, "aw", @progbits
.globl D_8003BD14
D_8003BD14:
    .incbin "orig/psx/SCUS_941.63", 0x2C514, 0x8

# @data main 8003BD74 D_8003BD74
.section .data.D_8003BD74, "aw", @progbits
.globl D_8003BD74
D_8003BD74:
    .incbin "orig/psx/SCUS_941.63", 0x2C574, 0x8

# @data main 8003BDF8 D_8003BDF8
.section .data.D_8003BDF8, "aw", @progbits
.globl D_8003BDF8
D_8003BDF8:
    .incbin "orig/psx/SCUS_941.63", 0x2C5F8, 0x4

# @data main 8003BE84 D_8003BE84
.section .data.D_8003BE84, "aw", @progbits
.globl D_8003BE84
D_8003BE84:
    .incbin "orig/psx/SCUS_941.63", 0x2C684, 0x8

# @data main 8003C218 D_8003C218
.section .data.D_8003C218, "aw", @progbits
.globl D_8003C218
D_8003C218:
    .incbin "orig/psx/SCUS_941.63", 0x2CA18, 0x4

# @data main 8003C4A8 D_8003C4A8
.section .data.D_8003C4A8, "aw", @progbits
.globl D_8003C4A8
D_8003C4A8:
    .incbin "orig/psx/SCUS_941.63", 0x2CCA8, 0x4

# @data main 8003C738 D_8003C738
.section .data.D_8003C738, "aw", @progbits
.globl D_8003C738
D_8003C738:
    .incbin "orig/psx/SCUS_941.63", 0x2CF38, 0x4

# @data main 8003C8D4 D_8003C8D4
.section .data.D_8003C8D4, "aw", @progbits
.globl D_8003C8D4
D_8003C8D4:
    .incbin "orig/psx/SCUS_941.63", 0x2D0D4, 0x8

# @data main 8003CA74 D_8003CA74
.section .data.D_8003CA74, "aw", @progbits
.globl D_8003CA74
D_8003CA74:
    .incbin "orig/psx/SCUS_941.63", 0x2D274, 0x8

# @data main 8003CC14 D_8003CC14
.section .data.D_8003CC14, "aw", @progbits
.globl D_8003CC14
D_8003CC14:
    .incbin "orig/psx/SCUS_941.63", 0x2D414, 0x8

# @data main 8003CE04 D_8003CE04
.section .data.D_8003CE04, "aw", @progbits
.globl D_8003CE04
D_8003CE04:
    .incbin "orig/psx/SCUS_941.63", 0x2D604, 0x8

# @data main 800425F8 D_800425F8
.section .data.D_800425F8, "aw", @progbits
.globl D_800425F8
D_800425F8:
    .incbin "orig/psx/SCUS_941.63", 0x32DF8, 0x4

# @data main 8004296C D_8004296C
.section .data.D_8004296C, "aw", @progbits
.globl D_8004296C
D_8004296C:
    .incbin "orig/psx/SCUS_941.63", 0x3316C, 0x24

# @data main 8004299C D_8004299C
.section .data.D_8004299C, "aw", @progbits
.globl D_8004299C
D_8004299C:
    .incbin "orig/psx/SCUS_941.63", 0x3319C, 0x4

# @data main 800429AC D_800429AC
.section .data.D_800429AC, "aw", @progbits
.globl D_800429AC
D_800429AC:
    .incbin "orig/psx/SCUS_941.63", 0x331AC, 0x8

# @data main 800429BC D_800429BC
.section .data.D_800429BC, "aw", @progbits
.globl D_800429BC
D_800429BC:
    .incbin "orig/psx/SCUS_941.63", 0x331BC, 0x4

# @data main 800429CC D_800429CC
.section .data.D_800429CC, "aw", @progbits
.globl D_800429CC
D_800429CC:
    .incbin "orig/psx/SCUS_941.63", 0x331CC, 0x4

# @data main 800429DC D_800429DC
.section .data.D_800429DC, "aw", @progbits
.globl D_800429DC
D_800429DC:
    .incbin "orig/psx/SCUS_941.63", 0x331DC, 0x8

# @data main 800429EC D_800429EC
.section .data.D_800429EC, "aw", @progbits
.globl D_800429EC
D_800429EC:
    .incbin "orig/psx/SCUS_941.63", 0x331EC, 0x4

# @data main 800429FC D_800429FC
.section .data.D_800429FC, "aw", @progbits
.globl D_800429FC
D_800429FC:
    .incbin "orig/psx/SCUS_941.63", 0x331FC, 0x4

# @data main 80042A0C D_80042A0C
.section .data.D_80042A0C, "aw", @progbits
.globl D_80042A0C
D_80042A0C:
    .incbin "orig/psx/SCUS_941.63", 0x3320C, 0x4

# @data main 80042A1C D_80042A1C
.section .data.D_80042A1C, "aw", @progbits
.globl D_80042A1C
D_80042A1C:
    .incbin "orig/psx/SCUS_941.63", 0x3321C, 0x4

# @data main 80042A2C D_80042A2C
.section .data.D_80042A2C, "aw", @progbits
.globl D_80042A2C
D_80042A2C:
    .incbin "orig/psx/SCUS_941.63", 0x3322C, 0x8

# @data main 80042A3C D_80042A3C
.section .data.D_80042A3C, "aw", @progbits
.globl D_80042A3C
D_80042A3C:
    .incbin "orig/psx/SCUS_941.63", 0x3323C, 0x4

# @data main 80042A4C D_80042A4C
.section .data.D_80042A4C, "aw", @progbits
.globl D_80042A4C
D_80042A4C:
    .incbin "orig/psx/SCUS_941.63", 0x3324C, 0x4

# @data main 80042A5C D_80042A5C
.section .data.D_80042A5C, "aw", @progbits
.globl D_80042A5C
D_80042A5C:
    .incbin "orig/psx/SCUS_941.63", 0x3325C, 0x4

# @data main 80042A6C D_80042A6C
.section .data.D_80042A6C, "aw", @progbits
.globl D_80042A6C
D_80042A6C:
    .incbin "orig/psx/SCUS_941.63", 0x3326C, 0x4

# @data main 80042A7C D_80042A7C
.section .data.D_80042A7C, "aw", @progbits
.globl D_80042A7C
D_80042A7C:
    .incbin "orig/psx/SCUS_941.63", 0x3327C, 0x4

# @data main 80042A8C D_80042A8C
.section .data.D_80042A8C, "aw", @progbits
.globl D_80042A8C
D_80042A8C:
    .incbin "orig/psx/SCUS_941.63", 0x3328C, 0x4

# @data main 80042A9C D_80042A9C
.section .data.D_80042A9C, "aw", @progbits
.globl D_80042A9C
D_80042A9C:
    .incbin "orig/psx/SCUS_941.63", 0x3329C, 0x4

# @data main 80042AAC D_80042AAC
.section .data.D_80042AAC, "aw", @progbits
.globl D_80042AAC
D_80042AAC:
    .incbin "orig/psx/SCUS_941.63", 0x332AC, 0x4

# @data main 80042ABC D_80042ABC
.section .data.D_80042ABC, "aw", @progbits
.globl D_80042ABC
D_80042ABC:
    .incbin "orig/psx/SCUS_941.63", 0x332BC, 0x4

# @data main 80042ACC D_80042ACC
.section .data.D_80042ACC, "aw", @progbits
.globl D_80042ACC
D_80042ACC:
    .incbin "orig/psx/SCUS_941.63", 0x332CC, 0x4

# @data main 80042ADC D_80042ADC
.section .data.D_80042ADC, "aw", @progbits
.globl D_80042ADC
D_80042ADC:
    .incbin "orig/psx/SCUS_941.63", 0x332DC, 0x4

# @data main 80042AEC D_80042AEC
.section .data.D_80042AEC, "aw", @progbits
.globl D_80042AEC
D_80042AEC:
    .incbin "orig/psx/SCUS_941.63", 0x332EC, 0x4

# @data main 80042B1C D_80042B1C
.section .data.D_80042B1C, "aw", @progbits
.globl D_80042B1C
D_80042B1C:
    .incbin "orig/psx/SCUS_941.63", 0x3331C, 0x8

# @data main 80042B2C D_80042B2C
.section .data.D_80042B2C, "aw", @progbits
.globl D_80042B2C
D_80042B2C:
    .incbin "orig/psx/SCUS_941.63", 0x3332C, 0x8

# @data main 80042B3C D_80042B3C
.section .data.D_80042B3C, "aw", @progbits
.globl D_80042B3C
D_80042B3C:
    .incbin "orig/psx/SCUS_941.63", 0x3333C, 0x8

# @data main 80042B4C D_80042B4C
.section .data.D_80042B4C, "aw", @progbits
.globl D_80042B4C
D_80042B4C:
    .incbin "orig/psx/SCUS_941.63", 0x3334C, 0x8

# @data main 80042B5C D_80042B5C
.section .data.D_80042B5C, "aw", @progbits
.globl D_80042B5C
D_80042B5C:
    .incbin "orig/psx/SCUS_941.63", 0x3335C, 0x8

# @data main 80042B6C D_80042B6C
.section .data.D_80042B6C, "aw", @progbits
.globl D_80042B6C
D_80042B6C:
    .incbin "orig/psx/SCUS_941.63", 0x3336C, 0x8

# @data main 80042B7C D_80042B7C
.section .data.D_80042B7C, "aw", @progbits
.globl D_80042B7C
D_80042B7C:
    .incbin "orig/psx/SCUS_941.63", 0x3337C, 0x8

# @data main 80042B8C D_80042B8C
.section .data.D_80042B8C, "aw", @progbits
.globl D_80042B8C
D_80042B8C:
    .incbin "orig/psx/SCUS_941.63", 0x3338C, 0x8

# @data main 80042B9C D_80042B9C
.section .data.D_80042B9C, "aw", @progbits
.globl D_80042B9C
D_80042B9C:
    .incbin "orig/psx/SCUS_941.63", 0x3339C, 0x4

# @data main 80042BAC D_80042BAC
.section .data.D_80042BAC, "aw", @progbits
.globl D_80042BAC
D_80042BAC:
    .incbin "orig/psx/SCUS_941.63", 0x333AC, 0x4

# @data main 80042BBC D_80042BBC
.section .data.D_80042BBC, "aw", @progbits
.globl D_80042BBC
D_80042BBC:
    .incbin "orig/psx/SCUS_941.63", 0x333BC, 0x4

# @data main 80042D44 D_80042D44
.section .data.D_80042D44, "aw", @progbits
.globl D_80042D44
D_80042D44:
    .incbin "orig/psx/SCUS_941.63", 0x33544, 0x4

# @data main 80042D54 D_80042D54
.section .data.D_80042D54, "aw", @progbits
.globl D_80042D54
D_80042D54:
    .incbin "orig/psx/SCUS_941.63", 0x33554, 0x4

# @data main 80042D64 D_80042D64
.section .data.D_80042D64, "aw", @progbits
.globl D_80042D64
D_80042D64:
    .incbin "orig/psx/SCUS_941.63", 0x33564, 0x4

# @data main 80042D74 D_80042D74
.section .data.D_80042D74, "aw", @progbits
.globl D_80042D74
D_80042D74:
    .incbin "orig/psx/SCUS_941.63", 0x33574, 0x4

# @data main 80042D84 D_80042D84
.section .data.D_80042D84, "aw", @progbits
.globl D_80042D84
D_80042D84:
    .incbin "orig/psx/SCUS_941.63", 0x33584, 0x8

# @data main 80042D94 D_80042D94
.section .data.D_80042D94, "aw", @progbits
.globl D_80042D94
D_80042D94:
    .incbin "orig/psx/SCUS_941.63", 0x33594, 0x4

# @data main 80042DA4 D_80042DA4
.section .data.D_80042DA4, "aw", @progbits
.globl D_80042DA4
D_80042DA4:
    .incbin "orig/psx/SCUS_941.63", 0x335A4, 0x8

# @data main 80042DB4 D_80042DB4
.section .data.D_80042DB4, "aw", @progbits
.globl D_80042DB4
D_80042DB4:
    .incbin "orig/psx/SCUS_941.63", 0x335B4, 0x8

# @data main 80042DC4 D_80042DC4
.section .data.D_80042DC4, "aw", @progbits
.globl D_80042DC4
D_80042DC4:
    .incbin "orig/psx/SCUS_941.63", 0x335C4, 0x4

# @data main 80042DD4 D_80042DD4
.section .data.D_80042DD4, "aw", @progbits
.globl D_80042DD4
D_80042DD4:
    .incbin "orig/psx/SCUS_941.63", 0x335D4, 0x4

# @data main 80043640 D_80043640
.section .data.D_80043640, "aw", @progbits
.globl D_80043640
D_80043640:
    .incbin "orig/psx/SCUS_941.63", 0x33E40, 0x4

# @data main 80043650 D_80043650
.section .data.D_80043650, "aw", @progbits
.globl D_80043650
D_80043650:
    .incbin "orig/psx/SCUS_941.63", 0x33E50, 0x4

# @data main 80046568 D_80046568
.section .data.D_80046568, "aw", @progbits
.globl D_80046568
D_80046568:
    .incbin "orig/psx/SCUS_941.63", 0x36D68, 0x4

# @data main 800484A4 D_800484A4
.section .data.D_800484A4, "aw", @progbits
.globl D_800484A4
D_800484A4:
    .incbin "orig/psx/SCUS_941.63", 0x38CA4, 0x4

# @data main 80048974 D_80048974
.section .data.D_80048974, "aw", @progbits
.globl D_80048974
D_80048974:
    .incbin "orig/psx/SCUS_941.63", 0x39174, 0x8

# @data main 80048984 D_80048984
.section .data.D_80048984, "aw", @progbits
.globl D_80048984
D_80048984:
    .incbin "orig/psx/SCUS_941.63", 0x39184, 0x8

# @data main 80048994 D_80048994
.section .data.D_80048994, "aw", @progbits
.globl D_80048994
D_80048994:
    .incbin "orig/psx/SCUS_941.63", 0x39194, 0x4

# @data main 800489DC D_800489DC
.section .data.D_800489DC, "aw", @progbits
.globl D_800489DC
D_800489DC:
    .incbin "orig/psx/SCUS_941.63", 0x391DC, 0x4

# @data main 800489EC D_800489EC
.section .data.D_800489EC, "aw", @progbits
.globl D_800489EC
D_800489EC:
    .incbin "orig/psx/SCUS_941.63", 0x391EC, 0x4

# @data main 80048AB8 D_80048AB8
.section .data.D_80048AB8, "aw", @progbits
.globl D_80048AB8
D_80048AB8:
    .incbin "orig/psx/SCUS_941.63", 0x392B8, 0x4

# @data main 80048AC8 D_80048AC8
.section .data.D_80048AC8, "aw", @progbits
.globl D_80048AC8
D_80048AC8:
    .incbin "orig/psx/SCUS_941.63", 0x392C8, 0x4

# @data main 80048AD8 D_80048AD8
.section .data.D_80048AD8, "aw", @progbits
.globl D_80048AD8
D_80048AD8:
    .incbin "orig/psx/SCUS_941.63", 0x392D8, 0x4

# @data main 80048AEC D_80048AEC
.section .data.D_80048AEC, "aw", @progbits
.globl D_80048AEC
D_80048AEC:
    .incbin "orig/psx/SCUS_941.63", 0x392EC, 0x4

# @data main 80048C70 D_80048C70
.section .data.D_80048C70, "aw", @progbits
.globl D_80048C70
D_80048C70:
    .incbin "orig/psx/SCUS_941.63", 0x39470, 0xC

# @data main 80048CE4 D_80048CE4
.section .data.D_80048CE4, "aw", @progbits
.globl D_80048CE4
D_80048CE4:
    .incbin "orig/psx/SCUS_941.63", 0x394E4, 0xC
.globl D_80048CF0
D_80048CF0:
    .incbin "orig/psx/SCUS_941.63", 0x394F0, 0xC
.globl program_files
program_files:
    .incbin "orig/psx/SCUS_941.63", 0x394FC, 0x4
.globl D_80048D00
D_80048D00:
    .incbin "orig/psx/SCUS_941.63", 0x39500, 0x4
.globl D_80048D04
D_80048D04:
    .incbin "orig/psx/SCUS_941.63", 0x39504, 0x4
.globl D_80048D08
D_80048D08:
    .incbin "orig/psx/SCUS_941.63", 0x39508, 0x4
.globl D_80048D0C
D_80048D0C:
    .incbin "orig/psx/SCUS_941.63", 0x3950C, 0x4
.globl D_80048D10
D_80048D10:
    .incbin "orig/psx/SCUS_941.63", 0x39510, 0x4
.globl D_80048D14
D_80048D14:
    .incbin "orig/psx/SCUS_941.63", 0x39514, 0x4
.globl D_80048D18
D_80048D18:
    .incbin "orig/psx/SCUS_941.63", 0x39518, 0x4
.globl D_80048D1C
D_80048D1C:
    .incbin "orig/psx/SCUS_941.63", 0x3951C, 0x4
.globl D_80048D20
D_80048D20:
    .incbin "orig/psx/SCUS_941.63", 0x39520, 0x4
.globl D_80048D24
D_80048D24:
    .incbin "orig/psx/SCUS_941.63", 0x39524, 0x4
.globl D_80048D28
D_80048D28:
    .incbin "orig/psx/SCUS_941.63", 0x39528, 0x4
.globl D_80048D2C
D_80048D2C:
    .incbin "orig/psx/SCUS_941.63", 0x3952C, 0x4
.globl D_80048D30
D_80048D30:
    .incbin "orig/psx/SCUS_941.63", 0x39530, 0x4
.globl D_80048D34
D_80048D34:
    .incbin "orig/psx/SCUS_941.63", 0x39534, 0x4
.globl D_80048D38
D_80048D38:
    .incbin "orig/psx/SCUS_941.63", 0x39538, 0x4
.globl D_80048D3C
D_80048D3C:
    .incbin "orig/psx/SCUS_941.63", 0x3953C, 0x4
.globl D_80048D40
D_80048D40:
    .incbin "orig/psx/SCUS_941.63", 0x39540, 0x4
.globl D_80048D44
D_80048D44:
    .incbin "orig/psx/SCUS_941.63", 0x39544, 0x4
.globl D_80048D48
D_80048D48:
    .incbin "orig/psx/SCUS_941.63", 0x39548, 0x4
.globl D_80048D4C
D_80048D4C:
    .incbin "orig/psx/SCUS_941.63", 0x3954C, 0x4
.globl D_80048D50
D_80048D50:
    .incbin "orig/psx/SCUS_941.63", 0x39550, 0x4
.globl D_80048D54
D_80048D54:
    .incbin "orig/psx/SCUS_941.63", 0x39554, 0x4
.globl D_80048D58
D_80048D58:
    .incbin "orig/psx/SCUS_941.63", 0x39558, 0x4
.globl D_80048D5C
D_80048D5C:
    .incbin "orig/psx/SCUS_941.63", 0x3955C, 0x4
.globl D_80048D60
D_80048D60:
    .incbin "orig/psx/SCUS_941.63", 0x39560, 0x4
.globl D_80048D64
D_80048D64:
    .incbin "orig/psx/SCUS_941.63", 0x39564, 0x4
.globl D_80048D68
D_80048D68:
    .incbin "orig/psx/SCUS_941.63", 0x39568, 0x4
.globl D_80048D6C
D_80048D6C:
    .incbin "orig/psx/SCUS_941.63", 0x3956C, 0x4
.globl D_80048D70
D_80048D70:
    .incbin "orig/psx/SCUS_941.63", 0x39570, 0x4
.globl D_80048D74
D_80048D74:
    .incbin "orig/psx/SCUS_941.63", 0x39574, 0x4
.globl D_80048D78
D_80048D78:
    .incbin "orig/psx/SCUS_941.63", 0x39578, 0xC
.globl battle_files
battle_files:
    .incbin "orig/psx/SCUS_941.63", 0x39584, 0x4
.globl D_80048D88
D_80048D88:
    .incbin "orig/psx/SCUS_941.63", 0x39588, 0x4C
.globl kernel_table_places
kernel_table_places:
    .word commandRecords
    .incbin "orig/psx/SCUS_941.63", 0x395D8, 0x20
.globl inflate_order_lengths
inflate_order_lengths:
    .incbin "orig/psx/SCUS_941.63", 0x395F8, 0x4C
.globl inflate_length_bases
inflate_length_bases:
    .incbin "orig/psx/SCUS_941.63", 0x39644, 0x40
.globl inflate_length_extras
inflate_length_extras:
    .incbin "orig/psx/SCUS_941.63", 0x39684, 0x40
.globl inflate_distance_bases
inflate_distance_bases:
    .incbin "orig/psx/SCUS_941.63", 0x396C4, 0x3C
.globl inflate_distance_extras
inflate_distance_extras:
    .incbin "orig/psx/SCUS_941.63", 0x39700, 0x3C
.globl inflate_bit_masks
inflate_bit_masks:
    .incbin "orig/psx/SCUS_941.63", 0x3973C, 0x24
.globl menu_program_files
menu_program_files:
    .incbin "orig/psx/SCUS_941.63", 0x39760, 0x88
.globl portrait_files
portrait_files:
    .incbin "orig/psx/SCUS_941.63", 0x397E8, 0x78
.globl materia_stat_changes
materia_stat_changes:
    .incbin "orig/psx/SCUS_941.63", 0x39860, 0x2
.globl D_80049062
D_80049062:
    .incbin "orig/psx/SCUS_941.63", 0x39862, 0x2
.globl D_80049064
D_80049064:
    .incbin "orig/psx/SCUS_941.63", 0x39864, 0x2
.globl D_80049066
D_80049066:
    .incbin "orig/psx/SCUS_941.63", 0x39866, 0x2
.globl D_80049068
D_80049068:
    .incbin "orig/psx/SCUS_941.63", 0x39868, 0x2
.globl D_8004906A
D_8004906A:
    .incbin "orig/psx/SCUS_941.63", 0x3986A, 0x2
.globl D_8004906C
D_8004906C:
    .incbin "orig/psx/SCUS_941.63", 0x3986C, 0x2
.globl D_8004906E
D_8004906E:
    .incbin "orig/psx/SCUS_941.63", 0x3986E, 0x142
.globl element_bits
element_bits:
    .incbin "orig/psx/SCUS_941.63", 0x399B0, 0x20
.globl characterRecordNumbers
characterRecordNumbers:
    .incbin "orig/psx/SCUS_941.63", 0x399D0, 0x38
.globl window_colours
window_colours:
    .incbin "orig/psx/SCUS_941.63", 0x39A08, 0x1
.globl chosenWindowGreen
chosenWindowGreen:
    .incbin "orig/psx/SCUS_941.63", 0x39A09, 0x1
.globl chosenWindowBlue
chosenWindowBlue:
    .incbin "orig/psx/SCUS_941.63", 0x39A0A, 0x1
.globl D_8004920B
D_8004920B:
    .incbin "orig/psx/SCUS_941.63", 0x39A0B, 0x1
.globl D_8004920C
D_8004920C:
    .incbin "orig/psx/SCUS_941.63", 0x39A0C, 0x1
.globl D_8004920D
D_8004920D:
    .incbin "orig/psx/SCUS_941.63", 0x39A0D, 0x1
.globl D_8004920E
D_8004920E:
    .incbin "orig/psx/SCUS_941.63", 0x39A0E, 0x1
.globl D_8004920F
D_8004920F:
    .incbin "orig/psx/SCUS_941.63", 0x39A0F, 0x1
.globl D_80049210
D_80049210:
    .incbin "orig/psx/SCUS_941.63", 0x39A10, 0x1
.globl D_80049211
D_80049211:
    .incbin "orig/psx/SCUS_941.63", 0x39A11, 0x1
.globl D_80049212
D_80049212:
    .incbin "orig/psx/SCUS_941.63", 0x39A12, 0x1
.globl D_80049213
D_80049213:
    .incbin "orig/psx/SCUS_941.63", 0x39A13, 0x1
.globl clock_digits
clock_digits:
    .incbin "orig/psx/SCUS_941.63", 0x39A14, 0x10
.globl powers_of_ten
powers_of_ten:
    .incbin "orig/psx/SCUS_941.63", 0x39A24, 0x24
.globl main_menu_titles
main_menu_titles:
    .incbin "orig/psx/SCUS_941.63", 0x39A48, 0xA8
.globl time_and_gil_labels
time_and_gil_labels:
    .incbin "orig/psx/SCUS_941.63", 0x39AF0, 0xC
.globl gil_word
gil_word:
    .incbin "orig/psx/SCUS_941.63", 0x39AFC, 0xC
.globl next_and_limit_labels
next_and_limit_labels:
    .incbin "orig/psx/SCUS_941.63", 0x39B08, 0xC
.globl limit_level_text
limit_level_text:
    .incbin "orig/psx/SCUS_941.63", 0x39B14, 0xC
.globl main_menu_message
main_menu_message:
    .incbin "orig/psx/SCUS_941.63", 0x39B20, 0x18
.globl level_up_text
level_up_text:
    .incbin "orig/psx/SCUS_941.63", 0x39B38, 0xC
.globl fury_text
fury_text:
    .incbin "orig/psx/SCUS_941.63", 0x39B44, 0xC
.globl sadness_text
sadness_text:
    .incbin "orig/psx/SCUS_941.63", 0x39B50, 0x34
.globl menu_message_colours
menu_message_colours:
    .incbin "orig/psx/SCUS_941.63", 0x39B84, 0xC
.globl hp_signs
hp_signs:
    .incbin "orig/psx/SCUS_941.63", 0x39B90, 0x8
.globl mp_signs
mp_signs:
    .incbin "orig/psx/SCUS_941.63", 0x39B98, 0x8
.globl level_signs
level_signs:
    .incbin "orig/psx/SCUS_941.63", 0x39BA0, 0x8
.globl menu_screen_starts
menu_screen_starts:
    .word OpenMainMenu
    .incbin "orig/psx/SCUS_941.63", 0x39BAC, 0x50
.globl menu_screen_runs
menu_screen_runs:
    .word RunMainMenuScreen
    .incbin "orig/psx/SCUS_941.63", 0x39C00, 0x50
.globl main_menu_line_screens
main_menu_line_screens:
    .incbin "orig/psx/SCUS_941.63", 0x39C50, 0xC
.globl main_menu_line_kinds
main_menu_line_kinds:
    .incbin "orig/psx/SCUS_941.63", 0x39C5C, 0x14
.globl results_hand_take_all_y
results_hand_take_all_y:
    .incbin "orig/psx/SCUS_941.63", 0x39C70, 0x1
.globl results_hand_items_y
results_hand_items_y:
    .incbin "orig/psx/SCUS_941.63", 0x39C71, 0x1
.globl results_hand_leave_y
results_hand_leave_y:
    .incbin "orig/psx/SCUS_941.63", 0x39C72, 0x2
.globl seconds_in_ten_hours
seconds_in_ten_hours:
    .incbin "orig/psx/SCUS_941.63", 0x39C74, 0x4
.globl seconds_in_hour
seconds_in_hour:
    .incbin "orig/psx/SCUS_941.63", 0x39C78, 0x4
.globl seconds_in_ten_minutes
seconds_in_ten_minutes:
    .incbin "orig/psx/SCUS_941.63", 0x39C7C, 0x4
.globl seconds_in_minute
seconds_in_minute:
    .incbin "orig/psx/SCUS_941.63", 0x39C80, 0x4
.globl seconds_in_ten
seconds_in_ten:
    .incbin "orig/psx/SCUS_941.63", 0x39C84, 0x4
.globl seconds_in_one
seconds_in_one:
    .incbin "orig/psx/SCUS_941.63", 0x39C88, 0x4
.globl limit_gauge_colours
limit_gauge_colours:
    .incbin "orig/psx/SCUS_941.63", 0x39C8C, 0x1
.globl D_8004948D
D_8004948D:
    .incbin "orig/psx/SCUS_941.63", 0x39C8D, 0x1
.globl D_8004948E
D_8004948E:
    .incbin "orig/psx/SCUS_941.63", 0x39C8E, 0x4
.globl D_80049492
D_80049492:
    .incbin "orig/psx/SCUS_941.63", 0x39C92, 0x1
.globl D_80049493
D_80049493:
    .incbin "orig/psx/SCUS_941.63", 0x39C93, 0x1
.globl D_80049494
D_80049494:
    .incbin "orig/psx/SCUS_941.63", 0x39C94, 0x10
.globl materia_worth
materia_worth:
    .incbin "orig/psx/SCUS_941.63", 0x39CA4, 0x5C
.globl stored_level_characters
stored_level_characters:
    .incbin "orig/psx/SCUS_941.63", 0x39D00, 0x20
.globl materia_kind_colours
materia_kind_colours:
    .incbin "orig/psx/SCUS_941.63", 0x39D20, 0x8
.globl materia_type_kinds
materia_type_kinds:
    .incbin "orig/psx/SCUS_941.63", 0x39D28, 0x10
.globl driver_time_first
driver_time_first:
    .incbin "orig/psx/SCUS_941.63", 0x39D38, 0x4
.globl driver_time_second
driver_time_second:
    .incbin "orig/psx/SCUS_941.63", 0x39D3C, 0x4
.globl driver_time_third
driver_time_third:
    .incbin "orig/psx/SCUS_941.63", 0x39D40, 0x4
.globl driver_time_last
driver_time_last:
    .incbin "orig/psx/SCUS_941.63", 0x39D44, 0x4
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
.globl D_80049654
D_80049654:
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
.globl D_800497B0
D_800497B0:
    .word CommandSongGoOn
.globl D_800497B4
D_800497B4:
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
.globl D_80049888
D_80049888:
    .word CommandSongTempo
.globl D_8004988C
D_8004988C:
    .word CommandSongTempoSlide
.globl D_80049890
D_80049890:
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
    .incbin "orig/psx/SCUS_941.63", 0x3A148, 0x60
.globl order_sizes_to_end
order_sizes_to_end:
    .incbin "orig/psx/SCUS_941.63", 0x3A1A8, 0x100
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
    .incbin "orig/psx/SCUS_941.63", 0x3A428, 0x18
.globl track_end_script
track_end_script:
    .incbin "orig/psx/SCUS_941.63", 0x3A440, 0x4
.globl pan_left
pan_left:
    .incbin "orig/psx/SCUS_941.63", 0x3A444, 0x80
.globl D_80049CC4
D_80049CC4:
    .incbin "orig/psx/SCUS_941.63", 0x3A4C4, 0x180
.globl pan_right
pan_right:
    .incbin "orig/psx/SCUS_941.63", 0x3A644, 0x10
.globl D_80049E54
D_80049E54:
    .incbin "orig/psx/SCUS_941.63", 0x3A654, 0x778
.globl swing_waves
swing_waves:
    .incbin "orig/psx/SCUS_941.63", 0x3ADCC, 0x40
.globl silent_samples
silent_samples:
    .incbin "orig/psx/SCUS_941.63", 0x3AE0C, 0x20
.globl model_set
model_set:
    .incbin "orig/psx/SCUS_941.63", 0x3AE2C, 0x4
.globl script_random_step
script_random_step:
    .incbin "orig/psx/SCUS_941.63", 0x3AE30, 0x4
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
.globl D_8004A654
D_8004A654:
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
.globl D_8004A688
D_8004A688:
    .incbin "orig/psx/SCUS_941.63", 0x3AE88, 0x4
.globl D_8004A68C
D_8004A68C:
    .incbin "orig/psx/SCUS_941.63", 0x3AE8C, 0x4
.globl D_8004A690
D_8004A690:
    .incbin "orig/psx/SCUS_941.63", 0x3AE90, 0x4
.globl D_8004A694
D_8004A694:
    .incbin "orig/psx/SCUS_941.63", 0x3AE94, 0x4
.globl D_8004A698
D_8004A698:
    .incbin "orig/psx/SCUS_941.63", 0x3AE98, 0x4
.globl D_8004A69C
D_8004A69C:
    .incbin "orig/psx/SCUS_941.63", 0x3AE9C, 0x8
.globl D_8004A6A4
D_8004A6A4:
    .incbin "orig/psx/SCUS_941.63", 0x3AEA4, 0x4
.globl D_8004A6A8
D_8004A6A8:
    .incbin "orig/psx/SCUS_941.63", 0x3AEA8, 0x2
.globl D_8004A6AA
D_8004A6AA:
    .incbin "orig/psx/SCUS_941.63", 0x3AEAA, 0x2
.globl D_8004A6AC
D_8004A6AC:
    .incbin "orig/psx/SCUS_941.63", 0x3AEAC, 0x4
.globl D_8004A6B0
D_8004A6B0:
    .incbin "orig/psx/SCUS_941.63", 0x3AEB0, 0x4
.globl D_8004A6B4
D_8004A6B4:
    .incbin "orig/psx/SCUS_941.63", 0x3AEB4, 0x4
.globl D_8004A6B8
D_8004A6B8:
    .incbin "orig/psx/SCUS_941.63", 0x3AEB8, 0x32
.globl D_8004A6EA
D_8004A6EA:
    .incbin "orig/psx/SCUS_941.63", 0x3AEEA, 0x2
.globl D_8004A6EC
D_8004A6EC:
    .incbin "orig/psx/SCUS_941.63", 0x3AEEC, 0x400
.globl D_8004AAEC
D_8004AAEC:
    .incbin "orig/psx/SCUS_941.63", 0x3B2EC, 0x4
.globl D_8004AAF0
D_8004AAF0:
    .incbin "orig/psx/SCUS_941.63", 0x3B2F0, 0x4
.globl D_8004AAF4
D_8004AAF4:
    .incbin "orig/psx/SCUS_941.63", 0x3B2F4, 0x4
.globl D_8004AAF8
D_8004AAF8:
    .incbin "orig/psx/SCUS_941.63", 0x3B2F8, 0x4
.globl D_8004AAFC
D_8004AAFC:
    .incbin "orig/psx/SCUS_941.63", 0x3B2FC, 0x4
.globl D_8004AB00
D_8004AB00:
    .incbin "orig/psx/SCUS_941.63", 0x3B300, 0x4
.globl D_8004AB04
D_8004AB04:
    .incbin "orig/psx/SCUS_941.63", 0x3B304, 0x4
.globl D_8004AB08
D_8004AB08:
    .incbin "orig/psx/SCUS_941.63", 0x3B308, 0x4
.globl D_8004AB0C
D_8004AB0C:
    .incbin "orig/psx/SCUS_941.63", 0x3B30C, 0x4
.globl D_8004AB10
D_8004AB10:
    .incbin "orig/psx/SCUS_941.63", 0x3B310, 0x4
.globl D_8004AB14
D_8004AB14:
    .incbin "orig/psx/SCUS_941.63", 0x3B314, 0x4
.globl D_8004AB18
D_8004AB18:
    .incbin "orig/psx/SCUS_941.63", 0x3B318, 0x4
.globl D_8004AB1C
D_8004AB1C:
    .incbin "orig/psx/SCUS_941.63", 0x3B31C, 0x4
.globl D_8004AB20
D_8004AB20:
    .incbin "orig/psx/SCUS_941.63", 0x3B320, 0x4
.globl D_8004AB24
D_8004AB24:
    .incbin "orig/psx/SCUS_941.63", 0x3B324, 0x4
.globl D_8004AB28
D_8004AB28:
    .incbin "orig/psx/SCUS_941.63", 0x3B328, 0x4
.globl D_8004AB2C
D_8004AB2C:
    .incbin "orig/psx/SCUS_941.63", 0x3B32C, 0x4
.globl D_8004AB30
D_8004AB30:
    .incbin "orig/psx/SCUS_941.63", 0x3B330, 0x4
.globl D_8004AB34
D_8004AB34:
    .incbin "orig/psx/SCUS_941.63", 0x3B334, 0x10
.globl D_8004AB44
D_8004AB44:
    .incbin "orig/psx/SCUS_941.63", 0x3B344, 0x4
.globl D_8004AB48
D_8004AB48:
    .incbin "orig/psx/SCUS_941.63", 0x3B348, 0x4
.globl D_8004AB4C
D_8004AB4C:
    .incbin "orig/psx/SCUS_941.63", 0x3B34C, 0x4
.globl D_8004AB50
D_8004AB50:
    .incbin "orig/psx/SCUS_941.63", 0x3B350, 0x4
.globl D_8004AB54
D_8004AB54:
    .incbin "orig/psx/SCUS_941.63", 0x3B354, 0x4
.globl D_8004AB58
D_8004AB58:
    .incbin "orig/psx/SCUS_941.63", 0x3B358, 0x4
.globl D_8004AB5C
D_8004AB5C:
    .incbin "orig/psx/SCUS_941.63", 0x3B35C, 0x50
.globl D_8004ABAC
D_8004ABAC:
    .incbin "orig/psx/SCUS_941.63", 0x3B3AC, 0x2A8
.globl D_8004AE54
D_8004AE54:
    .incbin "orig/psx/SCUS_941.63", 0x3B654, 0x804
.globl D_8004B658
D_8004B658:
    .incbin "orig/psx/SCUS_941.63", 0x3BE58, 0x10
.globl D_8004B668
D_8004B668:
    .incbin "orig/psx/SCUS_941.63", 0x3BE68, 0x194
.globl D_8004B7FC
D_8004B7FC:
    .incbin "orig/psx/SCUS_941.63", 0x3BFFC, 0x18C
.globl D_8004B988
D_8004B988:
    .incbin "orig/psx/SCUS_941.63", 0x3C188, 0xC
.globl D_8004B994
D_8004B994:
    .incbin "orig/psx/SCUS_941.63", 0x3C194, 0x4
.globl D_8004B998
D_8004B998:
    .incbin "orig/psx/SCUS_941.63", 0x3C198, 0x280
.globl D_8004BC18
D_8004BC18:
    .incbin "orig/psx/SCUS_941.63", 0x3C418, 0x31
.globl D_8004BC49
D_8004BC49:
    .incbin "orig/psx/SCUS_941.63", 0x3C449, 0x4F
.globl sin_cos_rows
sin_cos_rows:
    .incbin "orig/psx/SCUS_941.63", 0x3C498, 0x400
.globl D_8004C098
D_8004C098:
    .incbin "orig/psx/SCUS_941.63", 0x3C898, 0x2
.globl D_8004C09A
D_8004C09A:
    .incbin "orig/psx/SCUS_941.63", 0x3C89A, 0x37FE
.globl D_8004F898
D_8004F898:
    .incbin "orig/psx/SCUS_941.63", 0x40098, 0x2
.globl D_8004F89A
D_8004F89A:
    .incbin "orig/psx/SCUS_941.63", 0x4009A, 0x3FE
.globl arctangents
arctangents:
    .incbin "orig/psx/SCUS_941.63", 0x40498, 0x804
.globl D_8005049C
D_8005049C:
    .incbin "orig/psx/SCUS_941.63", 0x40C9C, 0x4
.globl D_800504A0
D_800504A0:
    .incbin "orig/psx/SCUS_941.63", 0x40CA0, 0x4
.globl D_800504A4
D_800504A4:
    .incbin "orig/psx/SCUS_941.63", 0x40CA4, 0x4
.globl D_800504A8
D_800504A8:
    .incbin "orig/psx/SCUS_941.63", 0x40CA8, 0x4
.globl D_800504AC
D_800504AC:
    .incbin "orig/psx/SCUS_941.63", 0x40CAC, 0x2
.globl D_800504AE
D_800504AE:
    .incbin "orig/psx/SCUS_941.63", 0x40CAE, 0x2
.globl D_800504B0
D_800504B0:
    .incbin "orig/psx/SCUS_941.63", 0x40CB0, 0x2C
.globl D_800504DC
D_800504DC:
    .incbin "orig/psx/SCUS_941.63", 0x40CDC, 0x2
.globl D_800504DE
D_800504DE:
    .incbin "orig/psx/SCUS_941.63", 0x40CDE, 0x2
.globl D_800504E0
D_800504E0:
    .incbin "orig/psx/SCUS_941.63", 0x40CE0, 0x8
.globl D_800504E8
D_800504E8:
    .incbin "orig/psx/SCUS_941.63", 0x40CE8, 0x1034
    .word setIntr
    .word startIntr
    .word stopIntr
    .incbin "orig/psx/SCUS_941.63", 0x41D28, 0x4
    .word restartIntr
    .word D_800504AC
.globl D_80051534
D_80051534:
    .incbin "orig/psx/SCUS_941.63", 0x41D34, 0x4
.globl D_80051538
D_80051538:
    .incbin "orig/psx/SCUS_941.63", 0x41D38, 0x4
.globl D_8005153C
D_8005153C:
    .incbin "orig/psx/SCUS_941.63", 0x41D3C, 0x4
.globl D_80051540
D_80051540:
    .incbin "orig/psx/SCUS_941.63", 0x41D40, 0x4
.globl D_80051544
D_80051544:
    .incbin "orig/psx/SCUS_941.63", 0x41D44, 0x4
.globl D_80051548
D_80051548:
    .incbin "orig/psx/SCUS_941.63", 0x41D48, 0x20
.globl D_80051568
D_80051568:
    .incbin "orig/psx/SCUS_941.63", 0x41D68, 0x4
.globl D_8005156C
D_8005156C:
    .incbin "orig/psx/SCUS_941.63", 0x41D6C, 0x4
.globl D_80051570
D_80051570:
    .incbin "orig/psx/SCUS_941.63", 0x41D70, 0x4
.globl D_80051574
D_80051574:
    .incbin "orig/psx/SCUS_941.63", 0x41D74, 0x20
.globl D_80051594
D_80051594:
    .incbin "orig/psx/SCUS_941.63", 0x41D94, 0x14
.globl D_800515A8
D_800515A8:
    .incbin "orig/psx/SCUS_941.63", 0x41DA8, 0x80
.globl D_80051628
D_80051628:
    .incbin "orig/psx/SCUS_941.63", 0x41E28, 0x4
.globl D_8005162C
D_8005162C:
    .incbin "orig/psx/SCUS_941.63", 0x41E2C, 0x8
.globl D_80051634
D_80051634:
    .incbin "orig/psx/SCUS_941.63", 0x41E34, 0x4
.globl D_80051638
D_80051638:
    .incbin "orig/psx/SCUS_941.63", 0x41E38, 0x4
.globl D_8005163C
D_8005163C:
    .incbin "orig/psx/SCUS_941.63", 0x41E3C, 0x4
.globl D_80051640
D_80051640:
    .incbin "orig/psx/SCUS_941.63", 0x41E40, 0x4
.globl D_80051644
D_80051644:
    .incbin "orig/psx/SCUS_941.63", 0x41E44, 0x4
.globl D_80051648
D_80051648:
    .incbin "orig/psx/SCUS_941.63", 0x41E48, 0x1
.globl D_80051649
D_80051649:
    .incbin "orig/psx/SCUS_941.63", 0x41E49, 0x3
.globl D_8005164C
D_8005164C:
    .incbin "orig/psx/SCUS_941.63", 0x41E4C, 0x80
.globl D_800516CC
D_800516CC:
    .incbin "orig/psx/SCUS_941.63", 0x41ECC, 0x20
.globl D_800516EC
D_800516EC:
    .incbin "orig/psx/SCUS_941.63", 0x41EEC, 0x80
.globl D_8005176C
D_8005176C:
    .incbin "orig/psx/SCUS_941.63", 0x41F6C, 0x80
.globl D_800517EC
D_800517EC:
    .incbin "orig/psx/SCUS_941.63", 0x41FEC, 0x80
.globl D_8005186C
D_8005186C:
    .incbin "orig/psx/SCUS_941.63", 0x4206C, 0x64
.globl D_800518D0
D_800518D0:
    .incbin "orig/psx/SCUS_941.63", 0x420D0, 0x1C
.globl D_800518EC
D_800518EC:
    .incbin "orig/psx/SCUS_941.63", 0x420EC, 0x4
.globl D_800518F0
D_800518F0:
    .incbin "orig/psx/SCUS_941.63", 0x420F0, 0x4
.globl D_800518F4
D_800518F4:
    .incbin "orig/psx/SCUS_941.63", 0x420F4, 0x4
.globl D_800518F8
D_800518F8:
    .incbin "orig/psx/SCUS_941.63", 0x420F8, 0x4
.globl D_800518FC
D_800518FC:
    .incbin "orig/psx/SCUS_941.63", 0x420FC, 0x4
.globl D_80051900
D_80051900:
    .incbin "orig/psx/SCUS_941.63", 0x42100, 0x4
.globl D_80051904
D_80051904:
    .incbin "orig/psx/SCUS_941.63", 0x42104, 0x1
.globl D_80051905
D_80051905:
    .incbin "orig/psx/SCUS_941.63", 0x42105, 0x1
.globl D_80051906
D_80051906:
    .incbin "orig/psx/SCUS_941.63", 0x42106, 0x2
.globl D_80051908
D_80051908:
    .word D_80051904
    .word D_8006E120
    .word D_80051649
    .word D_80051638
    .word D_80051644
    .incbin "orig/psx/SCUS_941.63", 0x4211C, 0x4
.globl D_80051920
D_80051920:
    .incbin "orig/psx/SCUS_941.63", 0x42120, 0x4
.globl D_80051924
D_80051924:
    .incbin "orig/psx/SCUS_941.63", 0x42124, 0x4
.globl D_80051928
D_80051928:
    .incbin "orig/psx/SCUS_941.63", 0x42128, 0x4
.globl D_8005192C
D_8005192C:
    .incbin "orig/psx/SCUS_941.63", 0x4212C, 0x4
.globl D_80051930
D_80051930:
    .incbin "orig/psx/SCUS_941.63", 0x42130, 0x4
.globl D_80051934
D_80051934:
    .incbin "orig/psx/SCUS_941.63", 0x42134, 0x4
.globl D_80051938
D_80051938:
    .incbin "orig/psx/SCUS_941.63", 0x42138, 0x14
.globl D_8005194C
D_8005194C:
    .incbin "orig/psx/SCUS_941.63", 0x4214C, 0xC
.globl D_80051958
D_80051958:
    .incbin "orig/psx/SCUS_941.63", 0x42158, 0x64
.globl D_800519BC
D_800519BC:
    .incbin "orig/psx/SCUS_941.63", 0x421BC, 0x8
.globl D_800519C4
D_800519C4:
    .incbin "orig/psx/SCUS_941.63", 0x421C4, 0x4
.globl D_800519C8
D_800519C8:
    .incbin "orig/psx/SCUS_941.63", 0x421C8, 0x4
.globl D_800519CC
D_800519CC:
    .incbin "orig/psx/SCUS_941.63", 0x421CC, 0x4
.globl D_800519D0
D_800519D0:
    .incbin "orig/psx/SCUS_941.63", 0x421D0, 0x4
.globl D_800519D4
D_800519D4:
    .incbin "orig/psx/SCUS_941.63", 0x421D4, 0x4
.globl D_800519D8
D_800519D8:
    .incbin "orig/psx/SCUS_941.63", 0x421D8, 0x4
.globl D_800519DC
D_800519DC:
    .incbin "orig/psx/SCUS_941.63", 0x421DC, 0x10
.globl D_800519EC
D_800519EC:
    .incbin "orig/psx/SCUS_941.63", 0x421EC, 0x18
.globl D_80051A04
D_80051A04:
    .incbin "orig/psx/SCUS_941.63", 0x42204, 0x18
.globl D_80051A1C
D_80051A1C:
    .incbin "orig/psx/SCUS_941.63", 0x4221C, 0x4
.globl D_80051A20
D_80051A20:
    .incbin "orig/psx/SCUS_941.63", 0x42220, 0x4
.globl D_80051A24
D_80051A24:
    .incbin "orig/psx/SCUS_941.63", 0x42224, 0x4
.globl D_80051A28
D_80051A28:
    .incbin "orig/psx/SCUS_941.63", 0x42228, 0x4
.globl D_80051A2C
D_80051A2C:
    .incbin "orig/psx/SCUS_941.63", 0x4222C, 0x4
.globl D_80051A30
D_80051A30:
    .incbin "orig/psx/SCUS_941.63", 0x42230, 0x4
.globl D_80051A34
D_80051A34:
    .incbin "orig/psx/SCUS_941.63", 0x42234, 0x4
.globl D_80051A38
D_80051A38:
    .incbin "orig/psx/SCUS_941.63", 0x42238, 0x4
.globl D_80051A3C
D_80051A3C:
    .incbin "orig/psx/SCUS_941.63", 0x4223C, 0x4
.globl D_80051A40
D_80051A40:
    .incbin "orig/psx/SCUS_941.63", 0x42240, 0x4
.globl D_80051A44
D_80051A44:
    .incbin "orig/psx/SCUS_941.63", 0x42244, 0x4
.globl D_80051A48
D_80051A48:
    .incbin "orig/psx/SCUS_941.63", 0x42248, 0x4
.globl D_80051A4C
D_80051A4C:
    .incbin "orig/psx/SCUS_941.63", 0x4224C, 0x4
.globl D_80051A50
D_80051A50:
    .incbin "orig/psx/SCUS_941.63", 0x42250, 0x40
.globl D_80051A90
D_80051A90:
    .incbin "orig/psx/SCUS_941.63", 0x42290, 0x40
.globl D_80051AD0
D_80051AD0:
    .incbin "orig/psx/SCUS_941.63", 0x422D0, 0x4
.globl D_80051AD4
D_80051AD4:
    .incbin "orig/psx/SCUS_941.63", 0x422D4, 0x80
.globl D_80051B54
D_80051B54:
    .incbin "orig/psx/SCUS_941.63", 0x42354, 0x4
.globl D_80051B58
D_80051B58:
    .incbin "orig/psx/SCUS_941.63", 0x42358, 0x4
.globl D_80051B5C
D_80051B5C:
    .incbin "orig/psx/SCUS_941.63", 0x4235C, 0x4
.globl D_80051B60
D_80051B60:
    .incbin "orig/psx/SCUS_941.63", 0x42360, 0x4
.globl D_80051B64
D_80051B64:
    .incbin "orig/psx/SCUS_941.63", 0x42364, 0x4
.globl D_80051B68
D_80051B68:
    .incbin "orig/psx/SCUS_941.63", 0x42368, 0x1C
.globl D_80051B84
D_80051B84:
    .incbin "orig/psx/SCUS_941.63", 0x42384, 0x4
.globl D_80051B88
D_80051B88:
    .incbin "orig/psx/SCUS_941.63", 0x42388, 0x4
.globl D_80051B8C
D_80051B8C:
    .incbin "orig/psx/SCUS_941.63", 0x4238C, 0x804
.globl D_80052390
D_80052390:
    .incbin "orig/psx/SCUS_941.63", 0x42B90, 0x10000
.globl D_80062390
D_80062390:
    .incbin "orig/psx/SCUS_941.63", 0x52B90, 0x188

# @data main 80062520 D_80062520
.section .data.D_80062520, "aw", @progbits
.globl D_80062520
D_80062520:
    .incbin "orig/psx/SCUS_941.63", 0x52D20, 0x670
.globl D_80062B90
D_80062B90:
    .incbin "orig/psx/SCUS_941.63", 0x53390, 0x4
.globl D_80062B94
D_80062B94:
    .incbin "orig/psx/SCUS_941.63", 0x53394, 0x4
.globl D_80062B98
D_80062B98:
    .incbin "orig/psx/SCUS_941.63", 0x53398, 0x10
.globl D_80062BA8
D_80062BA8:
    .incbin "orig/psx/SCUS_941.63", 0x533A8, 0xC
.globl D_80062BB4
D_80062BB4:
    .incbin "orig/psx/SCUS_941.63", 0x533B4, 0x4
.globl D_80062BB8
D_80062BB8:
    .incbin "orig/psx/SCUS_941.63", 0x533B8, 0x4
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
.globl D_80062BF8
D_80062BF8:
    .word D_80062BB8
.globl D_80062BFC
D_80062BFC:
    .word printf
.globl D_80062C00
D_80062C00:
    .incbin "orig/psx/SCUS_941.63", 0x53400, 0x1
.globl D_80062C01
D_80062C01:
    .incbin "orig/psx/SCUS_941.63", 0x53401, 0x1
.globl D_80062C02
D_80062C02:
    .incbin "orig/psx/SCUS_941.63", 0x53402, 0x1
.globl D_80062C03
D_80062C03:
    .incbin "orig/psx/SCUS_941.63", 0x53403, 0x1
.globl D_80062C04
D_80062C04:
    .incbin "orig/psx/SCUS_941.63", 0x53404, 0x2
.globl D_80062C06
D_80062C06:
    .incbin "orig/psx/SCUS_941.63", 0x53406, 0x2
.globl D_80062C08
D_80062C08:
    .incbin "orig/psx/SCUS_941.63", 0x53408, 0x4
.globl D_80062C0C
D_80062C0C:
    .incbin "orig/psx/SCUS_941.63", 0x5340C, 0x4
.globl D_80062C10
D_80062C10:
    .incbin "orig/psx/SCUS_941.63", 0x53410, 0x5C
.globl D_80062C6C
D_80062C6C:
    .incbin "orig/psx/SCUS_941.63", 0x5346C, 0x4
.globl D_80062C70
D_80062C70:
    .incbin "orig/psx/SCUS_941.63", 0x53470, 0x4
.globl D_80062C74
D_80062C74:
    .incbin "orig/psx/SCUS_941.63", 0x53474, 0x4
.globl D_80062C78
D_80062C78:
    .incbin "orig/psx/SCUS_941.63", 0x53478, 0x4
.globl D_80062C7C
D_80062C7C:
    .incbin "orig/psx/SCUS_941.63", 0x5347C, 0x4
.globl D_80062C80
D_80062C80:
    .incbin "orig/psx/SCUS_941.63", 0x53480, 0x14
.globl D_80062C94
D_80062C94:
    .incbin "orig/psx/SCUS_941.63", 0x53494, 0x1C
.globl D_80062CB0
D_80062CB0:
    .incbin "orig/psx/SCUS_941.63", 0x534B0, 0x4
.globl D_80062CB4
D_80062CB4:
    .incbin "orig/psx/SCUS_941.63", 0x534B4, 0x4
.globl D_80062CB8
D_80062CB8:
    .incbin "orig/psx/SCUS_941.63", 0x534B8, 0x4
.globl D_80062CBC
D_80062CBC:
    .incbin "orig/psx/SCUS_941.63", 0x534BC, 0x14
.globl D_80062CD0
D_80062CD0:
    .incbin "orig/psx/SCUS_941.63", 0x534D0, 0x4
.globl D_80062CD4
D_80062CD4:
    .incbin "orig/psx/SCUS_941.63", 0x534D4, 0x4
.globl D_80062CD8
D_80062CD8:
    .incbin "orig/psx/SCUS_941.63", 0x534D8, 0x4
.globl D_80062CDC
D_80062CDC:
    .incbin "orig/psx/SCUS_941.63", 0x534DC, 0x4
.globl D_80062CE0
D_80062CE0:
    .incbin "orig/psx/SCUS_941.63", 0x534E0, 0x4
.globl D_80062CE4
D_80062CE4:
    .incbin "orig/psx/SCUS_941.63", 0x534E4, 0x4
.globl D_80062CE8
D_80062CE8:
    .incbin "orig/psx/SCUS_941.63", 0x534E8, 0x4
.globl D_80062CEC
D_80062CEC:
    .incbin "orig/psx/SCUS_941.63", 0x534EC, 0x4
.globl D_80062CF0
D_80062CF0:
    .incbin "orig/psx/SCUS_941.63", 0x534F0, 0x4
.globl D_80062CF4
D_80062CF4:
    .incbin "orig/psx/SCUS_941.63", 0x534F4, 0x4
.globl D_80062CF8
D_80062CF8:
    .incbin "orig/psx/SCUS_941.63", 0x534F8, 0x4
.globl D_80062CFC
D_80062CFC:
    .incbin "orig/psx/SCUS_941.63", 0x534FC, 0x8
.globl D_80062D04
D_80062D04:
    .incbin "orig/psx/SCUS_941.63", 0x53504, 0x4
.globl D_80062D08
D_80062D08:
    .incbin "orig/psx/SCUS_941.63", 0x53508, 0x4
.globl D_80062D0C
D_80062D0C:
    .incbin "orig/psx/SCUS_941.63", 0x5350C, 0x4
.globl D_80062D10
D_80062D10:
    .incbin "orig/psx/SCUS_941.63", 0x53510, 0x4
.globl D_80062D14
D_80062D14:
    .incbin "orig/psx/SCUS_941.63", 0x53514, 0x4
.globl D_80062D18
D_80062D18:
    .incbin "orig/psx/SCUS_941.63", 0x53518, 0x4
.globl D_80062D1C
D_80062D1C:
    .incbin "orig/psx/SCUS_941.63", 0x5351C, 0x4
.globl D_80062D20
D_80062D20:
    .incbin "orig/psx/SCUS_941.63", 0x53520, 0x4
.globl D_80062D24
D_80062D24:
    .incbin "orig/psx/SCUS_941.63", 0x53524, 0x4
.globl D_80062D28
D_80062D28:
    .incbin "orig/psx/SCUS_941.63", 0x53528, 0x4
.globl D_80062D2C
D_80062D2C:
    .incbin "orig/psx/SCUS_941.63", 0x5352C, 0x4
.globl D_80062D30
D_80062D30:
    .incbin "orig/psx/SCUS_941.63", 0x53530, 0x4
.globl stack_size
stack_size:
    .incbin "orig/psx/SCUS_941.63", 0x53534, 0x10
.globl swirl_copy_area
swirl_copy_area:
    .incbin "orig/psx/SCUS_941.63", 0x53544, 0x8
.globl random_word_count
random_word_count:
    .incbin "orig/psx/SCUS_941.63", 0x5354C, 0x4
.globl no_text
no_text:
    .incbin "orig/psx/SCUS_941.63", 0x53550, 0x4
.globl inflate_memory_used
inflate_memory_used:
    .incbin "orig/psx/SCUS_941.63", 0x53554, 0x4
.globl inflate_length_bits
inflate_length_bits:
    .incbin "orig/psx/SCUS_941.63", 0x53558, 0x4
.globl inflate_distance_bits
inflate_distance_bits:
    .incbin "orig/psx/SCUS_941.63", 0x5355C, 0x4
.globl menu_pad_repeating
menu_pad_repeating:
    .incbin "orig/psx/SCUS_941.63", 0x53560, 0x2
.globl menu_pad2_repeating
menu_pad2_repeating:
    .incbin "orig/psx/SCUS_941.63", 0x53562, 0x2
.globl menu_pad_wait
menu_pad_wait:
    .incbin "orig/psx/SCUS_941.63", 0x53564, 0x2
.globl menu_pad2_wait
menu_pad2_wait:
    .incbin "orig/psx/SCUS_941.63", 0x53566, 0x2
.globl battle_pad_repeating
battle_pad_repeating:
    .incbin "orig/psx/SCUS_941.63", 0x53568, 0x2
.globl battle_pad2_repeating
battle_pad2_repeating:
    .incbin "orig/psx/SCUS_941.63", 0x5356A, 0x2
.globl battle_pad_wait
battle_pad_wait:
    .incbin "orig/psx/SCUS_941.63", 0x5356C, 0x2
.globl battle_pad2_wait
battle_pad2_wait:
    .incbin "orig/psx/SCUS_941.63", 0x5356E, 0x2
.globl pads_started
pads_started:
    .incbin "orig/psx/SCUS_941.63", 0x53570, 0x1
.globl button_script_text_open
button_script_text_open:
    .incbin "orig/psx/SCUS_941.63", 0x53571, 0x1
.globl button_script_text_x
button_script_text_x:
    .incbin "orig/psx/SCUS_941.63", 0x53572, 0x2
.globl button_script_text_y
button_script_text_y:
    .incbin "orig/psx/SCUS_941.63", 0x53574, 0x4
.globl heldButtons
heldButtons:
    .incbin "orig/psx/SCUS_941.63", 0x53578, 0x2
.globl menu_pad_before
menu_pad_before:
    .incbin "orig/psx/SCUS_941.63", 0x5357A, 0x2
.globl menu_pad_pressed
menu_pad_pressed:
    .incbin "orig/psx/SCUS_941.63", 0x5357C, 0x2
.globl menu_pad_repeated
menu_pad_repeated:
    .incbin "orig/psx/SCUS_941.63", 0x5357E, 0x2
.globl menu_pad2_held
menu_pad2_held:
    .incbin "orig/psx/SCUS_941.63", 0x53580, 0x2
.globl menu_pad2_before
menu_pad2_before:
    .incbin "orig/psx/SCUS_941.63", 0x53582, 0x2
.globl menu_pad2_pressed
menu_pad2_pressed:
    .incbin "orig/psx/SCUS_941.63", 0x53584, 0x2
.globl menu_pad2_repeated
menu_pad2_repeated:
    .incbin "orig/psx/SCUS_941.63", 0x53586, 0x2
.globl battle_pad_held
battle_pad_held:
    .incbin "orig/psx/SCUS_941.63", 0x53588, 0x2
.globl battle_pad_before
battle_pad_before:
    .incbin "orig/psx/SCUS_941.63", 0x5358A, 0x2
.globl battle_pad_pressed
battle_pad_pressed:
    .incbin "orig/psx/SCUS_941.63", 0x5358C, 0x2
.globl battle_pad_repeated
battle_pad_repeated:
    .incbin "orig/psx/SCUS_941.63", 0x5358E, 0x2
.globl battle_pad2_held
battle_pad2_held:
    .incbin "orig/psx/SCUS_941.63", 0x53590, 0x2
.globl battle_pad2_before
battle_pad2_before:
    .incbin "orig/psx/SCUS_941.63", 0x53592, 0x2
.globl battle_pad2_pressed
battle_pad2_pressed:
    .incbin "orig/psx/SCUS_941.63", 0x53594, 0x2
.globl battle_pad2_repeated
battle_pad2_repeated:
    .incbin "orig/psx/SCUS_941.63", 0x53596, 0x2
.globl battle_paused
battle_paused:
    .incbin "orig/psx/SCUS_941.63", 0x53598, 0x1
.globl isBattlePaused
isBattlePaused:
    .incbin "orig/psx/SCUS_941.63", 0x53599, 0x3
.globl materia_menu_is_open
materia_menu_is_open:
    .incbin "orig/psx/SCUS_941.63", 0x5359C, 0x18
.globl window_text_colour
window_text_colour:
    .incbin "orig/psx/SCUS_941.63", 0x535B4, 0x2
.globl window_text_blinks
window_text_blinks:
    .incbin "orig/psx/SCUS_941.63", 0x535B6, 0x2
.globl window_text_rainbow
window_text_rainbow:
    .incbin "orig/psx/SCUS_941.63", 0x535B8, 0x2
.globl window_frame_count
window_frame_count:
    .incbin "orig/psx/SCUS_941.63", 0x535BA, 0x2
.globl window_letters_left
window_letters_left:
    .incbin "orig/psx/SCUS_941.63", 0x535BC, 0x4
.globl window_text_see_through
window_text_see_through:
    .incbin "orig/psx/SCUS_941.63", 0x535C0, 0x4
.globl window_text_equal_width
window_text_equal_width:
    .incbin "orig/psx/SCUS_941.63", 0x535C4, 0x4
.globl window_ground_see_through
window_ground_see_through:
    .incbin "orig/psx/SCUS_941.63", 0x535C8, 0x4
.globl card_events_open
card_events_open:
    .incbin "orig/psx/SCUS_941.63", 0x535CC, 0x4
.globl last_menu_screen
last_menu_screen:
    .incbin "orig/psx/SCUS_941.63", 0x535D0, 0x4
.globl menu_screen
menu_screen:
    .incbin "orig/psx/SCUS_941.63", 0x535D4, 0x4
.globl results_state
results_state:
    .incbin "orig/psx/SCUS_941.63", 0x535D8, 0x2
.globl results_counting
results_counting:
    .incbin "orig/psx/SCUS_941.63", 0x535DA, 0x1
.globl menu_message_state
menu_message_state:
    .incbin "orig/psx/SCUS_941.63", 0x535DB, 0x1
.globl menu_message_text_colour
menu_message_text_colour:
    .incbin "orig/psx/SCUS_941.63", 0x535DC, 0x4
.globl menu_message_time
menu_message_time:
    .incbin "orig/psx/SCUS_941.63", 0x535E0, 0x4
.globl menu_message_has_place
menu_message_has_place:
    .incbin "orig/psx/SCUS_941.63", 0x535E4, 0x1
.globl menu_message_step
menu_message_step:
    .incbin "orig/psx/SCUS_941.63", 0x535E5, 0x1
.globl menu_message_x
menu_message_x:
    .incbin "orig/psx/SCUS_941.63", 0x535E6, 0x2
.globl menu_message_y
menu_message_y:
    .incbin "orig/psx/SCUS_941.63", 0x535E8, 0x4
.globl menu_program_place
menu_program_place:
    .incbin "orig/psx/SCUS_941.63", 0x535EC, 0x4
.globl menu_title_height
menu_title_height:
    .incbin "orig/psx/SCUS_941.63", 0x535F0, 0x8
.globl menu_transition
menu_transition:
    .incbin "orig/psx/SCUS_941.63", 0x535F8, 0x4
.globl most_letters
most_letters:
    .incbin "orig/psx/SCUS_941.63", 0x535FC, 0x1
.globl menu_draw_flag
menu_draw_flag:
    .incbin "orig/psx/SCUS_941.63", 0x535FD, 0x3
.globl driver_timer_event
driver_timer_event:
    .incbin "orig/psx/SCUS_941.63", 0x53600, 0x4
.globl driver_time_sum
driver_time_sum:
    .incbin "orig/psx/SCUS_941.63", 0x53604, 0x4
.globl samples_under_way
samples_under_way:
    .incbin "orig/psx/SCUS_941.63", 0x53608, 0x2
.globl driver_tick_count
driver_tick_count:
    .incbin "orig/psx/SCUS_941.63", 0x5360A, 0x2
.globl cleared_memory
cleared_memory:
    .incbin "orig/psx/SCUS_941.63", 0x5360C, 0x4
.globl random_places
random_places:
    .incbin "orig/psx/SCUS_941.63", 0x53610, 0x8
.globl random_place
random_place:
    .incbin "orig/psx/SCUS_941.63", 0x53618, 0x4
.globl text_section_count
text_section_count:
    .incbin "orig/psx/SCUS_941.63", 0x5361C, 0x4
.globl text_memory_used
text_memory_used:
    .incbin "orig/psx/SCUS_941.63", 0x53620, 0x4
.globl experience_count_steps
experience_count_steps:
    .incbin "orig/psx/SCUS_941.63", 0x53624, 0x4
.globl experience_count_done
experience_count_done:
    .incbin "orig/psx/SCUS_941.63", 0x53628, 0x4
.globl experience_hidden_levels
experience_hidden_levels:
    .incbin "orig/psx/SCUS_941.63", 0x5362C, 0x4
.globl archive_next
archive_next:
    .incbin "orig/psx/SCUS_941.63", 0x53630, 0x4
.globl inflate_written
inflate_written:
    .incbin "orig/psx/SCUS_941.63", 0x53634, 0x4
.globl inflate_read
inflate_read:
    .incbin "orig/psx/SCUS_941.63", 0x53638, 0x4
.globl inflate_source
inflate_source:
    .incbin "orig/psx/SCUS_941.63", 0x5363C, 0x4
.globl inflate_target
inflate_target:
    .incbin "orig/psx/SCUS_941.63", 0x53640, 0x4
.globl inflate_memory
inflate_memory:
    .incbin "orig/psx/SCUS_941.63", 0x53644, 0x4
.globl inflate_bits
inflate_bits:
    .incbin "orig/psx/SCUS_941.63", 0x53648, 0x4
.globl inflate_bit_count
inflate_bit_count:
    .incbin "orig/psx/SCUS_941.63", 0x5364C, 0x4
.globl inflate_table_entries
inflate_table_entries:
    .incbin "orig/psx/SCUS_941.63", 0x53650, 0x3
.globl D_80062E53
D_80062E53:
    .incbin "orig/psx/SCUS_941.63", 0x53653, 0x1
.globl support_level_values
support_level_values:
    .incbin "orig/psx/SCUS_941.63", 0x53654, 0x8
.globl preemptive_at_top_level
preemptive_at_top_level:
    .incbin "orig/psx/SCUS_941.63", 0x5365C, 0x4
.globl member_stats
member_stats:
    .incbin "orig/psx/SCUS_941.63", 0x53660, 0x4
.globl new_command_count
new_command_count:
    .incbin "orig/psx/SCUS_941.63", 0x53664, 0x4
.globl new_spell_count
new_spell_count:
    .incbin "orig/psx/SCUS_941.63", 0x53668, 0x4
.globl materia_party_bonuses
materia_party_bonuses:
    .incbin "orig/psx/SCUS_941.63", 0x5366C, 0x2
.globl D_80062E6E
D_80062E6E:
    .incbin "orig/psx/SCUS_941.63", 0x5366E, 0x2
.globl D_80062E70
D_80062E70:
    .incbin "orig/psx/SCUS_941.63", 0x53670, 0x2
.globl D_80062E72
D_80062E72:
    .incbin "orig/psx/SCUS_941.63", 0x53672, 0x2
.globl materia_encounter_less
materia_encounter_less:
    .incbin "orig/psx/SCUS_941.63", 0x53674, 0x4
.globl support_link_bit
support_link_bit:
    .incbin "orig/psx/SCUS_941.63", 0x53678, 0x4
.globl menu_command_count
menu_command_count:
    .incbin "orig/psx/SCUS_941.63", 0x5367C, 0x4
.globl reaction_count
reaction_count:
    .incbin "orig/psx/SCUS_941.63", 0x53680, 0x4
.globl reaction_event
reaction_event:
    .incbin "orig/psx/SCUS_941.63", 0x53684, 0x4
.globl reaction_event_step
reaction_event_step:
    .incbin "orig/psx/SCUS_941.63", 0x53688, 0x4
.globl magic_command_state
magic_command_state:
    .incbin "orig/psx/SCUS_941.63", 0x5368C, 0x4
.globl summon_command_state
summon_command_state:
    .incbin "orig/psx/SCUS_941.63", 0x53690, 0x4
.globl button_script_wait
button_script_wait:
    .incbin "orig/psx/SCUS_941.63", 0x53694, 0x8
.globl button_script
button_script:
    .incbin "orig/psx/SCUS_941.63", 0x5369C, 0x4
.globl items_were_won
items_were_won:
    .incbin "orig/psx/SCUS_941.63", 0x536A0, 0x4
.globl menu_picture_draw_list
menu_picture_draw_list:
    .incbin "orig/psx/SCUS_941.63", 0x536A4, 0x4
.globl menu_slide
menu_slide:
    .incbin "orig/psx/SCUS_941.63", 0x536A8, 0x4
.globl results_shade
results_shade:
    .incbin "orig/psx/SCUS_941.63", 0x536AC, 0x4
.globl results_first_picture_done
results_first_picture_done:
    .incbin "orig/psx/SCUS_941.63", 0x536B0, 0x4
.globl results_exp_left
results_exp_left:
    .incbin "orig/psx/SCUS_941.63", 0x536B4, 0x4
.globl menu_message_text
menu_message_text:
    .incbin "orig/psx/SCUS_941.63", 0x536B8, 0x4
.globl new_materia_count
new_materia_count:
    .incbin "orig/psx/SCUS_941.63", 0x536BC, 0x4
.globl new_materia_shown
new_materia_shown:
    .incbin "orig/psx/SCUS_941.63", 0x536C0, 0x4
.globl new_materia_next
new_materia_next:
    .incbin "orig/psx/SCUS_941.63", 0x536C4, 0x4
.globl new_materia_time
new_materia_time:
    .incbin "orig/psx/SCUS_941.63", 0x536C8, 0x4
.globl title_return_step
title_return_step:
    .incbin "orig/psx/SCUS_941.63", 0x536CC, 0x4
.globl D_80062ED0
D_80062ED0:
    .incbin "orig/psx/SCUS_941.63", 0x536D0, 0x10
.globl D_80062EE0
D_80062EE0:
    .incbin "orig/psx/SCUS_941.63", 0x536E0, 0x4
.globl D_80062EE4
D_80062EE4:
    .incbin "orig/psx/SCUS_941.63", 0x536E4, 0xC
.globl D_80062EF0
D_80062EF0:
    .incbin "orig/psx/SCUS_941.63", 0x536F0, 0x10
.globl stream_voices
stream_voices:
    .incbin "orig/psx/SCUS_941.63", 0x53700, 0x4
.globl second_music_runs
second_music_runs:
    .incbin "orig/psx/SCUS_941.63", 0x53704, 0x4
.globl stream_loop_size
stream_loop_size:
    .incbin "orig/psx/SCUS_941.63", 0x53708, 0x4
.globl last_menu_title
last_menu_title:
    .incbin "orig/psx/SCUS_941.63", 0x5370C, 0x4
.globl materia_ap_missing
materia_ap_missing:
    .incbin "orig/psx/SCUS_941.63", 0x53710, 0x4
.globl battle_error
battle_error:
    .incbin "orig/psx/SCUS_941.63", 0x53714, 0x4
.globl gil_bonus
gil_bonus:
    .incbin "orig/psx/SCUS_941.63", 0x53718, 0x1
.globl encounter_rate
encounter_rate:
    .incbin "orig/psx/SCUS_941.63", 0x53719, 0x1
.globl chocobo_bonus
chocobo_bonus:
    .incbin "orig/psx/SCUS_941.63", 0x5371A, 0x1
.globl preemptive_bonus
preemptive_bonus:
    .incbin "orig/psx/SCUS_941.63", 0x5371B, 0x1
.globl stream_flags
stream_flags:
    .incbin "orig/psx/SCUS_941.63", 0x5371C, 0x2
.globl D_80062F1E
D_80062F1E:
    .incbin "orig/psx/SCUS_941.63", 0x5371E, 0x2
.globl menu_transition_step
menu_transition_step:
    .incbin "orig/psx/SCUS_941.63", 0x53720, 0x4
.globl next_packet
next_packet:
    .incbin "orig/psx/SCUS_941.63", 0x53724, 0x4
.globl music_pitch_step
music_pitch_step:
    .incbin "orig/psx/SCUS_941.63", 0x53728, 0x4
.globl music_volume_step
music_volume_step:
    .incbin "orig/psx/SCUS_941.63", 0x5372C, 0x4
.globl music_tempo_step
music_tempo_step:
    .incbin "orig/psx/SCUS_941.63", 0x53730, 0x4
.globl raised_materia
raised_materia:
    .incbin "orig/psx/SCUS_941.63", 0x53734, 0x8
.globl used_save_files
used_save_files:
    .incbin "orig/psx/SCUS_941.63", 0x5373C, 0x4
.globl music_pitch_time
music_pitch_time:
    .incbin "orig/psx/SCUS_941.63", 0x53740, 0x4
.globl music_volume_time
music_volume_time:
    .incbin "orig/psx/SCUS_941.63", 0x53744, 0x4
.globl music_tempo_time
music_tempo_time:
    .incbin "orig/psx/SCUS_941.63", 0x53748, 0x4
.globl visible_menu_items
visible_menu_items:
    .incbin "orig/psx/SCUS_941.63", 0x5374C, 0x4
.globl locked_menu_items
locked_menu_items:
    .incbin "orig/psx/SCUS_941.63", 0x53750, 0x4
.globl currentBattleFormation
currentBattleFormation:
    .incbin "orig/psx/SCUS_941.63", 0x53754, 0x4
.globl menu_picture
menu_picture:
    .incbin "orig/psx/SCUS_941.63", 0x53758, 0x4
.globl music_volume
music_volume:
    .incbin "orig/psx/SCUS_941.63", 0x5375C, 0x2
.globl D_80062F5E
D_80062F5E:
    .incbin "orig/psx/SCUS_941.63", 0x5375E, 0x2
.globl battle_error_text_time
battle_error_text_time:
    .incbin "orig/psx/SCUS_941.63", 0x53760, 0x4
.globl main_menu_cursor
main_menu_cursor:
    .incbin "orig/psx/SCUS_941.63", 0x53764, 0x4
.globl second_music_voices
second_music_voices:
    .incbin "orig/psx/SCUS_941.63", 0x53768, 0x4
.globl menu_member
menu_member:
    .incbin "orig/psx/SCUS_941.63", 0x5376C, 0x4
.globl reverb_balance
reverb_balance:
    .incbin "orig/psx/SCUS_941.63", 0x53770, 0x4
.globl effect_offsets
effect_offsets:
    .incbin "orig/psx/SCUS_941.63", 0x53774, 0x4
.globl driver_last_frame
driver_last_frame:
    .incbin "orig/psx/SCUS_941.63", 0x53778, 0x4
.globl materia_info
materia_info:
    .incbin "orig/psx/SCUS_941.63", 0x5377C, 0x4
.globl order_member_picked
order_member_picked:
    .incbin "orig/psx/SCUS_941.63", 0x53780, 0x4
.globl effect_scripts
effect_scripts:
    .incbin "orig/psx/SCUS_941.63", 0x53784, 0x4
.globl multiPartyBattleFlags
multiPartyBattleFlags:
    .incbin "orig/psx/SCUS_941.63", 0x53788, 0x4
.globl sound_queue_locked
sound_queue_locked:
    .incbin "orig/psx/SCUS_941.63", 0x5378C, 0x4
.globl party_limits_stale
party_limits_stale:
    .incbin "orig/psx/SCUS_941.63", 0x53790, 0x4
.globl menu_title
menu_title:
    .incbin "orig/psx/SCUS_941.63", 0x53794, 0x4
.globl results_done
results_done:
    .incbin "orig/psx/SCUS_941.63", 0x53798, 0x4
.globl window_text_lines
window_text_lines:
    .incbin "orig/psx/SCUS_941.63", 0x5379C, 0x4
.globl button_script_running
button_script_running:
    .incbin "orig/psx/SCUS_941.63", 0x537A0, 0x4
.globl materia_menu_allowed
materia_menu_allowed:
    .incbin "orig/psx/SCUS_941.63", 0x537A4, 0x8
.globl stream_volume
stream_volume:
    .incbin "orig/psx/SCUS_941.63", 0x537AC, 0x4
.globl stream_pan
stream_pan:
    .incbin "orig/psx/SCUS_941.63", 0x537B0, 0x4
.globl disc_volume_step
disc_volume_step:
    .incbin "orig/psx/SCUS_941.63", 0x537B4, 0x4
.globl reverb_amount
reverb_amount:
    .incbin "orig/psx/SCUS_941.63", 0x537B8, 0x4
.globl materia_level_count
materia_level_count:
    .incbin "orig/psx/SCUS_941.63", 0x537BC, 0x4
.globl main_menu_state
main_menu_state:
    .incbin "orig/psx/SCUS_941.63", 0x537C0, 0x4
.globl menu_draw_list
menu_draw_list:
    .incbin "orig/psx/SCUS_941.63", 0x537C4, 0x4
.globl music_fade_ticks
music_fade_ticks:
    .incbin "orig/psx/SCUS_941.63", 0x537C8, 0x4
.globl disc_volume_time
disc_volume_time:
    .incbin "orig/psx/SCUS_941.63", 0x537CC, 0x8
.globl disc_volume
disc_volume:
    .incbin "orig/psx/SCUS_941.63", 0x537D4, 0x2
.globl D_80062FD6
D_80062FD6:
    .incbin "orig/psx/SCUS_941.63", 0x537D6, 0x2
.globl muted_voices
muted_voices:
    .incbin "orig/psx/SCUS_941.63", 0x537D8, 0x4
.globl battle_picture_changed
battle_picture_changed:
    .incbin "orig/psx/SCUS_941.63", 0x537DC, 0x4
.globl stream_data
stream_data:
    .incbin "orig/psx/SCUS_941.63", 0x537E0, 0x4
.globl music_pitch_change
music_pitch_change:
    .incbin "orig/psx/SCUS_941.63", 0x537E4, 0x2
.globl D_80062FE6
D_80062FE6:
    .incbin "orig/psx/SCUS_941.63", 0x537E6, 0x2
.globl music_tempo_change
music_tempo_change:
    .incbin "orig/psx/SCUS_941.63", 0x537E8, 0x2
.globl D_80062FEA
D_80062FEA:
    .incbin "orig/psx/SCUS_941.63", 0x537EA, 0x2
.globl results_picture_count
results_picture_count:
    .incbin "orig/psx/SCUS_941.63", 0x537EC, 0x4
.globl window_letters_read
window_letters_read:
    .incbin "orig/psx/SCUS_941.63", 0x537F0, 0x4
.globl menu_slide_speed
menu_slide_speed:
    .incbin "orig/psx/SCUS_941.63", 0x537F4, 0x4
.globl sound_driver_flags
sound_driver_flags:
    .incbin "orig/psx/SCUS_941.63", 0x537F8, 0x4
.globl materia_effect_kind
materia_effect_kind:
    .incbin "orig/psx/SCUS_941.63", 0x537FC, 0x4
.globl stream_loop_data
stream_loop_data:
    .incbin "orig/psx/SCUS_941.63", 0x53800, 0x4
.globl stream_left
stream_left:
    .incbin "orig/psx/SCUS_941.63", 0x53804, 0x4
.globl kept_packet_place
kept_packet_place:
    .incbin "orig/psx/SCUS_941.63", 0x53808, 0x4
.globl kept_draw_list
kept_draw_list:
    .incbin "orig/psx/SCUS_941.63", 0x5380C, 0x4
.globl sound_queue_count
sound_queue_count:
    .incbin "orig/psx/SCUS_941.63", 0x53810, 0x4
.globl currentAttack
currentAttack:
    .incbin "orig/psx/SCUS_941.63", 0x53814, 0x4
.globl results_shade_speed
results_shade_speed:
    .incbin "orig/psx/SCUS_941.63", 0x53818, 0x4
.globl order_picked_member
order_picked_member:
    .incbin "orig/psx/SCUS_941.63", 0x5381C, 0x4
.globl materia_info_only
materia_info_only:
    .incbin "orig/psx/SCUS_941.63", 0x53820, 0x4
.globl materia_menu_visible
materia_menu_visible:
    .incbin "orig/psx/SCUS_941.63", 0x53824, 0x4
.globl swirl_matrix
swirl_matrix:
    .incbin "orig/psx/SCUS_941.63", 0x53828, 0x20
.globl letter_width_table
letter_width_table:
    .incbin "orig/psx/SCUS_941.63", 0x53848, 0x518
.globl unpacked_text
unpacked_text:
    .incbin "orig/psx/SCUS_941.63", 0x53D60, 0x100
.globl enemy_name_text
enemy_name_text:
    .incbin "orig/psx/SCUS_941.63", 0x53E60, 0x30
.globl text_memory
text_memory:
    .incbin "orig/psx/SCUS_941.63", 0x53E90, 0x5DEC
.globl D_8006947C
D_8006947C:
    .incbin "orig/psx/SCUS_941.63", 0x59C7C, 0x10
.globl D_8006948C
D_8006948C:
    .incbin "orig/psx/SCUS_941.63", 0x59C8C, 0x4
.globl text_sections
text_sections:
    .incbin "orig/psx/SCUS_941.63", 0x59C90, 0xC
.globl D_8006949C
D_8006949C:
    .incbin "orig/psx/SCUS_941.63", 0x59C9C, 0x18
.globl summon_uses
summon_uses:
    .incbin "orig/psx/SCUS_941.63", 0x59CB4, 0xF
.globl D_800694C3
D_800694C3:
    .incbin "orig/psx/SCUS_941.63", 0x59CC3, 0x1
.globl summon_quadra_times
summon_quadra_times:
    .incbin "orig/psx/SCUS_941.63", 0x59CC4, 0x10
.globl summon_quadra_uses
summon_quadra_uses:
    .incbin "orig/psx/SCUS_941.63", 0x59CD4, 0x10
.globl stat_percents
stat_percents:
    .incbin "orig/psx/SCUS_941.63", 0x59CE4, 0x2
.globl D_800694E6
D_800694E6:
    .incbin "orig/psx/SCUS_941.63", 0x59CE6, 0x2
.globl D_800694E8
D_800694E8:
    .incbin "orig/psx/SCUS_941.63", 0x59CE8, 0x2
.globl D_800694EA
D_800694EA:
    .incbin "orig/psx/SCUS_941.63", 0x59CEA, 0x2
.globl D_800694EC
D_800694EC:
    .incbin "orig/psx/SCUS_941.63", 0x59CEC, 0x2
.globl D_800694EE
D_800694EE:
    .incbin "orig/psx/SCUS_941.63", 0x59CEE, 0x2
.globl D_800694F0
D_800694F0:
    .incbin "orig/psx/SCUS_941.63", 0x59CF0, 0x2
.globl D_800694F2
D_800694F2:
    .incbin "orig/psx/SCUS_941.63", 0x59CF2, 0x2
.globl D_800694F4
D_800694F4:
    .incbin "orig/psx/SCUS_941.63", 0x59CF4, 0x2
.globl D_800694F6
D_800694F6:
    .incbin "orig/psx/SCUS_941.63", 0x59CF6, 0x2
.globl D_800694F8
D_800694F8:
    .incbin "orig/psx/SCUS_941.63", 0x59CF8, 0x2
.globl D_800694FA
D_800694FA:
    .incbin "orig/psx/SCUS_941.63", 0x59CFA, 0x2
.globl stat_changes
stat_changes:
    .incbin "orig/psx/SCUS_941.63", 0x59CFC, 0x2
.globl D_800694FE
D_800694FE:
    .incbin "orig/psx/SCUS_941.63", 0x59CFE, 0x2
.globl D_80069500
D_80069500:
    .incbin "orig/psx/SCUS_941.63", 0x59D00, 0x2
.globl D_80069502
D_80069502:
    .incbin "orig/psx/SCUS_941.63", 0x59D02, 0x2
.globl D_80069504
D_80069504:
    .incbin "orig/psx/SCUS_941.63", 0x59D04, 0x2
.globl D_80069506
D_80069506:
    .incbin "orig/psx/SCUS_941.63", 0x59D06, 0x2
.globl new_commands
new_commands:
    .incbin "orig/psx/SCUS_941.63", 0x59D08, 0x1
.globl D_80069509
D_80069509:
    .incbin "orig/psx/SCUS_941.63", 0x59D09, 0x1
.globl D_8006950A
D_8006950A:
    .incbin "orig/psx/SCUS_941.63", 0x59D0A, 0x2E
.globl bonuses_before_materia
bonuses_before_materia:
    .incbin "orig/psx/SCUS_941.63", 0x59D38, 0x2
.globl D_8006953A
D_8006953A:
    .incbin "orig/psx/SCUS_941.63", 0x59D3A, 0x2
.globl stats_before_materia
stats_before_materia:
    .incbin "orig/psx/SCUS_941.63", 0x59D3C, 0x2
.globl D_8006953E
D_8006953E:
    .incbin "orig/psx/SCUS_941.63", 0x59D3E, 0x2
.globl D_80069540
D_80069540:
    .incbin "orig/psx/SCUS_941.63", 0x59D40, 0x2
.globl D_80069542
D_80069542:
    .incbin "orig/psx/SCUS_941.63", 0x59D42, 0x2
.globl D_80069544
D_80069544:
    .incbin "orig/psx/SCUS_941.63", 0x59D44, 0x2
.globl D_80069546
D_80069546:
    .incbin "orig/psx/SCUS_941.63", 0x59D46, 0x2
.globl equipment_strengths
equipment_strengths:
    .incbin "orig/psx/SCUS_941.63", 0x59D48, 0x2
.globl D_8006954A
D_8006954A:
    .incbin "orig/psx/SCUS_941.63", 0x59D4A, 0x2
.globl D_8006954C
D_8006954C:
    .incbin "orig/psx/SCUS_941.63", 0x59D4C, 0x2
.globl D_8006954E
D_8006954E:
    .incbin "orig/psx/SCUS_941.63", 0x59D4E, 0x2
.globl D_80069550
D_80069550:
    .incbin "orig/psx/SCUS_941.63", 0x59D50, 0x2
.globl D_80069552
D_80069552:
    .incbin "orig/psx/SCUS_941.63", 0x59D52, 0x2
.globl new_spells
new_spells:
    .incbin "orig/psx/SCUS_941.63", 0x59D54, 0x1
.globl D_80069555
D_80069555:
    .incbin "orig/psx/SCUS_941.63", 0x59D55, 0x1
.globl D_80069556
D_80069556:
    .incbin "orig/psx/SCUS_941.63", 0x59D56, 0x1
.globl D_80069557
D_80069557:
    .incbin "orig/psx/SCUS_941.63", 0x59D57, 0x1
.globl D_80069558
D_80069558:
    .incbin "orig/psx/SCUS_941.63", 0x59D58, 0x114
.globl worn_materia
worn_materia:
    .incbin "orig/psx/SCUS_941.63", 0x59E6C, 0x20
.globl D_8006968C
D_8006968C:
    .incbin "orig/psx/SCUS_941.63", 0x59E8C, 0x20
.globl pad_buffers
pad_buffers:
    .incbin "orig/psx/SCUS_941.63", 0x59EAC, 0x1
.globl D_800696AD
D_800696AD:
    .incbin "orig/psx/SCUS_941.63", 0x59EAD, 0x1
.globl D_800696AE
D_800696AE:
    .incbin "orig/psx/SCUS_941.63", 0x59EAE, 0x1
.globl D_800696AF
D_800696AF:
    .incbin "orig/psx/SCUS_941.63", 0x59EAF, 0x1F
.globl D_800696CE
D_800696CE:
    .incbin "orig/psx/SCUS_941.63", 0x59ECE, 0x1
.globl D_800696CF
D_800696CF:
    .incbin "orig/psx/SCUS_941.63", 0x59ECF, 0x1
.globl D_800696D0
D_800696D0:
    .incbin "orig/psx/SCUS_941.63", 0x59ED0, 0x1
.globl D_800696D1
D_800696D1:
    .incbin "orig/psx/SCUS_941.63", 0x59ED1, 0x1F
.globl kept_window_colours
kept_window_colours:
    .incbin "orig/psx/SCUS_941.63", 0x59EF0, 0xC
.globl shade_tiles
shade_tiles:
    .incbin "orig/psx/SCUS_941.63", 0x59EFC, 0x50
.globl results_draw_lists
results_draw_lists:
    .incbin "orig/psx/SCUS_941.63", 0x59F4C, 0xA0
.globl results_cursor
results_cursor:
    .incbin "orig/psx/SCUS_941.63", 0x59FEC, 0x2
.globl D_800697EE
D_800697EE:
    .incbin "orig/psx/SCUS_941.63", 0x59FEE, 0x2
.globl D_800697F0
D_800697F0:
    .incbin "orig/psx/SCUS_941.63", 0x59FF0, 0x2
.globl D_800697F2
D_800697F2:
    .incbin "orig/psx/SCUS_941.63", 0x59FF2, 0x2
.globl D_800697F4
D_800697F4:
    .incbin "orig/psx/SCUS_941.63", 0x59FF4, 0x2
.globl D_800697F6
D_800697F6:
    .incbin "orig/psx/SCUS_941.63", 0x59FF6, 0x1
.globl D_800697F7
D_800697F7:
    .incbin "orig/psx/SCUS_941.63", 0x59FF7, 0x1
.globl D_800697F8
D_800697F8:
    .incbin "orig/psx/SCUS_941.63", 0x59FF8, 0x1
.globl D_800697F9
D_800697F9:
    .incbin "orig/psx/SCUS_941.63", 0x59FF9, 0x1
.globl D_800697FA
D_800697FA:
    .incbin "orig/psx/SCUS_941.63", 0x59FFA, 0x1
.globl D_800697FB
D_800697FB:
    .incbin "orig/psx/SCUS_941.63", 0x59FFB, 0x1
.globl D_800697FC
D_800697FC:
    .incbin "orig/psx/SCUS_941.63", 0x59FFC, 0x1
.globl D_800697FD
D_800697FD:
    .incbin "orig/psx/SCUS_941.63", 0x59FFD, 0x3
.globl new_materia
new_materia:
    .incbin "orig/psx/SCUS_941.63", 0x5A000, 0x30
.globl results_news_shown
results_news_shown:
    .incbin "orig/psx/SCUS_941.63", 0x5A030, 0x1
.globl D_80069831
D_80069831:
    .incbin "orig/psx/SCUS_941.63", 0x5A031, 0x1
.globl D_80069832
D_80069832:
    .incbin "orig/psx/SCUS_941.63", 0x5A032, 0x1
.globl D_80069833
D_80069833:
    .incbin "orig/psx/SCUS_941.63", 0x5A033, 0x1
.globl D_80069834
D_80069834:
    .incbin "orig/psx/SCUS_941.63", 0x5A034, 0x1
.globl D_80069835
D_80069835:
    .incbin "orig/psx/SCUS_941.63", 0x5A035, 0xF
.globl main_menu_draw_lists
main_menu_draw_lists:
    .incbin "orig/psx/SCUS_941.63", 0x5A044, 0xA0
.globl disc_volume_sides
disc_volume_sides:
    .incbin "orig/psx/SCUS_941.63", 0x5A0E4, 0x1
.globl D_800698E5
D_800698E5:
    .incbin "orig/psx/SCUS_941.63", 0x5A0E5, 0x1
.globl D_800698E6
D_800698E6:
    .incbin "orig/psx/SCUS_941.63", 0x5A0E6, 0x1
.globl D_800698E7
D_800698E7:
    .incbin "orig/psx/SCUS_941.63", 0x5A0E7, 0x1
.globl packed_sector
packed_sector:
    .incbin "orig/psx/SCUS_941.63", 0x5A0E8, 0x4
.globl seek_errors
seek_errors:
    .incbin "orig/psx/SCUS_941.63", 0x5A0EC, 0x4
.globl packed_part
packed_part:
    .incbin "orig/psx/SCUS_941.63", 0x5A0F0, 0x7
.globl D_800698F7
D_800698F7:
    .incbin "orig/psx/SCUS_941.63", 0x5A0F7, 0x47F9
.globl disc_last_look
disc_last_look:
    .incbin "orig/psx/SCUS_941.63", 0x5E8F0, 0x4
.globl disc_wait_count
disc_wait_count:
    .incbin "orig/psx/SCUS_941.63", 0x5E8F4, 0x4
.globl packed_part_sectors
packed_part_sectors:
    .incbin "orig/psx/SCUS_941.63", 0x5E8F8, 0x4
.globl movie_file
movie_file:
    .incbin "orig/psx/SCUS_941.63", 0x5E8FC, 0x4
.globl movie_colours_now
movie_colours_now:
    .incbin "orig/psx/SCUS_941.63", 0x5E900, 0x4
.globl movie_colours_next
movie_colours_next:
    .incbin "orig/psx/SCUS_941.63", 0x5E904, 0x4
.globl movie_colours_change
movie_colours_change:
    .incbin "orig/psx/SCUS_941.63", 0x5E908, 0x4
.globl movie_sound_fades
movie_sound_fades:
    .incbin "orig/psx/SCUS_941.63", 0x5E90C, 0x4
.globl movie_file_frame
movie_file_frame:
    .incbin "orig/psx/SCUS_941.63", 0x5E910, 0x4
.globl movie_last_frame
movie_last_frame:
    .incbin "orig/psx/SCUS_941.63", 0x5E914, 0x4
.globl movie_strips_done
movie_strips_done:
    .incbin "orig/psx/SCUS_941.63", 0x5E918, 0x4
.globl D_8006E11C
D_8006E11C:
    .incbin "orig/psx/SCUS_941.63", 0x5E91C, 0x4
.globl D_8006E120
D_8006E120:
    .incbin "orig/psx/SCUS_941.63", 0x5E920, 0x8
.globl D_8006E128
D_8006E128:
    .incbin "orig/psx/SCUS_941.63", 0x5E928, 0x8
.globl D_8006E130
D_8006E130:
    .incbin "orig/psx/SCUS_941.63", 0x5E930, 0x8
.globl D_8006E138
D_8006E138:
    .incbin "orig/psx/SCUS_941.63", 0x5E938, 0x4
.globl D_8006E13C
D_8006E13C:
    .incbin "orig/psx/SCUS_941.63", 0x5E93C, 0x4
.globl D_8006E140
D_8006E140:
    .incbin "orig/psx/SCUS_941.63", 0x5E940, 0x4
.globl D_8006E144
D_8006E144:
    .incbin "orig/psx/SCUS_941.63", 0x5E944, 0x1
.globl D_8006E145
D_8006E145:
    .incbin "orig/psx/SCUS_941.63", 0x5E945, 0x1
.globl D_8006E146
D_8006E146:
    .incbin "orig/psx/SCUS_941.63", 0x5E946, 0x2
.globl D_8006E148
D_8006E148:
    .incbin "orig/psx/SCUS_941.63", 0x5E948, 0x4
.globl D_8006E14C
D_8006E14C:
    .incbin "orig/psx/SCUS_941.63", 0x5E94C, 0x5D4
.globl D_8006E720
D_8006E720:
    .incbin "orig/psx/SCUS_941.63", 0x5EF20, 0x24
.globl D_8006E744
D_8006E744:
    .incbin "orig/psx/SCUS_941.63", 0x5EF44, 0x4
.globl D_8006E748
D_8006E748:
    .incbin "orig/psx/SCUS_941.63", 0x5EF48, 0x4
.globl D_8006E74C
D_8006E74C:
    .incbin "orig/psx/SCUS_941.63", 0x5EF4C, 0x4
.globl D_8006E750
D_8006E750:
    .incbin "orig/psx/SCUS_941.63", 0x5EF50, 0x12FD
.globl D_8006FA4D
D_8006FA4D:
    .incbin "orig/psx/SCUS_941.63", 0x6024D, 0x2F7
.globl D_8006FD44
D_8006FD44:
    .incbin "orig/psx/SCUS_941.63", 0x60544, 0x8C
.globl D_8006FDD0
D_8006FDD0:
    .incbin "orig/psx/SCUS_941.63", 0x605D0, 0x774
.globl D_80070544
D_80070544:
    .incbin "orig/psx/SCUS_941.63", 0x60D44, 0x4
.globl D_80070548
D_80070548:
    .incbin "orig/psx/SCUS_941.63", 0x60D48, 0x4
.globl D_8007054C
D_8007054C:
    .incbin "orig/psx/SCUS_941.63", 0x60D4C, 0x4
.globl D_80070550
D_80070550:
    .incbin "orig/psx/SCUS_941.63", 0x60D50, 0x4
.globl D_80070554
D_80070554:
    .incbin "orig/psx/SCUS_941.63", 0x60D54, 0x4
.globl D_80070558
D_80070558:
    .incbin "orig/psx/SCUS_941.63", 0x60D58, 0x4
.globl D_8007055C
D_8007055C:
    .incbin "orig/psx/SCUS_941.63", 0x60D5C, 0x4
.globl D_80070560
D_80070560:
    .incbin "orig/psx/SCUS_941.63", 0x60D60, 0x4
.globl D_80070564
D_80070564:
    .incbin "orig/psx/SCUS_941.63", 0x60D64, 0x4
.globl D_80070568
D_80070568:
    .incbin "orig/psx/SCUS_941.63", 0x60D68, 0x4
.globl D_8007056C
D_8007056C:
    .incbin "orig/psx/SCUS_941.63", 0x60D6C, 0x4
.globl D_80070570
D_80070570:
    .incbin "orig/psx/SCUS_941.63", 0x60D70, 0x4
.globl D_80070574
D_80070574:
    .incbin "orig/psx/SCUS_941.63", 0x60D74, 0x4
.globl D_80070578
D_80070578:
    .incbin "orig/psx/SCUS_941.63", 0x60D78, 0x4
.globl D_8007057C
D_8007057C:
    .incbin "orig/psx/SCUS_941.63", 0x60D7C, 0x14
.globl D_80070590
D_80070590:
    .incbin "orig/psx/SCUS_941.63", 0x60D90, 0x100
.globl D_80070690
D_80070690:
    .incbin "orig/psx/SCUS_941.63", 0x60E90, 0x4
.globl D_80070694
D_80070694:
    .incbin "orig/psx/SCUS_941.63", 0x60E94, 0x4
.globl D_80070698
D_80070698:
    .incbin "orig/psx/SCUS_941.63", 0x60E98, 0x4
.globl D_8007069C
D_8007069C:
    .incbin "orig/psx/SCUS_941.63", 0x60E9C, 0x4
.globl D_800706A0
D_800706A0:
    .incbin "orig/psx/SCUS_941.63", 0x60EA0, 0x4
.globl menu_draw_envs
menu_draw_envs:
    .incbin "orig/psx/SCUS_941.63", 0x60EA4, 0x5C
.globl D_80070700
D_80070700:
    .incbin "orig/psx/SCUS_941.63", 0x60F00, 0x5C
.globl menu_display_envs
menu_display_envs:
    .incbin "orig/psx/SCUS_941.63", 0x60F5C, 0x28
.globl model_section
model_section:
    .incbin "orig/psx/SCUS_941.63", 0x60F84, 0x4
.globl script_step_wanted
script_step_wanted:
    .incbin "orig/psx/SCUS_941.63", 0x60F88, 0x4
.globl entityLine
entityLine:
    .incbin "orig/psx/SCUS_941.63", 0x60F8C, 0x30
.globl battleRequest
battleRequest:
    .incbin "orig/psx/SCUS_941.63", 0x60FBC, 0x2
.globl battleExitFlags
battleExitFlags:
    .incbin "orig/psx/SCUS_941.63", 0x60FBE, 0x2
.globl letter_widths
letter_widths:
    .incbin "orig/psx/SCUS_941.63", 0x60FC0, 0x4
.globl commandRecords
commandRecords:
    .incbin "orig/psx/SCUS_941.63", 0x60FC4, 0x1
.globl D_800707C5
D_800707C5:
    .incbin "orig/psx/SCUS_941.63", 0x60FC5, 0x3
.globl D_800707C8
D_800707C8:
    .incbin "orig/psx/SCUS_941.63", 0x60FC8, 0x2
.globl D_800707CA
D_800707CA:
    .incbin "orig/psx/SCUS_941.63", 0x60FCA, 0x36
