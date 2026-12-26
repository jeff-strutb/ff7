# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800A46E4 DrawFortMap
# WHAT IT DOES: Draws the part of the map that is in view.
# HOW: The map is a picture of 16 by 16 tiles. Four texture pages can show at once: left and right, and once more below
#      where the view goes over the end of a page. Each part ends with the draw mode of its page. Line 496 of a page
#      holds a palette, so the last row of tiles starts a line earlier.
# Entry: the list of packets. Exit: always 1.
.section .text.DrawFortMap, "ax", @progbits
.globl DrawFortMap
DrawFortMap:
    addiu $sp, $sp, -0x50
    sw $s1, 0x34($sp)
    addu $s1, $a0, $zero
    lui $v0, %hi(fort_current_buffer)
    lw $v0, %lo(fort_current_buffer)($v0)
    lui $a0, %hi(fort_drawn_view_y)
    lhu $a0, %lo(fort_drawn_view_y)($a0)
    lui $v1, %hi(fort_drawn_view_x)
    lhu $v1, %lo(fort_drawn_view_x)($v1)
    sw $ra, 0x4C($sp)
    sw $s6, 0x48($sp)
    sw $s5, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s0, 0x30($sp)
    addiu $s0, $v0, 0x5330
    srl $v0, $a0, 8
    sll $s3, $v0, 1
    andi $a1, $a0, 0xF0
    ori $v0, $zero, 0x100
    subu $s2, $v0, $a1
    andi $s5, $v1, 0xF
    addiu $v1, $zero, -0x10
    lui $v0, %hi(fort_drawn_view_y)
    lhu $v0, %lo(fort_drawn_view_y)($v0)
    nop
    andi $s6, $v0, 0xF
    slti $v0, $s2, 0xE0
    bne $v0, $zero, .L800A4764
     and $s4, $a0, $v1
    ori $s2, $zero, 0xE0
.L800A4764:
    addu $s2, $s2, $s4
    addu $a3, $s4, $zero
    slt $v0, $a3, $s2
    beq $v0, $zero, .L800A481C
     subu $t0, $zero, $s6
    ori $t4, $zero, 0x1F0
    lui $t2, 0xFF
    ori $t2, $t2, 0xFFFF
    lui $t3, 0xFF00
.L800A4788:
    bne $a3, $t4, .L800A4794
     addu $t1, $a3, $zero
    ori $t1, $zero, 0x1EF
.L800A4794:
    lui $v0, %hi(fort_drawn_view_x)
    lhu $v0, %lo(fort_drawn_view_x)($v0)
    nop
    andi $a0, $v0, 0xFF0
    slti $v0, $a0, 0x100
    beq $v0, $zero, .L800A480C
     subu $a2, $zero, $s5
    addiu $a1, $s0, 0xA
.L800A47B4:
    sh $a2, -0x2($a1)
    addiu $a2, $a2, 0x10
    sb $a0, 0x2($a1)
    sb $t1, 0x3($a1)
    sh $t0, 0x0($a1)
    addiu $a1, $a1, 0x10
    addiu $a0, $a0, 0x10
    lw $v0, 0x0($s0)
    lw $v1, 0x3FFC($s1)
    and $v0, $v0, $t3
    and $v1, $v1, $t2
    or $v0, $v0, $v1
    and $v1, $s0, $t2
    sw $v0, 0x0($s0)
    lw $v0, 0x3FFC($s1)
    nop
    and $v0, $v0, $t3
    or $v0, $v0, $v1
    sw $v0, 0x3FFC($s1)
    slti $v0, $a0, 0x100
    bne $v0, $zero, .L800A47B4
     addiu $s0, $s0, 0x10
.L800A480C:
    addiu $a3, $a3, 0x10
    slt $v0, $a3, $s2
    bne $v0, $zero, .L800A4788
     addiu $t0, $t0, 0x10
.L800A481C:
    sll $a1, $s3, 1
    addu $a1, $a1, $s3
    addiu $s3, $s3, 0x1
    addiu $a0, $s1, 0x3FFC
    sll $a1, $a1, 2
    lui $v0, %hi(fort_current_buffer)
    lw $v0, %lo(fort_current_buffer)($v0)
    addiu $a1, $a1, 0x6590
    jal AddPrim
     addu $a1, $a1, $v0
    addu $a3, $s4, $zero
    slt $v0, $a3, $s2
    beq $v0, $zero, .L800A48F8
     subu $t0, $zero, $s6
    ori $t6, $zero, 0x1F0
    ori $t5, $zero, 0x100
    lui $t3, 0xFF
    ori $t3, $t3, 0xFFFF
    lui $t4, 0xFF00
.L800A4868:
    bne $a3, $t6, .L800A4874
     addu $t1, $a3, $zero
    ori $t1, $zero, 0x1EF
.L800A4874:
    lui $v0, %hi(fort_drawn_view_x)
    lhu $v0, %lo(fort_drawn_view_x)($v0)
    addu $a0, $zero, $zero
    addiu $t2, $v0, 0x40
    beq $t2, $zero, .L800A48E8
     subu $a2, $t5, $v0
    addiu $a1, $s0, 0xA
.L800A4890:
    sh $a2, -0x2($a1)
    addiu $a2, $a2, 0x10
    sb $a0, 0x2($a1)
    sb $t1, 0x3($a1)
    sh $t0, 0x0($a1)
    addiu $a1, $a1, 0x10
    addiu $a0, $a0, 0x10
    lw $v0, 0x0($s0)
    lw $v1, 0x3FFC($s1)
    and $v0, $v0, $t4
    and $v1, $v1, $t3
    or $v0, $v0, $v1
    and $v1, $s0, $t3
    sw $v0, 0x0($s0)
    lw $v0, 0x3FFC($s1)
    nop
    and $v0, $v0, $t4
    or $v0, $v0, $v1
    sw $v0, 0x3FFC($s1)
    slt $v0, $a0, $t2
    bne $v0, $zero, .L800A4890
     addiu $s0, $s0, 0x10
.L800A48E8:
    addiu $a3, $a3, 0x10
    slt $v0, $a3, $s2
    bne $v0, $zero, .L800A4868
     addiu $t0, $t0, 0x10
.L800A48F8:
    sll $a1, $s3, 1
    addu $a1, $a1, $s3
    addiu $s3, $s3, 0x1
    addiu $a0, $s1, 0x3FFC
    sll $a1, $a1, 2
    lui $v0, %hi(fort_current_buffer)
    lw $v0, %lo(fort_current_buffer)($v0)
    addiu $a1, $a1, 0x6590
    jal AddPrim
     addu $a1, $a1, $v0
    andi $v0, $s4, 0xF0
    addiu $s2, $v0, -0x20
    blez $s2, .L800A4AFC
     slti $v0, $s2, 0xE0
    bne $v0, $zero, .L800A493C
     addu $a3, $zero, $zero
    ori $s2, $zero, 0xE0
.L800A493C:
    lui $v1, %hi(fort_drawn_view_y)
    lbu $v1, %lo(fort_drawn_view_y)($v1)
    ori $v0, $zero, 0x100
    blez $s2, .L800A49F4
     subu $t0, $v0, $v1
    ori $t4, $zero, 0x1F0
    lui $t2, 0xFF
    ori $t2, $t2, 0xFFFF
    lui $t3, 0xFF00
.L800A4960:
    bne $a3, $t4, .L800A496C
     addu $t1, $a3, $zero
    ori $t1, $zero, 0x1EF
.L800A496C:
    lui $v0, %hi(fort_drawn_view_x)
    lhu $v0, %lo(fort_drawn_view_x)($v0)
    nop
    andi $a0, $v0, 0xFF0
    slti $v0, $a0, 0x100
    beq $v0, $zero, .L800A49E4
     subu $a2, $zero, $s5
    addiu $a1, $s0, 0xA
.L800A498C:
    sh $a2, -0x2($a1)
    addiu $a2, $a2, 0x10
    sb $a0, 0x2($a1)
    sb $t1, 0x3($a1)
    sh $t0, 0x0($a1)
    addiu $a1, $a1, 0x10
    addiu $a0, $a0, 0x10
    lw $v0, 0x0($s0)
    lw $v1, 0x3FFC($s1)
    and $v0, $v0, $t3
    and $v1, $v1, $t2
    or $v0, $v0, $v1
    and $v1, $s0, $t2
    sw $v0, 0x0($s0)
    lw $v0, 0x3FFC($s1)
    nop
    and $v0, $v0, $t3
    or $v0, $v0, $v1
    sw $v0, 0x3FFC($s1)
    slti $v0, $a0, 0x100
    bne $v0, $zero, .L800A498C
     addiu $s0, $s0, 0x10
.L800A49E4:
    addiu $a3, $a3, 0x10
    slt $v0, $a3, $s2
    bne $v0, $zero, .L800A4960
     addiu $t0, $t0, 0x10
.L800A49F4:
    sll $a1, $s3, 1
    addu $a1, $a1, $s3
    addiu $s3, $s3, 0x1
    addiu $a0, $s1, 0x3FFC
    sll $a1, $a1, 2
    lui $v0, %hi(fort_current_buffer)
    lw $v0, %lo(fort_current_buffer)($v0)
    addiu $a1, $a1, 0x6590
    jal AddPrim
     addu $a1, $a1, $v0
    addu $a3, $zero, $zero
    lui $v1, %hi(fort_drawn_view_y)
    lbu $v1, %lo(fort_drawn_view_y)($v1)
    ori $v0, $zero, 0x100
    blez $s2, .L800A4AD8
     subu $t0, $v0, $v1
    ori $t6, $zero, 0x1F0
    ori $t5, $zero, 0x100
    lui $t3, 0xFF
    ori $t3, $t3, 0xFFFF
    lui $t4, 0xFF00
.L800A4A48:
    bne $a3, $t6, .L800A4A54
     addu $t1, $a3, $zero
    ori $t1, $zero, 0x1EF
.L800A4A54:
    lui $v0, %hi(fort_drawn_view_x)
    lhu $v0, %lo(fort_drawn_view_x)($v0)
    addu $a0, $zero, $zero
    addiu $t2, $v0, 0x40
    beq $t2, $zero, .L800A4AC8
     subu $a2, $t5, $v0
    addiu $a1, $s0, 0xA
.L800A4A70:
    sh $a2, -0x2($a1)
    addiu $a2, $a2, 0x10
    sb $a0, 0x2($a1)
    sb $t1, 0x3($a1)
    sh $t0, 0x0($a1)
    addiu $a1, $a1, 0x10
    addiu $a0, $a0, 0x10
    lw $v0, 0x0($s0)
    lw $v1, 0x3FFC($s1)
    and $v0, $v0, $t4
    and $v1, $v1, $t3
    or $v0, $v0, $v1
    and $v1, $s0, $t3
    sw $v0, 0x0($s0)
    lw $v0, 0x3FFC($s1)
    nop
    and $v0, $v0, $t4
    or $v0, $v0, $v1
    sw $v0, 0x3FFC($s1)
    slt $v0, $a0, $t2
    bne $v0, $zero, .L800A4A70
     addiu $s0, $s0, 0x10
.L800A4AC8:
    addiu $a3, $a3, 0x10
    slt $v0, $a3, $s2
    bne $v0, $zero, .L800A4A48
     addiu $t0, $t0, 0x10
.L800A4AD8:
    addiu $a0, $s1, 0x3FFC
    sll $a1, $s3, 1
    addu $a1, $a1, $s3
    sll $a1, $a1, 2
    lui $v0, %hi(fort_current_buffer)
    lw $v0, %lo(fort_current_buffer)($v0)
    addiu $a1, $a1, 0x6590
    jal AddPrim
     addu $a1, $a1, $v0
.L800A4AFC:
    ori $v0, $zero, 0x1
    lw $ra, 0x4C($sp)
    lw $s6, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop
