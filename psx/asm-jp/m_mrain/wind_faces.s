# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_mrain 801B0494 MapMeteorainWindFaces
# WHAT IT DOES: Lays the texture once round the model of the wind.
# HOW: Works out at which angle round the middle each face stands, sorts the faces by it, and gives them strips of the texture from right to left
#      in that order. The strips share the 256 dots of the width; the last ones get one more where they do not divide evenly. All go
#      from line 255 up to line 128.
# Entry: the work area, the model's corners, the list of faces with its count. Exit: the first face; the faces' texture places are set.
.section .text.MapMeteorainWindFaces, "ax", @progbits
.globl MapMeteorainWindFaces
MapMeteorainWindFaces:
    addiu $sp, $sp, -0x48
    sw $s2, 0x28($sp)
    addu $s2, $a0, $zero
    sw $s4, 0x30($sp)
    addu $s4, $a1, $zero
    sw $fp, 0x40($sp)
    addu $fp, $a2, $zero
    sw $s5, 0x34($sp)
    addiu $s5, $fp, 0x4
    addiu $v0, $zero, -0x1000
    sw $ra, 0x44($sp)
    sw $s7, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s3, 0x2C($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sw $zero, 0x9C($s2)
    sw $zero, 0xA0($s2)
    sw $v0, 0xA4($s2)
    lw $s7, 0x0($fp)
    nop
    blez $s7, .L801B062C
     addu $s1, $zero, $zero
    addiu $s6, $s2, 0xAC
    addiu $s0, $fp, 0xC
    addu $s3, $zero, $zero
.L801B04FC:
    lhu $v0, 0x0($s5)
    nop
    addu $a0, $s4, $v0
    lh $t4, 0x0($a0)
    lh $t5, 0x2($a0)
    lhu $v0, -0x6($s0)
    lh $t3, 0x4($a0)
    addu $a0, $s4, $v0
    lh $t1, 0x0($a0)
    lh $t2, 0x2($a0)
    lhu $v0, -0x4($s0)
    lh $t0, 0x4($a0)
    addu $a0, $s4, $v0
    addu $t4, $t4, $t1
    addu $t5, $t5, $t2
    addu $t3, $t3, $t0
    lh $a2, 0x0($a0)
    lh $a3, 0x2($a0)
    lhu $v0, -0x2($s0)
    lh $a1, 0x4($a0)
    addu $a0, $s4, $v0
    addu $t4, $t4, $a2
    addu $t5, $t5, $a3
    lh $v0, 0x0($a0)
    lh $v1, 0x2($a0)
    lh $a0, 0x4($a0)
    addu $t3, $t3, $a1
    sb $zero, 0x8($s0)
    sb $zero, 0x6($s0)
    sb $zero, 0x4($s0)
    sb $zero, 0x0($s0)
    addu $t4, $t4, $v0
    addu $t5, $t5, $v1
    addu $t3, $t3, $a0
    bgez $t4, .L801B0590
     addu $v0, $t4, $zero
    addiu $v0, $t4, 0x3
.L801B0590:
    sra $t4, $v0, 2
    bgez $t3, .L801B05A0
     addu $v0, $t3, $zero
    addiu $v0, $t3, 0x3
.L801B05A0:
    sra $t3, $v0, 2
    addu $a0, $s6, $zero
    addu $a1, $s6, $zero
    sw $t4, 0xAC($s2)
    sw $zero, 0xB0($s2)
    jal func_80039EC4
     sw $t3, 0xB4($s2)
    addiu $a0, $s2, 0x9C
    addu $a1, $s6, $zero
    jal AngleBetweenVectors
     addiu $a2, $s2, 0xBC
    lw $v1, 0xC0($s2)
    nop
    blez $v1, .L801B05E4
     addu $t0, $v0, $zero
    ori $v0, $zero, 0x1000
    subu $t0, $v0, $t0
.L801B05E4:
    lui $at, %hi(meteorain_wind_face_order)
    addiu $at, $at, %lo(meteorain_wind_face_order)
    addu $at, $at, $s3
    sh $t0, 0x0($at)
    lui $at, %hi(D_801EFC3A)
    addiu $at, $at, %lo(D_801EFC3A)
    addu $at, $at, $s3
    sb $s1, 0x0($at)
    lui $at, %hi(D_801EFC3B)
    addiu $at, $at, %lo(D_801EFC3B)
    addu $at, $at, $s3
    sb $zero, 0x0($at)
    addiu $s3, $s3, 0x4
    addiu $s1, $s1, 0x1
    addiu $s0, $s0, 0x14
    slt $v0, $s1, $s7
    bne $v0, $zero, .L801B04FC
     addiu $s5, $s5, 0x14
.L801B062C:
    addu $t0, $s7, $zero
    addiu $v0, $t0, -0x1
    blez $v0, .L801B06CC
     addu $s1, $zero, $zero
    lui $t2, %hi(meteorain_wind_face_order)
    addiu $t2, $t2, %lo(meteorain_wind_face_order)
    addu $t4, $t2, $zero
.L801B0648:
    addiu $a3, $s1, 0x1
    slt $v0, $a3, $t0
    beq $v0, $zero, .L801B06B8
     sll $v0, $a3, 2
    sll $t3, $s1, 2
    addu $t1, $t2, $zero
    addu $a1, $v0, $t4
    addu $a2, $v0, $zero
.L801B0668:
    lui $at, %hi(meteorain_wind_face_order)
    addiu $at, $at, %lo(meteorain_wind_face_order)
    addu $at, $at, $t3
    lh $v1, 0x0($at)
    lui $at, %hi(meteorain_wind_face_order)
    addiu $at, $at, %lo(meteorain_wind_face_order)
    addu $at, $at, $a2
    lh $v0, 0x0($at)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B06A8
     addiu $a2, $a2, 0x4
    lw $v0, 0x0($a1)
    lw $a0, 0x0($t1)
    sw $v0, 0x0($t1)
    sw $a0, 0x0($a1)
.L801B06A8:
    addiu $a3, $a3, 0x1
    slt $v0, $a3, $t0
    bne $v0, $zero, .L801B0668
     addiu $a1, $a1, 0x4
.L801B06B8:
    addiu $s1, $s1, 0x1
    addiu $v0, $t0, -0x1
    slt $v0, $s1, $v0
    bne $v0, $zero, .L801B0648
     addiu $t2, $t2, 0x4
.L801B06CC:
    ori $a3, $zero, 0xFF
    ori $v0, $zero, 0x100
    div $zero, $v0, $t0
    bne $t0, $zero, .L801B06E4
     nop
    break 7
.L801B06E4:
    addiu $at, $zero, -0x1
    bne $t0, $at, .L801B06FC
     lui $at, 0x8000
    bne $v0, $at, .L801B06FC
     nop
    break 6
.L801B06FC:
    mfhi $v1
    blez $t0, .L801B0804
     addiu $s5, $fp, 0x4
    ori $a2, $zero, 0x100
    ori $t2, $zero, 0xFF
    ori $t1, $zero, 0x80
    addu $a1, $zero, $zero
    subu $v0, $t0, $v1
    sll $t4, $v0, 2
    sll $t3, $t0, 2
.L801B0724:
    lui $at, %hi(D_801EFC3A)
    addiu $at, $at, %lo(D_801EFC3A)
    addu $at, $at, $a1
    lbu $t5, 0x0($at)
    slt $v0, $a1, $t4
    beq $v0, $zero, .L801B0774
     nop
    div $zero, $a2, $t0
    bne $t0, $zero, .L801B0750
     nop
    break 7
.L801B0750:
    addiu $at, $zero, -0x1
    bne $t0, $at, .L801B0768
     lui $at, 0x8000
    bne $a2, $at, .L801B0768
     nop
    break 6
.L801B0768:
    mflo $v0
    j .L801B07B8
     subu $a0, $a3, $v0
.L801B0774:
    div $zero, $a2, $t0
    bne $t0, $zero, .L801B0784
     nop
    break 7
.L801B0784:
    addiu $at, $zero, -0x1
    bne $t0, $at, .L801B079C
     lui $at, 0x8000
    bne $a2, $at, .L801B079C
     nop
    break 6
.L801B079C:
    mflo $v0
    nop
    subu $v0, $a3, $v0
    addiu $a0, $v0, -0x1
    bgez $a0, .L801B07BC
     addu $v1, $a3, $zero
    addu $a0, $zero, $zero
.L801B07B8:
    addu $v1, $a3, $zero
.L801B07BC:
    addu $a3, $a0, $zero
    addiu $a1, $a1, 0x4
    sll $v0, $t5, 2
    addu $v0, $v0, $t5
    sll $v0, $v0, 2
    addu $v0, $v0, $s5
    sb $v1, 0xC($v0)
    sb $v1, 0x8($v0)
    addu $v1, $a3, $zero
    sb $v1, 0x10($v0)
    sb $v1, 0xE($v0)
    sb $t2, 0xF($v0)
    sb $t2, 0x9($v0)
    sb $t1, 0x11($v0)
    sb $t1, 0xD($v0)
    slt $v0, $a1, $t3
    bne $v0, $zero, .L801B0724
     nop
.L801B0804:
    addu $v0, $s5, $zero
    lw $ra, 0x44($sp)
    lw $fp, 0x40($sp)
    lw $s7, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine m_mrain 801B083C PrepareMeteorainWind
# WHAT IT DOES: Gets the model of the wind ready.
# HOW: Finds the list of faces behind the corners and has the texture laid round them. The stack stands at the end of the fast RAM meanwhile.
# Entry: the work area with the model in it. Exit: the work area's result, which nothing here sets.
.section .text.PrepareMeteorainWind, "ax", @progbits
.globl PrepareMeteorainWind
PrepareMeteorainWind:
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
    jal MapMeteorainWindFaces
     addiu $a2, $a2, 0x4
    addiu $sp, $sp, 0x4
    lw $sp, 0x0($sp)
    lw $v0, 0xC($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
