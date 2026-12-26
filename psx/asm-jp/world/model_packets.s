# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800C3D80 SetModelPartBlend
# WHAT IT DOES: Makes a part of a model see-through and drawn in its texture's own colours, or takes that back.
# HOW: Changes two bits of the code in every packet, for the eight kinds one after another, in both picture buffers.
# Entry: the part, 1 or 0. Exit: nothing.
.section .text.SetModelPartBlend, "ax", @progbits
.globl SetModelPartBlend
SetModelPartBlend:
    addiu $sp, $sp, -0x40
    addu $t1, $zero, $zero
.L800C3D88:
    lw $a3, 0x1C($a0)
    beq $t1, $zero, .L800C3DA0
     addu $a2, $zero, $zero
    lhu $v0, 0x16($a0)
    nop
    addu $a3, $a3, $v0
.L800C3DA0:
    lbu $t0, 0x4($a0)
    nop
    beq $t0, $zero, .L800C3E0C
     nop
    addiu $v1, $a3, 0x7
.L800C3DB4:
    beq $a1, $zero, .L800C3DC8
     nop
    lbu $v0, 0x0($v1)
    j .L800C3DD4
     ori $v0, $v0, 0x2
.L800C3DC8:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800C3DD4:
    beq $a1, $zero, .L800C3DE8
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800C3DF4
     ori $v0, $v0, 0x1
.L800C3DE8:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800C3DF4:
    sb $v0, 0x0($v1)
    addiu $a2, $a2, 0x1
    addiu $v1, $v1, 0x34
    sltu $v0, $a2, $t0
    bne $v0, $zero, .L800C3DB4
     addiu $a3, $a3, 0x34
.L800C3E0C:
    lbu $t0, 0x5($a0)
    nop
    beq $t0, $zero, .L800C3E78
     addu $a2, $zero, $zero
    addiu $v1, $a3, 0x7
.L800C3E20:
    beq $a1, $zero, .L800C3E34
     nop
    lbu $v0, 0x0($v1)
    j .L800C3E40
     ori $v0, $v0, 0x2
.L800C3E34:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800C3E40:
    beq $a1, $zero, .L800C3E54
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800C3E60
     ori $v0, $v0, 0x1
.L800C3E54:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800C3E60:
    sb $v0, 0x0($v1)
    addiu $a2, $a2, 0x1
    addiu $v1, $v1, 0x28
    sltu $v0, $a2, $t0
    bne $v0, $zero, .L800C3E20
     addiu $a3, $a3, 0x28
.L800C3E78:
    lbu $t0, 0x6($a0)
    nop
    beq $t0, $zero, .L800C3EE4
     addu $a2, $zero, $zero
    addiu $v1, $a3, 0x7
.L800C3E8C:
    beq $a1, $zero, .L800C3EA0
     nop
    lbu $v0, 0x0($v1)
    j .L800C3EAC
     ori $v0, $v0, 0x2
.L800C3EA0:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800C3EAC:
    beq $a1, $zero, .L800C3EC0
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800C3ECC
     ori $v0, $v0, 0x1
.L800C3EC0:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800C3ECC:
    sb $v0, 0x0($v1)
    addiu $a2, $a2, 0x1
    addiu $v1, $v1, 0x28
    sltu $v0, $a2, $t0
    bne $v0, $zero, .L800C3E8C
     addiu $a3, $a3, 0x28
.L800C3EE4:
    lbu $t0, 0x7($a0)
    nop
    beq $t0, $zero, .L800C3F50
     addu $a2, $zero, $zero
    addiu $v1, $a3, 0x7
.L800C3EF8:
    beq $a1, $zero, .L800C3F0C
     nop
    lbu $v0, 0x0($v1)
    j .L800C3F18
     ori $v0, $v0, 0x2
.L800C3F0C:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800C3F18:
    beq $a1, $zero, .L800C3F2C
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800C3F38
     ori $v0, $v0, 0x1
.L800C3F2C:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800C3F38:
    sb $v0, 0x0($v1)
    addiu $a2, $a2, 0x1
    addiu $v1, $v1, 0x20
    sltu $v0, $a2, $t0
    bne $v0, $zero, .L800C3EF8
     addiu $a3, $a3, 0x20
.L800C3F50:
    lbu $t0, 0x8($a0)
    nop
    beq $t0, $zero, .L800C3FBC
     addu $a2, $zero, $zero
    addiu $v1, $a3, 0x7
.L800C3F64:
    beq $a1, $zero, .L800C3F78
     nop
    lbu $v0, 0x0($v1)
    j .L800C3F84
     ori $v0, $v0, 0x2
.L800C3F78:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800C3F84:
    beq $a1, $zero, .L800C3F98
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800C3FA4
     ori $v0, $v0, 0x1
.L800C3F98:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800C3FA4:
    sb $v0, 0x0($v1)
    addiu $a2, $a2, 0x1
    addiu $v1, $v1, 0x14
    sltu $v0, $a2, $t0
    bne $v0, $zero, .L800C3F64
     addiu $a3, $a3, 0x14
.L800C3FBC:
    lbu $t0, 0x9($a0)
    nop
    beq $t0, $zero, .L800C4028
     addu $a2, $zero, $zero
    addiu $v1, $a3, 0x7
.L800C3FD0:
    beq $a1, $zero, .L800C3FE4
     nop
    lbu $v0, 0x0($v1)
    j .L800C3FF0
     ori $v0, $v0, 0x2
.L800C3FE4:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800C3FF0:
    beq $a1, $zero, .L800C4004
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800C4010
     ori $v0, $v0, 0x1
.L800C4004:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800C4010:
    sb $v0, 0x0($v1)
    addiu $a2, $a2, 0x1
    addiu $v1, $v1, 0x18
    sltu $v0, $a2, $t0
    bne $v0, $zero, .L800C3FD0
     addiu $a3, $a3, 0x18
.L800C4028:
    lbu $t0, 0xA($a0)
    nop
    beq $t0, $zero, .L800C4094
     addu $a2, $zero, $zero
    addiu $v1, $a3, 0x7
.L800C403C:
    beq $a1, $zero, .L800C4050
     nop
    lbu $v0, 0x0($v1)
    j .L800C405C
     ori $v0, $v0, 0x2
.L800C4050:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800C405C:
    beq $a1, $zero, .L800C4070
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800C407C
     ori $v0, $v0, 0x1
.L800C4070:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800C407C:
    sb $v0, 0x0($v1)
    addiu $a2, $a2, 0x1
    addiu $v1, $v1, 0x1C
    sltu $v0, $a2, $t0
    bne $v0, $zero, .L800C403C
     addiu $a3, $a3, 0x1C
.L800C4094:
    lbu $t0, 0xB($a0)
    nop
    beq $t0, $zero, .L800C40FC
     addu $a2, $zero, $zero
    addiu $v1, $a3, 0x7
.L800C40A8:
    beq $a1, $zero, .L800C40BC
     nop
    lbu $v0, 0x0($v1)
    j .L800C40C8
     ori $v0, $v0, 0x2
.L800C40BC:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFD
.L800C40C8:
    beq $a1, $zero, .L800C40DC
     sb $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    j .L800C40E8
     ori $v0, $v0, 0x1
.L800C40DC:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFE
.L800C40E8:
    sb $v0, 0x0($v1)
    addiu $a2, $a2, 0x1
    sltu $v0, $a2, $t0
    bne $v0, $zero, .L800C40A8
     addiu $v1, $v1, 0x24
.L800C40FC:
    addiu $t1, $t1, 0x1
    sltiu $v0, $t1, 0x2
    bne $v0, $zero, .L800C3D88
     nop
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine world 800C6568 GetWorldModelSize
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
    beq $a0, $zero, .L800C65AC
     addu $v1, $v1, $v0
.L800C6590:
    lhu $v0, 0x16($v1)
    addiu $a1, $a1, 0x1
    sll $v0, $v0, 1
    addu $a2, $a2, $v0
    sltu $v0, $a1, $a0
    bne $v0, $zero, .L800C6590
     addiu $v1, $v1, 0x20
.L800C65AC:
    addu $v0, $a2, $zero
    addiu $sp, $sp, 0x8
    jr $ra
     nop
