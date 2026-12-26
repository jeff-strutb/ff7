# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 80015B20 SetBinArchive
# WHAT IT DOES: Opens an archive.
# HOW: The first file is the next one to read.
# Entry: the archive. Exit: archive_next.
.section .text.SetBinArchive, "ax", @progbits
.globl SetBinArchive
SetBinArchive:
    sw $a0, %gp_rel(archive_next)($gp)
    jr $ra
     nop

# @routine main 80015B2C GetBinEntryType
# WHAT IT DOES: Tells the kind of the next file.
# HOW: Reads it from the file's header.
# Entry: nothing. Exit: the kind, or 65535 at the end of the archive.
.section .text.GetBinEntryType, "ax", @progbits
.globl GetBinEntryType
GetBinEntryType:
    lw $a0, %gp_rel(archive_next)($gp)
    nop
    lbu $v0, 0x1($a0)
    lbu $v1, 0x0($a0)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    beq $v1, $zero, .L80015B5C
     ori $a1, $zero, 0xFFFF
    lbu $v0, 0x5($a0)
    lbu $v1, 0x4($a0)
    sll $v0, $v0, 8
    or $a1, $v1, $v0
.L80015B5C:
    jr $ra
     addu $v0, $a1, $zero

# @routine main 80015B64 GetBinEntrySize
# WHAT IT DOES: Tells how long the next file is when it is unpacked.
# HOW: Reads it from the file's header.
# Entry: nothing. Exit: the size, or 0 at the end of the archive.
.section .text.GetBinEntrySize, "ax", @progbits
.globl GetBinEntrySize
GetBinEntrySize:
    lw $a0, %gp_rel(archive_next)($gp)
    nop
    lbu $v0, 0x1($a0)
    lbu $v1, 0x0($a0)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    beq $v1, $zero, .L80015B94
     addu $a1, $zero, $zero
    lbu $v0, 0x3($a0)
    lbu $v1, 0x2($a0)
    sll $v0, $v0, 8
    or $a1, $v1, $v0
.L80015B94:
    jr $ra
     addu $v0, $a1, $zero

# @routine main 80015B9C UnpackNextBinEntry
# WHAT IT DOES: Unpacks the next file and goes on to the one after it.
# HOW: Goes on only when the unpacked size is the one the header gives.
# Entry: where to. Exit: the unpacked size, or -1 at the end or when unpacking failed.
.section .text.UnpackNextBinEntry, "ax", @progbits
.globl UnpackNextBinEntry
UnpackNextBinEntry:
    addiu $sp, $sp, -0x18
    addu $a1, $a0, $zero
    lw $a0, %gp_rel(archive_next)($gp)
    addiu $a2, $zero, -0x1
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    lbu $v0, 0x1($a0)
    lbu $v1, 0x0($a0)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    beq $v1, $zero, .L80015C00
     addu $s0, $v1, $zero
    jal UnpackGzip
     addiu $a0, $a0, 0x6
    lw $a0, %gp_rel(archive_next)($gp)
    addu $a2, $v0, $zero
    lbu $v0, 0x3($a0)
    lbu $v1, 0x2($a0)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    bne $a2, $v1, .L80015C04
     addu $v0, $a2, $zero
    addiu $v0, $s0, 0x6
    addu $v0, $a0, $v0
    sw $v0, %gp_rel(archive_next)($gp)
.L80015C00:
    addu $v0, $a2, $zero
.L80015C04:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80015C18 UnpackBinEntryOfType
# WHAT IT DOES: Unpacks the first file of a kind.
# HOW: Goes through the headers until the kind is right.
# Entry: the archive, where to, the kind. Exit: the unpacked size, or -1 when there is none.
.section .text.UnpackBinEntryOfType, "ax", @progbits
.globl UnpackBinEntryOfType
UnpackBinEntryOfType:
    addiu $sp, $sp, -0x18
    addiu $t0, $zero, -0x1
    j .L80015C54
     sw $ra, 0x10($sp)
.L80015C28:
    lbu $v0, 0x5($a0)
    lbu $v1, 0x4($a0)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    bne $v1, $a2, .L80015C50
     addiu $v0, $a3, 0x6
    jal UnpackGzip
     addiu $a0, $a0, 0x6
    j .L80015C6C
     addu $t0, $v0, $zero
.L80015C50:
    addu $a0, $a0, $v0
.L80015C54:
    lbu $v0, 0x1($a0)
    lbu $v1, 0x0($a0)
    sll $v0, $v0, 8
    or $v1, $v1, $v0
    bne $v1, $zero, .L80015C28
     addu $a3, $v1, $zero
.L80015C6C:
    lw $ra, 0x10($sp)
    addu $v0, $t0, $zero
    jr $ra
     addiu $sp, $sp, 0x18

# @routine main 80015C7C UnpackBinWithClearedEnd
# WHAT IT DOES: Unpacks a program to where it runs.
# HOW: The program's size and the size of its empty memory stand in front. The empty memory follows
#      the program and is set to 0.
# Entry: the packed program, where to. Exit: nothing.
.section .text.UnpackBinWithClearedEnd, "ax", @progbits
.globl UnpackBinWithClearedEnd
UnpackBinWithClearedEnd:
    addiu $sp, $sp, -0x28
    addu $v0, $a0, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s0, 0x18($sp)
    lw $s2, 0x4($v0)
    lw $s0, 0x0($v0)
    jal UnpackGzip
     addiu $a0, $v0, 0x8
    addu $v1, $zero, $zero
    srl $s2, $s2, 2
    srl $s0, $s0, 2
    sll $s0, $s0, 2
    beq $s2, $zero, .L80015CD4
     addu $s1, $s1, $s0
.L80015CC0:
    sw $zero, 0x0($s1)
    addiu $v1, $v1, 0x1
    slt $v0, $v1, $s2
    bne $v0, $zero, .L80015CC0
     addiu $s1, $s1, 0x4
.L80015CD4:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
