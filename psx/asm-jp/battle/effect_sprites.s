# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @behaves battle 800D4D90 DrawEffectSpriteFrame
# WHAT IT DOES: Draws one frame of an animated picture.
# HOW: Walks over the frames before it. Each piece becomes a textured quad; all lie at one depth, that of the matrix
#      the caller has set, and nothing is drawn when it is behind the camera. The original is written in assembly.
# Entry: the request, the drawing list, how fine its depths are, the free memory for packets.
# Exit: the memory behind the packets it made.
.section .text.DrawEffectSpriteFrame, "ax", @progbits
.globl DrawEffectSpriteFrame
DrawEffectSpriteFrame:
    lhu $t8, 0x8($a0)
    lw $t9, 0x4($a0)
    andi $v0, $t8, 0x8000
    beq $v0, $zero, .L800D4DAC
     addu $t7, $zero, $zero
    andi $t8, $t8, 0x7FFF
    lhu $t7, 0xA($a0)
.L800D4DAC:
    lw $a0, 0x0($a0)
    nop
    addiu $a0, $a0, 0x8
.L800D4DB8:
    addiu $t8, $t8, -0x1
    bltz $t8, .L800D4DE0
     nop
    lh $v0, 0x2($a0)
    addiu $a0, $a0, 0x4
    sll $v1, $v0, 2
    sll $v0, $v0, 4
    add $a0, $a0, $v1
    bgez $zero, .L800D4DB8
     add $a0, $a0, $v0
.L800D4DE0:
    lh $t8, 0x2($a0)
    addiu $a0, $a0, 0x4
    addiu $t8, $t8, -0x1
    bltz $t8, .L800D4FA0
     nop
    .word 0x48423800         # cfc2 $v0, $7
    addiu $v1, $zero, 0x10
    sub $v1, $v1, $a2
    blez $v0, .L800D4FA0
     srav $v0, $v0, $v1
    sll $v0, $v0, 2
    add $a2, $a1, $v0
.L800D4E10:
    lw $t0, 0x4($a0)
    lw $t1, 0x10($a0)
    lui $v0, 0xFF
    and $t2, $t1, $v0
    andi $t1, $t1, 0xFF
    lui $v0, 0x1FFF
    ori $v0, $v0, 0x1FFF
    and $t0, $t0, $v0
    sll $t0, $t0, 3
    sll $t1, $t1, 3
    sll $t2, $t2, 3
    add $t1, $t1, $t0
    add $t3, $t1, $t2
    add $t2, $t2, $t0
    lui $v0, 0xFFF8
    ori $v0, $v0, 0xFFF8
    and $t1, $t1, $v0
    and $t2, $t2, $v0
    and $t3, $t3, $v0
    mtc2 $t0, $0
    mtc2 $zero, $1
    mtc2 $t1, $2
    mtc2 $zero, $3
    mtc2 $t2, $4
    mtc2 $zero, $5
    .word 0x4A280030         # cop2 0x0280030
    lw $t0, 0x0($a2)
    lui $v0, 0xFF
    ori $v0, $v0, 0xFFFF
    lui $v1, 0x900
    and $t0, $t0, $v0
    or $t0, $t0, $v1
    sw $t0, 0x0($a3)
    and $v0, $a3, $v0
    sw $v0, 0x0($a2)
    mfc2 $t0, $12
    mfc2 $t1, $13
    mfc2 $t2, $14
    sw $t0, 0x8($a3)
    sw $t1, 0x10($a3)
    sw $t2, 0x18($a3)
    mtc2 $t3, $0
    mtc2 $zero, $1
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    nop
    nop
    swc2 $14, 0x20($a3)
    lw $t6, 0x0($a0)
    lw $t0, 0x8($a0)
    lw $t2, 0x10($a0)
    andi $v0, $t6, 0x200
    beq $v0, $zero, .L800D4EF0
     nop
    srl $t2, $t2, 8
.L800D4EF0:
    lui $v0, 0xFF
    ori $v0, $v0, 0xFF
    and $t2, $t2, $v0
    add $t2, $t0, $t2
    srl $t1, $t0, 16
    srl $t3, $t2, 16
    andi $v0, $t6, 0x1
    beq $v0, $zero, .L800D4F24
     nop
    addu $v0, $t0, $zero
    addu $t0, $t2, $zero
    addu $t2, $v0, $zero
    addi $t0, $t0, -0x1
.L800D4F24:
    andi $v0, $t6, 0x2
    beq $v0, $zero, .L800D4F40
     nop
    addu $v0, $t1, $zero
    addu $t1, $t3, $zero
    addu $t3, $v0, $zero
    addi $t1, $t1, -0x1
.L800D4F40:
    sb $t0, 0xC($a3)
    sb $t0, 0x1C($a3)
    sb $t1, 0xD($a3)
    sb $t1, 0x15($a3)
    sb $t2, 0x14($a3)
    sb $t2, 0x24($a3)
    sb $t3, 0x1D($a3)
    sb $t3, 0x25($a3)
    andi $v0, $t6, 0x100
    beq $v0, $zero, .L800D4F74
     addu $v0, $t9, $zero
    lui $v1, 0x200
    or $v0, $v0, $v1
.L800D4F74:
    sw $v0, 0x4($a3)
    lw $t0, 0xC($a0)
    nop
    sh $t0, 0x16($a3)
    srl $t0, $t0, 16
    addu $t0, $t0, $t7
    sh $t0, 0xE($a3)
    addi $a0, $a0, 0x14
    addi $a3, $a3, 0x28
    bgtz $t8, .L800D4E10
     addiu $t8, $t8, -0x1
.L800D4FA0:
    jr $ra
     addu $v0, $a3, $zero
