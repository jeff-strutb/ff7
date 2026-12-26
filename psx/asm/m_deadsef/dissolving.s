# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_deadsef 801B1FD0 CutDeadSephirothPart
# WHAT IT DOES: Takes one part's model apart into faces.
# HOW: Goes through the model's four lists: textured triangles, textured quads, shaded triangles and shaded quads. The corners go through the
#      matrix that is set. A face's middle is the mean of its corners, and each corner is kept as the way from there.
# Entry: the model, the number of the first face. Exit: the number after the last face.
.section .text.CutDeadSephirothPart, "ax", @progbits
.globl CutDeadSephirothPart
CutDeadSephirothPart:
    addiu $sp, $sp, -0x58
    sw $s5, 0x44($sp)
    addu $s5, $a1, $zero
    sw $s4, 0x40($sp)
    addu $s4, $zero, $zero
    sw $ra, 0x54($sp)
    sw $fp, 0x50($sp)
    sw $s7, 0x4C($sp)
    sw $s6, 0x48($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    lw $v0, 0x0($a0)
    addiu $fp, $a0, 0x4
    addu $s2, $fp, $v0
    lh $s6, 0x0($s2)
    nop
    blez $s6, .L801B21C4
     addiu $s2, $s2, 0x4
    lui $s7, 0x5555
    ori $s7, $s7, 0x5556
    sll $s3, $s5, 3
.L801B202C:
    addu $s0, $zero, $zero
    addu $s1, $s2, $zero
.L801B2034:
    lh $a0, 0x0($s1)
    addiu $s1, $s1, 0x2
    sll $a1, $s0, 4
    addiu $s0, $s0, 0x1
    lui $a2, %hi(dead_sephiroth_cut_work)
    lw $a2, %lo(dead_sephiroth_cut_work)($a2)
    addu $a0, $fp, $a0
    addu $a1, $a1, $a2
    jal RotTrans
     addiu $a2, $a2, 0x40
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801B2034
     nop
    lui $a1, %hi(dead_sephiroth_cut_work)
    lw $a1, %lo(dead_sephiroth_cut_work)($a1)
    nop
    lw $v1, 0x0($a1)
    lw $v0, 0x10($a1)
    lw $a0, 0x20($a1)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s7
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    lui $at, %hi(dead_sephiroth_face_middles)
    addiu $at, $at, %lo(dead_sephiroth_face_middles)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lw $v1, 0x4($a1)
    lw $v0, 0x14($a1)
    lw $a0, 0x24($a1)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s7
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    lui $at, %hi(D_801C73D6)
    addiu $at, $at, %lo(D_801C73D6)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lw $v1, 0x8($a1)
    lw $v0, 0x18($a1)
    lw $a0, 0x28($a1)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s7
    addu $s0, $zero, $zero
    addu $a2, $s3, $zero
    sll $a0, $s5, 5
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    lui $at, %hi(D_801C73D8)
    addiu $at, $at, %lo(D_801C73D8)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
.L801B211C:
    lhu $v0, 0x0($a1)
    lui $at, %hi(dead_sephiroth_face_middles)
    addiu $at, $at, %lo(dead_sephiroth_face_middles)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    nop
    subu $v0, $v0, $v1
    lui $at, %hi(dead_sephiroth_faces)
    addiu $at, $at, %lo(dead_sephiroth_faces)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lhu $v0, 0x4($a1)
    lui $at, %hi(D_801C73D6)
    addiu $at, $at, %lo(D_801C73D6)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    addiu $s0, $s0, 0x1
    subu $v0, $v0, $v1
    lui $at, %hi(D_801B4456)
    addiu $at, $at, %lo(D_801B4456)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lhu $v0, 0x8($a1)
    lui $at, %hi(D_801C73D8)
    addiu $at, $at, %lo(D_801C73D8)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    addiu $a1, $a1, 0x10
    subu $v0, $v0, $v1
    lui $at, %hi(D_801B4458)
    addiu $at, $at, %lo(D_801B4458)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801B211C
     addiu $a0, $a0, 0x8
    addiu $s2, $s2, 0x10
    addiu $s3, $s3, 0x8
    addiu $s4, $s4, 0x1
    slt $v0, $s4, $s6
    bne $v0, $zero, .L801B202C
     addiu $s5, $s5, 0x1
.L801B21C4:
    lh $s6, 0x0($s2)
    addiu $s2, $s2, 0x4
    blez $s6, .L801B2390
     addu $s4, $zero, $zero
    sll $s3, $s5, 3
.L801B21D8:
    addu $s0, $zero, $zero
    addu $s1, $s2, $zero
.L801B21E0:
    lh $a0, 0x0($s1)
    addiu $s1, $s1, 0x2
    sll $a1, $s0, 4
    addiu $s0, $s0, 0x1
    lui $a2, %hi(dead_sephiroth_cut_work)
    lw $a2, %lo(dead_sephiroth_cut_work)($a2)
    addu $a0, $fp, $a0
    addu $a1, $a1, $a2
    jal RotTrans
     addiu $a2, $a2, 0x40
    slti $v0, $s0, 0x4
    bne $v0, $zero, .L801B21E0
     nop
    lui $a1, %hi(dead_sephiroth_cut_work)
    lw $a1, %lo(dead_sephiroth_cut_work)($a1)
    nop
    lw $v1, 0x0($a1)
    lw $v0, 0x10($a1)
    nop
    addu $v1, $v1, $v0
    lw $v0, 0x20($a1)
    lw $a0, 0x30($a1)
    addu $v1, $v1, $v0
    addu $v0, $v1, $a0
    bgez $v0, .L801B224C
     nop
    addiu $v0, $v0, 0x3
.L801B224C:
    sra $v0, $v0, 2
    lui $at, %hi(dead_sephiroth_face_middles)
    addiu $at, $at, %lo(dead_sephiroth_face_middles)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lw $v1, 0x4($a1)
    lw $v0, 0x14($a1)
    nop
    addu $v1, $v1, $v0
    lw $v0, 0x24($a1)
    lw $a0, 0x34($a1)
    addu $v1, $v1, $v0
    addu $v0, $v1, $a0
    bgez $v0, .L801B228C
     nop
    addiu $v0, $v0, 0x3
.L801B228C:
    sra $v0, $v0, 2
    lui $at, %hi(D_801C73D6)
    addiu $at, $at, %lo(D_801C73D6)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lw $v1, 0x8($a1)
    lw $v0, 0x18($a1)
    nop
    addu $v1, $v1, $v0
    lw $v0, 0x28($a1)
    lw $a0, 0x38($a1)
    addu $v1, $v1, $v0
    addu $v0, $v1, $a0
    bgez $v0, .L801B22CC
     addu $s0, $zero, $zero
    addiu $v0, $v0, 0x3
.L801B22CC:
    sra $v0, $v0, 2
    lui $at, %hi(D_801C73D8)
    addiu $at, $at, %lo(D_801C73D8)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    addu $a2, $s3, $zero
    sll $a0, $s5, 5
.L801B22E8:
    lhu $v0, 0x0($a1)
    lui $at, %hi(dead_sephiroth_face_middles)
    addiu $at, $at, %lo(dead_sephiroth_face_middles)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    nop
    subu $v0, $v0, $v1
    lui $at, %hi(dead_sephiroth_faces)
    addiu $at, $at, %lo(dead_sephiroth_faces)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lhu $v0, 0x4($a1)
    lui $at, %hi(D_801C73D6)
    addiu $at, $at, %lo(D_801C73D6)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    addiu $s0, $s0, 0x1
    subu $v0, $v0, $v1
    lui $at, %hi(D_801B4456)
    addiu $at, $at, %lo(D_801B4456)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lhu $v0, 0x8($a1)
    lui $at, %hi(D_801C73D8)
    addiu $at, $at, %lo(D_801C73D8)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    addiu $a1, $a1, 0x10
    subu $v0, $v0, $v1
    lui $at, %hi(D_801B4458)
    addiu $at, $at, %lo(D_801B4458)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    slti $v0, $s0, 0x4
    bne $v0, $zero, .L801B22E8
     addiu $a0, $a0, 0x8
    addiu $s2, $s2, 0x14
    addiu $s3, $s3, 0x8
    addiu $s4, $s4, 0x1
    slt $v0, $s4, $s6
    bne $v0, $zero, .L801B21D8
     addiu $s5, $s5, 0x1
.L801B2390:
    lh $s6, 0x0($s2)
    addiu $s2, $s2, 0x4
    blez $s6, .L801B2544
     addu $s4, $zero, $zero
    lui $s7, 0x5555
    ori $s7, $s7, 0x5556
    sll $s3, $s5, 3
.L801B23AC:
    addu $s0, $zero, $zero
    addu $s1, $s2, $zero
.L801B23B4:
    lh $a0, 0x0($s1)
    addiu $s1, $s1, 0x2
    sll $a1, $s0, 4
    addiu $s0, $s0, 0x1
    lui $a2, %hi(dead_sephiroth_cut_work)
    lw $a2, %lo(dead_sephiroth_cut_work)($a2)
    addu $a0, $fp, $a0
    addu $a1, $a1, $a2
    jal RotTrans
     addiu $a2, $a2, 0x40
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801B23B4
     nop
    lui $a1, %hi(dead_sephiroth_cut_work)
    lw $a1, %lo(dead_sephiroth_cut_work)($a1)
    nop
    lw $v1, 0x0($a1)
    lw $v0, 0x10($a1)
    lw $a0, 0x20($a1)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s7
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    lui $at, %hi(dead_sephiroth_face_middles)
    addiu $at, $at, %lo(dead_sephiroth_face_middles)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lw $v1, 0x4($a1)
    lw $v0, 0x14($a1)
    lw $a0, 0x24($a1)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s7
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    lui $at, %hi(D_801C73D6)
    addiu $at, $at, %lo(D_801C73D6)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lw $v1, 0x8($a1)
    lw $v0, 0x18($a1)
    lw $a0, 0x28($a1)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s7
    addu $s0, $zero, $zero
    addu $a2, $s3, $zero
    sll $a0, $s5, 5
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    lui $at, %hi(D_801C73D8)
    addiu $at, $at, %lo(D_801C73D8)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
.L801B249C:
    lhu $v0, 0x0($a1)
    lui $at, %hi(dead_sephiroth_face_middles)
    addiu $at, $at, %lo(dead_sephiroth_face_middles)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    nop
    subu $v0, $v0, $v1
    lui $at, %hi(dead_sephiroth_faces)
    addiu $at, $at, %lo(dead_sephiroth_faces)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lhu $v0, 0x4($a1)
    lui $at, %hi(D_801C73D6)
    addiu $at, $at, %lo(D_801C73D6)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    addiu $s0, $s0, 0x1
    subu $v0, $v0, $v1
    lui $at, %hi(D_801B4456)
    addiu $at, $at, %lo(D_801B4456)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lhu $v0, 0x8($a1)
    lui $at, %hi(D_801C73D8)
    addiu $at, $at, %lo(D_801C73D8)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    addiu $a1, $a1, 0x10
    subu $v0, $v0, $v1
    lui $at, %hi(D_801B4458)
    addiu $at, $at, %lo(D_801B4458)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801B249C
     addiu $a0, $a0, 0x8
    addiu $s2, $s2, 0x14
    addiu $s3, $s3, 0x8
    addiu $s4, $s4, 0x1
    slt $v0, $s4, $s6
    bne $v0, $zero, .L801B23AC
     addiu $s5, $s5, 0x1
.L801B2544:
    lh $s6, 0x0($s2)
    addiu $s2, $s2, 0x4
    blez $s6, .L801B2710
     addu $s4, $zero, $zero
    sll $s3, $s5, 3
.L801B2558:
    addu $s0, $zero, $zero
    addu $s1, $s2, $zero
.L801B2560:
    lh $a0, 0x0($s1)
    addiu $s1, $s1, 0x2
    sll $a1, $s0, 4
    addiu $s0, $s0, 0x1
    lui $a2, %hi(dead_sephiroth_cut_work)
    lw $a2, %lo(dead_sephiroth_cut_work)($a2)
    addu $a0, $fp, $a0
    addu $a1, $a1, $a2
    jal RotTrans
     addiu $a2, $a2, 0x40
    slti $v0, $s0, 0x4
    bne $v0, $zero, .L801B2560
     nop
    lui $a1, %hi(dead_sephiroth_cut_work)
    lw $a1, %lo(dead_sephiroth_cut_work)($a1)
    nop
    lw $v1, 0x0($a1)
    lw $v0, 0x10($a1)
    nop
    addu $v1, $v1, $v0
    lw $v0, 0x20($a1)
    lw $a0, 0x30($a1)
    addu $v1, $v1, $v0
    addu $v0, $v1, $a0
    bgez $v0, .L801B25CC
     nop
    addiu $v0, $v0, 0x3
.L801B25CC:
    sra $v0, $v0, 2
    lui $at, %hi(dead_sephiroth_face_middles)
    addiu $at, $at, %lo(dead_sephiroth_face_middles)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lw $v1, 0x4($a1)
    lw $v0, 0x14($a1)
    nop
    addu $v1, $v1, $v0
    lw $v0, 0x24($a1)
    lw $a0, 0x34($a1)
    addu $v1, $v1, $v0
    addu $v0, $v1, $a0
    bgez $v0, .L801B260C
     nop
    addiu $v0, $v0, 0x3
.L801B260C:
    sra $v0, $v0, 2
    lui $at, %hi(D_801C73D6)
    addiu $at, $at, %lo(D_801C73D6)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lw $v1, 0x8($a1)
    lw $v0, 0x18($a1)
    nop
    addu $v1, $v1, $v0
    lw $v0, 0x28($a1)
    lw $a0, 0x38($a1)
    addu $v1, $v1, $v0
    addu $v0, $v1, $a0
    bgez $v0, .L801B264C
     addu $s0, $zero, $zero
    addiu $v0, $v0, 0x3
.L801B264C:
    sra $v0, $v0, 2
    lui $at, %hi(D_801C73D8)
    addiu $at, $at, %lo(D_801C73D8)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    addu $a2, $s3, $zero
    sll $a0, $s5, 5
.L801B2668:
    lhu $v0, 0x0($a1)
    lui $at, %hi(dead_sephiroth_face_middles)
    addiu $at, $at, %lo(dead_sephiroth_face_middles)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    nop
    subu $v0, $v0, $v1
    lui $at, %hi(dead_sephiroth_faces)
    addiu $at, $at, %lo(dead_sephiroth_faces)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lhu $v0, 0x4($a1)
    lui $at, %hi(D_801C73D6)
    addiu $at, $at, %lo(D_801C73D6)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    addiu $s0, $s0, 0x1
    subu $v0, $v0, $v1
    lui $at, %hi(D_801B4456)
    addiu $at, $at, %lo(D_801B4456)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lhu $v0, 0x8($a1)
    lui $at, %hi(D_801C73D8)
    addiu $at, $at, %lo(D_801C73D8)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    addiu $a1, $a1, 0x10
    subu $v0, $v0, $v1
    lui $at, %hi(D_801B4458)
    addiu $at, $at, %lo(D_801B4458)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    slti $v0, $s0, 0x4
    bne $v0, $zero, .L801B2668
     addiu $a0, $a0, 0x8
    addiu $s2, $s2, 0x18
    addiu $s3, $s3, 0x8
    addiu $s4, $s4, 0x1
    slt $v0, $s4, $s6
    bne $v0, $zero, .L801B2558
     addiu $s5, $s5, 0x1
.L801B2710:
    addu $v0, $s5, $zero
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

# @routine m_deadsef 801B2748 CutDeadSephiroth
# WHAT IT DOES: Takes the whole body apart as it stands.
# HOW: Goes through all parts that have a model. The greater the z of a face's middle, the later it comes off, within about 450 frames and with a
#      little chance in it. Its first speed along z is 0 to -4.
# Entry: nothing. Exit: the tables of the faces.
.section .text.CutDeadSephiroth, "ax", @progbits
.globl CutDeadSephiroth
CutDeadSephiroth:
    lui $v0, %hi(D_80154764)
    lh $v0, %lo(D_80154764)($v0)
    addiu $sp, $sp, -0x50
    sw $s3, 0x44($sp)
    addu $s3, $zero, $zero
    sw $s2, 0x40($sp)
    addu $s2, $zero, $zero
    sw $s4, 0x48($sp)
    lui $s4, %hi(D_80154754)
    addiu $s4, $s4, %lo(D_80154754)
    sw $ra, 0x4C($sp)
    sw $s1, 0x3C($sp)
    blez $v0, .L801B27E8
     sw $s0, 0x38($sp)
    ori $s1, $zero, 0x174
    addu $s0, $s4, $zero
.L801B2788:
    lw $v0, 0x78($s0)
    nop
    beq $v0, $zero, .L801B27CC
     addiu $s2, $s2, 0x1
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s4, $s1
    jal MakeMatrixRelative
     addiu $a2, $sp, 0x10
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lw $a0, 0x78($s0)
    jal CutDeadSephirothPart
     addu $a1, $s3, $zero
    addu $s3, $v0, $zero
.L801B27CC:
    addiu $s1, $s1, 0x34
    lh $v0, 0x10($s4)
    nop
    slt $v0, $s2, $v0
    bne $v0, $zero, .L801B2788
     addiu $s0, $s0, 0x4
    addu $s2, $zero, $zero
.L801B27E8:
    lui $s3, %hi(dead_sephiroth_face_whiteness)
    addiu $s3, $s3, %lo(dead_sephiroth_face_whiteness)
    addu $s1, $zero, $zero
    addu $s0, $zero, $zero
.L801B27F8:
    jal func_80042DA8
     addiu $s2, $s2, 0x1
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    lui $a1, 0x8DB3
    ori $a1, $a1, 0xFC7
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    lui $at, %hi(D_801C73D8)
    addiu $at, $at, %lo(D_801C73D8)
    addu $at, $at, $s1
    lh $a0, 0x0($at)
    addiu $v0, $v0, 0xE74
    addu $a0, $a0, $v0
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 5
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    mult $v1, $a1
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 11
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    lui $at, %hi(dead_sephiroth_face_moves)
    addiu $at, $at, %lo(dead_sephiroth_face_moves)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal func_80042DA8
     addiu $s1, $s1, 0x8
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 1
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    subu $v1, $v1, $v0
    lui $at, %hi(D_801CD2AE)
    addiu $at, $at, %lo(D_801CD2AE)
    addu $at, $at, $s0
    sh $v1, 0x0($at)
    sh $zero, 0x0($s3)
    addiu $s3, $s3, 0x2
    slti $v0, $s2, 0x97C
    bne $v0, $zero, .L801B27F8
     addiu $s0, $s0, 0x4
    lw $ra, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_deadsef 801B2908 MoveDeadSephirothFaces
# WHAT IT DOES: Moves all faces that have come off by one frame.
# HOW: For 40 frames a face goes white, floats along z with a speed that goes towards -80, and shrinks by a sixteenth in each frame while
#      its first and third corners part along z. Then it shoots away by -500 in each of 20 frames, and after that it has no size any more.
#      The turn round the body's middle that each face goes through is always zero.
# Entry: the frame. Exit: the tables of the faces.
.section .text.MoveDeadSephirothFaces, "ax", @progbits
.globl MoveDeadSephirothFaces
MoveDeadSephirothFaces:
    addiu $sp, $sp, -0x40
    sw $a0, 0x10($sp)
    lui $a0, %hi(dead_sephiroth_move_work)
    lw $a0, %lo(dead_sephiroth_move_work)($a0)
    sw $s5, 0x2C($sp)
    addu $s5, $zero, $zero
    sw $s7, 0x34($sp)
    lui $s7, %hi(dead_sephiroth_middle)
    addiu $s7, $s7, %lo(dead_sephiroth_middle)
    sw $fp, 0x38($sp)
    lui $fp, %hi(dead_sephiroth_faces)
    addiu $fp, $fp, %lo(dead_sephiroth_faces)
    sw $s1, 0x1C($sp)
    addu $s1, $zero, $zero
    sw $s3, 0x24($sp)
    lui $s3, %hi(D_801C73D8)
    addiu $s3, $s3, %lo(D_801C73D8)
    sw $s2, 0x20($sp)
    addu $s2, $zero, $zero
    sw $s4, 0x28($sp)
    lui $s4, %hi(D_801CD2AE)
    addiu $s4, $s4, %lo(D_801CD2AE)
    sw $ra, 0x3C($sp)
    sw $s6, 0x30($sp)
    sw $s0, 0x18($sp)
    addiu $a1, $a0, 0x18
    sh $zero, 0x2($a0)
    sh $zero, 0x0($a0)
    jal RotMatrixYXZ
     sh $zero, 0x4($a0)
    addu $s6, $zero, $zero
    lui $v1, %hi(dead_sephiroth_move_work)
    lw $v1, %lo(dead_sephiroth_move_work)($v1)
    ori $v0, $zero, 0x1000
    addiu $a0, $v1, 0x18
    addiu $a1, $v1, 0x8
    sw $v0, 0xC($v1)
    sw $v0, 0x8($v1)
    jal ScaleMatrix
     sw $v0, 0x10($v1)
.L801B29A8:
    lui $at, %hi(dead_sephiroth_face_moves)
    addiu $at, $at, %lo(dead_sephiroth_face_moves)
    addu $at, $at, $s6
    lh $v0, 0x0($at)
    lw $a3, 0x10($sp)
    nop
    subu $s0, $a3, $v0
    bltz $s0, .L801B2BDC
     slti $v0, $s0, 0x28
    beq $v0, $zero, .L801B2B7C
     nop
    lh $v1, 0x0($s4)
    nop
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sra $v0, $v0, 4
    addiu $v0, $v0, -0x5
    sh $v0, 0x0($s4)
    lhu $v1, 0x0($s3)
    lui $a1, %hi(dead_sephiroth_move_work)
    lw $a1, %lo(dead_sephiroth_move_work)($a1)
    addu $v1, $v1, $v0
    sh $v1, 0x0($s3)
    lui $at, %hi(dead_sephiroth_face_middles)
    addiu $at, $at, %lo(dead_sephiroth_face_middles)
    addu $at, $at, $s2
    lhu $v0, 0x0($at)
    lhu $v1, 0x0($s7)
    addiu $a0, $a1, 0x18
    subu $v0, $v0, $v1
    sh $v0, 0x0($a1)
    lui $at, %hi(D_801C73D6)
    addiu $at, $at, %lo(D_801C73D6)
    addu $at, $at, $s2
    lhu $v0, 0x0($at)
    lhu $v1, 0x2($s7)
    addu $a2, $a1, $zero
    subu $v0, $v0, $v1
    jal ApplyMatrixSV
     sh $v0, 0x2($a1)
    lui $a0, %hi(dead_sephiroth_move_work)
    lw $a0, %lo(dead_sephiroth_move_work)($a0)
    lhu $v1, 0x0($s7)
    lhu $v0, 0x0($a0)
    addu $a1, $zero, $zero
    addu $v0, $v0, $v1
    lui $at, %hi(dead_sephiroth_face_middles)
    addiu $at, $at, %lo(dead_sephiroth_face_middles)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lhu $v0, 0x2($a0)
    lhu $v1, 0x2($s7)
    addu $a0, $s1, $zero
    addu $v0, $v0, $v1
    lui $at, %hi(D_801C73D6)
    addiu $at, $at, %lo(D_801C73D6)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
.L801B2A90:
    lui $at, %hi(dead_sephiroth_faces)
    addiu $at, $at, %lo(dead_sephiroth_faces)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    addiu $a1, $a1, 0x1
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    lui $at, %hi(D_801B4456)
    addiu $at, $at, %lo(D_801B4456)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    sra $v0, $v0, 4
    lui $at, %hi(dead_sephiroth_faces)
    addiu $at, $at, %lo(dead_sephiroth_faces)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sra $v0, $v0, 4
    lui $at, %hi(D_801B4456)
    addiu $at, $at, %lo(D_801B4456)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    slti $v0, $a1, 0x4
    bne $v0, $zero, .L801B2A90
     addiu $a0, $a0, 0x8
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $a0, $s0, 12
    mult $a0, $v0
    sra $a0, $a0, 31
    lui $at, %hi(D_801B4458)
    addiu $at, $at, %lo(D_801B4458)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801B4468)
    addiu $at, $at, %lo(D_801B4468)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    addiu $v0, $v0, 0x14
    addiu $v1, $v1, -0x14
    lui $at, %hi(D_801B4468)
    addiu $at, $at, %lo(D_801B4468)
    addu $at, $at, $s1
    sh $v1, 0x0($at)
    sll $v1, $s5, 1
    lui $at, %hi(D_801B4458)
    addiu $at, $at, %lo(D_801B4458)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    mfhi $v0
    sra $v0, $v0, 4
    subu $v0, $v0, $a0
    lui $at, %hi(dead_sephiroth_face_whiteness)
    addiu $at, $at, %lo(dead_sephiroth_face_whiteness)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L801B2BE0
     addiu $s1, $s1, 0x20
.L801B2B7C:
    addiu $s0, $s0, -0x28
    slti $v0, $s0, 0x14
    beq $v0, $zero, .L801B2BA0
     ori $v0, $zero, 0x14
    lhu $v0, 0x0($s3)
    nop
    addiu $v0, $v0, -0x1F4
    j .L801B2BDC
     sh $v0, 0x0($s3)
.L801B2BA0:
    bne $s0, $v0, .L801B2BDC
     nop
    addu $a1, $zero, $zero
    addu $v1, $s1, $zero
.L801B2BB0:
    addu $v0, $v1, $fp
    sh $zero, 0x4($v0)
    sh $zero, 0x2($v0)
    lui $at, %hi(dead_sephiroth_faces)
    addiu $at, $at, %lo(dead_sephiroth_faces)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x4
    bne $v0, $zero, .L801B2BB0
     addiu $v1, $v1, 0x8
.L801B2BDC:
    addiu $s1, $s1, 0x20
.L801B2BE0:
    addiu $s3, $s3, 0x8
    addiu $s2, $s2, 0x8
    addiu $s4, $s4, 0x4
    addiu $s5, $s5, 0x1
    slti $v0, $s5, 0x97C
    bne $v0, $zero, .L801B29A8
     addiu $s6, $s6, 0x4
    lw $ra, 0x3C($sp)
    lw $fp, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_deadsef 801B2C30 DissolveDeadSephirothTask
# WHAT IT DOES: Draws the body while its faces fly away.
# HOW: Moves the faces, then draws part after part from the tables, with white as the far colour. All of it drifts by -30 along z in each
#      frame, and the middle of the rays with it. It ends after 510 frames.
# Entry: nothing; the running task holds the frame. Exit: the packet pointer moves on.
.section .text.DissolveDeadSephirothTask, "ax", @progbits
.globl DissolveDeadSephirothTask
DissolveDeadSephirothTask:
    addiu $sp, $sp, -0x50
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x4C($sp)
    sw $s4, 0x48($sp)
    sw $s3, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    sw $s0, 0x38($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B2C7C
     addu $s4, $v0, $v1
    lh $a0, 0x2($s4)
    jal MoveDeadSephirothFaces
     nop
.L801B2C7C:
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a1, %hi(dead_sephiroth_body_matrix)
    addiu $a1, $a1, %lo(dead_sephiroth_body_matrix)
    lui $a2, %hi(dead_sephiroth_body_view)
    lw $a2, %lo(dead_sephiroth_body_view)($a2)
    lui $v0, %hi(dead_sephiroth_faces)
    addiu $v0, $v0, %lo(dead_sephiroth_faces)
    sw $v0, 0x20($sp)
    lui $v0, %hi(dead_sephiroth_face_middles)
    addiu $v0, $v0, %lo(dead_sephiroth_face_middles)
    sw $v0, 0x24($sp)
    lui $v0, %hi(dead_sephiroth_face_whiteness)
    addiu $v0, $v0, %lo(dead_sephiroth_face_whiteness)
    jal CompMatrix
     sw $v0, 0x28($sp)
    lui $a0, %hi(dead_sephiroth_body_view)
    lw $a0, %lo(dead_sephiroth_body_view)($a0)
    jal SetRotMatrix
     addu $s0, $zero, $zero
    lui $a0, %hi(dead_sephiroth_body_view)
    lw $a0, %lo(dead_sephiroth_body_view)($a0)
    jal SetTransMatrix
     nop
    ori $a0, $zero, 0xFF
    ori $a1, $zero, 0xFF
    jal SetFarColor
     ori $a2, $zero, 0xFF
    lui $v0, %hi(D_80154764)
    lh $v0, %lo(D_80154764)($v0)
    lui $s3, %hi(D_80154754)
    addiu $s3, $s3, %lo(D_80154754)
    blez $v0, .L801B2D74
     nop
    lui $s2, %hi(dead_sephiroth_part_request)
    addiu $s2, $s2, %lo(dead_sephiroth_part_request)
    addu $s1, $s3, $zero
.L801B2D10:
    lw $v0, 0x78($s1)
    nop
    beq $v0, $zero, .L801B2D60
     sw $v0, 0x0($s2)
    addu $a0, $s2, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $v0, $sp, 0x20
    sw $v0, 0x10($sp)
    addiu $v0, $sp, 0x24
    sw $v0, 0x14($sp)
    addiu $v0, $sp, 0x28
    sw $v0, 0x18($sp)
    jal DrawDeadSephirothPart
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B2D60:
    lh $v0, 0x10($s3)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $v0
    bne $v0, $zero, .L801B2D10
     addiu $s1, $s1, 0x4
.L801B2D74:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2DD8
     nop
    lui $a0, %hi(D_801B4338)
    addiu $a0, $a0, %lo(D_801B4338)
    lui $a1, %hi(D_801B4450)
    addiu $a1, $a1, %lo(D_801B4450)
    lw $v0, 0x0($a0)
    lhu $v1, 0x0($a1)
    addiu $v0, $v0, -0x1E
    addiu $v1, $v1, -0x1E
    sw $v0, 0x0($a0)
    sh $v1, 0x0($a1)
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1FE
    bne $v0, $zero, .L801B2DD8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B2DD8:
    lw $ra, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop
