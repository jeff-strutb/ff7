# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_gospel 801B1C6C DrawGreatGospelDarkRing
# WHAT IT DOES: Darkens the picture outside a ring on the ground.
# HOW: The colour is taken away from the picture. The ring has 32 points on an inner and an outer circle, 800 and 1000 wide before its size. Its far
#      half gets stronger from the inner circle outwards: each piece is drawn at its own depth, and above it a flat piece goes up to the top of
#      the screen. The near half goes down to the bottom of the picture in the same way, in front of all else. The first and the last piece
#      of each half also fill the way to the side of the screen, with two flat pieces each. A packet that is put in later is drawn earlier,
#      so the change to taking away stands behind the pieces here.
# Entry: the colour, the size. Exit: the packet pointer moves on.
.section .text.DrawGreatGospelDarkRing, "ax", @progbits
.globl DrawGreatGospelDarkRing
DrawGreatGospelDarkRing:
    addiu $sp, $sp, -0x58
    sw $s0, 0x30($sp)
    addu $s0, $a1, $zero
    sw $a0, 0x28($sp)
    lui $a0, %hi(gospel_view_matrix)
    addiu $a0, $a0, %lo(gospel_view_matrix)
    lui $a2, %hi(gospel_ring_work)
    lw $a2, %lo(gospel_ring_work)($a2)
    lui $a1, %hi(gospel_ring_place)
    addiu $a1, $a1, %lo(gospel_ring_place)
    sw $ra, 0x54($sp)
    sw $fp, 0x50($sp)
    sw $s7, 0x4C($sp)
    sw $s6, 0x48($sp)
    sw $s5, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    jal CompMatrix
     addiu $a2, $a2, 0x210
    lui $a0, %hi(gospel_ring_work)
    lw $a0, %lo(gospel_ring_work)($a0)
    jal OrthonormalizeFromSecondColumn
     addiu $a0, $a0, 0x210
    lui $v0, %hi(gospel_ring_work)
    lw $v0, %lo(gospel_ring_work)($v0)
    nop
    addiu $a0, $v0, 0x210
    addiu $a1, $v0, 0x200
    sw $s0, 0x208($v0)
    sw $s0, 0x204($v0)
    jal ScaleMatrix
     sw $s0, 0x200($v0)
    lui $a0, %hi(gospel_ring_work)
    lw $a0, %lo(gospel_ring_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x210
    lui $a0, %hi(gospel_ring_work)
    lw $a0, %lo(gospel_ring_work)($a0)
    addu $s3, $zero, $zero
    jal SetTransMatrix
     addiu $a0, $a0, 0x210
.L801B1D18:
    sll $s0, $s3, 7
    jal rcos
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $s1, $s3, 3
    addiu $s3, $s3, 0x1
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    lui $a1, %hi(gospel_ring_work)
    lw $a1, %lo(gospel_ring_work)($a1)
    srl $v1, $v1, 7
    addu $a1, $a1, $s1
    sh $v1, 0x0($a1)
    jal rsin
     sh $zero, 0x2($a1)
    addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    lui $a1, %hi(gospel_ring_work)
    lw $a1, %lo(gospel_ring_work)($a1)
    srl $v1, $v1, 7
    addu $a1, $a1, $s1
    jal rcos
     sh $v1, 0x4($a1)
    addu $a0, $s0, $zero
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lui $a1, %hi(gospel_ring_work)
    lw $a1, %lo(gospel_ring_work)($a1)
    srl $v1, $v1, 9
    addu $a1, $a1, $s1
    sh $v1, 0x100($a1)
    jal rsin
     sh $zero, 0x102($a1)
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    srl $v1, $v1, 9
    lui $a0, %hi(gospel_ring_work)
    lw $a0, %lo(gospel_ring_work)($a0)
    slti $v0, $s3, 0x20
    addu $a0, $a0, $s1
    bne $v0, $zero, .L801B1D18
     sh $v1, 0x104($a0)
    ori $a1, $zero, 0x20
    addu $s3, $zero, $zero
    lui $s6, 0x500
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    ori $s7, $zero, 0x140
    addiu $s4, $v0, 0x74
    jal ChangeTexturePage
     addu $a0, $s4, $zero
    lui $v0, 0x3A00
    lw $t0, 0x28($sp)
    lui $s1, %hi(gospel_packet_pointer)
    lw $s1, %lo(gospel_packet_pointer)($s1)
    or $fp, $t0, $v0
    lui $v0, 0x2A00
    or $s5, $t0, $v0
    addiu $v0, $s1, 0x8
.L801B1E28:
    sw $v0, 0x10($sp)
    addiu $v0, $s1, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s1, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s1, 0x20
    sll $a3, $s3, 3
    addiu $a0, $a3, 0x100
    lui $v1, %hi(gospel_ring_work)
    lw $v1, %lo(gospel_ring_work)($v1)
    addiu $a1, $a3, 0x108
    sw $v0, 0x1C($sp)
    addu $a0, $a0, $v1
    addu $a1, $a1, $v1
    addu $a2, $a3, $v1
    addiu $a3, $a3, 0x8
    addu $a3, $a3, $v1
    addiu $v0, $v1, 0x234
    addiu $v1, $v1, 0x238
    sw $v0, 0x20($sp)
    jal RotAverage4
     sw $v1, 0x24($sp)
    lui $v1, %hi(gospel_ring_work)
    lw $v1, %lo(gospel_ring_work)($v1)
    addu $s0, $v0, $zero
    lw $v0, 0x238($v1)
    sw $s0, 0x230($v1)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B2044
     ori $a1, $zero, 0x20
    addiu $s2, $s1, 0x24
    sra $s0, $s0, 2
    sll $s0, $s0, 2
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $s0, $s0, 0x70
    addu $s0, $s0, $v0
    jal ChangeTexturePage
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $v0, 0x800
    sw $v0, 0x0($s1)
    sw $fp, 0xC($s1)
    sw $fp, 0x4($s1)
    sw $zero, 0x1C($s1)
    jal AddPrim
     sw $zero, 0x14($s1)
    addu $a0, $s0, $zero
    lhu $v0, 0x8($s1)
    lhu $v1, 0x10($s1)
    lhu $a2, 0xA($s1)
    lhu $a3, 0x12($s1)
    addu $a1, $s2, $zero
    sw $s6, 0x24($s1)
    sw $s5, 0x28($s1)
    sh $zero, 0x32($s1)
    sh $zero, 0x2E($s1)
    sh $v0, 0x34($s1)
    sh $v0, 0x2C($s1)
    sh $v1, 0x38($s1)
    sh $v1, 0x30($s1)
    sh $a2, 0x36($s1)
    jal AddPrim
     sh $a3, 0x3A($s1)
    addu $a0, $s0, $zero
    jal ChangeTexturePage
     ori $a1, $zero, 0x40
    bne $s3, $zero, .L801B1FB8
     ori $v0, $zero, 0xF
    addu $a0, $s4, $zero
    addiu $a1, $s1, 0x3C
    lhu $v0, 0x8($s1)
    lhu $v1, 0xA($s1)
    addiu $s2, $s1, 0x54
    sw $s6, 0x3C($s1)
    sw $s5, 0x40($s1)
    sh $s7, 0x50($s1)
    sh $s7, 0x48($s1)
    sh $zero, 0x4A($s1)
    sh $zero, 0x46($s1)
    sh $v0, 0x4C($s1)
    sh $v0, 0x44($s1)
    sh $v1, 0x52($s1)
    jal AddPrim
     sh $v1, 0x4E($s1)
    addu $a0, $s4, $zero
    lhu $a2, 0x8($s1)
    lhu $a3, 0x18($s1)
    lhu $v0, 0xA($s1)
    lhu $v1, 0x1A($s1)
    addu $a1, $s2, $zero
    sw $s6, 0x54($s1)
    sw $s5, 0x58($s1)
    sh $s7, 0x68($s1)
    sh $s7, 0x60($s1)
    sh $a2, 0x5C($s1)
    j .L801B202C
     sh $a3, 0x64($s1)
.L801B1FB8:
    bne $s3, $v0, .L801B2040
     addu $a0, $s4, $zero
    addiu $a1, $s1, 0x3C
    lhu $v0, 0x10($s1)
    lhu $v1, 0x12($s1)
    addiu $s2, $s1, 0x54
    sw $s6, 0x3C($s1)
    sw $s5, 0x40($s1)
    sh $zero, 0x4C($s1)
    sh $zero, 0x44($s1)
    sh $zero, 0x4A($s1)
    sh $zero, 0x46($s1)
    sh $v0, 0x50($s1)
    sh $v0, 0x48($s1)
    sh $v1, 0x52($s1)
    jal AddPrim
     sh $v1, 0x4E($s1)
    addu $a0, $s4, $zero
    lhu $a2, 0x10($s1)
    lhu $a3, 0x20($s1)
    lhu $v0, 0x12($s1)
    lhu $v1, 0x22($s1)
    addu $a1, $s2, $zero
    sw $s6, 0x54($s1)
    sw $s5, 0x58($s1)
    sh $zero, 0x64($s1)
    sh $zero, 0x5C($s1)
    sh $a2, 0x60($s1)
    sh $a3, 0x68($s1)
.L801B202C:
    sh $v0, 0x62($s1)
    sh $v0, 0x5E($s1)
    sh $v1, 0x6A($s1)
    jal AddPrim
     sh $v1, 0x66($s1)
.L801B2040:
    addiu $s1, $s2, 0x18
.L801B2044:
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x10
    bne $v0, $zero, .L801B1E28
     addiu $v0, $s1, 0x8
    ori $s3, $zero, 0x10
    lui $s6, 0x500
    lui $v0, 0x2A00
    lw $t0, 0x28($sp)
    ori $s5, $zero, 0xA6
    ori $s7, $zero, 0x140
    or $s0, $t0, $v0
    addiu $v0, $s3, 0x1
.L801B2074:
    addu $a3, $v0, $zero
    lui $v1, %hi(gospel_ring_work)
    lw $v1, %lo(gospel_ring_work)($v1)
    sll $a2, $s3, 3
    bgez $v0, .L801B2090
     addu $a0, $a2, $v1
    addiu $a3, $s3, 0x20
.L801B2090:
    sra $a3, $a3, 5
    sll $a3, $a3, 5
    subu $a3, $v0, $a3
    sll $a3, $a3, 3
    addu $a1, $a3, $v1
    addiu $a2, $a2, 0x100
    addu $a2, $a2, $v1
    addiu $a3, $a3, 0x100
    addu $a3, $a3, $v1
    addiu $v0, $s1, 0x8
    sw $v0, 0x10($sp)
    addiu $v0, $s1, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s1, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s1, 0x20
    sw $v0, 0x1C($sp)
    addiu $v0, $v1, 0x234
    sw $v0, 0x20($sp)
    addiu $v0, $v1, 0x238
    jal RotAverage4
     sw $v0, 0x24($sp)
    lui $v1, %hi(gospel_ring_work)
    lw $v1, %lo(gospel_ring_work)($v1)
    nop
    sw $v0, 0x230($v1)
    lw $v0, 0x238($v1)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B2290
     addu $a0, $s4, $zero
    lui $v0, 0x800
    sw $v0, 0x0($s1)
    lui $v0, 0x3A00
    sw $v0, 0xC($s1)
    sw $v0, 0x4($s1)
    lw $t0, 0x28($sp)
    addu $a1, $s1, $zero
    sw $t0, 0x1C($s1)
    jal AddPrim
     sw $t0, 0x14($s1)
    addiu $s2, $s1, 0x24
    addu $a0, $s4, $zero
    lhu $v0, 0x18($s1)
    lhu $v1, 0x20($s1)
    lhu $a2, 0x1A($s1)
    lhu $a3, 0x22($s1)
    addu $a1, $s2, $zero
    sw $s6, 0x24($s1)
    sw $s0, 0x28($s1)
    sh $s5, 0x3A($s1)
    sh $s5, 0x36($s1)
    sh $v0, 0x34($s1)
    sh $v0, 0x2C($s1)
    sh $v1, 0x38($s1)
    sh $v1, 0x30($s1)
    sh $a2, 0x2E($s1)
    jal AddPrim
     sh $a3, 0x32($s1)
    ori $v0, $zero, 0x10
    bne $s3, $v0, .L801B2204
     ori $v0, $zero, 0x1F
    addu $a0, $s4, $zero
    addiu $a1, $s1, 0x3C
    lhu $a2, 0x8($s1)
    lhu $a3, 0x18($s1)
    lhu $v0, 0xA($s1)
    lhu $v1, 0x1A($s1)
    addiu $s2, $s1, 0x54
    sw $s6, 0x3C($s1)
    sw $s0, 0x40($s1)
    sh $zero, 0x4C($s1)
    sh $zero, 0x44($s1)
    sh $a2, 0x48($s1)
    sh $a3, 0x50($s1)
    sh $v0, 0x4A($s1)
    sh $v0, 0x46($s1)
    sh $v1, 0x52($s1)
    jal AddPrim
     sh $v1, 0x4E($s1)
    addu $a0, $s4, $zero
    lhu $v0, 0x18($s1)
    lhu $v1, 0x1A($s1)
    addu $a1, $s2, $zero
    sw $s6, 0x54($s1)
    sw $s0, 0x58($s1)
    sh $zero, 0x64($s1)
    sh $zero, 0x5C($s1)
    sh $s5, 0x6A($s1)
    sh $s5, 0x66($s1)
    sh $v0, 0x68($s1)
    j .L801B2280
     sh $v0, 0x60($s1)
.L801B2204:
    bne $s3, $v0, .L801B228C
     addu $a0, $s4, $zero
    addiu $a1, $s1, 0x3C
    lhu $a2, 0x10($s1)
    lhu $a3, 0x20($s1)
    lhu $v0, 0x12($s1)
    lhu $v1, 0x22($s1)
    addiu $s2, $s1, 0x54
    sw $s6, 0x3C($s1)
    sw $s0, 0x40($s1)
    sh $s7, 0x50($s1)
    sh $s7, 0x48($s1)
    sh $a2, 0x44($s1)
    sh $a3, 0x4C($s1)
    sh $v0, 0x4A($s1)
    sh $v0, 0x46($s1)
    sh $v1, 0x52($s1)
    jal AddPrim
     sh $v1, 0x4E($s1)
    addu $a0, $s4, $zero
    lhu $v0, 0x20($s1)
    lhu $v1, 0x22($s1)
    addu $a1, $s2, $zero
    sw $s6, 0x54($s1)
    sw $s0, 0x58($s1)
    sh $s7, 0x68($s1)
    sh $s7, 0x60($s1)
    sh $s5, 0x6A($s1)
    sh $s5, 0x66($s1)
    sh $v0, 0x64($s1)
    sh $v0, 0x5C($s1)
.L801B2280:
    sh $v1, 0x62($s1)
    jal AddPrim
     sh $v1, 0x5E($s1)
.L801B228C:
    addiu $s1, $s2, 0x18
.L801B2290:
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x20
    bne $v0, $zero, .L801B2074
     addiu $v0, $s3, 0x1
    addu $a0, $s4, $zero
    jal ChangeTexturePage
     ori $a1, $zero, 0x40
    lui $at, %hi(gospel_packet_pointer)
    sw $s1, %lo(gospel_packet_pointer)($at)
    lw $ra, 0x54($sp)
    lw $fp, 0x50($sp)
    lw $s7, 0x4C($sp)
    lw $s6, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_gospel 801B22E8 RunGreatGospelUnusedLight
# WHAT IT DOES: Runs the darkness round the ring.
# HOW: It gets stronger for 25 frames, stays black for 10, and then the ring opens for 30 until nothing of the darkness is seen.
# Entry: nothing. Exit: the packet pointer moves on.
.section .text.RunGreatGospelUnusedLight, "ax", @progbits
.globl RunGreatGospelUnusedLight
RunGreatGospelUnusedLight:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x19
    beq $v0, $zero, .L801B2360
     lui $v0, 0x51EB
    ori $v0, $v0, 0x851F
    sll $v1, $v1, 12
    mult $v1, $v0
    ori $a1, $zero, 0xA00
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v1, $v0, $v1
    sll $v0, $v1, 8
    subu $v0, $v0, $v1
    sra $a0, $v0, 12
    sll $v0, $a0, 8
    or $v0, $a0, $v0
    sll $v1, $a0, 16
    j .L801B23D8
     or $a0, $v0, $v1
.L801B2360:
    addiu $v1, $v1, -0x19
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B237C
     lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    j .L801B23D8
     ori $a1, $zero, 0xA00
.L801B237C:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0x1E
    beq $v0, $zero, .L801B23CC
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v1, $v0, $v1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 9
    sra $v0, $v0, 12
    j .L801B23D8
     addiu $a1, $v0, 0xA00
.L801B23CC:
    addiu $v0, $zero, -0x1
    j .L801B2404
     sh $v0, 0x0($s0)
.L801B23D8:
    jal DrawGreatGospelDarkRing
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2404
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B2404:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
