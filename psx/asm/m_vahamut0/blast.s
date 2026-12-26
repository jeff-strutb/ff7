# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut0 801B53C0 BuildBahamutZeroBlast
# WHAT IT DOES: Builds the sheet of fire.
# HOW: It lies in the memory behind the sparks. Each quad keeps where its four corners are, and both its packets get their texture: across
#      half the circle one way and across the other half back again, down from the middle to the rim. All points lie on the ground at first.
# Entry: nothing. Exit: blast_sheet is the sheet.
.section .text.BuildBahamutZeroBlast, "ax", @progbits
.globl BuildBahamutZeroBlast
BuildBahamutZeroBlast:
    addiu $sp, $sp, -0x28
    sw $s4, 0x20($sp)
    addu $s4, $zero, $zero
    lui $t9, 0xC00
    lui $t1, 0x3C80
    ori $t1, $t1, 0x8080
    ori $t8, $zero, 0xAE
    ori $t7, $zero, 0x80
    lui $v0, %hi(sparks)
    lw $v0, %lo(sparks)($v0)
    ori $t6, $zero, 0x1080
    sw $ra, 0x24($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    addiu $v0, $v0, 0x3E80
    lui $at, %hi(blast_sheet)
    sw $v0, %lo(blast_sheet)($at)
.L801B540C:
    sll $s3, $s4, 2
    addiu $t4, $s3, 0x4
    slti $v0, $t4, 0x80
    bne $v0, $zero, .L801B5424
     addu $s1, $zero, $zero
    ori $t4, $zero, 0x7F
.L801B5424:
    addu $s3, $t6, $zero
    sll $s2, $s4, 7
    addu $s0, $t7, $zero
    sll $t3, $s4, 3
    addu $t2, $zero, $zero
.L801B5438:
    addiu $a3, $s1, 0x1
    addu $a0, $a3, $zero
    lui $a1, %hi(blast_sheet)
    lw $a1, %lo(blast_sheet)($a1)
    sll $a2, $s1, 3
    addu $v0, $s3, $a1
    addu $t0, $v0, $t2
    addu $v1, $s2, $a1
    addu $v0, $v1, $a2
    bgez $a3, .L801B5468
     sw $v0, 0x0($t0)
    addiu $a0, $s1, 0x10
.L801B5468:
    sra $v0, $a0, 4
    sll $v0, $v0, 4
    subu $v0, $a3, $v0
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    addu $a0, $s0, $a1
    sw $v1, 0x4($t0)
    addu $v1, $a0, $a2
    addu $a0, $a0, $v0
    slti $v0, $s1, 0x8
    sw $v1, 0x8($t0)
    beq $v0, $zero, .L801B54A8
     sw $a0, 0xC($t0)
    addu $a1, $s1, $zero
    j .L801B54B8
     addu $a0, $a3, $zero
.L801B54A8:
    ori $v0, $zero, 0x10
    subu $v0, $v0, $s1
    addu $a1, $v0, $zero
    addiu $a0, $v0, -0x1
.L801B54B8:
    andi $v0, $a1, 0xFFFF
    sll $v1, $v0, 8
    subu $v1, $v1, $v0
    bgez $v1, .L801B54D0
     andi $v0, $a0, 0xFFFF
    addiu $v1, $v1, 0x7
.L801B54D0:
    srl $a1, $v1, 3
    sll $v1, $v0, 8
    subu $v1, $v1, $v0
    bgez $v1, .L801B54E8
     addu $a2, $zero, $zero
    addiu $v1, $v1, 0x7
.L801B54E8:
    srl $a0, $v1, 3
    sll $a3, $t4, 1
    ori $t5, $zero, 0x3FB0
    addu $v1, $t0, $zero
.L801B54F8:
    sw $t9, 0x10($v1)
    sw $t1, 0x14($v1)
    sw $t1, 0x20($v1)
    sw $t1, 0x2C($v1)
    sw $t1, 0x38($v1)
    sb $a1, 0x1C($v1)
    sb $t3, 0x1D($v1)
    sb $a0, 0x28($v1)
    sb $t3, 0x29($v1)
    sb $a1, 0x34($v1)
    sb $a3, 0x35($v1)
    sb $a0, 0x40($v1)
    sb $a3, 0x41($v1)
    sh $t8, 0x2A($v1)
    sh $t5, 0x1E($v1)
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x2
    bne $v0, $zero, .L801B54F8
     addiu $v1, $v1, 0x34
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x10
    bne $v0, $zero, .L801B5438
     addiu $t2, $t2, 0x78
    addiu $t7, $t7, 0x80
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x20
    bne $v0, $zero, .L801B540C
     addiu $t6, $t6, 0x780
    addu $s4, $zero, $zero
    slti $v0, $s4, 0x20
.L801B5570:
    beq $v0, $zero, .L801B557C
     ori $s3, $zero, 0x1FC0
    sll $s3, $s4, 8
.L801B557C:
    addu $s1, $zero, $zero
    sll $s2, $s4, 7
.L801B5584:
    sll $s0, $s1, 8
    jal rsin
     addu $a0, $s0, $zero
    mult $s3, $v0
    lui $v1, %hi(blast_sheet)
    lw $v1, %lo(blast_sheet)($v1)
    addu $a0, $s0, $zero
    addu $v1, $v1, $s2
    sh $zero, 0x2($v1)
    mflo $v0
    sra $v0, $v0, 12
    jal rcos
     sh $v0, 0x0($v1)
    subu $v1, $zero, $s3
    mult $v1, $v0
    lui $a0, %hi(blast_sheet)
    lw $a0, %lo(blast_sheet)($a0)
    addiu $s1, $s1, 0x1
    addu $v1, $a0, $s2
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x4($v1)
    slti $v0, $s1, 0x10
    bne $v0, $zero, .L801B5584
     addiu $s2, $s2, 0x8
    sll $v0, $s4, 2
    addiu $s4, $s4, 0x1
    addu $v0, $v0, $a0
    lui $at, 0x1
    addu $at, $v0, $at
    sw $zero, 0x80($at)
    lui $at, 0x1
    addu $at, $v0, $at
    sw $zero, 0x104($at)
    slti $v0, $s4, 0x21
    bne $v0, $zero, .L801B5570
     slti $v0, $s4, 0x20
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_vahamut0 801B563C MoveBahamutZeroBlast
# WHAT IT DOES: Moves the sheet of fire for one frame.
# HOW: Each circle goes up or down by its speed, but never under the ground. The speed is drawn down by 1500 and more, near the middle most. A circle
#      less than 500 above the ground is the darker the lower it is.
# Entry: nothing. Exit: heights, speeds and colours of the sheet.
.section .text.MoveBahamutZeroBlast, "ax", @progbits
.globl MoveBahamutZeroBlast
MoveBahamutZeroBlast:
    addiu $sp, $sp, -0x28
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s4, 0x20($sp)
    lui $s4, 0x1
    ori $s4, $s4, 0x80
    sw $s3, 0x1C($sp)
    lui $s3, 0x1
    ori $s3, $s3, 0x104
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    sw $ra, 0x24($sp)
.L801B5674:
    lui $v0, %hi(blast_sheet)
    lw $v0, %lo(blast_sheet)($v0)
    nop
    addu $v0, $s0, $v0
    addu $a0, $v0, $s4
    addu $v0, $v0, $s3
    lw $v1, 0x0($a0)
    lw $v0, 0x0($v0)
    nop
    addu $v1, $v1, $v0
    blez $v1, .L801B56A8
     sw $v1, 0x0($a0)
    sw $zero, 0x0($a0)
.L801B56A8:
    addu $a1, $zero, $zero
    lui $a2, %hi(blast_sheet)
    lw $a2, %lo(blast_sheet)($a2)
    addu $a0, $s1, $zero
    addu $v0, $s0, $a2
    addu $a3, $v0, $s4
.L801B56C0:
    addu $v0, $a2, $a0
    lw $v1, 0x0($a3)
    addiu $a1, $a1, 0x1
    sra $v1, $v1, 10
    sh $v1, 0x2($v0)
    slti $v0, $a1, 0x10
    bne $v0, $zero, .L801B56C0
     addiu $a0, $a0, 0x8
    lui $v1, %hi(blast_sheet)
    lw $v1, %lo(blast_sheet)($v1)
    sll $a0, $s2, 5
    addu $v1, $s0, $v1
    addu $v1, $v1, $s3
    lw $v0, 0x0($v1)
    addiu $a0, $a0, 0x400
    addiu $v0, $v0, 0x5DC
    jal rsin
     sw $v0, 0x0($v1)
    addu $a0, $v0, $zero
    jal EaseBahamutZeroProgress
     addiu $a1, $zero, -0x3C0
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $a1, %hi(blast_sheet)
    lw $a1, %lo(blast_sheet)($a1)
    sra $v1, $v1, 12
    addu $a0, $s0, $a1
    addu $a0, $a0, $s3
    lw $v0, 0x0($a0)
    addu $a1, $a1, $s1
    addu $v1, $v1, $v0
    sw $v1, 0x0($a0)
    lh $v1, 0x2($a1)
    nop
    subu $v0, $zero, $v1
    slti $v0, $v0, 0x1F4
    beq $v0, $zero, .L801B5790
     lui $v0, 0x1062
    ori $v0, $v0, 0x4DD3
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 5
    subu $v0, $v0, $v1
    j .L801B5794
     addiu $a1, $v0, 0x1000
.L801B5790:
    addu $a1, $zero, $zero
.L801B5794:
    lui $v0, 0x1
    ori $v0, $v0, 0x188
    lui $a0, %hi(blast_sheet_colour)
    addiu $a0, $a0, %lo(blast_sheet_colour)
    addu $v0, $s0, $v0
    addiu $s0, $s0, 0x4
    addiu $s1, $s1, 0x80
    lui $a2, %hi(blast_sheet)
    lw $a2, %lo(blast_sheet)($a2)
    addiu $s2, $s2, 0x1
    jal DpqColor
     addu $a2, $v0, $a2
    slti $v0, $s2, 0x21
    bne $v0, $zero, .L801B5674
     nop
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_vahamut0 801B57F4 PushBahamutZeroBlast
# WHAT IT DOES: Throws the sheet of fire up.
# HOW: The middle gets all of the strength, the circles round it less and less, the last one nothing.
# Entry: the strength. Exit: the speeds of the sheet.
.section .text.PushBahamutZeroBlast, "ax", @progbits
.globl PushBahamutZeroBlast
PushBahamutZeroBlast:
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    addu $s3, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $s2, 0x18($sp)
    lui $s2, 0x1
    ori $s2, $s2, 0x104
    sw $s1, 0x14($sp)
    ori $s1, $zero, 0x400
    sw $ra, 0x20($sp)
.L801B5820:
    jal rsin
     addu $a0, $s1, $zero
    mult $v0, $s3
    addiu $s1, $s1, 0x20
    sll $a0, $s0, 2
    lui $v0, %hi(blast_sheet)
    lw $v0, %lo(blast_sheet)($v0)
    addiu $s0, $s0, 0x1
    addu $a0, $a0, $v0
    addu $a0, $a0, $s2
    lw $v1, 0x0($a0)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    slti $v0, $s0, 0x21
    bne $v0, $zero, .L801B5820
     sw $v1, 0x0($a0)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_vahamut0 801B5884 DrawBahamutZeroBlastTask
# WHAT IT DOES: Draws the sheet of fire for 89 frames.
# HOW: Builds it and throws it up in the first frame. It is drawn at first at its own size and at three times that size in the end. Each quad takes
#      the colours of the two circles it lies between.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.DrawBahamutZeroBlastTask, "ax", @progbits
.globl DrawBahamutZeroBlastTask
DrawBahamutZeroBlastTask:
    addiu $sp, $sp, -0x48
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x44($sp)
    sw $s6, 0x40($sp)
    sw $s5, 0x3C($sp)
    sw $s4, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B5908
     addu $s6, $v0, $v1
    lh $v0, 0x2($s6)
    nop
    bne $v0, $zero, .L801B5900
     nop
    jal BuildBahamutZeroBlast
     nop
    lh $v0, 0x2($s6)
    nop
    bne $v0, $zero, .L801B5900
     nop
    lui $a0, 0x2
    jal PushBahamutZeroBlast
     ori $a0, $a0, 0x7100
.L801B5900:
    jal MoveBahamutZeroBlast
     nop
.L801B5908:
    lui $a0, 0xB817
    lui $v0, %hi(blast_sheet_work)
    lw $v0, %lo(blast_sheet_work)($v0)
    lui $s0, %hi(bahamut_zero_view)
    addiu $s0, $s0, %lo(bahamut_zero_view)
    lw $v1, 0x0($s0)
    lw $a1, 0x4($s0)
    lw $a2, 0x8($s0)
    lw $a3, 0xC($s0)
    sw $v1, 0x0($v0)
    sw $a1, 0x4($v0)
    sw $a2, 0x8($v0)
    sw $a3, 0xC($v0)
    lw $v1, 0x10($s0)
    lw $a1, 0x14($s0)
    lw $a2, 0x18($s0)
    lw $a3, 0x1C($s0)
    sw $v1, 0x10($v0)
    sw $a1, 0x14($v0)
    sw $a2, 0x18($v0)
    sw $a3, 0x1C($v0)
    lh $v1, 0x2($s6)
    ori $a0, $a0, 0x2E1
    sll $v1, $v1, 12
    mult $v1, $a0
    lui $a0, %hi(blast_sheet_work)
    lw $a0, %lo(blast_sheet_work)($a0)
    addu $s3, $zero, $zero
    addiu $a1, $a0, 0x20
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 6
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sll $v0, $v0, 13
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x1000
    sw $v0, 0x28($a0)
    sw $v0, 0x24($a0)
    jal ScaleMatrix
     sw $v0, 0x20($a0)
    lui $a0, %hi(blast_sheet_work)
    lw $a0, %lo(blast_sheet_work)($a0)
    jal SetRotMatrix
     ori $s4, $zero, 0x1080
    jal SetTransMatrix
     addu $a0, $s0, $zero
.L801B59C4:
    addu $s2, $zero, $zero
    addu $s5, $s4, $zero
    addu $s1, $zero, $zero
.L801B59D0:
    lui $v0, %hi(blast_sheet)
    lw $v0, %lo(blast_sheet)($v0)
    lui $v1, %hi(blast_sheet_side)
    lw $v1, %lo(blast_sheet_side)($v1)
    addu $v0, $s5, $v0
    addu $s0, $v0, $s1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addiu $v0, $v0, 0x10
    addu $v0, $s0, $v0
    addiu $v1, $v0, 0x8
    sw $v1, 0x10($sp)
    addiu $v1, $v0, 0x14
    sw $v1, 0x14($sp)
    addiu $v1, $v0, 0x20
    sw $v1, 0x18($sp)
    lui $v1, %hi(blast_sheet_work)
    lw $v1, %lo(blast_sheet_work)($v1)
    addiu $v0, $v0, 0x2C
    sw $v0, 0x1C($sp)
    addiu $v0, $v1, 0x34
    addiu $v1, $v1, 0x38
    sw $v0, 0x20($sp)
    sw $v1, 0x24($sp)
    lw $a0, 0x0($s0)
    lw $a1, 0x4($s0)
    lw $a2, 0x8($s0)
    lw $a3, 0xC($s0)
    jal RotAverage4
     nop
    lui $a2, %hi(blast_sheet_work)
    lw $a2, %lo(blast_sheet_work)($a2)
    nop
    sw $v0, 0x30($a2)
    lw $v0, 0x38($a2)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B5AF8
     addiu $s1, $s1, 0x78
    lui $v0, %hi(blast_sheet_side)
    lw $v0, %lo(blast_sheet_side)($v0)
    sll $a0, $s3, 2
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    lui $v0, %hi(blast_sheet)
    lw $v0, %lo(blast_sheet)($v0)
    addu $v1, $a1, $s0
    addu $a0, $a0, $v0
    lui $at, 0x1
    addu $at, $a0, $at
    lw $v0, 0x188($at)
    addiu $a1, $a1, 0x10
    sw $v0, 0x20($v1)
    sw $v0, 0x14($v1)
    lui $at, 0x1
    addu $at, $a0, $at
    lw $v0, 0x18C($at)
    addu $a1, $s0, $a1
    sw $v0, 0x38($v1)
    sw $v0, 0x2C($v1)
    lw $a0, 0x30($a2)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
.L801B5AF8:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x10
    bne $v0, $zero, .L801B59D0
     nop
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x20
    bne $v0, $zero, .L801B59C4
     addiu $s4, $s4, 0x780
    lui $v0, %hi(blast_sheet_side)
    lw $v0, %lo(blast_sheet_side)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    xori $v0, $v0, 0x1
    lui $at, %hi(blast_sheet_side)
    sw $v0, %lo(blast_sheet_side)($at)
    bne $v1, $zero, .L801B5B64
     nop
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s6)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x59
    bne $v0, $zero, .L801B5B64
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s6)
.L801B5B64:
    lw $ra, 0x44($sp)
    lw $s6, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine m_vahamut0 801B5B90 DrawBahamutZeroBlastGlowTask
# WHAT IT DOES: Draws the glow of the blast.
# HOW: A flat model turned to the camera, before everything else. It grows for 15 frames and goes dark in the last ten.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawBahamutZeroBlastGlowTask, "ax", @progbits
.globl DrawBahamutZeroBlastGlowTask
DrawBahamutZeroBlastGlowTask:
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
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B5BD8
     addiu $v1, $v1, -0x5
    lui $at, %hi(D_801FCFA6)
    sh $zero, %lo(D_801FCFA6)($at)
    j .L801B5C1C
     lui $v0, 0x8888
.L801B5BD8:
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B5C10
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    lui $at, %hi(D_801FCFA6)
    sh $v0, %lo(D_801FCFA6)($at)
    j .L801B5C1C
     lui $v0, 0x8888
.L801B5C10:
    addiu $v0, $zero, -0x1
    j .L801B5CB4
     sh $v0, 0x0($s0)
.L801B5C1C:
    lh $v1, 0x2($s0)
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    lui $a0, %hi(blast_glow_place)
    addiu $a0, $a0, %lo(blast_glow_place)
    addu $a2, $zero, $zero
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sll $a1, $v0, 16
    jal PlaceBahamutZeroSprite
     sra $a1, $a1, 16
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(blast_glow_request)
    addiu $a0, $a0, %lo(blast_glow_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4084
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B5CB4
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B5CB4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_vahamut0 801B5CC8 DrawBahamutZeroBlastShellTask
# WHAT IT DOES: Draws the shell of the blast.
# HOW: The same model twice, the second time a sixteenth smaller. It grows to twice its size over 89 frames, slowly at first.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawBahamutZeroBlastShellTask, "ax", @progbits
.globl DrawBahamutZeroBlastShellTask
DrawBahamutZeroBlastShellTask:
    addiu $sp, $sp, -0x40
    sw $ra, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    lui $a2, %hi(D_801B0040)
    addiu $a2, $a2, %lo(D_801B0040)
    lw $v1, 0x0($a2)
    lw $a0, 0x4($a2)
    lw $a1, 0x8($a2)
    sw $v1, 0x10($sp)
    sw $a0, 0x14($sp)
    sw $a1, 0x18($sp)
    lw $v1, 0xC($a2)
    lw $a0, 0x10($a2)
    lw $a1, 0x14($a2)
    sw $v1, 0x1C($sp)
    sw $a0, 0x20($sp)
    sw $a1, 0x24($sp)
    lw $v1, 0x18($a2)
    lw $a0, 0x1C($a2)
    sw $v1, 0x28($sp)
    sw $a0, 0x2C($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B5D68
     nop
    lui $v1, %hi(D_801B7A40)
    addiu $v1, $v1, %lo(D_801B7A40)
    lw $v0, 0x0($v1)
    addiu $v1, $v1, -0x4
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lui $at, %hi(blast_shell_request)
    sw $v0, %lo(blast_shell_request)($at)
.L801B5D68:
    lh $a0, 0x2($s1)
    nop
    slti $v0, $a0, 0x59
    beq $v0, $zero, .L801B5DBC
     lui $v1, 0xB817
    ori $v1, $v1, 0x2E1
    sll $v0, $a0, 12
    mult $v0, $v1
    addiu $a1, $zero, -0x280
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 6
    sra $v0, $v0, 31
    jal EaseBahamutZeroProgress
     subu $a0, $a0, $v0
    sll $v0, $v0, 13
    srl $v0, $v0, 12
    sh $v0, 0x20($sp)
    sh $v0, 0x18($sp)
    j .L801B5DC8
     sh $v0, 0x10($sp)
.L801B5DBC:
    addiu $v0, $zero, -0x1
    j .L801B5EAC
     sh $v0, 0x0($s1)
.L801B5DC8:
    lui $a0, %hi(bahamut_zero_view)
    addiu $a0, $a0, %lo(bahamut_zero_view)
    lui $a2, %hi(blast_shell_work)
    lw $a2, %lo(blast_shell_work)($a2)
    addiu $a1, $sp, 0x10
    jal CompMatrix
     addiu $a2, $a2, 0x10
    lui $a0, %hi(blast_shell_work)
    lw $a0, %lo(blast_shell_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(blast_shell_work)
    lw $a0, %lo(blast_shell_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    lui $s0, %hi(blast_shell_request)
    addiu $s0, $s0, %lo(blast_shell_request)
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $a1, %hi(blast_shell_work)
    lw $a1, %lo(blast_shell_work)($a1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    ori $v0, $zero, 0xF00
    addiu $a0, $a1, 0x10
    sw $v0, 0x8($a1)
    sw $v0, 0x4($a1)
    jal ScaleMatrix
     sw $v0, 0x0($a1)
    lui $a0, %hi(blast_shell_work)
    lw $a0, %lo(blast_shell_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B5EAC
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B5EAC:
    lw $ra, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_vahamut0 801B5EC4 DrawBahamutZeroBlastRingTask
# WHAT IT DOES: Draws one ring of the blast.
# HOW: It gets wider for 15 frames, slowly at first, and goes dark in the last five. Its height stays as it is.
# Entry: nothing; the running task holds the place, the turn (step) and the width (target). Exit: the packet pointer moves on.
.section .text.DrawBahamutZeroBlastRingTask, "ax", @progbits
.globl DrawBahamutZeroBlastRingTask
DrawBahamutZeroBlastRingTask:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(effect_tasks)
    addiu $a0, $a0, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a1, %hi(blast_ring_request)
    addiu $a1, $a1, %lo(blast_ring_request)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $v1, 0x0($a1)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B5F14
     addu $s0, $v0, $a0
    lui $v1, %hi(D_801B7A44)
    addiu $v1, $v1, %lo(D_801B7A44)
    lw $v0, 0x0($v1)
    addiu $v1, $v1, -0x8
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sw $v0, 0x0($a1)
.L801B5F14:
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B5F38
     addiu $v1, $v1, -0xA
    lui $at, %hi(D_801FCFD2)
    sh $zero, %lo(D_801FCFD2)($at)
    j .L801B5F7C
     nop
.L801B5F38:
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B5F70
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    lui $at, %hi(D_801FCFD2)
    sh $v0, %lo(D_801FCFD2)($at)
    j .L801B5F7C
     nop
.L801B5F70:
    addiu $v0, $zero, -0x1
    j .L801B60B8
     sh $v0, 0x0($s0)
.L801B5F7C:
    lui $a1, %hi(blast_ring_work)
    lw $a1, %lo(blast_ring_work)($a1)
    addiu $a0, $s0, 0xC
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x10
    lui $v1, %hi(blast_ring_work)
    lw $v1, %lo(blast_ring_work)($v1)
    lh $v0, 0x4($s0)
    nop
    sw $v0, 0x24($v1)
    lh $v0, 0x6($s0)
    nop
    sw $v0, 0x28($v1)
    lh $v0, 0x8($s0)
    lui $a0, 0x8888
    sw $v0, 0x2C($v1)
    lh $v0, 0x2($s0)
    ori $a0, $a0, 0x8889
    sll $v0, $v0, 12
    mult $v0, $a0
    addiu $a1, $zero, -0x280
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 3
    sra $v0, $v0, 31
    jal EaseBahamutZeroProgress
     subu $a0, $a0, $v0
    lh $v1, 0x1C($s0)
    nop
    mult $v1, $v0
    lui $a1, %hi(blast_ring_work)
    lw $a1, %lo(blast_ring_work)($a1)
    nop
    addiu $a0, $a1, 0x10
    ori $v0, $zero, 0x1000
    sw $v0, 0x4($a1)
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x8($a1)
    jal ScaleMatrix
     sw $v0, 0x0($a1)
    lui $a1, %hi(blast_ring_work)
    lw $a1, %lo(blast_ring_work)($a1)
    lui $a0, %hi(bahamut_zero_view)
    addiu $a0, $a0, %lo(bahamut_zero_view)
    addiu $a1, $a1, 0x10
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(blast_ring_work)
    lw $a0, %lo(blast_ring_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(blast_ring_work)
    lw $a0, %lo(blast_ring_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(blast_ring_request)
    addiu $a0, $a0, %lo(blast_ring_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B60B8
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B60B8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_vahamut0 801B60CC StartBahamutZeroBlastRingsTask
# WHAT IT DOES: Starts the five rings of the blast.
# HOW: One above the other, 2000 apart from 5000 above the ground on, each narrower than the one under it. Then it ends.
# Entry: nothing. Exit: nothing.
.section .text.StartBahamutZeroBlastRingsTask, "ax", @progbits
.globl StartBahamutZeroBlastRingsTask
StartBahamutZeroBlastRingsTask:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B6178
     addu $s4, $v0, $v1
    ori $s3, $zero, 0x6000
    addu $s2, $zero, $zero
    addiu $s1, $zero, -0x1388
.L801B6118:
    lui $a0, %hi(DrawBahamutZeroBlastRingTask)
    addiu $a0, $a0, %lo(DrawBahamutZeroBlastRingTask)
    jal StartEffectTask
     addiu $s2, $s2, 0x1
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    sh $zero, 0x8($s0)
    sh $zero, 0x4($s0)
    sh $s1, 0x6($s0)
    sh $zero, 0x10($s0)
    jal func_80042DA8
     sh $zero, 0xC($s0)
    addiu $v1, $s3, 0x1000
    sra $s3, $s3, 1
    addiu $s1, $s1, -0x7D0
    andi $v0, $v0, 0xFFF
    sh $v0, 0xE($s0)
    slti $v0, $s2, 0x5
    bne $v0, $zero, .L801B6118
     sh $v1, 0x1C($s0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B6178:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_vahamut0 801B619C DrawBahamutZeroBlastLine
# WHAT IT DOES: Draws one ray that shoots out of the blast.
# HOW: It lies along its own z axis, gets longer for 15 frames while it runs out, and goes dark in the last five.
# Entry: the ray: its turn, its speed (place.vx) and how far it is (place.vz). Exit: the packet pointer moves on.
.section .text.DrawBahamutZeroBlastLine, "ax", @progbits
.globl DrawBahamutZeroBlastLine
DrawBahamutZeroBlastLine:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(blast_line_request)
    addiu $a0, $a0, %lo(blast_line_request)
    sw $ra, 0x14($sp)
    lw $v0, 0x0($a0)
    nop
    bne $v0, $zero, .L801B61E0
     nop
    lui $v1, %hi(D_801B7A48)
    addiu $v1, $v1, %lo(D_801B7A48)
    lw $v0, 0x0($v1)
    addiu $v1, $v1, -0xC
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sw $v0, 0x0($a0)
.L801B61E0:
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B6204
     addiu $v1, $v1, -0xA
    lui $at, %hi(D_801FCFE6)
    sh $zero, %lo(D_801FCFE6)($at)
    j .L801B6248
     nop
.L801B6204:
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B623C
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    lui $at, %hi(D_801FCFE6)
    sh $v0, %lo(D_801FCFE6)($at)
    j .L801B6248
     nop
.L801B623C:
    addiu $v0, $zero, -0x1
    j .L801B6370
     sh $v0, 0x0($s0)
.L801B6248:
    lui $a1, %hi(blast_line_work)
    lw $a1, %lo(blast_line_work)($a1)
    jal RotMatrixYXZ
     addiu $a0, $s0, 0xC
    lui $a1, %hi(blast_line_work)
    lw $a1, %lo(blast_line_work)($a1)
    lui $a0, %hi(bahamut_zero_view)
    addiu $a0, $a0, %lo(bahamut_zero_view)
    addu $a2, $a1, $zero
    sw $zero, 0x1C($a1)
    sw $zero, 0x18($a1)
    jal CompMatrix
     sw $zero, 0x14($a1)
    lui $v0, 0x8888
    lh $v1, 0x2($s0)
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    lui $a1, %hi(blast_line_matrix)
    addiu $a1, $a1, %lo(blast_line_matrix)
    lui $a0, %hi(blast_line_work)
    lw $a0, %lo(blast_line_work)($a0)
    ori $v0, $zero, 0x1000
    lui $at, %hi(D_801FCFF4)
    sh $v0, %lo(D_801FCFF4)($at)
    sh $v0, 0x0($a1)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    lui $at, %hi(D_801FCFFC)
    sh $v0, %lo(D_801FCFFC)($at)
    lh $v0, 0x8($s0)
    nop
    addiu $v0, $v0, 0x7D0
    lui $at, %hi(D_801FD008)
    sw $v0, %lo(D_801FD008)($at)
    jal CompMatrix
     addu $a2, $a0, $zero
    lui $a0, %hi(blast_line_work)
    lw $a0, %lo(blast_line_work)($a0)
    jal SetRotMatrix
     nop
    lui $a0, %hi(blast_line_work)
    lw $a0, %lo(blast_line_work)($a0)
    jal SetTransMatrix
     nop
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(blast_line_request)
    addiu $a0, $a0, %lo(blast_line_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B6370
     nop
    lhu $v0, 0x2($s0)
    lhu $v1, 0x8($s0)
    lhu $a0, 0x4($s0)
    addiu $v0, $v0, 0x1
    addu $v1, $v1, $a0
    sh $v0, 0x2($s0)
    sh $v1, 0x8($s0)
.L801B6370:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_vahamut0 801B6384 StartBahamutZeroBlastLinesTask
# WHAT IT DOES: Sends rays out of the blast for 30 frames.
# HOW: Ten in each frame at first, about two in the end, tilted by up to a quarter turn and to random sides.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.StartBahamutZeroBlastLinesTask, "ax", @progbits
.globl StartBahamutZeroBlastLinesTask
StartBahamutZeroBlastLinesTask:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B64BC
     addu $s2, $v0, $v1
    lui $v0, 0x8888
    lh $a0, 0x2($s2)
    ori $v0, $v0, 0x8889
    sll $v1, $a0, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sll $v0, $v0, 11
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $s1, $v0, 0xA00
    mult $s1, $a0
    mflo $v0
    andi $v0, $v0, 0xFF
    addu $s1, $s1, $v0
    slti $v0, $s1, 0x100
    bne $v0, $zero, .L801B6494
     nop
.L801B6410:
    lui $a0, %hi(DrawBahamutZeroBlastLine)
    addiu $a0, $a0, %lo(DrawBahamutZeroBlastLine)
    jal AddBahamutZeroSpark
     addiu $s1, $s1, -0x100
    jal func_80042DA8
     addu $s0, $v0, $zero
    subu $v0, $zero, $v0
    andi $v0, $v0, 0x3FF
    jal func_80042DA8
     sh $v0, 0xC($s0)
    andi $v0, $v0, 0xFFF
    sh $v0, 0xE($s0)
    sh $zero, 0x10($s0)
    jal func_80042DA8
     sh $zero, 0x8($s0)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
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
    addiu $v0, $v0, 0x320
    sh $v0, 0x4($s0)
    slti $v0, $s1, 0x100
    beq $v0, $zero, .L801B6410
     nop
.L801B6494:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B64BC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B64BC:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_vahamut0 801B64D8 DrawBahamutZeroBomb
# WHAT IT DOES: Shows one animated burst of the blast.
# HOW: A sprite of several pieces turned to the camera; it ends with the last of its frames.
# Entry: the burst: its place and its size. Exit: the packet pointer moves on.
.section .text.DrawBahamutZeroBomb, "ax", @progbits
.globl DrawBahamutZeroBomb
DrawBahamutZeroBomb:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    addiu $a0, $s0, 0x4
    sw $ra, 0x14($sp)
    lh $a1, 0x1C($s0)
    jal PlaceBahamutZeroSprite
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801FD018)
    addiu $v1, $v1, %lo(D_801FD018)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawBahamutZeroBombFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B6570
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801F0650)
    lbu $v1, %lo(D_801F0650)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B6570
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B6570:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_vahamut0 801B6584 StartBahamutZeroBombsTask
# WHAT IT DOES: Lets bursts go off on the ground for 30 frames.
# HOW: Ten in each frame at first, about two in the end, on a circle that runs out to 10000.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.StartBahamutZeroBombsTask, "ax", @progbits
.globl StartBahamutZeroBombsTask
StartBahamutZeroBombsTask:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B66F4
     addu $s4, $v0, $v1
    lui $v1, 0x8888
    lh $a0, 0x2($s4)
    ori $v1, $v1, 0x8889
    sll $v0, $a0, 12
    mult $v0, $v1
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 4
    sra $v0, $v0, 31
    subu $v1, $v1, $v0
    sll $v0, $v1, 11
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $s2, $v0, 0xA00
    mult $s2, $a0
    mflo $v0
    andi $v0, $v0, 0xFF
    addu $s2, $s2, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    sra $s3, $v0, 12
    slti $v0, $s2, 0x100
    bne $v0, $zero, .L801B66CC
     nop
.L801B6638:
    lui $a0, %hi(DrawBahamutZeroBomb)
    addiu $a0, $a0, %lo(DrawBahamutZeroBomb)
    jal AddBahamutZeroSpark
     addiu $s2, $s2, -0x100
    jal func_80042DA8
     addu $s1, $v0, $zero
    andi $s0, $v0, 0xFFF
    jal rsin
     addu $a0, $s0, $zero
    mult $s3, $v0
    addu $a0, $s0, $zero
    sh $zero, 0x6($s1)
    mflo $v0
    sra $v0, $v0, 12
    jal rcos
     sh $v0, 0x4($s1)
    mult $s3, $v0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x8($s1)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1000
    sh $v0, 0x1C($s1)
    slti $v0, $s2, 0x100
    beq $v0, $zero, .L801B6638
     nop
.L801B66CC:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B66F4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B66F4:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_vahamut0 801B6718 DrawBahamutZeroStrikeTask
# WHAT IT DOES: Draws the flash the blast begins with.
# HOW: Two models at the middle of the targets, for 15 frames. The first gets thinner from seven times its width to nothing, the second
#      keeps its size.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawBahamutZeroStrikeTask, "ax", @progbits
.globl DrawBahamutZeroStrikeTask
DrawBahamutZeroStrikeTask:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(effect_tasks)
    addiu $a0, $a0, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a1, %hi(first_strike_request)
    addiu $a1, $a1, %lo(first_strike_request)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $v1, 0x0($a1)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B6778
     addu $s1, $v0, $a0
    lui $v1, %hi(D_801B7A4C)
    addiu $v1, $v1, %lo(D_801B7A4C)
    lw $v0, 0x0($v1)
    addiu $v1, $v1, -0x10
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sw $v0, 0x0($a1)
    sh $zero, 0x8($s1)
    sh $zero, 0x6($s1)
    sh $zero, 0x4($s1)
.L801B6778:
    lh $a0, 0x2($s1)
    nop
    bgez $a0, .L801B679C
     slti $v0, $a0, 0xF
    ori $v0, $zero, 0x7000
    lui $at, %hi(first_strike_matrix)
    sh $v0, %lo(first_strike_matrix)($at)
    j .L801B67F8
     nop
.L801B679C:
    beq $v0, $zero, .L801B67EC
     lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    sll $v0, $a0, 12
    mult $v0, $v1
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 3
    sra $v0, $v0, 31
    subu $v1, $v1, $v0
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 12
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x7000
    lui $at, %hi(first_strike_matrix)
    sh $v0, %lo(first_strike_matrix)($at)
    j .L801B67F8
     nop
.L801B67EC:
    addiu $v0, $zero, -0x1
    j .L801B68CC
     sh $v0, 0x0($s1)
.L801B67F8:
    lui $s0, %hi(bahamut_zero_view)
    addiu $s0, $s0, %lo(bahamut_zero_view)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    lui $s0, %hi(D_801FD050)
    addiu $s0, $s0, %lo(D_801FD050)
    lui $a2, %hi(strike_work)
    lw $a2, %lo(strike_work)($a2)
    addu $a1, $s0, $zero
    jal RotTrans
     addiu $a2, $a2, 0x28
    addiu $s0, $s0, -0x14
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(first_strike_request)
    addiu $a0, $a0, %lo(first_strike_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $a0, %hi(second_strike_matrix)
    addiu $a0, $a0, %lo(second_strike_matrix)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal SetRotMatrix
     nop
    lui $a0, %hi(second_strike_request)
    addiu $a0, $a0, %lo(second_strike_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B68CC
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B68CC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
