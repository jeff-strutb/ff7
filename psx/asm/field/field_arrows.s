# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800ABF0C ArrowSpritesInit
# WHAT IT DOES: Makes the 24 sprites of the arrows ready in one buffer.
# HOW: All are 16 by 16, solid and of even light, and share a palette; one drawing mode serves them.
# Entry: the first sprite, the drawing mode. Exit: nothing.
.section .text.ArrowSpritesInit, "ax", @progbits
.globl ArrowSpritesInit
ArrowSpritesInit:
    addiu $sp, $sp, -0x30
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s4, 0x28($sp)
    addu $s4, $a1, $zero
    sw $s2, 0x20($sp)
    addu $s2, $zero, $zero
    sw $s3, 0x24($sp)
    ori $s3, $zero, 0x80
    sw $s0, 0x18($sp)
    addiu $s0, $s1, 0xE
    sw $ra, 0x2C($sp)
.L800ABF3C:
    jal SetSprt16
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    jal SetShadeTex
     ori $a1, $zero, 0x1
    addu $a0, $s1, $zero
    jal SetSemiTrans
     addu $a1, $zero, $zero
    ori $a0, $zero, 0x100
    ori $a1, $zero, 0x1E9
    sb $s3, -0xA($s0)
    sb $s3, -0x9($s0)
    jal GetClut
     sb $s3, -0x8($s0)
    addiu $v1, $s2, 0x1
    addu $s2, $v1, $zero
    sh $v0, 0x0($s0)
    addiu $s0, $s0, 0x10
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x18
    bne $v1, $zero, .L800ABF3C
     addiu $s1, $s1, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x3C0
    jal GetTPage
     ori $a3, $zero, 0x100
    sw $zero, 0x10($sp)
    addu $a0, $s4, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    jal SetDrawMode
     andi $a3, $v0, 0xFFFF
    lw $ra, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine field 800ABFE8 ArrowsDraw
# WHAT IT DOES: Draws the arrows over the gateways and over the places the field marks itself.
# HOW: Projects the middle of a gateway, or the marked place, and puts a sprite there; its picture is one of four and
#      changes every four calls. They show while the setting is 1 and the player can move, or always when it is 2.
# Entry: the buffer, the view's matrix, the gateways. Exit: nothing.
.section .text.ArrowsDraw, "ax", @progbits
.globl ArrowsDraw
ArrowsDraw:
    addiu $sp, $sp, -0x40
    sw $s2, 0x28($sp)
    addu $s2, $a0, $zero
    sw $s0, 0x20($sp)
    addu $s0, $a1, $zero
    sw $s5, 0x34($sp)
    addu $s5, $a2, $zero
    lui $v1, %hi(pointerSetting)
    lbu $v1, %lo(pointerSetting)($v1)
    ori $v0, $zero, 0x1
    sw $ra, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    bne $v1, $v0, .L800AC03C
     sw $s1, 0x24($sp)
    lui $v0, %hi(D_8009AC26)
    lbu $v0, %lo(D_8009AC26)($v0)
    nop
    beq $v0, $zero, .L800AC048
     nop
.L800AC03C:
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800AC330
     nop
.L800AC048:
    jal PushMatrix
     addu $s4, $zero, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $s1, 0xFF
    ori $s1, $s1, 0xFFFF
    lui $s3, 0xFF00
    sll $v1, $s4, 16
.L800AC070:
    lui $v0, %hi(field_lines)
    lw $v0, %lo(field_lines)($v0)
    sra $s0, $v1, 16
    addu $v0, $v0, $s0
    lbu $v1, 0x218($v0)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800AC19C
     addiu $v0, $s4, 0x1
    sll $a0, $s0, 1
    addu $a0, $a0, $s0
    sll $a0, $a0, 3
    addu $a0, $a0, $s5
    lh $a1, 0x0($a0)
    lh $v0, 0x6($a0)
    nop
    addu $a1, $a1, $v0
    srl $v0, $a1, 31
    addu $a1, $a1, $v0
    sra $a1, $a1, 1
    sh $a1, 0x10($sp)
    lh $v0, 0x2($a0)
    lh $v1, 0x8($a0)
    nop
    addu $v0, $v0, $v1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $a2, $v0, 1
    sh $a2, 0x12($sp)
    lh $v0, 0x4($a0)
    lh $v1, 0xA($a0)
    sll $a1, $a1, 16
    addu $v0, $v0, $v1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    bne $a1, $zero, .L800AC110
     sh $v0, 0x14($sp)
    sll $v0, $a2, 16
    beq $v0, $zero, .L800AC19C
     addiu $v0, $s4, 0x1
.L800AC110:
    addiu $a0, $sp, 0x10
    addu $a1, $a0, $zero
    addiu $a2, $sp, 0x18
    jal RotTransPers
     addiu $a3, $sp, 0x1C
    sll $a0, $s0, 4
    addu $a1, $a0, $s2
    ori $v1, $zero, 0xD0
    lui $v0, %hi(arrow_frame)
    lhu $v0, %lo(arrow_frame)($v0)
    addiu $a0, $a0, 0x4000
    sb $v1, 0x400D($a1)
    sll $v0, $v0, 2
    andi $v0, $v0, 0x30
    addiu $v0, $v0, 0x30
    sb $v0, 0x400C($a1)
    lhu $v0, 0x10($sp)
    addu $a0, $s2, $a0
    addiu $v0, $v0, -0x7
    sh $v0, 0x4008($a1)
    lhu $v0, 0x12($sp)
    lw $v1, 0x4000($a1)
    addiu $v0, $v0, -0x8
    sh $v0, 0x400A($a1)
    lw $v0, 0x0($s2)
    and $v1, $v1, $s3
    and $v0, $v0, $s1
    or $v1, $v1, $v0
    sw $v1, 0x4000($a1)
    lw $v0, 0x0($s2)
    and $a0, $a0, $s1
    and $v0, $v0, $s3
    or $v0, $v0, $a0
    sw $v0, 0x0($s2)
    addiu $v0, $s4, 0x1
.L800AC19C:
    addu $s4, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC
    bne $v0, $zero, .L800AC070
     sll $v1, $s4, 16
    addu $s4, $zero, $zero
    lui $s5, 0xFF
    ori $s5, $s5, 0xFFFF
    lui $s6, 0xFF00
    sll $v0, $s4, 16
.L800AC1C8:
    sra $s0, $v0, 16
    lui $v0, %hi(field_lines)
    lw $v0, %lo(field_lines)($v0)
    sll $s3, $s0, 4
    addu $v1, $v0, $s3
    lw $v0, 0x230($v1)
    nop
    beq $v0, $zero, .L800AC2C0
     addiu $v0, $s4, 0x1
    addiu $a0, $sp, 0x10
    lhu $v0, 0x224($v1)
    addu $a1, $a0, $zero
    sh $v0, 0x10($sp)
    lhu $v0, 0x228($v1)
    addiu $a2, $sp, 0x18
    sh $v0, 0x12($sp)
    lhu $v0, 0x22C($v1)
    addiu $a3, $sp, 0x1C
    jal RotTransPers
     sh $v0, 0x14($sp)
    addu $s1, $s3, $s2
    lui $v0, %hi(arrow_frame)
    lhu $v0, %lo(arrow_frame)($v0)
    ori $v1, $zero, 0xD0
    sb $v1, 0x40CD($s1)
    sll $v0, $v0, 2
    andi $v0, $v0, 0x30
    addiu $v0, $v0, 0x30
    sb $v0, 0x40CC($s1)
    addiu $v0, $s0, 0xC
    sll $v0, $v0, 4
    lhu $v1, 0x10($sp)
    addu $s0, $s2, $v0
    addiu $v1, $v1, -0x7
    sh $v1, 0x4008($s0)
    lhu $v0, 0x12($sp)
    lui $v1, %hi(field_lines)
    lw $v1, %lo(field_lines)($v1)
    addiu $v0, $v0, -0x8
    addu $v1, $v1, $s3
    sh $v0, 0x400A($s0)
    lw $v1, 0x230($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800AC288
     ori $a0, $zero, 0x100
    jal GetClut
     ori $a1, $zero, 0x1E8
    sh $v0, 0x400E($s0)
.L800AC288:
    lw $v1, 0x40C0($s1)
    lw $v0, 0x0($s2)
    and $v1, $v1, $s6
    and $v0, $v0, $s5
    or $v1, $v1, $v0
    addiu $v0, $s3, 0x40C0
    addu $v0, $s2, $v0
    sw $v1, 0x40C0($s1)
    lw $v1, 0x0($s2)
    and $v0, $v0, $s5
    and $v1, $v1, $s6
    or $v1, $v1, $v0
    sw $v1, 0x0($s2)
    addiu $v0, $s4, 0x1
.L800AC2C0:
    addu $s4, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC
    bne $v0, $zero, .L800AC1C8
     sll $v0, $s4, 16
    jal PopMatrix
     nop
    lui $v1, 0xFF
    ori $v1, $v1, 0xFFFF
    lui $a2, 0xFF00
    lw $a1, 0x4180($s2)
    lw $v0, 0x0($s2)
    lw $a0, 0x0($s2)
    and $a1, $a1, $a2
    and $v0, $v0, $v1
    or $a1, $a1, $v0
    and $a0, $a0, $a2
    addiu $v0, $s2, 0x4180
    and $v0, $v0, $v1
    lui $v1, %hi(arrow_frame)
    lhu $v1, %lo(arrow_frame)($v1)
    or $a0, $a0, $v0
    sw $a1, 0x4180($s2)
    sw $a0, 0x0($s2)
    addiu $v1, $v1, 0x1
    lui $at, %hi(arrow_frame)
    sh $v1, %lo(arrow_frame)($at)
.L800AC330:
    lw $ra, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop
