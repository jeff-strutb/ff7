# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine highway 800AF41C DrawChaseLargeNumber
# WHAT IT DOES: draws a number of five digits, large.
# HOW: each digit is counted by taking the divisor away from the number plus 1 for as long as something stays. Zeros in
#      front are left out unless they are asked for; the number 0 still shows its last digit. The digits stand 12
#      apart and are 16 wide in the texture, from row 200 on.
# Entry: frame, the number, its place, 1 to show zeros in front. Exit: the packets.
.section .text.DrawChaseLargeNumber, "ax", @progbits
.globl DrawChaseLargeNumber
DrawChaseLargeNumber:
    addiu $sp, $sp, -0x60
    sw $s5, 0x4C($sp)
    addu $s5, $a0, $zero
    addu $t0, $a3, $zero
    sw $s1, 0x3C($sp)
    ori $s1, $zero, 0x2710
    ori $a3, $zero, 0x1
    sw $s3, 0x44($sp)
    sw $a1, 0x10($sp)
    addiu $s3, $a1, 0x1
    sw $fp, 0x58($sp)
    addu $fp, $zero, $zero
    ori $t2, $zero, 0x1
    ori $t1, $zero, 0xC8
    sw $s7, 0x54($sp)
    lui $s7, 0xFF
    ori $s7, $s7, 0xFFFF
    sw $s6, 0x50($sp)
    ori $s6, $zero, 0x10
    sw $s4, 0x48($sp)
    addu $s4, $a2, $zero
    sw $ra, 0x5C($sp)
    sw $s2, 0x40($sp)
    sw $s0, 0x38($sp)
    sh $a2, 0x18($sp)
    lw $s2, 0x509C($s5)
    lh $t3, 0x70($sp)
    addiu $s0, $s2, 0xE
    sw $t3, 0x20($sp)
.L800AF490:
    slt $v0, $s1, $s3
    beq $v0, $zero, .L800AF4AC
     addu $a0, $zero, $zero
.L800AF49C:
    subu $s3, $s3, $s1
    slt $v0, $s1, $s3
    bne $v0, $zero, .L800AF49C
     addiu $a0, $a0, 0x1
.L800AF4AC:
    beq $a0, $zero, .L800AF4B8
     nop
    addu $a3, $zero, $zero
.L800AF4B8:
    lw $t3, 0x10($sp)
    nop
    bne $t3, $zero, .L800AF4D4
     nop
    bne $s1, $t2, .L800AF4D4
     nop
    addu $a3, $zero, $zero
.L800AF4D4:
    lw $t3, 0x20($sp)
    nop
    beq $t3, $t2, .L800AF4F4
     addu $a1, $zero, $zero
    bne $a0, $zero, .L800AF4F4
     andi $v0, $a3, 0xFF
    bne $v0, $zero, .L800AF5DC
     lui $v0, 0x6666
.L800AF4F4:
    sh $s4, -0x6($s0)
    sh $t0, -0x4($s0)
    lhu $t3, 0x18($sp)
    addiu $v0, $t0, 0x10
    sh $v0, 0xC($s0)
    sh $v0, 0x14($s0)
    ori $v0, $zero, 0x80
    sb $v0, -0xA($s0)
    sb $v0, -0x9($s0)
    sb $v0, -0x8($s0)
    sll $v0, $a0, 4
    sh $t0, 0x4($s0)
    sh $s4, 0xA($s0)
    sb $v0, -0x2($s0)
    sb $t1, -0x1($s0)
    sb $t1, 0x7($s0)
    sb $v0, 0xE($s0)
    addu $v1, $t3, $s6
    sh $v1, 0x2($s0)
    sh $v1, 0x12($s0)
    addiu $v1, $v0, 0xF
    ori $v0, $zero, 0xD7
    sb $v1, 0x6($s0)
    sb $v0, 0xF($s0)
    sb $v1, 0x16($s0)
    sb $v0, 0x17($s0)
    lui $v0, %hi(chase_picture_pages)
    lhu $v0, %lo(chase_picture_pages)($v0)
    addu $a0, $s2, $zero
    sh $v0, 0x8($s0)
    lui $v0, %hi(chase_picture_palettes)
    lhu $v0, %lo(chase_picture_palettes)($v0)
    nop
    sh $v0, 0x0($s0)
    sw $a3, 0x28($sp)
    sw $t0, 0x2C($sp)
    sw $t1, 0x30($sp)
    jal SetSemiTrans
     sw $t2, 0x34($sp)
    addiu $s0, $s0, 0x28
    lui $a0, 0xFF00
    lw $v1, 0x0($s2)
    lw $v0, 0x7C($s5)
    and $v1, $v1, $a0
    and $v0, $v0, $s7
    or $v1, $v1, $v0
    sw $v1, 0x0($s2)
    and $v1, $s2, $s7
    lw $v0, 0x7C($s5)
    addiu $s2, $s2, 0x28
    and $v0, $v0, $a0
    or $v0, $v0, $v1
    sw $v0, 0x7C($s5)
    lw $t2, 0x34($sp)
    lw $t1, 0x30($sp)
    lw $t0, 0x2C($sp)
    lw $a3, 0x28($sp)
    lui $v0, 0x6666
.L800AF5DC:
    ori $v0, $v0, 0x6667
    mult $s1, $v0
    addiu $s6, $s6, 0xC
    addiu $fp, $fp, 0x1
    sra $v1, $s1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $s1, $v0, $v1
    slti $v0, $fp, 0x5
    bne $v0, $zero, .L800AF490
     addiu $s4, $s4, 0xC
    sw $s2, 0x509C($s5)
    lw $ra, 0x5C($sp)
    lw $fp, 0x58($sp)
    lw $s7, 0x54($sp)
    lw $s6, 0x50($sp)
    lw $s5, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine highway 800AF640 DrawChaseSmallNumber
# WHAT IT DOES: draws a number of five digits, small.
# HOW: as DrawChaseLargeNumber, but the digits stand 8 apart and are 8 wide in the texture, from row 224 on.
# Entry: frame, the number, its place, 1 to show zeros in front. Exit: the packets.
.section .text.DrawChaseSmallNumber, "ax", @progbits
.globl DrawChaseSmallNumber
DrawChaseSmallNumber:
    addiu $sp, $sp, -0x60
    sw $s6, 0x50($sp)
    addu $s6, $a0, $zero
    sw $s1, 0x3C($sp)
    ori $s1, $zero, 0x2710
    sw $fp, 0x58($sp)
    ori $fp, $zero, 0x1
    sw $s3, 0x44($sp)
    sw $a1, 0x10($sp)
    addiu $s3, $a1, 0x1
    sw $s5, 0x4C($sp)
    addu $s5, $zero, $zero
    ori $t1, $zero, 0x1
    ori $t0, $zero, 0xE0
    sw $s7, 0x54($sp)
    lui $s7, 0xFF
    ori $s7, $s7, 0xFFFF
    sw $s4, 0x48($sp)
    addu $s4, $a2, $zero
    sw $ra, 0x5C($sp)
    sw $s2, 0x40($sp)
    sw $s0, 0x38($sp)
    sh $a2, 0x18($sp)
    lw $s2, 0x509C($s6)
    lh $t2, 0x70($sp)
    addiu $s0, $s2, 0xE
    sw $t2, 0x20($sp)
.L800AF6AC:
    slt $v0, $s1, $s3
    beq $v0, $zero, .L800AF6C8
     addu $a0, $zero, $zero
.L800AF6B8:
    subu $s3, $s3, $s1
    slt $v0, $s1, $s3
    bne $v0, $zero, .L800AF6B8
     addiu $a0, $a0, 0x1
.L800AF6C8:
    beq $a0, $zero, .L800AF6D4
     nop
    addu $fp, $zero, $zero
.L800AF6D4:
    lw $t2, 0x10($sp)
    nop
    bne $t2, $zero, .L800AF6F0
     nop
    bne $s1, $t1, .L800AF6F0
     nop
    addu $fp, $zero, $zero
.L800AF6F0:
    lw $t2, 0x20($sp)
    nop
    beq $t2, $t1, .L800AF714
     addiu $v1, $a3, 0x10
    bne $a0, $zero, .L800AF718
     sll $v0, $s5, 3
    andi $v0, $fp, 0xFF
    bne $v0, $zero, .L800AF7F8
     lui $v0, 0x6666
.L800AF714:
    sll $v0, $s5, 3
.L800AF718:
    addiu $v0, $v0, 0x8
    sh $s4, -0x6($s0)
    sh $a3, -0x4($s0)
    lhu $t2, 0x18($sp)
    sh $a3, 0x4($s0)
    sh $s4, 0xA($s0)
    sh $v1, 0xC($s0)
    sh $v1, 0x14($s0)
    sb $t0, -0x1($s0)
    sb $t0, 0x7($s0)
    addu $v0, $t2, $v0
    sh $v0, 0x2($s0)
    sh $v0, 0x12($s0)
    ori $v0, $zero, 0x80
    sb $v0, -0xA($s0)
    sb $v0, -0x9($s0)
    sb $v0, -0x8($s0)
    sll $v0, $a0, 3
    addiu $v1, $v0, 0x8
    sb $v0, -0x2($s0)
    sb $v0, 0xE($s0)
    ori $v0, $zero, 0xEF
    sb $v1, 0x6($s0)
    sb $v0, 0xF($s0)
    sb $v1, 0x16($s0)
    sb $v0, 0x17($s0)
    lui $v0, %hi(chase_picture_pages)
    lhu $v0, %lo(chase_picture_pages)($v0)
    addu $a1, $zero, $zero
    sh $v0, 0x8($s0)
    lui $v0, %hi(chase_picture_palettes)
    lhu $v0, %lo(chase_picture_palettes)($v0)
    addu $a0, $s2, $zero
    sh $v0, 0x0($s0)
    sw $a3, 0x28($sp)
    sw $t0, 0x2C($sp)
    jal SetSemiTrans
     sw $t1, 0x30($sp)
    addiu $s0, $s0, 0x28
    lui $a0, 0xFF00
    lw $v1, 0x0($s2)
    lw $v0, 0x7C($s6)
    and $v1, $v1, $a0
    and $v0, $v0, $s7
    or $v1, $v1, $v0
    sw $v1, 0x0($s2)
    and $v1, $s2, $s7
    lw $v0, 0x7C($s6)
    addiu $s2, $s2, 0x28
    and $v0, $v0, $a0
    or $v0, $v0, $v1
    sw $v0, 0x7C($s6)
    lw $t1, 0x30($sp)
    lw $t0, 0x2C($sp)
    lw $a3, 0x28($sp)
    lui $v0, 0x6666
.L800AF7F8:
    ori $v0, $v0, 0x6667
    mult $s1, $v0
    addiu $s5, $s5, 0x1
    sra $v1, $s1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $s1, $v0, $v1
    slti $v0, $s5, 0x5
    bne $v0, $zero, .L800AF6AC
     addiu $s4, $s4, 0x8
    sw $s2, 0x509C($s6)
    lw $ra, 0x5C($sp)
    lw $fp, 0x58($sp)
    lw $s7, 0x54($sp)
    lw $s6, 0x50($sp)
    lw $s5, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine highway 800AF858 DrawChasePicture
# WHAT IT DOES: draws one of the loaded pictures over the chase.
# HOW: a single polygon with the texture page and the colours of the picture's number.
# Entry: frame, the picture's number, its place and size on the screen, its place and size in the texture, and whether
#      it is see-through. Exit: its packet.
.section .text.DrawChasePicture, "ax", @progbits
.globl DrawChasePicture
DrawChasePicture:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    addu $t0, $a2, $zero
    addu $v1, $a3, $zero
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    lw $s0, 0x509C($s1)
    sll $a1, $a1, 16
    sh $t0, 0x8($s0)
    sh $v1, 0xA($s0)
    lw $v0, 0x30($sp)
    lw $a0, 0x34($sp)
    sra $a1, $a1, 15
    sh $v1, 0x12($s0)
    sh $t0, 0x18($s0)
    addu $a2, $a2, $v0
    addu $a3, $a3, $a0
    sh $a2, 0x10($s0)
    sh $a3, 0x1A($s0)
    sh $a2, 0x20($s0)
    sh $a3, 0x22($s0)
    lw $v1, 0x38($sp)
    lw $a0, 0x3C($sp)
    lw $a3, 0x40($sp)
    lw $t0, 0x44($sp)
    lbu $t1, 0x48($sp)
    ori $v0, $zero, 0x80
    sb $v0, 0x4($s0)
    sb $v0, 0x5($s0)
    sb $v0, 0x6($s0)
    addu $a2, $v1, $zero
    addu $v0, $a0, $zero
    addu $v1, $v1, $a3
    addu $a0, $a0, $t0
    sb $a2, 0xC($s0)
    sb $v0, 0xD($s0)
    sb $v1, 0x14($s0)
    sb $v0, 0x15($s0)
    sb $a2, 0x1C($s0)
    sb $a0, 0x1D($s0)
    sb $v1, 0x24($s0)
    sb $a0, 0x25($s0)
    lui $at, %hi(chase_picture_pages)
    addiu $at, $at, %lo(chase_picture_pages)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    addu $a0, $s0, $zero
    sh $v0, 0x16($s0)
    lui $at, %hi(chase_picture_palettes)
    addiu $at, $at, %lo(chase_picture_palettes)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    addu $a1, $t1, $zero
    jal SetSemiTrans
     sh $v0, 0xE($s0)
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    lui $a1, 0xFF00
    lw $v1, 0x0($s0)
    lw $v0, 0x7C($s1)
    and $v1, $v1, $a1
    and $v0, $v0, $a0
    or $v1, $v1, $v0
    and $a0, $s0, $a0
    sw $v1, 0x0($s0)
    lw $v0, 0x7C($s1)
    addiu $s0, $s0, 0x28
    sw $s0, 0x509C($s1)
    and $v0, $v0, $a1
    or $v0, $v0, $a0
    sw $v0, 0x7C($s1)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
