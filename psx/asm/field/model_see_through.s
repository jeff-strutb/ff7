# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800B2A00 ModelSeeThroughSet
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
    beq $v0, $zero, .L800B2DC4
     addu $t3, $zero, $zero
    addu $t1, $v1, $zero
.L800B2A28:
    addu $t2, $zero, $zero
.L800B2A2C:
    lw $a2, 0x1C($t1)
    beq $t2, $zero, .L800B2A44
     addu $a1, $zero, $zero
    lhu $v0, 0x16($t1)
    nop
    addu $a2, $a2, $v0
.L800B2A44:
    lbu $a3, 0x4($t1)
    nop
    beq $a3, $zero, .L800B2AB0
     nop
    addiu $v1, $a2, 0x7
.L800B2A58:
    beq $t0, $zero, .L800B2A6C
     nop
    lbu $v0, 0x0($v1)
    j .L800B2A78
     ori $v0, $v0, 0x2
.L800B2A6C:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B2A78:
    beq $t0, $zero, .L800B2A8C
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B2A98
     ori $v0, $v0, 0x1
.L800B2A8C:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B2A98:
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0x34
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B2A58
     addiu $a2, $a2, 0x34
.L800B2AB0:
    lbu $a3, 0x5($t1)
    nop
    beq $a3, $zero, .L800B2B1C
     addu $a1, $zero, $zero
    addiu $v1, $a2, 0x7
.L800B2AC4:
    beq $t0, $zero, .L800B2AD8
     nop
    lbu $v0, 0x0($v1)
    j .L800B2AE4
     ori $v0, $v0, 0x2
.L800B2AD8:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B2AE4:
    beq $t0, $zero, .L800B2AF8
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B2B04
     ori $v0, $v0, 0x1
.L800B2AF8:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B2B04:
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0x28
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B2AC4
     addiu $a2, $a2, 0x28
.L800B2B1C:
    lbu $a3, 0x6($t1)
    nop
    beq $a3, $zero, .L800B2B88
     addu $a1, $zero, $zero
    addiu $v1, $a2, 0x7
.L800B2B30:
    beq $t0, $zero, .L800B2B44
     nop
    lbu $v0, 0x0($v1)
    j .L800B2B50
     ori $v0, $v0, 0x2
.L800B2B44:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B2B50:
    beq $t0, $zero, .L800B2B64
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B2B70
     ori $v0, $v0, 0x1
.L800B2B64:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B2B70:
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0x28
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B2B30
     addiu $a2, $a2, 0x28
.L800B2B88:
    lbu $a3, 0x7($t1)
    nop
    beq $a3, $zero, .L800B2BF4
     addu $a1, $zero, $zero
    addiu $v1, $a2, 0x7
.L800B2B9C:
    beq $t0, $zero, .L800B2BB0
     nop
    lbu $v0, 0x0($v1)
    j .L800B2BBC
     ori $v0, $v0, 0x2
.L800B2BB0:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B2BBC:
    beq $t0, $zero, .L800B2BD0
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B2BDC
     ori $v0, $v0, 0x1
.L800B2BD0:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B2BDC:
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0x20
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B2B9C
     addiu $a2, $a2, 0x20
.L800B2BF4:
    lbu $a3, 0x8($t1)
    nop
    beq $a3, $zero, .L800B2C60
     addu $a1, $zero, $zero
    addiu $v1, $a2, 0x7
.L800B2C08:
    beq $t0, $zero, .L800B2C1C
     nop
    lbu $v0, 0x0($v1)
    j .L800B2C28
     ori $v0, $v0, 0x2
.L800B2C1C:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B2C28:
    beq $t0, $zero, .L800B2C3C
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B2C48
     ori $v0, $v0, 0x1
.L800B2C3C:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B2C48:
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0x14
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B2C08
     addiu $a2, $a2, 0x14
.L800B2C60:
    lbu $a3, 0x9($t1)
    nop
    beq $a3, $zero, .L800B2CCC
     addu $a1, $zero, $zero
    addiu $v1, $a2, 0x7
.L800B2C74:
    beq $t0, $zero, .L800B2C88
     nop
    lbu $v0, 0x0($v1)
    j .L800B2C94
     ori $v0, $v0, 0x2
.L800B2C88:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B2C94:
    beq $t0, $zero, .L800B2CA8
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B2CB4
     ori $v0, $v0, 0x1
.L800B2CA8:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B2CB4:
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0x18
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B2C74
     addiu $a2, $a2, 0x18
.L800B2CCC:
    lbu $a3, 0xA($t1)
    nop
    beq $a3, $zero, .L800B2D38
     addu $a1, $zero, $zero
    addiu $v1, $a2, 0x7
.L800B2CE0:
    beq $t0, $zero, .L800B2CF4
     nop
    lbu $v0, 0x0($v1)
    j .L800B2D00
     ori $v0, $v0, 0x2
.L800B2CF4:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B2D00:
    beq $t0, $zero, .L800B2D14
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B2D20
     ori $v0, $v0, 0x1
.L800B2D14:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B2D20:
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0x1C
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B2CE0
     addiu $a2, $a2, 0x1C
.L800B2D38:
    lbu $a3, 0xB($t1)
    nop
    beq $a3, $zero, .L800B2DA0
     addu $a1, $zero, $zero
    addiu $v1, $a2, 0x7
.L800B2D4C:
    beq $t0, $zero, .L800B2D60
     nop
    lbu $v0, 0x0($v1)
    j .L800B2D6C
     ori $v0, $v0, 0x2
.L800B2D60:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B2D6C:
    beq $t0, $zero, .L800B2D80
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B2D8C
     ori $v0, $v0, 0x1
.L800B2D80:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B2D8C:
    sb $v0, 0x0($v1)
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B2D4C
     addiu $v1, $v1, 0x24
.L800B2DA0:
    addiu $t2, $t2, 0x1
    sltiu $v0, $t2, 0x2
    bne $v0, $zero, .L800B2A2C
     nop
    lbu $v0, 0x3($a0)
    addiu $t3, $t3, 0x1
    sltu $v0, $t3, $v0
    bne $v0, $zero, .L800B2A28
     addiu $t1, $t1, 0x20
.L800B2DC4:
    ori $v0, $zero, 0x1
    addiu $sp, $sp, 0x48
    jr $ra
     nop
