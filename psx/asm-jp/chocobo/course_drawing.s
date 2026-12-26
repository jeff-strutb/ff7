# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine chocobo 800A3244 BuildBackdropTriangles
# WHAT IT DOES: draws the backdrop of the course.
# HOW: shaded triangles that all go into one entry of a small table of their own. Those that show their back or that the
#      geometry processor cannot place are left out. At most 249 fit.
# Entry: the view is in the geometry processor. Exit: nothing.
.section .text.BuildBackdropTriangles, "ax", @progbits
.globl BuildBackdropTriangles
BuildBackdropTriangles:
    addiu $sp, $sp, -0x20
    lui $v1, %hi(race_course)
    addiu $v1, $v1, %lo(race_course)
    lw $v0, 0x0($v1)
    addu $t3, $zero, $zero
    lh $v0, 0x24($v0)
    nop
    blez $v0, .L800A33B0
     addu $a3, $zero, $zero
    lui $t5, %hi(race_frame)
    addiu $t5, $t5, %lo(race_frame)
    lui $t2, 0xFF
    ori $t2, $t2, 0xFFFF
    lui $t4, 0xFF00
    addu $t1, $zero, $zero
    addu $t0, $zero, $zero
.L800A3284:
    lw $v0, 0x0($v1)
    nop
    lw $v0, 0x28($v0)
    nop
    addu $a2, $v0, $t1
    lwc2 $0, 0x0($a2)
    lwc2 $1, 0x4($a2)
    lwc2 $2, 0x8($a2)
    lwc2 $3, 0xC($a2)
    lwc2 $4, 0x10($a2)
    lwc2 $5, 0x14($a2)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    lui $v0, 0x1
    ori $v0, $v0, 0xC7F8
    addu $v0, $t0, $v0
    lw $v1, 0x0($t5)
    lw $a0, 0x18($a2)
    addu $a1, $v1, $v0
    addiu $v0, $zero, 0x6
    sb $v0, 0x3($a1)
    addiu $v0, $zero, 0x30
    sw $a0, 0x4($a1)
    sb $v0, 0x7($a1)
    .word 0x4842F800         # cfc2 $v0, $31
    nop
    bltz $v0, .L800A338C
     nop
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    lw $v0, 0x1C($a2)
    nop
    sw $v0, 0xC($a1)
    lw $v0, 0x20($a2)
    nop
    sw $v0, 0x14($a1)
    addiu $v0, $sp, 0x10
    swc2 $24, 0x0($v0)
    lw $v0, 0x10($sp)
    nop
    bltz $v0, .L800A338C
     slti $v0, $t3, 0xF9
    beq $v0, $zero, .L800A33B0
     nop
    swc2 $12, 0x8($a1)
    swc2 $13, 0x10($a1)
    swc2 $14, 0x18($a1)
    lui $v0, 0x1
    ori $v0, $v0, 0xC7EC
    addiu $t0, $t0, 0x1C
    addiu $t3, $t3, 0x1
    lw $a0, 0x0($t5)
    lw $v1, 0x0($a1)
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    and $v1, $v1, $t4
    and $v0, $v0, $t2
    or $v1, $v1, $v0
    sw $v1, 0x0($a1)
    lw $v1, 0x0($a0)
    and $v0, $a1, $t2
    and $v1, $v1, $t4
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
.L800A338C:
    lui $v1, %hi(race_course)
    addiu $v1, $v1, %lo(race_course)
    lw $v0, 0x0($v1)
    nop
    lh $v0, 0x24($v0)
    addiu $a3, $a3, 0x1
    slt $v0, $a3, $v0
    bne $v0, $zero, .L800A3284
     addiu $t1, $t1, 0x24
.L800A33B0:
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine chocobo 800A33BC DrawCourseInView
# WHAT IT DOES: draws the part of the course that is in view.
# HOW: the course is a ring, so a view over its end is drawn in two parts.
# Entry: nothing. Exit: nothing; the count of polygons begins anew.
.section .text.DrawCourseInView, "ax", @progbits
.globl DrawCourseInView
DrawCourseInView:
    lui $v0, %hi(race_course)
    lw $v0, %lo(race_course)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $s0, 0x0($v0)
    lui $v0, %hi(view_first_segment)
    lw $v0, %lo(view_first_segment)($v0)
    nop
    addu $v0, $v0, $s0
    div $zero, $v0, $s0
    bne $s0, $zero, .L800A33F8
     nop
    break 7
.L800A33F8:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L800A3410
     lui $at, 0x8000
    bne $v0, $at, .L800A3410
     nop
    break 6
.L800A3410:
    mfhi $s1
    lui $v0, %hi(view_last_segment)
    lw $v0, %lo(view_last_segment)($v0)
    nop
    addu $v0, $v0, $s0
    div $zero, $v0, $s0
    bne $s0, $zero, .L800A3434
     nop
    break 7
.L800A3434:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L800A344C
     lui $at, 0x8000
    bne $v0, $at, .L800A344C
     nop
    break 6
.L800A344C:
    mfhi $a1
    lui $at, %hi(course_packet_count)
    sw $zero, %lo(course_packet_count)($at)
    slt $v0, $a1, $s1
    beq $v0, $zero, .L800A3474
     addu $a0, $s1, $zero
    jal DrawCourseSegments
     addu $a0, $zero, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
.L800A3474:
    jal DrawCourseSegments
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine chocobo 800A3494 DrawCourseSegments
# WHAT IT DOES: draws some steps of the course: its triangles, its quads and the pictures that stand beside it.
# HOW: walks the list of what can be seen from the first step on. A word below zero begins the next step. Triangles and
#      quads are shaded, sorted by their farthest corner, and left out from behind where the step says so. A picture is as
#      wide as its distance makes it, and its top is found by turning a second point.
# Entry: the first step and the one after the last. Exit: nothing; the count of polygons goes on from where it was.
.section .text.DrawCourseSegments, "ax", @progbits
.globl DrawCourseSegments
DrawCourseSegments:
    addiu $sp, $sp, -0x60
    addu $t8, $a0, $zero
    sw $s2, 0x50($sp)
    lui $a0, %hi(race_course)
    lw $a0, %lo(race_course)($a0)
    sll $v0, $t8, 1
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    lw $v1, 0x1C($a0)
    lui $t3, %hi(course_packet_count)
    lw $t3, %lo(course_packet_count)($t3)
    addu $v0, $v0, $v1
    lh $v0, 0x0($v0)
    lw $v1, 0x20($a0)
    sll $v0, $v0, 2
    addu $t9, $v1, $v0
    lw $a0, 0x0($t9)
    addiu $v0, $zero, -0x1
    beq $a0, $v0, .L800A3BA0
     subu $s2, $a1, $t8
    lui $s1, 0xFFFF
    lui $t7, 0xFF00
    ori $t7, $t7, 0xFFFF
    lui $t5, 0xFF
    ori $t5, $t5, 0xFFFF
    lui $s0, 0xFF00
    addiu $s4, $sp, 0x18
.L800A3508:
    bgez $a0, .L800A3548
     srl $v0, $a0, 16
    addiu $s2, $s2, -0x1
    bltz $s2, .L800A3BA0
     nop
    addiu $t8, $t8, 0x1
    sll $v0, $t8, 1
    addu $v0, $v0, $t8
    lui $v1, %hi(course_segments)
    lw $v1, %lo(course_segments)($v1)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    lb $v0, 0x13($v0)
    nop
    andi $s3, $v0, 0x80
    srl $v0, $a0, 16
.L800A3548:
    andi $v1, $v0, 0xFF
    addiu $v0, $zero, 0x1
    beq $v1, $v0, .L800A3718
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800A3570
     nop
    beq $v1, $zero, .L800A3584
     sll $v0, $a0, 16
    j .L800A3B88
     slti $v0, $t3, 0x9BF
.L800A3570:
    addiu $v0, $zero, 0x21
    beq $v1, $v0, .L800A38EC
     sll $v1, $a0, 16
    j .L800A3B88
     slti $v0, $t3, 0x9BF
.L800A3584:
    sra $v0, $v0, 16
    sll $v1, $v0, 3
    lui $a0, %hi(race_course)
    lw $a0, %lo(race_course)($a0)
    subu $v1, $v1, $v0
    lw $v0, 0x18($a0)
    sll $v1, $v1, 2
    addu $a3, $v0, $v1
    lwc2 $0, 0x0($a3)
    lwc2 $1, 0x4($a3)
    lwc2 $2, 0x8($a3)
    lwc2 $3, 0xC($a3)
    lwc2 $4, 0x10($a3)
    lwc2 $5, 0x14($a3)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    and $t1, $t1, $s1
    lhu $v0, 0x6($a3)
    lui $v1, %hi(race_frame)
    lw $v1, %lo(race_frame)($v1)
    or $t1, $t1, $v0
    lbu $v0, 0xE($a3)
    and $t1, $t1, $t7
    sll $v0, $v0, 16
    or $t1, $t1, $v0
    sll $v0, $t3, 2
    addu $v0, $v0, $t3
    sll $v0, $v0, 3
    addiu $v0, $v0, 0x4010
    addu $a2, $v1, $v0
    sw $t1, 0xC($a2)
    .word 0x4842F800         # cfc2 $v0, $31
    nop
    bltz $v0, .L800A3B80
     addu $a1, $zero, $zero
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    lw $v0, 0x18($a3)
    nop
    sw $v0, 0x4($a2)
    addiu $v0, $sp, 0x10
    swc2 $24, 0x0($v0)
    beq $s3, $zero, .L800A364C
     nop
    lw $v0, 0x10($sp)
    nop
    blez $v0, .L800A3B80
     nop
.L800A364C:
    swc2 $17, 0x0($sp)
    swc2 $18, 0x4($sp)
    swc2 $19, 0x8($sp)
    addiu $v0, $zero, 0x6
    sb $v0, 0x3($a2)
    swc2 $12, 0x8($a2)
    swc2 $13, 0x10($a2)
    swc2 $14, 0x18($a2)
    lw $a0, 0x0($sp)
    lw $v1, 0x4($sp)
    lw $a1, 0x8($sp)
    slt $v0, $a0, $v1
    beq $v0, $zero, .L800A368C
     slt $v0, $a0, $a1
    addu $a0, $v1, $zero
    slt $v0, $a0, $a1
.L800A368C:
    beq $v0, $zero, .L800A3698
     nop
    addu $a0, $a1, $zero
.L800A3698:
    bgez $a0, .L800A36A4
     addu $v0, $a0, $zero
    addiu $v0, $a0, 0x3
.L800A36A4:
    sra $a0, $v0, 2
    and $t1, $t1, $s1
    sll $a0, $a0, 2
    lhu $v0, 0x6($a3)
    lhu $v1, 0xE($a3)
    or $t1, $t1, $v0
    and $t1, $t1, $t7
    andi $v0, $v1, 0xFF
    sll $v0, $v0, 16
    or $t1, $t1, $v0
    and $t1, $t1, $s1
    srl $v1, $v1, 8
    lhu $v0, 0x16($a3)
    sll $v1, $v1, 16
    or $t1, $t1, $v0
    and $t1, $t1, $t7
    or $t1, $t1, $v1
    sw $t1, 0x14($a2)
    lui $v0, %hi(race_frame)
    lw $v0, %lo(race_frame)($v0)
    lw $a1, 0x0($a2)
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    and $a1, $a1, $s0
    and $v0, $v0, $t5
    or $a1, $a1, $v0
    sw $a1, 0x0($a2)
    j .L800A3B6C
     addiu $a1, $zero, 0x1
.L800A3718:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    lui $a0, %hi(race_course)
    lw $a0, %lo(race_course)($a0)
    addu $v1, $v1, $v0
    lw $v0, 0x10($a0)
    sll $v1, $v1, 3
    addu $t0, $v0, $v1
    lwc2 $0, 0x0($t0)
    lwc2 $1, 0x4($t0)
    lwc2 $2, 0x8($t0)
    lwc2 $3, 0xC($t0)
    lwc2 $4, 0x10($t0)
    lwc2 $5, 0x14($t0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    sll $v0, $t3, 2
    addu $v0, $v0, $t3
    sll $v0, $v0, 3
    addiu $v0, $v0, 0x4010
    lui $v1, %hi(race_frame)
    lw $v1, %lo(race_frame)($v1)
    lw $a0, 0x24($t0)
    addu $a3, $v1, $v0
    addiu $v0, $zero, 0x8
    sw $a0, 0x4($a3)
    sb $v0, 0x3($a3)
    nop
    .word 0x4842F800         # cfc2 $v0, $31
    nop
    bltz $v0, .L800A3B80
     addu $a1, $zero, $zero
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    lw $v0, 0x20($t0)
    nop
    sw $v0, 0x1C($a3)
    addiu $v0, $sp, 0x10
    swc2 $24, 0x0($v0)
    beq $s3, $zero, .L800A37D8
     nop
    lw $v0, 0x10($sp)
    nop
    bltz $v0, .L800A3B80
     nop
.L800A37D8:
    swc2 $12, 0x8($a3)
    swc2 $13, 0x10($a3)
    swc2 $14, 0x18($a3)
    addiu $v0, $t0, 0x18
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    lhu $v0, 0xE($t0)
    and $t2, $t2, $t7
    srl $v0, $v0, 8
    sll $v0, $v0, 16
    or $t2, $t2, $v0
    lhu $v0, 0x16($t0)
    and $t2, $t2, $s1
    or $t2, $t2, $v0
    sw $t2, 0xC($a3)
    .word 0x4842F800         # cfc2 $v0, $31
    nop
    bltz $v0, .L800A3A0C
     addiu $v0, $a3, 0x20
    swc2 $14, 0x0($v0)
    swc2 $16, 0x0($sp)
    swc2 $17, 0x4($sp)
    swc2 $18, 0x8($sp)
    swc2 $19, 0xC($sp)
    lw $a0, 0x0($sp)
    lw $v1, 0x4($sp)
    lw $a1, 0x8($sp)
    lw $a2, 0xC($sp)
    slt $v0, $a0, $v1
    beq $v0, $zero, .L800A3868
     slt $v0, $a0, $a1
    addu $a0, $v1, $zero
    slt $v0, $a0, $a1
.L800A3868:
    beq $v0, $zero, .L800A3878
     slt $v0, $a0, $a2
    addu $a0, $a1, $zero
    slt $v0, $a0, $a2
.L800A3878:
    beq $v0, $zero, .L800A3884
     nop
    addu $a0, $a2, $zero
.L800A3884:
    bgez $a0, .L800A3890
     addu $v0, $a0, $zero
    addiu $v0, $a0, 0x3
.L800A3890:
    sra $a0, $v0, 2
    and $t2, $t2, $s1
    sll $a0, $a0, 2
    lhu $v0, 0x1E($t0)
    addiu $a1, $zero, 0x1
    or $t2, $t2, $v0
    lbu $v0, 0x23($t0)
    and $t2, $t2, $t7
    sll $v0, $v0, 16
    or $t2, $t2, $v0
    sw $t2, 0x14($a3)
    lui $v0, %hi(race_frame)
    lw $v0, %lo(race_frame)($v0)
    lw $v1, 0x0($a3)
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    and $v1, $v1, $s0
    and $v0, $v0, $t5
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    lw $v1, 0x0($a0)
    j .L800A3B74
     and $v0, $a3, $t5
.L800A38EC:
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $a0, %hi(race_course)
    lw $a0, %lo(race_course)($a0)
    subu $v0, $v0, $v1
    lw $v1, 0x30($a0)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    lwl $a1, 0xB($v0)
    lwr $a1, 0x8($v0)
    lwl $a2, 0xF($v0)
    lwr $a2, 0xC($v0)
    swl $v1, 0x1B($sp)
    swr $v1, 0x18($sp)
    swl $a0, 0x1F($sp)
    swr $a0, 0x1C($sp)
    swl $a1, 0x23($sp)
    swr $a1, 0x20($sp)
    swl $a2, 0x27($sp)
    swr $a2, 0x24($sp)
    lwl $v1, 0x13($v0)
    lwr $v1, 0x10($v0)
    lh $a0, 0x14($v0)
    swl $v1, 0x2B($sp)
    swr $v1, 0x28($sp)
    sh $a0, 0x2C($sp)
    lwc2 $0, 0x0($s4)
    lwc2 $1, 0x4($s4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    sll $v0, $t3, 2
    addu $v0, $v0, $t3
    sll $v0, $v0, 3
    lui $v1, %hi(race_frame)
    lw $v1, %lo(race_frame)($v1)
    addiu $v0, $v0, 0x4010
    addu $a2, $v1, $v0
    .word 0x4842F800         # cfc2 $v0, $31
    nop
    bltz $v0, .L800A3A0C
     addiu $v0, $sp, 0x30
    mfc2 $t4, $19
    nop
    sra $t4, $t4, 2
    sw $t4, 0x0($v0)
    lw $v0, 0x30($sp)
    nop
    slti $v0, $v0, 0xFA1
    beq $v0, $zero, .L800A3A0C
     addiu $v0, $sp, 0x34
    swc2 $14, 0x0($v0)
    lh $a0, 0x34($sp)
    nop
    slti $v0, $a0, -0x14
    bne $v0, $zero, .L800A3A0C
     addu $a1, $a0, $zero
    lh $v1, 0x36($sp)
    nop
    slti $v0, $v1, -0x14
    bne $v0, $zero, .L800A3A0C
     slti $v0, $a0, 0x15F
    beq $v0, $zero, .L800A3A0C
     slti $v0, $v1, 0x10F
    bne $v0, $zero, .L800A3A14
     nop
.L800A3A0C:
    j .L800A3B80
     addu $a1, $zero, $zero
.L800A3A14:
    lh $v0, 0x22($sp)
    nop
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    lw $v0, 0x30($sp)
    sll $v1, $v1, 1
    div $zero, $v1, $v0
    bne $v0, $zero, .L800A3A44
     nop
    break 7
.L800A3A44:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A3A5C
     lui $at, 0x8000
    bne $v1, $at, .L800A3A5C
     nop
    break 6
.L800A3A5C:
    mflo $v1
    and $t6, $t6, $s1
    srl $v0, $v1, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    subu $v0, $a1, $v0
    sh $v0, 0x34($sp)
    sh $v0, 0x8($a2)
    addu $v0, $v0, $v1
    andi $v0, $v0, 0xFFFF
    lhu $v1, 0x36($sp)
    or $t6, $t6, $v0
    sh $t6, 0x10($a2)
    sh $v1, 0xA($a2)
    lhu $v0, 0x36($sp)
    nop
    sh $v0, 0x12($a2)
    lhu $v0, 0x34($sp)
    sh $t6, 0x20($a2)
    sh $v0, 0x18($a2)
    lh $v0, 0x24($sp)
    lhu $v1, 0x1A($sp)
    sll $v0, $v0, 2
    subu $v1, $v1, $v0
    sh $v1, 0x1A($sp)
    lwc2 $0, 0x0($s4)
    lwc2 $1, 0x4($s4)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    lhu $v0, 0x2A($sp)
    nop
    sh $v0, 0xC($a2)
    lhu $v0, 0x26($sp)
    nop
    sh $v0, 0x14($a2)
    addiu $v0, $sp, 0x38
    swc2 $14, 0x0($v0)
    lhu $v0, 0x3A($sp)
    nop
    sh $v0, 0x22($a2)
    sh $v0, 0x1A($a2)
    lhu $v0, 0x2C($sp)
    lui $v1, 0x2E80
    sh $v0, 0x1C($a2)
    lhu $v0, 0x28($sp)
    ori $v1, $v1, 0x8080
    sw $v1, 0x4($a2)
    sh $v0, 0x24($a2)
    lhu $v0, 0x1E($sp)
    nop
    sh $v0, 0xE($a2)
    lhu $a0, 0x20($sp)
    addiu $v0, $zero, 0x9
    sb $v0, 0x3($a2)
    lw $v1, 0x0($a2)
    addiu $a1, $zero, 0x1
    sh $a0, 0x16($a2)
    lw $a0, 0x30($sp)
    lui $v0, %hi(race_frame)
    lw $v0, %lo(race_frame)($v0)
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    and $v1, $v1, $s0
    and $v0, $v0, $t5
    or $v1, $v1, $v0
    sw $v1, 0x0($a2)
.L800A3B6C:
    lw $v1, 0x0($a0)
    and $v0, $a2, $t5
.L800A3B74:
    and $v1, $v1, $s0
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
.L800A3B80:
    addu $t3, $t3, $a1
    slti $v0, $t3, 0x9BF
.L800A3B88:
    beq $v0, $zero, .L800A3BA0
     addiu $t9, $t9, 0x4
    lw $a0, 0x0($t9)
    addiu $v0, $zero, -0x1
    bne $a0, $v0, .L800A3508
     nop
.L800A3BA0:
    lui $at, %hi(course_packet_count)
    sw $t3, %lo(course_packet_count)($at)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop
