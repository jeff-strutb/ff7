# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800ACCBC DrawSaucerSnowSpray
# WHAT IT DOES: Draws the snow that flies up at the rider's feet while he is on the ground.
# HOW: A square with one of four pictures, which change every second frame. It is brighter at a higher speed. There is
#      none on pieces of the course with bit 0x10.
# Entry: the rider, the camera's matrix, the fast RAM, whether the race goes on. Exit: the packet is linked in.
.section .text.DrawSaucerSnowSpray, "ax", @progbits
.globl DrawSaucerSnowSpray
DrawSaucerSnowSpray:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(saucer_course_part)
    lw $v0, %lo(saucer_course_part)($v0)
    lui $v1, %hi(saucer_piece_in_part)
    lh $v1, %lo(saucer_piece_in_part)($v1)
    addu $t0, $a0, $zero
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $v0, 0xC($v0)
    addu $s3, $a1, $zero
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    andi $v0, $v0, 0x10
    bne $v0, $zero, .L800ACF70
     addu $s1, $a2, $zero
    beq $a3, $zero, .L800ACD28
     nop
    lui $v0, %hi(saucer_spray_picture)
    lhu $v0, %lo(saucer_spray_picture)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(saucer_spray_picture)
    sh $v0, %lo(saucer_spray_picture)($at)
.L800ACD28:
    lh $v0, 0x12($t0)
    nop
    slti $v0, $v0, 0x3
    beq $v0, $zero, .L800ACF70
     lui $v0, 0x900
    lui $s2, %hi(saucer_packet)
    lw $s2, %lo(saucer_packet)($s2)
    nop
    sw $v0, 0x0($s2)
    lhu $v0, 0x14($t0)
    nop
    sll $v0, $v0, 16
    sra $a2, $v0, 19
    sltiu $v0, $a2, 0xF1
    bne $v0, $zero, .L800ACD6C
     addu $a0, $s3, $zero
    ori $a2, $zero, 0xF0
.L800ACD6C:
    sll $v1, $a2, 16
    sll $v0, $a2, 8
    lui $a1, 0x2E00
    or $v0, $v0, $a1
    or $v1, $v1, $v0
    or $v1, $v1, $a2
    addiu $s0, $s1, 0x10
    addu $a1, $s0, $zero
    addiu $a2, $s1, 0x54
    sw $v1, 0x4($s2)
    lw $v0, 0x24($t0)
    lui $v1, %hi(saucer_piece_origin)
    lhu $v1, %lo(saucer_piece_origin)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    sh $v0, 0x10($s1)
    lw $v0, 0x28($t0)
    lui $v1, %hi(D_80106A64)
    lhu $v1, %lo(D_80106A64)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    sh $v0, 0x12($s1)
    lw $v0, 0x2C($t0)
    lui $v1, %hi(D_80106A68)
    lhu $v1, %lo(D_80106A68)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    jal ApplyMatrix
     sh $v0, 0x14($s1)
    lw $v0, 0x54($s1)
    lw $v1, 0x14($s3)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x54($s1)
    lw $v0, 0x58($s1)
    lw $v1, 0x18($s3)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x58($s1)
    lw $v0, 0x5C($s1)
    lw $v1, 0x1C($s3)
    addiu $a0, $s1, 0x40
    addu $v0, $v0, $v1
    jal SetTransMatrix
     sw $v0, 0x5C($s1)
    sh $zero, 0x14($s1)
    sh $zero, 0x12($s1)
    sh $zero, 0x10($s1)
    addu $t4, $s0, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addu $t4, $s1, $zero
    swc2 $14, 0x0($t4)
    addiu $v0, $s1, 0x4
    addu $t4, $v0, $zero
    mfc2 $t5, $19
    nop
    sra $t5, $t5, 2
    sw $t5, 0x0($t4)
    lh $v1, 0x0($s1)
    lh $s0, 0x2($s1)
    lui $v0, %hi(saucer_spray_picture)
    lhu $v0, %lo(saucer_spray_picture)($v0)
    addiu $a2, $v1, -0x20
    addiu $v1, $v1, 0x20
    addiu $a0, $s0, -0x28
    addiu $a1, $s0, 0x18
    sll $v0, $v0, 4
    andi $v0, $v0, 0x60
    addiu $s0, $v0, 0x80
    sll $a3, $s0, 8
    sll $a0, $a0, 16
    andi $a2, $a2, 0xFFFF
    or $v0, $a0, $a2
    andi $v1, $v1, 0xFFFF
    or $a0, $a0, $v1
    sll $a1, $a1, 16
    or $a2, $a1, $a2
    or $a1, $a1, $v1
    andi $s1, $a3, 0xFFFF
    sw $v0, 0x8($s2)
    lui $v0, 0x78C0
    or $v0, $s1, $v0
    sw $a0, 0x10($s2)
    sw $a2, 0x18($s2)
    sw $a1, 0x20($s2)
    jal GetGraphType
     sw $v0, 0xC($s2)
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800ACEFC
     lui $v0, 0xA5
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800ACEFC
     lui $v0, 0x35
    lui $v0, 0xA5
.L800ACEFC:
    ori $v0, $v0, 0x1F
    or $a3, $s1, $v0
    addiu $v0, $s0, 0x1F
    sll $v0, $v0, 8
    ori $v1, $v0, 0x1F
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    andi $v0, $v0, 0xFF00
    lui $a0, %hi(saucer_order_table)
    lw $a0, %lo(saucer_order_table)($a0)
    andi $v1, $v1, 0xFFFF
    sw $v1, 0x24($s2)
    lw $v1, 0x0($s2)
    lui $a2, 0xFF00
    sw $a3, 0x14($s2)
    sw $v0, 0x1C($s2)
    lw $v0, 0x4($a0)
    and $v1, $v1, $a2
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    sw $v1, 0x0($s2)
    addiu $v1, $s2, 0x28
    lw $v0, 0x4($a0)
    and $a1, $s2, $a1
    lui $at, %hi(saucer_packet)
    sw $v1, %lo(saucer_packet)($at)
    and $v0, $v0, $a2
    or $v0, $v0, $a1
    sw $v0, 0x4($a0)
.L800ACF70:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
