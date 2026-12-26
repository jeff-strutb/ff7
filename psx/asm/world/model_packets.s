# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800C3DB0 SetModelPartBlend
# WHAT IT DOES: Makes a part of a model see-through and drawn in its texture's own colours, or takes that back.
# HOW: Changes two bits of the code in every packet, for the eight kinds one after another, in both picture buffers.
# Entry: the part, 1 or 0. Exit: nothing.
.section .text.SetModelPartBlend, "ax", @progbits
.globl SetModelPartBlend
SetModelPartBlend:
    addiu $sp, $sp, -0x40
    addu $t1, $zero, $zero
.L800C3DB8:
    lw $a3, 0x1C($a0)
    beq $t1, $zero, .L800C3DD0
     addu $a2, $zero, $zero
    lhu $v0, 0x16($a0)
    nop
    addu $a3, $a3, $v0
.L800C3DD0:
    lbu $t0, 0x4($a0)
    nop
    beq $t0, $zero, .L800C3E3C
     nop
    addiu $v1, $a3, 0x7
.L800C3DE4:
    beq $a1, $zero, .L800C3DF8
     nop
    lbu $v0, 0x0($v1)
    j .L800C3E04
     ori $v0, $v0, 0x2
.L800C3DF8:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800C3E04:
    beq $a1, $zero, .L800C3E18
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800C3E24
     ori $v0, $v0, 0x1
.L800C3E18:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800C3E24:
    sb $v0, 0x0($v1)
    addiu $a2, $a2, 0x1
    addiu $v1, $v1, 0x34
    sltu $v0, $a2, $t0
    bne $v0, $zero, .L800C3DE4
     addiu $a3, $a3, 0x34
.L800C3E3C:
    lbu $t0, 0x5($a0)
    nop
    beq $t0, $zero, .L800C3EA8
     addu $a2, $zero, $zero
    addiu $v1, $a3, 0x7
.L800C3E50:
    beq $a1, $zero, .L800C3E64
     nop
    lbu $v0, 0x0($v1)
    j .L800C3E70
     ori $v0, $v0, 0x2
.L800C3E64:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800C3E70:
    beq $a1, $zero, .L800C3E84
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800C3E90
     ori $v0, $v0, 0x1
.L800C3E84:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800C3E90:
    sb $v0, 0x0($v1)
    addiu $a2, $a2, 0x1
    addiu $v1, $v1, 0x28
    sltu $v0, $a2, $t0
    bne $v0, $zero, .L800C3E50
     addiu $a3, $a3, 0x28
.L800C3EA8:
    lbu $t0, 0x6($a0)
    nop
    beq $t0, $zero, .L800C3F14
     addu $a2, $zero, $zero
    addiu $v1, $a3, 0x7
.L800C3EBC:
    beq $a1, $zero, .L800C3ED0
     nop
    lbu $v0, 0x0($v1)
    j .L800C3EDC
     ori $v0, $v0, 0x2
.L800C3ED0:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800C3EDC:
    beq $a1, $zero, .L800C3EF0
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800C3EFC
     ori $v0, $v0, 0x1
.L800C3EF0:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800C3EFC:
    sb $v0, 0x0($v1)
    addiu $a2, $a2, 0x1
    addiu $v1, $v1, 0x28
    sltu $v0, $a2, $t0
    bne $v0, $zero, .L800C3EBC
     addiu $a3, $a3, 0x28
.L800C3F14:
    lbu $t0, 0x7($a0)
    nop
    beq $t0, $zero, .L800C3F80
     addu $a2, $zero, $zero
    addiu $v1, $a3, 0x7
.L800C3F28:
    beq $a1, $zero, .L800C3F3C
     nop
    lbu $v0, 0x0($v1)
    j .L800C3F48
     ori $v0, $v0, 0x2
.L800C3F3C:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800C3F48:
    beq $a1, $zero, .L800C3F5C
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800C3F68
     ori $v0, $v0, 0x1
.L800C3F5C:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800C3F68:
    sb $v0, 0x0($v1)
    addiu $a2, $a2, 0x1
    addiu $v1, $v1, 0x20
    sltu $v0, $a2, $t0
    bne $v0, $zero, .L800C3F28
     addiu $a3, $a3, 0x20
.L800C3F80:
    lbu $t0, 0x8($a0)
    nop
    beq $t0, $zero, .L800C3FEC
     addu $a2, $zero, $zero
    addiu $v1, $a3, 0x7
.L800C3F94:
    beq $a1, $zero, .L800C3FA8
     nop
    lbu $v0, 0x0($v1)
    j .L800C3FB4
     ori $v0, $v0, 0x2
.L800C3FA8:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800C3FB4:
    beq $a1, $zero, .L800C3FC8
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800C3FD4
     ori $v0, $v0, 0x1
.L800C3FC8:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800C3FD4:
    sb $v0, 0x0($v1)
    addiu $a2, $a2, 0x1
    addiu $v1, $v1, 0x14
    sltu $v0, $a2, $t0
    bne $v0, $zero, .L800C3F94
     addiu $a3, $a3, 0x14
.L800C3FEC:
    lbu $t0, 0x9($a0)
    nop
    beq $t0, $zero, .L800C4058
     addu $a2, $zero, $zero
    addiu $v1, $a3, 0x7
.L800C4000:
    beq $a1, $zero, .L800C4014
     nop
    lbu $v0, 0x0($v1)
    j .L800C4020
     ori $v0, $v0, 0x2
.L800C4014:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800C4020:
    beq $a1, $zero, .L800C4034
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800C4040
     ori $v0, $v0, 0x1
.L800C4034:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800C4040:
    sb $v0, 0x0($v1)
    addiu $a2, $a2, 0x1
    addiu $v1, $v1, 0x18
    sltu $v0, $a2, $t0
    bne $v0, $zero, .L800C4000
     addiu $a3, $a3, 0x18
.L800C4058:
    lbu $t0, 0xA($a0)
    nop
    beq $t0, $zero, .L800C40C4
     addu $a2, $zero, $zero
    addiu $v1, $a3, 0x7
.L800C406C:
    beq $a1, $zero, .L800C4080
     nop
    lbu $v0, 0x0($v1)
    j .L800C408C
     ori $v0, $v0, 0x2
.L800C4080:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800C408C:
    beq $a1, $zero, .L800C40A0
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800C40AC
     ori $v0, $v0, 0x1
.L800C40A0:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800C40AC:
    sb $v0, 0x0($v1)
    addiu $a2, $a2, 0x1
    addiu $v1, $v1, 0x1C
    sltu $v0, $a2, $t0
    bne $v0, $zero, .L800C406C
     addiu $a3, $a3, 0x1C
.L800C40C4:
    lbu $t0, 0xB($a0)
    nop
    beq $t0, $zero, .L800C412C
     addu $a2, $zero, $zero
    addiu $v1, $a3, 0x7
.L800C40D8:
    beq $a1, $zero, .L800C40EC
     nop
    lbu $v0, 0x0($v1)
    j .L800C40F8
     ori $v0, $v0, 0x2
.L800C40EC:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800C40F8:
    beq $a1, $zero, .L800C410C
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800C4118
     ori $v0, $v0, 0x1
.L800C410C:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800C4118:
    sb $v0, 0x0($v1)
    addiu $a2, $a2, 0x1
    sltu $v0, $a2, $t0
    bne $v0, $zero, .L800C40D8
     addiu $v1, $v1, 0x24
.L800C412C:
    addiu $t1, $t1, 0x1
    sltiu $v0, $t1, 0x2
    bne $v0, $zero, .L800C3DB8
     nop
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine world 800C6598 GetWorldModelSize
# WHAT IT DOES: Gives how much memory a model takes for its matrices and packets.
# HOW: 32 bytes for each bone, and the packets of each part twice.
# Entry: the model. Exit: the size in bytes.
.section .text.GetWorldModelSize, "ax", @progbits
.globl GetWorldModelSize
GetWorldModelSize:
    addiu $sp, $sp, -0x8
    addu $a1, $zero, $zero
    lbu $v0, 0x2($a0)
    lhu $v1, 0x18($a0)
    sll $a2, $v0, 5
    lw $v0, 0x1C($a0)
    lbu $a0, 0x3($a0)
    nop
    beq $a0, $zero, .L800C65DC
     addu $v1, $v1, $v0
.L800C65C0:
    lhu $v0, 0x16($v1)
    addiu $a1, $a1, 0x1
    sll $v0, $v0, 1
    addu $a2, $a2, $v0
    sltu $v0, $a1, $a0
    bne $v0, $zero, .L800C65C0
     addiu $v1, $v1, 0x20
.L800C65DC:
    addu $v0, $a2, $zero
    addiu $sp, $sp, 0x8
    jr $ra
     nop
