# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut0 801B3708 DrawBahamutZeroGatherRayTask
# WHAT IT DOES: Draws one ray that runs into the place where the light gathers.
# HOW: A model that points at that place. Over ten frames it comes nearer along its way and gets shorter until nothing is left.
# Entry: nothing; the running task holds the place, the way (step) and the turn (valueC and what follows). Exit: the packet pointer moves on.
.section .text.DrawBahamutZeroGatherRayTask, "ax", @progbits
.globl DrawBahamutZeroGatherRayTask
DrawBahamutZeroGatherRayTask:
    addiu $sp, $sp, -0x20
    lui $a0, 0x6666
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    ori $a0, $a0, 0x6667
    sll $v0, $v0, 12
    mult $v0, $a0
    addu $a1, $zero, $zero
    sra $v0, $v0, 31
    mfhi $s1
    sra $s1, $s1, 2
    subu $s1, $s1, $v0
    jal EaseBahamutZeroProgress
     addu $a0, $s1, $zero
    addiu $a0, $s2, 0x14
    ori $s0, $zero, 0x12FF
    lui $a1, %hi(gather_ray_work)
    lw $a1, %lo(gather_ray_work)($a1)
    subu $s0, $s0, $v0
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x10
    lh $v0, 0xC($s2)
    nop
    mult $v0, $s0
    lui $a1, %hi(gather_ray_work)
    lw $a1, %lo(gather_ray_work)($a1)
    lh $v0, 0x4($s2)
    mflo $v1
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    sw $v0, 0x24($a1)
    lh $v0, 0xE($s2)
    nop
    mult $v0, $s0
    lh $v1, 0x6($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sw $v1, 0x28($a1)
    lh $v0, 0x10($s2)
    addiu $a0, $a1, 0x10
    mult $v0, $s0
    ori $v1, $zero, 0x1000
    subu $v1, $v1, $s1
    lh $a2, 0x8($s2)
    ori $v0, $zero, 0x400
    sw $v0, 0x8($a1)
    sw $v0, 0x0($a1)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 12
    sra $v0, $v0, 12
    sw $v0, 0x4($a1)
    mflo $v0
    sra $v0, $v0, 12
    addu $a2, $a2, $v0
    jal ScaleMatrix
     sw $a2, 0x2C($a1)
    lui $a1, %hi(gather_ray_work)
    lw $a1, %lo(gather_ray_work)($a1)
    lui $a0, %hi(bahamut_zero_view)
    addiu $a0, $a0, %lo(bahamut_zero_view)
    addiu $a1, $a1, 0x10
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(gather_ray_work)
    lw $a0, %lo(gather_ray_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(gather_ray_work)
    lw $a0, %lo(gather_ray_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(gather_ray_request)
    addiu $a0, $a0, %lo(gather_ray_request)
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
    bne $v1, $zero, .L801B38B4
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B38B4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B38B4:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_vahamut0 801B38D0 StartBahamutZeroGatherRaysTask
# WHAT IT DOES: Sends rays into the gathering light for 35 frames.
# HOW: Eight in each frame, from random sides and from 1400 to 1999 away.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.StartBahamutZeroGatherRaysTask, "ax", @progbits
.globl StartBahamutZeroGatherRaysTask
StartBahamutZeroGatherRaysTask:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B3A14
     addu $s4, $v0, $v1
    ori $s3, $zero, 0x800
    slti $v0, $s3, 0x100
    bne $v0, $zero, .L801B39EC
     nop
    addiu $s5, $zero, -0x2710
.L801B3928:
    lui $a0, %hi(DrawBahamutZeroGatherRayTask)
    addiu $a0, $a0, %lo(DrawBahamutZeroGatherRayTask)
    jal StartEffectTask
     addiu $s3, $s3, -0x100
    sll $s1, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s1, $s1, $v0
    sh $zero, 0x14($s1)
    jal func_80042BE0
     sh $zero, 0x16($s1)
    andi $s2, $v0, 0xFFF
    jal func_80042BE0
     sh $s2, 0x18($s1)
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    addu $s0, $v0, $zero
    mult $s0, $v1
    addu $a0, $s2, $zero
    sra $v1, $s0, 31
    mfhi $v0
    sra $v0, $v0, 6
    subu $v0, $v0, $v1
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $s0, $s0, $v0
    jal rsin
     addiu $s0, $s0, 0x578
    mult $s0, $v0
    addu $a0, $s2, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal rcos
     sh $v0, 0xC($s1)
    subu $s0, $zero, $s0
    mult $s0, $v0
    sh $zero, 0x10($s1)
    sh $zero, 0x4($s1)
    sh $s5, 0x6($s1)
    sh $s5, 0x8($s1)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0xE($s1)
    slti $v0, $s3, 0x100
    beq $v0, $zero, .L801B3928
     nop
.L801B39EC:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x23
    bne $v0, $zero, .L801B3A14
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B3A14:
    lw $ra, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_vahamut0 801B3A3C DrawBahamutZeroGatherGlowTask
# WHAT IT DOES: Draws the glow where the rays gather.
# HOW: A flat model turned to the camera. It grows for 45 frames and goes dark in the last 35 of them.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawBahamutZeroGatherGlowTask, "ax", @progbits
.globl DrawBahamutZeroGatherGlowTask
DrawBahamutZeroGatherGlowTask:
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
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B3A84
     addiu $v1, $v1, -0xA
    lui $at, %hi(D_801FCD76)
    sh $zero, %lo(D_801FCD76)($at)
    j .L801B3ACC
     lui $v1, 0xB60B
.L801B3A84:
    slti $v0, $v1, 0x23
    beq $v0, $zero, .L801B3AC0
     lui $v0, 0xEA0E
    ori $v0, $v0, 0xA0EB
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 5
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    lui $at, %hi(D_801FCD76)
    sh $v0, %lo(D_801FCD76)($at)
    j .L801B3ACC
     lui $v1, 0xB60B
.L801B3AC0:
    addiu $v0, $zero, -0x1
    j .L801B3B74
     sh $v0, 0x0($s0)
.L801B3ACC:
    lh $v0, 0x2($s0)
    ori $v1, $v1, 0x60B7
    sll $v0, $v0, 12
    mult $v0, $v1
    addu $a1, $zero, $zero
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 5
    sra $v0, $v0, 31
    jal EaseBahamutZeroProgress
     subu $a0, $a0, $v0
    lui $a0, %hi(gather_glow_place)
    addiu $a0, $a0, %lo(gather_glow_place)
    sll $a1, $v0, 2
    addu $a1, $a1, $v0
    sll $a1, $a1, 13
    sra $a1, $a1, 16
    jal PlaceBahamutZeroSprite
     addu $a2, $zero, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(gather_glow_request)
    addiu $a0, $a0, %lo(gather_glow_request)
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
    bne $v1, $zero, .L801B3B74
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B3B74:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_vahamut0 801B3B88 DrawBahamutZeroBreathRingTask
# WHAT IT DOES: Draws one ring that closes in on the ball of light at the summon's mouth.
# HOW: Hangs on the summon's head. It shrinks from its full size to nothing in ten frames and comes out of the dark in the first five.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawBahamutZeroBreathRingTask, "ax", @progbits
.globl DrawBahamutZeroBreathRingTask
DrawBahamutZeroBreathRingTask:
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
    beq $v0, $zero, .L801B3BF4
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v1, $v0, $v1
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
    lui $at, %hi(D_801FCD8E)
    sh $v0, %lo(D_801FCD8E)($at)
    j .L801B3C1C
     lui $v1, 0x6666
.L801B3BF4:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B3C14
     addiu $v0, $zero, -0x1
    lui $at, %hi(D_801FCD8E)
    sh $zero, %lo(D_801FCD8E)($at)
    j .L801B3C1C
     lui $v1, 0x6666
.L801B3C14:
    j .L801B3D00
     sh $v0, 0x0($s0)
.L801B3C1C:
    lh $v0, 0x2($s0)
    ori $v1, $v1, 0x6667
    sll $v0, $v0, 12
    mult $v0, $v1
    addiu $a1, $zero, -0x2FF
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 2
    jal EaseBahamutZeroProgress
     subu $a0, $a0, $v0
    sll $v0, $v0, 12
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x1000
    lui $a0, %hi(D_80154260)
    addiu $a0, $a0, %lo(D_80154260)
    lui $a2, %hi(bahamut_zero_breath_ring_work)
    lw $a2, %lo(bahamut_zero_breath_ring_work)($a2)
    lui $a1, %hi(breath_ring_matrix)
    addiu $a1, $a1, %lo(breath_ring_matrix)
    lui $at, %hi(D_801FCDA4)
    sh $v0, %lo(D_801FCDA4)($at)
    lui $at, %hi(D_801FCD9C)
    sh $v0, %lo(D_801FCD9C)($at)
    jal CompMatrix
     sh $v0, 0x0($a1)
    lui $a0, %hi(bahamut_zero_breath_ring_work)
    lw $a0, %lo(bahamut_zero_breath_ring_work)($a0)
    jal SetRotMatrix
     nop
    lui $a0, %hi(bahamut_zero_breath_ring_work)
    lw $a0, %lo(bahamut_zero_breath_ring_work)($a0)
    jal SetTransMatrix
     nop
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(bahamut_zero_breath_ring_request)
    addiu $a0, $a0, %lo(bahamut_zero_breath_ring_request)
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
    bne $v1, $zero, .L801B3D00
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B3D00:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_vahamut0 801B3D14 StartBahamutZeroBreathRingsTask
# WHAT IT DOES: Lets rings close in on the ball of light for 65 frames.
# HOW: The rate grows from one ring in 64 frames to one in every other frame.
# Entry: nothing; the running task counts the frames. Exit: breath_rings_due holds what is due, in 256ths of a ring.
.section .text.StartBahamutZeroBreathRingsTask, "ax", @progbits
.globl StartBahamutZeroBreathRingsTask
StartBahamutZeroBreathRingsTask:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B3DF8
     addu $s0, $v0, $v1
    lui $v1, 0x7E07
    lh $v0, 0x2($s0)
    ori $v1, $v1, 0xE07F
    sll $v0, $v0, 12
    mult $v0, $v1
    lui $v1, %hi(breath_rings_due)
    lw $v1, %lo(breath_rings_due)($v1)
    sra $v0, $v0, 31
    addiu $v1, $v1, 0x4
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v0
    sll $v0, $a0, 5
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(breath_rings_due)
    sw $v1, %lo(breath_rings_due)($at)
    slti $v1, $v1, 0x100
    bne $v1, $zero, .L801B3DD0
     nop
.L801B3D9C:
    lui $a0, %hi(DrawBahamutZeroBreathRingTask)
    addiu $a0, $a0, %lo(DrawBahamutZeroBreathRingTask)
    jal StartEffectTask
     nop
    lui $v0, %hi(breath_rings_due)
    lw $v0, %lo(breath_rings_due)($v0)
    nop
    addiu $v0, $v0, -0x100
    lui $at, %hi(breath_rings_due)
    sw $v0, %lo(breath_rings_due)($at)
    slti $v0, $v0, 0x100
    beq $v0, $zero, .L801B3D9C
     nop
.L801B3DD0:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x41
    bne $v0, $zero, .L801B3DF8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B3DF8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_vahamut0 801B3E0C DrawBahamutZeroBreathBallTask
# WHAT IT DOES: Draws the ball of light at the summon's mouth.
# HOW: Flat and turned to the camera, before everything else. It grows slowly for 75 frames, swells to eight times that size in the next eight,
#      falls back and is gone after 90. The way from the camera to the ball is worked out as well, but nothing of it is added.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawBahamutZeroBreathBallTask, "ax", @progbits
.globl DrawBahamutZeroBreathBallTask
DrawBahamutZeroBreathBallTask:
    addiu $sp, $sp, -0x40
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $a0, 0x2($s2)
    nop
    slti $v0, $a0, 0x4B
    beq $v0, $zero, .L801B3E7C
     lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    sll $v0, $a0, 12
    mult $v0, $v1
    addu $a1, $zero, $zero
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 3
    jal EaseBahamutZeroProgress
     subu $a0, $a0, $v0
    sll $v0, $v0, 10
    j .L801B3F20
     sra $v0, $v0, 12
.L801B3E7C:
    addiu $a0, $a0, -0x4B
    slti $v0, $a0, 0x8
    beq $v0, $zero, .L801B3EBC
     sll $v0, $a0, 12
    bgez $v0, .L801B3E98
     nop
    addiu $v0, $v0, 0x7
.L801B3E98:
    sra $a0, $v0, 3
    jal EaseBahamutZeroProgress
     ori $a1, $zero, 0x4FF
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 10
    sra $v1, $v1, 12
    j .L801B3F20
     addiu $v0, $v1, 0x400
.L801B3EBC:
    addiu $a0, $a0, -0x8
    slti $v0, $a0, 0x2
    beq $v0, $zero, .L801B3F04
     nop
    sll $a0, $a0, 12
    sra $a0, $a0, 1
    jal EaseBahamutZeroProgress
     ori $a1, $zero, 0x1FF
    addu $v1, $v0, $zero
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 9
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    j .L801B3F20
     addiu $v0, $v0, 0x2000
.L801B3F04:
    addiu $a0, $a0, -0x2
    slti $v0, $a0, 0x5
    bne $v0, $zero, .L801B3F20
     ori $v0, $zero, 0x600
    addiu $v0, $zero, -0x1
    j .L801B3FFC
     sh $v0, 0x0($s2)
.L801B3F20:
    lui $s0, %hi(D_80154260)
    addiu $s0, $s0, %lo(D_80154260)
    addu $a0, $s0, $zero
    lui $s1, %hi(breath_ball_matrix)
    addiu $s1, $s1, %lo(breath_ball_matrix)
    lui $at, %hi(D_801FCDDC)
    sh $v0, %lo(D_801FCDDC)($at)
    lui $at, %hi(D_801FCDD4)
    sh $v0, %lo(D_801FCDD4)($at)
    jal SetRotMatrix
     sh $v0, 0x0($s1)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(breath_ball_place)
    addiu $a0, $a0, %lo(breath_ball_place)
    addiu $s0, $s1, 0x14
    addu $a1, $s0, $zero
    jal RotTrans
     addiu $a2, $sp, 0x20
    addu $a0, $s0, $zero
    jal func_80039EC4
     addiu $a1, $sp, 0x10
    lw $v0, 0x14($s1)
    lui $v1, %hi(D_801FCDE4)
    lw $v1, %lo(D_801FCDE4)($v1)
    lui $a1, %hi(D_801FCDE8)
    lw $a1, %lo(D_801FCDE8)($a1)
    sw $v0, 0x14($s1)
    lui $at, %hi(D_801FCDE4)
    sw $v1, %lo(D_801FCDE4)($at)
    lui $at, %hi(D_801FCDE8)
    sw $a1, %lo(D_801FCDE8)($at)
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $a0, %hi(breath_ball_request)
    addiu $a0, $a0, %lo(breath_ball_request)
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
    bne $v1, $zero, .L801B3FFC
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B3FFC:
    lw $ra, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_vahamut0 801B4018 ProjectBahamutZeroBreathStreak
# WHAT IT DOES: Begins the packet of one streak of light.
# HOW: Projects the three points of the streak's own small shape through the matrix that is set.
# Entry: nothing. Exit: the packet, still without its colours; the packet pointer moves on.
.section .text.ProjectBahamutZeroBreathStreak, "ax", @progbits
.globl ProjectBahamutZeroBreathStreak
ProjectBahamutZeroBreathStreak:
    addiu $sp, $sp, -0x30
    addiu $v0, $sp, 0x20
    sw $v0, 0x18($sp)
    addiu $v0, $sp, 0x24
    lui $a0, %hi(breath_streak_corners)
    addiu $a0, $a0, %lo(breath_streak_corners)
    addiu $a1, $a0, 0x8
    sw $s0, 0x28($sp)
    lui $s0, %hi(battle_packet_pointer)
    lw $s0, %lo(battle_packet_pointer)($s0)
    addiu $a2, $a0, 0x10
    sw $ra, 0x2C($sp)
    sw $v0, 0x1C($sp)
    addiu $v0, $s0, 0x10
    sw $v0, 0x10($sp)
    addiu $v0, $s0, 0x18
    addiu $a3, $s0, 0x8
    jal RotTransPers3
     sw $v0, 0x14($sp)
    addu $v0, $s0, $zero
    lui $v1, 0x600
    sw $v1, 0x0($v0)
    addiu $v1, $v0, 0x1C
    lui $at, %hi(battle_packet_pointer)
    sw $v1, %lo(battle_packet_pointer)($at)
    lw $ra, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_vahamut0 801B4090 DrawBahamutZeroBreathStreakTask
# WHAT IT DOES: Draws one streak of light that turns round the ball at the summon's mouth.
# HOW: The ball's middle is projected first, then the streak is laid flat on the screen round that point. It gets longer for three frames,
#      stays for six and gets shorter for three.
# Entry: nothing; the running task holds the place, the turn (step), the length (target) and how far it turns in a frame (otherActor).
# Exit: the packet pointer moves on.
.section .text.DrawBahamutZeroBreathStreakTask, "ax", @progbits
.globl DrawBahamutZeroBreathStreakTask
DrawBahamutZeroBreathStreakTask:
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
    lh $a0, 0x2($s1)
    nop
    slti $v0, $a0, 0x3
    beq $v0, $zero, .L801B40F0
     lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    sll $v0, $a0, 12
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    lh $a0, 0x1C($s1)
    subu $a1, $v1, $v0
    j .L801B414C
     mult $a0, $a1
.L801B40F0:
    addiu $a0, $a0, -0x3
    slti $v0, $a0, 0x6
    beq $v0, $zero, .L801B4114
     nop
    lui $v1, %hi(breath_streak_work)
    lw $v1, %lo(breath_streak_work)($v1)
    lh $v0, 0x1C($s1)
    j .L801B4170
     sw $v0, 0x0($v1)
.L801B4114:
    addiu $a0, $a0, -0x6
    slti $v0, $a0, 0x3
    beq $v0, $zero, .L801B4164
     lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    sll $v0, $a0, 12
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    subu $a1, $v1, $v0
    ori $v0, $zero, 0x1000
    lh $v1, 0x1C($s1)
    subu $v0, $v0, $a1
    mult $v1, $v0
.L801B414C:
    lui $v1, %hi(breath_streak_work)
    lw $v1, %lo(breath_streak_work)($v1)
    mflo $v0
    sra $v0, $v0, 12
    j .L801B4170
     sw $v0, 0x0($v1)
.L801B4164:
    addiu $v0, $zero, -0x1
    j .L801B42D8
     sh $v0, 0x0($s1)
.L801B4170:
    lui $s0, %hi(D_80154260)
    addiu $s0, $s0, %lo(D_80154260)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a3, %hi(breath_streak_work)
    lw $a3, %lo(breath_streak_work)($a3)
    addiu $a0, $s1, 0x4
    addiu $a1, $a3, 0x30
    addiu $a2, $a3, 0x38
    jal RotTransPers
     addiu $a3, $a3, 0x3C
    lui $v1, %hi(breath_streak_work)
    lw $v1, %lo(breath_streak_work)($v1)
    addiu $a0, $s1, 0xC
    addiu $a1, $v1, 0x10
    jal RotMatrixYXZ
     sw $v0, 0x34($v1)
    lui $a1, %hi(breath_streak_work)
    lw $a1, %lo(breath_streak_work)($a1)
    nop
    addiu $a0, $a1, 0x40
    jal ReadGeomOffset
     addiu $a1, $a1, 0x44
    lui $v0, %hi(breath_streak_work)
    lw $v0, %lo(breath_streak_work)($v0)
    nop
    lh $v1, 0x30($v0)
    lw $a1, 0x40($v0)
    lh $a0, 0x32($v0)
    lw $a2, 0x44($v0)
    subu $v1, $v1, $a1
    subu $a0, $a0, $a2
    sw $v1, 0x24($v0)
    jal ReadGeomScreen
     sw $a0, 0x28($v0)
    lui $a1, %hi(breath_streak_work)
    lw $a1, %lo(breath_streak_work)($a1)
    nop
    addiu $a0, $a1, 0x10
    sw $v0, 0x2C($a1)
    ori $v0, $zero, 0x1000
    sw $v0, 0x8($a1)
    jal ScaleMatrix
     sw $v0, 0x4($a1)
    lui $a0, %hi(breath_streak_work)
    lw $a0, %lo(breath_streak_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(breath_streak_work)
    lw $a0, %lo(breath_streak_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    jal ProjectBahamutZeroBreathStreak
     nop
    lui $a0, 0x3280
    ori $a0, $a0, 0x8080
    lui $v1, 0x80
    ori $v1, $v1, 0x2020
    addu $a1, $v0, $zero
    sw $a0, 0x4($a1)
    sw $v1, 0xC($a1)
    sw $v1, 0x14($a1)
    lui $v0, %hi(breath_streak_work)
    lw $v0, %lo(breath_streak_work)($v0)
    nop
    lw $v0, 0x34($v0)
    nop
    sra $v0, $v0, 2
    blez $v0, .L801B42A8
     nop
    sll $a0, $v0, 2
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
.L801B42A8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B42D8
     nop
    lhu $v0, 0x2($s1)
    lhu $v1, 0x10($s1)
    lhu $a0, 0x1E($s1)
    addiu $v0, $v0, 0x1
    addu $v1, $v1, $a0
    sh $v0, 0x2($s1)
    sh $v1, 0x10($s1)
.L801B42D8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_vahamut0 801B42F0 StartBahamutZeroBreathStreaksTask
# WHAT IT DOES: Sends out streaks of light round the ball for 63 frames.
# HOW: One in each frame. Each starts at a random angle beyond the one before it, with a random length, and turns either way.
# Entry: nothing; the running task counts the frames. Exit: breath_streak_angle holds the last angle.
.section .text.StartBahamutZeroBreathStreaksTask, "ax", @progbits
.globl StartBahamutZeroBreathStreaksTask
StartBahamutZeroBreathStreaksTask:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B4454
     addu $s2, $v0, $v1
    ori $s1, $zero, 0x100
    beq $s1, $zero, .L801B442C
     nop
.L801B4334:
    lui $a0, %hi(DrawBahamutZeroBreathStreakTask)
    addiu $a0, $a0, %lo(DrawBahamutZeroBreathStreakTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lhu $a0, 0x2($s2)
    ori $v0, $zero, 0x96
    sh $v0, 0x6($s0)
    addiu $v0, $zero, -0x2EE
    sh $zero, 0x4($s0)
    sh $v0, 0x8($s0)
    sh $zero, 0xE($s0)
    sh $zero, 0xC($s0)
    jal func_80042BE0
     sh $a0, 0x0($s0)
    andi $v0, $v0, 0x7FF
    lui $v1, %hi(breath_streak_angle)
    lw $v1, %lo(breath_streak_angle)($v1)
    addiu $v0, $v0, 0x400
    addu $v0, $v0, $v1
    lui $at, %hi(breath_streak_angle)
    sw $v0, %lo(breath_streak_angle)($at)
    jal func_80042BE0
     sh $v0, 0x10($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B43B4
     sra $v0, $v0, 5
    addiu $v0, $v1, 0x1F
    sra $v0, $v0, 5
.L801B43B4:
    sll $v0, $v0, 5
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x20
    jal func_80042BE0
     sh $v0, 0x1E($s0)
    andi $v0, $v0, 0x800
    beq $v0, $zero, .L801B43E4
     nop
    lhu $v0, 0x1E($s0)
    nop
    subu $v0, $zero, $v0
    sh $v0, 0x1E($s0)
.L801B43E4:
    jal func_80042BE0
     addiu $s1, $s1, -0x100
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x600
    sh $v0, 0x1C($s0)
    slti $v0, $s1, 0x100
    beq $v0, $zero, .L801B4334
     nop
.L801B442C:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3F
    bne $v0, $zero, .L801B4454
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B4454:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_vahamut0 801B4470 DrawBahamutZeroBreathTask
# WHAT IT DOES: Draws the beam from the summon's mouth down to the Earth.
# HOW: For 15 frames a wide beam hangs on the summon's head and gets longer. Then the same model is drawn thin and long in the space of the
#      view, with a tip that runs ahead of it until frame 30 and after that a glow at its end, which grows for 40 frames. In every
#      other frame beam and tip are a little darker, so that they flicker.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawBahamutZeroBreathTask, "ax", @progbits
.globl DrawBahamutZeroBreathTask
DrawBahamutZeroBreathTask:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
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
    addu $s1, $v0, $v1
    lh $a0, 0x2($s1)
    nop
    slti $v0, $a0, 0x1E
    beq $v0, $zero, .L801B4504
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $a0, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $s0, $v0, $v1
    sll $v0, $s0, 4
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $v1, $v0, 5
    addu $v0, $v0, $v1
    j .L801B4520
     sra $s2, $v0, 12
.L801B4504:
    addiu $a0, $a0, -0x1E
    slti $v0, $a0, 0x28
    bne $v0, $zero, .L801B4520
     ori $s2, $zero, 0x23B5
    addiu $v0, $zero, -0x1
    j .L801B4914
     sh $v0, 0x0($s1)
.L801B4520:
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $s5, %hi(D_801FCE2A)
    addiu $s5, $s5, %lo(D_801FCE2A)
    lhu $v0, 0x2($s1)
    lui $s0, %hi(D_801FCE1A)
    addiu $s0, $s0, %lo(D_801FCE1A)
    andi $v0, $v0, 0x1
    sltiu $v0, $v0, 0x1
    sll $v0, $v0, 7
    sh $v0, 0x0($s5)
    jal SetFarColor
     sh $v0, 0x0($s0)
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0xF
    beq $v0, $zero, .L801B4640
     nop
    lui $a1, %hi(bahamut_zero_breath_beam_work)
    lw $a1, %lo(bahamut_zero_breath_beam_work)($a1)
    lui $a0, %hi(breath_no_turn)
    addiu $a0, $a0, %lo(breath_no_turn)
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x18
    lui $v0, 0x66BD
    ori $v0, $v0, 0xBADF
    sll $v1, $s2, 12
    mult $v1, $v0
    addiu $v0, $zero, -0x32
    lui $a2, %hi(bahamut_zero_breath_beam_work)
    lw $a2, %lo(bahamut_zero_breath_beam_work)($a2)
    sra $v1, $v1, 31
    sw $v0, 0x30($a2)
    addiu $v0, $zero, -0x3B6
    sw $v0, 0x34($a2)
    ori $v0, $zero, 0x900
    sw $zero, 0x2C($a2)
    sw $v0, 0xC($a2)
    sw $v0, 0x8($a2)
    mfhi $v0
    sra $v0, $v0, 11
    subu $v0, $v0, $v1
    sll $v0, $v0, 12
    bgez $v0, .L801B45DC
     addiu $a0, $a2, 0x18
    addiu $v0, $v0, 0x1FF
.L801B45DC:
    addiu $a1, $a2, 0x8
    sra $v1, $v0, 9
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 10
    sra $v0, $v0, 12
    jal ScaleMatrix
     sw $v0, 0x10($a2)
    lui $a2, %hi(bahamut_zero_breath_beam_work)
    lw $a2, %lo(bahamut_zero_breath_beam_work)($a2)
    lui $a0, %hi(D_80154260)
    addiu $a0, $a0, %lo(D_80154260)
    addiu $a1, $a2, 0x18
    jal CompMatrix
     addiu $a2, $a2, 0x38
    lui $a0, %hi(bahamut_zero_breath_beam_work)
    lw $a0, %lo(bahamut_zero_breath_beam_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x38
    lui $a0, %hi(bahamut_zero_breath_beam_work)
    lw $a0, %lo(bahamut_zero_breath_beam_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x38
    j .L801B48CC
     addiu $a0, $s0, -0xA
.L801B4640:
    lui $s4, %hi(breath_beam_turn)
    addiu $s4, $s4, %lo(breath_beam_turn)
    lui $a1, %hi(bahamut_zero_breath_beam_work)
    lw $a1, %lo(bahamut_zero_breath_beam_work)($a1)
    addu $a0, $s4, $zero
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x18
    lui $v0, 0x66BD
    ori $v0, $v0, 0xBADF
    sll $a2, $s2, 12
    mult $a2, $v0
    addiu $v0, $zero, -0x2710
    lui $v1, %hi(bahamut_zero_breath_beam_work)
    lw $v1, %lo(bahamut_zero_breath_beam_work)($v1)
    sra $a2, $a2, 31
    addiu $a0, $v1, 0x18
    addiu $a1, $v1, 0x8
    sw $v0, 0x30($v1)
    sw $v0, 0x34($v1)
    ori $v0, $zero, 0x180
    sw $zero, 0x2C($v1)
    sw $v0, 0xC($v1)
    sw $v0, 0x8($v1)
    mfhi $v0
    sra $v0, $v0, 11
    subu $v0, $v0, $a2
    jal ScaleMatrix
     sw $v0, 0x10($v1)
    lui $s3, %hi(bahamut_zero_view)
    addiu $s3, $s3, %lo(bahamut_zero_view)
    lui $a2, %hi(bahamut_zero_breath_beam_work)
    lw $a2, %lo(bahamut_zero_breath_beam_work)($a2)
    addu $a0, $s3, $zero
    addiu $a1, $a2, 0x18
    jal CompMatrix
     addiu $a2, $a2, 0x38
    lui $a0, %hi(bahamut_zero_breath_beam_work)
    lw $a0, %lo(bahamut_zero_breath_beam_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x38
    lui $a0, %hi(bahamut_zero_breath_beam_work)
    lw $a0, %lo(bahamut_zero_breath_beam_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x38
    addiu $a0, $s0, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    slti $v0, $v1, 0x1E
    beq $v0, $zero, .L801B47A8
     nop
    lui $a1, %hi(bahamut_zero_breath_beam_work)
    lw $a1, %lo(bahamut_zero_breath_beam_work)($a1)
    addu $a0, $s4, $zero
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x18
    lui $v1, %hi(D_801FCE5C)
    addiu $v1, $v1, %lo(D_801FCE5C)
    addiu $a1, $v1, -0x1C
    ori $v0, $zero, 0x27D
    lui $a2, %hi(bahamut_zero_breath_beam_work)
    lw $a2, %lo(bahamut_zero_breath_beam_work)($a2)
    subu $v0, $v0, $s2
    sw $v0, 0x0($v1)
    addiu $a0, $a2, 0x18
    jal CompMatrix
     addiu $a2, $a2, 0x38
    lui $a1, %hi(bahamut_zero_breath_beam_work)
    lw $a1, %lo(bahamut_zero_breath_beam_work)($a1)
    addu $a0, $s3, $zero
    addiu $a1, $a1, 0x38
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(bahamut_zero_breath_beam_work)
    lw $a0, %lo(bahamut_zero_breath_beam_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x38
    lui $a0, %hi(bahamut_zero_breath_beam_work)
    lw $a0, %lo(bahamut_zero_breath_beam_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x38
    j .L801B48CC
     addiu $a0, $s5, -0xA
.L801B47A8:
    addiu $a0, $v1, -0x1E
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    sll $v0, $a0, 12
    mult $v0, $v1
    ori $a1, $zero, 0x2FF
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    jal EaseBahamutZeroProgress
     subu $a0, $a0, $v0
    addu $s0, $v0, $zero
    lui $a1, %hi(bahamut_zero_breath_beam_work)
    lw $a1, %lo(bahamut_zero_breath_beam_work)($a1)
    lui $a0, %hi(breath_no_turn)
    addiu $a0, $a0, %lo(breath_no_turn)
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x38
    sll $v0, $s0, 5
    lui $v1, %hi(bahamut_zero_breath_beam_work)
    lw $v1, %lo(bahamut_zero_breath_beam_work)($v1)
    sra $v0, $v0, 12
    addiu $a0, $v1, 0x38
    addiu $a1, $v1, 0x8
    sw $v0, 0x10($v1)
    sw $v0, 0xC($v1)
    jal ScaleMatrix
     sw $v0, 0x8($v1)
    lui $a0, %hi(bahamut_zero_breath_beam_work)
    lw $a0, %lo(bahamut_zero_breath_beam_work)($a0)
    lhu $v0, 0x0($s4)
    nop
    sh $v0, 0x0($a0)
    lui $v0, %hi(D_801FCE62)
    lhu $v0, %lo(D_801FCE62)($v0)
    addiu $a1, $a0, 0x18
    sh $zero, 0x4($a0)
    jal RotMatrixYXZ
     sh $v0, 0x2($a0)
    lui $a1, %hi(bahamut_zero_breath_beam_work)
    lw $a1, %lo(bahamut_zero_breath_beam_work)($a1)
    addu $a0, $s3, $zero
    addiu $a1, $a1, 0x18
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $v0, %hi(bahamut_zero_breath_beam_work)
    lw $v0, %lo(bahamut_zero_breath_beam_work)($v0)
    subu $v1, $zero, $s2
    addiu $a0, $v0, 0x18
    sh $zero, 0x2($v0)
    sh $zero, 0x0($v0)
    jal SetRotMatrix
     sh $v1, 0x4($v0)
    lui $a0, %hi(bahamut_zero_breath_beam_work)
    lw $a0, %lo(bahamut_zero_breath_beam_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(bahamut_zero_breath_beam_work)
    lw $a0, %lo(bahamut_zero_breath_beam_work)($a0)
    nop
    addiu $a1, $a0, 0x4C
    jal RotTrans
     addiu $a2, $a0, 0x58
    lui $a0, %hi(bahamut_zero_breath_beam_work)
    lw $a0, %lo(bahamut_zero_breath_beam_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x38
    lui $a0, %hi(bahamut_zero_breath_beam_work)
    lw $a0, %lo(bahamut_zero_breath_beam_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x38
    lui $a0, %hi(breath_end_request)
    addiu $a0, $a0, %lo(breath_end_request)
.L801B48CC:
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B4914
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B4914:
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

# @routine m_vahamut0 801B493C DrawBahamutZeroFirstImpactTask
# WHAT IT DOES: Draws the first flash on the Earth where the beam strikes.
# HOW: A flat model that lies on the Earth. It grows for 30 frames and goes dark in the last 25.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawBahamutZeroFirstImpactTask, "ax", @progbits
.globl DrawBahamutZeroFirstImpactTask
DrawBahamutZeroFirstImpactTask:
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
    beq $v0, $zero, .L801B4984
     addiu $v1, $v1, -0x5
    lui $at, %hi(D_801FCE7E)
    sh $zero, %lo(D_801FCE7E)($at)
    j .L801B49C8
     lui $v0, 0x8888
.L801B4984:
    slti $v0, $v1, 0x19
    beq $v0, $zero, .L801B49BC
     lui $v0, 0x51EB
    ori $v0, $v0, 0x851F
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v1, $v0, $v1
    lui $at, %hi(D_801FCE7E)
    sh $v1, %lo(D_801FCE7E)($at)
    j .L801B49C8
     lui $v0, 0x8888
.L801B49BC:
    addiu $v0, $zero, -0x1
    j .L801B4AD8
     sh $v0, 0x0($s0)
.L801B49C8:
    lh $v1, 0x2($s0)
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    lui $a2, %hi(first_impact_work)
    lw $a2, %lo(first_impact_work)($a2)
    lui $a0, %hi(first_impact_turn)
    addiu $a0, $a0, %lo(first_impact_turn)
    addiu $a1, $a2, 0x10
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v1, $v0, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 11
    sra $v0, $v0, 12
    sw $v0, 0x8($a2)
    sw $v0, 0x4($a2)
    jal RotMatrixYXZ
     sw $v0, 0x0($a2)
    lui $a1, %hi(first_impact_work)
    lw $a1, %lo(first_impact_work)($a1)
    addiu $v0, $zero, -0xDD0
    addiu $a0, $a1, 0x10
    sw $zero, 0x24($a1)
    sw $v0, 0x28($a1)
    jal ScaleMatrix
     sw $v0, 0x2C($a1)
    lui $a1, %hi(first_impact_work)
    lw $a1, %lo(first_impact_work)($a1)
    lui $a0, %hi(bahamut_zero_view)
    addiu $a0, $a0, %lo(bahamut_zero_view)
    addiu $a1, $a1, 0x10
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(first_impact_work)
    lw $a0, %lo(first_impact_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(first_impact_work)
    lw $a0, %lo(first_impact_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(first_impact_request)
    addiu $a0, $a0, %lo(first_impact_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4054
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B4AD8
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B4AD8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_vahamut0 801B4AEC DrawBahamutZeroSecondImpactTask
# WHAT IT DOES: Draws the second flash, which runs out over the Earth from where the beam strikes.
# HOW: Another flat model at the same place. It grows for 40 frames. The way half clear packets are mixed is changed before it and set back
#      behind it.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawBahamutZeroSecondImpactTask, "ax", @progbits
.globl DrawBahamutZeroSecondImpactTask
DrawBahamutZeroSecondImpactTask:
    addiu $sp, $sp, -0x18
    lui $a0, 0x6666
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    ori $a0, $a0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $a0
    lui $a2, %hi(second_impact_work)
    lw $a2, %lo(second_impact_work)($a2)
    nop
    addiu $a1, $a2, 0x10
    lui $a0, %hi(second_impact_turn)
    addiu $a0, $a0, %lo(second_impact_turn)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 13
    sra $v0, $v0, 12
    sw $v0, 0x8($a2)
    sw $v0, 0x4($a2)
    jal RotMatrixYXZ
     sw $v0, 0x0($a2)
    lui $a1, %hi(second_impact_work)
    lw $a1, %lo(second_impact_work)($a1)
    addiu $v0, $zero, -0xDD0
    addiu $a0, $a1, 0x10
    sw $zero, 0x24($a1)
    sw $v0, 0x28($a1)
    jal ScaleMatrix
     sw $v0, 0x2C($a1)
    lui $a1, %hi(second_impact_work)
    lw $a1, %lo(second_impact_work)($a1)
    lui $a0, %hi(bahamut_zero_view)
    addiu $a0, $a0, %lo(bahamut_zero_view)
    addiu $a1, $a1, 0x10
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(second_impact_work)
    lw $a0, %lo(second_impact_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(second_impact_work)
    lw $a0, %lo(second_impact_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    ori $a1, $zero, 0x20
    jal ChangeTexturePage
     addiu $a0, $a0, 0x4058
    lui $a0, %hi(second_impact_request)
    addiu $a0, $a0, %lo(second_impact_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4058
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    ori $a1, $zero, 0x40
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal ChangeTexturePage
     addiu $a0, $a0, 0x4058
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B4C60
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x28
    bne $v0, $zero, .L801B4C60
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B4C60:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
