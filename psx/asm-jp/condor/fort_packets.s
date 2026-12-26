# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800B18E0 SetupFortPackets
# WHAT IT DOES: Sets up the packets of one of the two buffers.
# HOW: The map, the models of all units, the shaded models, the sprites of the panels, the explosions, the back of the
#      ring, the shade behind the list, the line the player cannot cross and the four marks on the ground, in this
#      order. It also takes all units, explosions and damage numbers away.
# Entry: the buffer, a texture page and a palette that are not used, and which half of the models belongs to it.
# Exit: nothing.
.section .text.SetupFortPackets, "ax", @progbits
.globl SetupFortPackets
SetupFortPackets:
    addiu $sp, $sp, -0x50
    sw $s3, 0x34($sp)
    addu $s3, $a0, $zero
    ori $a0, $zero, 0x1
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x140
    sh $a3, 0x18($sp)
    ori $v0, $zero, 0x60
    sw $ra, 0x4C($sp)
    sw $fp, 0x48($sp)
    sw $s7, 0x44($sp)
    sw $s6, 0x40($sp)
    sw $s5, 0x3C($sp)
    sw $s4, 0x38($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    lui $at, %hi(fort_view_x)
    sh $v0, %lo(fort_view_x)($at)
    lui $at, %hi(fort_view_y)
    sh $zero, %lo(fort_view_y)($at)
    lui $at, %hi(fort_brightness)
    sh $zero, %lo(fort_brightness)($at)
    jal GetTPage
     addu $a3, $zero, $zero
    addiu $a0, $s3, 0x6590
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    andi $a3, $v0, 0xFFFF
    jal SetDrawMode
     sw $zero, 0x10($sp)
    ori $a0, $zero, 0x1
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1C0
    jal GetTPage
     addu $a3, $zero, $zero
    addiu $a0, $s3, 0x659C
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    andi $a3, $v0, 0xFFFF
    jal SetDrawMode
     sw $zero, 0x10($sp)
    ori $a0, $zero, 0x1
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x140
    jal GetTPage
     ori $a3, $zero, 0x100
    addiu $a0, $s3, 0x65A8
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    andi $a3, $v0, 0xFFFF
    jal SetDrawMode
     sw $zero, 0x10($sp)
    ori $a0, $zero, 0x1
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1C0
    jal GetTPage
     ori $a3, $zero, 0x100
    addiu $a0, $s3, 0x65B4
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    andi $a3, $v0, 0xFFFF
    jal SetDrawMode
     sw $zero, 0x10($sp)
    ori $a0, $zero, 0x1
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x240
    jal GetTPage
     addu $a3, $zero, $zero
    addiu $a0, $s3, 0x65C0
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    andi $a3, $v0, 0xFFFF
    jal SetDrawMode
     sw $zero, 0x10($sp)
    ori $a0, $zero, 0x1
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x2C0
    jal GetTPage
     addu $a3, $zero, $zero
    addiu $a0, $s3, 0x65CC
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    andi $a3, $v0, 0xFFFF
    jal SetDrawMode
     sw $zero, 0x10($sp)
    ori $a0, $zero, 0x1
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x240
    jal GetTPage
     ori $a3, $zero, 0x100
    addiu $a0, $s3, 0x65D8
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    andi $a3, $v0, 0xFFFF
    jal SetDrawMode
     sw $zero, 0x10($sp)
    ori $a0, $zero, 0x1
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x2C0
    jal GetTPage
     ori $a3, $zero, 0x100
    addiu $a0, $s3, 0x65E4
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    andi $a3, $v0, 0xFFFF
    jal SetDrawMode
     sw $zero, 0x10($sp)
    addiu $s1, $s3, 0x5330
    addu $s5, $zero, $zero
    addu $s2, $zero, $zero
.L800B1A9C:
    addiu $s0, $s1, 0x6
.L800B1AA0:
    jal SetSprt16
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    jal SetSemiTrans
     addu $a1, $zero, $zero
    addu $a0, $zero, $zero
    jal GetClut
     ori $a1, $zero, 0x1F0
    sh $v0, 0x8($s0)
    sb $zero, 0x6($s0)
    sb $zero, 0x7($s0)
    sb $zero, -0x2($s0)
    sb $zero, -0x1($s0)
    sb $zero, 0x0($s0)
    addiu $s0, $s0, 0x10
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x15
    bne $v0, $zero, .L800B1AA0
     addiu $s1, $s1, 0x10
    addiu $s5, $s5, 0x1
    slti $v0, $s5, 0xE
    bne $v0, $zero, .L800B1A9C
     addu $s2, $zero, $zero
    lui $s7, %hi(fort_units)
    addiu $s7, $s7, %lo(fort_units)
    addu $s5, $zero, $zero
    lhu $t1, 0x18($sp)
    addu $s6, $zero, $zero
    sll $v0, $t1, 16
    sra $fp, $v0, 16
    sll $t1, $fp, 3
    sw $t1, 0x20($sp)
.L800B1B20:
    lui $v0, %hi(D_800C0994)
    addiu $v0, $v0, %lo(D_800C0994)
    addu $s1, $s6, $v0
    lw $t1, 0x20($sp)
    addu $s2, $zero, $zero
    subu $v0, $t1, $fp
    sll $s4, $v0, 2
.L800B1B3C:
    addu $s0, $s1, $s4
    jal SetPolyG3
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    jal SetSemiTrans
     addu $a1, $zero, $zero
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x34
    bne $v0, $zero, .L800B1B3C
     addiu $s1, $s1, 0x50
    sh $zero, 0x0($s7)
    addiu $s7, $s7, 0x78
    addiu $s5, $s5, 0x1
    slti $v0, $s5, 0x46
    bne $v0, $zero, .L800B1B20
     addiu $s6, $s6, 0x1044
    addu $s5, $zero, $zero
    lhu $t1, 0x18($sp)
    addu $s4, $zero, $zero
    sll $v0, $t1, 16
    sra $s7, $v0, 16
    sll $fp, $s7, 2
.L800B1B94:
    lui $v0, %hi(D_80107C2C)
    addiu $v0, $v0, %lo(D_80107C2C)
    addu $s1, $s4, $v0
    addu $s2, $zero, $zero
    addu $v0, $fp, $s7
    sll $s6, $v0, 3
.L800B1BAC:
    addu $s0, $s1, $s6
    jal SetPolyGT3
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x340
    addu $a3, $zero, $zero
    ori $v0, $zero, 0x20
    sb $v0, 0x24($s0)
    sb $v0, 0x18($s0)
    sb $v0, 0xC($s0)
    ori $v0, $zero, 0x10
    sb $v0, 0x25($s0)
    sb $v0, 0x19($s0)
    jal GetTPage
     sb $v0, 0xD($s0)
    ori $a0, $zero, 0x340
    ori $a1, $zero, 0xF1
    jal GetClut
     sh $v0, 0x1A($s0)
    addiu $s2, $s2, 0x1
    sh $v0, 0xE($s0)
    slti $v0, $s2, 0x34
    bne $v0, $zero, .L800B1BAC
     addiu $s1, $s1, 0x68
    addiu $s5, $s5, 0x1
    slti $v0, $s5, 0x3
    bne $v0, $zero, .L800B1B94
     addiu $s4, $s4, 0x1524
    addiu $s1, $s3, 0x4070
    addu $s2, $zero, $zero
    ori $s4, $zero, 0xFF
    addiu $s0, $s3, 0x4076
.L800B1C3C:
    jal SetSprt16
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    jal SetShadeTex
     ori $a1, $zero, 0x1
    sb $s4, -0x2($s0)
    sb $s4, -0x1($s0)
    sb $s4, 0x0($s0)
    addiu $s0, $s0, 0x10
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x12C
    bne $v0, $zero, .L800B1C3C
     addiu $s1, $s1, 0x10
    addiu $s1, $s3, 0x6834
    addu $s2, $zero, $zero
    ori $s5, $zero, 0x80
    ori $s7, $zero, 0x3F
    ori $s6, $zero, 0x20
    lui $s4, %hi(D_8011CB45)
    addiu $s4, $s4, %lo(D_8011CB45)
    addiu $s0, $s3, 0x6859
.L800B1C90:
    addu $a0, $s1, $zero
    ori $v0, $zero, 0xFF
    sb $v0, -0x1($s4)
    jal SetPolyFT4
     sb $zero, 0x0($s4)
    addu $a0, $s1, $zero
    jal SetShadeTex
     addu $a1, $zero, $zero
    addu $a0, $s1, $zero
    jal SetSemiTrans
     addu $a1, $zero, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x340
    addu $a3, $zero, $zero
    sb $s5, -0x21($s0)
    sb $s5, -0x20($s0)
    jal GetTPage
     sb $s5, -0x1F($s0)
    ori $a0, $zero, 0x340
    ori $a1, $zero, 0xF1
    jal GetClut
     sh $v0, -0xF($s0)
    sh $v0, -0x17($s0)
    sb $zero, -0x19($s0)
    sb $zero, -0x18($s0)
    sb $s7, -0x11($s0)
    sb $zero, -0x10($s0)
    sb $zero, -0x9($s0)
    sb $s6, -0x8($s0)
    sb $s7, -0x1($s0)
    sb $s6, 0x0($s0)
    addiu $s0, $s0, 0x28
    addiu $s1, $s1, 0x28
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x8
    bne $v0, $zero, .L800B1C90
     addiu $s4, $s4, 0x10
    addiu $s1, $s3, 0x6974
    jal SetPolyFT4
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    jal SetShadeTex
     addu $a1, $zero, $zero
    addu $a0, $s1, $zero
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x380
    addu $a3, $zero, $zero
    ori $v0, $zero, 0x80
    sb $v0, 0x6978($s3)
    sb $v0, 0x6979($s3)
    jal GetTPage
     sb $v0, 0x697A($s3)
    ori $a0, $zero, 0x380
    ori $a1, $zero, 0xF2
    jal GetClut
     sh $v0, 0x698A($s3)
    lhu $t1, 0x18($sp)
    addiu $s1, $s3, 0x6788
    sll $v1, $t1, 16
    sra $v1, $v1, 16
    sll $s0, $v1, 1
    addu $s0, $s0, $v1
    sll $s0, $s0, 3
    addiu $s0, $s0, 0xC
    addu $s0, $s1, $s0
    addu $a0, $s0, $zero
    sh $v0, 0x6982($s3)
    ori $v0, $zero, 0x30
    ori $v1, $zero, 0x5F
    sb $v0, 0x6981($s3)
    sb $v0, 0x6989($s3)
    ori $v0, $zero, 0x70
    sb $zero, 0x6980($s3)
    sb $v1, 0x6988($s3)
    sb $zero, 0x6990($s3)
    sb $v0, 0x6991($s3)
    sb $v1, 0x6998($s3)
    jal SetPolyF4
     sb $v0, 0x6999($s3)
    addu $a0, $s0, $zero
    jal SetShadeTex
     addu $a1, $zero, $zero
    addu $a0, $s0, $zero
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x2
    ori $a2, $zero, 0x350
    ori $a3, $zero, 0x10
    ori $v0, $zero, 0x40
    addiu $v1, $zero, -0x20
    sb $v0, 0x4($s0)
    sb $v0, 0x5($s0)
    sb $v0, 0x6($s0)
    addiu $v0, $zero, -0x8
    sh $v0, 0x67C6($s3)
    sh $v0, 0x67CE($s3)
    lui $v0, %hi(fort_camera_distance)
    lhu $v0, %lo(fort_camera_distance)($v0)
    ori $t0, $zero, 0x20
    sh $v1, 0x67C4($s3)
    sh $v1, 0x67D4($s3)
    ori $v1, $zero, 0x8
    sh $t0, 0x67CC($s3)
    sh $v1, 0x67D6($s3)
    sh $t0, 0x67DC($s3)
    sh $v1, 0x67DE($s3)
    sh $v0, 0x67C8($s3)
    sh $v0, 0x67D0($s3)
    sh $v0, 0x67D8($s3)
    jal GetTPage
     sh $v0, 0x67E0($s3)
    addu $a0, $s1, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    andi $a3, $v0, 0xFFFF
    jal SetDrawMode
     sw $zero, 0x10($sp)
    ori $v0, $zero, 0x78
.L800B1E7C:
    lui $at, %hi(damage_numbers)
    addiu $at, $at, %lo(damage_numbers)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $v0, $v0, -0x8
    bgez $v0, .L800B1E7C
     addiu $s0, $s3, 0x699C
    jal SetLineF2
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    jal SetShadeTex
     addu $a1, $zero, $zero
    addu $a0, $s0, $zero
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    addu $s2, $zero, $zero
    ori $s6, $zero, 0xC0
    ori $s5, $zero, 0x60
    ori $s1, $zero, 0x10
    ori $s4, $zero, 0x67E4
    ori $v0, $zero, 0x200
    sb $zero, 0x69A0($s3)
    sb $zero, 0x69A1($s3)
    sb $zero, 0x69A2($s3)
    sh $zero, 0x69A4($s3)
    sh $v0, 0x69A8($s3)
    sh $v0, 0x69AA($s3)
    sh $v0, 0x69A6($s3)
.L800B1EEC:
    addu $s0, $s3, $s4
    jal SetPolyF3
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    jal SetShadeTex
     addu $a1, $zero, $zero
    addu $a0, $s0, $zero
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    ori $v0, $zero, 0x1
    beq $s2, $v0, .L800B1F60
     slti $v0, $s2, 0x2
    beq $v0, $zero, .L800B1F34
     nop
    beq $s2, $zero, .L800B1F50
     nop
    j .L800B1F90
     addiu $s2, $s2, 0x1
.L800B1F34:
    ori $v0, $zero, 0x2
    beq $s2, $v0, .L800B1F70
     ori $v0, $zero, 0x3
    beq $s2, $v0, .L800B1F80
     nop
    j .L800B1F90
     addiu $s2, $s2, 0x1
.L800B1F50:
    sb $s6, 0x67E8($s3)
    sb $s6, 0x67E9($s3)
    j .L800B1F8C
     sb $s6, 0x67EA($s3)
.L800B1F60:
    sb $s5, 0x67FC($s3)
    sb $s1, 0x67FD($s3)
    j .L800B1F8C
     sb $s1, 0x67FE($s3)
.L800B1F70:
    sb $s1, 0x6810($s3)
    sb $s5, 0x6811($s3)
    j .L800B1F8C
     sb $s1, 0x6812($s3)
.L800B1F80:
    sb $s1, 0x6824($s3)
    sb $s5, 0x6825($s3)
    sb $s5, 0x6826($s3)
.L800B1F8C:
    addiu $s2, $s2, 0x1
.L800B1F90:
    slti $v0, $s2, 0x4
    bne $v0, $zero, .L800B1EEC
     addiu $s4, $s4, 0x14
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
