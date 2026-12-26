# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hades 801B14A0 DrawHadesRingQuads
# WHAT IT DOES: Draws the shaded quads of a ring.
# HOW: The colours come from the ring, not from the mesh, which only says how bright each corner is. Both sides are drawn, half
#      clear. Nothing is left out for being too far away.
# Entry: the working memory with the ring's two colours, the points, the list of quads, how far the first colour goes to the
#        second. Exit: the end of the list; the packet pointer in the working memory moves on.
.section .text.DrawHadesRingQuads, "ax", @progbits
.globl DrawHadesRingQuads
DrawHadesRingQuads:
    addiu $sp, $sp, -0x68
    sw $s1, 0x44($sp)
    addu $s1, $a0, $zero
    sw $s7, 0x5C($sp)
    addu $s7, $a1, $zero
    sw $fp, 0x60($sp)
    addu $fp, $a3, $zero
    addiu $t1, $a2, 0x4
    ori $v1, $zero, 0xE
    sw $ra, 0x64($sp)
    sw $s6, 0x58($sp)
    sw $s5, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s0, 0x40($sp)
    sw $t1, 0x28($sp)
    sw $zero, 0x18($sp)
    lw $s2, 0xC($s1)
    lw $v0, 0x8($s1)
    lw $t0, 0x0($a2)
    subu $v1, $v1, $v0
    sw $t0, 0x10($sp)
    blez $t0, .L801B1904
     sw $v1, 0x20($sp)
    addiu $s6, $s1, 0x138
    addiu $s5, $s1, 0xB0
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    sw $t1, 0x30($sp)
    addiu $s3, $a2, 0x18
    addiu $s4, $s2, 0x7
.L801B1520:
    lw $t0, 0x28($sp)
    nop
    lhu $v0, 0x0($t0)
    nop
    addu $v0, $s7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x2B($s1)
    swr $v1, 0x28($s1)
    swl $a0, 0x2F($s1)
    swr $a0, 0x2C($s1)
    lhu $v0, -0x12($s3)
    nop
    addu $v0, $s7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x33($s1)
    swr $v1, 0x30($s1)
    swl $a0, 0x37($s1)
    swr $a0, 0x34($s1)
    lhu $v0, -0x10($s3)
    nop
    addu $v0, $s7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x3B($s1)
    swr $v1, 0x38($s1)
    swl $a0, 0x3F($s1)
    swr $a0, 0x3C($s1)
    lhu $v0, -0xE($s3)
    nop
    addu $v0, $s7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x43($s1)
    swr $v1, 0x40($s1)
    swl $a0, 0x47($s1)
    swr $a0, 0x44($s1)
    addiu $a0, $s1, 0x28
    addiu $v1, $s1, 0x30
    addiu $v0, $s1, 0x38
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x0($v1)
    lwc2 $3, 0x4($v1)
    lwc2 $4, 0x0($v0)
    lwc2 $5, 0x4($v0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $s1, 0x14
    swc2 $24, 0x0($v0)
    lw $v0, 0x14($s1)
    nop
    beq $v0, $zero, .L801B18DC
     addiu $a0, $s2, 0x8
    addiu $v1, $s2, 0x10
    addiu $v0, $s2, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    addiu $v0, $s1, 0x40
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $s2, 0x20
    swc2 $14, 0x0($v0)
    nop
    nop
    .word 0x4B68002E         # cop2 0x168002E
    addiu $v0, $s1, 0x1C
    swc2 $7, 0x0($v0)
    lbu $v0, -0xC($s3)
    nop
    beq $v0, $zero, .L801B16EC
     sll $v0, $v0, 5
    ori $t1, $zero, 0x1000
    subu $s0, $t1, $v0
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lwc2 $6, 0x0($s6)
    mtc2 $s0, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    swc2 $22, 0x0($s5)
    lbu $a0, 0x13C($s1)
    lbu $a1, 0x13D($s1)
    lbu $a2, 0x13E($s1)
    jal SetFarColor
     nop
    lwc2 $6, 0x0($s5)
    mtc2 $fp, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $s2, 0x4
    swc2 $22, 0x0($v0)
    j .L801B16F0
     nop
.L801B16EC:
    sw $zero, -0x3($s4)
.L801B16F0:
    lbu $v0, -0x8($s3)
    nop
    beq $v0, $zero, .L801B1768
     sll $v0, $v0, 5
    ori $t0, $zero, 0x1000
    subu $s0, $t0, $v0
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lwc2 $6, 0x0($s6)
    mtc2 $s0, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    swc2 $22, 0x0($s5)
    lbu $a0, 0x13C($s1)
    lbu $a1, 0x13D($s1)
    lbu $a2, 0x13E($s1)
    jal SetFarColor
     nop
    lwc2 $6, 0x0($s5)
    mtc2 $fp, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $s2, 0xC
    swc2 $22, 0x0($v0)
    j .L801B176C
     nop
.L801B1768:
    sw $zero, 0x5($s4)
.L801B176C:
    lbu $v0, -0x4($s3)
    nop
    beq $v0, $zero, .L801B17E4
     sll $v0, $v0, 5
    ori $t1, $zero, 0x1000
    subu $s0, $t1, $v0
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lwc2 $6, 0x0($s6)
    mtc2 $s0, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    swc2 $22, 0x0($s5)
    lbu $a0, 0x13C($s1)
    lbu $a1, 0x13D($s1)
    lbu $a2, 0x13E($s1)
    jal SetFarColor
     nop
    lwc2 $6, 0x0($s5)
    mtc2 $fp, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $s2, 0x14
    swc2 $22, 0x0($v0)
    j .L801B17E8
     nop
.L801B17E4:
    sw $zero, 0xD($s4)
.L801B17E8:
    lbu $v0, 0x0($s3)
    nop
    beq $v0, $zero, .L801B1860
     sll $v0, $v0, 5
    ori $t0, $zero, 0x1000
    subu $s0, $t0, $v0
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lwc2 $6, 0x0($s6)
    mtc2 $s0, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    swc2 $22, 0x0($s5)
    lbu $a0, 0x13C($s1)
    lbu $a1, 0x13D($s1)
    lbu $a2, 0x13E($s1)
    jal SetFarColor
     nop
    lwc2 $6, 0x0($s5)
    mtc2 $fp, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $s2, 0x1C
    swc2 $22, 0x0($v0)
    j .L801B1868
     ori $v0, $zero, 0x8
.L801B1860:
    sw $zero, 0x15($s4)
    ori $v0, $zero, 0x8
.L801B1868:
    sb $v0, -0x4($s4)
    ori $v0, $zero, 0x3A
    lui $a1, 0xFF00
    sb $v0, 0x0($s4)
    addiu $s4, $s4, 0x24
    lw $v0, 0x1C($s1)
    lw $t1, 0x20($sp)
    lw $v1, 0x4($s1)
    lw $t0, 0x30($sp)
    srav $v0, $v0, $t1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    and $a0, $s2, $t0
    lw $v1, 0x0($s2)
    lw $v0, 0x0($v0)
    and $v1, $v1, $a1
    and $v0, $v0, $t0
    or $v1, $v1, $v0
    sw $v1, 0x0($s2)
    lw $v1, 0x1C($s1)
    lw $v0, 0x4($s1)
    srav $v1, $v1, $t1
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    addiu $s2, $s2, 0x24
    and $v0, $v0, $a1
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B18DC:
    addiu $s3, $s3, 0x18
    lw $t0, 0x28($sp)
    lw $t1, 0x18($sp)
    addiu $t0, $t0, 0x18
    sw $t0, 0x28($sp)
    lw $t0, 0x10($sp)
    addiu $t1, $t1, 0x1
    slt $v0, $t1, $t0
    bne $v0, $zero, .L801B1520
     sw $t1, 0x18($sp)
.L801B1904:
    sw $s2, 0xC($s1)
    lw $v0, 0x28($sp)
    lw $ra, 0x64($sp)
    lw $fp, 0x60($sp)
    lw $s7, 0x5C($sp)
    lw $s6, 0x58($sp)
    lw $s5, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_hades 801B1940 DrawHadesRing
# WHAT IT DOES: Draws a ring.
# HOW: The mesh has shaded quads only, so the three empty lists before them are skipped. The stack is in the fast RAM
#      while they are drawn.
# Entry: the working memory with model, order table, shift, packet pointer and the two colours; how far the first colour goes to
#        the second. Exit: the place behind the last packet.
.section .text.DrawHadesRing, "ax", @progbits
.globl DrawHadesRing
DrawHadesRing:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    addu $a3, $a1, $zero
    sw $ra, 0x14($sp)
    lw $a1, 0x0($s0)
    lui $v1, 0xFFFF
    lw $a2, 0x0($a1)
    addiu $a1, $a1, 0x4
    addu $a2, $a1, $a2
    lw $v0, 0x0($a2)
    lui $t1, 0x1F80
    ori $t1, $t1, 0x3FC
    and $v0, $v0, $v1
    sw $v0, 0x10($s0)
    addu $t0, $t1, $zero
    sw $sp, 0x0($t0)
    addiu $t0, $t0, -0x4
    addu $sp, $t0, $zero
    jal DrawHadesRingQuads
     addiu $a2, $a2, 0xC
    addiu $sp, $sp, 0x4
    lw $sp, 0x0($sp)
    lw $v0, 0xC($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
