# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hiwind 801B0094 DrawHighwindLimitBlastTask
# WHAT IT DOES: Draws the explosion of one missile.
# HOW: Shows one picture of its sprite each frame and ends the task after the last.
# Entry: nothing; the running task has the place. Exit: nothing.
.section .text.DrawHighwindLimitBlastTask, "ax", @progbits
.globl DrawHighwindLimitBlastTask
DrawHighwindLimitBlastTask:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x3000
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801D3F8C)
    addiu $v1, $v1, %lo(D_801D3F8C)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(highwind_limit_packet_pointer)
    lw $a3, %lo(highwind_limit_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(highwind_limit_packet_pointer)
    sw $v0, %lo(highwind_limit_packet_pointer)($at)
    bne $v1, $zero, .L801B013C
     nop
    lhu $v0, 0x2($s0)
    lui $v1, %hi(highwind_limit_blast_frames)
    lw $v1, %lo(highwind_limit_blast_frames)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B013C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B013C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_hiwind 801B0150 FlashHighwindLimitScreenTask
# WHAT IT DOES: Lets the screen flash white.
# HOW: The flash gets weaker by 15 each frame, for 16 frames.
# Entry: nothing. Exit: nothing.
.section .text.FlashHighwindLimitScreenTask, "ax", @progbits
.globl FlashHighwindLimitScreenTask
FlashHighwindLimitScreenTask:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(highwind_limit_flash_level)
    lh $a0, %lo(highwind_limit_flash_level)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    addu $a1, $a0, $zero
    jal AddScreenColour
     addu $a2, $a0, $zero
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B01D8
     nop
    lui $v0, %hi(highwind_limit_flash_level)
    lhu $v0, %lo(highwind_limit_flash_level)($v0)
    lhu $v1, 0x2($s0)
    addiu $v0, $v0, -0xF
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($s0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $at, %hi(highwind_limit_flash_level)
    sh $v0, %lo(highwind_limit_flash_level)($at)
    ori $v0, $zero, 0x10
    bne $v1, $v0, .L801B01D8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B01D8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_hiwind 801B01EC DrawHighwindLimitFlameTask
# WHAT IT DOES: Draws one flame of the ring.
# HOW: The flame stands upright in the world and is turned round that axis to the camera. One picture of its sprite shows each frame.
# Entry: nothing; the running task has the place, and the turn where others have their step. Exit: nothing.
.section .text.DrawHighwindLimitFlameTask, "ax", @progbits
.globl DrawHighwindLimitFlameTask
DrawHighwindLimitFlameTask:
    addiu $sp, $sp, -0x60
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    jal RotMatrixYXZ
     addiu $a0, $s1, 0xC
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal OrthonormalizeFromSecondColumn
     addu $a0, $s0, $zero
    lui $a1, %hi(highwind_limit_flame_scale)
    addiu $a1, $a1, %lo(highwind_limit_flame_scale)
    jal ScaleMatrix
     addu $a0, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v1, %hi(D_801D3F9C)
    addiu $v1, $v1, %lo(D_801D3F9C)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s1)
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
    bne $v1, $zero, .L801B02E8
     nop
    lhu $v0, 0x2($s1)
    lui $v1, %hi(highwind_limit_flame_frames)
    lw $v1, %lo(highwind_limit_flame_frames)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B02E8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B02E8:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_hiwind 801B0300 StartHighwindLimitFlamesTask
# WHAT IT DOES: Starts the flames round the pillar.
# HOW: For 16 frames three new ones a frame, at random places on a circle of 1000 round the middle of the targets. Each leans outward by a
#      random angle.
# Entry: nothing. Exit: nothing.
.section .text.StartHighwindLimitFlamesTask, "ax", @progbits
.globl StartHighwindLimitFlamesTask
StartHighwindLimitFlamesTask:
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
    bne $a0, $zero, .L801B048C
     addu $s5, $v0, $v1
    addu $s3, $zero, $zero
    lui $s4, %hi(highwind_limit_centre)
    addiu $s4, $s4, %lo(highwind_limit_centre)
.L801B0350:
    jal func_80042DA8
     nop
    bgez $v0, .L801B0364
     addu $s2, $v0, $zero
    addiu $s2, $v0, 0xFFF
.L801B0364:
    lui $a0, %hi(DrawHighwindLimitFlameTask)
    addiu $a0, $a0, %lo(DrawHighwindLimitFlameTask)
    sra $s2, $s2, 12
    sll $s2, $s2, 12
    jal StartEffectTask
     subu $s2, $v0, $s2
    sll $s1, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s1, $s1, $v0
    lhu $v1, 0x0($s4)
    sll $s0, $s2, 16
    sh $v1, 0x4($s1)
    lhu $v0, 0x2($s4)
    sra $s0, $s0, 16
    sh $v0, 0x6($s1)
    lhu $v0, 0x4($s4)
    addu $a0, $s0, $zero
    jal rsin
     sh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lhu $v0, 0x4($s1)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    jal rcos
     sh $v0, 0x4($s1)
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lhu $v0, 0x8($s1)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x8($s1)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    addiu $a1, $s3, 0x1
    addu $s3, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x3
    sh $s2, 0xE($s1)
    sh $zero, 0x10($s1)
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v1, $zero, -0x1F4
    subu $v1, $v1, $v0
    bne $a1, $zero, .L801B0350
     sh $v1, 0xC($s1)
    lhu $v0, 0x2($s5)
    ori $v1, $zero, 0x10
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B048C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B048C:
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

# @routine m_hiwind 801B04B4 DrawHighwindLimitTrailTask
# WHAT IT DOES: Draws one puff of the trail a missile leaves behind.
# HOW: Nothing shows for two frames. Then its sprite plays, the first picture bright and the others dim.
# Entry: nothing; the running task has the place. Exit: nothing.
.section .text.DrawHighwindLimitTrailTask, "ax", @progbits
.globl DrawHighwindLimitTrailTask
DrawHighwindLimitTrailTask:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L801B0560
     addiu $a0, $s0, 0x4
    ori $a1, $zero, 0x1C00
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lhu $v0, 0x2($s0)
    lui $a0, %hi(D_801D3FB8)
    addiu $a0, $a0, %lo(D_801D3FB8)
    addiu $v0, $v0, -0x2
    sh $v0, 0x0($a0)
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B0520
     ori $a1, $zero, 0x20
    ori $a1, $zero, 0x80
.L801B0520:
    addiu $a0, $a0, -0x8
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801D3FB6)
    sb $a1, %lo(D_801D3FB6)($at)
    lui $at, %hi(D_801D3FB5)
    sb $a1, %lo(D_801D3FB5)($at)
    lui $at, %hi(D_801D3FB4)
    sb $a1, %lo(D_801D3FB4)($at)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(highwind_limit_packet_pointer)
    lw $a3, %lo(highwind_limit_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(highwind_limit_packet_pointer)
    sw $v0, %lo(highwind_limit_packet_pointer)($at)
.L801B0560:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B05A0
     nop
    lhu $v0, 0x2($s0)
    lui $v1, %hi(highwind_limit_trail_frames)
    lw $v1, %lo(highwind_limit_trail_frames)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $v1, $v1, 0x2
    bne $v0, $v1, .L801B05A0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B05A0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_hiwind 801B05B4 DrawHighwindLimitMissileTask
# WHAT IT DOES: Moves and draws one missile.
# HOW: The model points along its way, which bends upward by 60 each frame. It leaves a puff behind each frame, and an explosion
#      after ten.
# Entry: nothing; the running task has the place and the step. Exit: nothing.
.section .text.DrawHighwindLimitMissileTask, "ax", @progbits
.globl DrawHighwindLimitMissileTask
DrawHighwindLimitMissileTask:
    addiu $sp, $sp, -0x80
    sw $s0, 0x70($sp)
    addiu $s0, $sp, 0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addu $a1, $s0, $zero
    sw $s2, 0x78($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x7C($sp)
    sw $s1, 0x74($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $s2
    jal BuildDirectionMatrix
     addiu $a0, $s1, 0xC
    lui $a0, %hi(highwind_limit_missile_turn)
    addiu $a0, $a0, %lo(highwind_limit_missile_turn)
    jal RotMatrixYXZ
     addiu $a1, $sp, 0x10
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    lui $a1, %hi(highwind_limit_missile_scale)
    addiu $a1, $a1, %lo(highwind_limit_missile_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x50
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(highwind_limit_missile_request)
    addiu $a0, $a0, %lo(highwind_limit_missile_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(highwind_limit_packet_pointer)
    lw $a3, %lo(highwind_limit_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(highwind_limit_packet_pointer)
    sw $v0, %lo(highwind_limit_packet_pointer)($at)
    bne $v1, $zero, .L801B077C
     nop
    lui $a0, %hi(DrawHighwindLimitTrailTask)
    addiu $a0, $a0, %lo(DrawHighwindLimitTrailTask)
    lhu $v0, 0x4($s1)
    lhu $a1, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a2, 0xE($s1)
    addu $v0, $v0, $a1
    sh $v0, 0x4($s1)
    lhu $v0, 0x8($s1)
    lhu $a1, 0x10($s1)
    addu $v1, $v1, $a2
    sh $v1, 0x6($s1)
    lhu $v1, 0xE($s1)
    addu $v0, $v0, $a1
    addiu $v1, $v1, -0x3C
    sh $v0, 0x8($s1)
    jal StartEffectTask
     sh $v1, 0xE($s1)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s1)
    addu $a0, $v0, $s2
    sh $v1, 0x4($a0)
    lhu $v0, 0x6($s1)
    nop
    sh $v0, 0x6($a0)
    lhu $v0, 0x8($s1)
    nop
    sh $v0, 0x8($a0)
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0xA
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B077C
     nop
    lui $a0, %hi(DrawHighwindLimitBlastTask)
    addiu $a0, $a0, %lo(DrawHighwindLimitBlastTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s1)
    addu $a0, $v0, $s2
    sh $v1, 0x4($a0)
    lhu $v0, 0x6($s1)
    nop
    sh $v0, 0x6($a0)
    lhu $v0, 0x8($s1)
    nop
    sh $v0, 0x8($a0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B077C:
    lw $ra, 0x7C($sp)
    lw $s2, 0x78($sp)
    lw $s1, 0x74($sp)
    lw $s0, 0x70($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @routine m_hiwind 801B0798 DrawHighwindLimitPillarTask
# WHAT IT DOES: Draws the pillar of light.
# HOW: The pillar gets thinner over 20 frames and keeps its height.
# Entry: nothing; the running task has the place. Exit: nothing.
.section .text.DrawHighwindLimitPillarTask, "ax", @progbits
.globl DrawHighwindLimitPillarTask
DrawHighwindLimitPillarTask:
    addiu $sp, $sp, -0x60
    lui $a0, %hi(highwind_limit_pillar_turn)
    addiu $a0, $a0, %lo(highwind_limit_pillar_turn)
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    jal RotMatrix
     addu $s1, $v0, $v1
    addiu $a0, $sp, 0x10
    lui $a1, %hi(highwind_limit_pillar_scale)
    addiu $a1, $a1, %lo(highwind_limit_pillar_scale)
    lh $v1, 0x2($s1)
    ori $s2, $zero, 0x14
    subu $v1, $s2, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_801D4004)
    sw $v0, %lo(D_801D4004)($at)
    jal ScaleMatrix
     sw $v0, 0x0($a1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(highwind_limit_pillar_request)
    addiu $a0, $a0, %lo(highwind_limit_pillar_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(highwind_limit_packet_pointer)
    lw $a3, %lo(highwind_limit_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(highwind_limit_packet_pointer)
    sw $v0, %lo(highwind_limit_packet_pointer)($at)
    bne $v1, $zero, .L801B08C0
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $s2, .L801B08C0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B08C0:
    lw $ra, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_hiwind 801B08DC DirectHighwindLimitTask
# WHAT IT DOES: Runs the limit break frame by frame.
# HOW: Two of three frames of a salvo send off a missile, from a random place on a circle of 1000 round the ship. A third of the
#      missiles goes to the edge of a circle of 4000 round the middle of the targets, the rest anywhere in a square of 3000. Every third
#      frame from the first impact on tells the battle of one hit. Frame 140 opens the pillar and reports the last hit on every target,
#      frame 170 ends the task.
# Entry: nothing; the running task has the place of the ship. Exit: nothing.
.section .text.DirectHighwindLimitTask, "ax", @progbits
.globl DirectHighwindLimitTask
DirectHighwindLimitTask:
    addiu $sp, $sp, -0x60
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0E28
     addu $s2, $v0, $v1
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x35
    bne $v1, $v0, .L801B095C
     ori $v0, $zero, 0x45
    ori $v0, $zero, 0x29
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x21B
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x45
.L801B095C:
    beq $v1, $v0, .L801B096C
     ori $v0, $zero, 0x6F
    bne $v1, $v0, .L801B0998
     nop
.L801B096C:
    ori $v0, $zero, 0x28
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x223
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
.L801B0998:
    lhu $v1, 0x2($s2)
    nop
    addiu $v0, $v1, -0x3C
    sltiu $v0, $v0, 0x1E
    bne $v0, $zero, .L801B09C0
     lui $s3, 0x5555
    addiu $v0, $v1, -0x66
    sltiu $v0, $v0, 0x1E
    beq $v0, $zero, .L801B0C6C
     nop
.L801B09C0:
    ori $s3, $s3, 0x5556
    sll $v0, $v1, 16
    sra $a0, $v0, 16
    mult $a0, $s3
    sra $v0, $v0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    beq $a0, $zero, .L801B0C6C
     nop
    lui $a0, %hi(DrawHighwindLimitMissileTask)
    addiu $a0, $a0, %lo(DrawHighwindLimitMissileTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x4($s2)
    addu $s1, $v0, $v1
    sh $a0, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    jal func_80042DA8
     sh $v0, 0x8($s1)
    bgez $v0, .L801B0A40
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0A40:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rsin
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lhu $v0, 0x4($s1)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    jal rcos
     sh $v0, 0x4($s1)
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lhu $v0, 0x8($s1)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    sh $v0, 0x8($s1)
    lui $v0, %hi(highwind_limit_centre)
    lhu $v0, %lo(highwind_limit_centre)($v0)
    lui $v1, %hi(D_801EC01A)
    lhu $v1, %lo(D_801EC01A)($v1)
    lui $a0, %hi(D_801EC01C)
    lhu $a0, %lo(D_801EC01C)($a0)
    sh $v0, 0x18($sp)
    sh $v1, 0x1A($sp)
    jal func_80042DA8
     sh $a0, 0x1C($sp)
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    bne $v0, $v1, .L801B0B78
     nop
    jal func_80042DA8
     nop
    bgez $v0, .L801B0B08
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0B08:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rsin
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 5
    lhu $v0, 0x18($sp)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    jal rcos
     sh $v0, 0x18($sp)
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 5
    lhu $v0, 0x1C($sp)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    j .L801B0C10
     sh $v0, 0x1C($sp)
.L801B0B78:
    jal func_80042DA8
     lui $s0, 0x576
    ori $s0, $s0, 0x19F1
    mult $v0, $s0
    lhu $a1, 0x18($sp)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x5DC
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x18($sp)
    mult $v0, $s0
    lhu $a1, 0x1C($sp)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x5DC
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    sh $a1, 0x1C($sp)
.L801B0C10:
    lui $a0, 0x6666
    lh $v1, 0x18($sp)
    lh $v0, 0x4($s1)
    ori $a0, $a0, 0x6667
    subu $v1, $v1, $v0
    mult $v1, $a0
    ori $v0, $zero, 0x258
    sra $v1, $v1, 31
    sh $v0, 0xE($s1)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0xC($s1)
    lh $v1, 0x1C($sp)
    lh $v0, 0x8($s1)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0x10($s1)
.L801B0C6C:
    lhu $a0, 0x2($s2)
    nop
    addiu $v0, $a0, -0x45
    sltiu $v0, $v0, 0x1B
    bne $v0, $zero, .L801B0C94
     lui $v1, 0x5555
    addiu $v0, $a0, -0x6F
    sltiu $v0, $v0, 0x1B
    beq $v0, $zero, .L801B0D04
     nop
.L801B0C94:
    ori $v1, $v1, 0x5556
    sll $v0, $a0, 16
    sra $a0, $v0, 16
    mult $a0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    bne $a0, $zero, .L801B0D04
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0xA
    lui $a0, %hi(highwind_limit_message_count)
    lh $a0, %lo(highwind_limit_message_count)($a0)
    nop
    addu $v1, $a0, $zero
    lui $at, %hi(effectTargetList)
    addiu $at, $at, %lo(effectTargetList)
    addu $at, $at, $a0
    lbu $a0, 0x0($at)
    addiu $a1, $v1, 0x1
    sh $v1, 0x10($v0)
    lui $at, %hi(highwind_limit_message_count)
    sh $a1, %lo(highwind_limit_message_count)($at)
    sh $a0, 0x0($v0)
.L801B0D04:
    lh $s0, 0x2($s2)
    ori $v0, $zero, 0x8C
    bne $s0, $v0, .L801B0DFC
     nop
    lui $a0, %hi(DrawHighwindLimitPillarTask)
    addiu $a0, $a0, %lo(DrawHighwindLimitPillarTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $a0, %hi(highwind_limit_centre)
    lhu $a0, %lo(highwind_limit_centre)($a0)
    addu $s1, $v0, $v1
    sh $a0, 0x4($s1)
    lui $v0, %hi(D_801EC01A)
    lhu $v0, %lo(D_801EC01A)($v0)
    nop
    sh $v0, 0x6($s1)
    lui $v0, %hi(D_801EC01C)
    lhu $v0, %lo(D_801EC01C)($v0)
    lui $a0, %hi(FlashHighwindLimitScreenTask)
    addiu $a0, $a0, %lo(FlashHighwindLimitScreenTask)
    jal StartEffectTask
     sh $v0, 0x8($s1)
    lui $a0, %hi(StartHighwindLimitFlamesTask)
    addiu $a0, $a0, %lo(StartHighwindLimitFlamesTask)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x28
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x7C
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lh $v0, 0x2($s2)
    nop
    bne $v0, $s0, .L801B0DFC
     nop
    addu $s0, $zero, $zero
.L801B0DB8:
    lui $v1, %hi(highwind_limit_targets)
    lh $v1, %lo(highwind_limit_targets)($v1)
    sll $v0, $s0, 16
    sra $a0, $v0, 16
    srav $v1, $v1, $a0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B0DE4
     addiu $v0, $s0, 0x1
    jal ShowTargetHit
     nop
    addiu $v0, $s0, 0x1
.L801B0DE4:
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B0DB8
     nop
.L801B0DFC:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0xAA
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0E28
     addiu $v0, $zero, -0x1
    lui $at, %hi(cinematicEffectActive)
    sb $zero, %lo(cinematicEffectActive)($at)
    sh $v0, 0x0($s2)
.L801B0E28:
    lw $ra, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_hiwind 801B0E48 StartHighwindLimit
# WHAT IT DOES: Loads the textures and starts Highwind.
# HOW: The missiles come from 4000 above the attacker. The effect takes over the camera and hides the battle's text.
# Entry: targets: the mask of the targets. attacker: the actor who attacks. Exit: nothing.
.section .text.StartHighwindLimit, "ax", @progbits
.globl StartHighwindLimit
StartHighwindLimit:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(HighwindLimitPacketBufferTask)
    addiu $a0, $a0, %lo(HighwindLimitPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(highwind_limit_textures)
    addiu $a0, $a0, %lo(highwind_limit_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(DirectHighwindLimitTask)
    addiu $a0, $a0, %lo(DirectHighwindLimitTask)
    lui $at, %hi(highwind_limit_targets)
    sh $s0, %lo(highwind_limit_targets)($at)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    lui $a1, %hi(highwind_limit_centre)
    addiu $a1, $a1, %lo(highwind_limit_centre)
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal GetTargetsCentre
     addu $s0, $s0, $v0
    lui $a0, %hi(D_80151A4C)
    addiu $a0, $a0, %lo(D_80151A4C)
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    lhu $v1, 0x0($v0)
    nop
    sh $v1, 0x4($s0)
    lhu $a0, 0x2($v0)
    ori $v1, $zero, 0x1
    lui $at, %hi(cinematicEffectActive)
    sb $v1, %lo(cinematicEffectActive)($at)
    sh $a0, 0x6($s0)
    lhu $v1, 0x4($v0)
    addiu $v0, $zero, -0xFA0
    sh $v0, 0x6($s0)
    sh $v1, 0x8($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
