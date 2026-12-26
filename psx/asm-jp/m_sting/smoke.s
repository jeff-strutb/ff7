# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sting 801B34BC DrawRubyTentacleSmoke
# WHAT IT DOES: Draws one puff of smoke.
# HOW: A sprite that faces the camera, moved 1000 along the line of sight.
# Entry: the place, which picture, the size. Exit: the packet pointer moves on.
.section .text.DrawRubyTentacleSmoke, "ax", @progbits
.globl DrawRubyTentacleSmoke
DrawRubyTentacleSmoke:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    sll $a1, $a2, 16
    sra $a1, $a1, 16
    sw $ra, 0x14($sp)
    jal PlaceRubyTentacleSprite
     addiu $a2, $zero, -0x3E8
    lui $v0, %hi(D_801CC7BC)
    addiu $v0, $v0, %lo(D_801CC7BC)
    addiu $a0, $v0, -0x8
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    ori $a2, $zero, 0xC
    sh $s0, 0x0($v0)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_sting 801B3524 DrawRubyTentacleSmokeTask
# WHAT IT DOES: Shows one puff of smoke.
# HOW: One picture for each frame, until there are no more.
# Entry: nothing; the running task holds the place and the size in step.vx. Exit: the packet pointer moves on.
.section .text.DrawRubyTentacleSmokeTask, "ax", @progbits
.globl DrawRubyTentacleSmokeTask
DrawRubyTentacleSmokeTask:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x2($s0)
    lh $a2, 0xC($s0)
    jal DrawRubyTentacleSmoke
     addiu $a0, $s0, 0x4
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B359C
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801CC54C)
    lbu $v1, %lo(D_801CC54C)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B359C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B359C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_sting 801B35F0 SmokeRubyTentacleGround
# WHAT IT DOES: Lets smoke come up where the ground is bulging.
# HOW: Three puffs for each call. Each looks from a random point of the ground's mesh on for the next one whose way to the new shape goes
#      down, and starts there. The puffs go to the two halves of the ground by turns.
# Entry: nothing. Exit: the amount of smoke that is left over is kept for the next call.
.section .text.SmokeRubyTentacleGround, "ax", @progbits
.globl SmokeRubyTentacleGround
SmokeRubyTentacleGround:
    addiu $sp, $sp, -0x58
    lui $a0, %hi(ruby_tentacle_smoke_ground_turn)
    addiu $a0, $a0, %lo(ruby_tentacle_smoke_ground_turn)
    addiu $a1, $sp, 0x10
    sw $ra, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    jal RotMatrix
     sw $s0, 0x48($sp)
    lui $a1, %hi(ruby_tentacle_smoke_ground_scale)
    addiu $a1, $a1, %lo(ruby_tentacle_smoke_ground_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
    addiu $a0, $sp, 0x10
    ori $v0, $zero, 0x3E8
    sw $v0, 0x24($sp)
    sw $zero, 0x28($sp)
    jal SetRotMatrix
     sw $zero, 0x2C($sp)
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $v0, %hi(ruby_tentacle_ground_smoke)
    lw $v0, %lo(ruby_tentacle_ground_smoke)($v0)
    lui $s2, %hi(D_801C4980)
    addiu $s2, $s2, %lo(D_801C4980)
    addiu $v0, $v0, 0x300
    lui $at, %hi(ruby_tentacle_ground_smoke)
    sw $v0, %lo(ruby_tentacle_ground_smoke)($at)
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L801B37DC
     lui $s1, 0x300C
    ori $s1, $s1, 0x301
.L801B3670:
    jal func_80042BE0
     nop
    mult $v0, $s1
    addu $a3, $zero, $zero
    sra $a0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 6
    subu $a2, $v1, $a0
    sll $v1, $a2, 2
    addu $v1, $v1, $a2
    sll $a0, $v1, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a2
    subu $a2, $v0, $v1
    addu $a1, $a2, $a3
.L801B36B0:
    mult $a1, $s1
    sra $v0, $a1, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v0
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v1, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    subu $a1, $a1, $v0
    sll $s0, $a1, 3
    lui $at, %hi(D_801CC94A)
    addu $at, $at, $s0
    lh $v0, %lo(D_801CC94A)($at)
    nop
    blez $v0, .L801B37AC
     addiu $a3, $a3, 0x1
    lui $a0, %hi(DrawRubyTentacleSmokeTask)
    addiu $a0, $a0, %lo(DrawRubyTentacleSmokeTask)
    jal StartEffectTask
     nop
    addu $a0, $s2, $s0
    addiu $a1, $sp, 0x30
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    jal RotTrans
     addiu $a2, $sp, 0x40
    lhu $v0, 0x30($sp)
    lui $v1, %hi(ruby_tentacle_ground_smoke_side)
    lw $v1, %lo(ruby_tentacle_ground_smoke_side)($v1)
    sh $v0, 0x4($s0)
    lhu $v0, 0x34($sp)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x38($sp)
    beq $v1, $zero, .L801B3764
     sh $v0, 0x8($s0)
    lhu $v0, 0x4($s0)
    nop
    subu $v0, $zero, $v0
    sh $v0, 0x4($s0)
.L801B3764:
    lui $v0, %hi(ruby_tentacle_ground_smoke_side)
    lw $v0, %lo(ruby_tentacle_ground_smoke_side)($v0)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(ruby_tentacle_ground_smoke_side)
    sw $v0, %lo(ruby_tentacle_ground_smoke_side)($at)
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B3798
     sra $v0, $v0, 11
    addiu $v0, $v1, 0x7FF
    sra $v0, $v0, 11
.L801B3798:
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x1800
    j .L801B37B8
     sh $v0, 0xC($s0)
.L801B37AC:
    slti $v0, $a3, 0x155
    bne $v0, $zero, .L801B36B0
     addu $a1, $a2, $a3
.L801B37B8:
    lui $v0, %hi(ruby_tentacle_ground_smoke)
    lw $v0, %lo(ruby_tentacle_ground_smoke)($v0)
    nop
    addiu $v0, $v0, -0x100
    lui $at, %hi(ruby_tentacle_ground_smoke)
    sw $v0, %lo(ruby_tentacle_ground_smoke)($at)
    slti $v0, $v0, 0x100
    beq $v0, $zero, .L801B3670
     nop
.L801B37DC:
    lw $ra, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_sting 801B3BEC SmokeRoundRubyTentacle
# WHAT IT DOES: Lets smoke come up round a tentacle.
# HOW: Each puff starts on the ground at a random angle, 300 to 799 from the middle.
# Entry: the middle, the amount of smoke. Exit: the amount that is left over.
.section .text.SmokeRoundRubyTentacle, "ax", @progbits
.globl SmokeRoundRubyTentacle
SmokeRoundRubyTentacle:
    addiu $sp, $sp, -0x28
    sw $s4, 0x20($sp)
    addu $s4, $a0, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $a1, $zero
    slti $v0, $s3, 0x100
    sw $ra, 0x24($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B3CF8
     sw $s0, 0x10($sp)
.L801B3C18:
    jal func_80042BE0
     nop
    jal func_80042BE0
     andi $s1, $v0, 0xFFF
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    addu $s0, $v0, $zero
    mult $s0, $v1
    lui $a0, %hi(DrawRubyTentacleSmokeTask)
    addiu $a0, $a0, %lo(DrawRubyTentacleSmokeTask)
    sra $v0, $s0, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $v0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $s0, $s0, $v0
    jal StartEffectTask
     addiu $s0, $s0, 0x12C
    addu $a0, $s1, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal rsin
     addu $s2, $v0, $v1
    mult $v0, $s0
    lhu $v1, 0x0($s4)
    addu $a0, $s1, $zero
    sh $zero, 0x6($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rcos
     sh $v1, 0x4($s2)
    mult $v0, $s0
    lhu $v1, 0x4($s4)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal func_80042BE0
     sh $v1, 0x8($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B3CD8
     addiu $s3, $s3, -0x100
    addiu $v0, $v1, 0x7FF
.L801B3CD8:
    sra $v0, $v0, 11
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x1800
    sh $v0, 0xC($s2)
    slti $v0, $s3, 0x100
    beq $v0, $zero, .L801B3C18
     nop
.L801B3CF8:
    addu $v0, $s3, $zero
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_sting 801B4128 SmokeRubyTentacleRiseTask
# WHAT IT DOES: Lets smoke come up at a place before a tentacle rises there.
# HOW: Two puffs a frame on the ground at random angles, 500 to 999 from the middle. It ends after 10 frames.
# Entry: nothing; the running task holds the middle. Exit: nothing.
.section .text.SmokeRubyTentacleRiseTask, "ax", @progbits
.globl SmokeRubyTentacleRiseTask
SmokeRubyTentacleRiseTask:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B42A4
     addu $s3, $v0, $v1
    lui $v0, %hi(ruby_tentacle_smoke_before_rise)
    lw $v0, %lo(ruby_tentacle_smoke_before_rise)($v0)
    nop
    addiu $v0, $v0, 0x200
    lui $at, %hi(ruby_tentacle_smoke_before_rise)
    sw $v0, %lo(ruby_tentacle_smoke_before_rise)($at)
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L801B427C
     nop
.L801B4188:
    jal func_80042BE0
     nop
    jal func_80042BE0
     andi $s1, $v0, 0xFFF
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    addu $s0, $v0, $zero
    mult $s0, $v1
    lui $a0, %hi(DrawRubyTentacleSmokeTask)
    addiu $a0, $a0, %lo(DrawRubyTentacleSmokeTask)
    sra $v0, $s0, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $v0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $s0, $s0, $v0
    jal StartEffectTask
     addiu $s0, $s0, 0x1F4
    addu $a0, $s1, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal rsin
     addu $s2, $v0, $v1
    mult $v0, $s0
    lhu $v1, 0x4($s3)
    addu $a0, $s1, $zero
    sh $zero, 0x6($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rcos
     sh $v1, 0x4($s2)
    mult $v0, $s0
    lhu $v1, 0x8($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal func_80042BE0
     sh $v1, 0x8($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B424C
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B424C:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    lui $v1, %hi(ruby_tentacle_smoke_before_rise)
    lw $v1, %lo(ruby_tentacle_smoke_before_rise)($v1)
    addiu $v0, $v0, 0x1800
    sh $v0, 0xC($s2)
    addiu $v1, $v1, -0x100
    lui $at, %hi(ruby_tentacle_smoke_before_rise)
    sw $v1, %lo(ruby_tentacle_smoke_before_rise)($at)
    slti $v1, $v1, 0x100
    beq $v1, $zero, .L801B4188
     nop
.L801B427C:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B42A4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B42A4:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_sting 801B42C4 SmokeRubyTentacleSinkTask
# WHAT IT DOES: Lets smoke come up at a place while a tentacle goes back there.
# HOW: The same as the smoke before the rise, but one puff a frame and for 40 frames.
# Entry: nothing; the running task holds the middle. Exit: nothing.
.section .text.SmokeRubyTentacleSinkTask, "ax", @progbits
.globl SmokeRubyTentacleSinkTask
SmokeRubyTentacleSinkTask:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B4440
     addu $s3, $v0, $v1
    lui $v0, %hi(ruby_tentacle_smoke_at_sink)
    lw $v0, %lo(ruby_tentacle_smoke_at_sink)($v0)
    nop
    addiu $v0, $v0, 0x100
    lui $at, %hi(ruby_tentacle_smoke_at_sink)
    sw $v0, %lo(ruby_tentacle_smoke_at_sink)($at)
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L801B4418
     nop
.L801B4324:
    jal func_80042BE0
     nop
    jal func_80042BE0
     andi $s1, $v0, 0xFFF
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    addu $s0, $v0, $zero
    mult $s0, $v1
    lui $a0, %hi(DrawRubyTentacleSmokeTask)
    addiu $a0, $a0, %lo(DrawRubyTentacleSmokeTask)
    sra $v0, $s0, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $v0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $s0, $s0, $v0
    jal StartEffectTask
     addiu $s0, $s0, 0x1F4
    addu $a0, $s1, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal rsin
     addu $s2, $v0, $v1
    mult $v0, $s0
    lhu $v1, 0x4($s3)
    addu $a0, $s1, $zero
    sh $zero, 0x6($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rcos
     sh $v1, 0x4($s2)
    mult $v0, $s0
    lhu $v1, 0x8($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal func_80042BE0
     sh $v1, 0x8($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B43E8
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B43E8:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    lui $v1, %hi(ruby_tentacle_smoke_at_sink)
    lw $v1, %lo(ruby_tentacle_smoke_at_sink)($v1)
    addiu $v0, $v0, 0x1800
    sh $v0, 0xC($s2)
    addiu $v1, $v1, -0x100
    lui $at, %hi(ruby_tentacle_smoke_at_sink)
    sw $v1, %lo(ruby_tentacle_smoke_at_sink)($at)
    slti $v1, $v1, 0x100
    beq $v1, $zero, .L801B4324
     nop
.L801B4418:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x28
    bne $v0, $zero, .L801B4440
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B4440:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
