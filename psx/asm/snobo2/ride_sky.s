# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800A6E18 DrawSaucerSky
# WHAT IT DOES: Draws the sky.
# HOW: On a piece with flag 2 it is one box in a single colour. Elsewhere three bands go from one colour to another;
#      they move up and down with the camera's tilt. When the last one begins below the top of the picture, a box in
#      the sky's upper colour fills what is free above. Everything goes behind the slope. In the Japanese release
#      there is no such box, and the bands stop when they have moved down to 24 pixels.
# Entry: the camera's turns. Exit: the packets are linked in.
.section .text.DrawSaucerSky, "ax", @progbits
.globl DrawSaucerSky
DrawSaucerSky:
    lui $v0, %hi(saucer_course_part)
    lw $v0, %lo(saucer_course_part)($v0)
    lui $v1, %hi(saucer_piece_in_part)
    lh $v1, %lo(saucer_piece_in_part)($v1)
    lui $a3, %hi(saucer_packet)
    lw $a3, %lo(saucer_packet)($a3)
    lw $v0, 0xC($v0)
    lui $t0, %hi(saucer_order_table)
    lw $t0, %lo(saucer_order_table)($t0)
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800A6EC8
     addiu $t1, $t0, 0x3FFC
    lui $a2, 0x60F0
    ori $a2, $a2, 0xA050
    lui $a1, 0xFF88
    ori $a1, $a1, 0xFF60
    lui $v1, 0xF0
    ori $v1, $v1, 0x140
    lui $a0, 0xFF
    lui $v0, 0x300
    sw $v0, 0x0($a3)
    sw $v1, 0xC($a3)
    lw $v1, 0x0($a3)
    ori $a0, $a0, 0xFFFF
    sw $a1, 0x8($a3)
    lui $a1, 0xFF00
    sw $a2, 0x4($a3)
    lw $v0, 0x3FFC($t0)
    and $v1, $v1, $a1
    and $v0, $v0, $a0
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    addiu $v1, $a3, 0x10
    lw $v0, 0x3FFC($t0)
    and $a0, $a3, $a0
    lui $at, %hi(saucer_packet)
    sw $v1, %lo(saucer_packet)($at)
    and $v0, $v0, $a1
    or $v0, $v0, $a0
    j .L800A7028
     sw $v0, 0x3FFC($t0)
.L800A6EC8:
    lui $t0, %hi(saucer_sky_bands)
    addiu $t0, $t0, %lo(saucer_sky_bands)
    ori $t3, $zero, 0x2
    lui $t6, 0x800
    lui $t2, 0xFF
    ori $t2, $t2, 0xFFFF
    lui $t4, 0xFF00
    addiu $a1, $t0, 0x2
    lui $v0, %hi(saucer_camera)
    lhu $v0, %lo(saucer_camera)($v0)
    addiu $a0, $a3, 0x20
    sll $v0, $v0, 16
    sra $v0, $v0, 18
    subu $v0, $zero, $v0
    addiu $t5, $v0, 0x20
.L800A6F04:
    sw $t6, 0x0($a3)
    lw $v0, 0x2($a1)
    nop
    sw $v0, -0x14($a0)
    sw $v0, -0x1C($a0)
    lw $v0, 0x6($a1)
    addiu $t3, $t3, -0x1
    sw $v0, -0x4($a0)
    sw $v0, -0xC($a0)
    lh $v0, 0x0($t0)
    addiu $t0, $t0, 0xC
    addu $a2, $t5, $v0
    sll $v1, $a2, 16
    ori $v0, $v1, 0xFF60
    ori $v1, $v1, 0xA0
    sw $v0, -0x18($a0)
    sw $v1, -0x10($a0)
    lh $v0, 0x0($a1)
    addiu $a1, $a1, 0xC
    addu $v0, $a2, $v0
    sll $v0, $v0, 16
    ori $v1, $v0, 0xFF60
    ori $v0, $v0, 0xA0
    sw $v1, -0x8($a0)
    sw $v0, 0x0($a0)
    addiu $a0, $a0, 0x24
    lw $v1, 0x0($a3)
    lw $v0, 0x0($t1)
    and $v1, $v1, $t4
    and $v0, $v0, $t2
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    and $v1, $a3, $t2
    lw $v0, 0x0($t1)
    nop
    and $v0, $v0, $t4
    or $v0, $v0, $v1
    sw $v0, 0x0($t1)
    addiu $v0, $zero, -0x1
    bne $t3, $v0, .L800A6F04
     addiu $a3, $a3, 0x24
    slti $v0, $a2, -0x77
    bne $v0, $zero, .L800A7020
     lui $a1, 0x60D7
    ori $a1, $a1, 0x5C0F
    lui $v1, 0xFF88
    ori $v1, $v1, 0xFF60
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    lui $v0, 0x300
    sw $v0, 0x0($a3)
    addiu $v0, $a2, 0x78
    subu $v0, $zero, $v0
    sll $v0, $v0, 16
    sw $v1, 0x8($a3)
    lw $v1, 0x0($a3)
    ori $v0, $v0, 0x140
    sw $a1, 0x4($a3)
    lui $a1, 0xFF00
    sw $v0, 0xC($a3)
    lw $v0, 0x0($t1)
    and $v1, $v1, $a1
    and $v0, $v0, $a0
    or $v1, $v1, $v0
    and $a0, $a3, $a0
    sw $v1, 0x0($a3)
    lw $v0, 0x0($t1)
    addiu $a3, $a3, 0x10
    and $v0, $v0, $a1
    or $v0, $v0, $a0
    sw $v0, 0x0($t1)
.L800A7020:
    lui $at, %hi(saucer_packet)
    sw $a3, %lo(saucer_packet)($at)
.L800A7028:
    jr $ra
     nop

# @routine snobo2 800A7030 DarkenSaucerScreen
# WHAT IT DOES: Lays a grey over the whole picture that is taken from it.
# HOW: The grey is one number for red, green and blue. The box is 320 by 240 pixels. The packet that sets the
#      blending to taking away is linked in after it, so it is drawn before it; which bits that needs depends on the
#      graphics chip.
# Entry: the grey, the place in the ordering table. Exit: the box and the packet with its mode are linked in.
.section .text.DarkenSaucerScreen, "ax", @progbits
.globl DarkenSaucerScreen
DarkenSaucerScreen:
    addiu $sp, $sp, -0x28
    addu $a2, $a0, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    sll $v0, $a2, 16
    sll $v1, $a2, 8
    or $v0, $v0, $v1
    or $a2, $a2, $v0
    lui $a3, 0xFF88
    ori $a3, $a3, 0xFF60
    lui $v1, 0xF0
    ori $v1, $v1, 0x140
    addu $a0, $s1, $zero
    sw $s0, 0x18($sp)
    lui $s0, %hi(saucer_packet)
    lw $s0, %lo(saucer_packet)($s0)
    lui $v0, 0x300
    sw $ra, 0x20($sp)
    addu $a1, $s0, $zero
    sw $v0, 0x0($s0)
    lui $v0, 0x6200
    or $a2, $a2, $v0
    sw $a2, 0x4($s0)
    sw $a3, 0x8($s0)
    jal AddPrim
     sw $v1, 0xC($s0)
    jal GetGraphType
     addiu $s0, $s0, 0x10
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800A70C4
     ori $a3, $zero, 0x100
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800A70C4
     ori $a3, $zero, 0x40
    ori $a3, $zero, 0x100
.L800A70C4:
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x1
    addu $a2, $zero, $zero
    jal SetDrawMode
     sw $zero, 0x10($sp)
    addu $a0, $s1, $zero
    jal AddPrim
     addu $a1, $s0, $zero
    addiu $v0, $s0, 0xC
    lui $at, %hi(saucer_packet)
    sw $v0, %lo(saucer_packet)($at)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
