# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hakou 801B0060 DrawBladeBeamWave
# WHAT IT DOES: Draws the wave a beam leaves on the ground, twice, once on each side of its path.
# HOW: The way to the side comes from the direction of the flight, scaled down. The sprite is turned by an eighth of a circle one way, moved
#      to one side and drawn, then the same the other way. The frame number goes up by 2, each picture shows once, and the task ends at 10.
#      The matrices stand in the fast RAM.
# Entry: nothing; the running effect task holds place, flight and size. Exit: the packet pointer moves on.
.section .text.DrawBladeBeamWave, "ax", @progbits
.globl DrawBladeBeamWave
DrawBladeBeamWave:
    addiu $sp, $sp, -0x38
    sw $ra, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    lui $a1, %hi(D_801B0000)
    addiu $a1, $a1, %lo(D_801B0000)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x13($sp)
    swr $v0, 0x10($sp)
    swl $v1, 0x17($sp)
    swr $v1, 0x14($sp)
    lui $a1, %hi(D_801B0008)
    addiu $a1, $a1, %lo(D_801B0008)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x1B($sp)
    swr $v0, 0x18($sp)
    swl $v1, 0x1F($sp)
    swr $v1, 0x1C($sp)
    lui $s0, 0x1F80
    ori $s0, $s0, 0x80
    lui $a1, 0x1F80
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $v0, 0x6($s3)
    nop
    lui $at, %hi(D_1F800078)
    sw $v0, %lo(D_1F800078)($at)
    lui $at, %hi(D_1F800074)
    sw $v0, %lo(D_1F800074)($at)
    lui $at, %hi(D_1F800070)
    sw $v0, %lo(D_1F800070)($at)
    jal BuildDirectionMatrix
     addiu $a0, $s3, 0x10
    addiu $a0, $sp, 0x10
    lui $a1, 0x1F80
    lui $v1, %hi(D_1F80000C)
    lhu $v1, %lo(D_1F80000C)($v1)
    lui $v0, %hi(D_1F800010)
    lhu $v0, %lo(D_1F800010)($v0)
    lui $at, %hi(D_1F800082)
    sh $zero, %lo(D_1F800082)($at)
    sll $v1, $v1, 16
    sra $v1, $v1, 22
    sll $v0, $v0, 16
    sra $v0, $v0, 22
    sh $v1, 0x0($s0)
    lui $at, %hi(D_1F800084)
    sh $v0, %lo(D_1F800084)($at)
    jal RotMatrixYXZ
     ori $a1, $a1, 0x20
    lui $a0, 0x1F80
    lui $a1, 0x1F80
    jal MulMatrix2
     ori $a1, $a1, 0x20
    lui $s2, %hi(battle_camera_matrix)
    addiu $s2, $s2, %lo(battle_camera_matrix)
    addu $a0, $s2, $zero
    lui $a1, 0x1F80
    lh $v0, 0x8($s3)
    lui $v1, %hi(D_1F800084)
    lh $v1, %lo(D_1F800084)($v1)
    ori $a1, $a1, 0x20
    addu $v0, $v0, $v1
    lui $at, %hi(D_1F800034)
    sw $v0, %lo(D_1F800034)($at)
    lh $v0, 0xA($s3)
    lui $a2, 0x1F80
    lui $at, %hi(D_1F800038)
    sw $v0, %lo(D_1F800038)($at)
    lh $v0, 0xC($s3)
    lh $v1, 0x0($s0)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_1F80003C)
    sw $v0, %lo(D_1F80003C)($at)
    jal CompMatrix
     ori $a2, $a2, 0x20
    lui $a0, 0x1F80
    jal OrthonormalizeFromSecondColumn
     ori $a0, $a0, 0x20
    lui $a0, 0x1F80
    ori $a0, $a0, 0x20
    lui $a1, 0x1F80
    jal ScaleMatrix
     ori $a1, $a1, 0x70
    lui $a0, 0x1F80
    jal SetRotMatrix
     ori $a0, $a0, 0x20
    lui $a0, 0x1F80
    jal SetTransMatrix
     ori $a0, $a0, 0x20
    lui $t0, %hi(D_801B5E2C)
    addiu $t0, $t0, %lo(D_801B5E2C)
    addiu $s1, $t0, -0x8
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(blade_beam_packet_pointer)
    lw $a3, %lo(blade_beam_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v1, 0x2($s3)
    addiu $a1, $a1, 0x70
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    srl $v1, $v1, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($t0)
    addiu $a0, $sp, 0x18
    lui $a1, 0x1F80
    lui $at, %hi(blade_beam_packet_pointer)
    sw $v0, %lo(blade_beam_packet_pointer)($at)
    jal RotMatrixYXZ
     ori $a1, $a1, 0x20
    lui $a0, 0x1F80
    lui $a1, 0x1F80
    jal MulMatrix2
     ori $a1, $a1, 0x20
    addu $a0, $s2, $zero
    lui $a1, 0x1F80
    lh $v0, 0x8($s3)
    lui $v1, %hi(D_1F800084)
    lh $v1, %lo(D_1F800084)($v1)
    ori $a1, $a1, 0x20
    subu $v0, $v0, $v1
    lui $at, %hi(D_1F800034)
    sw $v0, %lo(D_1F800034)($at)
    lh $v0, 0xA($s3)
    lui $a2, 0x1F80
    lui $at, %hi(D_1F800038)
    sw $v0, %lo(D_1F800038)($at)
    lh $v0, 0xC($s3)
    lh $v1, 0x0($s0)
    nop
    subu $v0, $v0, $v1
    lui $at, %hi(D_1F80003C)
    sw $v0, %lo(D_1F80003C)($at)
    jal CompMatrix
     ori $a2, $a2, 0x20
    lui $a0, 0x1F80
    jal OrthonormalizeFromSecondColumn
     ori $a0, $a0, 0x20
    lui $a0, 0x1F80
    ori $a0, $a0, 0x20
    lui $a1, 0x1F80
    jal ScaleMatrix
     ori $a1, $a1, 0x70
    lui $a0, 0x1F80
    jal SetRotMatrix
     ori $a0, $a0, 0x20
    lui $a0, 0x1F80
    jal SetTransMatrix
     ori $a0, $a0, 0x20
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(blade_beam_packet_pointer)
    lw $a3, %lo(blade_beam_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(blade_beam_packet_pointer)
    sw $v0, %lo(blade_beam_packet_pointer)($at)
    bne $v1, $zero, .L801B0358
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x2
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B0358
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0358:
    lw $ra, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_hakou 801B0378 DrawBladeBeamShred
# WHAT IT DOES: Draws a shred of light that stays behind the first beam.
# HOW: It lies like the beam, turned by a fixed angle, and shows one of three pictures for 5 frames at most.
# Entry: nothing; the running draw task holds place, direction and picture. Exit: the packet pointer moves on.
.section .text.DrawBladeBeamShred, "ax", @progbits
.globl DrawBladeBeamShred
DrawBladeBeamShred:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(blade_beam_shred_turn)
    addiu $a0, $a0, %lo(blade_beam_shred_turn)
    lui $a1, 0x1F80
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s0, $v0, $v1
    lw $a0, 0x18($s0)
    jal MulMatrix2
     lui $a1, 0x1F80
    lh $v0, 0x8($s0)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $at, %hi(D_1F800014)
    sw $v0, %lo(D_1F800014)($at)
    lh $v0, 0xA($s0)
    lui $a1, 0x1F80
    lui $at, %hi(D_1F800018)
    sw $v0, %lo(D_1F800018)($at)
    lh $v0, 0xC($s0)
    nop
    lui $at, %hi(D_1F80001C)
    sw $v0, %lo(D_1F80001C)($at)
    jal CompMatrix
     lui $a2, 0x1F80
    jal SetRotMatrix
     lui $a0, 0x1F80
    jal SetTransMatrix
     lui $a0, 0x1F80
    lui $v1, %hi(D_801B5E38)
    addiu $v1, $v1, %lo(D_801B5E38)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x0($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(blade_beam_packet_pointer)
    lw $a3, %lo(blade_beam_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(blade_beam_packet_pointer)
    sw $v0, %lo(blade_beam_packet_pointer)($at)
    bne $v1, $zero, .L801B0474
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x5
    bne $v0, $zero, .L801B0474
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0474:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_hakou 801B0488 DrawBladeBeam
# WHAT IT DOES: Draws a flying beam, moves it on and leaves waves and shreds of light behind it.
# HOW: The beam flies for 8 frames, half faded. The first beam ends there; a smaller one fades further for 4 frames. Each frame starts two
#      waves on the ground, the second one half a step further back, and from frame 1 on, for the first beam, six shreds at random places
#      of the last step. The further a shred is from the middle, the further its time has run already.
# Entry: nothing; the running draw task holds place, step and direction. Exit: the packet pointer moves on.
.section .text.DrawBladeBeam, "ax", @progbits
.globl DrawBladeBeam
DrawBladeBeam:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B04D0
     lui $s2, 0x1F80
    j .L801B0504
     addu $s0, $zero, $zero
.L801B04D0:
    addiu $v1, $v1, -0x8
    slti $v0, $v1, 0x4
    beq $v0, $zero, .L801B04FC
     addiu $v0, $zero, -0x1
    lui $v0, %hi(blade_beam_is_first)
    lw $v0, %lo(blade_beam_is_first)($v0)
    nop
    bgtz $v0, .L801B04FC
     addiu $v0, $zero, -0x1
    j .L801B0504
     sll $s0, $v1, 10
.L801B04FC:
    j .L801B0804
     sh $v0, 0x0($s1)
.L801B0504:
    lw $v1, 0x18($s1)
    lh $v0, 0x8($s1)
    nop
    sw $v0, 0x14($v1)
    lw $v1, 0x18($s1)
    lh $v0, 0xA($s1)
    nop
    sw $v0, 0x18($v1)
    lw $v1, 0x18($s1)
    lh $v0, 0xC($s1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x1C($v1)
    lw $a1, 0x18($s1)
    jal CompMatrix
     addu $a2, $s2, $zero
    jal SetRotMatrix
     addu $a0, $s2, $zero
    jal SetTransMatrix
     addu $a0, $s2, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801B5E4E)
    addiu $v1, $v1, %lo(D_801B5E4E)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    sra $v0, $s0, 1
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(blade_beam_packet_pointer)
    lw $a3, %lo(blade_beam_packet_pointer)($a3)
    addiu $v0, $v0, 0x800
    sh $v0, 0x0($v1)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(blade_beam_packet_pointer)
    sw $v0, %lo(blade_beam_packet_pointer)($at)
    bne $v1, $zero, .L801B0804
     addu $s2, $zero, $zero
.L801B05B0:
    lui $a0, %hi(DrawBladeBeamWave)
    addiu $a0, $a0, %lo(DrawBladeBeamWave)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    sh $s2, 0x2($s0)
    lh $v0, 0x10($s1)
    nop
    mult $v0, $s2
    lhu $a0, 0x8($s1)
    sh $zero, 0xA($s0)
    mflo $v0
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    subu $a0, $a0, $v0
    sh $a0, 0x8($s0)
    lh $v0, 0x14($s1)
    nop
    mult $v0, $s2
    mflo $v0
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    lhu $v1, 0xC($s1)
    sra $v0, $v0, 1
    subu $v1, $v1, $v0
    sh $v1, 0xC($s0)
    lhu $v0, 0x10($s1)
    sh $zero, 0x12($s0)
    subu $v0, $zero, $v0
    sh $v0, 0x10($s0)
    lhu $v0, 0x14($s1)
    nop
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0x14($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B065C
     addiu $s2, $s2, 0x1
    addiu $v0, $v1, 0x7FF
.L801B065C:
    sra $v0, $v0, 11
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x1000
    sh $v0, 0x6($s0)
    slti $v0, $s2, 0x2
    bne $v0, $zero, .L801B05B0
     nop
    lh $v0, 0x2($s1)
    nop
    blez $v0, .L801B07C8
     nop
    lui $v0, %hi(blade_beam_is_first)
    lw $v0, %lo(blade_beam_is_first)($v0)
    nop
    blez $v0, .L801B07C8
     nop
    addu $s2, $zero, $zero
.L801B06A4:
    lui $a0, %hi(DrawBladeBeamShred)
    addiu $a0, $a0, %lo(DrawBladeBeamShred)
    jal StartDrawTask
     addiu $s2, $s2, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    jal func_80042DA8
     addu $s0, $v0, $v1
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x0($s0)
    lh $v1, 0x10($s1)
    andi $v0, $v0, 0xFFF
    mult $v1, $v0
    lhu $a0, 0x8($s1)
    mflo $v1
    sra $v1, $v1, 12
    subu $a0, $a0, $v1
    sh $a0, 0x8($s0)
    lh $v1, 0x14($s1)
    nop
    mult $v1, $v0
    lhu $v1, 0xC($s1)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0xC($s0)
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    mult $v0, $v1
    lui $a1, 0x8888
    ori $a1, $a1, 0x8889
    sra $a0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x12C
    bgez $v0, .L801B0784
     addu $a0, $v0, $zero
    subu $a0, $zero, $a0
.L801B0784:
    mult $a0, $a1
    lhu $v1, 0xA($s1)
    nop
    addu $v1, $v1, $v0
    sh $v1, 0xA($s0)
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 5
    sra $a0, $a0, 31
    subu $v0, $v0, $a0
    sh $v0, 0x2($s0)
    lw $v0, 0x18($s1)
    nop
    sw $v0, 0x18($s0)
    slti $v0, $s2, 0x6
    bne $v0, $zero, .L801B06A4
     nop
.L801B07C8:
    lhu $v0, 0x2($s1)
    lhu $v1, 0x8($s1)
    lhu $a0, 0x10($s1)
    lhu $a1, 0x14($s1)
    addiu $v0, $v0, 0x1
    addu $v1, $v1, $a0
    sh $v0, 0x2($s1)
    lhu $v0, 0xA($s1)
    lhu $a0, 0x12($s1)
    sh $v1, 0x8($s1)
    lhu $v1, 0xC($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0xA($s1)
    sh $v1, 0xC($s1)
.L801B0804:
    lw $ra, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_hakou 801B0820 DrawBladeBeamSpark
# WHAT IT DOES: Draws one of the short lines of the burst and moves it on.
# HOW: The line goes from the present place back along its flight, by as many steps as it is old but no more than 3, and gets black towards
#      its end. A line with an end too far out is left out. At an age of 10 it is marked as done.
# Entry: the line, its colour; the camera is set. Exit: the packet pointer moves on.
.section .text.DrawBladeBeamSpark, "ax", @progbits
.globl DrawBladeBeamSpark
DrawBladeBeamSpark:
    addiu $sp, $sp, -0x38
    sw $s0, 0x28($sp)
    addu $s0, $a0, $zero
    sw $s2, 0x30($sp)
    addu $s2, $a1, $zero
    sw $ra, 0x34($sp)
    sw $s1, 0x2C($sp)
    lhu $v0, 0x4($s0)
    lui $a1, %hi(D_1F800004)
    sh $v0, %lo(D_1F800000)($a1)
    lhu $v0, 0x6($s0)
    nop
    lui $at, %hi(D_1F800002)
    sh $v0, %lo(D_1F800002)($at)
    lhu $v0, 0x8($s0)
    nop
    lui $at, %hi(D_1F800004)
    sh $v0, %lo(D_1F800004)($at)
    lh $a2, 0x2($s0)
    lui $s1, %hi(blade_beam_packet_pointer)
    lw $s1, %lo(blade_beam_packet_pointer)($s1)
    slti $v0, $a2, 0x4
    bne $v0, $zero, .L801B0884
     addu $a0, $zero, $zero
    ori $a2, $zero, 0x3
.L801B0884:
    blez $a2, .L801B08D4
     addiu $v0, $s0, 0x4
.L801B088C:
    lhu $v0, %lo(D_1F800000)($a1)
    lhu $v1, 0xC($s0)
    nop
    subu $v0, $v0, $v1
    sh $v0, %lo(D_1F800000)($a1)
    lhu $v0, %lo(D_1F800002)($a1)
    lhu $v1, 0xE($s0)
    nop
    subu $v0, $v0, $v1
    sh $v0, %lo(D_1F800002)($a1)
    lhu $v0, %lo(D_1F800004)($a1)
    lhu $v1, 0x10($s0)
    addiu $a0, $a0, 0x1
    subu $v0, $v0, $v1
    sh $v0, %lo(D_1F800004)($a1)
    slt $v0, $a0, $a2
    bne $v0, $zero, .L801B088C
     addiu $v0, $s0, 0x4
.L801B08D4:
    addu $t4, $v0, $zero
    addu $t5, $a1, $zero
    addu $t6, $a1, $zero
    lwc2 $0, 0x0($t4)
    lwc2 $1, 0x4($t4)
    lwc2 $2, 0x0($t5)
    lwc2 $3, 0x4($t5)
    lwc2 $4, 0x0($t6)
    lwc2 $5, 0x4($t6)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    addiu $v0, $s1, 0x8
    addu $t4, $v0, $zero
    addiu $v0, $s1, 0x10
    addu $t5, $v0, $zero
    addu $t6, $v0, $zero
    swc2 $12, 0x0($t4)
    swc2 $13, 0x0($t5)
    swc2 $14, 0x0($t6)
    addiu $v0, $sp, 0x10
    addu $t4, $v0, $zero
    swc2 $8, 0x0($t4)
    addiu $v0, $sp, 0x14
    addu $t4, $v0, $zero
    .word 0x484DF800         # cfc2 $t5, $31
    nop
    sw $t5, 0x0($t4)
    nop
    nop
    .word 0x4B58002D         # cop2 0x158002D
    addiu $v0, $sp, 0x18
    addu $t4, $v0, $zero
    swc2 $7, 0x0($t4)
    lw $v0, 0x14($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B09E4
     nop
    jal SetLineG2
     addu $a0, $s1, $zero
    lbu $v0, 0x7($s1)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x7($s1)
    lbu $v0, 0x0($s2)
    nop
    sb $v0, 0x4($s1)
    lbu $v0, 0x1($s2)
    nop
    sb $v0, 0x5($s1)
    lbu $v0, 0x2($s2)
    addu $a1, $s1, $zero
    sb $zero, 0xC($s1)
    sb $zero, 0xD($s1)
    sb $zero, 0xE($s1)
    sb $v0, 0x6($s1)
    lw $a0, 0x18($sp)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s1, 0x14
    lui $at, %hi(blade_beam_packet_pointer)
    sw $v0, %lo(blade_beam_packet_pointer)($at)
.L801B09E4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0A54
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B0A24
     addiu $v0, $zero, -0x1
    j .L801B0A54
     sh $v0, 0x0($s0)
.L801B0A24:
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lhu $a0, 0xE($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x8($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x6($s0)
    sh $v1, 0x8($s0)
.L801B0A54:
    lw $ra, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_hakou 801B0A70 DrawBladeBeamSparks
# WHAT IT DOES: Draws the 100 short lines that burst from the first target when the beam splits.
# HOW: Their light falls from 255 to 0 in 10 frames, then the task ends.
# Entry: nothing; the running draw task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawBladeBeamSparks, "ax", @progbits
.globl DrawBladeBeamSparks
DrawBladeBeamSparks:
    addiu $sp, $sp, -0x30
    lui $a0, 0x6666
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $v1, 0x2($s3)
    ori $a0, $a0, 0x6667
    sll $v0, $v1, 8
    subu $v1, $v1, $v0
    mult $v1, $a0
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $s2, $zero, $zero
    lui $s1, %hi(blade_beam_pieces)
    addiu $s1, $s1, %lo(blade_beam_pieces)
    addu $a0, $s0, $zero
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x1
    sb $v0, 0x12($sp)
    sb $v0, 0x11($sp)
    jal SetRotMatrix
     sb $v0, 0x10($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
.L801B0AFC:
    addu $a0, $s1, $zero
    jal DrawBladeBeamSpark
     addiu $a1, $sp, 0x10
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x64
    bne $v0, $zero, .L801B0AFC
     addiu $s1, $s1, 0x14
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0B54
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B0B54
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0B54:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_hakou 801B0B74 DrawBladeBeamFlash
# WHAT IT DOES: Draws one flash of light that spreads from a target.
# HOW: It faces the camera, grows evenly to nearly four times its size and gets dark in 8 frames.
# Entry: nothing; the running draw task holds the place. Exit: the packet pointer moves on.
.section .text.DrawBladeBeamFlash, "ax", @progbits
.globl DrawBladeBeamFlash
DrawBladeBeamFlash:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    bgez $v1, .L801B0BB0
     sll $a1, $v1, 11
    j .L801B0BD4
     ori $v0, $zero, 0x80
.L801B0BB0:
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B0BF4
     sll $v0, $v1, 7
    subu $v0, $zero, $v0
    bgez $v0, .L801B0BCC
     nop
    addiu $v0, $v0, 0x7
.L801B0BCC:
    sra $v0, $v0, 3
    addiu $v0, $v0, -0x80
.L801B0BD4:
    lui $at, %hi(D_801B5E5A)
    sb $v0, %lo(D_801B5E5A)($at)
    lui $at, %hi(D_801B5E59)
    sb $v0, %lo(D_801B5E59)($at)
    lui $at, %hi(D_801B5E58)
    sb $v0, %lo(D_801B5E58)($at)
    j .L801B0C00
     addiu $a0, $s0, 0x8
.L801B0BF4:
    addiu $v0, $zero, -0x1
    j .L801B0C5C
     sh $v0, 0x0($s0)
.L801B0C00:
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $a0, %hi(blade_beam_flash_request)
    addiu $a0, $a0, %lo(blade_beam_flash_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(blade_beam_packet_pointer)
    lw $a3, %lo(blade_beam_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(blade_beam_packet_pointer)
    sw $v0, %lo(blade_beam_packet_pointer)($at)
    bne $v1, $zero, .L801B0C5C
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0C5C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_hakou 801B0C70 StartBladeBeamFlashes
# WHAT IT DOES: Starts three flashes of light at a target, one every second frame.
# HOW: The task ends after 6 frames.
# Entry: nothing; the running draw task holds the place. Exit: nothing.
.section .text.StartBladeBeamFlashes, "ax", @progbits
.globl StartBladeBeamFlashes
StartBladeBeamFlashes:
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(drawTasks)
    addiu $s1, $s1, %lo(drawTasks)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0D18
     addu $s0, $v0, $s1
    lhu $v0, 0x2($s0)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B0CF0
     nop
    lui $a0, %hi(DrawBladeBeamFlash)
    addiu $a0, $a0, %lo(DrawBladeBeamFlash)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    addu $v0, $v0, $s1
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    lwl $a0, 0xF($s0)
    lwr $a0, 0xC($s0)
    swl $v1, 0xB($v0)
    swr $v1, 0x8($v0)
    swl $a0, 0xF($v0)
    swr $a0, 0xC($v0)
.L801B0CF0:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L801B0D18
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0D18:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_hakou 801B0D30 DrawBladeBeamPuff
# WHAT IT DOES: Draws one of the puffs of the burst and moves it on.
# HOW: It faces the camera and loses a quarter of its speed each frame.
# Entry: the puff, its colour. Exit: the packet pointer moves on.
.section .text.DrawBladeBeamPuff, "ax", @progbits
.globl DrawBladeBeamPuff
DrawBladeBeamPuff:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    lhu $v0, 0x0($s1)
    lui $s0, %hi(D_801B5E68)
    addiu $s0, $s0, %lo(D_801B5E68)
    sh $v0, 0x0($s0)
    lbu $v0, 0x0($a1)
    nop
    lui $at, %hi(D_801B5E64)
    sb $v0, %lo(D_801B5E64)($at)
    lbu $v0, 0x1($a1)
    nop
    lui $at, %hi(D_801B5E65)
    sb $v0, %lo(D_801B5E65)($at)
    lbu $v0, 0x2($a1)
    addiu $a0, $s1, 0x4
    lui $at, %hi(D_801B5E66)
    sb $v0, %lo(D_801B5E66)($at)
    lh $a1, 0x2($s1)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(blade_beam_packet_pointer)
    lw $a3, %lo(blade_beam_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(blade_beam_packet_pointer)
    sw $v0, %lo(blade_beam_packet_pointer)($at)
    bne $v1, $zero, .L801B0E34
     nop
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0xE($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s1)
    lhu $v0, 0x8($s1)
    lhu $a0, 0x10($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s1)
    lhu $v1, 0xC($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x8($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 18
    lhu $a0, 0xE($s1)
    subu $v1, $v1, $v0
    sh $v1, 0xC($s1)
    lhu $v1, 0x10($s1)
    sll $v0, $a0, 16
    sra $v0, $v0, 18
    subu $a0, $a0, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 18
    subu $v1, $v1, $v0
    sh $a0, 0xE($s1)
    sh $v1, 0x10($s1)
.L801B0E34:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_hakou 801B0E4C DrawBladeBeamPuffs
# WHAT IT DOES: Draws the 50 puffs that burst from the first target when the beam does not split.
# HOW: Their light falls from 128 to 0 in 15 frames, then the task ends.
# Entry: nothing; the running draw task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawBladeBeamPuffs, "ax", @progbits
.globl DrawBladeBeamPuffs
DrawBladeBeamPuffs:
    addiu $sp, $sp, -0x30
    lui $a0, 0x8888
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $v1, 0x2($s3)
    ori $a0, $a0, 0x8889
    sll $v1, $v1, 7
    subu $v1, $zero, $v1
    mult $v1, $a0
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $s2, $zero, $zero
    lui $s1, %hi(blade_beam_pieces)
    addiu $s1, $s1, %lo(blade_beam_pieces)
    addu $a0, $s0, $zero
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x80
    sb $v0, 0x12($sp)
    sb $v0, 0x11($sp)
    jal SetRotMatrix
     sb $v0, 0x10($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
.L801B0EDC:
    addu $a0, $s1, $zero
    jal DrawBladeBeamPuff
     addiu $a1, $sp, 0x10
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x32
    bne $v0, $zero, .L801B0EDC
     addiu $s1, $s1, 0x14
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0F34
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xF
    bne $v0, $zero, .L801B0F34
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0F34:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_hakou 801B0F54 DrawBladeBeamRingSprite
# WHAT IT DOES: Draws one sprite of a ring of four, at a place and turn of its own. Only the task that starts the ring uses it, and nothing is
#      known to start that one.
# HOW: Twice as large as the picture. Ends after the last picture of the sprite. Its packets go to the battle, not to the effect.
# Entry: nothing; the running draw task holds place and turn. Exit: the battle's packet pointer moves on.
.section .text.DrawBladeBeamRingSprite, "ax", @progbits
.globl DrawBladeBeamRingSprite
DrawBladeBeamRingSprite:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $a1, %hi(blade_beam_ring_matrix)
    lw $a1, %lo(blade_beam_ring_matrix)($a1)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal RotMatrixYXZ
     addiu $a0, $s0, 0x10
    lui $a1, %hi(blade_beam_ring_matrix)
    lw $a1, %lo(blade_beam_ring_matrix)($a1)
    lh $v0, 0x8($s0)
    nop
    sw $v0, 0x14($a1)
    lh $v0, 0xA($s0)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x18($a1)
    lh $v0, 0xC($s0)
    addu $a2, $a1, $zero
    jal CompMatrix
     sw $v0, 0x1C($a1)
    lui $a0, %hi(blade_beam_ring_matrix)
    lw $a0, %lo(blade_beam_ring_matrix)($a0)
    jal OrthonormalizeFromSecondColumn
     nop
    lui $a0, %hi(blade_beam_ring_matrix)
    lw $a0, %lo(blade_beam_ring_matrix)($a0)
    lui $a1, %hi(blade_beam_ring_scale)
    addiu $a1, $a1, %lo(blade_beam_ring_scale)
    jal ScaleMatrix
     nop
    lui $a0, %hi(blade_beam_ring_matrix)
    lw $a0, %lo(blade_beam_ring_matrix)($a0)
    jal SetRotMatrix
     nop
    lui $a0, %hi(blade_beam_ring_matrix)
    lw $a0, %lo(blade_beam_ring_matrix)($a0)
    jal SetTransMatrix
     nop
    lui $v1, %hi(D_801B5E74)
    addiu $v1, $v1, %lo(D_801B5E74)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B107C
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801B4D6C)
    lbu $v1, %lo(D_801B4D6C)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B107C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B107C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_hakou 801B1090 StartBladeBeamRing
# WHAT IT DOES: Lets sprites come up in a ring round a place, four in each of 25 frames. Nothing is known to start it.
# HOW: The four stand a quarter of a circle apart, 200 from the middle, on the ground. The ring turns by 327 a frame.
# Entry: nothing; the running draw task holds the place and in step.vy the angle. Exit: nothing.
.section .text.StartBladeBeamRing, "ax", @progbits
.globl StartBladeBeamRing
StartBladeBeamRing:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B11B0
     addu $s3, $v0, $v1
    addu $s2, $zero, $zero
.L801B10D0:
    lui $a0, %hi(DrawBladeBeamRingSprite)
    addiu $a0, $a0, %lo(DrawBladeBeamRingSprite)
    jal StartDrawTask
     nop
    sll $v1, $s2, 10
    sll $s0, $v0, 5
    lui $v0, %hi(drawTasks)
    addiu $v0, $v0, %lo(drawTasks)
    lh $s1, 0x12($s3)
    addu $s0, $s0, $v0
    addu $s1, $s1, $v1
    jal rcos
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lhu $a1, 0x8($s3)
    sra $v1, $v1, 12
    sh $zero, 0xA($s0)
    addu $a1, $a1, $v1
    jal rsin
     sh $a1, 0x8($s0)
    addiu $s2, $s2, 0x1
    lhu $a0, 0xC($s3)
    ori $v1, $zero, 0x200
    sh $v1, 0x14($s0)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    sra $v1, $v1, 12
    slti $v0, $s2, 0x4
    sh $zero, 0x10($s0)
    sh $s1, 0x12($s0)
    subu $a0, $a0, $v1
    bne $v0, $zero, .L801B10D0
     sh $a0, 0xC($s0)
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x19
    bne $v0, $zero, .L801B11A0
     addiu $v0, $zero, -0x1
    j .L801B11B0
     sh $v0, 0x0($s3)
.L801B11A0:
    lhu $v0, 0x12($s3)
    nop
    addiu $v0, $v0, 0x147
    sh $v0, 0x12($s3)
.L801B11B0:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
