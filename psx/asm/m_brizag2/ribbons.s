# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_brizag2 801B498C RunIce3AllRibbon
# WHAT IT DOES: Draws one ribbon that runs round the targets.
# HOW: Three points, middle and both edges, are turned from step to step, and each step is two shaded faces. The colours are taken towards those of
#      the half way point and back. The whole ribbon comes in from black within six frames and goes back to it at the end. It gets longer
#      with each frame; once it is as long as it may be, it moves on. Its faces count as faces of models read and drawn.
# Entry: nothing; the running task holds all numbers of the ribbon. Exit: the packet pointer moves on.
.section .text.RunIce3AllRibbon, "ax", @progbits
.globl RunIce3AllRibbon
RunIce3AllRibbon:
    addiu $sp, $sp, -0x90
    lui $a0, 0x1F80
    lui $a1, 0x1F80
    sw $s0, 0x68($sp)
    lui $s0, %hi(D_1F8000A0)
    sw $s3, 0x74($sp)
    lui $s3, %hi(ice3_all_next_packet)
    lw $s3, %lo(ice3_all_next_packet)($s3)
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x8C($sp)
    sw $fp, 0x88($sp)
    sw $s7, 0x84($sp)
    sw $s6, 0x80($sp)
    sw $s5, 0x7C($sp)
    sw $s4, 0x78($sp)
    sw $s2, 0x70($sp)
    sw $s1, 0x6C($sp)
    sh $zero, %lo(D_1F800000)($s0)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0x6($s1)
    lui $at, %hi(D_1F800004)
    sh $zero, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800002)
    sh $v0, %lo(D_1F800002)($at)
    jal RotMatrix
     ori $a1, $a1, 0x10
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a1, 0x1F80
    ori $a1, $a1, 0x10
    lui $v0, %hi(ice3_all_targets_middle)
    lh $v0, %lo(ice3_all_targets_middle)($v0)
    lui $a2, 0x1F80
    lui $at, %hi(D_1F800024)
    sw $v0, %lo(D_1F800024)($at)
    lh $v1, 0x4($s1)
    lui $v0, %hi(D_801EA274)
    lh $v0, %lo(D_801EA274)($v0)
    nop
    lui $at, %hi(D_1F80002C)
    sw $v0, %lo(D_1F80002C)($at)
    lui $at, %hi(D_1F800028)
    sw $v1, %lo(D_1F800028)($at)
    jal CompMatrix
     ori $a2, $a2, 0x10
    lui $a0, 0x1F80
    ori $a0, $a0, 0x8
    lui $a1, 0x1F80
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lhu $v0, 0x10($s1)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    jal RotMatrix
     ori $a1, $a1, 0x30
    lhu $v0, 0x18($s1)
    lui $at, %hi(D_1F80005A)
    sh $zero, %lo(D_1F80005A)($at)
    lui $at, %hi(D_1F80005C)
    sh $zero, %lo(D_1F80005C)($at)
    lui $at, %hi(D_1F800058)
    sh $v0, %lo(D_1F800058)($at)
    lhu $v0, 0x18($s1)
    lhu $v1, 0x1C($s1)
    nop
    subu $v0, $v0, $v1
    subu $v0, $v0, $v1
    lui $at, %hi(D_1F800068)
    sh $v0, %lo(D_1F800068)($at)
    lhu $v0, 0x1A($s1)
    lui $at, %hi(D_1F80006C)
    sh $zero, %lo(D_1F80006C)($at)
    subu $v0, $zero, $v0
    lui $at, %hi(D_1F80006A)
    sh $v0, %lo(D_1F80006A)($at)
    lhu $v0, 0x18($s1)
    lhu $v1, 0x1C($s1)
    nop
    subu $v0, $v0, $v1
    lui $at, %hi(D_1F800078)
    sh $v0, %lo(D_1F800078)($at)
    lhu $v0, 0x1A($s1)
    lui $at, %hi(D_1F80007C)
    sh $zero, %lo(D_1F80007C)($at)
    lui $at, %hi(D_1F80007A)
    sh $v0, %lo(D_1F80007A)($at)
    lh $a0, 0x1E($s1)
    lh $a1, 0x1E($s1)
    lh $v0, 0x1E($s1)
    lh $v1, 0x1E($s1)
    lh $a2, 0x2($s1)
    lh $a3, 0x14($s1)
    sll $a0, $a0, 2
    sll $a1, $a1, 2
    sll $v0, $v0, 2
    sll $v1, $v1, 2
    lui $at, %hi(D_801D8E38)
    addiu $at, $at, %lo(D_801D8E38)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    lui $at, %hi(ice3_all_ribbon_colours)
    addiu $at, $at, %lo(ice3_all_ribbon_colours)
    addu $at, $at, $a0
    lw $a0, 0x0($at)
    lui $at, %hi(D_801D8E34)
    addiu $at, $at, %lo(D_801D8E34)
    addu $at, $at, $a1
    lw $a1, 0x0($at)
    lui $at, %hi(D_801D8E3C)
    addiu $at, $at, %lo(D_801D8E3C)
    addu $at, $at, $v1
    lw $v1, 0x0($at)
    lui $at, %hi(D_1F800088)
    sw $v0, %lo(D_1F800088)($at)
    slt $v0, $a2, $a3
    lui $at, %hi(D_1F800080)
    sw $a0, %lo(D_1F800080)($at)
    lui $at, %hi(D_1F800084)
    sw $a1, %lo(D_1F800084)($at)
    lui $at, %hi(D_1F80008C)
    sw $v1, %lo(D_1F80008C)($at)
    bne $v0, $zero, .L801B4BE0
     slti $v0, $a2, 0x6
    lh $v1, 0x16($s1)
    ori $v0, $zero, 0x1000
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B4BA8
     nop
    break 7
.L801B4BA8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B4BC0
     lui $at, 0x8000
    bne $v0, $at, .L801B4BC0
     nop
    break 6
.L801B4BC0:
    mflo $v0
    subu $v1, $a2, $a3
    mult $v0, $v1
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    mflo $s2
    j .L801B4C14
     addu $a2, $zero, $zero
.L801B4BE0:
    beq $v0, $zero, .L801B4C78
     sll $v0, $a2, 2
    addu $v0, $v0, $a2
    sll $v1, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    sll $v0, $v0, 1
    ori $v1, $zero, 0x1000
    subu $s2, $v1, $v0
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
.L801B4C14:
    jal SetFarColor
     nop
    lui $t0, 0x1F80
    ori $t0, $t0, 0x80
    lui $v1, 0x1F80
    ori $v1, $v1, 0x84
    lui $v0, 0x1F80
    ori $v0, $v0, 0x88
    lui $a0, 0x1F80
    ori $a0, $a0, 0x80
    lui $a1, 0x1F80
    ori $a1, $a1, 0x84
    lui $a2, 0x1F80
    ori $a2, $a2, 0x88
    addu $a3, $s2, $zero
    sw $t0, 0x10($sp)
    sw $v1, 0x14($sp)
    jal DpqColor3
     sw $v0, 0x18($sp)
    lui $a0, 0x1F80
    ori $a0, $a0, 0x8C
    addu $a1, $s2, $zero
    lui $a2, 0x1F80
    jal DpqColor
     ori $a2, $a2, 0x8C
.L801B4C78:
    lwl $v0, %lo(D_1F800083)($s0)
    lwr $v0, %lo(D_1F800080)($s0)
    nop
    swl $v0, %lo(D_1F800093)($s0)
    swr $v0, %lo(D_1F800090)($s0)
    lwl $v0, %lo(D_1F80008B)($s0)
    lwr $v0, %lo(D_1F800088)($s0)
    nop
    swl $v0, %lo(D_1F800097)($s0)
    swr $v0, %lo(D_1F800094)($s0)
    lhu $v0, 0xA($s1)
    nop
    sll $v0, $v0, 16
    sra $t9, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $t9, $v0
    sra $t1, $v0, 1
    addiu $v0, $s0, %lo(D_1F800010)
    lw $t4, 0x14($v0)
    lw $t5, 0x18($v0)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($v0)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    blez $t9, .L801B5164
     addu $a3, $zero, $zero
    addiu $s5, $s0, %lo(D_1F800050)
    addiu $s6, $s0, %lo(D_1F800058)
    addiu $s4, $s0, %lo(D_1F800060)
    addiu $t8, $s0, %lo(D_1F8000A8)
    sw $s5, 0x60($sp)
    addiu $s5, $s0, %lo(D_1F800070)
    addiu $fp, $s0, %lo(D_1F800078)
    lui $s7, 0x3A00
    lui $t0, 0xFF
    ori $t0, $t0, 0xFFFF
    lui $t7, 0xFF00
    addiu $a2, $s3, 0x24
    addiu $t3, $s3, 0x34
    addiu $t2, $s3, 0x2C
    sw $s6, 0x38($sp)
    sw $s4, 0x58($sp)
    sw $s5, 0x50($sp)
.L801B4D24:
    lwl $v0, %lo(D_1F80005B)($s0)
    lwr $v0, %lo(D_1F800058)($s0)
    lwl $v1, %lo(D_1F80005F)($s0)
    lwr $v1, %lo(D_1F80005C)($s0)
    swl $v0, %lo(D_1F800053)($s0)
    swr $v0, %lo(D_1F800050)($s0)
    swl $v1, %lo(D_1F800057)($s0)
    swr $v1, %lo(D_1F800054)($s0)
    addiu $v0, $s0, %lo(D_1F800030)
    lw $t4, 0x0($v0)
    lw $t5, 0x4($v0)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($v0)
    lw $t5, 0xC($v0)
    lw $t6, 0x10($v0)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $s6, 0x60($sp)
    nop
    lwc2 $0, 0x0($s6)
    lwc2 $1, 0x4($s6)
    nop
    nop
    .word 0x4A486012         # cop2 0x0486012
    lwl $v0, %lo(D_1F80006B)($s0)
    lwr $v0, %lo(D_1F800068)($s0)
    lwl $v1, %lo(D_1F80006F)($s0)
    lwr $v1, %lo(D_1F80006C)($s0)
    swl $v0, %lo(D_1F800063)($s0)
    swr $v0, %lo(D_1F800060)($s0)
    swl $v1, %lo(D_1F800067)($s0)
    swr $v1, %lo(D_1F800064)($s0)
    swc2 $25, 0x0($t8)
    swc2 $26, 0x4($t8)
    swc2 $27, 0x8($t8)
    lw $s4, 0x58($sp)
    nop
    lwc2 $0, 0x0($s4)
    lwc2 $1, 0x4($s4)
    nop
    nop
    .word 0x4A486012         # cop2 0x0486012
    lhu $v0, %lo(D_1F8000A8)($s0)
    lhu $v1, %lo(D_1F8000AC)($s0)
    lhu $a0, %lo(D_1F8000B0)($s0)
    sh $v0, %lo(D_1F800058)($s0)
    sh $v1, %lo(D_1F80005A)($s0)
    sh $a0, %lo(D_1F80005C)($s0)
    lwl $v0, %lo(D_1F80007B)($s0)
    lwr $v0, %lo(D_1F800078)($s0)
    lwl $v1, %lo(D_1F80007F)($s0)
    lwr $v1, %lo(D_1F80007C)($s0)
    swl $v0, %lo(D_1F800073)($s0)
    swr $v0, %lo(D_1F800070)($s0)
    swl $v1, %lo(D_1F800077)($s0)
    swr $v1, %lo(D_1F800074)($s0)
    swc2 $25, 0x0($t8)
    swc2 $26, 0x4($t8)
    swc2 $27, 0x8($t8)
    lw $s5, 0x50($sp)
    nop
    lwc2 $0, 0x0($s5)
    lwc2 $1, 0x4($s5)
    nop
    nop
    .word 0x4A486012         # cop2 0x0486012
    lhu $v0, %lo(D_1F8000A8)($s0)
    lhu $v1, %lo(D_1F8000AC)($s0)
    lhu $a0, %lo(D_1F8000B0)($s0)
    sh $v0, %lo(D_1F800068)($s0)
    sh $v1, %lo(D_1F80006A)($s0)
    sh $a0, %lo(D_1F80006C)($s0)
    swc2 $25, 0x0($t8)
    swc2 $26, 0x4($t8)
    swc2 $27, 0x8($t8)
    lhu $v0, %lo(D_1F8000A8)($s0)
    lhu $v1, %lo(D_1F8000AC)($s0)
    lhu $a0, %lo(D_1F8000B0)($s0)
    sh $v0, %lo(D_1F800078)($s0)
    addiu $v0, $s0, %lo(D_1F800010)
    sh $v1, %lo(D_1F80007A)($s0)
    sh $a0, %lo(D_1F80007C)($s0)
    lw $t4, 0x0($v0)
    lw $t5, 0x4($v0)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($v0)
    lw $t5, 0xC($v0)
    lw $t6, 0x10($v0)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $s4, 0x38($sp)
    lwc2 $0, 0x0($s6)
    lwc2 $1, 0x4($s6)
    lwc2 $2, 0x0($s4)
    lwc2 $3, 0x4($s4)
    lwc2 $4, 0x0($fp)
    lwc2 $5, 0x4($fp)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    slt $v0, $a3, $t1
    bne $v0, $zero, .L801B4ED4
     addiu $v0, $a3, 0x1
    subu $v0, $t9, $a3
.L801B4ED4:
    sll $v0, $v0, 12
    div $zero, $v0, $t1
    bne $t1, $zero, .L801B4EE8
     nop
    break 7
.L801B4EE8:
    addiu $at, $zero, -0x1
    bne $t1, $at, .L801B4F00
     lui $at, 0x8000
    bne $v0, $at, .L801B4F00
     nop
    break 6
.L801B4F00:
    mflo $s2
    addiu $v0, $a2, 0x20
    swc2 $12, 0x0($t2)
    swc2 $13, 0x0($t3)
    swc2 $14, 0x0($v0)
    addiu $v0, $s0, %lo(D_1F800068)
    lw $s5, 0x58($sp)
    lw $s6, 0x50($sp)
    lwc2 $0, 0x0($s5)
    lwc2 $1, 0x4($s5)
    lwc2 $2, 0x0($v0)
    lwc2 $3, 0x4($v0)
    lwc2 $4, 0x0($s6)
    lwc2 $5, 0x4($s6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    ori $v1, $zero, 0x8
    lw $a0, 0x8($a2)
    lw $a1, 0x10($a2)
    ori $v0, $zero, 0x38
    sb $v1, -0x21($a2)
    sb $v1, 0x3($a2)
    addiu $v1, $s3, 0x10
    sb $v0, -0x1D($a2)
    sb $v0, 0x7($a2)
    addiu $v0, $a2, 0x18
    sw $a0, -0xC($a2)
    addiu $a0, $s3, 0x8
    sw $a1, -0x4($a2)
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addiu $v0, $s0, %lo(D_1F8000A0)
    swc2 $7, 0x0($v0)
    lbu $s4, %lo(D_1F800084)($s0)
    lbu $s5, %lo(D_1F800085)($s0)
    lbu $s6, %lo(D_1F800086)($s0)
    sll $t4, $s4, 4
    sll $t5, $s5, 4
    sll $t6, $s6, 4
    .word 0x48CCA800         # ctc2 $t4, $21
    .word 0x48CDB000         # ctc2 $t5, $22
    .word 0x48CEB800         # ctc2 $t6, $23
    addiu $v0, $s0, %lo(D_1F800080)
    lwc2 $6, 0x0($v0)
    mtc2 $s2, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    lw $v0, %lo(D_1F800090)($s0)
    nop
    or $v0, $v0, $s7
    sw $v0, -0x20($a2)
    lw $v0, %lo(D_1F800094)($s0)
    nop
    sw $v0, -0x10($a2)
    lw $v0, %lo(D_1F800094)($s0)
    nop
    or $v0, $v0, $s7
    sw $v0, 0x4($a2)
    lw $v0, %lo(D_1F800090)($s0)
    nop
    sw $v0, 0x14($a2)
    addiu $v0, $s0, %lo(D_1F800090)
    swc2 $22, 0x0($v0)
    lbu $s4, %lo(D_1F80008C)($s0)
    lbu $s5, %lo(D_1F80008D)($s0)
    lbu $s6, %lo(D_1F80008E)($s0)
    sll $t4, $s4, 4
    sll $t5, $s5, 4
    sll $t6, $s6, 4
    .word 0x48CCA800         # ctc2 $t4, $21
    .word 0x48CDB000         # ctc2 $t5, $22
    .word 0x48CEB800         # ctc2 $t6, $23
    addiu $v0, $s0, %lo(D_1F800088)
    lwc2 $6, 0x0($v0)
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    lw $v0, %lo(D_1F800090)($s0)
    nop
    sw $v0, -0x18($a2)
    lw $v0, %lo(D_1F800090)($s0)
    nop
    sw $v0, 0x1C($a2)
    addiu $v0, $s0, %lo(D_1F800094)
    swc2 $22, 0x0($v0)
    addiu $t3, $t3, 0x48
    lw $v0, %lo(D_1F800094)($s0)
    addiu $t2, $t2, 0x48
    sw $v0, -0x8($a2)
    lw $v0, %lo(D_1F800094)($s0)
    addiu $a3, $a3, 0x1
    sw $v0, 0xC($a2)
    lw $v0, %lo(D_1F8000A0)($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lw $v1, 0x0($s3)
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lw $v0, 0x70($v0)
    and $v1, $v1, $t7
    and $v0, $v0, $t0
    or $v1, $v1, $v0
    sw $v1, 0x0($s3)
    lw $v1, %lo(D_1F8000A0)($s0)
    lui $v0, %hi(model_faces_read)
    lhu $v0, %lo(model_faces_read)($v0)
    sra $v1, $v1, 2
    sll $v1, $v1, 2
    addu $v1, $v1, $a1
    addiu $v0, $v0, 0x2
    lui $at, %hi(model_faces_read)
    sh $v0, %lo(model_faces_read)($at)
    and $v0, $s3, $t0
    lw $a0, 0x70($v1)
    addiu $s3, $s3, 0x48
    and $a0, $a0, $t7
    or $a0, $a0, $v0
    sw $a0, 0x70($v1)
    lui $v1, %hi(model_faces_drawn)
    lhu $v1, %lo(model_faces_drawn)($v1)
    lw $v0, %lo(D_1F8000A0)($s0)
    addiu $v1, $v1, 0x2
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lui $at, %hi(model_faces_drawn)
    sh $v1, %lo(model_faces_drawn)($at)
    lw $v1, 0x0($a2)
    lw $v0, 0x70($v0)
    and $v1, $v1, $t7
    and $v0, $v0, $t0
    or $v1, $v1, $v0
    sw $v1, 0x0($a2)
    lw $v1, %lo(D_1F8000A0)($s0)
    and $a0, $a2, $t0
    sra $v1, $v1, 2
    sll $v1, $v1, 2
    addu $v1, $v1, $a1
    lw $v0, 0x70($v1)
    nop
    and $v0, $v0, $t7
    or $v0, $v0, $a0
    sw $v0, 0x70($v1)
    slt $v0, $a3, $t9
    bne $v0, $zero, .L801B4D24
     addiu $a2, $a2, 0x48
.L801B5164:
    lh $v0, 0x2($s1)
    lh $v1, 0x12($s1)
    lui $at, %hi(ice3_all_next_packet)
    sw $s3, %lo(ice3_all_next_packet)($at)
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B5184
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B5184:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B5224
     nop
    lh $v0, 0xA($s1)
    lh $v1, 0xE($s1)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B51C4
     nop
    lhu $v0, 0x6($s1)
    lhu $v1, 0x8($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s1)
.L801B51C4:
    lhu $v0, 0xA($s1)
    lhu $v1, 0xC($s1)
    nop
    addu $v0, $v0, $v1
    addu $v1, $v0, $zero
    sh $v0, 0xA($s1)
    sll $v0, $v0, 16
    sra $a1, $v0, 16
    slti $v0, $a1, 0x2
    bne $v0, $zero, .L801B5210
     nop
    lh $v0, 0xE($s1)
    nop
    addu $a0, $v0, $zero
    slt $v0, $v0, $a1
    beq $v0, $zero, .L801B5214
     nop
    j .L801B5214
     addu $v1, $a0, $zero
.L801B5210:
    ori $v1, $zero, 0x2
.L801B5214:
    lhu $v0, 0x2($s1)
    sh $v1, 0xA($s1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B5224:
    lw $ra, 0x8C($sp)
    lw $fp, 0x88($sp)
    lw $s7, 0x84($sp)
    lw $s6, 0x80($sp)
    lw $s5, 0x7C($sp)
    lw $s4, 0x78($sp)
    lw $s3, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop
