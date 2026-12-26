# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_faiga 801B00A4 DrawFire3InnerFlames
# WHAT IT DOES: Draws the inner flames of Fire 3.
# HOW: Place, angle and size make a matrix; the request for the model is made in the fast RAM. The flames get brighter over 13 frames, fade from
#      frame 20 on and end after frame 29.
# Entry: nothing; the running task has the place, the angle and the size, and how both change. Exit: the packet pointer moves on.
.section .text.DrawFire3InnerFlames, "ax", @progbits
.globl DrawFire3InnerFlames
DrawFire3InnerFlames:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0xC($s1)
    lhu $v1, 0xE($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    addu $v0, $v0, $v1
    jal RotMatrix
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x12($s1)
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
    lui $a0, %hi(D_1F800000)
    lui $v0, %hi(fire3_inner_flames_model)
    addiu $v0, $v0, %lo(fire3_inner_flames_model)
    sw $v0, %lo(D_1F800000)($a0)
    ori $v0, $zero, 0x8
    ori $a2, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $a2, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $a1, 0x2($s1)
    nop
    slti $v0, $a1, 0xD
    beq $v0, $zero, .L801B01BC
     ori $v1, $zero, 0xD
    subu $v1, $v1, $a1
    sll $v0, $v1, 3
    j .L801B01D4
     addu $v0, $v0, $v1
.L801B01BC:
    slti $v0, $a1, 0x14
    bne $v0, $zero, .L801B01E0
     addiu $v1, $a1, -0x14
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
.L801B01D4:
    subu $v0, $a2, $v0
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B01E0:
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(fire3_packet_pointer)
    lw $a3, %lo(fire3_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(fire3_packet_pointer)
    sw $v0, %lo(fire3_packet_pointer)($at)
    slti $v1, $v1, 0x1D
    bne $v1, $zero, .L801B0218
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0218:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B026C
     nop
    lhu $v0, 0x12($s1)
    lhu $v1, 0x14($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x12($s1)
    sll $v0, $v0, 16
    bgez $v0, .L801B0250
     ori $v0, $zero, 0x7000
    sh $v0, 0x12($s1)
.L801B0250:
    lhu $v0, 0xC($s1)
    lhu $v1, 0x2($s1)
    lhu $a0, 0x10($s1)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0xC($s1)
    sh $v1, 0x2($s1)
.L801B026C:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_faiga 801B0284 DrawFire3OuterFlames
# WHAT IT DOES: Draws the outer flames of Fire 3.
# HOW: As the inner ones, with another model. They fade from frame 22 on and end after frame 35.
# Entry: nothing; the running task has the place, the angle and the size, and how both change. Exit: the packet pointer moves on.
.section .text.DrawFire3OuterFlames, "ax", @progbits
.globl DrawFire3OuterFlames
DrawFire3OuterFlames:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0xC($s1)
    lhu $v1, 0xE($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    addu $v0, $v0, $v1
    jal RotMatrix
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x12($s1)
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
    lui $a0, %hi(D_1F800000)
    lui $v0, %hi(fire3_outer_flames_model)
    addiu $v0, $v0, %lo(fire3_outer_flames_model)
    sw $v0, %lo(D_1F800000)($a0)
    ori $v0, $zero, 0x8
    ori $a2, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $a2, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $a1, 0x2($s1)
    nop
    slti $v0, $a1, 0xD
    beq $v0, $zero, .L801B0394
     ori $v1, $zero, 0xD
    j .L801B03A0
     subu $v1, $v1, $a1
.L801B0394:
    slti $v0, $a1, 0x16
    bne $v0, $zero, .L801B03B4
     addiu $v1, $a1, -0x16
.L801B03A0:
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    subu $v0, $a2, $v0
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B03B4:
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(fire3_packet_pointer)
    lw $a3, %lo(fire3_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(fire3_packet_pointer)
    sw $v0, %lo(fire3_packet_pointer)($at)
    slti $v1, $v1, 0x23
    bne $v1, $zero, .L801B03EC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B03EC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0440
     nop
    lhu $v0, 0x12($s1)
    lhu $v1, 0x14($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x12($s1)
    sll $v0, $v0, 16
    bgez $v0, .L801B0424
     ori $v0, $zero, 0x7000
    sh $v0, 0x12($s1)
.L801B0424:
    lhu $v0, 0xC($s1)
    lhu $v1, 0x2($s1)
    lhu $a0, 0x10($s1)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0xC($s1)
    sh $v1, 0x2($s1)
.L801B0440:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_faiga 801B0458 DrawFire3SlowFlames
# WHAT IT DOES: Draws the slow flames of Fire 3.
# HOW: The model of the outer flames once more. They fade from frame 23 on and end after frame 36.
# Entry: nothing; the running task has the place, the angle and the size, and how both change. Exit: the packet pointer moves on.
.section .text.DrawFire3SlowFlames, "ax", @progbits
.globl DrawFire3SlowFlames
DrawFire3SlowFlames:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0xC($s1)
    lhu $v1, 0xE($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    addu $v0, $v0, $v1
    jal RotMatrix
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x12($s1)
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
    lui $a0, %hi(D_1F800000)
    lui $v0, %hi(fire3_outer_flames_model)
    addiu $v0, $v0, %lo(fire3_outer_flames_model)
    sw $v0, %lo(D_1F800000)($a0)
    ori $v0, $zero, 0x8
    ori $a2, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $a2, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $a1, 0x2($s1)
    nop
    slti $v0, $a1, 0xD
    beq $v0, $zero, .L801B0568
     ori $v1, $zero, 0xD
    j .L801B0574
     subu $v1, $v1, $a1
.L801B0568:
    slti $v0, $a1, 0x17
    bne $v0, $zero, .L801B0588
     addiu $v1, $a1, -0x17
.L801B0574:
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    subu $v0, $a2, $v0
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B0588:
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(fire3_packet_pointer)
    lw $a3, %lo(fire3_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(fire3_packet_pointer)
    sw $v0, %lo(fire3_packet_pointer)($at)
    slti $v1, $v1, 0x24
    bne $v1, $zero, .L801B05C0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B05C0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0614
     nop
    lhu $v0, 0x12($s1)
    lhu $v1, 0x14($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x12($s1)
    sll $v0, $v0, 16
    bgez $v0, .L801B05F8
     ori $v0, $zero, 0x7000
    sh $v0, 0x12($s1)
.L801B05F8:
    lhu $v0, 0xC($s1)
    lhu $v1, 0x2($s1)
    lhu $a0, 0x10($s1)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0xC($s1)
    sh $v1, 0x2($s1)
.L801B0614:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_faiga 801B062C RunFire3Flames
# WHAT IT DOES: Runs the flames of Fire 3, the dark stage and the hit.
# HOW: The three rings of flames start in frame 8, each at half its size for the target and growing by a thirty-second of it. The stage fades to a
#      dark red over the first 8 frames and comes back from frame 38 on. The targets are hit in frame 29; frame 46 ends it.
# Entry: nothing; the running task has the place and the size of the target. Exit: the stage's colour and fade are set.
.section .text.RunFire3Flames, "ax", @progbits
.globl RunFire3Flames
RunFire3Flames:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B08F0
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s4, %hi(effect_tasks)
    addiu $s4, $s4, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s3, $v0, $s4
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x8
    bne $v1, $v0, .L801B07E8
     slti $v0, $v1, 0x8
    lh $s1, 0x12($s3)
    lui $a0, %hi(DrawFire3InnerFlames)
    addiu $a0, $a0, %lo(DrawFire3InnerFlames)
    jal StartEffectTask
     sll $s1, $s1, 12
    lui $v1, 0x576
    ori $v1, $v1, 0x19F1
    mult $s1, $v1
    sll $v0, $v0, 5
    addu $a2, $v0, $s4
    addiu $v0, $zero, -0x14
    sh $zero, 0xC($a2)
    sh $zero, 0xE($a2)
    sh $v0, 0x10($a2)
    lwl $v0, 0x7($s3)
    lwr $v0, 0x4($s3)
    lwl $v1, 0xB($s3)
    lwr $v1, 0x8($s3)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lui $a0, %hi(DrawFire3OuterFlames)
    addiu $a0, $a0, %lo(DrawFire3OuterFlames)
    sra $s0, $s1, 31
    mfhi $v1
    sra $v0, $v1, 4
    subu $v0, $v0, $s0
    sra $v0, $v0, 1
    sra $v1, $v1, 9
    subu $v1, $v1, $s0
    sh $v0, 0x12($a2)
    jal StartEffectTask
     sh $v1, 0x14($a2)
    lui $v1, 0x1A6D
    ori $v1, $v1, 0x1A7
    mult $s1, $v1
    sll $v0, $v0, 5
    addu $a2, $v0, $s4
    addiu $s2, $zero, -0x400
    addiu $v0, $zero, -0x22
    sh $zero, 0xC($a2)
    sh $s2, 0xE($a2)
    sh $v0, 0x10($a2)
    lwl $v0, 0x7($s3)
    lwr $v0, 0x4($s3)
    lwl $v1, 0xB($s3)
    lwr $v1, 0x8($s3)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lui $a0, %hi(DrawFire3SlowFlames)
    addiu $a0, $a0, %lo(DrawFire3SlowFlames)
    mfhi $v1
    sra $v0, $v1, 6
    subu $v0, $v0, $s0
    sra $v0, $v0, 1
    sra $v1, $v1, 11
    subu $v1, $v1, $s0
    sh $v0, 0x12($a2)
    jal StartEffectTask
     sh $v1, 0x14($a2)
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    mult $s1, $v1
    sll $v0, $v0, 5
    addu $a2, $v0, $s4
    addiu $v0, $zero, -0x1A
    sh $zero, 0xC($a2)
    sh $s2, 0xE($a2)
    sh $v0, 0x10($a2)
    lwl $v0, 0x7($s3)
    lwr $v0, 0x4($s3)
    lwl $v1, 0xB($s3)
    lwr $v1, 0x8($s3)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    mfhi $v1
    sra $v0, $v1, 6
    subu $v0, $v0, $s0
    sra $v0, $v0, 1
    sra $v1, $v1, 11
    subu $v1, $v1, $s0
    sh $v0, 0x12($a2)
    sh $v1, 0x14($a2)
    lh $v1, 0x2($s3)
    nop
    slti $v0, $v1, 0x8
.L801B07E8:
    beq $v0, $zero, .L801B0820
     ori $v0, $zero, 0x20
    lui $at, %hi(stage_colour_red)
    sb $v0, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lh $v1, 0x2($s3)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    j .L801B0870
     sll $s1, $v0, 6
.L801B0820:
    slti $v0, $v1, 0x26
    bne $v0, $zero, .L801B086C
     ori $s1, $zero, 0xE00
    addiu $v0, $v1, -0x26
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    ori $v0, $zero, 0xE00
    subu $v0, $v0, $v1
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    bgez $v0, .L801B086C
     nop
    addu $s1, $zero, $zero
.L801B086C:
    lh $v1, 0x2($s3)
.L801B0870:
    ori $v0, $zero, 0x1D
    bne $v1, $v0, .L801B08B4
     nop
    addu $s0, $zero, $zero
    ori $s2, $zero, 0x1
.L801B0884:
    lui $v1, %hi(fire3_targets)
    lw $v1, %lo(fire3_targets)($v1)
    sllv $v0, $s2, $s0
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B08A4
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B08A4:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B0884
     nop
.L801B08B4:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x2E
    bne $v0, $zero, .L801B08D8
     addiu $v0, $zero, -0x1
    addu $s1, $zero, $zero
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    sh $v0, 0x0($s3)
.L801B08D8:
    lui $at, %hi(stage_fade_level)
    sh $s1, %lo(stage_fade_level)($at)
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B08F0:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_faiga 801B0914 DrawFire3Flash
# WHAT IT DOES: Draws the flash Fire 3 begins with, and makes the screen flash white twice with it.
# HOW: A sprite that shrinks in each frame and has its first size again in frame 5. The screen goes white in frames 2 and 6 and comes back after
#      each.
# Entry: nothing; the running task has the place and the size. Exit: the packet pointer moves on.
.section .text.DrawFire3Flash, "ax", @progbits
.globl DrawFire3Flash
DrawFire3Flash:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    addiu $a0, $s0, 0x4
    lh $a2, 0x10($s0)
    lh $a1, 0x12($s0)
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $a0, %hi(fire3_flash_request)
    addiu $a0, $a0, %lo(fire3_flash_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(fire3_packet_pointer)
    lw $a3, %lo(fire3_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s0)
    lui $at, %hi(fire3_packet_pointer)
    sw $v0, %lo(fire3_packet_pointer)($at)
    slti $v1, $v1, 0xC
    bne $v1, $zero, .L801B098C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B098C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0A24
     nop
    lh $v1, 0x2($s0)
    nop
    sltiu $v0, $v1, 0xC
    beq $v0, $zero, .L801B0A14
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0000)
    addiu $at, $at, %lo(D_801B0000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B09D0:
    jal FadeScreenToWhite
     ori $a0, $zero, 0x1
    j .L801B0A00
     nop
.L801B09E0:
    j .L801B09F8
     ori $a0, $zero, 0x2
.L801B09E8:
    lhu $v0, 0x16($s0)
    j .L801B0A14
     sh $v0, 0x12($s0)
.L801B09F4:
    ori $a0, $zero, 0x4
.L801B09F8:
    jal FadeScreenFromWhite
     nop
.L801B0A00:
    lhu $v0, 0x12($s0)
    lhu $v1, 0x14($s0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x12($s0)
.L801B0A14:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0A24:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table m_faiga 801B0000 D_801B0000
.section .rodata.D_801B0000, "a", @progbits
.globl D_801B0000
D_801B0000:
    .word .L801B0A00
    .word .L801B0A00
    .word .L801B09D0
    .word .L801B09E0
    .word .L801B09E8
    .word .L801B0A00
    .word .L801B09D0
    .word .L801B09F4
    .word .L801B0A00
    .word .L801B0A00
    .word .L801B0A00
    .word .L801B0A00

# @routine m_faiga 801B0A38 DrawFire3Explosion
# WHAT IT DOES: Draws one explosion of Fire 3.
# HOW: An animated sprite, one picture in each frame, drawn nearer to the camera by a quarter of its size. It ends after frame 7.
# Entry: nothing; the running task has the place and the size. Exit: the packet pointer moves on.
.section .text.DrawFire3Explosion, "ax", @progbits
.globl DrawFire3Explosion
DrawFire3Explosion:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x2($s1)
    lui $s0, %hi(D_801CAFC0)
    addiu $s0, $s0, %lo(D_801CAFC0)
    sh $v0, 0x0($s0)
    lhu $a2, 0x12($s1)
    addiu $a0, $s1, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 18
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(fire3_packet_pointer)
    lw $a3, %lo(fire3_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(fire3_packet_pointer)
    sw $v0, %lo(fire3_packet_pointer)($at)
    slti $v1, $v1, 0x7
    bne $v1, $zero, .L801B0AC8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0AC8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0AEC
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0AEC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_faiga 801B0B04 RunFire3Explosions
# WHAT IT DOES: Starts the explosions of Fire 3 around the target.
# HOW: Three in each of the frames 3 to 36, at random places up to one and a half times the target's size away. Their size is half to one and a half
#      times that of the target, and gets larger from frame to frame.
# Entry: nothing; the running task has the place and the size of the target. Exit: nothing.
.section .text.RunFire3Explosions, "ax", @progbits
.globl RunFire3Explosions
RunFire3Explosions:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0D20
     addu $s3, $v0, $v1
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, -0x3
    sltiu $v0, $v0, 0x22
    beq $v0, $zero, .L801B0CF8
     lui $a0, 0x64D3
    lhu $v0, 0x12($s3)
    ori $a0, $a0, 0x19FF
    sll $v0, $v0, 16
    sra $s2, $v0, 16
    sll $v1, $s2, 12
    mult $v1, $a0
    addu $s4, $zero, $zero
    sra $v0, $v0, 17
    addu $s2, $s2, $v0
    sll $s1, $s2, 1
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 8
    subu $s5, $v0, $v1
.L801B0B98:
    lui $a0, %hi(DrawFire3Explosion)
    addiu $a0, $a0, %lo(DrawFire3Explosion)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s3)
    lwr $v0, 0x4($s3)
    lwl $v1, 0xB($s3)
    lwr $v1, 0x8($s3)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042DA8
     nop
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B0BF0
     nop
    break 7
.L801B0BF0:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B0C08
     lui $at, 0x8000
    bne $v0, $at, .L801B0C08
     nop
    break 6
.L801B0C08:
    mfhi $v1
    lhu $v0, 0x4($s0)
    subu $v1, $v1, $s2
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x4($s0)
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B0C30
     nop
    break 7
.L801B0C30:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B0C48
     lui $at, 0x8000
    bne $v0, $at, .L801B0C48
     nop
    break 6
.L801B0C48:
    mfhi $v1
    lhu $v0, 0x6($s0)
    subu $v1, $v1, $s2
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x6($s0)
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B0C70
     nop
    break 7
.L801B0C70:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B0C88
     lui $at, 0x8000
    bne $v0, $at, .L801B0C88
     nop
    break 6
.L801B0C88:
    mfhi $v1
    lhu $v0, 0x8($s0)
    subu $v1, $v1, $s2
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x8($s0)
    addu $v1, $v0, $zero
    lh $a0, 0x14($s3)
    bgez $v1, .L801B0CB4
     addiu $s4, $s4, 0x1
    addiu $v0, $v1, 0xFFF
.L801B0CB4:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x800
    addu $v0, $a0, $v0
    mult $v0, $s5
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x12($s0)
    slti $v0, $s4, 0x3
    bne $v0, $zero, .L801B0B98
     nop
    lhu $v0, 0x14($s3)
    lhu $v1, 0x16($s3)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($s3)
.L801B0CF8:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x2E
    bne $v0, $zero, .L801B0D10
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0D10:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B0D20:
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_faiga 801B0D48 PlaceFire3
# WHAT IT DOES: Starts the flash, the flames and the explosions of Fire 3, one frame after the spell itself.
# HOW: A single target gives the place of its middle part and its radius and 256, at most 1900. Several give their middle, 1280 above the ground, and
#      a fixed size.
# Entry: nothing; the running task ends. Exit: nothing.
.section .text.PlaceFire3, "ax", @progbits
.globl PlaceFire3
PlaceFire3:
    addiu $sp, $sp, -0x20
    addu $v1, $zero, $zero
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    lui $a1, %hi(fire3_targets)
    lw $a1, %lo(fire3_targets)($a1)
    ori $a0, $zero, 0x1
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sllv $v0, $a0, $v1
.L801B0D74:
    and $v0, $v0, $a1
    beq $v0, $zero, .L801B0D90
     nop
    addiu $s0, $s0, 0x1
    bne $s0, $a0, .L801B0D90
     nop
    addu $s2, $v1, $zero
.L801B0D90:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B0D74
     sllv $v0, $a0, $v1
    lui $a0, %hi(DrawFire3Flash)
    addiu $a0, $a0, %lo(DrawFire3Flash)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    ori $v0, $zero, 0x1
    bne $s0, $v0, .L801B0E50
     addiu $a1, $s1, 0x4
    addu $a0, $s2, $zero
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $a0
    sll $s0, $s0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    addiu $s2, $v0, 0x100
    slti $v0, $s2, 0x76D
    bne $v0, $zero, .L801B0E68
     nop
    j .L801B0E68
     ori $s2, $zero, 0x76C
.L801B0E50:
    lui $a0, %hi(fire3_targets)
    lw $a0, %lo(fire3_targets)($a0)
    jal GetTargetsCentre
     ori $s2, $zero, 0x600
    addiu $v0, $zero, -0x500
    sh $v0, 0x6($s1)
.L801B0E68:
    lui $a0, %hi(RunFire3Flames)
    addiu $a0, $a0, %lo(RunFire3Flames)
    ori $v0, $zero, 0x5555
    sh $v0, 0x12($s1)
    lhu $v1, 0x12($s1)
    ori $v0, $zero, 0xAAA
    sh $v0, 0x14($s1)
    sra $v0, $s2, 1
    sh $v0, 0x10($s1)
    jal StartEffectTask
     sh $v1, 0x16($s1)
    sll $v0, $v0, 5
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    addu $a2, $v0, $s0
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lui $a0, %hi(RunFire3Explosions)
    addiu $a0, $a0, %lo(RunFire3Explosions)
    jal StartEffectTask
     sh $s2, 0x12($a2)
    sll $v0, $v0, 5
    addu $a2, $v0, $s0
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    ori $v0, $zero, 0x80
    sh $s2, 0x12($a2)
    sh $zero, 0x14($a2)
    sh $v0, 0x16($a2)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_faiga 801B0F28 StartFire3OnTargets
# WHAT IT DOES: Starts the spell Fire 3.
# HOW: Starts the task that changes the packet buffers, loads the textures, starts the task that sets everything up, and plays the sound from the
#      targets' side.
# Entry: a bit for each target. Exit: the targets are kept for the hit.
.section .text.StartFire3OnTargets, "ax", @progbits
.globl StartFire3OnTargets
StartFire3OnTargets:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(Fire3PacketBufferTask)
    addiu $a0, $a0, %lo(Fire3PacketBufferTask)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    lui $a0, %hi(fire3_textures)
    addiu $a0, $a0, %lo(fire3_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $at, %hi(fire3_packet_task)
    sw $v0, %lo(fire3_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(PlaceFire3)
    addiu $a0, $a0, %lo(PlaceFire3)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    lui $at, %hi(fire3_targets)
    sw $a0, %lo(fire3_targets)($at)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x8E
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
