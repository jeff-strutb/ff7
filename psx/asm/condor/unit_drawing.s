# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800A037C DrawFortListShade
# WHAT IT DOES: Draws the shade that lies behind the list of units.
# HOW: Sets the four corners from the size of the list, turns them as the camera does and adds the polygon of this
#      draw buffer, then the draw mode it needs, to the same place of the list of packets.
# Entry: the list of packets, the draw buffer's number. Exit: nothing.
.section .text.DrawFortListShade, "ax", @progbits
.globl DrawFortListShade
DrawFortListShade:
    lui $v0, %hi(fort_list_x)
    lhu $v0, %lo(fort_list_x)($v0)
    lui $v1, %hi(fort_camera_distance)
    lw $v1, %lo(fort_camera_distance)($v1)
    addiu $sp, $sp, -0xA0
    sw $s5, 0x94($sp)
    addu $s5, $a0, $zero
    sw $s4, 0x90($sp)
    addiu $v0, $v0, -0x100
    sh $v0, 0x38($sp)
    lui $v0, %hi(fort_list_y)
    lhu $v0, %lo(fort_list_y)($v0)
    addu $s4, $a1, $zero
    sw $ra, 0x98($sp)
    sw $s3, 0x8C($sp)
    sw $s2, 0x88($sp)
    sw $s1, 0x84($sp)
    sw $s0, 0x80($sp)
    sh $zero, 0x30($sp)
    sh $zero, 0x32($sp)
    sh $zero, 0x34($sp)
    sh $zero, 0x3C($sp)
    sw $v1, 0x40($sp)
    sw $v1, 0x44($sp)
    sw $v1, 0x48($sp)
    addiu $v0, $v0, -0x200
    jal PushMatrix
     sh $v0, 0x3A($sp)
    addiu $a0, $sp, 0x30
    addiu $s0, $sp, 0x50
    addu $a1, $s0, $zero
    addiu $v0, $zero, -0x20
    lui $v1, %hi(fort_list_width)
    lh $v1, %lo(fort_list_width)($v1)
    lui $a3, %hi(fort_list_height)
    lh $a3, %lo(fort_list_height)($a3)
    lui $a2, %hi(fort_camera_distance)
    lw $a2, %lo(fort_camera_distance)($a2)
    lui $s1, %hi(fort_current_buffer)
    lw $s1, %lo(fort_current_buffer)($s1)
    sll $v1, $v1, 1
    sll $a3, $a3, 1
    sll $a2, $a2, 1
    sh $v0, 0x67D4($s1)
    sh $v0, 0x67C4($s1)
    addiu $v0, $zero, -0x8
    sh $v1, 0x67DC($s1)
    sh $v1, 0x67CC($s1)
    sh $v0, 0x67CE($s1)
    sh $v0, 0x67C6($s1)
    sh $a3, 0x67DE($s1)
    sh $a3, 0x67D6($s1)
    sh $a2, 0x67E0($s1)
    sh $a2, 0x67D8($s1)
    sh $a2, 0x67D0($s1)
    jal RotMatrix
     sh $a2, 0x67C8($s1)
    addu $a0, $s0, $zero
    jal ScaleMatrix
     addiu $a1, $sp, 0x40
    addiu $a0, $sp, 0x38
    addiu $a1, $sp, 0x64
    addiu $s3, $sp, 0x70
    jal RotTrans
     addu $a2, $s3, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x67C4
    addiu $a1, $s1, 0x67CC
    addiu $a2, $s1, 0x67D4
    addiu $s2, $s1, 0x6788
    sll $s0, $s4, 1
    addu $s0, $s0, $s4
    sll $s0, $s0, 3
    addiu $s0, $s0, 0xC
    addu $s0, $s2, $s0
    addiu $v0, $s0, 0x8
    sw $v0, 0x10($sp)
    addiu $v0, $s0, 0xC
    sw $v0, 0x14($sp)
    addiu $v0, $s0, 0x10
    sw $v0, 0x18($sp)
    addiu $v0, $s0, 0x14
    sw $v0, 0x1C($sp)
    addiu $v0, $sp, 0x74
    sw $v0, 0x20($sp)
    addiu $v0, $sp, 0x78
    addiu $a3, $s1, 0x67DC
    sw $v0, 0x24($sp)
    jal RotAverageNclip4
     sw $s3, 0x28($sp)
    lw $a0, 0x78($sp)
    addu $a1, $s0, $zero
    sll $a0, $a0, 2
    jal AddPrim
     addu $a0, $s5, $a0
    lw $a0, 0x78($sp)
    addu $a1, $s2, $zero
    sll $a0, $a0, 2
    jal AddPrim
     addu $a0, $s5, $a0
    jal PopMatrix
     nop
    lw $ra, 0x98($sp)
    lw $s5, 0x94($sp)
    lw $s4, 0x90($sp)
    lw $s3, 0x8C($sp)
    lw $s2, 0x88($sp)
    lw $s1, 0x84($sp)
    lw $s0, 0x80($sp)
    addiu $sp, $sp, 0xA0
    jr $ra
     nop

# @routine condor 800A0548 DrawFortUnits
# WHAT IT DOES: Draws the units, their shots and the markers.
# HOW: Each model is turned by the tilt of the ground first and then about its own axis. Units outside the view are
#      left out. The unit that fades is drawn with the shaded model. Slots 67 and 68 are markers with shaded models of
#      their own. While the list of units is open the shade behind it is drawn too. A bug of the original: the
#      pointer to the camera's matrix is never set.
# Entry: the list of packets, the draw buffer's number. Exit: nothing.
.section .text.DrawFortUnits, "ax", @progbits
.globl DrawFortUnits
DrawFortUnits:
    addiu $sp, $sp, -0x120
    sw $ra, 0x11C($sp)
    sw $fp, 0x118($sp)
    sw $s7, 0x114($sp)
    sw $s6, 0x110($sp)
    sw $s5, 0x10C($sp)
    sw $s4, 0x108($sp)
    sw $s3, 0x104($sp)
    sw $s2, 0x100($sp)
    sw $s1, 0xFC($sp)
    sw $s0, 0xF8($sp)
    sw $a0, 0x98($sp)
    jal PushMatrix
     sw $a1, 0xA0($sp)
    addiu $fp, $sp, 0x28
    addiu $s5, $sp, 0x48
    lui $a0, %hi(fort_camera_turn)
    addiu $a0, $a0, %lo(fort_camera_turn)
    addu $a1, $s1, $zero
    lui $s0, %hi(fort_camera_place)
    addiu $s0, $s0, %lo(fort_camera_place)
    sh $zero, 0x0($a0)
    lui $at, %hi(D_8012C6DE)
    sh $zero, %lo(D_8012C6DE)($at)
    lui $at, %hi(D_8012C6E0)
    sh $zero, %lo(D_8012C6E0)($at)
    lui $at, %hi(fort_second_turn)
    sh $zero, %lo(fort_second_turn)($at)
    lui $at, %hi(D_8012C6E6)
    sh $zero, %lo(D_8012C6E6)($at)
    lui $at, %hi(D_8012C6E8)
    sh $zero, %lo(D_8012C6E8)($at)
    sw $zero, 0x0($s0)
    lui $at, %hi(D_8012C6F0)
    sw $zero, %lo(D_8012C6F0)($at)
    lui $at, %hi(D_8012C6F4)
    sw $zero, %lo(D_8012C6F4)($at)
    sh $zero, 0x68($sp)
    sh $zero, 0x6A($sp)
    sh $zero, 0x6C($sp)
    sh $zero, 0x70($sp)
    sh $zero, 0x72($sp)
    jal RotMatrix
     sh $zero, 0x74($sp)
    addu $a0, $s1, $zero
    jal TransMatrix
     addu $a1, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $s3, %hi(fort_units)
    addiu $s3, $s3, %lo(fort_units)
    addiu $t8, $sp, 0x80
    addiu $t7, $sp, 0x88
    sw $t8, 0xB0($sp)
    lw $t8, 0xA0($sp)
    addiu $s7, $s3, 0x5
    sh $zero, 0xA8($sp)
    sw $t7, 0xC0($sp)
    sll $t8, $t8, 2
    sw $t8, 0xB8($sp)
.L800A0640:
    lhu $v0, 0x0($s3)
    nop
    beq $v0, $zero, .L800A09F4
     nop
    lui $a0, %hi(fort_drawn_view_y)
    lhu $a0, %lo(fort_drawn_view_y)($a0)
    lh $v1, 0x45($s7)
    addiu $v0, $a0, 0xF0
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A09F4
     slt $v0, $v1, $a0
    bne $v0, $zero, .L800A09F4
     nop
    lui $v0, %hi(fort_drawn_view_x)
    lhu $v0, %lo(fort_drawn_view_x)($v0)
    lh $v1, 0x43($s7)
    addiu $v0, $v0, 0x140
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A09F4
     nop
    lui $v0, %hi(fort_view_x)
    lhu $v0, %lo(fort_view_x)($v0)
    nop
    slt $v0, $v1, $v0
    bne $v0, $zero, .L800A09F4
     nop
    jal PushMatrix
     nop
    addiu $a0, $s3, 0x60
    lhu $v0, 0x31($s7)
    addu $a1, $fp, $zero
    jal RotMatrix
     sh $v0, 0x6A($sp)
    addiu $v0, $s3, 0x50
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addiu $v0, $fp, 0x14
    swc2 $25, 0x0($v0)
    swc2 $26, 0x4($v0)
    swc2 $27, 0x8($v0)
    lw $t7, 0xB0($sp)
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($t7)
    lw $t4, 0x0($fp)
    lw $t5, 0x4($fp)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($fp)
    lw $t5, 0xC($fp)
    lw $t6, 0x10($fp)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($fp)
    lw $t5, 0x18($fp)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($fp)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    addiu $a0, $sp, 0x68
    jal RotMatrix
     addu $a1, $s5, $zero
    jal MulRotMatrix
     addu $a0, $s5, $zero
    addu $a0, $s5, $zero
    jal ScaleMatrix
     addiu $a1, $s3, 0x68
    addiu $v0, $sp, 0x70
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addiu $v0, $s5, 0x14
    swc2 $25, 0x0($v0)
    swc2 $26, 0x4($v0)
    swc2 $27, 0x8($v0)
    lw $t8, 0xB0($sp)
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($t8)
    lw $t4, 0x0($s5)
    lw $t5, 0x4($s5)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($s5)
    lw $t5, 0xC($s5)
    lw $t6, 0x10($s5)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($s5)
    lw $t5, 0x18($s5)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($s5)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    lbu $v0, 0x0($s7)
    nop
    beq $v0, $zero, .L800A08A4
     addu $t0, $zero, $zero
    lhu $t7, 0xA8($sp)
    lui $v1, %hi(fading_fort_unit)
    lh $v1, %lo(fading_fort_unit)($v1)
    sll $v0, $t7, 16
    sra $v0, $v0, 16
    bne $v1, $v0, .L800A08A8
     lui $a3, 0x1F80
    lui $s1, %hi(D_80107C2C)
    addiu $s1, $s1, %lo(D_80107C2C)
    lui $s4, %hi(fort_fading_model)
    lbu $s4, %lo(fort_fading_model)($s4)
    nop
    beq $s4, $zero, .L800A09EC
     addu $s2, $zero, $zero
    lw $t8, 0xB8($sp)
    lw $t7, 0xA0($sp)
    nop
    addu $v0, $t8, $t7
    sll $s6, $v0, 3
.L800A0830:
    addiu $a0, $s1, 0x50
    addiu $a1, $s1, 0x58
    addiu $a2, $s1, 0x60
    addu $s0, $s1, $s6
    addiu $a3, $s0, 0x8
    lw $t8, 0xC0($sp)
    addiu $v0, $s0, 0x14
    sw $v0, 0x10($sp)
    addiu $v0, $s0, 0x20
    sw $v0, 0x14($sp)
    addiu $v0, $sp, 0x8C
    sw $v0, 0x1C($sp)
    addiu $v0, $sp, 0x90
    sw $v0, 0x20($sp)
    jal RotAverageNclip3
     sw $t8, 0x18($sp)
    blez $v0, .L800A0890
     addiu $s2, $s2, 0x1
    addu $a1, $s0, $zero
    lw $a0, 0x8C($sp)
    lw $t7, 0x98($sp)
    sll $a0, $a0, 2
    jal AddPrim
     addu $a0, $t7, $a0
.L800A0890:
    slt $v0, $s2, $s4
    bne $v0, $zero, .L800A0830
     addiu $s1, $s1, 0x68
    j .L800A09EC
     nop
.L800A08A4:
    lui $a3, 0x1F80
.L800A08A8:
    lhu $t8, 0xA8($sp)
    lw $t7, 0x98($sp)
    sll $v0, $t8, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 6
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(fort_models)
    addiu $v0, $v0, %lo(fort_models)
    addu $v1, $v1, $v0
    lui $at, %hi(D_1F800000)
    sw $t7, %lo(D_1F800000)($at)
    lbu $t2, 0x0($v1)
    nop
    beq $t2, $zero, .L800A09EC
     addiu $a2, $v1, 0x4
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lw $t8, 0xA0($sp)
    lui $t3, 0xFF00
    sll $v0, $t8, 3
    subu $v0, $v0, $t8
    sll $v0, $v0, 2
    addu $a1, $a2, $v0
.L800A0910:
    addiu $a0, $a2, 0x38
    addiu $v1, $a2, 0x40
    addiu $v0, $a2, 0x48
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x0($v1)
    lwc2 $3, 0x4($v1)
    lwc2 $4, 0x0($v0)
    lwc2 $5, 0x4($v0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $a3, 0x4
    swc2 $24, 0x0($v0)
    lw $v0, 0x4($a3)
    nop
    blez $v0, .L800A09DC
     addiu $t0, $t0, 0x1
    addiu $a0, $a1, 0x8
    addiu $v1, $a1, 0x10
    addiu $v0, $a1, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addiu $v0, $a3, 0x8
    swc2 $7, 0x0($v0)
    lw $v0, 0x8($a3)
    lw $v1, 0x0($a3)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($a1)
    lw $v0, 0x0($v0)
    and $v1, $v1, $t3
    and $v0, $v0, $t1
    or $v1, $v1, $v0
    sw $v1, 0x0($a1)
    lw $a0, 0x8($a3)
    lw $v0, 0x0($a3)
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    and $v1, $a1, $t1
    and $v0, $v0, $t3
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
.L800A09DC:
    addiu $a1, $a1, 0x50
    slt $v0, $t0, $t2
    bne $v0, $zero, .L800A0910
     addiu $a2, $a2, 0x50
.L800A09EC:
    jal PopMatrix
     nop
.L800A09F4:
    addiu $s7, $s7, 0x78
    lhu $t7, 0xA8($sp)
    nop
    addiu $v0, $t7, 0x1
    sh $v0, 0xA8($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x28
    bne $v0, $zero, .L800A0640
     addiu $s3, $s3, 0x78
    ori $t8, $zero, 0x28
    lw $t7, 0xA0($sp)
    addiu $s1, $sp, 0x80
    sh $t8, 0xA8($sp)
    sll $v0, $t7, 3
    subu $s2, $v0, $t7
.L800A0A34:
    lhu $t8, 0xA8($sp)
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    sll $v0, $t8, 16
    sra $s0, $v0, 16
    sll $v0, $s0, 4
    subu $v0, $v0, $s0
    sll $v0, $v0, 3
    addu $s3, $v0, $v1
    lhu $v0, 0x0($s3)
    nop
    beq $v0, $zero, .L800A0CD4
     addiu $v0, $t8, 0x1
    jal PushMatrix
     nop
    addiu $a0, $s3, 0x60
    lhu $v0, 0x36($s3)
    addu $a1, $fp, $zero
    jal RotMatrix
     sh $v0, 0x6A($sp)
    addiu $v0, $s3, 0x50
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addiu $v0, $fp, 0x14
    swc2 $25, 0x0($v0)
    swc2 $26, 0x4($v0)
    swc2 $27, 0x8($v0)
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($s1)
    lw $t4, 0x0($fp)
    lw $t5, 0x4($fp)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($fp)
    lw $t5, 0xC($fp)
    lw $t6, 0x10($fp)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($fp)
    lw $t5, 0x18($fp)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($fp)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    addiu $a0, $sp, 0x68
    jal RotMatrix
     addu $a1, $s5, $zero
    jal MulRotMatrix
     addu $a0, $s5, $zero
    addu $a0, $s5, $zero
    jal ScaleMatrix
     addiu $a1, $s3, 0x68
    addiu $v0, $sp, 0x70
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addiu $v0, $s5, 0x14
    swc2 $25, 0x0($v0)
    swc2 $26, 0x4($v0)
    swc2 $27, 0x8($v0)
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($s1)
    lw $t4, 0x0($s5)
    lw $t5, 0x4($s5)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($s5)
    lw $t5, 0xC($s5)
    lw $t6, 0x10($s5)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($s5)
    lw $t5, 0x18($s5)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($s5)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    sll $v0, $s0, 6
    addu $v0, $v0, $s0
    sll $v0, $v0, 4
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $v1, %hi(fort_models)
    addiu $v1, $v1, %lo(fort_models)
    addu $v0, $v0, $v1
    addiu $a2, $v0, 0x4
    lw $t7, 0x98($sp)
    addu $t0, $zero, $zero
    lui $at, %hi(D_1F800000)
    sw $t7, %lo(D_1F800000)($at)
    lbu $t2, 0x0($v0)
    nop
    beq $t2, $zero, .L800A0CC0
     lui $a3, %hi(D_1F800000)
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t3, 0xFF00
    sll $v0, $s2, 2
    addu $a1, $a2, $v0
.L800A0BE4:
    addiu $a0, $a2, 0x38
    addiu $v1, $a2, 0x40
    addiu $v0, $a2, 0x48
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x0($v1)
    lwc2 $3, 0x4($v1)
    lwc2 $4, 0x0($v0)
    lwc2 $5, 0x4($v0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $a3, %lo(D_1F800004)
    swc2 $24, 0x0($v0)
    lw $v0, %lo(D_1F800004)($a3)
    nop
    blez $v0, .L800A0CB0
     addiu $t0, $t0, 0x1
    addiu $a0, $a1, 0x8
    addiu $v1, $a1, 0x10
    addiu $v0, $a1, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addiu $v0, $a3, %lo(D_1F800008)
    swc2 $7, 0x0($v0)
    lw $v0, %lo(D_1F800008)($a3)
    lw $v1, %lo(D_1F800000)($a3)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($a1)
    lw $v0, 0x0($v0)
    and $v1, $v1, $t3
    and $v0, $v0, $t1
    or $v1, $v1, $v0
    sw $v1, 0x0($a1)
    lw $a0, %lo(D_1F800008)($a3)
    lw $v0, %lo(D_1F800000)($a3)
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    and $v1, $a1, $t1
    and $v0, $v0, $t3
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
.L800A0CB0:
    addiu $a1, $a1, 0x50
    slt $v0, $t0, $t2
    bne $v0, $zero, .L800A0BE4
     addiu $a2, $a2, 0x50
.L800A0CC0:
    jal PopMatrix
     nop
    lhu $t8, 0xA8($sp)
    nop
    addiu $v0, $t8, 0x1
.L800A0CD4:
    sh $v0, 0xA8($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x34
    bne $v0, $zero, .L800A0A34
     nop
    ori $t7, $zero, 0x43
    addiu $s7, $sp, 0x80
    lw $t8, 0xA0($sp)
    addiu $s6, $sp, 0x88
    sh $t7, 0xA8($sp)
    sll $v0, $t8, 2
    addu $v0, $v0, $t8
    sll $s4, $v0, 3
.L800A0D0C:
    lhu $t7, 0xA8($sp)
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    sll $v0, $t7, 16
    sra $s0, $v0, 16
    sll $v0, $s0, 4
    subu $v0, $v0, $s0
    sll $v0, $v0, 3
    addu $s3, $v0, $v1
    lhu $v0, 0x0($s3)
    nop
    beq $v0, $zero, .L800A10D8
     nop
    jal PushMatrix
     nop
    addiu $a0, $s3, 0x60
    lhu $v0, 0x36($s3)
    addu $a1, $fp, $zero
    jal RotMatrix
     sh $v0, 0x6A($sp)
    addiu $v0, $s3, 0x50
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addiu $v0, $fp, 0x14
    swc2 $25, 0x0($v0)
    swc2 $26, 0x4($v0)
    swc2 $27, 0x8($v0)
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($s7)
    lw $t4, 0x0($fp)
    lw $t5, 0x4($fp)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($fp)
    lw $t5, 0xC($fp)
    lw $t6, 0x10($fp)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($fp)
    lw $t5, 0x18($fp)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($fp)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    addiu $a0, $sp, 0x68
    jal RotMatrix
     addu $a1, $s5, $zero
    jal MulRotMatrix
     addu $a0, $s5, $zero
    addu $a0, $s5, $zero
    jal ScaleMatrix
     addiu $a1, $s3, 0x68
    addiu $v0, $sp, 0x70
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addiu $v0, $s5, 0x14
    swc2 $25, 0x0($v0)
    swc2 $26, 0x4($v0)
    swc2 $27, 0x8($v0)
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($s7)
    lw $t4, 0x0($s5)
    lw $t5, 0x4($s5)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($s5)
    lw $t5, 0xC($s5)
    lw $t6, 0x10($s5)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($s5)
    lw $t5, 0x18($s5)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($s5)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    ori $v0, $zero, 0x43
    beq $s0, $v0, .L800A0F04
     ori $v0, $zero, 0x44
    bne $s0, $v0, .L800A0F90
     nop
    lui $s1, %hi(D_80109150)
    addiu $s1, $s1, %lo(D_80109150)
    lui $s3, %hi(fort_second_marker_model)
    lbu $s3, %lo(fort_second_marker_model)($s3)
    nop
    beq $s3, $zero, .L800A10D0
     addu $s2, $zero, $zero
.L800A0E94:
    addiu $a0, $s1, 0x50
    addiu $a1, $s1, 0x58
    addiu $a2, $s1, 0x60
    addu $s0, $s1, $s4
    addiu $a3, $s0, 0x8
    addiu $v0, $s0, 0x14
    sw $v0, 0x10($sp)
    addiu $v0, $s0, 0x20
    sw $v0, 0x14($sp)
    addiu $v0, $sp, 0x8C
    sw $v0, 0x1C($sp)
    addiu $v0, $sp, 0x90
    sw $s6, 0x18($sp)
    jal RotAverageNclip3
     sw $v0, 0x20($sp)
    blez $v0, .L800A0EF0
     addiu $s2, $s2, 0x1
    addu $a1, $s0, $zero
    lw $a0, 0x8C($sp)
    lw $t8, 0x98($sp)
    sll $a0, $a0, 2
    jal AddPrim
     addu $a0, $t8, $a0
.L800A0EF0:
    slt $v0, $s2, $s3
    bne $v0, $zero, .L800A0E94
     addiu $s1, $s1, 0x68
    j .L800A10D0
     nop
.L800A0F04:
    lui $s1, %hi(D_8010A674)
    addiu $s1, $s1, %lo(D_8010A674)
    lui $s3, %hi(fort_first_marker_model)
    lbu $s3, %lo(fort_first_marker_model)($s3)
    nop
    beq $s3, $zero, .L800A10D0
     addu $s2, $zero, $zero
.L800A0F20:
    addiu $a0, $s1, 0x50
    addiu $a1, $s1, 0x58
    addiu $a2, $s1, 0x60
    addu $s0, $s1, $s4
    addiu $a3, $s0, 0x8
    addiu $v0, $s0, 0x14
    sw $v0, 0x10($sp)
    addiu $v0, $s0, 0x20
    sw $v0, 0x14($sp)
    addiu $v0, $sp, 0x8C
    sw $v0, 0x1C($sp)
    addiu $v0, $sp, 0x90
    sw $s6, 0x18($sp)
    jal RotAverageNclip3
     sw $v0, 0x20($sp)
    blez $v0, .L800A0F7C
     addiu $s2, $s2, 0x1
    addu $a1, $s0, $zero
    lw $a0, 0x8C($sp)
    lw $t7, 0x98($sp)
    sll $a0, $a0, 2
    jal AddPrim
     addu $a0, $t7, $a0
.L800A0F7C:
    slt $v0, $s2, $s3
    bne $v0, $zero, .L800A0F20
     addiu $s1, $s1, 0x68
    j .L800A10D0
     nop
.L800A0F90:
    sll $v0, $s0, 6
    addu $v0, $v0, $s0
    sll $v0, $v0, 4
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $v1, %hi(fort_models)
    addiu $v1, $v1, %lo(fort_models)
    addu $v0, $v0, $v1
    addiu $a2, $v0, 0x4
    lw $t8, 0x98($sp)
    addu $t0, $zero, $zero
    lui $at, %hi(D_1F800000)
    sw $t8, %lo(D_1F800000)($at)
    lbu $t2, 0x0($v0)
    nop
    beq $t2, $zero, .L800A10D0
     lui $a3, %hi(D_1F800000)
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lw $t7, 0xA0($sp)
    lui $t3, 0xFF00
    sll $v0, $t7, 3
    subu $v0, $v0, $t7
    sll $v0, $v0, 2
    addu $a1, $a2, $v0
.L800A0FF4:
    addiu $a0, $a2, 0x38
    addiu $v1, $a2, 0x40
    addiu $v0, $a2, 0x48
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x0($v1)
    lwc2 $3, 0x4($v1)
    lwc2 $4, 0x0($v0)
    lwc2 $5, 0x4($v0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $a3, %lo(D_1F800004)
    swc2 $24, 0x0($v0)
    lw $v0, %lo(D_1F800004)($a3)
    nop
    blez $v0, .L800A10C0
     addiu $t0, $t0, 0x1
    addiu $a0, $a1, 0x8
    addiu $v1, $a1, 0x10
    addiu $v0, $a1, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addiu $v0, $a3, %lo(D_1F800008)
    swc2 $7, 0x0($v0)
    lw $v0, %lo(D_1F800008)($a3)
    lw $v1, %lo(D_1F800000)($a3)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($a1)
    lw $v0, 0x0($v0)
    and $v1, $v1, $t3
    and $v0, $v0, $t1
    or $v1, $v1, $v0
    sw $v1, 0x0($a1)
    lw $a0, %lo(D_1F800008)($a3)
    lw $v0, %lo(D_1F800000)($a3)
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    and $v1, $a1, $t1
    and $v0, $v0, $t3
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
.L800A10C0:
    addiu $a1, $a1, 0x50
    slt $v0, $t0, $t2
    bne $v0, $zero, .L800A0FF4
     addiu $a2, $a2, 0x50
.L800A10D0:
    jal PopMatrix
     nop
.L800A10D8:
    lhu $t8, 0xA8($sp)
    nop
    addiu $v0, $t8, 0x1
    sh $v0, 0xA8($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x46
    bne $v0, $zero, .L800A0D0C
     ori $v0, $zero, 0xF
    lui $v1, %hi(fort_state)
    lw $v1, %lo(fort_state)($v1)
    nop
    bne $v1, $v0, .L800A1120
     nop
    lw $a0, 0x98($sp)
    lw $a1, 0xA0($sp)
    jal DrawFortListShade
     nop
.L800A1120:
    jal PopMatrix
     nop
    lw $ra, 0x11C($sp)
    lw $fp, 0x118($sp)
    lw $s7, 0x114($sp)
    lw $s6, 0x110($sp)
    lw $s5, 0x10C($sp)
    lw $s4, 0x108($sp)
    lw $s3, 0x104($sp)
    lw $s2, 0x100($sp)
    lw $s1, 0xFC($sp)
    lw $s0, 0xF8($sp)
    addiu $sp, $sp, 0x120
    jr $ra
     nop

# @routine condor 800A115C DrawHireWheel
# WHAT IT DOES: Draws the ring of units that can be hired, while one is being chosen.
# HOW: The ring has a matrix of its own, and the eleven slots from 52 on are drawn on it. The deepest place used is
#      kept. A unit that comes in a group shows up to three more pictures, slots 64 to 66; a table gives each its
#      model, 0 for none, and its place. Last comes the picture behind the ring. A bug of the original: the pointer
#      to the camera's matrix is never set.
# Entry: the list of packets, the draw buffer's number. Exit: fort_draw_depth is the deepest place.
.section .text.DrawHireWheel, "ax", @progbits
.globl DrawHireWheel
DrawHireWheel:
    addiu $sp, $sp, -0xE0
    sw $fp, 0xD8($sp)
    addu $fp, $a0, $zero
    sw $s7, 0xD4($sp)
    addu $s7, $a1, $zero
    addiu $a3, $sp, 0x68
    lui $a2, %hi(D_800A0000)
    addiu $a2, $a2, %lo(D_800A0000)
    or $v0, $a3, $a2
    andi $v0, $v0, 0x3
    sw $ra, 0xDC($sp)
    sw $s6, 0xD0($sp)
    sw $s5, 0xCC($sp)
    sw $s4, 0xC8($sp)
    sw $s3, 0xC4($sp)
    sw $s2, 0xC0($sp)
    sw $s1, 0xBC($sp)
    beq $v0, $zero, .L800A1200
     sw $s0, 0xB8($sp)
    addiu $t0, $a2, 0x30
.L800A11AC:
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
    bne $a2, $t0, .L800A11AC
     addiu $a3, $a3, 0x10
    j .L800A1230
     nop
.L800A1200:
    addiu $t0, $a2, 0x30
.L800A1204:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L800A1204
     addiu $a3, $a3, 0x10
.L800A1230:
    lwl $v0, 0x3($a2)
    lwr $v0, 0x0($a2)
    lh $v1, 0x4($a2)
    swl $v0, 0x3($a3)
    swr $v0, 0x0($a3)
    sh $v1, 0x4($a3)
    lui $v1, %hi(fort_state)
    lw $v1, %lo(fort_state)($v1)
    ori $v0, $zero, 0x7
    bne $v1, $v0, .L800A1A4C
     nop
    jal PushMatrix
     nop
    lui $a0, %hi(fort_camera_turn)
    addiu $a0, $a0, %lo(fort_camera_turn)
    addu $a1, $s1, $zero
    lui $s0, %hi(fort_camera_place)
    addiu $s0, $s0, %lo(fort_camera_place)
    sh $zero, 0x0($a0)
    lui $at, %hi(D_8012C6DE)
    sh $zero, %lo(D_8012C6DE)($at)
    lui $at, %hi(D_8012C6E0)
    sh $zero, %lo(D_8012C6E0)($at)
    lui $at, %hi(fort_second_turn)
    sh $zero, %lo(fort_second_turn)($at)
    lui $at, %hi(D_8012C6E6)
    sh $zero, %lo(D_8012C6E6)($at)
    lui $at, %hi(D_8012C6E8)
    sh $zero, %lo(D_8012C6E8)($at)
    sw $zero, 0x0($s0)
    lui $at, %hi(D_8012C6F0)
    sw $zero, %lo(D_8012C6F0)($at)
    lui $at, %hi(D_8012C6F4)
    sw $zero, %lo(D_8012C6F4)($at)
    sh $zero, 0x50($sp)
    sh $zero, 0x52($sp)
    sh $zero, 0x54($sp)
    sh $zero, 0x58($sp)
    sh $zero, 0x5A($sp)
    jal RotMatrix
     sh $zero, 0x5C($sp)
    addu $a0, $s1, $zero
    jal TransMatrix
     addu $a1, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $v0, %hi(hire_ring_height)
    lhu $v0, %lo(hire_ring_height)($v0)
    sh $zero, 0x60($sp)
    sh $zero, 0x62($sp)
    jal PushMatrix
     sh $v0, 0x64($sp)
    lui $a1, %hi(hire_ring_matrix)
    lw $a1, %lo(hire_ring_matrix)($a1)
    lui $a0, %hi(hire_ring_turn)
    addiu $a0, $a0, %lo(hire_ring_turn)
    jal RotMatrix
     nop
    lui $a0, %hi(hire_ring_matrix)
    lw $a0, %lo(hire_ring_matrix)($a0)
    lui $a1, %hi(hire_ring_scale)
    addiu $a1, $a1, %lo(hire_ring_scale)
    jal ScaleMatrix
     nop
    addiu $s3, $sp, 0x10
    addiu $s2, $sp, 0x30
    addiu $v0, $sp, 0x60
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    lui $v0, %hi(hire_ring_matrix)
    lw $v0, %lo(hire_ring_matrix)($v0)
    nop
    addiu $v0, $v0, 0x14
    swc2 $25, 0x0($v0)
    swc2 $26, 0x4($v0)
    swc2 $27, 0x8($v0)
    addiu $v0, $sp, 0xA0
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($v0)
    lui $t7, %hi(hire_ring_matrix)
    lw $t7, %lo(hire_ring_matrix)($t7)
    nop
    lw $t4, 0x0($t7)
    lw $t5, 0x4($t7)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($t7)
    lw $t5, 0xC($t7)
    lw $t6, 0x10($t7)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($t7)
    lw $t5, 0x18($t7)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($t7)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    ori $s5, $zero, 0x34
    addu $s4, $v0, $zero
    sll $v0, $s7, 3
    subu $s6, $v0, $s7
    sll $v0, $s5, 16
.L800A13E4:
    sra $s1, $v0, 16
    sll $v0, $s1, 4
    subu $v0, $v0, $s1
    sll $v0, $v0, 3
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    addu $s0, $v0, $v1
    lhu $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L800A1694
     addiu $v0, $s5, 0x1
    jal PushMatrix
     nop
    addiu $a0, $s0, 0x60
    lhu $v0, 0x36($s0)
    addu $a1, $s3, $zero
    jal RotMatrix
     sh $v0, 0x52($sp)
    addiu $v0, $s0, 0x50
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addiu $v0, $s3, 0x14
    swc2 $25, 0x0($v0)
    swc2 $26, 0x4($v0)
    swc2 $27, 0x8($v0)
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($s4)
    lw $t4, 0x0($s3)
    lw $t5, 0x4($s3)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($s3)
    lw $t5, 0xC($s3)
    lw $t6, 0x10($s3)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($s3)
    lw $t5, 0x18($s3)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($s3)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    addiu $a0, $sp, 0x50
    jal RotMatrix
     addu $a1, $s2, $zero
    jal MulRotMatrix
     addu $a0, $s2, $zero
    addu $a0, $s2, $zero
    jal ScaleMatrix
     addiu $a1, $s0, 0x68
    addiu $v0, $sp, 0x58
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addiu $v0, $s2, 0x14
    swc2 $25, 0x0($v0)
    swc2 $26, 0x4($v0)
    swc2 $27, 0x8($v0)
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($s4)
    lw $t4, 0x0($s2)
    lw $t5, 0x4($s2)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($s2)
    lw $t5, 0xC($s2)
    lw $t6, 0x10($s2)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($s2)
    lw $t5, 0x18($s2)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($s2)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    sll $v0, $s1, 6
    addu $v0, $v0, $s1
    sll $v0, $v0, 4
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $v1, %hi(fort_models)
    addiu $v1, $v1, %lo(fort_models)
    addu $v0, $v0, $v1
    addiu $a2, $v0, 0x4
    addu $t0, $zero, $zero
    lui $at, %hi(D_1F800000)
    sw $fp, %lo(D_1F800000)($at)
    lbu $t2, 0x0($v0)
    nop
    beq $t2, $zero, .L800A1664
     lui $a3, %hi(D_1F800008)
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t3, 0xFF00
    sll $v0, $s6, 2
    addu $a1, $a2, $v0
.L800A1588:
    addiu $a0, $a2, 0x38
    addiu $v1, $a2, 0x40
    addiu $v0, $a2, 0x48
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x0($v1)
    lwc2 $3, 0x4($v1)
    lwc2 $4, 0x0($v0)
    lwc2 $5, 0x4($v0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $a3, %lo(D_1F800004)
    swc2 $24, 0x0($v0)
    lw $v0, %lo(D_1F800004)($a3)
    nop
    blez $v0, .L800A1654
     addiu $t0, $t0, 0x1
    addiu $a0, $a1, 0x8
    addiu $v1, $a1, 0x10
    addiu $v0, $a1, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addiu $v0, $a3, %lo(D_1F800008)
    swc2 $7, 0x0($v0)
    lw $v0, %lo(D_1F800008)($a3)
    lw $v1, %lo(D_1F800000)($a3)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($a1)
    lw $v0, 0x0($v0)
    and $v1, $v1, $t3
    and $v0, $v0, $t1
    or $v1, $v1, $v0
    sw $v1, 0x0($a1)
    lw $a0, %lo(D_1F800008)($a3)
    lw $v0, %lo(D_1F800000)($a3)
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    and $v1, $a1, $t1
    and $v0, $v0, $t3
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
.L800A1654:
    addiu $a1, $a1, 0x50
    slt $v0, $t0, $t2
    bne $v0, $zero, .L800A1588
     addiu $a2, $a2, 0x50
.L800A1664:
    lw $v1, %lo(D_1F800008)($a3)
    lui $v0, %hi(fort_draw_depth)
    lw $v0, %lo(fort_draw_depth)($v0)
    nop
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800A1688
     nop
    lui $at, %hi(fort_draw_depth)
    sw $v1, %lo(fort_draw_depth)($at)
.L800A1688:
    jal PopMatrix
     nop
    addiu $v0, $s5, 0x1
.L800A1694:
    addu $s5, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3F
    bne $v0, $zero, .L800A13E4
     sll $v0, $s5, 16
    jal PopMatrix
     addu $s4, $zero, $zero
    lui $v0, %hi(hire_group)
    lh $v0, %lo(hire_group)($v0)
    nop
    beq $v0, $zero, .L800A19CC
     sll $v0, $s7, 3
    ori $s5, $zero, 0x40
    addiu $s6, $sp, 0xA0
    subu $s7, $v0, $s7
    sll $v0, $s5, 16
.L800A16D8:
    sra $s1, $v0, 16
    sll $v0, $s1, 4
    subu $v0, $v0, $s1
    sll $v0, $v0, 3
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    addu $s0, $v0, $v1
    sll $a0, $s4, 1
    addu $a0, $a0, $s4
    lui $v1, %hi(hire_group)
    lh $v1, %lo(hire_group)($v1)
    addiu $s4, $s4, 0x1
    addiu $v1, $v1, -0x1
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    lhu $v1, 0x0($s0)
    nop
    beq $v1, $zero, .L800A19B0
     addu $v0, $v0, $a0
    sll $v1, $v0, 1
    addu $v0, $sp, $v1
    lh $v0, 0x68($v0)
    nop
    beq $v0, $zero, .L800A19B4
     addiu $v0, $s5, 0x1
    addu $v0, $sp, $v1
    lhu $v0, 0x6A($v0)
    nop
    sh $v0, 0x50($s0)
    addu $v0, $sp, $v1
    lhu $v0, 0x6C($v0)
    jal PushMatrix
     sh $v0, 0x52($s0)
    addiu $a0, $s0, 0x60
    lhu $v0, 0x36($s0)
    addu $a1, $s3, $zero
    jal RotMatrix
     sh $v0, 0x52($sp)
    addiu $v0, $s0, 0x50
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addiu $v0, $s3, 0x14
    swc2 $25, 0x0($v0)
    swc2 $26, 0x4($v0)
    swc2 $27, 0x8($v0)
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($s6)
    lw $t4, 0x0($s3)
    lw $t5, 0x4($s3)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($s3)
    lw $t5, 0xC($s3)
    lw $t6, 0x10($s3)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($s3)
    lw $t5, 0x18($s3)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($s3)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    addiu $a0, $sp, 0x50
    jal RotMatrix
     addu $a1, $s2, $zero
    jal MulRotMatrix
     addu $a0, $s2, $zero
    addu $a0, $s2, $zero
    jal ScaleMatrix
     addiu $a1, $s0, 0x68
    addiu $v0, $sp, 0x58
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addiu $v0, $s2, 0x14
    swc2 $25, 0x0($v0)
    swc2 $26, 0x4($v0)
    swc2 $27, 0x8($v0)
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($s6)
    lw $t4, 0x0($s2)
    lw $t5, 0x4($s2)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($s2)
    lw $t5, 0xC($s2)
    lw $t6, 0x10($s2)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($s2)
    lw $t5, 0x18($s2)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($s2)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    sll $v0, $s1, 6
    addu $v0, $v0, $s1
    sll $v0, $v0, 4
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $v1, %hi(fort_models)
    addiu $v1, $v1, %lo(fort_models)
    addu $v0, $v0, $v1
    addiu $a2, $v0, 0x4
    addu $t0, $zero, $zero
    lui $at, %hi(D_1F800000)
    sw $fp, %lo(D_1F800000)($at)
    lbu $t2, 0x0($v0)
    nop
    beq $t2, $zero, .L800A19A8
     lui $a3, %hi(D_1F800000)
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t3, 0xFF00
    sll $v0, $s7, 2
    addu $a1, $a2, $v0
.L800A18CC:
    addiu $a0, $a2, 0x38
    addiu $v1, $a2, 0x40
    addiu $v0, $a2, 0x48
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x0($v1)
    lwc2 $3, 0x4($v1)
    lwc2 $4, 0x0($v0)
    lwc2 $5, 0x4($v0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    nop
    nop
    .word 0x4B400006         # cop2 0x1400006
    addiu $v0, $a3, %lo(D_1F800004)
    swc2 $24, 0x0($v0)
    lw $v0, %lo(D_1F800004)($a3)
    nop
    blez $v0, .L800A1998
     addiu $t0, $t0, 0x1
    addiu $a0, $a1, 0x8
    addiu $v1, $a1, 0x10
    addiu $v0, $a1, 0x18
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addiu $v0, $a3, %lo(D_1F800008)
    swc2 $7, 0x0($v0)
    lw $v0, %lo(D_1F800008)($a3)
    lw $v1, %lo(D_1F800000)($a3)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($a1)
    lw $v0, 0x0($v0)
    and $v1, $v1, $t3
    and $v0, $v0, $t1
    or $v1, $v1, $v0
    sw $v1, 0x0($a1)
    lw $a0, %lo(D_1F800008)($a3)
    lw $v0, %lo(D_1F800000)($a3)
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    and $v1, $a1, $t1
    and $v0, $v0, $t3
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
.L800A1998:
    addiu $a1, $a1, 0x50
    slt $v0, $t0, $t2
    bne $v0, $zero, .L800A18CC
     addiu $a2, $a2, 0x50
.L800A19A8:
    jal PopMatrix
     nop
.L800A19B0:
    addiu $v0, $s5, 0x1
.L800A19B4:
    addu $s5, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x43
    bne $v0, $zero, .L800A16D8
     sll $v0, $s5, 16
.L800A19CC:
    jal PopMatrix
     nop
    ori $v1, $zero, 0x30
    ori $a0, $zero, 0x5F
    lui $v0, %hi(fort_current_buffer)
    lw $v0, %lo(fort_current_buffer)($v0)
    ori $a2, $zero, 0xFF
    addiu $a1, $v0, 0x6974
    sb $v1, 0x6981($v0)
    sb $v1, 0x6989($v0)
    ori $v1, $zero, 0x6F
    sb $a0, 0x6988($v0)
    sb $a0, 0x6998($v0)
    ori $a0, $zero, 0xA0
    sb $zero, 0x6980($v0)
    sb $zero, 0x6990($v0)
    sb $v1, 0x6991($v0)
    sb $v1, 0x6999($v0)
    sh $a0, 0x697C($v0)
    sh $a0, 0x698C($v0)
    lui $a0, %hi(fort_current_buffer)
    lw $a0, %lo(fort_current_buffer)($a0)
    ori $v1, $zero, 0x88
    sh $v1, 0x697E($v0)
    sh $v1, 0x6986($v0)
    ori $v1, $zero, 0xC7
    sh $a2, 0x6984($v0)
    sh $v1, 0x698E($v0)
    sh $a2, 0x6994($v0)
    sh $v1, 0x6996($v0)
    jal AddPrim
     addiu $a0, $a0, 0x70
.L800A1A4C:
    lw $ra, 0xDC($sp)
    lw $fp, 0xD8($sp)
    lw $s7, 0xD4($sp)
    lw $s6, 0xD0($sp)
    lw $s5, 0xCC($sp)
    lw $s4, 0xC8($sp)
    lw $s3, 0xC4($sp)
    lw $s2, 0xC0($sp)
    lw $s1, 0xBC($sp)
    lw $s0, 0xB8($sp)
    addiu $sp, $sp, 0xE0
    jr $ra
     nop
