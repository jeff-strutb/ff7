# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine chocobo 800B0E7C ModelSeeThroughSet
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
    beq $v0, $zero, .L800B1240
     addu $t3, $zero, $zero
    addu $t1, $v1, $zero
.L800B0EA4:
    addu $t2, $zero, $zero
.L800B0EA8:
    lw $a2, 0x1C($t1)
    beq $t2, $zero, .L800B0EC0
     addu $a1, $zero, $zero
    lhu $v0, 0x16($t1)
    nop
    addu $a2, $a2, $v0
.L800B0EC0:
    lbu $a3, 0x4($t1)
    nop
    beq $a3, $zero, .L800B0F2C
     nop
    addiu $v1, $a2, 0x7
.L800B0ED4:
    beq $t0, $zero, .L800B0EE8
     nop
    lbu $v0, 0x0($v1)
    j .L800B0EF4
     ori $v0, $v0, 0x2
.L800B0EE8:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B0EF4:
    beq $t0, $zero, .L800B0F08
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B0F14
     ori $v0, $v0, 0x1
.L800B0F08:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B0F14:
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0x34
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B0ED4
     addiu $a2, $a2, 0x34
.L800B0F2C:
    lbu $a3, 0x5($t1)
    nop
    beq $a3, $zero, .L800B0F98
     addu $a1, $zero, $zero
    addiu $v1, $a2, 0x7
.L800B0F40:
    beq $t0, $zero, .L800B0F54
     nop
    lbu $v0, 0x0($v1)
    j .L800B0F60
     ori $v0, $v0, 0x2
.L800B0F54:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B0F60:
    beq $t0, $zero, .L800B0F74
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B0F80
     ori $v0, $v0, 0x1
.L800B0F74:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B0F80:
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0x28
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B0F40
     addiu $a2, $a2, 0x28
.L800B0F98:
    lbu $a3, 0x6($t1)
    nop
    beq $a3, $zero, .L800B1004
     addu $a1, $zero, $zero
    addiu $v1, $a2, 0x7
.L800B0FAC:
    beq $t0, $zero, .L800B0FC0
     nop
    lbu $v0, 0x0($v1)
    j .L800B0FCC
     ori $v0, $v0, 0x2
.L800B0FC0:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B0FCC:
    beq $t0, $zero, .L800B0FE0
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B0FEC
     ori $v0, $v0, 0x1
.L800B0FE0:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B0FEC:
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0x28
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B0FAC
     addiu $a2, $a2, 0x28
.L800B1004:
    lbu $a3, 0x7($t1)
    nop
    beq $a3, $zero, .L800B1070
     addu $a1, $zero, $zero
    addiu $v1, $a2, 0x7
.L800B1018:
    beq $t0, $zero, .L800B102C
     nop
    lbu $v0, 0x0($v1)
    j .L800B1038
     ori $v0, $v0, 0x2
.L800B102C:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B1038:
    beq $t0, $zero, .L800B104C
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B1058
     ori $v0, $v0, 0x1
.L800B104C:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B1058:
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0x20
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B1018
     addiu $a2, $a2, 0x20
.L800B1070:
    lbu $a3, 0x8($t1)
    nop
    beq $a3, $zero, .L800B10DC
     addu $a1, $zero, $zero
    addiu $v1, $a2, 0x7
.L800B1084:
    beq $t0, $zero, .L800B1098
     nop
    lbu $v0, 0x0($v1)
    j .L800B10A4
     ori $v0, $v0, 0x2
.L800B1098:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B10A4:
    beq $t0, $zero, .L800B10B8
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B10C4
     ori $v0, $v0, 0x1
.L800B10B8:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B10C4:
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0x14
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B1084
     addiu $a2, $a2, 0x14
.L800B10DC:
    lbu $a3, 0x9($t1)
    nop
    beq $a3, $zero, .L800B1148
     addu $a1, $zero, $zero
    addiu $v1, $a2, 0x7
.L800B10F0:
    beq $t0, $zero, .L800B1104
     nop
    lbu $v0, 0x0($v1)
    j .L800B1110
     ori $v0, $v0, 0x2
.L800B1104:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B1110:
    beq $t0, $zero, .L800B1124
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B1130
     ori $v0, $v0, 0x1
.L800B1124:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B1130:
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0x18
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B10F0
     addiu $a2, $a2, 0x18
.L800B1148:
    lbu $a3, 0xA($t1)
    nop
    beq $a3, $zero, .L800B11B4
     addu $a1, $zero, $zero
    addiu $v1, $a2, 0x7
.L800B115C:
    beq $t0, $zero, .L800B1170
     nop
    lbu $v0, 0x0($v1)
    j .L800B117C
     ori $v0, $v0, 0x2
.L800B1170:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B117C:
    beq $t0, $zero, .L800B1190
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B119C
     ori $v0, $v0, 0x1
.L800B1190:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B119C:
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0x1C
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B115C
     addiu $a2, $a2, 0x1C
.L800B11B4:
    lbu $a3, 0xB($t1)
    nop
    beq $a3, $zero, .L800B121C
     addu $a1, $zero, $zero
    addiu $v1, $a2, 0x7
.L800B11C8:
    beq $t0, $zero, .L800B11DC
     nop
    lbu $v0, 0x0($v1)
    j .L800B11E8
     ori $v0, $v0, 0x2
.L800B11DC:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800B11E8:
    beq $t0, $zero, .L800B11FC
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800B1208
     ori $v0, $v0, 0x1
.L800B11FC:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800B1208:
    sb $v0, 0x0($v1)
    addiu $a1, $a1, 0x1
    sltu $v0, $a1, $a3
    bne $v0, $zero, .L800B11C8
     addiu $v1, $v1, 0x24
.L800B121C:
    addiu $t2, $t2, 0x1
    sltiu $v0, $t2, 0x2
    bne $v0, $zero, .L800B0EA8
     nop
    lbu $v0, 0x3($a0)
    addiu $t3, $t3, 0x1
    sltu $v0, $t3, $v0
    bne $v0, $zero, .L800B0EA4
     addiu $t1, $t1, 0x20
.L800B1240:
    ori $v0, $zero, 0x1
    addiu $sp, $sp, 0x48
    jr $ra
     nop
