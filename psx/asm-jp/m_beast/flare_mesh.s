# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_beast 801B0078 DrawBeastFlareFaces
# WHAT IT DOES: Draws the textured triangles of a ball, half clear.
# HOW: Faces that look away or lie too far out are left out. The colour is the same for the whole ball and is still worked out again for each face.
# Entry: the working memory with the packet pointer, the colours and the texture page, the points, the list of faces. Exit: the end of the list; the
#        packet pointer in the working memory moves on.
.section .text.DrawBeastFlareFaces, "ax", @progbits
.globl DrawBeastFlareFaces
DrawBeastFlareFaces:
    addiu $sp, $sp, -0x50
    sw $s0, 0x28($sp)
    addu $s0, $a0, $zero
    sw $s7, 0x44($sp)
    addu $s7, $a1, $zero
    sw $s5, 0x3C($sp)
    addiu $s5, $a2, 0x4
    sw $s4, 0x38($sp)
    addu $s4, $zero, $zero
    ori $v1, $zero, 0xE
    sw $ra, 0x4C($sp)
    sw $fp, 0x48($sp)
    sw $s6, 0x40($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    lw $s2, 0xC($s0)
    lw $v0, 0x8($s0)
    lhu $a3, 0x0($a2)
    subu $v1, $v1, $v0
    sw $a3, 0x10($sp)
    beq $a3, $zero, .L801B035C
     sw $v1, 0x18($sp)
    addiu $fp, $s0, 0xD4
    lui $s6, 0xFF
    ori $s6, $s6, 0xFFFF
    addiu $s3, $a2, 0x12
    addiu $s1, $s2, 0x7
.L801B00E8:
    lhu $v0, 0x0($s5)
    nop
    addu $v0, $s7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x67($s0)
    swr $v1, 0x64($s0)
    swl $a0, 0x6B($s0)
    swr $a0, 0x68($s0)
    lhu $v0, -0xC($s3)
    nop
    addu $v0, $s7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x6F($s0)
    swr $v1, 0x6C($s0)
    swl $a0, 0x73($s0)
    swr $a0, 0x70($s0)
    lhu $v0, -0xA($s3)
    nop
    addu $v0, $s7, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x77($s0)
    swr $v1, 0x74($s0)
    swl $a0, 0x7B($s0)
    swr $a0, 0x78($s0)
    addiu $a0, $s0, 0x64
    addiu $v1, $s0, 0x6C
    addiu $v0, $s0, 0x74
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x0($v1)
    lwc2 $3, 0x4($v1)
    lwc2 $4, 0x0($v0)
    lwc2 $5, 0x4($v0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    ori $v0, $zero, 0x7
    sb $v0, -0x4($s1)
    lhu $v0, -0x2($s3)
    lw $v1, 0x10($s0)
    nop
    or $v0, $v0, $v1
    sw $v0, 0xD($s1)
    lw $v0, -0x6($s3)
    nop
    sw $v0, 0x5($s1)
    addiu $v0, $s0, 0x20
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($v0)
    lw $v0, 0x20($s0)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B0340
     nop
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    lhu $v0, 0x0($s3)
    nop
    sh $v0, 0x15($s1)
    addiu $v0, $s0, 0x14
    swc2 $24, 0x0($v0)
    lw $v0, 0x14($s0)
    nop
    blez $v0, .L801B0340
     addiu $a0, $s2, 0x8
    addiu $v1, $s2, 0x10
    addiu $v0, $s2, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addiu $v0, $s0, 0x1C
    swc2 $7, 0x0($v0)
    lbu $a0, 0xE0($s0)
    lbu $a1, 0xE1($s0)
    lbu $a2, 0xE2($s0)
    jal SetFarColor
     nop
    addiu $v0, $s0, 0xDC
    lwc2 $6, 0x0($v0)
    lw $a3, 0xCC($s0)
    nop
    mtc2 $a3, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    swc2 $22, 0x0($fp)
    lw $v0, 0xD0($s0)
    nop
    beq $v0, $zero, .L801B02C0
     addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lwc2 $6, 0x0($fp)
    lw $a3, 0xD0($s0)
    nop
    mtc2 $a3, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $s2, 0x4
    swc2 $22, 0x0($v0)
    j .L801B02D0
     ori $v0, $zero, 0x26
.L801B02C0:
    lw $v0, 0xD4($s0)
    nop
    sw $v0, -0x3($s1)
    ori $v0, $zero, 0x26
.L801B02D0:
    sb $v0, 0x0($s1)
    addiu $s1, $s1, 0x20
    and $a0, $s2, $s6
    lw $v0, 0x1C($s0)
    lw $a3, 0x18($sp)
    lw $v1, 0x4($s0)
    srav $v0, $v0, $a3
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lui $a3, 0xFF00
    lw $v1, 0x0($s2)
    lw $v0, 0x0($v0)
    and $v1, $v1, $a3
    and $v0, $v0, $s6
    or $v1, $v1, $v0
    sw $v1, 0x0($s2)
    addiu $s2, $s2, 0x20
    lw $v1, 0x1C($s0)
    lw $a3, 0x18($sp)
    lw $v0, 0x4($s0)
    srav $v1, $v1, $a3
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    lui $a3, 0xFF00
    and $v0, $v0, $a3
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
.L801B0340:
    addiu $s4, $s4, 0x1
    addiu $s3, $s3, 0x10
    lw $a3, 0x10($sp)
    nop
    slt $v0, $s4, $a3
    bne $v0, $zero, .L801B00E8
     addiu $s5, $s5, 0x10
.L801B035C:
    sw $s2, 0xC($s0)
    addu $v0, $s5, $zero
    lw $ra, 0x4C($sp)
    lw $fp, 0x48($sp)
    lw $s7, 0x44($sp)
    lw $s6, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_beast 801B0398 DrawBeastFlareModel
# WHAT IT DOES: Draws a ball.
# HOW: The stack is in the fast RAM while its faces are drawn.
# Entry: the working memory with model, order table, shift, packet pointer and colours. Exit: the place behind the last packet.
.section .text.DrawBeastFlareModel, "ax", @progbits
.globl DrawBeastFlareModel
DrawBeastFlareModel:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lw $a1, 0x0($s0)
    lui $v1, 0xFFFF
    lw $a2, 0x0($a1)
    addiu $a1, $a1, 0x4
    addu $a2, $a1, $a2
    lw $v0, 0x0($a2)
    lui $a3, 0x1F80
    ori $a3, $a3, 0x3FC
    and $v0, $v0, $v1
    sw $v0, 0x10($s0)
    addu $t0, $a3, $zero
    sw $sp, 0x0($t0)
    addiu $t0, $t0, -0x4
    addu $sp, $t0, $zero
    jal DrawBeastFlareFaces
     nop
    addiu $sp, $sp, 0x4
    lw $sp, 0x0($sp)
    lw $v0, 0xC($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
