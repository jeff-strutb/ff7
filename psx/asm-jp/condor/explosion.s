# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800AF5A8 DrawFortExplosion
# WHAT IT DOES: Moves one explosion on, draws it, and hits the enemies in it.
# HOW: A table gives for each of the first steps the way it is blended, the frames it stays and its picture. Blending 0 is
#      none, 1 adds the picture and 4 adds a quarter of it. The steps after that draw nothing and only count. In
#      step 12 all enemies in a field of 64 by 32 are hit, by a unit that is made for that alone.
# Entry: its packet and the explosion. Exit: frame is 255 when it is over.
.section .text.DrawFortExplosion, "ax", @progbits
.globl DrawFortExplosion
DrawFortExplosion:
    addiu $sp, $sp, -0xE0
    sw $s1, 0xD4($sp)
    addu $s1, $a0, $zero
    sw $s0, 0xD0($sp)
    addu $s0, $a1, $zero
    addiu $a3, $sp, 0x88
    lui $a2, %hi(D_800A01EC)
    addiu $a2, $a2, %lo(D_800A01EC)
    or $v0, $a3, $a2
    andi $v0, $v0, 0x3
    sw $ra, 0xDC($sp)
    beq $v0, $zero, .L800AF634
     sw $s2, 0xD8($sp)
    addiu $t0, $a2, 0x40
.L800AF5E0:
    lwl $v0, 0x3($a2)
    lwr $v0, 0x0($a2)
    lwl $v1, 0x7($a2)
    lwr $v1, 0x4($a2)
    lwl $a0, 0xB($a2)
    lwr $a0, 0x8($a2)
    lwl $a1, 0xF($a2)
    lwr $a1, 0xC($a2)
    swl $v0, 0x3($a3)
    swr $v0, 0x0($a3)
    swl $v1, 0x7($a3)
    swr $v1, 0x4($a3)
    swl $a0, 0xB($a3)
    swr $a0, 0x8($a3)
    swl $a1, 0xF($a3)
    swr $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L800AF5E0
     addiu $a3, $a3, 0x10
    j .L800AF664
     nop
.L800AF634:
    addiu $t0, $a2, 0x40
.L800AF638:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L800AF638
     addiu $a3, $a3, 0x10
.L800AF664:
    lwl $v0, 0x3($a2)
    lwr $v0, 0x0($a2)
    lwl $v1, 0x7($a2)
    lwr $v1, 0x4($a2)
    swl $v0, 0x3($a3)
    swr $v0, 0x0($a3)
    swl $v1, 0x7($a3)
    swr $v1, 0x4($a3)
    lbu $v1, 0x8($s0)
    nop
    sltiu $v0, $v1, 0x40
    bne $v0, $zero, .L800AF6A8
     sltiu $v0, $v1, 0xB
    ori $v0, $zero, 0xFF
    sb $v0, 0x8($s0)
    j .L800AF910
     sb $zero, 0x9($s0)
.L800AF6A8:
    beq $v0, $zero, .L800AF900
     nop
    lbu $v0, 0x9($s0)
    nop
    bne $v0, $zero, .L800AF720
     ori $a0, $zero, 0x340
    lbu $v0, 0x8($s0)
    nop
    addiu $v0, $v0, 0x1
    sb $v0, 0x8($s0)
    lbu $v1, 0x8($s0)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v0, $sp, $v0
    lbu $v0, 0x8A($v0)
    lbu $v1, 0x8($s0)
    addiu $v0, $v0, -0x1
    sb $v0, 0x9($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v0, $sp, $v0
    lbu $v0, 0x8C($v0)
    ori $a1, $zero, 0xF1
    jal GetClut
     sb $v0, 0xA($s0)
    j .L800AF730
     sh $v0, 0xE($s1)
.L800AF720:
    lbu $v0, 0x9($s0)
    nop
    addiu $v0, $v0, -0x1
    sb $v0, 0x9($s0)
.L800AF730:
    lbu $v0, 0x8($s0)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    addu $v0, $sp, $v1
    lh $s2, 0x88($v0)
    nop
    bne $s2, $zero, .L800AF768
     ori $v0, $zero, 0x1
    addu $a0, $s1, $zero
    jal SetSemiTrans
     addu $a1, $zero, $zero
    ori $v0, $zero, 0x1
.L800AF768:
    bne $s2, $v0, .L800AF798
     ori $v0, $zero, 0x4
    addu $a0, $s1, $zero
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x340
    jal GetTPage
     addu $a3, $zero, $zero
    sh $v0, 0x16($s1)
    ori $v0, $zero, 0x4
.L800AF798:
    bne $s2, $v0, .L800AF7C0
     addu $a0, $s1, $zero
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x3
    ori $a2, $zero, 0x340
    jal GetTPage
     addu $a3, $zero, $zero
    sh $v0, 0x16($s1)
.L800AF7C0:
    lbu $v0, 0xA($s0)
    nop
    andi $v0, $v0, 0x3
    sll $v0, $v0, 6
    sb $v0, 0xC($s1)
    lbu $v0, 0xA($s0)
    nop
    andi $v0, $v0, 0x4
    sll $v0, $v0, 3
    sb $v0, 0xD($s1)
    lbu $v0, 0xA($s0)
    nop
    andi $v0, $v0, 0x3
    sll $v0, $v0, 6
    addiu $v0, $v0, 0x3F
    sb $v0, 0x14($s1)
    lbu $v0, 0xA($s0)
    nop
    andi $v0, $v0, 0x4
    sll $v0, $v0, 3
    sb $v0, 0x15($s1)
    lbu $v0, 0xA($s0)
    nop
    andi $v0, $v0, 0x3
    sll $v0, $v0, 6
    sb $v0, 0x1C($s1)
    lbu $v0, 0xA($s0)
    nop
    andi $v0, $v0, 0x4
    sll $v0, $v0, 3
    addiu $v0, $v0, 0x1F
    sb $v0, 0x1D($s1)
    lbu $v0, 0xA($s0)
    nop
    andi $v0, $v0, 0x3
    sll $v0, $v0, 6
    addiu $v0, $v0, 0x3F
    sb $v0, 0x24($s1)
    lbu $v0, 0xA($s0)
    nop
    andi $v0, $v0, 0x4
    sll $v0, $v0, 3
    addiu $v0, $v0, 0x1F
    sb $v0, 0x25($s1)
    lhu $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x80
    sh $v0, 0x8($s1)
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x68
    sh $v0, 0xA($s1)
    lhu $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0xC0
    sh $v0, 0x10($s1)
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x68
    sh $v0, 0x12($s1)
    lhu $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x80
    sh $v0, 0x18($s1)
    lhu $v0, 0x2($s0)
    addu $a1, $s1, $zero
    addiu $v0, $v0, 0x88
    sh $v0, 0x1A($s1)
    lhu $v0, 0x0($s0)
    lui $a0, %hi(fort_current_buffer)
    lw $a0, %lo(fort_current_buffer)($a0)
    addiu $v0, $v0, 0xC0
    sh $v0, 0x20($a1)
    lhu $v0, 0x2($s0)
    addiu $a0, $a0, 0x70
    addiu $v0, $v0, 0x88
    jal AddPrim
     sh $v0, 0x22($a1)
    j .L800AF910
     nop
.L800AF900:
    lbu $v0, 0x8($s0)
    nop
    addiu $v0, $v0, 0x1
    sb $v0, 0x8($s0)
.L800AF910:
    lbu $v1, 0x8($s0)
    ori $v0, $zero, 0xC
    bne $v1, $v0, .L800AF970
     addiu $a0, $sp, 0x10
    lhu $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x100
    sh $v0, 0x58($sp)
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x210
    sh $v0, 0x5A($sp)
    lhu $v1, 0x4($s0)
    ori $v0, $zero, 0x40
    sb $v0, 0x32($sp)
    ori $v0, $zero, 0x20
    sb $v0, 0x33($sp)
    sh $v1, 0x5C($sp)
    lbu $v0, 0xB($s0)
    nop
    sb $v0, 0x22($sp)
    lbu $v0, 0xC($s0)
    jal HitFortEnemies
     sb $v0, 0x53($sp)
.L800AF970:
    lw $ra, 0xDC($sp)
    lw $s2, 0xD8($sp)
    lw $s1, 0xD4($sp)
    lw $s0, 0xD0($sp)
    addiu $sp, $sp, 0xE0
    jr $ra
     nop
