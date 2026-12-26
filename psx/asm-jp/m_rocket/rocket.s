# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_rocket 801B04C8 DrawRocketSmokePuff
# WHAT IT DOES: Draws one puff of smoke.
# HOW: The kind in stepD chooses the animated sprite and its size. Only kind 0, the smoke at the muzzle, moves. It ends with its last picture.
# Entry: nothing; the running task holds the place, the step and the kind. Exit: the packet pointer moves on.
.section .text.DrawRocketSmokePuff, "ax", @progbits
.globl DrawRocketSmokePuff
DrawRocketSmokePuff:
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
    lh $v0, 0x1A($s0)
    addu $a2, $zero, $zero
    sll $v0, $v0, 1
    lui $at, %hi(rocket_smoke_sizes)
    addiu $at, $at, %lo(rocket_smoke_sizes)
    addu $at, $at, $v0
    lh $a1, 0x0($at)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801D851C)
    addiu $v1, $v1, %lo(D_801D851C)
    addiu $a0, $v1, -0x8
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    lh $v0, 0x1A($s0)
    lui $a3, %hi(rocket_packets)
    lw $a3, %lo(rocket_packets)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(rocket_smoke_animations)
    addiu $at, $at, %lo(rocket_smoke_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($v1)
    lui $at, %hi(rocket_packets)
    sw $v0, %lo(rocket_packets)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(rocket_smoke_animations)
    addiu $s1, $s1, %lo(rocket_smoke_animations)
    bne $v0, $zero, .L801B05F4
     nop
    lh $v0, 0x1A($s0)
    nop
    bgtz $v0, .L801B05C0
     nop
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
.L801B05C0:
    lhu $v0, 0x2($s0)
    lh $v1, 0x1A($s0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sh $v0, 0x2($s0)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B05F4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B05F4:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_rocket 801B06F0 RunRocketSideSmoke
# WHAT IT DOES: Leaves a row of puffs behind something unseen that is thrown to the side of the muzzle.
# HOW: The place flies on and falls; each frame a puff of kind 1 starts there. It ends after 10 frames.
# Entry: nothing; the running task holds the place and the step. Exit: one task more.
.section .text.RunRocketSideSmoke, "ax", @progbits
.globl RunRocketSideSmoke
RunRocketSideSmoke:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B07F8
     addu $s0, $v0, $s1
    lhu $v0, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s0)
    lhu $v0, 0x8($s0)
    lhu $a0, 0x10($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0xE($s0)
    addu $v0, $v0, $a0
    addiu $v1, $v1, 0x28
    lui $a0, %hi(DrawRocketSmokePuff)
    addiu $a0, $a0, %lo(DrawRocketSmokePuff)
    sh $v0, 0x8($s0)
    jal StartEffectTask
     sh $v1, 0xE($s0)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s0)
    addu $v0, $v0, $s1
    sh $v1, 0x4($v0)
    lhu $v1, 0x6($s0)
    nop
    sh $v1, 0x6($v0)
    lhu $v1, 0x8($s0)
    nop
    sh $v1, 0x8($v0)
    lhu $v1, 0xC($s0)
    nop
    sll $v1, $v1, 16
    sra $v1, $v1, 17
    sh $v1, 0xC($v0)
    lhu $v1, 0xE($s0)
    nop
    sll $v1, $v1, 16
    sra $v1, $v1, 17
    sh $v1, 0xE($v0)
    lhu $v1, 0x10($s0)
    ori $a0, $zero, 0x1
    sh $a0, 0x1A($v0)
    sll $v1, $v1, 16
    sra $v1, $v1, 17
    sh $v1, 0x10($v0)
    lhu $v0, 0x2($s0)
    ori $v1, $zero, 0xA
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B07F8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B07F8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_rocket 801B0810 DrawRocket
# WHAT IT DOES: Draws the rocket with its fire, moves it on and leaves smoke behind it.
# HOW: The model points the way it flies. It first rises and then falls. Each frame a puff of kind 3 starts at its place. It ends after 20 frames.
# Entry: nothing; the running task holds the place and the step. Exit: the packet pointer moves on; one task more.
.section .text.DrawRocket, "ax", @progbits
.globl DrawRocket
DrawRocket:
    addiu $sp, $sp, -0x80
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $a1, $sp, 0x10
    sw $s2, 0x78($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x7C($sp)
    sw $s1, 0x74($sp)
    sw $s0, 0x70($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $s2
    jal BuildDirectionMatrix
     addiu $a0, $s1, 0xC
    lui $a0, %hi(rocket_model_turn)
    addiu $a0, $a0, %lo(rocket_model_turn)
    addiu $s0, $sp, 0x30
    jal RotMatrix
     addu $a1, $s0, $zero
    addiu $a0, $sp, 0x10
    addu $a1, $s0, $zero
    jal MulMatrix0
     addu $a2, $s0, $zero
    lui $a1, %hi(rocket_scale)
    addiu $a1, $a1, %lo(rocket_scale)
    jal ScaleMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addu $a1, $s0, $zero
    sw $v0, 0x44($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x50
    sw $v0, 0x48($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x4C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(rocket_request)
    addiu $a0, $a0, %lo(rocket_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(rocket_packets)
    lw $a3, %lo(rocket_packets)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addiu $a0, $s1, 0x4
    ori $a1, $zero, 0x2000
    lui $at, %hi(rocket_packets)
    sw $v0, %lo(rocket_packets)($at)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $v1, 0x5555
    lhu $v0, 0x2($s1)
    ori $v1, $v1, 0x5556
    sll $v0, $v0, 16
    sra $t0, $v0, 16
    mult $t0, $v1
    lui $t1, %hi(D_801D8574)
    addiu $t1, $t1, %lo(D_801D8574)
    addiu $a0, $t1, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(rocket_packets)
    lw $a3, %lo(rocket_packets)($a3)
    addiu $a1, $a1, 0x70
    sra $v0, $v0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $t0, $t0, $v0
    jal DrawEffectSpriteFrame
     sh $t0, 0x0($t1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(rocket_packets)
    sw $v0, %lo(rocket_packets)($at)
    bne $v1, $zero, .L801B0A18
     nop
    lui $a0, %hi(DrawRocketSmokePuff)
    addiu $a0, $a0, %lo(DrawRocketSmokePuff)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s1)
    addu $v0, $v0, $s2
    sh $v1, 0x4($v0)
    lhu $v1, 0x6($s1)
    nop
    sh $v1, 0x6($v0)
    lhu $a0, 0x8($s1)
    ori $v1, $zero, 0x3
    sh $v1, 0x1A($v0)
    sh $a0, 0x8($v0)
    lhu $v0, 0x4($s1)
    lhu $v1, 0xC($s1)
    lhu $a0, 0xE($s1)
    lhu $a1, 0x10($s1)
    addu $v0, $v0, $v1
    lhu $v1, 0x8($s1)
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s1)
    lhu $v1, 0xE($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s1)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, 0x1E
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0xE($s1)
    ori $v1, $zero, 0x14
    bne $v0, $v1, .L801B0A18
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0A18:
    lw $ra, 0x7C($sp)
    lw $s2, 0x78($sp)
    lw $s1, 0x74($sp)
    lw $s0, 0x70($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @routine m_rocket 801B0D98 DrawRocketExplosion
# WHAT IT DOES: Draws the dome of light that opens where the rocket hits.
# HOW: Three models lie in each other, turn and grow. The points of the first go from one shape to another in 30 frames. For 22 frames 4 clouds of
#      dust start on a growing circle. The point the camera looks at shakes up and down. The light goes down from frame 23 on; the dome ends at 30.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on; drawing tasks more; the camera's target and the first model's
#        points are changed.
.section .text.DrawRocketExplosion, "ax", @progbits
.globl DrawRocketExplosion
DrawRocketExplosion:
    addiu $sp, $sp, -0xB0
    addiu $a0, $sp, 0x50
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0xAC($sp)
    sw $s4, 0xA8($sp)
    sw $s3, 0xA4($sp)
    sw $s2, 0xA0($sp)
    sw $s1, 0x9C($sp)
    sw $s0, 0x98($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    addiu $a1, $sp, 0x10
    sh $zero, 0x54($sp)
    sh $zero, 0x50($sp)
    sll $v0, $v0, 5
    jal RotMatrix
     sh $v0, 0x52($sp)
    addiu $a0, $sp, 0x10
    lh $v1, 0x2($s2)
    addiu $a1, $sp, 0x70
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x1000
    sw $v0, 0x78($sp)
    sw $v0, 0x74($sp)
    jal ScaleMatrix
     sw $v0, 0x70($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s2)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s2)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s2)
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
    lui $s0, %hi(D_801D85A4)
    addiu $s0, $s0, %lo(D_801D85A4)
    addiu $s1, $s0, -0x4
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(rocket_packets)
    lw $a3, %lo(rocket_packets)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(rocket_dome_light)
    lhu $v0, %lo(rocket_dome_light)($v0)
    lui $s3, %hi(rocket_dome_model)
    addiu $s3, $s3, %lo(rocket_dome_model)
    sw $zero, 0x0($s0)
    sw $s3, -0x4($s0)
    sll $v0, $v0, 4
    lui $at, %hi(D_801D85AA)
    sh $v0, %lo(D_801D85AA)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $v0, $zero, 0x28
    sw $v0, 0x0($s0)
    lui $v0, %hi(rocket_dome_shell_model)
    addiu $v0, $v0, %lo(rocket_dome_shell_model)
    lui $at, %hi(rocket_packets)
    sw $a3, %lo(rocket_packets)($at)
    sw $v0, -0x4($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v1, %hi(rocket_dome_light)
    lh $v1, %lo(rocket_dome_light)($v1)
    ori $v0, $zero, 0xA8
    sw $v0, 0x0($s0)
    lui $v0, %hi(rocket_dome_shade_model)
    addiu $v0, $v0, %lo(rocket_dome_shade_model)
    sw $v0, -0x4($s0)
    ori $v0, $zero, 0x1000
    lui $at, %hi(rocket_packets)
    sw $a3, %lo(rocket_packets)($at)
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D85AA)
    sh $v0, %lo(D_801D85AA)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(rocket_packets)
    sw $v0, %lo(rocket_packets)($at)
    andi $v0, $v1, 0xFF
    bne $v0, $zero, .L801B11D8
     nop
    lh $a0, 0x0($s3)
    lui $t4, %hi(rocket_dome_first_shape)
    addiu $t4, $t4, %lo(rocket_dome_first_shape)
    lui $t3, %hi(rocket_dome_last_shape)
    addiu $t3, $t3, %lo(rocket_dome_last_shape)
    bgez $a0, .L801B0F88
     addiu $t2, $s3, 0x4
    addiu $a0, $a0, 0x7
.L801B0F88:
    sra $a0, $a0, 3
    slt $v0, $v0, $a0
    beq $v0, $zero, .L801B1078
     addu $s3, $zero, $zero
    lui $t0, 0x8888
    ori $t0, $t0, 0x8889
    addu $t1, $a0, $zero
.L801B0FA4:
    sll $a2, $s3, 16
    sra $a2, $a2, 13
    addu $a3, $t4, $a2
    addu $a1, $t3, $a2
    lh $v0, 0x0($a1)
    lh $a0, 0x0($a3)
    lh $v1, 0x2($s2)
    subu $v0, $v0, $a0
    mult $v0, $v1
    mflo $v1
    mult $v1, $t0
    addu $a2, $t2, $a2
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    sh $a0, 0x0($a2)
    lh $v0, 0x2($a1)
    lh $a0, 0x2($a3)
    lh $v1, 0x2($s2)
    subu $v0, $v0, $a0
    mult $v0, $v1
    mflo $v1
    mult $v1, $t0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    sh $a0, 0x2($a2)
    lh $v0, 0x4($a1)
    lh $a1, 0x4($a3)
    lh $v1, 0x2($s2)
    subu $v0, $v0, $a1
    mult $v0, $v1
    mflo $a0
    mult $a0, $t0
    addiu $v1, $s3, 0x1
    addu $s3, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slt $v1, $v1, $t1
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 4
    sra $a0, $a0, 31
    subu $v0, $v0, $a0
    addu $a1, $a1, $v0
    bne $v1, $zero, .L801B0FA4
     sh $a1, 0x4($a2)
.L801B1078:
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0x16
    beq $v0, $zero, .L801B1148
     sll $v0, $v1, 2
    addu $s3, $zero, $zero
    addu $v0, $v0, $v1
    sll $v0, $v0, 20
    sra $s4, $v0, 16
.L801B109C:
    jal func_80042BE0
     nop
    bgez $v0, .L801B10B0
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B10B0:
    lui $a0, %hi(DrawRocketBlackSmoke)
    addiu $a0, $a0, %lo(DrawRocketBlackSmoke)
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    jal StartDrawTask
     subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    sll $s1, $v0, 5
    lui $v0, %hi(drawTasks)
    addiu $v0, $v0, %lo(drawTasks)
    jal rcos
     addu $s1, $s1, $v0
    mult $v0, $s4
    addu $a0, $s0, $zero
    lhu $v1, 0x4($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rsin
     sh $v1, 0x4($s1)
    mult $v0, $s4
    addiu $v1, $s3, 0x1
    addu $s3, $v1, $zero
    lhu $a0, 0x8($s2)
    addiu $v0, $zero, -0x96
    sh $v0, 0x6($s1)
    ori $v0, $zero, 0x2
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x4
    sh $v0, 0x1A($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $a0, $a0, $v0
    bne $v1, $zero, .L801B109C
     sh $a0, 0x8($s1)
.L801B1148:
    lui $a1, %hi(D_801035E6)
    addiu $a1, $a1, %lo(D_801035E6)
    lhu $a0, 0x0($a1)
    lhu $v0, 0x2($s2)
    addiu $a0, $a0, -0x8
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    sll $v1, $v1, 16
    sra $v1, $v1, 12
    addu $a0, $a0, $v1
    sh $a0, 0x0($a1)
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x17
    bne $v0, $zero, .L801B11B4
     ori $v1, $zero, 0x1E
    lui $v0, %hi(rocket_dome_light)
    lhu $v0, %lo(rocket_dome_light)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(rocket_dome_light)
    sh $v0, %lo(rocket_dome_light)($at)
.L801B11B4:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B11D8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B11D8:
    lw $ra, 0xAC($sp)
    lw $s4, 0xA8($sp)
    lw $s3, 0xA4($sp)
    lw $s2, 0xA0($sp)
    lw $s1, 0x9C($sp)
    lw $s0, 0x98($sp)
    addiu $sp, $sp, 0xB0
    jr $ra
     nop

# @routine m_rocket 801B11FC RunRocketEffect
# WHAT IT DOES: Runs the rocket attack on one target frame by frame.
# HOW: For 10 frames smoke spreads from the muzzle, and in frame 5 two rows of smoke go to the sides. Frame 10 starts the rocket. Frame 30 opens the
#      dome with a ring, throws up 20 fragments and makes the stage dark red, with a sound. Frame 50 tells the battle of the hit. The task ends at 60
#      and the stage gets light again.
# Entry: nothing; the running task has the place the rocket leaves from, and the target's middle where others have their step.
# Exit: nothing.
.section .text.RunRocketEffect, "ax", @progbits
.globl RunRocketEffect
RunRocketEffect:
    addiu $sp, $sp, -0x60
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B16A0
     addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L801B1338
     nop
    addu $s3, $zero, $zero
.L801B1254:
    lui $a0, %hi(DrawRocketSmokePuff)
    addiu $a0, $a0, %lo(DrawRocketSmokePuff)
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
    jal func_80042BE0
     sh $v0, 0x8($s1)
    bgez $v0, .L801B12A0
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B12A0:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    srl $v1, $v1, 8
    jal rsin
     sh $v1, 0xC($s1)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    srl $v1, $v1, 8
    jal func_80042BE0
     sh $v1, 0x10($s1)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    subu $v0, $zero, $v0
    mult $v0, $v1
    addiu $a1, $s3, 0x1
    addu $s3, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x4
    sh $zero, 0x1A($s1)
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    bne $a1, $zero, .L801B1254
     sh $v0, 0xE($s1)
.L801B1338:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x5
    bne $v1, $v0, .L801B1474
     ori $v0, $zero, 0xA
    addu $s3, $zero, $zero
    lh $v1, 0xC($s2)
    lh $a0, 0x4($s2)
    lh $v0, 0x10($s2)
    lh $a1, 0x8($s2)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    sll $v0, $v0, 16
    sra $s4, $v0, 16
.L801B1370:
    lui $a0, %hi(RunRocketSideSmoke)
    addiu $a0, $a0, %lo(RunRocketSideSmoke)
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
    sll $v0, $s3, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $s0, $v1, 4
    subu $s0, $s0, $v1
    sll $s0, $s0, 3
    addiu $s0, $s0, -0x12C
    addu $s0, $s4, $s0
    lhu $v0, 0x8($s2)
    addu $a0, $s0, $zero
    jal rsin
     sh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    srl $v0, $v0, 11
    jal rcos
     sh $v0, 0xC($s1)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    srl $v0, $v0, 11
    jal func_80042BE0
     sh $v0, 0x10($s1)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    subu $v0, $zero, $v0
    mult $v0, $v1
    addiu $a1, $s3, 0x1
    addu $s3, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x2
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0xC8
    bne $a1, $zero, .L801B1370
     sh $v0, 0xE($s1)
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0xA
.L801B1474:
    bne $v1, $v0, .L801B1514
     nop
    lui $a0, %hi(DrawRocket)
    addiu $a0, $a0, %lo(DrawRocket)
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
    lui $a0, 0x6666
    sh $v0, 0x8($s1)
    lh $v1, 0xC($s2)
    lh $v0, 0x4($s2)
    ori $a0, $a0, 0x6667
    subu $v1, $v1, $v0
    mult $v1, $a0
    addiu $v0, $zero, -0x12C
    sra $v1, $v1, 31
    sh $v0, 0xE($s1)
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0xC($s1)
    lh $v1, 0x10($s2)
    lh $v0, 0x8($s2)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0x10($s1)
.L801B1514:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x32
    bne $v1, $v0, .L801B1538
     ori $v0, $zero, 0x1E
    lh $a0, 0x1C($s2)
    jal ShowTargetHit
     nop
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x1E
.L801B1538:
    bne $v1, $v0, .L801B1670
     nop
    lui $a0, %hi(DrawRocketExplosion)
    addiu $a0, $a0, %lo(DrawRocketExplosion)
    jal StartEffectTask
     addu $s3, $zero, $zero
    sll $v0, $v0, 5
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    lhu $v1, 0xC($s2)
    addu $s1, $v0, $s0
    sh $zero, 0x6($s1)
    sh $v1, 0x4($s1)
    lhu $v0, 0x10($s2)
    lui $a0, %hi(DrawRocketRing)
    addiu $a0, $a0, %lo(DrawRocketRing)
    jal StartEffectTask
     sh $v0, 0x8($s1)
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    lhu $v1, 0xC($s2)
    addiu $v0, $zero, -0x12C
    sh $v0, 0x6($s1)
    sh $v1, 0x4($s1)
    lhu $v0, 0x10($s2)
    nop
    sh $v0, 0x8($s1)
.L801B15A4:
    lui $a0, %hi(DrawRocketFragment)
    addiu $a0, $a0, %lo(DrawRocketFragment)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    addiu $a0, $zero, -0xFA
    lhu $v0, 0xC($s2)
    ori $a1, $zero, 0x64
    sh $v0, 0x4($s1)
    lhu $v0, 0x10($s2)
    addiu $a2, $s1, 0xC
    sh $zero, 0x6($s1)
    jal RandomPointOnSphere
     sh $v0, 0x8($s1)
    jal func_80042BE0
     nop
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    addiu $a1, $s3, 0x1
    addu $s3, $a1, $zero
    sra $a0, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x14
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    subu $v0, $v0, $a0
    bne $a1, $zero, .L801B15A4
     sh $v0, 0x1A($s1)
    ori $a0, $zero, 0x1000
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    ori $a0, $zero, 0x176
    ori $v0, $zero, 0x20
    lui $at, %hi(stage_colour_red)
    sb $v0, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lh $a1, 0x1C($s2)
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
.L801B1670:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x3C
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B16A0
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B16A0:
    lw $ra, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_rocket 801B16C4 StartRocketOnTarget
# WHAT IT DOES: Starts the rocket at one target.
# HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number.
# Entry: the target's number, the attacker's number. Exit: nothing.
.section .text.StartRocketOnTarget, "ax", @progbits
.globl StartRocketOnTarget
StartRocketOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunRocketEffect)
    addiu $a0, $a0, %lo(RunRocketEffect)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    addu $a0, $s0, $zero
    sll $a1, $a0, 1
    addu $a1, $a1, $a0
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(D_80151D14)
    addiu $at, $at, %lo(D_80151D14)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s1, $zero
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0xC
    sh $s1, 0x1C($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
