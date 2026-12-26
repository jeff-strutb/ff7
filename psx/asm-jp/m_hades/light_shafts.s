# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hades 801B6D74 RunHadesLightShaft
# WHAT IT DOES: A task that draws a shaft of light which stands on the ground, gets broader and thinner again.
# HOW: The first frame puts the whole trail in place, straight up at a distance from the middle. After that only the width changes.
#      Pausing does not hold back the end.
# Entry: nothing; the running task holds place, angle (stepY), width (valueC) with its step (stepC), distance (valueD),
#        height of a piece (stepD), trail (valueE) and frames (valueF). Exit: the task ends one frame early and counts itself off.
.section .text.RunHadesLightShaft, "ax", @progbits
.globl RunHadesLightShaft
RunHadesLightShaft:
    addiu $sp, $sp, -0x38
    lui $a0, 0x1F80
    ori $a0, $a0, 0xC8
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a1, 0x1F80
    sw $ra, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lh $a2, 0x1C($s4)
    ori $a1, $a1, 0xD0
    lui $at, %hi(D_1F8000C8)
    sh $zero, %lo(D_1F8000C8)($at)
    lhu $v0, 0xE($s4)
    lui $v1, %hi(trails)
    addiu $v1, $v1, %lo(trails)
    lui $at, %hi(D_1F8000CC)
    sh $zero, %lo(D_1F8000CC)($at)
    lui $at, %hi(D_1F8000CA)
    sh $v0, %lo(D_1F8000CA)($at)
    sll $v0, $a2, 4
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $s2, $v0, $v1
    sll $a2, $a2, 9
    lui $v0, %hi(trail_points)
    addiu $v0, $v0, %lo(trail_points)
    jal RotMatrix
     addu $s3, $a2, $v0
    lh $v0, 0x2($s4)
    nop
    bne $v0, $zero, .L801B6F48
     lui $s1, %hi(D_1F800054)
    lui $s0, 0x1F80
    ori $s0, $s0, 0x28
    lui $a0, 0x1F80
    ori $a0, $a0, 0xD0
    lui $a1, 0x1F80
    ori $a1, $a1, 0x28
    lui $a2, 0x1F80
    lui $at, %hi(D_1F800028)
    sh $zero, %lo(D_1F800028)($at)
    lui $at, %hi(D_1F80002A)
    sh $zero, %lo(D_1F80002A)($at)
    lhu $v0, 0x18($s4)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(D_1F80002C)
    sh $v0, %lo(D_1F80002C)($at)
    jal ApplyMatrixSV
     ori $a2, $a2, 0x28
    lhu $v0, 0x0($s0)
    lhu $v1, 0x4($s4)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($s0)
    lui $v0, %hi(D_1F80002A)
    lhu $v0, %lo(D_1F80002A)($v0)
    lhu $v1, 0x6($s4)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_1F80002A)
    sh $v0, %lo(D_1F80002A)($at)
    lui $v0, %hi(D_1F80002C)
    lhu $v0, %lo(D_1F80002C)($v0)
    lhu $v1, 0x8($s4)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_1F80002C)
    sh $v0, %lo(D_1F80002C)($at)
    lw $v0, 0xC($s2)
    nop
    addiu $v0, $v0, -0x1
    blez $v0, .L801B6F48
     addu $s0, $zero, $zero
.L801B6ECC:
    lw $v0, 0x0($s2)
    lhu $v1, %lo(D_1F800028)($s1)
    sll $v0, $v0, 3
    addu $v0, $v0, $s3
    sh $v1, 0x0($v0)
    lw $v0, 0x0($s2)
    lhu $v1, %lo(D_1F80002A)($s1)
    sll $v0, $v0, 3
    addu $v0, $v0, $s3
    sh $v1, 0x2($v0)
    lw $v0, 0x0($s2)
    lhu $v1, %lo(D_1F80002C)($s1)
    sll $v0, $v0, 3
    addu $v0, $v0, $s3
    sh $v1, 0x4($v0)
    lw $a1, 0x0($s2)
    addu $a0, $s2, $zero
    sll $a1, $a1, 3
    jal AddHadesTrailPoint
     addu $a1, $s3, $a1
    lhu $v0, %lo(D_1F80002A)($s1)
    lhu $v1, 0x1A($s4)
    nop
    addu $v0, $v0, $v1
    sh $v0, %lo(D_1F80002A)($s1)
    lw $v0, 0xC($s2)
    addiu $s0, $s0, 0x1
    addiu $v0, $v0, -0x1
    slt $v0, $s0, $v0
    bne $v0, $zero, .L801B6ECC
     nop
.L801B6F48:
    addiu $s0, $s1, %lo(D_1F8000D0)
    addu $a0, $s0, $zero
    addiu $a1, $s1, %lo(D_1F800028)
    lhu $v0, 0x14($s4)
    addu $a2, $a1, $zero
    sh $zero, %lo(D_1F80002A)($s1)
    sh $zero, %lo(D_1F80002C)($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    subu $v0, $zero, $v0
    sh $v0, %lo(D_1F800028)($s1)
    lhu $v0, 0x14($s4)
    ori $s3, $zero, 0x1
    sh $zero, %lo(D_1F800032)($s1)
    sh $zero, %lo(D_1F800034)($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    jal ApplyMatrixSV
     sh $v0, %lo(D_1F800030)($s1)
    addu $a0, $s0, $zero
    addiu $a1, $s1, %lo(D_1F800030)
    jal ApplyMatrixSV
     addu $a2, $a1, $zero
    lui $a0, %hi(summon_view)
    addiu $a0, $a0, %lo(summon_view)
    jal SetRotMatrix
     addiu $s6, $s1, %lo(D_1F800048)
    lui $a0, %hi(ground_view)
    addiu $a0, $a0, %lo(ground_view)
    jal SetTransMatrix
     nop
    addu $a0, $s1, $zero
    addu $a1, $s6, $zero
    ori $a2, $s1, 0x50
    lui $v1, %hi(shaft_colour_end)
    lw $v1, %lo(shaft_colour_end)($v1)
    lui $v0, %hi(shaft_colour_start)
    lw $v0, %lo(shaft_colour_start)($v0)
    addu $a3, $s6, $zero
    sw $v1, %lo(D_1F8000A8)($s1)
    sw $v0, %lo(D_1F8000B0)($s1)
    sw $v0, %lo(D_1F8000AC)($s1)
    lw $s0, 0x4($s2)
    lw $t2, 0x8($s2)
    sll $v0, $s0, 2
    addu $v0, $v0, $s2
    lw $v0, 0x14($v0)
    addiu $s5, $t2, -0x1
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $t0, 0x7($v0)
    lwr $t0, 0x4($v0)
    swl $v1, %lo(D_1F80003B)($s1)
    swr $v1, %lo(D_1F800038)($s1)
    swl $t0, %lo(D_1F80003F)($s1)
    swr $t0, %lo(D_1F80003C)($s1)
    lhu $v0, %lo(D_1F800038)($s1)
    lhu $t0, %lo(D_1F800028)($s1)
    lhu $v1, %lo(D_1F80003A)($s1)
    lhu $t1, %lo(D_1F80002A)($s1)
    addu $v0, $v0, $t0
    sh $v0, %lo(D_1F800048)($s1)
    lhu $v0, %lo(D_1F80003C)($s1)
    lhu $t0, %lo(D_1F80002C)($s1)
    addu $v1, $v1, $t1
    sh $v1, %lo(D_1F80004A)($s1)
    lhu $v1, %lo(D_1F800038)($s1)
    lhu $t1, %lo(D_1F800030)($s1)
    addu $v0, $v0, $t0
    sh $v0, %lo(D_1F80004C)($s1)
    lhu $v0, %lo(D_1F80003A)($s1)
    lhu $t0, %lo(D_1F800032)($s1)
    addu $v1, $v1, $t1
    sh $v1, %lo(D_1F800050)($s1)
    lhu $v1, %lo(D_1F80003C)($s1)
    lhu $t1, %lo(D_1F800034)($s1)
    addu $v0, $v0, $t0
    addu $v1, $v1, $t1
    sh $v0, %lo(D_1F800052)($s1)
    jal ProjectHadesRibbonEdge
     sh $v1, %lo(D_1F800054)($s1)
    blez $s5, .L801B71A0
     nop
.L801B7094:
    lw $v1, 0xC($s2)
    nop
    slt $v0, $s0, $v1
    bne $v0, $zero, .L801B70B0
     addiu $t2, $s0, 0x1
    addu $s0, $zero, $zero
    addiu $t2, $s0, 0x1
.L801B70B0:
    slt $v0, $t2, $v1
    bne $v0, $zero, .L801B70C0
     addu $a0, $s1, $zero
    addu $t2, $zero, $zero
.L801B70C0:
    addu $a1, $s6, $zero
    addiu $a2, $s1, %lo(D_1F800050)
    lw $v0, %lo(D_1F800068)($s1)
    lw $v1, %lo(D_1F80006C)($s1)
    lw $t0, %lo(D_1F80001C)($s1)
    lw $t1, %lo(D_1F8000B0)($s1)
    addu $a3, $s6, $zero
    sw $v0, %lo(D_1F800088)($s1)
    sll $v0, $t2, 2
    addu $v0, $v0, $s2
    sw $v1, %lo(D_1F80008C)($s1)
    sw $t0, %lo(D_1F800020)($s1)
    sw $t1, %lo(D_1F8000B4)($s1)
    lw $v0, 0x14($v0)
    addiu $s0, $s0, 0x1
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $t0, 0x7($v0)
    lwr $t0, 0x4($v0)
    swl $v1, %lo(D_1F80003B)($s1)
    swr $v1, %lo(D_1F800038)($s1)
    swl $t0, %lo(D_1F80003F)($s1)
    swr $t0, %lo(D_1F80003C)($s1)
    lhu $v0, %lo(D_1F800038)($s1)
    lhu $t0, %lo(D_1F800028)($s1)
    lhu $v1, %lo(D_1F80003A)($s1)
    lhu $t1, %lo(D_1F80002A)($s1)
    addu $v0, $v0, $t0
    sh $v0, %lo(D_1F800048)($s1)
    lhu $v0, %lo(D_1F80003C)($s1)
    lhu $t0, %lo(D_1F80002C)($s1)
    addu $v1, $v1, $t1
    sh $v1, %lo(D_1F80004A)($s1)
    lhu $v1, %lo(D_1F800038)($s1)
    lhu $t1, %lo(D_1F800030)($s1)
    addu $v0, $v0, $t0
    sh $v0, %lo(D_1F80004C)($s1)
    lhu $v0, %lo(D_1F80003A)($s1)
    lhu $t0, %lo(D_1F800032)($s1)
    addu $v1, $v1, $t1
    sh $v1, %lo(D_1F800050)($s1)
    lhu $v1, %lo(D_1F80003C)($s1)
    lhu $t1, %lo(D_1F800034)($s1)
    addu $v0, $v0, $t0
    addu $v1, $v1, $t1
    sh $v0, %lo(D_1F800052)($s1)
    jal ProjectHadesRibbonEdge
     sh $v1, %lo(D_1F800054)($s1)
    addu $a0, $s1, $zero
    addu $a1, $s3, $zero
    jal DrawHadesShaftPiece
     addu $a2, $s5, $zero
    addiu $s3, $s3, 0x1
    slt $v0, $s5, $s3
    beq $v0, $zero, .L801B7094
     nop
.L801B71A0:
    lh $v0, 0x1E($s4)
    lh $v1, 0x2($s4)
    addiu $v0, $v0, -0x1
    slt $v1, $v1, $v0
    bne $v1, $zero, .L801B71D0
     addiu $v1, $zero, -0x1
    lui $v0, %hi(shafts_started)
    lw $v0, %lo(shafts_started)($v0)
    sh $v1, 0x0($s4)
    addiu $v0, $v0, -0x1
    lui $at, %hi(shafts_started)
    sw $v0, %lo(shafts_started)($at)
.L801B71D0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B7244
     nop
    lhu $v0, 0x1E($s4)
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    lh $v0, 0x2($s4)
    sra $v1, $v1, 1
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B7220
     nop
    lhu $v0, 0x14($s4)
    lhu $v1, 0x16($s4)
    j .L801B7230
     addu $v0, $v0, $v1
.L801B7220:
    lhu $v0, 0x14($s4)
    lhu $v1, 0x16($s4)
    nop
    subu $v0, $v0, $v1
.L801B7230:
    sh $v0, 0x14($s4)
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B7244:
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

# @routine m_hades 801B7270 StartHadesLightShafts
# WHAT IT DOES: A task that starts shafts of light all round, more and more of them.
# HOW: From frame 2 to 18 it starts one to five in a frame, as long as fewer than 31 are there. Angle, width, distance,
#      height and time come by chance.
# Entry: nothing; the running task counts in valueF. Exit: the task ends after its last start.
.section .text.StartHadesLightShafts, "ax", @progbits
.globl StartHadesLightShafts
StartHadesLightShafts:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x38
    sw $ra, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    bne $v0, $zero, .L801B7574
     sw $s0, 0x20($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B72C0
     ori $v0, $zero, 0x1
    sh $v0, 0x1E($s1)
.L801B72C0:
    lhu $a0, 0x2($s1)
    nop
    addiu $v0, $a0, -0x2
    sltiu $v0, $v0, 0x11
    beq $v0, $zero, .L801B754C
     lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    sll $v0, $a0, 16
    sra $a0, $v0, 16
    mult $a0, $v1
    lh $s3, 0x1E($s1)
    sra $v0, $v0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    bne $a0, $zero, .L801B7318
     addu $a1, $s3, $zero
    addiu $v0, $a1, 0x1
    sh $v0, 0x1E($s1)
.L801B7318:
    slti $v0, $s3, 0x6
    bne $v0, $zero, .L801B7328
     addu $s2, $zero, $zero
    ori $s3, $zero, 0x5
.L801B7328:
    blez $s3, .L801B754C
     nop
.L801B7330:
    lui $v0, %hi(shafts_started)
    lw $v0, %lo(shafts_started)($v0)
    nop
    slti $v0, $v0, 0x1F
    beq $v0, $zero, .L801B754C
     nop
    lui $a0, %hi(RunHadesLightShaft)
    addiu $a0, $a0, %lo(RunHadesLightShaft)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    sh $zero, 0x8($s0)
    sh $zero, 0x4($s0)
    jal func_80042BE0
     sh $zero, 0x6($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B7388
     addu $a0, $v1, $zero
    addiu $a0, $v1, 0x7FF
.L801B7388:
    sra $a0, $a0, 11
    sll $a0, $a0, 11
    lui $v0, %hi(shafts_started)
    lw $v0, %lo(shafts_started)($v0)
    subu $a0, $v1, $a0
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a0, $a0, $v0
    jal func_80042BE0
     sh $a0, 0xE($s0)
    lui $v1, 0xB11F
    ori $v1, $v1, 0xD3B9
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    lh $a0, 0x2($s1)
    subu $v0, $v0, $v1
    addiu $a0, $a0, 0x82
    addu $v1, $v0, $a0
    srl $v0, $v1, 31
    addu $v0, $v1, $v0
    srl $v0, $v0, 1
    sh $v0, 0x16($s0)
    jal func_80042BE0
     sh $v0, 0x14($s0)
    lui $v1, 0x68DB
    ori $v1, $v1, 0x8BAD
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x60E
    jal func_80042BE0
     sh $v0, 0x18($s0)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    lui $v1, %hi(shafts_started)
    lhu $v1, %lo(shafts_started)($v1)
    nop
    sh $v1, 0x1C($s0)
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xFA
    subu $v0, $zero, $v0
    jal func_80042BE0
     sh $v0, 0x1A($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B74CC
     addiu $s2, $s2, 0x1
    addiu $v0, $v1, 0x3
.L801B74CC:
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    lui $a0, %hi(shafts_started)
    lw $a0, %lo(shafts_started)($a0)
    addiu $v0, $v0, 0x4
    sh $v0, 0x1E($s0)
    lui $v0, %hi(trails)
    addiu $v0, $v0, %lo(trails)
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v0, $v1, $v0
    sw $zero, 0x8($v0)
    sw $zero, 0x4($v0)
    ori $v0, $zero, 0xE
    addiu $a0, $a0, 0x1
    lui $at, %hi(D_801F125C)
    addiu $at, $at, %lo(D_801F125C)
    addu $at, $at, $v1
    sw $v0, 0x0($at)
    slt $v0, $s2, $s3
    lui $at, %hi(trails)
    addiu $at, $at, %lo(trails)
    addu $at, $at, $v1
    sw $zero, 0x0($at)
    lui $at, %hi(shafts_started)
    sw $a0, %lo(shafts_started)($at)
    bne $v0, $zero, .L801B7330
     nop
.L801B754C:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x12
    bne $v0, $zero, .L801B7564
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B7564:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B7574:
    lw $ra, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
