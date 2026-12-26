# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 80034BB0 FileUnpack
# WHAT IT DOES: Unpacks a file that is in memory as a whole.
# HOW: The file begins with its size. A byte of bits says for each of the next eight pieces what it is: 1 a
#      byte as it is, 0 two bytes with a place in the last 4096 bytes and a length of 3 to 18. What lies
#      before the start of the file is 0.
# Entry: the packed file, where it goes to. Exit: the unpacked file.
.section .text.FileUnpack, "ax", @progbits
.globl FileUnpack
FileUnpack:
    addu $a2, $a0, $zero
    addu $t0, $zero, $zero
    addu $a3, $zero, $zero
    lw $v0, 0x0($a2)
    addu $t1, $a1, $zero
    addu $v0, $a2, $v0
    addiu $t2, $v0, 0x4
    addiu $a2, $a2, 0x4
.L80034BD0:
    bne $t0, $zero, .L80034BF0
     andi $v0, $a3, 0x1
    sltu $v0, $a2, $t2
    beq $v0, $zero, .L80034CA4
     ori $t0, $zero, 0x8
    lbu $a3, 0x0($a2)
    addiu $a2, $a2, 0x1
    andi $v0, $a3, 0x1
.L80034BF0:
    beq $v0, $zero, .L80034C14
     sltu $v0, $a2, $t2
    beq $v0, $zero, .L80034CA4
     nop
    lbu $v0, 0x0($a2)
    addiu $a2, $a2, 0x1
    sb $v0, 0x0($a1)
    j .L80034C98
     addiu $a1, $a1, 0x1
.L80034C14:
    beq $v0, $zero, .L80034CA4
     nop
    lbu $a0, 0x0($a2)
    addiu $a2, $a2, 0x1
    lbu $v1, 0x0($a2)
    addiu $a2, $a2, 0x1
    andi $v0, $v1, 0xF0
    sll $v0, $v0, 4
    or $a0, $a0, $v0
    subu $v0, $a1, $t1
    addiu $v0, $v0, 0xFEE
    subu $v0, $v0, $a0
    andi $v0, $v0, 0xFFF
    subu $a0, $a1, $v0
    andi $v1, $v1, 0xF
    addu $v1, $a1, $v1
    sltu $v0, $a0, $t1
    beq $v0, $zero, .L80034C8C
     addiu $v1, $v1, 0x3
.L80034C60:
    sb $zero, 0x0($a1)
    addiu $a0, $a0, 0x1
    sltu $v0, $a0, $t1
    bne $v0, $zero, .L80034C60
     addiu $a1, $a1, 0x1
    j .L80034C90
     sltu $v0, $a1, $v1
.L80034C7C:
    lbu $v0, 0x0($a0)
    addiu $a0, $a0, 0x1
    sb $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
.L80034C8C:
    sltu $v0, $a1, $v1
.L80034C90:
    bne $v0, $zero, .L80034C7C
     nop
.L80034C98:
    sra $a3, $a3, 1
    j .L80034BD0
     addiu $t0, $t0, -0x1
.L80034CA4:
    jr $ra
     nop

# @behaves main 80034D18 FileFindEntry
# WHAT IT DOES: Finds an entry in a file of files.
# HOW: The file begins with a table of the places, counted from its start. The original is from an assembly
#      file, with the routines below: their record unpack_state lies in the code, right in front of it.
# Entry: the file, the number of the entry. Exit: its address.
.section .text.FileFindEntry, "ax", @progbits
.globl FileFindEntry
FileFindEntry:
    sll $a1, $a1, 2
    addu $v1, $a0, $a1
    lw $v0, 0x0($v1)
    jr $ra
     addu $v0, $v0, $a0

# @routine main 80034D2C UnpackBegin
# WHAT IT DOES: Sets up the unpacking of a file that comes in parts.
# HOW: The first call of UnpackPart after it begins the file.
# Entry: where the parts will lie, where the unpacked file goes to. Exit: unpack_state.
.section .text.UnpackBegin, "ax", @progbits
.globl UnpackBegin
UnpackBegin:
    lui $v0, %hi(UnpackRun)
    addiu $v0, $v0, %lo(UnpackRun)
    lui $at, %hi(unpack_state)
    sw $a0, %lo(unpack_state)($at)
    lui $at, %hi(D_80034CF4)
    sw $a1, %lo(D_80034CF4)($at)
    lui $at, %hi(D_80034CFC)
    sw $a1, %lo(D_80034CFC)($at)
    lui $at, %hi(D_80034D14)
    sw $v0, %lo(D_80034D14)($at)
    jr $ra
     nop

# @behaves main 80034D5C UnpackPart
# WHAT IT DOES: Unpacks one part of a file.
# HOW: The original is written by hand: it loads the registers that the routine below left and jumps into
#      its middle. Here that routine reads the record itself and is told whether the file begins.
# Entry: the part, at the place in unpack_state. Exit: 1 when the next part is needed, 0 at the end of the
#      file.
.section .text.UnpackPart, "ax", @progbits
.globl UnpackPart
UnpackPart:
    lui $v0, %hi(D_80034D14)
    lw $v0, %lo(D_80034D14)($v0)
    lui $t0, %hi(unpack_state)
    lw $t0, %lo(unpack_state)($t0)
    lui $t1, %hi(D_80034CF4)
    lw $t1, %lo(D_80034CF4)($t1)
    lui $t2, %hi(D_80034CF8)
    lw $t2, %lo(D_80034CF8)($t2)
    lui $t4, %hi(D_80034CFC)
    lw $t4, %lo(D_80034CFC)($t4)
    lui $t5, %hi(D_80034D00)
    lw $t5, %lo(D_80034D00)($t5)
    lui $t6, %hi(D_80034D04)
    lw $t6, %lo(D_80034D04)($t6)
    ori $t7, $zero, 0x4800
    lui $a0, %hi(D_80034D08)
    lw $a0, %lo(D_80034D08)($a0)
    lui $at, %hi(D_80034D10)
    sw $ra, %lo(D_80034D10)($at)
    jr $v0
     nop

# @behaves main 80034DB0 UnpackBreak
# WHAT IT DOES: Breaks off the unpacking at the end of a part.
# HOW: Keeps all that the next part needs. The original is written by hand: it stores the registers and
#      goes back to the caller of UnpackPart.
# Entry: the state of the unpacking; place is the first half of a piece whose second byte is still to come,
#      or -1. Exit: 1.
.section .text.UnpackBreak, "ax", @progbits
.globl UnpackBreak
UnpackBreak:
    lui $at, %hi(D_80034D14)
    sw $ra, %lo(D_80034D14)($at)
    lui $ra, %hi(D_80034D10)
    lw $ra, %lo(D_80034D10)($ra)
    lui $at, %hi(unpack_state)
    sw $t0, %lo(unpack_state)($at)
    lui $at, %hi(D_80034CF4)
    sw $t1, %lo(D_80034CF4)($at)
    lui $at, %hi(D_80034CF8)
    sw $t2, %lo(D_80034CF8)($at)
    lui $at, %hi(D_80034CFC)
    sw $t4, %lo(D_80034CFC)($at)
    lui $at, %hi(D_80034D00)
    sw $t5, %lo(D_80034D00)($at)
    lui $at, %hi(D_80034D04)
    sw $t6, %lo(D_80034D04)($at)
    lui $at, %hi(D_80034D08)
    sw $a0, %lo(D_80034D08)($at)
    jr $ra
     ori $v0, $zero, 0x1

# @behaves main 80034E00 UnpackRun
# WHAT IT DOES: Unpacks a file up to the end of the part that is there.
# HOW: As FileUnpack, but it counts the bytes of the part, 18432, and breaks off when they are used up,
#      also between the two bytes of a piece. The original is written by hand and goes on in its middle;
#      here the record says where, and the bits move on before the break and not after it.
# Entry: 1 when the file begins. Exit: 0 at the end of the file, 1 when the next part is needed.
.section .text.UnpackRun, "ax", @progbits
.globl UnpackRun
UnpackRun:
    lw $t2, 0x0($t0)
    addiu $t0, $t0, 0x4
    addiu $t7, $t7, -0x4
    addu $t6, $zero, $zero
.L80034E10:
    bne $t6, $zero, .L80034E40
     nop
    ori $t6, $zero, 0x8
    lbu $t5, 0x0($t0)
    addiu $t0, $t0, 0x1
    addiu $t2, $t2, -0x1
    beq $t2, $zero, .L80034F34
     addiu $t7, $t7, -0x1
    bne $t7, $zero, .L80034E40
     nop
    jal UnpackBreak
     nop
.L80034E40:
    andi $v0, $t5, 0x1
    beq $v0, $zero, .L80034E7C
     nop
    lbu $v0, 0x0($t0)
    addiu $t0, $t0, 0x1
    sb $v0, 0x0($t1)
    addiu $t1, $t1, 0x1
    addiu $t2, $t2, -0x1
    beq $t2, $zero, .L80034F34
     addiu $t7, $t7, -0x1
    bne $t7, $zero, .L80034F24
     nop
    jal UnpackBreak
     nop
    j .L80034F24
.L80034E7C:
     lbu $a0, 0x0($t0)
    addiu $t0, $t0, 0x1
    addiu $t7, $t7, -0x1
    bne $t7, $zero, .L80034E98
     nop
    jal UnpackBreak
     nop
.L80034E98:
    lbu $a1, 0x0($t0)
    addiu $t0, $t0, 0x1
    andi $v0, $a1, 0xF0
    sll $v0, $v0, 4
    or $a0, $a0, $v0
    andi $v0, $a1, 0xF
    addu $t3, $t1, $v0
    addiu $t3, $t3, 0x3
    addiu $v0, $a0, -0xFEE
    subu $v1, $t1, $t4
    subu $v0, $v1, $v0
    andi $v0, $v0, 0xFFF
    subu $a3, $t1, $v0
.L80034ECC:
    sltu $v0, $a3, $t4
    beq $v0, $zero, .L80034EE8
     nop
    sb $zero, 0x0($t1)
    addiu $t1, $t1, 0x1
    j .L80034ECC
     addiu $a3, $a3, 0x1
.L80034EE8:
    sltu $v0, $t1, $t3
    beq $v0, $zero, .L80034F08
     nop
    lbu $v0, 0x0($a3)
    addiu $a3, $a3, 0x1
    sb $v0, 0x0($t1)
    j .L80034EE8
     addiu $t1, $t1, 0x1
.L80034F08:
    addiu $t2, $t2, -0x2
    beq $t2, $zero, .L80034F34
     addiu $t7, $t7, -0x1
    bgtz $t7, .L80034F24
     nop
    jal UnpackBreak
     nop
.L80034F24:
    sra $t5, $t5, 1
    addiu $t6, $t6, -0x1
    j .L80034E10
     nop
.L80034F34:
    jr $ra
     addu $v0, $zero, $zero
