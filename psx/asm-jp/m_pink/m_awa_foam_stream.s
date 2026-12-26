# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_pink 801B0148 TakePinkRing
# WHAT IT DOES: Finds a free place for a ring and marks it as used.
# HOW: Goes through the table from the front.
# Entry: nothing. Exit: the ring with its age set to 0, or NULL when all are used.
.section .text.TakePinkRing, "ax", @progbits
.globl TakePinkRing
TakePinkRing:
    addu $a0, $zero, $zero
    ori $a2, $zero, 0x1
    lui $a1, %hi(pink_rings)
    addiu $a1, $a1, %lo(pink_rings)
    sll $v0, $a0, 16
.L801B015C:
    sra $v1, $v0, 13
    lui $at, %hi(pink_rings)
    addiu $at, $at, %lo(pink_rings)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L801B01A4
     addiu $v0, $a0, 0x1
    lui $at, %hi(pink_rings)
    addiu $at, $at, %lo(pink_rings)
    addu $at, $at, $v1
    sh $a2, 0x0($at)
    lui $at, %hi(D_801E1BDE)
    addiu $at, $at, %lo(D_801E1BDE)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    j .L801B01C0
     addu $v0, $v1, $a1
.L801B01A4:
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC8
    bne $v0, $zero, .L801B015C
     sll $v0, $a0, 16
    addu $v0, $zero, $zero
.L801B01C0:
    jr $ra
     nop

# @routine m_pink 801B01C8 DrawPinkRings
# WHAT IT DOES: Draws all rings of the stream.
# HOW: A ring gets farther from the middle as it gets older, and with the stream's own width. Its angle and distance give a place
#      that is turned the way the stream goes; to it comes the stream's start and its step for each frame of the ring's age.
#      After frame 16 it gets darker, and it gets larger all the time.
# Entry: the stream's task. Exit: the packet pointer moves on.
.section .text.DrawPinkRings, "ax", @progbits
.globl DrawPinkRings
DrawPinkRings:
    addiu $sp, $sp, -0x70
    sw $s2, 0x58($sp)
    addu $s2, $a0, $zero
    addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x20
    sw $s3, 0x5C($sp)
    addu $s3, $zero, $zero
    sw $s5, 0x64($sp)
    lui $s5, 0x6666
    ori $s5, $s5, 0x6667
    sw $ra, 0x68($sp)
    sw $s4, 0x60($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sh $zero, 0x14($sp)
    sh $zero, 0x10($sp)
    lhu $v0, 0x14($s2)
    lui $s4, %hi(D_801C9B60)
    addiu $s4, $s4, %lo(D_801C9B60)
    jal RotMatrixYXZ
     sh $v0, 0x12($sp)
    sw $zero, 0x3C($sp)
    sw $zero, 0x38($sp)
    sw $zero, 0x34($sp)
    sll $v0, $s3, 16
.L801B022C:
    sra $s1, $v0, 13
    lui $at, %hi(pink_rings)
    addiu $at, $at, %lo(pink_rings)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B04AC
     addiu $v0, $s3, 0x1
    lui $at, %hi(D_801E1BDC)
    addiu $at, $at, %lo(D_801E1BDC)
    addu $at, $at, $s1
    lh $a0, 0x0($at)
    jal rcos
     nop
    lui $at, %hi(D_801E1BDA)
    addiu $at, $at, %lo(D_801E1BDA)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    nop
    mult $v0, $v1
    mflo $v1
    lui $at, %hi(D_801E1BDE)
    addiu $at, $at, %lo(D_801E1BDE)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    mult $v1, $v0
    mflo $a0
    mult $a0, $s5
    lh $v0, 0x1A($s2)
    nop
    addiu $v0, $v0, 0x100
    sra $a0, $a0, 31
    mfhi $v1
    sra $v1, $v1, 3
    subu $v1, $v1, $a0
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 20
    sh $v0, 0x18($sp)
    lui $at, %hi(D_801E1BDC)
    addiu $at, $at, %lo(D_801E1BDC)
    addu $at, $at, $s1
    lh $a0, 0x0($at)
    jal rsin
     nop
    lui $at, %hi(D_801E1BDA)
    addiu $at, $at, %lo(D_801E1BDA)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    nop
    mult $v0, $v1
    mflo $v1
    lui $at, %hi(D_801E1BDE)
    addiu $at, $at, %lo(D_801E1BDE)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    mult $v1, $v0
    mflo $a0
    mult $a0, $s5
    lh $v0, 0x1A($s2)
    nop
    addiu $v0, $v0, 0x100
    sra $a0, $a0, 31
    mfhi $v1
    sra $v1, $v1, 3
    subu $v1, $v1, $a0
    mult $v1, $v0
    addiu $s0, $sp, 0x20
    sh $zero, 0x1C($sp)
    addu $a0, $s0, $zero
    mflo $v0
    sra $v0, $v0, 20
    jal SetRotMatrix
     sh $v0, 0x1A($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $sp, 0x18
    addu $a1, $a0, $zero
    jal RotTransSV
     addiu $a2, $sp, 0x40
    lhu $v1, 0xC($s2)
    lui $at, %hi(D_801E1BDE)
    addiu $at, $at, %lo(D_801E1BDE)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    nop
    mult $v1, $v0
    lhu $a0, 0x18($sp)
    lhu $v1, 0x4($s2)
    mflo $v0
    addu $v1, $v1, $v0
    addu $a0, $a0, $v1
    sh $a0, 0x18($sp)
    lhu $v1, 0xE($s2)
    lui $at, %hi(D_801E1BDE)
    addiu $at, $at, %lo(D_801E1BDE)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    nop
    mult $v1, $v0
    lhu $a0, 0x1A($sp)
    lhu $v1, 0x6($s2)
    mflo $v0
    addu $v1, $v1, $v0
    addu $a0, $a0, $v1
    sh $a0, 0x1A($sp)
    lhu $v1, 0x10($s2)
    lui $at, %hi(D_801E1BDE)
    addiu $at, $at, %lo(D_801E1BDE)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    nop
    mult $v1, $v0
    lhu $a0, 0x1C($sp)
    lhu $v1, 0x8($s2)
    mflo $v0
    addu $v1, $v1, $v0
    addu $a0, $a0, $v1
    sh $a0, 0x1C($sp)
    lui $at, %hi(D_801E1BDE)
    addiu $at, $at, %lo(D_801E1BDE)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x11
    bne $v0, $zero, .L801B043C
     ori $s0, $zero, 0x8
    ori $v0, $zero, 0x19
    subu $s0, $v0, $v1
.L801B043C:
    addiu $a0, $sp, 0x18
    sll $v0, $s3, 16
    sra $v0, $v0, 13
    lui $at, %hi(D_801E1BDE)
    addiu $at, $at, %lo(D_801E1BDE)
    addu $at, $at, $v0
    lh $a1, 0x0($at)
    addu $a2, $zero, $zero
    sll $a1, $a1, 6
    addiu $a1, $a1, 0x800
    sll $a1, $a1, 16
    jal PlaceScaledBillboard
     sra $a1, $a1, 16
    sll $v0, $s0, 4
    addiu $a0, $s4, -0x4
    ori $a2, $zero, 0xC
    sb $v0, 0x2($s4)
    sb $v0, 0x1($s4)
    sb $v0, 0x0($s4)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(pink_hearts_packet_pointer)
    lw $a3, %lo(pink_hearts_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(pink_hearts_packet_pointer)
    sw $v0, %lo(pink_hearts_packet_pointer)($at)
    addiu $v0, $s3, 0x1
.L801B04AC:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC8
    bne $v0, $zero, .L801B022C
     sll $v0, $s3, 16
    lw $ra, 0x68($sp)
    lw $s5, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop
