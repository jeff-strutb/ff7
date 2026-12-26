# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800D6260 DrawEffectSprite
# WHAT IT DOES: Draws a part of a texture at a place in the battle.
# HOW: The original is written in assembly. The place lies in the plane of the matrix that is set; its unit is 8, and so
#      is that of the size, which is the picture's own. Three corners are worked out together and the fourth
#      after them. A corner that falls on the first one is moved by one dot, so that the piece never vanishes.
#      Bug: the depth is read from the control register 7, the matrix's own z, and not from the corners' depth.
# Entry: what to draw, the order table, the bits a depth keeps less 2, the place for the packet. Exit: the place behind the
#        packet, or the same place when it lies behind the camera.
.section .text.DrawEffectSprite, "ax", @progbits
.globl DrawEffectSprite
DrawEffectSprite:
    lw $t0, 0x0($a0)
    lw $t9, 0x4($a0)
    lui $v0, 0xFF
    and $t1, $t9, $v0
    srl $t1, $t1, 13
    lui $v0, 0xFF00
    and $t2, $t9, $v0
    srl $t2, $t2, 5
    lui $v0, 0x1FFF
    ori $v0, $v0, 0x1FFF
    and $t0, $t0, $v0
    sll $t0, $t0, 3
    add $t1, $t1, $t0
    add $t3, $t1, $t2
    add $t2, $t2, $t0
    mtc2 $t0, $0
    mtc2 $zero, $1
    mtc2 $t1, $2
    mtc2 $zero, $3
    mtc2 $t2, $4
    mtc2 $zero, $5
    .word 0x4A280030         # cop2 0x0280030
    .word 0x48423800         # cfc2 $v0, $7
    addiu $v1, $zero, 0x10
    sub $v1, $v1, $a2
    blez $v0, .L800D638C
     srav $v0, $v0, $v1
    sll $v0, $v0, 2
    add $a1, $a1, $v0
    lw $t0, 0x0($a1)
    lui $v0, 0xFF
    ori $v0, $v0, 0xFFFF
    lui $v1, 0x900
    and $t0, $t0, $v0
    or $t0, $t0, $v1
    sw $t0, 0x0($a3)
    and $v0, $a3, $v0
    sw $v0, 0x0($a1)
    mfc2 $t0, $12
    mfc2 $t1, $13
    mfc2 $t2, $14
    sub $v0, $t0, $t1
    bne $v0, $zero, .L800D6314
     nop
    addiu $t1, $t1, 0x1
.L800D6314:
    sub $v0, $t0, $t2
    bne $v0, $zero, .L800D6324
     lui $v0, 0x1
    addu $t2, $t2, $v0
.L800D6324:
    sw $t0, 0x8($a3)
    sw $t1, 0x10($a3)
    sw $t2, 0x18($a3)
    mtc2 $t3, $0
    mtc2 $zero, $1
    nop
    .word 0x4A180001         # cop2 0x0180001
    nop
    swc2 $14, 0x20($a3)
    srl $t0, $t9, 16
    andi $t1, $t0, 0xFF
    andi $t2, $t0, 0xFF00
    sh $t9, 0xC($a3)
    add $v0, $t9, $t1
    sh $v0, 0x14($a3)
    add $v0, $t9, $t2
    sh $v0, 0x1C($a3)
    add $v0, $t9, $t0
    sh $v0, 0x24($a3)
    lw $v0, 0x8($a0)
    lw $v1, 0xC($a0)
    sw $v0, 0x4($a3)
    sh $v1, 0x16($a3)
    srl $v1, $v1, 16
    sh $v1, 0xE($a3)
    addi $a3, $a3, 0x28
.L800D638C:
    jr $ra
     addu $v0, $a3, $zero
