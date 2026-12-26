# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hades 801B4DFC RunHadesLightBand
# WHAT IT DOES: A task that draws a band of light running round in a circle.
# HOW: Its head goes on by 80 of 4096 in each frame and leaves a trail, along which the band stands upright. After 40 frames the
#      band also gets shorter by two points in each frame. The first frame only sets the first point.
# Entry: nothing; the running task holds the angle (stepY) and which band it is (valueE). Exit: the task ends after
#        60 frames or when the band is shorter than three points.
.section .text.RunHadesLightBand, "ax", @progbits
.globl RunHadesLightBand
RunHadesLightBand:
    addiu $sp, $sp, -0x38
    lui $a0, 0x1F80
    ori $a0, $a0, 0xC8
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s5, $v0, $v1
    lh $a2, 0x1C($s5)
    lui $a1, 0x1F80
    lui $at, %hi(D_1F8000C8)
    sh $zero, %lo(D_1F8000C8)($at)
    lhu $v1, 0xE($s5)
    sll $v0, $a2, 2
    lui $at, %hi(band_angles)
    addiu $at, $at, %lo(band_angles)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    ori $a1, $a1, 0xD0
    lui $at, %hi(D_1F8000CC)
    sh $zero, %lo(D_1F8000CC)($at)
    addu $v0, $v0, $v1
    lui $at, %hi(D_1F8000CA)
    sh $v0, %lo(D_1F8000CA)($at)
    sll $v0, $a2, 4
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    lui $v1, %hi(trails)
    addiu $v1, $v1, %lo(trails)
    addu $s2, $v0, $v1
    sll $a2, $a2, 9
    lui $v0, %hi(trail_points)
    addiu $v0, $v0, %lo(trail_points)
    jal RotMatrix
     addu $s0, $a2, $v0
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B4F18
     lui $s1, %hi(D_1F800052)
    lui $a0, 0x1F80
    ori $a0, $a0, 0xD0
    lui $a1, 0x1F80
    addiu $v0, $zero, -0xBB8
    lui $at, %hi(D_1F800028)
    sh $zero, %lo(D_1F800028)($at)
    lui $at, %hi(D_1F80002A)
    sh $zero, %lo(D_1F80002A)($at)
    lui $at, %hi(D_1F80002C)
    sh $v0, %lo(D_1F80002C)($at)
    lw $a2, 0x0($s2)
    ori $a1, $a1, 0x28
    sll $a2, $a2, 3
    jal ApplyMatrixSV
     addu $a2, $s0, $a2
    lw $a1, 0x0($s2)
    addu $a0, $s2, $zero
    sll $a1, $a1, 3
    jal AddHadesTrailPoint
     addu $a1, $s0, $a1
.L801B4F18:
    lh $v0, 0x2($s5)
    nop
    bne $v0, $zero, .L801B4F40
     addu $v1, $v0, $zero
    addiu $v0, $v1, 0x1
    j .L801B51C4
     sh $v0, 0x2($s5)
.L801B4F34:
    addiu $v0, $zero, -0x1
    j .L801B51AC
     sh $v0, 0x0($s5)
.L801B4F40:
    lui $s0, %hi(summon_view)
    addiu $s0, $s0, %lo(summon_view)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $t2, 0x1F80
    ori $t2, $t2, 0x48
    lui $a0, 0x1F80
    lui $a1, 0x1F80
    ori $a1, $a1, 0x48
    lui $a2, 0x1F80
    ori $a2, $a2, 0x50
    lui $t0, %hi(band_outer_end)
    lw $t0, %lo(band_outer_end)($t0)
    lui $v0, %hi(band_outer_start)
    lw $v0, %lo(band_outer_start)($v0)
    lui $t1, %hi(band_inner_end)
    lw $t1, %lo(band_inner_end)($t1)
    lui $v1, %hi(band_inner_start)
    lw $v1, %lo(band_inner_start)($v1)
    lui $a3, 0x1F80
    lui $at, %hi(D_1F8000A8)
    sw $t0, %lo(D_1F8000A8)($at)
    lui $at, %hi(D_1F8000B0)
    sw $v0, %lo(D_1F8000B0)($at)
    lui $at, %hi(D_1F8000AC)
    sw $v0, %lo(D_1F8000AC)($at)
    lui $at, %hi(D_1F8000B8)
    sw $t1, %lo(D_1F8000B8)($at)
    lui $at, %hi(D_1F8000C0)
    sw $v1, %lo(D_1F8000C0)($at)
    lui $at, %hi(D_1F8000BC)
    sw $v1, %lo(D_1F8000BC)($at)
    lw $s0, 0x4($s2)
    ori $a3, $a3, 0x48
    sll $v0, $s0, 2
    addu $v0, $v0, $s2
    lw $v0, 0x14($v0)
    lw $t0, 0x8($s2)
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $t1, 0x7($v0)
    lwr $t1, 0x4($v0)
    swl $v1, 0x3($t2)
    swr $v1, 0x0($t2)
    swl $t1, 0x7($t2)
    swr $t1, 0x4($t2)
    lhu $v0, 0x0($t2)
    lui $v1, %hi(D_1F80004C)
    lhu $v1, %lo(D_1F80004C)($v1)
    ori $s3, $zero, 0x1
    lui $at, %hi(D_1F800050)
    sh $v0, %lo(D_1F800050)($at)
    lui $v0, %hi(D_1F80004A)
    lhu $v0, %lo(D_1F80004A)($v0)
    lui $at, %hi(D_1F800054)
    sh $v1, %lo(D_1F800054)($at)
    addiu $v0, $v0, -0x3E8
    lui $at, %hi(D_1F800052)
    sh $v0, %lo(D_1F800052)($at)
    jal ProjectHadesRibbonEdge
     addiu $s4, $t0, -0x1
    blez $s4, .L801B511C
     nop
    lui $s6, 0x1F80
    ori $s6, $s6, 0x48
.L801B504C:
    lw $v1, 0xC($s2)
    nop
    slt $v0, $s0, $v1
    bne $v0, $zero, .L801B5068
     addiu $t2, $s0, 0x1
    addu $s0, $zero, $zero
    addiu $t2, $s0, 0x1
.L801B5068:
    slt $v0, $t2, $v1
    bne $v0, $zero, .L801B5078
     addu $a0, $s1, $zero
    addu $t2, $zero, $zero
.L801B5078:
    lw $v0, %lo(D_1F800068)($s1)
    lw $v1, %lo(D_1F80006C)($s1)
    lw $a3, %lo(D_1F80001C)($s1)
    lw $t0, %lo(D_1F8000B0)($s1)
    lw $t1, %lo(D_1F8000C0)($s1)
    addu $a1, $s6, $zero
    sw $v0, %lo(D_1F800088)($s1)
    sll $v0, $t2, 2
    addu $v0, $v0, $s2
    sw $v1, %lo(D_1F80008C)($s1)
    sw $a3, %lo(D_1F800020)($s1)
    sw $t0, %lo(D_1F8000B4)($s1)
    sw $t1, %lo(D_1F8000C4)($s1)
    lw $v0, 0x14($v0)
    addiu $a2, $s1, %lo(D_1F800050)
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $t0, 0x7($v0)
    lwr $t0, 0x4($v0)
    swl $v1, %lo(D_1F80004B)($s1)
    swr $v1, %lo(D_1F800048)($s1)
    swl $t0, %lo(D_1F80004F)($s1)
    swr $t0, %lo(D_1F80004C)($s1)
    lhu $v0, %lo(D_1F800048)($s1)
    lhu $v1, %lo(D_1F80004C)($s1)
    addiu $s0, $s0, 0x1
    sh $v0, %lo(D_1F800050)($s1)
    lhu $v0, %lo(D_1F80004A)($s1)
    addu $a3, $s6, $zero
    sh $v1, %lo(D_1F800054)($s1)
    addiu $v0, $v0, -0x3E8
    jal ProjectHadesRibbonEdge
     sh $v0, %lo(D_1F800052)($s1)
    addu $a0, $s1, $zero
    addu $a1, $s3, $zero
    jal DrawHadesBandPiece
     addu $a2, $s4, $zero
    addiu $s3, $s3, 0x1
    slt $v0, $s4, $s3
    beq $v0, $zero, .L801B504C
     nop
.L801B511C:
    lh $v0, 0x2($s5)
    nop
    slti $v0, $v0, 0x3C
    bne $v0, $zero, .L801B5134
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B5134:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B51C4
     nop
    lh $v0, 0x2($s5)
    nop
    slti $v0, $v0, 0x28
    bne $v0, $zero, .L801B51AC
     nop
    addu $s0, $zero, $zero
    lw $v1, 0xC($s2)
.L801B5164:
    lw $v0, 0x4($s2)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x4($s2)
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B5184
     nop
    sw $zero, 0x4($s2)
.L801B5184:
    lw $v0, 0x8($s2)
    nop
    addiu $v0, $v0, -0x1
    sw $v0, 0x8($s2)
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L801B4F34
     addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x2
    bne $v0, $zero, .L801B5164
     nop
.L801B51AC:
    lhu $v1, 0x2($s5)
    lhu $v0, 0xE($s5)
    addiu $v1, $v1, 0x1
    addiu $v0, $v0, 0x50
    sh $v0, 0xE($s5)
    sh $v1, 0x2($s5)
.L801B51C4:
    lw $ra, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_hades 801B51F0 StartHadesLightBands
# WHAT IT DOES: A task that starts the two bands of light, each at its own time.
# HOW: Empties the band's trail and gives it room for 44 points.
# Entry: nothing; the running task. Exit: the task ends with the start of the last band.
.section .text.StartHadesLightBands, "ax", @progbits
.globl StartHadesLightBands
StartHadesLightBands:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B52F0
     sw $s0, 0x10($sp)
    addu $s1, $zero, $zero
    addu $s0, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s2, %hi(band_starts)
    addiu $s2, $s2, %lo(band_starts)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
.L801B523C:
    lh $v1, 0x2($s3)
    lw $v0, 0x0($s2)
    nop
    bne $v1, $v0, .L801B52B0
     addiu $s2, $s2, 0x4
    lui $a0, %hi(RunHadesLightBand)
    addiu $a0, $a0, %lo(RunHadesLightBand)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    sh $zero, 0xE($v0)
    sh $s1, 0x1C($v0)
    lui $v0, %hi(trails)
    addiu $v0, $v0, %lo(trails)
    addu $v0, $s0, $v0
    sw $zero, 0x8($v0)
    sw $zero, 0x4($v0)
    ori $v0, $zero, 0x2C
    lui $at, %hi(trails)
    addiu $at, $at, %lo(trails)
    addu $at, $at, $s0
    sw $zero, 0x0($at)
    lui $at, %hi(D_801F125C)
    addiu $at, $at, %lo(D_801F125C)
    addu $at, $at, $s0
    sw $v0, 0x0($at)
.L801B52B0:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x2
    bne $v0, $zero, .L801B523C
     addiu $s0, $s0, 0x114
    lh $v0, 0x2($s3)
    lui $v1, %hi(D_801F1030)
    lw $v1, %lo(D_801F1030)($v1)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B52E0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B52E0:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B52F0:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
