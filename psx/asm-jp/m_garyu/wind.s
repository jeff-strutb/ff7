# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_garyu 801B00B0 UpdateFinishingTouchRock
# WHAT IT DOES: Draws one rock the wind throws up and moves it on.
# HOW: One of three models. It tumbles and rises faster and faster. It fades from frame 14 on and ends in frame 20.
# Entry: nothing; the running drawing task is the rock: place and step.vy, its turns in valueC and valueD with their steps in stepC and stepD, its
#        size in target and the model's number in otherActor. Exit: the packet pointer moves on.
.section .text.UpdateFinishingTouchRock, "ax", @progbits
.globl UpdateFinishingTouchRock
UpdateFinishingTouchRock:
    addiu $sp, $sp, -0x58
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    addiu $a0, $sp, 0x10
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x14($s1)
    addiu $s0, $sp, 0x18
    sh $zero, 0x12($sp)
    sh $v0, 0x10($sp)
    lhu $v0, 0x18($s1)
    addu $a1, $s0, $zero
    jal RotMatrix
     sh $v0, 0x14($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x1C($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $v0, 0x1E($s1)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(finishing_touch_rock_models)
    addiu $at, $at, %lo(finishing_touch_rock_models)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800004)
    sw $zero, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lui $at, %hi(D_1F800000)
    sw $v1, %lo(D_1F800000)($at)
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0xE
    bne $v0, $zero, .L801B01FC
     lui $a0, 0x1F80
    ori $v0, $zero, 0x8
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lh $v1, 0x2($s1)
    nop
    addiu $v1, $v1, -0xE
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x80
    subu $v1, $v1, $v0
    lui $at, %hi(D_1F80000A)
    sh $v1, %lo(D_1F80000A)($at)
.L801B01FC:
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(finishing_touch_packets)
    lw $a3, %lo(finishing_touch_packets)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(finishing_touch_packets)
    sw $v0, %lo(finishing_touch_packets)($at)
    slti $v1, $v1, 0x14
    bne $v1, $zero, .L801B0234
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0234:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0298
     nop
    lhu $a2, 0x2($s1)
    lhu $v0, 0x6($s1)
    lhu $a0, 0xE($s1)
    lhu $v1, 0xE($s1)
    lhu $a1, 0x1A($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 19
    addu $v1, $v1, $v0
    lhu $v0, 0x14($s1)
    lhu $a0, 0x16($s1)
    sh $v1, 0xE($s1)
    lhu $v1, 0x18($s1)
    addiu $a2, $a2, 0x1
    sh $a2, 0x2($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x14($s1)
    sh $v1, 0x18($s1)
.L801B0298:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_garyu 801B02B0 PrepareFinishingTouchWind
# WHAT IT DOES: Makes the wind's quads ready and puts its rings where they start.
# HOW: Fills in all that does not change of 15 rows of 16 quads, for both pictures: the texture runs round the tube twice, to and fro, and once from
#      top to bottom. The rings stand 0 to 10 units high with a radius of 600.
# Entry: nothing. Exit: the quads and the rings.
.section .text.PrepareFinishingTouchWind, "ax", @progbits
.globl PrepareFinishingTouchWind
PrepareFinishingTouchWind:
    addiu $sp, $sp, -0x8
    sw $s0, 0x0($sp)
    ori $t8, $zero, 0x3FF0
    addu $t0, $zero, $zero
    addiu $t7, $zero, -0x2
    lui $t9, %hi(finishing_touch_wind_quads)
    addiu $t9, $t9, %lo(finishing_touch_wind_quads)
    lui $t6, 0x900
    addu $t5, $zero, $zero
.L801B02D4:
    sll $v0, $t0, 12
    bgez $v0, .L801B02E8
     sra $v1, $v0, 4
    addiu $v0, $v0, 0xF
    sra $v1, $v0, 4
.L801B02E8:
    sll $v0, $v1, 7
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    sra $v0, $v0, 12
    subu $t3, $t7, $v0
    addiu $v0, $t0, 0x1
    sll $v0, $v0, 12
    bgez $v0, .L801B0314
     sra $v1, $v0, 4
    addiu $v0, $v0, 0xF
    sra $v1, $v0, 4
.L801B0314:
    sll $v0, $v1, 7
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    sra $v0, $v0, 12
    subu $t2, $t7, $v0
    addu $a1, $zero, $zero
    addu $t4, $t5, $zero
    addu $t1, $t9, $zero
.L801B0334:
    bgez $a1, .L801B0340
     addu $v0, $a1, $zero
    addiu $v0, $a1, 0x7
.L801B0340:
    sra $v1, $v0, 3
    sll $v0, $v1, 3
    subu $v1, $a1, $v0
    slti $v0, $v1, 0x4
    beq $v0, $zero, .L801B0364
     sll $v0, $v1, 4
    addu $a3, $v0, $zero
    j .L801B0378
     ori $a2, $v0, 0xF
.L801B0364:
    ori $v0, $zero, 0x8
    subu $v1, $v0, $v1
    sll $v0, $v1, 4
    addiu $a3, $v0, -0x1
    addiu $a2, $v0, -0x10
.L801B0378:
    addu $a0, $zero, $zero
    addu $v1, $t4, $t1
.L801B0380:
    lui $v0, 0x2E80
    ori $v0, $v0, 0x8080
    sw $v0, 0x4($v1)
    ori $v0, $zero, 0xAC
    sw $t6, 0x0($v1)
    sb $a3, 0x1C($v1)
    sb $a3, 0xC($v1)
    sb $a2, 0x24($v1)
    sb $a2, 0x14($v1)
    sb $t2, 0x15($v1)
    sb $t2, 0xD($v1)
    sb $t3, 0x25($v1)
    sb $t3, 0x1D($v1)
    sh $t8, 0xE($v1)
    sh $v0, 0x16($v1)
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x2
    bne $v0, $zero, .L801B0380
     addiu $v1, $v1, 0x28
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x10
    bne $v0, $zero, .L801B0334
     addiu $t1, $t1, 0x50
    addiu $t0, $t0, 0x1
    slti $v0, $t0, 0xF
    bne $v0, $zero, .L801B02D4
     addiu $t5, $t5, 0x500
    addu $t0, $zero, $zero
    lui $a2, 0x8888
    ori $a2, $a2, 0x8889
    ori $a3, $zero, 0x258
    addu $a1, $zero, $zero
    addu $a0, $zero, $zero
.L801B0404:
    mult $a1, $a2
    addiu $t0, $t0, 0x1
    sra $v1, $a1, 31
    lui $at, %hi(finishing_touch_wind_rings)
    addiu $at, $at, %lo(finishing_touch_wind_rings)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    lui $at, %hi(D_801D9F98)
    addiu $at, $at, %lo(D_801D9F98)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    lui $at, %hi(D_801D9FA4)
    addiu $at, $at, %lo(D_801D9FA4)
    addu $at, $at, $a0
    sw $a3, 0x0($at)
    mfhi $s0
    addu $v0, $s0, $a1
    addiu $a1, $a1, 0xA
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D9F96)
    addiu $at, $at, %lo(D_801D9F96)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    slti $v0, $t0, 0x10
    bne $v0, $zero, .L801B0404
     addiu $a0, $a0, 0x14
    lw $s0, 0x0($sp)
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine m_garyu 801B0480 DrawFinishingTouchWind
# WHAT IT DOES: Draws the wind.
# HOW: Works out the 16 points of each ring from its centre and radius, each ring turned a little against the one before it. Between two rings lies a
#      row of quads. The points of the last ring are kept, so each is worked out once. Quads come from one of two sets, by turns.
# Entry: the turn of the first ring, the light. Exit: nothing.
.section .text.DrawFinishingTouchWind, "ax", @progbits
.globl DrawFinishingTouchWind
DrawFinishingTouchWind:
    addiu $sp, $sp, -0x58
    sll $v0, $a1, 8
    or $v0, $a1, $v0
    sll $a1, $a1, 16
    or $v0, $v0, $a1
    lui $v1, 0x2E00
    or $v0, $v0, $v1
    sw $v0, 0x28($sp)
    lui $v0, %hi(finishing_touch_draw_work)
    lw $v0, %lo(finishing_touch_draw_work)($v0)
    sw $s7, 0x4C($sp)
    addu $s7, $a0, $zero
    sw $s6, 0x48($sp)
    addu $s6, $zero, $zero
    sw $s2, 0x38($sp)
    addu $s2, $zero, $zero
    sw $s1, 0x34($sp)
    addu $s1, $s7, $zero
    sw $ra, 0x54($sp)
    sw $fp, 0x50($sp)
    sw $s5, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s0, 0x30($sp)
    lui $a2, %hi(finishing_touch_wind_rings)
    addiu $a2, $a2, %lo(finishing_touch_wind_rings)
    lwl $v1, 0x3($a2)
    lwr $v1, 0x0($a2)
    lwl $a0, 0x7($a2)
    lwr $a0, 0x4($a2)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lui $s4, %hi(D_801D9FA4)
    lw $s4, %lo(D_801D9FA4)($s4)
.L801B0510:
    jal rsin
     addu $a0, $s1, $zero
    mult $s4, $v0
    sll $s0, $s2, 3
    sll $v0, $s6, 7
    lui $a0, %hi(finishing_touch_draw_work)
    lw $a0, %lo(finishing_touch_draw_work)($a0)
    addu $s0, $s0, $v0
    addu $a1, $a0, $s0
    lhu $v0, 0x0($a0)
    mflo $t1
    sra $v1, $t1, 12
    addu $v0, $v0, $v1
    sh $v0, 0x10($a1)
    lhu $v0, 0x2($a0)
    addu $a0, $s1, $zero
    jal rcos
     sh $v0, 0x12($a1)
    mult $s4, $v0
    lui $v0, %hi(finishing_touch_draw_work)
    lw $v0, %lo(finishing_touch_draw_work)($v0)
    addiu $s2, $s2, 0x1
    addu $s0, $v0, $s0
    lhu $v0, 0x4($v0)
    mflo $t1
    sra $v1, $t1, 12
    addu $v0, $v0, $v1
    sh $v0, 0x14($s0)
    slti $v0, $s2, 0x10
    bne $v0, $zero, .L801B0510
     addiu $s1, $s1, 0x100
    ori $fp, $zero, 0x500
    ori $s5, $zero, 0x14
.L801B0594:
    xori $s6, $s6, 0x1
    addiu $s7, $s7, -0x40
    addu $s1, $zero, $zero
    lui $v0, %hi(finishing_touch_draw_work)
    lw $v0, %lo(finishing_touch_draw_work)($v0)
    addu $s2, $s7, $zero
    lui $at, %hi(D_801D9F97)
    addiu $at, $at, %lo(D_801D9F97)
    addu $at, $at, $s5
    lwl $v1, 0x0($at)
    lui $at, %hi(finishing_touch_wind_rings)
    addiu $at, $at, %lo(finishing_touch_wind_rings)
    addu $at, $at, $s5
    lwr $v1, 0x0($at)
    lui $at, %hi(D_801D9F9B)
    addiu $at, $at, %lo(D_801D9F9B)
    addu $at, $at, $s5
    lwl $a0, 0x0($at)
    lui $at, %hi(D_801D9F98)
    addiu $at, $at, %lo(D_801D9F98)
    addu $at, $at, $s5
    lwr $a0, 0x0($at)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lui $at, %hi(D_801D9FA4)
    addiu $at, $at, %lo(D_801D9FA4)
    addu $at, $at, $s5
    lw $s4, 0x0($at)
.L801B060C:
    jal rsin
     addu $a0, $s2, $zero
    mult $s4, $v0
    sll $s0, $s1, 3
    sll $s3, $s6, 7
    lui $a0, %hi(finishing_touch_draw_work)
    lw $a0, %lo(finishing_touch_draw_work)($a0)
    addu $s0, $s0, $s3
    addu $a1, $a0, $s0
    lhu $v0, 0x0($a0)
    mflo $t1
    sra $v1, $t1, 12
    addu $v0, $v0, $v1
    sh $v0, 0x10($a1)
    lhu $v0, 0x2($a0)
    addu $a0, $s2, $zero
    jal rcos
     sh $v0, 0x12($a1)
    mult $s4, $v0
    lui $v0, %hi(finishing_touch_draw_work)
    lw $v0, %lo(finishing_touch_draw_work)($v0)
    addiu $s1, $s1, 0x1
    addu $s0, $v0, $s0
    lhu $v0, 0x4($v0)
    mflo $t1
    sra $v1, $t1, 12
    addu $v0, $v0, $v1
    sh $v0, 0x14($s0)
    slti $v0, $s1, 0x10
    bne $v0, $zero, .L801B060C
     addiu $s2, $s2, 0x100
    addu $s1, $zero, $zero
    addu $s4, $fp, $zero
    addiu $s3, $s3, 0x10
    addiu $s2, $s1, 0x1
.L801B0698:
    addu $a3, $s2, $zero
    sll $v1, $s1, 2
    addu $v1, $v1, $s1
    sll $v1, $v1, 4
    lui $v0, %hi(D_801D9BD4)
    addiu $v0, $v0, %lo(D_801D9BD4)
    addu $v1, $v1, $v0
    addu $v1, $s4, $v1
    sll $t0, $s1, 3
    lui $a0, %hi(finishing_touch_wind_side)
    lw $a0, %lo(finishing_touch_wind_side)($a0)
    lui $a2, %hi(finishing_touch_draw_work)
    lw $a2, %lo(finishing_touch_draw_work)($a2)
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $s0, $v1, $v0
    addu $a1, $a2, $s3
    bgez $s2, .L801B06EC
     addu $a0, $a1, $t0
    addiu $a3, $s1, 0x10
.L801B06EC:
    sra $v1, $a3, 4
    sll $v1, $v1, 4
    subu $v1, $s2, $v1
    sll $v1, $v1, 3
    addu $a1, $a1, $v1
    addiu $v0, $s0, 0x8
    sw $v0, 0x10($sp)
    addiu $v0, $s0, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s0, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s0, 0x20
    sw $v0, 0x1C($sp)
    addiu $v0, $a2, 0x114
    sw $v0, 0x20($sp)
    addiu $v0, $a2, 0x118
    xori $a3, $s6, 0x1
    sll $a3, $a3, 7
    addiu $a3, $a3, 0x10
    addu $a3, $a2, $a3
    addu $a2, $a3, $t0
    addu $a3, $a3, $v1
    jal RotAverage4
     sw $v0, 0x24($sp)
    lui $a0, %hi(finishing_touch_draw_work)
    lw $a0, %lo(finishing_touch_draw_work)($a0)
    nop
    sw $v0, 0x110($a0)
    lw $v0, 0x118($a0)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B07A0
     addu $s1, $s2, $zero
    lw $t1, 0x28($sp)
    addu $a1, $s0, $zero
    sw $t1, 0x4($s0)
    lw $a0, 0x110($a0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $v0, $a0
    addu $s1, $s2, $zero
.L801B07A0:
    slti $v0, $s1, 0x10
    bne $v0, $zero, .L801B0698
     addiu $s2, $s1, 0x1
    addiu $s5, $s5, 0x14
    slti $v0, $s5, 0x140
    bne $v0, $zero, .L801B0594
     addiu $fp, $fp, 0x500
    lui $v0, %hi(finishing_touch_wind_side)
    lw $v0, %lo(finishing_touch_wind_side)($v0)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(finishing_touch_wind_side)
    sw $v0, %lo(finishing_touch_wind_side)($at)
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

# @routine m_garyu 801B0808 ShapeFinishingTouchWind
# WHAT IT DOES: Gives the wind its shape for this frame.
# HOW: The lowest ring's sway changes at random. Every other ring takes over the sway of the one below it, a little changed, so it runs up through
#      the tube. The sway puts a ring off the middle, more the higher it is. The radius gets smaller towards the middle of the height.
# Entry: the wind's height, its radius, how far the highest ring is off the middle, the part of the radius left at the narrowest place. Exit: the
#      rings.
.section .text.ShapeFinishingTouchWind, "ax", @progbits
.globl ShapeFinishingTouchWind
ShapeFinishingTouchWind:
    addiu $sp, $sp, -0x58
    sw $s4, 0x40($sp)
    ori $s4, $zero, 0xF
    sw $s6, 0x48($sp)
    lui $s6, %hi(finishing_touch_sway)
    addiu $s6, $s6, %lo(finishing_touch_sway)
    sw $fp, 0x50($sp)
    addiu $fp, $s6, 0x2
    sw $s7, 0x4C($sp)
    addiu $s7, $s6, 0x4
    sw $s3, 0x3C($sp)
    lui $s3, %hi(finishing_touch_sway_angles)
    addiu $s3, $s3, %lo(finishing_touch_sway_angles)
    sw $s1, 0x34($sp)
    ori $s1, $zero, 0x12C
    sw $s5, 0x44($sp)
    ori $s5, $zero, 0x118
    sw $ra, 0x54($sp)
    sw $s2, 0x38($sp)
    sw $s0, 0x30($sp)
    sw $a0, 0x10($sp)
    sw $a1, 0x18($sp)
    sw $a2, 0x20($sp)
    sw $a3, 0x28($sp)
.L801B0868:
    lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $s4, 12
    mult $v1, $v0
    mfhi $t0
    addu $v0, $t0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    blez $s4, .L801B097C
     subu $s2, $v0, $v1
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    lui $at, %hi(D_801D9F88)
    addiu $at, $at, %lo(D_801D9F88)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    addu $a0, $v1, $zero
    bgez $v1, .L801B08BC
     addiu $a1, $v0, -0x10
    addiu $a0, $v1, 0x1F
.L801B08BC:
    sra $v0, $a0, 5
    sll $v0, $v0, 5
    subu $v0, $v1, $v0
    addu $v0, $a1, $v0
    lui $at, %hi(D_801D9F9C)
    addiu $at, $at, %lo(D_801D9F9C)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    lui $at, %hi(D_801D9F9E)
    addiu $at, $at, %lo(D_801D9F9E)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    addu $a0, $v1, $zero
    bgez $v1, .L801B0908
     addiu $a1, $v0, -0x10
    addiu $a0, $v1, 0x1F
.L801B0908:
    sra $v0, $a0, 5
    sll $v0, $v0, 5
    subu $v0, $v1, $v0
    addu $v0, $a1, $v0
    lui $at, %hi(D_801D9F9E)
    addiu $at, $at, %lo(D_801D9F9E)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    lui $at, %hi(D_801D9FA0)
    addiu $at, $at, %lo(D_801D9FA0)
    addu $at, $at, $s5
    lhu $v0, 0x0($at)
    addu $a0, $v1, $zero
    bgez $v1, .L801B0954
     addiu $a1, $v0, -0x10
    addiu $a0, $v1, 0x1F
.L801B0954:
    sra $v0, $a0, 5
    sll $v0, $v0, 5
    subu $v0, $v1, $v0
    addu $v0, $a1, $v0
    lui $at, %hi(D_801D9FA0)
    addiu $at, $at, %lo(D_801D9FA0)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    j .L801B0AB4
     nop
.L801B097C:
    lhu $v0, 0x0($s6)
    nop
    lui $at, %hi(D_801D9F9C)
    addiu $at, $at, %lo(D_801D9F9C)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lhu $v0, 0x2($s6)
    nop
    lui $at, %hi(D_801D9F9E)
    addiu $at, $at, %lo(D_801D9F9E)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lhu $v0, 0x4($s6)
    nop
    lui $at, %hi(D_801D9FA0)
    addiu $at, $at, %lo(D_801D9FA0)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    lhu $v0, 0x0($s3)
    addu $a0, $v1, $zero
    bgez $v1, .L801B09E4
     addiu $a1, $v0, -0x80
    addiu $a0, $v1, 0xFF
.L801B09E4:
    sra $v0, $a0, 8
    sll $v0, $v0, 8
    subu $v0, $v1, $v0
    addu $v0, $a1, $v0
    jal func_80042BE0
     sh $v0, 0x0($s3)
    addu $v1, $v0, $zero
    lhu $v0, 0x2($s3)
    addu $a0, $v1, $zero
    bgez $v1, .L801B0A14
     addiu $a1, $v0, -0x80
    addiu $a0, $v1, 0xFF
.L801B0A14:
    sra $v0, $a0, 8
    sll $v0, $v0, 8
    subu $v0, $v1, $v0
    addu $v0, $a1, $v0
    jal func_80042BE0
     sh $v0, 0x2($s3)
    addu $v1, $v0, $zero
    lhu $v0, 0x4($s3)
    addu $a1, $v1, $zero
    bgez $v1, .L801B0A44
     addiu $a2, $v0, -0x80
    addiu $a1, $v1, 0xFF
.L801B0A44:
    sra $v0, $a1, 8
    sll $v0, $v0, 8
    subu $v0, $v1, $v0
    lh $a0, 0x0($s3)
    addu $v0, $a2, $v0
    jal rsin
     sh $v0, 0x4($s3)
    sll $v0, $v0, 9
    sra $v0, $v0, 12
    lhu $v1, 0x0($s6)
    lui $a0, %hi(D_801D6286)
    lh $a0, %lo(D_801D6286)($a0)
    addu $v1, $v1, $v0
    jal rsin
     sh $v1, 0x0($s6)
    sll $v0, $v0, 9
    sra $v0, $v0, 12
    lhu $v1, 0x0($fp)
    lui $a0, %hi(D_801D6288)
    lh $a0, %lo(D_801D6288)($a0)
    addu $v1, $v1, $v0
    jal rsin
     sh $v1, 0x0($fp)
    sll $v0, $v0, 9
    lhu $v1, 0x0($s7)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x0($s7)
.L801B0AB4:
    lui $at, %hi(D_801D9F9C)
    addiu $at, $at, %lo(D_801D9F9C)
    addu $at, $at, $s1
    lh $a0, 0x0($at)
    jal rsin
     addu $s0, $zero, $zero
    lui $v1, %hi(finishing_touch_shape_work)
    lw $v1, %lo(finishing_touch_shape_work)($v1)
    srl $v0, $v0, 3
    sh $v0, 0x0($v1)
    lui $at, %hi(D_801D9F9E)
    addiu $at, $at, %lo(D_801D9F9E)
    addu $at, $at, $s1
    lh $a0, 0x0($at)
    jal rsin
     nop
    lui $v1, %hi(finishing_touch_shape_work)
    lw $v1, %lo(finishing_touch_shape_work)($v1)
    srl $v0, $v0, 3
    sh $v0, 0x2($v1)
    lui $at, %hi(D_801D9FA0)
    addiu $at, $at, %lo(D_801D9FA0)
    addu $at, $at, $s1
    lh $a0, 0x0($at)
    jal rsin
     nop
    lui $a0, %hi(finishing_touch_shape_work)
    lw $a0, %lo(finishing_touch_shape_work)($a0)
    srl $v0, $v0, 3
    addiu $a1, $a0, 0x18
    jal RotMatrixYXZ
     sh $v0, 0x4($a0)
    sll $v0, $s2, 3
    subu $v0, $v0, $s2
    sll $v0, $v0, 9
    sra $v0, $v0, 12
    lw $t0, 0x20($sp)
    addiu $v0, $v0, 0x200
    mult $t0, $v0
    lui $a1, %hi(finishing_touch_shape_work)
    lw $a1, %lo(finishing_touch_shape_work)($a1)
    nop
    addiu $a0, $a1, 0x18
    addu $a2, $a1, $zero
    sh $zero, 0x2($a1)
    sh $zero, 0x4($a1)
    mflo $t0
    sra $v0, $t0, 12
    jal ApplyMatrixSV
     sh $v0, 0x0($a1)
    lw $t0, 0x10($sp)
    nop
    mult $t0, $s2
    lui $a1, %hi(finishing_touch_shape_work)
    lw $a1, %lo(finishing_touch_shape_work)($a1)
    nop
    lhu $v0, 0x0($a1)
    nop
    lui $at, %hi(finishing_touch_wind_rings)
    addiu $at, $at, %lo(finishing_touch_wind_rings)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lhu $v0, 0x2($a1)
    sll $a0, $s2, 11
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    mflo $t0
    sra $v1, $t0, 12
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D9F96)
    addiu $at, $at, %lo(D_801D9F96)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lhu $v0, 0x4($a1)
    nop
    lui $at, %hi(D_801D9F98)
    addiu $at, $at, %lo(D_801D9F98)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal rsin
     sra $a0, $a0, 12
    addu $a1, $v0, $zero
.L801B0BFC:
    bgez $a1, .L801B0C08
     addu $a0, $a1, $zero
    addiu $a0, $a1, 0x3
.L801B0C08:
    jal rsin
     sra $a0, $a0, 2
    addiu $s0, $s0, 0x1
    blez $s0, .L801B0BFC
     addu $a1, $v0, $zero
    lw $t0, 0x28($sp)
    ori $v1, $zero, 0x1000
    subu $v0, $v1, $t0
    mult $v0, $a1
    mflo $t0
    sra $v0, $t0, 12
    lw $t0, 0x18($sp)
    subu $v1, $v1, $v0
    mult $t0, $v1
    addiu $s5, $s5, -0x14
    addiu $s4, $s4, -0x1
    mflo $t0
    sra $v0, $t0, 12
    lui $at, %hi(D_801D9FA4)
    addiu $at, $at, %lo(D_801D9FA4)
    addu $at, $at, $s1
    sw $v0, 0x0($at)
    bgez $s4, .L801B0868
     addiu $s1, $s1, -0x14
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

# @routine m_garyu 801B0C9C UpdateFinishingTouchWind
# WHAT IT DOES: Runs the wind.
# HOW: Four parts with their own size: it rises where the sword was (17 frames), runs to the targets (10), grows (22) and sinks (17). It fades in
#      over 10 frames and out from frame 54 on. From frame 32 to 54 it throws up three rocks a frame, but not when more than 50 drawing tasks are at
#      work. While the battle is paused it is drawn but does not change.
# Entry: nothing; the running drawing task holds the place and the step. Exit: the wind's place and radius for the dust.
.section .text.UpdateFinishingTouchWind, "ax", @progbits
.globl UpdateFinishingTouchWind
UpdateFinishingTouchWind:
    addiu $sp, $sp, -0x48
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B0CFC
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0CFC
     nop
    jal PrepareFinishingTouchWind
     nop
.L801B0CFC:
    lh $a0, 0x2($s2)
    nop
    slti $v0, $a0, 0xA
    beq $v0, $zero, .L801B0D30
     lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    sll $v0, $a0, 7
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $t1
    sra $v1, $t1, 2
    j .L801B0D68
     subu $s0, $v1, $v0
.L801B0D30:
    slti $v0, $a0, 0x36
    bne $v0, $zero, .L801B0D68
     ori $s0, $zero, 0x80
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    addiu $v0, $a0, -0x36
    sll $v0, $v0, 7
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $t1
    sra $v1, $t1, 1
    subu $v1, $v1, $v0
    ori $v0, $zero, 0x80
    subu $s0, $v0, $v1
.L801B0D68:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1020
     nop
    lh $a1, 0x2($s2)
    nop
    slti $v0, $a1, 0x11
    beq $v0, $zero, .L801B0E08
     lui $v1, 0x7878
    ori $v1, $v1, 0x7879
    sll $v0, $a1, 12
    mult $v0, $v1
    ori $a3, $zero, 0xE00
    sra $v0, $v0, 31
    mfhi $t1
    sra $v1, $t1, 3
    subu $a1, $v1, $v0
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    addu $v0, $v1, $v0
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    sll $v0, $v0, 1
    sra $v0, $v0, 12
    addiu $t0, $v0, 0xA
    sll $v0, $a1, 5
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    sra $v0, $v0, 12
    addiu $s3, $v0, 0x258
    sll $v1, $v1, 3
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    sra $v1, $v1, 12
    j .L801B1014
     addiu $a2, $v1, 0x32
.L801B0E08:
    addiu $a1, $a1, -0x11
    slti $v0, $a1, 0xA
    beq $v0, $zero, .L801B0EDC
     lui $a0, 0x6666
    ori $a0, $a0, 0x6667
    sll $a1, $a1, 12
    mult $a1, $a0
    lhu $v0, 0x4($s2)
    lhu $v1, 0xC($s2)
    sra $a1, $a1, 31
    addu $v0, $v0, $v1
    sh $v0, 0x4($s2)
    lhu $v0, 0x8($s2)
    lhu $v1, 0x10($s2)
    lhu $a0, 0xC($s2)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s2)
    sll $v0, $a0, 16
    sra $v0, $v0, 19
    lhu $v1, 0x10($s2)
    subu $a0, $a0, $v0
    sh $a0, 0xC($s2)
    sll $v0, $v1, 16
    sra $v0, $v0, 19
    subu $v1, $v1, $v0
    sh $v1, 0x10($s2)
    mfhi $t1
    sra $v0, $t1, 2
    subu $a1, $v0, $a1
    sll $v0, $a1, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 5
    addu $v0, $v0, $a1
    sll $v0, $v0, 3
    sra $v0, $v0, 12
    addiu $t0, $v0, 0x320
    sll $v0, $a1, 5
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sll $v1, $v0, 3
    sra $v1, $v1, 12
    addiu $s3, $v1, 0x44C
    sll $v0, $v0, 1
    sra $v0, $v0, 12
    addiu $a2, $v0, 0xFA
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 8
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    j .L801B1014
     addiu $a3, $v0, 0xE00
.L801B0EDC:
    addiu $a1, $a1, -0xA
    slti $v0, $a1, 0x16
    beq $v0, $zero, .L801B0F70
     lui $v1, 0x2E8B
    ori $v1, $v1, 0xA2E9
    sll $v0, $a1, 12
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $t1
    sra $v1, $t1, 2
    subu $a1, $v1, $v0
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 8
    sra $v0, $v0, 12
    addiu $t0, $v0, 0xA28
    sll $a0, $a1, 5
    subu $a0, $a0, $a1
    sll $v0, $a0, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 4
    sra $v0, $v0, 12
    addiu $s3, $v0, 0x834
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    sra $v0, $v0, 12
    addiu $a2, $v0, 0x1F4
    sll $a0, $a0, 5
    subu $a0, $zero, $a0
    sra $a0, $a0, 12
    j .L801B1014
     addiu $a3, $a0, 0x900
.L801B0F70:
    addiu $a1, $a1, -0x16
    slti $v0, $a1, 0x11
    bne $v0, $zero, .L801B0F8C
     lui $v1, 0x7878
    addiu $v0, $zero, -0x1
    j .L801B12D8
     sh $v0, 0x0($s2)
.L801B0F8C:
    ori $v1, $v1, 0x7879
    sll $v0, $a1, 12
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $t1
    sra $v1, $t1, 3
    subu $a1, $v1, $v0
    sll $v0, $a1, 5
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 5
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $t0, $v0, 0x2328
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 6
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $s3, $v0, 0x1004
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    sll $v0, $v0, 5
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $a2, $v0, 0x6A4
    sll $v0, $a1, 10
    sra $v0, $v0, 12
    addiu $a3, $v0, 0x520
.L801B1014:
    addu $a0, $t0, $zero
    jal ShapeFinishingTouchWind
     addu $a1, $s3, $zero
.L801B1020:
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $v0, %hi(D_801D62A8)
    addiu $v0, $v0, %lo(D_801D62A8)
    lh $v1, 0x4($s2)
    addiu $a1, $v0, -0x14
    sw $v1, 0x0($v0)
    lh $v0, 0x8($s2)
    nop
    lui $at, %hi(D_801D62B0)
    sw $v0, %lo(D_801D62B0)($at)
    jal CompMatrix
     addiu $a2, $sp, 0x10
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lh $a0, 0x2($s2)
    addu $a1, $s0, $zero
    jal DrawFinishingTouchWind
     sll $a0, $a0, 7
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $a2, %hi(finishing_touch_wind_place)
    addiu $a2, $a2, %lo(finishing_touch_wind_place)
    lwl $v1, 0x7($s2)
    lwr $v1, 0x4($s2)
    lwl $a0, 0xB($s2)
    lwr $a0, 0x8($s2)
    swl $v1, 0x3($a2)
    swr $v1, 0x0($a2)
    swl $a0, 0x7($a2)
    swr $a0, 0x4($a2)
    lui $at, %hi(D_801D9DD6)
    sh $s3, %lo(D_801D9DD6)($at)
    bne $v0, $zero, .L801B12D8
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x20
    sltiu $v0, $v0, 0x17
    beq $v0, $zero, .L801B12C8
     nop
    addu $s4, $zero, $zero
.L801B10D0:
    lui $v0, %hi(drawTaskCount)
    lh $v0, %lo(drawTaskCount)($v0)
    nop
    slti $v0, $v0, 0x33
    beq $v0, $zero, .L801B12C8
     nop
    lui $a0, %hi(UpdateFinishingTouchRock)
    addiu $a0, $a0, %lo(UpdateFinishingTouchRock)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    jal func_80042BE0
     addu $s1, $v0, $v1
    addu $v1, $v0, $zero
    bgez $v1, .L801B111C
     nop
    addiu $v0, $v1, 0xFFF
.L801B111C:
    sra $s0, $v0, 12
    sll $v0, $s0, 12
    jal func_80042BE0
     subu $s0, $v1, $v0
    jal rcos
     addu $a0, $s0, $zero
    mult $v0, $s3
    lhu $v0, 0x4($s2)
    mflo $t1
    sra $v1, $t1, 12
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s2)
    addu $a0, $s0, $zero
    jal rsin
     sh $v0, 0x6($s1)
    mult $v0, $s3
    lhu $v0, 0x8($s2)
    mflo $t1
    sra $v1, $t1, 12
    subu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x8($s1)
    lui $v1, 0x4BDA
    ori $v1, $v1, 0x12F7
    mult $v0, $v1
    sra $v1, $v0, 31
    sh $zero, 0x18($s1)
    sh $zero, 0x14($s1)
    mfhi $t1
    sra $a0, $t1, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x26
    subu $v0, $zero, $v0
    jal func_80042BE0
     sh $v0, 0xE($s1)
    lui $v1, 0x473C
    ori $v1, $v1, 0x1AB7
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $t1
    sra $a0, $t1, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x40
    jal func_80042BE0
     sh $v0, 0x16($s1)
    lui $v1, 0xB60B
    ori $v1, $v1, 0x60B7
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $t1
    addu $v1, $t1, $v0
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x30
    jal func_80042BE0
     sh $v0, 0x1A($s1)
    lui $v1, 0x2E8B
    ori $v1, $v1, 0xA2E9
    mult $v0, $v1
    lui $a1, 0x5555
    ori $a1, $a1, 0x5556
    sra $v1, $v0, 31
    mfhi $t1
    sra $a0, $t1, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 7
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x260
    sll $v1, $v0, 16
    sra $a0, $v1, 16
    mult $a0, $a1
    addiu $s4, $s4, 0x1
    sra $v1, $v1, 31
    sh $v0, 0x1C($s1)
    mfhi $t1
    subu $v1, $t1, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    slti $v0, $s4, 0x3
    bne $v0, $zero, .L801B10D0
     sh $a0, 0x1E($s1)
.L801B12C8:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B12D8:
    lw $ra, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop
