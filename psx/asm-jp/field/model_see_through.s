# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800B1D54 ModelSeeThroughSet
# WHAT IT DOES: Effect 1: makes a model see-through, or solid again.
# HOW: Sets or clears two bits in the code of every packet, in both buffers: the one that mixes the polygon with
#      what is behind it, and the one that draws its texture without the light.
# Entry: the model, one byte: 1 for see-through, 0 for solid. Exit: 1.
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
    beq $v0, $zero, .L800B2118
     addu $t3, $zero, $zero
    addu $t1, $v1, $zero
.L800B1D7C:
    addu $t2, $zero, $zero
.L800B1D80:
    lw $a2, 0x1C($t1)
    beq $t2, $zero, .L800B1D98
     addu $a1, $zero, $zero
    lhu $v0, 0x16($t1)
    nop
    addu $a2, $a2, $v0
.L800B1D98:
    lbu $a3, 0x4($t1)
    nop
    beq $a3, $zero, .L800B1E04
     nop
    addiu $v1, $a2, 0x7
.L800B1DAC:
    beq $t0, $zero, .L800B1DC0
     nop
    lbu $v0, 0x0($v1)
    j .L800B1DCC
     ori $v0, $v0, 0x2
.L800B1DC0:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B1DCC:
    beq $t0, $zero, .L800B1DE0
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B1DEC
     ori $v0, $v0, 0x1
.L800B1DE0:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B1DEC:
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0x34
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B1DAC
     addiu $a2, $a2, 0x34
.L800B1E04:
    lbu $a3, 0x5($t1)
    nop
    beq $a3, $zero, .L800B1E70
     addu $a1, $zero, $zero
    addiu $v1, $a2, 0x7
.L800B1E18:
    beq $t0, $zero, .L800B1E2C
     nop
    lbu $v0, 0x0($v1)
    j .L800B1E38
     ori $v0, $v0, 0x2
.L800B1E2C:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B1E38:
    beq $t0, $zero, .L800B1E4C
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B1E58
     ori $v0, $v0, 0x1
.L800B1E4C:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B1E58:
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0x28
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B1E18
     addiu $a2, $a2, 0x28
.L800B1E70:
    lbu $a3, 0x6($t1)
    nop
    beq $a3, $zero, .L800B1EDC
     addu $a1, $zero, $zero
    addiu $v1, $a2, 0x7
.L800B1E84:
    beq $t0, $zero, .L800B1E98
     nop
    lbu $v0, 0x0($v1)
    j .L800B1EA4
     ori $v0, $v0, 0x2
.L800B1E98:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B1EA4:
    beq $t0, $zero, .L800B1EB8
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B1EC4
     ori $v0, $v0, 0x1
.L800B1EB8:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B1EC4:
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0x28
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B1E84
     addiu $a2, $a2, 0x28
.L800B1EDC:
    lbu $a3, 0x7($t1)
    nop
    beq $a3, $zero, .L800B1F48
     addu $a1, $zero, $zero
    addiu $v1, $a2, 0x7
.L800B1EF0:
    beq $t0, $zero, .L800B1F04
     nop
    lbu $v0, 0x0($v1)
    j .L800B1F10
     ori $v0, $v0, 0x2
.L800B1F04:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B1F10:
    beq $t0, $zero, .L800B1F24
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B1F30
     ori $v0, $v0, 0x1
.L800B1F24:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B1F30:
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0x20
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B1EF0
     addiu $a2, $a2, 0x20
.L800B1F48:
    lbu $a3, 0x8($t1)
    nop
    beq $a3, $zero, .L800B1FB4
     addu $a1, $zero, $zero
    addiu $v1, $a2, 0x7
.L800B1F5C:
    beq $t0, $zero, .L800B1F70
     nop
    lbu $v0, 0x0($v1)
    j .L800B1F7C
     ori $v0, $v0, 0x2
.L800B1F70:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B1F7C:
    beq $t0, $zero, .L800B1F90
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B1F9C
     ori $v0, $v0, 0x1
.L800B1F90:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B1F9C:
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0x14
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B1F5C
     addiu $a2, $a2, 0x14
.L800B1FB4:
    lbu $a3, 0x9($t1)
    nop
    beq $a3, $zero, .L800B2020
     addu $a1, $zero, $zero
    addiu $v1, $a2, 0x7
.L800B1FC8:
    beq $t0, $zero, .L800B1FDC
     nop
    lbu $v0, 0x0($v1)
    j .L800B1FE8
     ori $v0, $v0, 0x2
.L800B1FDC:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B1FE8:
    beq $t0, $zero, .L800B1FFC
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B2008
     ori $v0, $v0, 0x1
.L800B1FFC:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B2008:
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0x18
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B1FC8
     addiu $a2, $a2, 0x18
.L800B2020:
    lbu $a3, 0xA($t1)
    nop
    beq $a3, $zero, .L800B208C
     addu $a1, $zero, $zero
    addiu $v1, $a2, 0x7
.L800B2034:
    beq $t0, $zero, .L800B2048
     nop
    lbu $v0, 0x0($v1)
    j .L800B2054
     ori $v0, $v0, 0x2
.L800B2048:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B2054:
    beq $t0, $zero, .L800B2068
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B2074
     ori $v0, $v0, 0x1
.L800B2068:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B2074:
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0x1C
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B2034
     addiu $a2, $a2, 0x1C
.L800B208C:
    lbu $a3, 0xB($t1)
    nop
    beq $a3, $zero, .L800B20F4
     addu $a1, $zero, $zero
    addiu $v1, $a2, 0x7
.L800B20A0:
    beq $t0, $zero, .L800B20B4
     nop
    lbu $v0, 0x0($v1)
    j .L800B20C0
     ori $v0, $v0, 0x2
.L800B20B4:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B20C0:
    beq $t0, $zero, .L800B20D4
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B20E0
     ori $v0, $v0, 0x1
.L800B20D4:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B20E0:
    sb $v0, 0x0($v1)
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B20A0
     addiu $v1, $v1, 0x24
.L800B20F4:
    addiu $t2, $t2, 0x1
    sltiu $v0, $t2, 0x2
    bne $v0, $zero, .L800B1D80
     nop
    lbu $v0, 0x3($a0)
    addiu $t3, $t3, 0x1
    sltu $v0, $t3, $v0
    bne $v0, $zero, .L800B1D7C
     addiu $t1, $t1, 0x20
.L800B2118:
    ori $v0, $zero, 0x1
    addiu $sp, $sp, 0x48
    jr $ra
     nop
