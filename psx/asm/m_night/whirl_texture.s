# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_night 801B048C MapNightmareWindFaces
# WHAT IT DOES: Lays the texture once round each of the two rings of faces that make up the model of the whirl.
# HOW: Works out at which angle round the middle each face stands and puts it into the list of the upper or of the lower ring. Both lists are
#      sorted by the angle; then the faces get strips of the texture from right to left in that order, the two rings the other way round from each
#      other. The strips share the 256 dots of the width; the last ones get one more where they do not divide evenly. The upper ring gets lines
#      128 to 192, the lower one 192 to 255.
# Entry: the working memory, the model's points, the list of faces with its count. Exit: the first face; the faces' texture places are set.
.section .text.MapNightmareWindFaces, "ax", @progbits
.globl MapNightmareWindFaces
MapNightmareWindFaces:
    addiu $sp, $sp, -0x58
    sw $s3, 0x3C($sp)
    addu $s3, $a0, $zero
    sw $s6, 0x48($sp)
    addu $s6, $a1, $zero
    sw $s7, 0x4C($sp)
    addiu $s7, $a2, 0x4
    addiu $v0, $zero, -0x1000
    sw $ra, 0x54($sp)
    sw $fp, 0x50($sp)
    sw $s5, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    sw $a2, 0x10($sp)
    sw $zero, 0x9C($s3)
    sw $zero, 0xA0($s3)
    sw $v0, 0xA4($s3)
    lw $t8, 0x0($a2)
    addu $s2, $zero, $zero
    blez $t8, .L801B0684
     sw $t8, 0x18($sp)
    addiu $fp, $s3, 0xAC
    addiu $s1, $a2, 0xC
    addu $s5, $zero, $zero
    addu $s4, $zero, $zero
.L801B04F8:
    lhu $v0, 0x0($s7)
    nop
    addu $a0, $s6, $v0
    lh $t4, 0x0($a0)
    lh $s0, 0x2($a0)
    lhu $v0, -0x6($s1)
    lh $t3, 0x4($a0)
    addu $a0, $s6, $v0
    lh $t1, 0x0($a0)
    lh $t2, 0x2($a0)
    lhu $v0, -0x4($s1)
    lh $t0, 0x4($a0)
    addu $a0, $s6, $v0
    addu $t4, $t4, $t1
    addu $s0, $s0, $t2
    addu $t3, $t3, $t0
    lh $a2, 0x0($a0)
    lh $a3, 0x2($a0)
    lhu $v0, -0x2($s1)
    lh $a1, 0x4($a0)
    addu $a0, $s6, $v0
    addu $t4, $t4, $a2
    addu $s0, $s0, $a3
    lh $v0, 0x0($a0)
    lh $v1, 0x2($a0)
    lh $a0, 0x4($a0)
    addu $t3, $t3, $a1
    sb $zero, 0x8($s1)
    sb $zero, 0x6($s1)
    sb $zero, 0x4($s1)
    sb $zero, 0x0($s1)
    addu $t4, $t4, $v0
    addu $s0, $s0, $v1
    addu $t3, $t3, $a0
    bgez $t4, .L801B058C
     addu $v0, $t4, $zero
    addiu $v0, $t4, 0x3
.L801B058C:
    sra $t4, $v0, 2
    bgez $s0, .L801B059C
     addu $v0, $s0, $zero
    addiu $v0, $s0, 0x3
.L801B059C:
    sra $s0, $v0, 2
    bgez $t3, .L801B05AC
     addu $v0, $t3, $zero
    addiu $v0, $t3, 0x3
.L801B05AC:
    sra $t3, $v0, 2
    addu $a0, $fp, $zero
    addu $a1, $fp, $zero
    sw $t4, 0xAC($s3)
    sw $zero, 0xB0($s3)
    jal func_8003A08C
     sw $t3, 0xB4($s3)
    addiu $a0, $s3, 0x9C
    addu $a1, $fp, $zero
    jal AngleBetweenVectors
     addiu $a2, $s3, 0xBC
    lw $v1, 0xC0($s3)
    nop
    blez $v1, .L801B05F0
     addu $a3, $v0, $zero
    ori $v0, $zero, 0x1000
    subu $a3, $v0, $a3
.L801B05F0:
    slti $v0, $s0, -0x22B
    beq $v0, $zero, .L801B0634
     ori $v0, $zero, 0x1
    lui $at, %hi(nightmare_upper_faces)
    addiu $at, $at, %lo(nightmare_upper_faces)
    addu $at, $at, $s4
    sh $a3, 0x0($at)
    lui $at, %hi(D_801DC736)
    addiu $at, $at, %lo(D_801DC736)
    addu $at, $at, $s4
    sb $s2, 0x0($at)
    lui $at, %hi(D_801DC737)
    addiu $at, $at, %lo(D_801DC737)
    addu $at, $at, $s4
    sb $v0, 0x0($at)
    j .L801B0668
     addiu $s4, $s4, 0x4
.L801B0634:
    lui $at, %hi(nightmare_lower_faces)
    addiu $at, $at, %lo(nightmare_lower_faces)
    addu $at, $at, $s5
    sh $a3, 0x0($at)
    lui $at, %hi(D_801DC796)
    addiu $at, $at, %lo(D_801DC796)
    addu $at, $at, $s5
    sb $s2, 0x0($at)
    lui $at, %hi(D_801DC797)
    addiu $at, $at, %lo(D_801DC797)
    addu $at, $at, $s5
    sb $zero, 0x0($at)
    addiu $s5, $s5, 0x4
.L801B0668:
    addiu $s2, $s2, 0x1
    addiu $s1, $s1, 0x14
    lw $t8, 0x18($sp)
    nop
    slt $v0, $s2, $t8
    bne $v0, $zero, .L801B04F8
     addiu $s7, $s7, 0x14
.L801B0684:
    lw $t8, 0x18($sp)
    nop
    srl $v0, $t8, 31
    addu $v0, $t8, $v0
    sra $a3, $v0, 1
    addiu $v0, $a3, -0x1
    blez $v0, .L801B0790
     addu $s2, $zero, $zero
    lui $t4, %hi(nightmare_lower_faces)
    addiu $t4, $t4, %lo(nightmare_lower_faces)
    addu $t7, $t4, $zero
    lui $t6, %hi(nightmare_upper_faces)
    addiu $t6, $t6, %lo(nightmare_upper_faces)
    addu $t5, $t6, $zero
.L801B06BC:
    addiu $t0, $s2, 0x1
    slt $v0, $t0, $a3
    beq $v0, $zero, .L801B0778
     sll $v0, $t0, 2
    sll $t3, $s2, 2
    addu $t2, $t5, $zero
    addu $t1, $t4, $zero
    addu $a2, $v0, $t7
    addu $a1, $v0, $t6
    addu $a0, $v0, $zero
.L801B06E4:
    lui $at, %hi(nightmare_upper_faces)
    addiu $at, $at, %lo(nightmare_upper_faces)
    addu $at, $at, $t3
    lh $v1, 0x0($at)
    lui $at, %hi(nightmare_upper_faces)
    addiu $at, $at, %lo(nightmare_upper_faces)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B0724
     nop
    lw $v0, 0x0($a1)
    lw $v1, 0x0($t2)
    sw $v0, 0x0($t2)
    sw $v1, 0x0($a1)
.L801B0724:
    lui $at, %hi(nightmare_lower_faces)
    addiu $at, $at, %lo(nightmare_lower_faces)
    addu $at, $at, $t3
    lh $v1, 0x0($at)
    lui $at, %hi(nightmare_lower_faces)
    addiu $at, $at, %lo(nightmare_lower_faces)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B0764
     addiu $a1, $a1, 0x4
    lw $v0, 0x0($a2)
    lw $v1, 0x0($t1)
    sw $v0, 0x0($t1)
    sw $v1, 0x0($a2)
.L801B0764:
    addiu $a2, $a2, 0x4
    addiu $t0, $t0, 0x1
    slt $v0, $t0, $a3
    bne $v0, $zero, .L801B06E4
     addiu $a0, $a0, 0x4
.L801B0778:
    addiu $t4, $t4, 0x4
    addiu $s2, $s2, 0x1
    addiu $v0, $a3, -0x1
    slt $v0, $s2, $v0
    bne $v0, $zero, .L801B06BC
     addiu $t5, $t5, 0x4
.L801B0790:
    ori $t0, $zero, 0xFF
    lw $t8, 0x10($sp)
    ori $v0, $zero, 0x100
    div $zero, $v0, $a3
    bne $a3, $zero, .L801B07AC
     nop
    break 7
.L801B07AC:
    addiu $at, $zero, -0x1
    bne $a3, $at, .L801B07C4
     lui $at, 0x8000
    bne $v0, $at, .L801B07C4
     nop
    break 6
.L801B07C4:
    mfhi $v1
    blez $a3, .L801B0910
     addiu $s7, $t8, 0x4
    ori $t1, $zero, 0x100
    ori $a2, $zero, 0xC0
    ori $t3, $zero, 0x80
    ori $t2, $zero, 0xFF
    addu $a1, $zero, $zero
    subu $v0, $a3, $v1
    sll $t6, $v0, 2
    sll $t5, $a3, 2
    slt $v0, $a1, $t6
.L801B07F4:
    lui $at, %hi(D_801DC736)
    addiu $at, $at, %lo(D_801DC736)
    addu $at, $at, $a1
    lbu $t4, 0x0($at)
    lui $at, %hi(D_801DC796)
    addiu $at, $at, %lo(D_801DC796)
    addu $at, $at, $a1
    lbu $s0, 0x0($at)
    beq $v0, $zero, .L801B0850
     nop
    div $zero, $t1, $a3
    bne $a3, $zero, .L801B082C
     nop
    break 7
.L801B082C:
    addiu $at, $zero, -0x1
    bne $a3, $at, .L801B0844
     lui $at, 0x8000
    bne $t1, $at, .L801B0844
     nop
    break 6
.L801B0844:
    mflo $v0
    j .L801B0894
     subu $v1, $t0, $v0
.L801B0850:
    div $zero, $t1, $a3
    bne $a3, $zero, .L801B0860
     nop
    break 7
.L801B0860:
    addiu $at, $zero, -0x1
    bne $a3, $at, .L801B0878
     lui $at, 0x8000
    bne $t1, $at, .L801B0878
     nop
    break 6
.L801B0878:
    mflo $v0
    nop
    subu $v0, $t0, $v0
    addiu $v1, $v0, -0x1
    bgez $v1, .L801B0898
     addu $a0, $t0, $zero
    addu $v1, $zero, $zero
.L801B0894:
    addu $a0, $t0, $zero
.L801B0898:
    addu $t0, $v1, $zero
    addiu $a1, $a1, 0x4
    sll $v0, $t4, 2
    addu $v0, $v0, $t4
    sll $v0, $v0, 2
    addu $v0, $v0, $s7
    addu $v1, $t0, $zero
    sb $v1, 0xE($v0)
    sb $v1, 0x8($v0)
    sb $a0, 0x10($v0)
    sb $a0, 0xC($v0)
    sb $a2, 0xD($v0)
    sb $a2, 0x9($v0)
    sb $t3, 0x11($v0)
    sb $t3, 0xF($v0)
    sll $v0, $s0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s7
    sb $a0, 0xE($v0)
    sb $a0, 0x8($v0)
    sb $v1, 0x10($v0)
    sb $v1, 0xC($v0)
    sb $a2, 0xD($v0)
    sb $a2, 0x9($v0)
    sb $t2, 0x11($v0)
    sb $t2, 0xF($v0)
    slt $v0, $a1, $t5
    bne $v0, $zero, .L801B07F4
     slt $v0, $a1, $t6
.L801B0910:
    addu $v0, $s7, $zero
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
