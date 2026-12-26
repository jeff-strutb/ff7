# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @behaves battle 800D29D4 DrawEffectModel
# WHAT IT DOES: Draws a model: its textured triangles and quads, then its shaded ones.
# HOW: The caller has set the camera. The faces that look away, that lie outside the picture or that a corner makes
#      impossible are left out; a mirrored model turns the test for looking away round. With a fade, colours go to
#      the far colour. Each face goes into the drawing list by its depth. Two counters keep how many faces were read
#      and drawn, a quad for two. A quad whose own light fades takes its upper colour bits from the wrong value,
#      which is always 0. The original is written in assembly.
# Entry: the request, the drawing list, how fine its depths are, the free memory for packets.
# Exit: the memory behind the packets it made.
.section .text.DrawEffectModel, "ax", @progbits
.globl DrawEffectModel
DrawEffectModel:
    sw $s0, -0x4($sp)
    sw $s1, -0x8($sp)
    sw $s2, -0xC($sp)
    sw $s3, -0x10($sp)
    sw $s4, -0x14($sp)
    sw $s5, -0x18($sp)
    sw $s6, -0x1C($sp)
    sw $ra, -0x20($sp)
    sw $s7, -0x24($sp)
    sw $fp, -0x28($sp)
    lui $v0, 0x800D
    ori $v0, $v0, 0x3544
    lhu $s7, 0x0($v0)
    lhu $fp, 0x2($v0)
    lw $s0, 0x4($a0)
    lhu $s1, 0x8($a0)
    lhu $s2, 0xA($a0)
    lhu $s3, 0xC($a0)
    lhu $s4, 0xE($a0)
    lw $a0, 0x0($a0)
    andi $v0, $s0, 0x80
    bne $v0, $zero, .L800D2A44
     nop
    addu $v0, $s2, $zero
    sll $v0, $v0, 8
    or $s2, $s2, $v0
    sll $v0, $v0, 8
    or $s2, $s2, $v0
.L800D2A44:
    sll $s4, $s4, 16
    addiu $v0, $zero, 0xE
    sub $a2, $v0, $a2
    lw $v0, 0x0($a0)
    addiu $s5, $a0, 0x4
    addu $a0, $s5, $v0
    andi $v0, $s0, 0x8
    sll $v0, $v0, 22
    or $s2, $s2, $v0
    addu $s6, $zero, $zero
    addiu $t0, $zero, -0x1
    andi $v0, $s0, 0x1
    beq $v0, $zero, .L800D2A84
     nop
    jal MirrorModelX
     xor $s6, $s6, $t0
.L800D2A84:
    andi $v0, $s0, 0x2
    beq $v0, $zero, .L800D2A98
     nop
    jal MirrorModelY
     xor $s6, $s6, $t0
.L800D2A98:
    andi $v0, $s0, 0x4
    beq $v0, $zero, .L800D2AAC
     nop
    jal MirrorModelZ
     xor $s6, $s6, $t0
.L800D2AAC:
    lui $at, 0x800D
    ori $at, $at, 0x2CD0
    andi $v0, $s0, 0x40
    bne $v0, $zero, .L800D2AD0
     nop
    lh $v0, 0x2($a0)
    nop
    andi $v0, $v0, 0x19F
    add $s3, $v0, $s3
.L800D2AD0:
    lh $t8, 0x0($a0)
    addiu $a0, $a0, 0x4
    beq $t8, $zero, .L800D2CD8
     addu $s7, $s7, $t8
    addiu $t8, $t8, -0x1
    lh $t4, 0x0($a0)
    lh $t5, 0x2($a0)
    lh $t6, 0x4($a0)
    addu $t4, $s5, $t4
    addu $t5, $s5, $t5
    addu $t6, $s5, $t6
.L800D2AFC:
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    addiu $a0, $a0, 0x10
    .word 0x4A280030         # cop2 0x0280030
    lh $t4, 0x0($a0)
    lh $t5, 0x2($a0)
    lh $t6, 0x4($a0)
    addu $t4, $s5, $t4
    addu $t5, $s5, $t5
    addu $t6, $s5, $t6
    .word 0x4842F800         # cfc2 $v0, $31
    .word 0x4B400006         # cop2 0x1400006
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L800D2CD0
     nop
    andi $v0, $s0, 0x20
    bne $v0, $zero, .L800D2B70
     nop
    mfc2 $v0, $24
    nop
    beq $v0, $zero, .L800D2CD0
     xor $v0, $v0, $s6
    bltz $v0, .L800D2CD0
     nop
.L800D2B70:
    mfc2 $t0, $12
    mfc2 $t1, $13
    mfc2 $t2, $14
    jal TriangleIsOffScreen
     nop
    sw $t0, 0x8($a3)
    sw $t1, 0x10($a3)
    sw $t2, 0x18($a3)
    .word 0x4B58002D         # cop2 0x158002D
    mfc2 $t0, $7
    nop
    srav $t0, $t0, $a2
    sll $t0, $t0, 2
    addu $t0, $t0, $a1
    lw $t1, 0x0($t0)
    lui $v0, 0xFF
    ori $v0, $v0, 0xFFFF
    lui $v1, 0x700
    and $t1, $t1, $v0
    or $t1, $t1, $v1
    sw $t1, 0x0($a3)
    and $v0, $a3, $v0
    sw $v0, 0x0($t0)
    lw $t0, -0x8($a0)
    lh $t1, -0x4($a0)
    lh $t2, -0x2($a0)
    add $t0, $t0, $s4
    add $t0, $t0, $s1
    add $t1, $t1, $s1
    add $t2, $t2, $s1
    sw $t0, 0xC($a3)
    sh $t1, 0x14($a3)
    sh $t2, 0x1C($a3)
    lh $t0, -0xA($a0)
    andi $v0, $s0, 0x40
    beq $v0, $zero, .L800D2C1C
     nop
    srl $v0, $t0, 8
    andi $v0, $v0, 0x19F
    add $v0, $v0, $s3
    sh $v0, 0x16($a3)
    j .L800D2C34
     addu $t1, $zero, $zero
.L800D2C1C:
    sh $s3, 0x16($a3)
    andi $v0, $s0, 0x100
    beq $v0, $zero, .L800D2C34
     addu $t1, $zero, $zero
    andi $t1, $t0, 0xFF00
    sll $t1, $t1, 16
.L800D2C34:
    andi $v0, $s0, 0x80
    beq $v0, $zero, .L800D2CB8
     nop
    lui $v0, 0xFF00
    and $v0, $s2, $v0
    lui $v1, 0x2400
    or $v0, $v0, $v1
    andi $v1, $t0, 0xFF
    or $v0, $v0, $v1
    sll $v1, $v1, 8
    or $v0, $v0, $v1
    sll $v1, $v1, 8
    or $v0, $v0, $v1
    andi $v1, $s0, 0x10
    bne $v1, $zero, .L800D2CC0
     andi $v1, $s2, 0xFFFF
    beq $v1, $zero, .L800D2CC0
     nop
    mtc2 $v1, $8
    mtc2 $v0, $6
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    nop
    nop
    mfc2 $v0, $22
    srl $v1, $s2, 16
    sll $v1, $v1, 16
    or $v0, $v0, $v1
    or $v0, $v0, $t1
    sw $v0, 0x4($a3)
    j .L800D2CC8
     nop
.L800D2CB8:
    lui $v0, 0x2400
    or $v0, $v0, $s2
.L800D2CC0:
    or $v0, $v0, $t1
    sw $v0, 0x4($a3)
.L800D2CC8:
    addiu $a3, $a3, 0x20
    addiu $fp, $fp, 0x1
.L800D2CD0:
    bne $t8, $zero, .L800D2AFC
     addi $t8, $t8, -0x1
.L800D2CD8:
    lui $at, 0x800D
    ori $at, $at, 0x2F0C
    lw $t8, 0x0($a0)
    addiu $a0, $a0, 0x4
    beq $t8, $zero, .L800D2F14
     addu $s7, $s7, $t8
    addu $s7, $s7, $t8
    addiu $t8, $t8, -0x1
    lh $t4, 0x0($a0)
    lh $t5, 0x2($a0)
    lh $t6, 0x4($a0)
    addu $t4, $s5, $t4
    addu $t5, $s5, $t5
    addu $t6, $s5, $t6
.L800D2D10:
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    addiu $a0, $a0, 0x14
    .word 0x4A280030         # cop2 0x0280030
    lh $t4, 0x0($a0)
    lh $t5, 0x2($a0)
    lh $t6, 0x4($a0)
    addu $t4, $s5, $t4
    addu $t5, $s5, $t5
    addu $t6, $s5, $t6
    .word 0x4842F800         # cfc2 $v0, $31
    .word 0x4B400006         # cop2 0x1400006
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L800D2F0C
     nop
    andi $v0, $s0, 0x20
    bne $v0, $zero, .L800D2D84
     nop
    mfc2 $v0, $24
    nop
    beq $v0, $zero, .L800D2D84
     xor $v0, $v0, $s6
    bltz $v0, .L800D2F0C
     nop
.L800D2D84:
    lh $t7, -0xE($a0)
    mfc2 $t0, $12
    addu $t7, $s5, $t7
    mfc2 $t1, $13
    lwc2 $0, 0x0($t7)
    lwc2 $1, 0x4($t7)
    mfc2 $t2, $14
    .word 0x4A180001         # cop2 0x0180001
    mfc2 $t3, $14
    jal QuadIsOffScreen
     nop
    sw $t0, 0x8($a3)
    sw $t1, 0x10($a3)
    sw $t2, 0x18($a3)
    sw $t3, 0x20($a3)
    .word 0x4B68002E         # cop2 0x168002E
    mfc2 $t0, $7
    nop
    srav $t0, $t0, $a2
    sll $t0, $t0, 2
    addu $t0, $t0, $a1
    lw $t1, 0x0($t0)
    lui $v0, 0xFF
    ori $v0, $v0, 0xFFFF
    lui $v1, 0x900
    and $t1, $t1, $v0
    or $t1, $t1, $v1
    sw $t1, 0x0($a3)
    and $v0, $a3, $v0
    sw $v0, 0x0($t0)
    lw $t0, -0xC($a0)
    lh $t1, -0x8($a0)
    lh $t2, -0x6($a0)
    lh $t3, -0x4($a0)
    add $t0, $t0, $s4
    add $t0, $t0, $s1
    add $t1, $t1, $s1
    add $t2, $t2, $s1
    add $t3, $t3, $s1
    sw $t0, 0xC($a3)
    sh $t1, 0x14($a3)
    sh $t2, 0x1C($a3)
    sh $t3, 0x24($a3)
    lh $t0, -0x2($a0)
    andi $v0, $s0, 0x40
    beq $v0, $zero, .L800D2E58
     nop
    srl $v0, $t0, 8
    andi $v0, $v0, 0x19F
    add $v0, $v0, $s3
    sh $v0, 0x16($a3)
    j .L800D2E70
     addu $t1, $zero, $zero
.L800D2E58:
    sh $s3, 0x16($a3)
    andi $v0, $s0, 0x100
    beq $v0, $zero, .L800D2E70
     addu $t1, $zero, $zero
    andi $t1, $t0, 0xFF00
    sll $t1, $t1, 16
.L800D2E70:
    andi $v0, $s0, 0x80
    beq $v0, $zero, .L800D2EF4
     nop
    lui $v0, 0xFF00
    and $v0, $s2, $v0
    lui $v1, 0x2C00
    or $v0, $v0, $v1
    andi $v1, $t0, 0xFF
    or $v0, $v0, $v1
    sll $v1, $v1, 8
    or $v0, $v0, $v1
    sll $v1, $v1, 8
    or $v0, $v0, $v1
    andi $v1, $s0, 0x10
    bne $v1, $zero, .L800D2EFC
     andi $v1, $s2, 0xFFFF
    beq $v1, $zero, .L800D2EFC
     nop
    mtc2 $v1, $8
    mtc2 $v0, $6
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    nop
    nop
    mfc2 $v0, $22
    srl $v1, $s1, 16
    sll $v1, $v1, 16
    or $v0, $v0, $v1
    or $v0, $v0, $t1
    sw $v0, 0x4($a3)
    j .L800D2F04
     nop
.L800D2EF4:
    lui $v0, 0x2C00
    or $v0, $v0, $s2
.L800D2EFC:
    or $v0, $v0, $t1
    sw $v0, 0x4($a3)
.L800D2F04:
    addiu $a3, $a3, 0x28
    addiu $fp, $fp, 0x2
.L800D2F0C:
    bne $t8, $zero, .L800D2D10
     addi $t8, $t8, -0x1
.L800D2F14:
    lui $at, 0x800D
    ori $at, $at, 0x3098
    lh $t8, 0x0($a0)
    addiu $a0, $a0, 0x4
    beq $t8, $zero, .L800D30A0
     addu $s7, $s7, $t8
    addiu $t8, $t8, -0x1
    lh $t4, 0x0($a0)
    lh $t5, 0x2($a0)
    lh $t6, 0x4($a0)
    addu $t4, $s5, $t4
    addu $t5, $s5, $t5
    addu $t6, $s5, $t6
.L800D2F48:
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    addiu $a0, $a0, 0x14
    .word 0x4A280030         # cop2 0x0280030
    lh $t4, 0x0($a0)
    lh $t5, 0x2($a0)
    lh $t6, 0x4($a0)
    addu $t4, $s5, $t4
    addu $t5, $s5, $t5
    addu $t6, $s5, $t6
    .word 0x4842F800         # cfc2 $v0, $31
    .word 0x4B400006         # cop2 0x1400006
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L800D3098
     nop
    andi $v0, $s0, 0x20
    bne $v0, $zero, .L800D2FBC
     nop
    mfc2 $v0, $24
    nop
    beq $v0, $zero, .L800D3098
     xor $v0, $v0, $s6
    bltz $v0, .L800D3098
     nop
.L800D2FBC:
    mfc2 $t0, $12
    mfc2 $t1, $13
    mfc2 $t2, $14
    jal TriangleIsOffScreen
     nop
    sw $t0, 0x8($a3)
    sw $t1, 0x10($a3)
    sw $t2, 0x18($a3)
    .word 0x4B58002D         # cop2 0x158002D
    mfc2 $t0, $7
    nop
    srav $t0, $t0, $a2
    sll $t0, $t0, 2
    addu $t0, $t0, $a1
    lw $t1, 0x0($t0)
    lui $v0, 0xFF
    ori $v0, $v0, 0xFFFF
    lui $v1, 0x600
    and $t1, $t1, $v0
    or $t1, $t1, $v1
    sw $t1, 0x0($a3)
    and $v0, $a3, $v0
    sw $v0, 0x0($t0)
    andi $v1, $s2, 0xFFFF
    beq $v1, $zero, .L800D3074
     nop
    lw $v0, -0xC($a0)
    lwc2 $21, -0x8($a0)
    lwc2 $20, -0x4($a0)
    mtc2 $v0, $22
    mtc2 $v0, $6
    mtc2 $v1, $8
    nop
    nop
    .word 0x4AF8002A         # cop2 0x0F8002A
    nop
    nop
    mfc2 $v0, $22
    swc2 $20, 0x14($a3)
    swc2 $21, 0xC($a3)
    srl $v1, $s2, 16
    sll $v1, $v1, 16
    or $v0, $v0, $v1
    sw $v0, 0x4($a3)
    j .L800D3090
     nop
.L800D3074:
    lw $t0, -0xC($a0)
    lw $t1, -0x8($a0)
    lw $t2, -0x4($a0)
    or $t0, $t0, $s2
    sw $t0, 0x4($a3)
    sw $t1, 0xC($a3)
    sw $t2, 0x14($a3)
.L800D3090:
    addiu $a3, $a3, 0x1C
    addiu $fp, $fp, 0x1
.L800D3098:
    bne $t8, $zero, .L800D2F48
     addi $t8, $t8, -0x1
.L800D30A0:
    lui $at, 0x800D
    ori $at, $at, 0x326C
    lw $t8, 0x0($a0)
    addiu $a0, $a0, 0x4
    beq $t8, $zero, .L800D3274
     addu $s7, $s7, $t8
    addu $s7, $s7, $t8
    addiu $t8, $t8, -0x1
    lh $t4, 0x0($a0)
    lh $t5, 0x2($a0)
    lh $t6, 0x4($a0)
    addu $t4, $s5, $t4
    addu $t5, $s5, $t5
    addu $t6, $s5, $t6
.L800D30D8:
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    addiu $a0, $a0, 0x18
    .word 0x4A280030         # cop2 0x0280030
    lh $t4, 0x0($a0)
    lh $t5, 0x2($a0)
    lh $t6, 0x4($a0)
    addu $t4, $s5, $t4
    addu $t5, $s5, $t5
    addu $t6, $s5, $t6
    .word 0x4842F800         # cfc2 $v0, $31
    .word 0x4B400006         # cop2 0x1400006
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L800D326C
     nop
    andi $v0, $s0, 0x20
    bne $v0, $zero, .L800D314C
     nop
    mfc2 $v0, $24
    nop
    beq $v0, $zero, .L800D314C
     xor $v0, $v0, $s6
    bltz $v0, .L800D326C
     nop
.L800D314C:
    lh $t7, -0x12($a0)
    mfc2 $t0, $12
    addu $t7, $s5, $t7
    mfc2 $t1, $13
    lwc2 $0, 0x0($t7)
    lwc2 $1, 0x4($t7)
    mfc2 $t2, $14
    .word 0x4A180001         # cop2 0x0180001
    mfc2 $t3, $14
    jal QuadIsOffScreen
     nop
    sw $t0, 0x8($a3)
    sw $t1, 0x10($a3)
    sw $t2, 0x18($a3)
    sw $t3, 0x20($a3)
    .word 0x4B68002E         # cop2 0x168002E
    mfc2 $t0, $7
    nop
    srav $t0, $t0, $a2
    sll $t0, $t0, 2
    addu $t0, $t0, $a1
    lw $t1, 0x0($t0)
    lui $v0, 0xFF
    ori $v0, $v0, 0xFFFF
    lui $v1, 0x800
    and $t1, $t1, $v0
    or $t1, $t1, $v1
    sw $t1, 0x0($a3)
    and $v0, $a3, $v0
    sw $v0, 0x0($t0)
    andi $v1, $s2, 0xFFFF
    beq $v1, $zero, .L800D3240
     nop
    lw $v0, -0x10($a0)
    lwc2 $21, -0xC($a0)
    lwc2 $20, -0x8($a0)
    mtc2 $v0, $22
    mtc2 $v0, $6
    mtc2 $v1, $8
    nop
    nop
    .word 0x4AF8002A         # cop2 0x0F8002A
    nop
    nop
    mfc2 $v0, $22
    swc2 $20, 0x14($a3)
    swc2 $21, 0xC($a3)
    srl $t0, $s2, 16
    sll $t0, $t0, 16
    or $v0, $v0, $t0
    sw $v0, 0x4($a3)
    lwc2 $6, -0x4($a0)
    mtc2 $v1, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    nop
    nop
    swc2 $22, 0x1C($a3)
    j .L800D3264
     nop
.L800D3240:
    lw $v0, -0x10($a0)
    lw $v1, -0xC($a0)
    lw $t0, -0x8($a0)
    lw $t1, -0x4($a0)
    or $v0, $v0, $s2
    sw $v0, 0x4($a3)
    sw $v1, 0xC($a3)
    sw $t0, 0x14($a3)
    sw $t1, 0x1C($a3)
.L800D3264:
    addiu $a3, $a3, 0x24
    addiu $fp, $fp, 0x2
.L800D326C:
    bne $t8, $zero, .L800D30D8
     addi $t8, $t8, -0x1
.L800D3274:
    lui $v0, 0x800D
    ori $v0, $v0, 0x3544
    sh $s7, 0x0($v0)
    sh $fp, 0x2($v0)
    lw $fp, -0x28($sp)
    lw $s7, -0x24($sp)
    lw $ra, -0x20($sp)
    lw $s6, -0x1C($sp)
    lw $s5, -0x18($sp)
    lw $s4, -0x14($sp)
    lw $s3, -0x10($sp)
    lw $s2, -0xC($sp)
    lw $s1, -0x8($sp)
    lw $s0, -0x4($sp)
    jr $ra
     addu $v0, $a3, $zero

# @behaves battle 800D32B4 TriangleIsOffScreen
# WHAT IT DOES: Tells whether a triangle lies outside the battle's picture.
# HOW: It does when all corners are past the same edge. A corner has x in its lower half and y in the upper one. The
#      original is written in assembly: it goes back to its caller, or straight on to the next face.
# Entry: the corners on the screen. Exit: 1 when nothing of it can be seen.
.section .text.TriangleIsOffScreen, "ax", @progbits
.globl TriangleIsOffScreen
TriangleIsOffScreen:
    sll $v0, $t0, 16
    bltz $v0, .L800D32EC
     lui $v1, 0x140
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800D3308
     sll $v0, $t1, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800D3308
     sll $v0, $t2, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800D3308
     nop
    jr $at
     nop
.L800D32EC:
    sll $v0, $t1, 16
    bgez $v0, .L800D3308
     sll $v0, $t2, 16
    bgez $v0, .L800D3308
     nop
    jr $at
     nop
.L800D3308:
    bltz $t0, .L800D3334
     lui $v1, 0xA6
    slt $v0, $t0, $v1
    bne $v0, $zero, .L800D334C
     slt $v0, $t1, $v1
    bne $v0, $zero, .L800D334C
     slt $v0, $t2, $v1
    bne $v0, $zero, .L800D334C
     nop
    jr $at
     nop
.L800D3334:
    bgez $t1, .L800D334C
     nop
    bgez $t2, .L800D334C
     nop
    jr $at
     nop
.L800D334C:
    jr $ra
     nop

# @behaves battle 800D3354 QuadIsOffScreen
# WHAT IT DOES: Tells whether a quad lies outside the battle's picture.
# HOW: As TriangleIsOffScreen, with a fourth corner. The original is written in assembly.
# Entry: the corners on the screen. Exit: 1 when nothing of it can be seen.
.section .text.QuadIsOffScreen, "ax", @progbits
.globl QuadIsOffScreen
QuadIsOffScreen:
    sll $v0, $t0, 16
    bltz $v0, .L800D3398
     lui $v1, 0x140
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800D33BC
     sll $v0, $t1, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800D33BC
     sll $v0, $t2, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800D33BC
     sll $v0, $t3, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800D33BC
     nop
    jr $at
     nop
.L800D3398:
    sll $v0, $t1, 16
    bgez $v0, .L800D33BC
     sll $v0, $t2, 16
    bgez $v0, .L800D33BC
     sll $v0, $t3, 16
    bgez $v0, .L800D33BC
     nop
    jr $at
     nop
.L800D33BC:
    bltz $t0, .L800D33F0
     lui $v1, 0xA6
    slt $v0, $t0, $v1
    bne $v0, $zero, .L800D3410
     slt $v0, $t1, $v1
    bne $v0, $zero, .L800D3410
     slt $v0, $t2, $v1
    bne $v0, $zero, .L800D3410
     slt $v0, $t3, $v1
    bne $v0, $zero, .L800D3410
     nop
    jr $at
     nop
.L800D33F0:
    bgez $t1, .L800D3410
     nop
    bgez $t2, .L800D3410
     nop
    bgez $t3, .L800D3410
     nop
    jr $at
     nop
.L800D3410:
    jr $ra
     nop

# @behaves battle 800D3418 MirrorModelX
# WHAT IT DOES: Mirrors the model that is drawn from left to right.
# HOW: Changes the sign of the first column of the turn that the geometry processor holds. Two values share a
#      register, so a lower half that is 0 is left alone, or it would spill into the upper one. The original is
#      written in assembly.
# Entry: nothing. Exit: nothing.
.section .text.MirrorModelX, "ax", @progbits
.globl MirrorModelX
MirrorModelX:
    .word 0x48420000         # cfc2 $v0, $0
    nop
    andi $v1, $v0, 0xFFFF
    beq $v1, $zero, .L800D3434
     xori $v0, $v0, 0xFFFF
    addiu $v0, $v0, 0x1
    .word 0x48C20000         # ctc2 $v0, $0
.L800D3434:
    .word 0x48420800         # cfc2 $v0, $1
    nop
    lui $v1, 0xFFFF
    xor $v0, $v0, $v1
    lui $v1, 0x1
    addu $v0, $v0, $v1
    .word 0x48C20800         # ctc2 $v0, $1
    .word 0x48421800         # cfc2 $v0, $3
    nop
    andi $v1, $v0, 0xFFFF
    beq $v1, $zero, .L800D346C
     xori $v0, $v0, 0xFFFF
    addiu $v0, $v0, 0x1
    .word 0x48C21800         # ctc2 $v0, $3
.L800D346C:
    jr $ra
     nop

# @behaves battle 800D3474 MirrorModelY
# WHAT IT DOES: Mirrors the model that is drawn upside down.
# HOW: As MirrorModelX, for the second column. The original is written in assembly.
# Entry: nothing. Exit: nothing.
.section .text.MirrorModelY, "ax", @progbits
.globl MirrorModelY
MirrorModelY:
    .word 0x48420000         # cfc2 $v0, $0
    lui $v1, 0xFFFF
    xor $v0, $v0, $v1
    lui $v1, 0x1
    add $v0, $v0, $v1
    .word 0x48C20000         # ctc2 $v0, $0
    .word 0x48421000         # cfc2 $v0, $2
    nop
    andi $v1, $v0, 0xFFFF
    beq $v1, $zero, .L800D34A8
     xori $v0, $v0, 0xFFFF
    addi $v0, $v0, 0x1
    .word 0x48C21000         # ctc2 $v0, $2
.L800D34A8:
    .word 0x48421800         # cfc2 $v0, $3
    lui $v1, 0xFFFF
    xor $v0, $v0, $v1
    lui $v1, 0x1
    add $v0, $v0, $v1
    .word 0x48C21800         # ctc2 $v0, $3
    jr $ra
     nop

# @behaves battle 800D34C8 MirrorModelZ
# WHAT IT DOES: Mirrors the model that is drawn from front to back.
# HOW: As MirrorModelX, for the third column. The original is written in assembly.
# Entry: nothing. Exit: nothing.
.section .text.MirrorModelZ, "ax", @progbits
.globl MirrorModelZ
MirrorModelZ:
    .word 0x48420800         # cfc2 $v0, $1
    nop
    andi $v1, $v0, 0xFFFF
    beq $v1, $zero, .L800D34E4
     xori $v0, $v0, 0xFFFF
    addi $v0, $v0, 0x1
    .word 0x48C20800         # ctc2 $v0, $1
.L800D34E4:
    .word 0x48421000         # cfc2 $v0, $2
    lui $v1, 0xFFFF
    xor $v0, $v0, $v1
    lui $v1, 0x1
    add $v0, $v0, $v1
    .word 0x48C21000         # ctc2 $v0, $2
    .word 0x48422000         # cfc2 $v0, $4
    nop
    andi $v1, $v0, 0xFFFF
    beq $v1, $zero, .L800D3518
     xori $v0, $v0, 0xFFFF
    addi $v0, $v0, 0x1
    .word 0x48C22000         # ctc2 $v0, $4
.L800D3518:
    jr $ra
     nop

# @behaves battle 800D3520 ModelMovePage
# WHAT IT DOES: Gives a model another texture page.
# HOW: Adds to the page that stands at the head of the model's first list of faces. The original is written in
#      assembly.
# Entry: the model, how much to add. Exit: nothing.
.section .text.ModelMovePage, "ax", @progbits
.globl ModelMovePage
ModelMovePage:
    lw $v0, 0x0($a0)
    addiu $a0, $a0, 0x4
    addu $a0, $a0, $v0
    lh $v0, 0x2($a0)
    nop
    addu $v0, $a1, $v0
    sh $v0, 0x2($a0)
    jr $ra
     nop
