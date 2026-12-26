# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine chocobo 800B1834 ModelSeeThroughSet
# WHAT IT DOES: Makes a model see-through, or solid again.
# HOW: Sets or clears two bits in the code of every packet, in both buffers: the one that mixes the polygon with
#      what is behind it, and the one that draws its texture without the light.
# Entry: the model, one byte: not 0 for see-through, 0 for solid. Exit: 1.
.section .text.ModelSeeThroughSet, "ax", @progbits
.globl ModelSeeThroughSet
ModelSeeThroughSet:
    addiu $sp, $sp, -0x48
    lhu $v0, 0x18($a0)
    lw $v1, 0x1C($a0)
    nop
    addu $v1, $v0, $v1
    lbu $v0, 0x3($a0)
    lbu $t0, 0x0($a1)
    beq $v0, $zero, .L800B1BF8
     addu $t3, $zero, $zero
    addu $t1, $v1, $zero
.L800B185C:
    addu $t2, $zero, $zero
.L800B1860:
    lw $a2, 0x1C($t1)
    beq $t2, $zero, .L800B1878
     addu $a1, $zero, $zero
    lhu $v0, 0x16($t1)
    nop
    addu $a2, $a2, $v0
.L800B1878:
    lbu $a3, 0x4($t1)
    nop
    beq $a3, $zero, .L800B18E4
     nop
    addiu $v1, $a2, 0x7
.L800B188C:
    beq $t0, $zero, .L800B18A0
     nop
    lbu $v0, 0x0($v1)
    j .L800B18AC
     ori $v0, $v0, 0x2
.L800B18A0:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B18AC:
    beq $t0, $zero, .L800B18C0
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B18CC
     ori $v0, $v0, 0x1
.L800B18C0:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B18CC:
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0x34
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B188C
     addiu $a2, $a2, 0x34
.L800B18E4:
    lbu $a3, 0x5($t1)
    nop
    beq $a3, $zero, .L800B1950
     addu $a1, $zero, $zero
    addiu $v1, $a2, 0x7
.L800B18F8:
    beq $t0, $zero, .L800B190C
     nop
    lbu $v0, 0x0($v1)
    j .L800B1918
     ori $v0, $v0, 0x2
.L800B190C:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B1918:
    beq $t0, $zero, .L800B192C
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B1938
     ori $v0, $v0, 0x1
.L800B192C:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B1938:
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0x28
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B18F8
     addiu $a2, $a2, 0x28
.L800B1950:
    lbu $a3, 0x6($t1)
    nop
    beq $a3, $zero, .L800B19BC
     addu $a1, $zero, $zero
    addiu $v1, $a2, 0x7
.L800B1964:
    beq $t0, $zero, .L800B1978
     nop
    lbu $v0, 0x0($v1)
    j .L800B1984
     ori $v0, $v0, 0x2
.L800B1978:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B1984:
    beq $t0, $zero, .L800B1998
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B19A4
     ori $v0, $v0, 0x1
.L800B1998:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B19A4:
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0x28
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B1964
     addiu $a2, $a2, 0x28
.L800B19BC:
    lbu $a3, 0x7($t1)
    nop
    beq $a3, $zero, .L800B1A28
     addu $a1, $zero, $zero
    addiu $v1, $a2, 0x7
.L800B19D0:
    beq $t0, $zero, .L800B19E4
     nop
    lbu $v0, 0x0($v1)
    j .L800B19F0
     ori $v0, $v0, 0x2
.L800B19E4:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B19F0:
    beq $t0, $zero, .L800B1A04
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B1A10
     ori $v0, $v0, 0x1
.L800B1A04:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B1A10:
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0x20
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B19D0
     addiu $a2, $a2, 0x20
.L800B1A28:
    lbu $a3, 0x8($t1)
    nop
    beq $a3, $zero, .L800B1A94
     addu $a1, $zero, $zero
    addiu $v1, $a2, 0x7
.L800B1A3C:
    beq $t0, $zero, .L800B1A50
     nop
    lbu $v0, 0x0($v1)
    j .L800B1A5C
     ori $v0, $v0, 0x2
.L800B1A50:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B1A5C:
    beq $t0, $zero, .L800B1A70
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B1A7C
     ori $v0, $v0, 0x1
.L800B1A70:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B1A7C:
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0x14
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B1A3C
     addiu $a2, $a2, 0x14
.L800B1A94:
    lbu $a3, 0x9($t1)
    nop
    beq $a3, $zero, .L800B1B00
     addu $a1, $zero, $zero
    addiu $v1, $a2, 0x7
.L800B1AA8:
    beq $t0, $zero, .L800B1ABC
     nop
    lbu $v0, 0x0($v1)
    j .L800B1AC8
     ori $v0, $v0, 0x2
.L800B1ABC:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B1AC8:
    beq $t0, $zero, .L800B1ADC
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B1AE8
     ori $v0, $v0, 0x1
.L800B1ADC:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B1AE8:
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0x18
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B1AA8
     addiu $a2, $a2, 0x18
.L800B1B00:
    lbu $a3, 0xA($t1)
    nop
    beq $a3, $zero, .L800B1B6C
     addu $a1, $zero, $zero
    addiu $v1, $a2, 0x7
.L800B1B14:
    beq $t0, $zero, .L800B1B28
     nop
    lbu $v0, 0x0($v1)
    j .L800B1B34
     ori $v0, $v0, 0x2
.L800B1B28:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B1B34:
    beq $t0, $zero, .L800B1B48
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B1B54
     ori $v0, $v0, 0x1
.L800B1B48:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B1B54:
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0x1C
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B1B14
     addiu $a2, $a2, 0x1C
.L800B1B6C:
    lbu $a3, 0xB($t1)
    nop
    beq $a3, $zero, .L800B1BD4
     addu $a1, $zero, $zero
    addiu $v1, $a2, 0x7
.L800B1B80:
    beq $t0, $zero, .L800B1B94
     nop
    lbu $v0, 0x0($v1)
    j .L800B1BA0
     ori $v0, $v0, 0x2
.L800B1B94:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B1BA0:
    beq $t0, $zero, .L800B1BB4
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B1BC0
     ori $v0, $v0, 0x1
.L800B1BB4:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B1BC0:
    sb $v0, 0x0($v1)
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B1B80
     addiu $v1, $v1, 0x24
.L800B1BD4:
    addiu $t2, $t2, 0x1
    sltiu $v0, $t2, 0x2
    bne $v0, $zero, .L800B1860
     nop
    lbu $v0, 0x3($a0)
    addiu $t3, $t3, 0x1
    sltu $v0, $t3, $v0
    bne $v0, $zero, .L800B185C
     addiu $t1, $t1, 0x20
.L800B1BF8:
    ori $v0, $zero, 0x1
    addiu $sp, $sp, 0x48
    jr $ra
     nop
