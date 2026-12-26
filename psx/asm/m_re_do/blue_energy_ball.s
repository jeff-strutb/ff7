# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_re_do 801B0DAC DrawBlueEnergyChargeLight
# WHAT IT DOES: Draws the light where the power gathers.
# HOW: Its size swells and sinks with half a sine wave; it flickers between two pictures and lies 500 nearer than its place. Ends after 40 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawBlueEnergyChargeLight, "ax", @progbits
.globl DrawBlueEnergyChargeLight
DrawBlueEnergyChargeLight:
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
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $v0, $a0, 4
    jal rsin
     addu $a0, $a0, $v0
    addiu $a0, $s0, 0x4
    sll $v0, $v0, 11
    sra $v0, $v0, 16
    sll $v0, $v0, 7
    addiu $v0, $v0, 0x1000
    sll $v0, $v0, 16
    sra $a1, $v0, 16
    jal PlaceScaledBillboard
     addiu $a2, $zero, -0x1F4
    lui $t0, %hi(D_801D56B0)
    addiu $t0, $t0, %lo(D_801D56B0)
    addiu $a0, $t0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x2($s0)
    lui $a3, %hi(blue_energy_packets)
    lw $a3, %lo(blue_energy_packets)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    jal DrawEffectSpriteFrame
     sh $v1, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(blue_energy_packets)
    sw $v0, %lo(blue_energy_packets)($at)
    bne $v1, $zero, .L801B0E98
     ori $v1, $zero, 0x28
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0E98
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0E98:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_re_do 801B1590 RunBlueEnergyBallEffect
# WHAT IT DOES: Runs the ball of blue energy frame by frame.
# HOW: Frame 4 finds the way from the attacker to the targets and gathers power with a flash and a light. Frame 20 fires: beam, ball and a glow over
#      the screen; after it the camera jumps up and down. In frames 37 to 43 an explosion a frame flies off in a random direction at every target.
#      All targets are hit in frame 40. The stage gets light from frame 54 on; the task ends after 70.
# Entry: nothing; the running task holds the attacker in otherActor. Exit: the matrix of the ball's way; place and step of the ball in the task.
.section .text.RunBlueEnergyBallEffect, "ax", @progbits
.globl RunBlueEnergyBallEffect
RunBlueEnergyBallEffect:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x60
    sw $s3, 0x54($sp)
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    sw $ra, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1A30
     addu $s2, $v0, $s3
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L801B1744
     nop
    lh $a0, 0x1E($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151917)
    addiu $at, $at, %lo(D_80151917)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s2, 0x4
    lui $v0, %hi(blue_energy_middle)
    lhu $v0, %lo(blue_energy_middle)($v0)
    lhu $v1, 0x4($s2)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lui $v0, %hi(D_801D5732)
    lhu $v0, %lo(D_801D5732)($v0)
    lhu $v1, 0x6($s2)
    addiu $a0, $sp, 0x10
    subu $v0, $v0, $v1
    sh $v0, 0x12($sp)
    lui $v0, %hi(D_801D5734)
    lhu $v0, %lo(D_801D5734)($v0)
    lhu $v1, 0x8($s2)
    lui $a1, %hi(blue_energy_ball_matrix)
    addiu $a1, $a1, %lo(blue_energy_ball_matrix)
    subu $v0, $v0, $v1
    jal BuildDirectionMatrix
     sh $v0, 0x14($sp)
    addiu $a0, $sp, 0x10
    jal func_8003A0B8
     addu $a1, $a0, $zero
    lh $v0, 0x10($sp)
    nop
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sra $v0, $v0, 9
    sh $v0, 0xC($s2)
    lh $v0, 0x12($sp)
    nop
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sra $v0, $v0, 9
    sh $v0, 0xE($s2)
    lh $v0, 0x14($sp)
    lui $a0, %hi(DrawBlueEnergyChargeRing)
    addiu $a0, $a0, %lo(DrawBlueEnergyChargeRing)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sra $v0, $v0, 9
    jal StartEffectTask
     sh $v0, 0x10($s2)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s0, $v0, $s3
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s2)
    lui $a0, %hi(DrawBlueEnergyChargeLight)
    addiu $a0, $a0, %lo(DrawBlueEnergyChargeLight)
    jal StartEffectTask
     sh $v0, 0x8($s0)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s0, $v0, $s3
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s2)
    ori $a0, $zero, 0x174
    sh $v0, 0x8($s0)
    lh $a1, 0x1E($s2)
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
.L801B1744:
    lh $s1, 0x2($s2)
    ori $v0, $zero, 0x14
    bne $s1, $v0, .L801B180C
     nop
    lui $a0, %hi(DrawBlueEnergyShockWave)
    addiu $a0, $a0, %lo(DrawBlueEnergyShockWave)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s0, $v0, $s3
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s2)
    lui $a0, %hi(DrawBlueEnergyBall)
    addiu $a0, $a0, %lo(DrawBlueEnergyBall)
    jal StartEffectTask
     sh $v0, 0x8($s0)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s0, $v0, $s3
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($s0)
    lhu $v0, 0xC($s2)
    nop
    sh $v0, 0xC($s0)
    lhu $v0, 0xE($s2)
    nop
    sh $v0, 0xE($s0)
    lhu $v0, 0x10($s2)
    ori $a0, $zero, 0x164
    sh $v0, 0x10($s0)
    lh $a1, 0x1E($s2)
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lh $v0, 0x2($s2)
    nop
    bne $v0, $s1, .L801B180C
     nop
    lui $a0, %hi(RunBlueEnergyScreen)
    addiu $a0, $a0, %lo(RunBlueEnergyScreen)
    jal StartEffectTask
     nop
.L801B180C:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x36
    bne $v1, $v0, .L801B1824
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0x10
.L801B1824:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x25
    sltiu $v0, $v0, 0x7
    beq $v0, $zero, .L801B1968
     nop
    addu $s3, $zero, $zero
    addiu $s4, $sp, 0x20
.L801B1844:
    lui $v1, %hi(blue_energy_targets)
    lh $v1, %lo(blue_energy_targets)($v1)
    sll $v0, $s3, 16
    sra $s1, $v0, 16
    srav $v1, $v1, $s1
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B1950
     addiu $v0, $s3, 0x1
    lui $a0, %hi(DrawBlueEnergyExplosion)
    addiu $a0, $a0, %lo(DrawBlueEnergyExplosion)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    addu $s0, $v0, $v1
    addu $a0, $s1, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    ori $v0, $zero, 0x50
    sh $v0, 0x12($sp)
    sh $zero, 0x14($sp)
    jal func_80042DA8
     sh $zero, 0x10($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B18E4
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B18E4:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0x18($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1904
     addiu $a0, $sp, 0x18
    addiu $v0, $v1, 0xFFF
.L801B1904:
    addu $a1, $s4, $zero
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x1C($sp)
    jal RotMatrixYXZ
     sh $zero, 0x1A($sp)
    addu $a0, $s4, $zero
    sw $zero, 0x3C($sp)
    sw $zero, 0x38($sp)
    jal SetRotMatrix
     sw $zero, 0x34($sp)
    jal SetTransMatrix
     addu $a0, $s4, $zero
    addiu $a0, $sp, 0x10
    addiu $a1, $s0, 0xC
    jal RotTransSV
     addiu $a2, $sp, 0x40
    addiu $v0, $s3, 0x1
.L801B1950:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B1844
     nop
.L801B1968:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x28
    bne $v1, $v0, .L801B19C0
     nop
    addu $s3, $zero, $zero
.L801B197C:
    lui $v1, %hi(blue_energy_targets)
    lh $v1, %lo(blue_energy_targets)($v1)
    sll $v0, $s3, 16
    sra $a0, $v0, 16
    srav $v1, $v1, $a0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B19A8
     addiu $v0, $s3, 0x1
    jal ShowTargetHit
     nop
    addiu $v0, $s3, 0x1
.L801B19A8:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B197C
     nop
.L801B19C0:
    lhu $v0, 0x2($s2)
    nop
    sll $a2, $v0, 16
    sra $a1, $a2, 16
    slti $v0, $a1, 0x15
    bne $v0, $zero, .L801B1A0C
     srl $v0, $a2, 31
    lui $a0, %hi(D_801031EA)
    addiu $a0, $a0, %lo(D_801031EA)
    addu $v0, $a1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v0, $a1, $v0
    sll $v0, $v0, 16
    lhu $v1, 0x0($a0)
    sra $v0, $v0, 11
    addiu $v1, $v1, 0x10
    subu $v1, $v1, $v0
    sh $v1, 0x0($a0)
.L801B1A0C:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x46
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1A30
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B1A30:
    lw $ra, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_re_do 801B1A54 StartBlueEnergyBallTask
# WHAT IT DOES: Starts the ball of blue energy.
# HOW: Starts the task that changes the packet buffer and the one that runs the effect, finds the middle of the targets, loads the textures and makes
#      the stage dark.
# Entry: targets, attacker. Exit: the targets, their middle and the stage's colour.
.section .text.StartBlueEnergyBallTask, "ax", @progbits
.globl StartBlueEnergyBallTask
StartBlueEnergyBallTask:
    addiu $sp, $sp, -0x38
    sw $s0, 0x28($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x2C($sp)
    lui $a0, %hi(BlueEnergyPacketBufferTask)
    addiu $a0, $a0, %lo(BlueEnergyPacketBufferTask)
    sw $ra, 0x30($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(RunBlueEnergyBallEffect)
    addiu $a0, $a0, %lo(RunBlueEnergyBallEffect)
    lui $at, %hi(blue_energy_targets)
    sh $s0, %lo(blue_energy_targets)($at)
    jal StartEffectTask
     sll $s0, $s0, 16
    lui $a1, %hi(blue_energy_middle)
    addiu $a1, $a1, %lo(blue_energy_middle)
    sll $v0, $v0, 5
    lui $at, %hi(D_80162996)
    addiu $at, $at, %lo(D_80162996)
    addu $at, $at, $v0
    sh $s1, 0x0($at)
    jal GetTargetsAimCentre
     sra $a0, $s0, 16
    lui $a0, %hi(blue_energy_textures)
    addiu $a0, $a0, %lo(blue_energy_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    ori $a0, $zero, 0x1000
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0x10
    lw $ra, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
