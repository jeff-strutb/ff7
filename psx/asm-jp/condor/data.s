# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data condor 800A0000 D_800A0000
.section .data.D_800A0000, "aw", @progbits
.globl D_800A0000
D_800A0000:
    .incbin "orig/psx-jp/img/CONDOR.BIN", 0x0, 0x38
.globl D_800A0038
D_800A0038:
    .incbin "orig/psx-jp/img/CONDOR.BIN", 0x38, 0x20

# @data condor 800A00AC D_800A00AC
.section .data.D_800A00AC, "aw", @progbits
.globl D_800A00AC
D_800A00AC:
    .incbin "orig/psx-jp/img/CONDOR.BIN", 0xAC, 0x4

# @data condor 800A00F4 D_800A00F4
.section .data.D_800A00F4, "aw", @progbits
.globl D_800A00F4
D_800A00F4:
    .incbin "orig/psx-jp/img/CONDOR.BIN", 0xF4, 0x4

# @data condor 800A0144 D_800A0144
.section .data.D_800A0144, "aw", @progbits
.globl D_800A0144
D_800A0144:
    .incbin "orig/psx-jp/img/CONDOR.BIN", 0x144, 0x4

# @data condor 800A019C D_800A019C
.section .data.D_800A019C, "aw", @progbits
.globl D_800A019C
D_800A019C:
    .incbin "orig/psx-jp/img/CONDOR.BIN", 0x19C, 0x4

# @data condor 800A01BC D_800A01BC
.section .data.D_800A01BC, "aw", @progbits
.globl D_800A01BC
D_800A01BC:
    .incbin "orig/psx-jp/img/CONDOR.BIN", 0x1BC, 0xC
.globl D_800A01C8
D_800A01C8:
    .incbin "orig/psx-jp/img/CONDOR.BIN", 0x1C8, 0xC
.globl D_800A01D4
D_800A01D4:
    .incbin "orig/psx-jp/img/CONDOR.BIN", 0x1D4, 0xC
.globl D_800A01E0
D_800A01E0:
    .incbin "orig/psx-jp/img/CONDOR.BIN", 0x1E0, 0xC
.globl D_800A01EC
D_800A01EC:
    .incbin "orig/psx-jp/img/CONDOR.BIN", 0x1EC, 0x48
.globl D_800A0234
D_800A0234:
    .incbin "orig/psx-jp/img/CONDOR.BIN", 0x234, 0x4C

# @data condor 800A02EC D_800A02EC
.section .data.D_800A02EC, "aw", @progbits
.globl D_800A02EC
D_800A02EC:
    .incbin "orig/psx-jp/img/CONDOR.BIN", 0x2EC, 0x1C

# @data condor 800BE7D8 fort_files
.section .data.fort_files, "aw", @progbits
.globl fort_files
fort_files:
    .incbin "orig/psx-jp/img/CONDOR.BIN", 0x1E7D8, 0x38
