# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_quasar 801B0144 DrawKueisaRay
# WHAT IT DOES: Draws one ray from the core to the targets, for 55 frames.
# HOW: The sprite lies along the way to the targets, turned a little, and is as long as they are far. Its pictures come from a list; the last
#      four are shown again and again. It gets darker in the last eight frames.
# Entry: nothing; the running task has the place, the turn in step, the length in valueD, the place in the list in valueC and the kind in
#        stepC. Exit: the packet pointer moves on.
.section .text.DrawKueisaRay, "ax", @progbits
.globl DrawKueisaRay
DrawKueisaRay:
    addiu $sp, $sp, -0x98
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x94($sp)
    sw $s2, 0x90($sp)
    sw $s1, 0x8C($sp)
    sw $s0, 0x88($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x2F
    bne $v0, $zero, .L801B0190
     ori $s2, $zero, 0x8
    ori $v0, $zero, 0x37
    subu $s2, $v0, $v1
.L801B0190:
    addiu $a0, $s1, 0xC
    addiu $s0, $sp, 0x20
    jal RotMatrix
     addu $a1, $s0, $zero
    lui $a0, %hi(kueisa_matrix)
    addiu $a0, $a0, %lo(kueisa_matrix)
    addu $a1, $s0, $zero
    jal MulMatrix0
     addu $a2, $s0, $zero
    addu $a0, $s0, $zero
    lui $v1, %hi(D_801D7424)
    addiu $v1, $v1, %lo(D_801D7424)
    addiu $a1, $v1, -0x4
    lh $a2, 0x18($s1)
    ori $v0, $zero, 0x2000
    lui $at, %hi(D_801D7428)
    sw $v0, %lo(D_801D7428)($at)
    sw $v0, -0x4($v1)
    jal ScaleMatrix
     sw $a2, 0x0($v1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addu $a1, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x60
    sw $v0, 0x38($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x3C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v1, %hi(kueisa_ray_animation_b)
    addiu $v1, $v1, %lo(kueisa_ray_animation_b)
    lh $v0, 0x16($s1)
    lui $a0, %hi(kueisa_ray_request)
    addiu $a0, $a0, %lo(kueisa_ray_request)
    bne $v0, $zero, .L801B0244
     sll $t0, $s2, 16
    lui $v1, %hi(kueisa_ray_animation_a)
    addiu $v1, $v1, %lo(kueisa_ray_animation_a)
.L801B0244:
    srl $t0, $t0, 12
    ori $a2, $zero, 0xC
    sw $v1, 0x0($a0)
    lh $v1, 0x16($s1)
    lh $v0, 0x14($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $v1, $v1, 2
    lui $at, %hi(kueisa_ray_frames)
    addiu $at, $at, %lo(kueisa_ray_frames)
    addu $at, $at, $v1
    lw $v1, 0x0($at)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v0, 0x0($v0)
    lui $at, %hi(D_801D741A)
    sb $t0, %lo(D_801D741A)($at)
    lui $at, %hi(D_801D7419)
    sb $t0, %lo(D_801D7419)($at)
    lui $at, %hi(D_801D7418)
    sb $t0, %lo(D_801D7418)($at)
    lui $at, %hi(D_801D741C)
    sh $v0, %lo(D_801D741C)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0324
     nop
    lh $v0, 0x16($s1)
    nop
    bne $v0, $zero, .L801B02DC
     ori $a0, $zero, 0xC
    ori $a0, $zero, 0x14
.L801B02DC:
    lhu $v1, 0x14($s1)
    nop
    addiu $v0, $v1, 0x1
    sh $v0, 0x14($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $a0, .L801B0300
     addiu $v0, $v1, -0x3
    sh $v0, 0x14($s1)
.L801B0300:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x37
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0324
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0324:
    lw $ra, 0x94($sp)
    lw $s2, 0x90($sp)
    lw $s1, 0x8C($sp)
    lw $s0, 0x88($sp)
    addiu $sp, $sp, 0x98
    jr $ra
     nop

# @routine m_quasar 801B0340 DrawKueisaSpark
# WHAT IT DOES: Draws one spark on its way to the targets, for 15 frames.
# HOW: It gets darker from frame 8 on.
# Entry: nothing; the running task has the place, the step and the size. Exit: the program's packet pointer moves on.
.section .text.DrawKueisaSpark, "ax", @progbits
.globl DrawKueisaSpark
DrawKueisaSpark:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x7
    bne $v0, $zero, .L801B0388
     ori $s1, $zero, 0x8
    ori $v0, $zero, 0xF
    subu $s1, $v0, $v1
.L801B0388:
    addiu $a0, $s0, 0x4
    lh $a1, 0x18($s0)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    sll $v0, $s1, 4
    lui $v1, %hi(D_801D747C)
    addiu $v1, $v1, %lo(D_801D747C)
    addiu $a0, $v1, -0x4
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801D747E)
    sb $v0, %lo(D_801D747E)($at)
    lui $at, %hi(D_801D747D)
    sb $v0, %lo(D_801D747D)($at)
    sb $v0, 0x0($v1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(kueisa_packet_pointer)
    lw $a3, %lo(kueisa_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(kueisa_packet_pointer)
    sw $v0, %lo(kueisa_packet_pointer)($at)
    bne $v1, $zero, .L801B0444
     nop
    lhu $v0, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0x8($s0)
    lhu $a0, 0x10($s0)
    sh $v0, 0x4($s0)
    lhu $v0, 0x2($s0)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x8($s0)
    ori $v1, $zero, 0xF
    bne $v0, $v1, .L801B0444
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0444:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_quasar 801B045C DrawKueisaBurst
# WHAT IT DOES: Draws the burst of a rock on the ground, for 20 frames.
# HOW: The model turns, grows, and its light goes down.
# Entry: nothing; the running task has the place. Exit: the program's packet pointer moves on.
.section .text.DrawKueisaBurst, "ax", @progbits
.globl DrawKueisaBurst
DrawKueisaBurst:
    addiu $sp, $sp, -0x68
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x58($sp)
    addiu $s0, $sp, 0x38
    sw $ra, 0x60($sp)
    sw $s1, 0x5C($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0x2($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    sll $v0, $v0, 8
    jal RotMatrixYXZ
     sh $v0, 0x12($sp)
    addu $a0, $s0, $zero
    lh $v0, 0x2($s1)
    lui $a1, %hi(kueisa_burst_scale)
    addiu $a1, $a1, %lo(kueisa_burst_scale)
    sll $v0, $v0, 8
    addiu $v0, $v0, 0x1000
    lui $at, %hi(D_801D7520)
    sw $v0, %lo(D_801D7520)($at)
    lui $at, %hi(D_801D751C)
    sw $v0, %lo(D_801D751C)($at)
    jal ScaleMatrix
     sw $v0, 0x0($a1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addu $a1, $s0, $zero
    sw $v0, 0x4C($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x18
    sw $v0, 0x50($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x54($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $t0, %hi(D_801D748E)
    addiu $t0, $t0, %lo(D_801D748E)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v0, 0x2($s1)
    lui $a3, %hi(kueisa_packet_pointer)
    lw $a3, %lo(kueisa_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    ori $v0, $zero, 0x80
    subu $v0, $v0, $v1
    jal DrawEffectModel
     sh $v0, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(kueisa_packet_pointer)
    sw $v0, %lo(kueisa_packet_pointer)($at)
    bne $v1, $zero, .L801B0598
     ori $v1, $zero, 0x14
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0598
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0598:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_quasar 801B05B0 DrawKueisaRock
# WHAT IT DOES: Draws one rock on its way to the targets, for 20 frames or until it is near the ground.
# HOW: It turns and grows and gets darker in the last eight frames. Near the ground a burst starts below it and it is gone.
# Entry: nothing; the running task has the place, the step, the size in valueD and which of the six models in stepC. Exit: the program's
#        packet pointer moves on.
.section .text.DrawKueisaRock, "ax", @progbits
.globl DrawKueisaRock
DrawKueisaRock:
    addiu $sp, $sp, -0x70
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x6C($sp)
    sw $s2, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0xC
    bne $v0, $zero, .L801B05FC
     ori $s2, $zero, 0x8
    ori $v0, $zero, 0x14
    subu $s2, $v0, $v1
.L801B05FC:
    addiu $a0, $sp, 0x10
    sh $zero, 0x10($sp)
    lhu $v0, 0x2($s1)
    addiu $s0, $sp, 0x38
    sll $v0, $v0, 9
    sh $v0, 0x12($sp)
    lhu $v0, 0x2($s1)
    addu $a1, $s0, $zero
    sll $v0, $v0, 8
    jal RotMatrixYXZ
     sh $v0, 0x14($sp)
    addu $a0, $s0, $zero
    lh $v0, 0x18($s1)
    lui $a1, %hi(kueisa_rock_scale)
    addiu $a1, $a1, %lo(kueisa_rock_scale)
    lui $at, %hi(D_801D7530)
    sw $v0, %lo(D_801D7530)($at)
    lui $at, %hi(D_801D752C)
    sw $v0, %lo(D_801D752C)($at)
    jal ScaleMatrix
     sw $v0, 0x0($a1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addu $a1, $s0, $zero
    sw $v0, 0x4C($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x18
    sw $v0, 0x50($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x54($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(kueisa_rock_request)
    addiu $a0, $a0, %lo(kueisa_rock_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v0, 0x16($s1)
    lui $a3, %hi(kueisa_packet_pointer)
    lw $a3, %lo(kueisa_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 2
    lui $at, %hi(kueisa_rock_models)
    addiu $at, $at, %lo(kueisa_rock_models)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    sll $v0, $s2, 4
    lui $at, %hi(D_801D749E)
    sh $v0, %lo(D_801D749E)($at)
    jal DrawEffectModel
     sw $v1, 0x0($a0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(kueisa_packet_pointer)
    sw $v0, %lo(kueisa_packet_pointer)($at)
    bne $v1, $zero, .L801B07A0
     nop
    lhu $v0, 0x4($s1)
    lhu $v1, 0xC($s1)
    lhu $a0, 0xE($s1)
    lhu $a1, 0x10($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s1)
    lhu $v1, 0x8($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s1)
    lhu $v0, 0x18($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s1)
    lh $v1, 0x6($s1)
    addiu $v0, $v0, 0x80
    slti $v1, $v1, -0x63
    bne $v1, $zero, .L801B077C
     sh $v0, 0x18($s1)
    lui $a0, %hi(DrawKueisaBurst)
    addiu $a0, $a0, %lo(DrawKueisaBurst)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x4($s1)
    addu $v0, $v0, $v1
    sh $zero, 0x6($v0)
    sh $a0, 0x4($v0)
    lhu $v1, 0x8($s1)
    nop
    sh $v1, 0x8($v0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B077C:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x14
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B07A0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B07A0:
    lw $ra, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop
