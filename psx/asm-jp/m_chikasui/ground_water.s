# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_chikasui 801B008C NewGroundWaterDrop
# WHAT IT DOES: Finds a free place for a drop and marks it as used.
# HOW: Goes through the table from the front.
# Entry: nothing. Exit: the drop, not fading yet, or NULL when all are used.
.section .text.NewGroundWaterDrop, "ax", @progbits
.globl NewGroundWaterDrop
NewGroundWaterDrop:
    addu $a0, $zero, $zero
    ori $a2, $zero, 0x1
    lui $a1, %hi(ground_water_drops)
    addiu $a1, $a1, %lo(ground_water_drops)
    sll $v0, $a0, 16
.L801B00A0:
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $at, %hi(ground_water_drops)
    addiu $at, $at, %lo(ground_water_drops)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L801B00F4
     addiu $v0, $a0, 0x1
    lui $at, %hi(ground_water_drops)
    addiu $at, $at, %lo(ground_water_drops)
    addu $at, $at, $v1
    sh $a2, 0x0($at)
    lui $at, %hi(D_801C8CCE)
    addiu $at, $at, %lo(D_801C8CCE)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    j .L801B0110
     addu $v0, $v1, $a1
.L801B00F4:
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x12C
    bne $v0, $zero, .L801B00A0
     sll $v0, $a0, 16
    addu $v0, $zero, $zero
.L801B0110:
    jr $ra
     nop

# @routine m_chikasui 801B0118 RunGroundWaterFountain
# WHAT IT DOES: Draws and moves the drops of the fountain and starts new ones.
# HOW: In the first 60 frames new drops start, thirteen in a frame and then fewer. Each begins at a random place within a circle round the
#      attacker's part and gets a random step to the side; its step up gets weaker with time and swings a little. A drop
#      falls faster in every frame. When it stops rising it begins to fade, and is gone 16 frames later. After the last
#      one the task ends.
# Entry: nothing; the running task holds the frame. Exit: the packet pointer moves on.
.section .text.RunGroundWaterFountain, "ax", @progbits
.globl RunGroundWaterFountain
RunGroundWaterFountain:
    addiu $sp, $sp, -0x38
    sw $s3, 0x24($sp)
    addu $s3, $zero, $zero
    sw $s0, 0x18($sp)
    lui $s0, %hi(D_801B0CB8)
    addiu $s0, $s0, %lo(D_801B0CB8)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    sll $v1, $s3, 16
.L801B0164:
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a1, $v0, 3
    lui $at, %hi(ground_water_drops)
    addiu $at, $at, %lo(ground_water_drops)
    addu $at, $at, $a1
    lh $v1, 0x0($at)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801B0208
     addiu $v0, $s3, 0x1
    lui $a0, %hi(D_801C8CD4)
    addiu $a0, $a0, %lo(D_801C8CD4)
    addu $a0, $a1, $a0
    lui $at, %hi(D_801C8CCE)
    addiu $at, $at, %lo(D_801C8CCE)
    addu $at, $at, $a1
    lh $v1, 0x0($at)
    addiu $v0, $zero, -0x80
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    sb $v0, 0x2($s0)
    sb $v0, 0x1($s0)
    sb $v0, 0x0($s0)
    lui $at, %hi(D_801C8CD0)
    addiu $at, $at, %lo(D_801C8CD0)
    addu $at, $at, $a1
    lh $a1, 0x0($at)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    addiu $a0, $s0, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(ground_water_packet)
    lw $a3, %lo(ground_water_packet)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(ground_water_packet)
    sw $v0, %lo(ground_water_packet)($at)
    addiu $v0, $s3, 0x1
.L801B0208:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x12C
    bne $v0, $zero, .L801B0164
     sll $v1, $s3, 16
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    andi $a1, $v0, 0xFF
    bne $a1, $zero, .L801B0580
     nop
    lh $a0, 0x2($s4)
    nop
    slti $v0, $a0, 0x3C
    beq $v0, $zero, .L801B0480
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    ori $v1, $zero, 0x3C
    subu $v1, $v1, $a0
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1
    slt $v0, $a1, $v0
    beq $v0, $zero, .L801B0480
     addu $s3, $zero, $zero
    lui $s5, 0x51EB
    ori $s5, $s5, 0x851F
    lui $s6, %hi(ground_water_place)
    addiu $s6, $s6, %lo(ground_water_place)
.L801B028C:
    jal NewGroundWaterDrop
     nop
    addu $s2, $v0, $zero
    beq $s2, $zero, .L801B043C
     lui $v1, 0x6666
    jal func_80042BE0
     nop
    bgez $v0, .L801B02B4
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B02B4:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    jal func_80042BE0
     subu $s0, $v0, $s0
    addu $s1, $v0, $zero
    mult $s1, $s5
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    sra $v0, $s1, 31
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    jal rcos
     subu $s1, $s1, $v0
    sll $s1, $s1, 16
    sra $s1, $s1, 16
    mult $v0, $s1
    addu $a0, $s0, $zero
    lhu $v1, 0x0($s6)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rsin
     sh $v1, 0x8($s2)
    mult $v0, $s1
    lhu $v1, 0x4($s6)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0xC($s2)
    lhu $v0, 0x2($s6)
    jal func_80042BE0
     sh $v0, 0xA($s2)
    bgez $v0, .L801B035C
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B035C:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    jal func_80042BE0
     subu $s0, $v0, $s0
    addu $s1, $v0, $zero
    mult $s1, $s5
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    sra $v0, $s1, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    jal rcos
     subu $s1, $s1, $v0
    sll $s1, $s1, 16
    sra $s1, $s1, 16
    mult $v0, $s1
    addu $a0, $s0, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal rsin
     sh $v0, 0x10($s2)
    mult $v0, $s1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x14($s2)
    lh $a0, 0x2($s4)
    jal rsin
     sll $a0, $a0, 10
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lh $v0, 0x2($s4)
    sra $v1, $v1, 12
    sll $v0, $v0, 1
    addiu $v0, $v0, -0x15E
    addu $v1, $v1, $v0
    jal func_80042BE0
     sh $v1, 0x12($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0424
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L801B0424:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    sll $v0, $v0, 9
    addiu $v0, $v0, 0x800
    sh $v0, 0x4($s2)
    lui $v1, 0x6666
.L801B043C:
    ori $v1, $v1, 0x6667
    lh $v0, 0x2($s4)
    ori $a0, $zero, 0x3C
    subu $a0, $a0, $v0
    mult $a0, $v1
    addiu $v1, $s3, 0x1
    addu $s3, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sra $a0, $a0, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x1
    slt $v1, $v1, $v0
    bne $v1, $zero, .L801B028C
     nop
.L801B0480:
    addu $s3, $zero, $zero
    addu $a3, $zero, $zero
    lui $s2, %hi(ground_water_drops)
    addiu $s2, $s2, %lo(ground_water_drops)
    ori $t0, $zero, 0x1
    addiu $a2, $s2, 0x2
.L801B0498:
    lh $v0, 0x0($s2)
    nop
    bne $v0, $t0, .L801B0530
     nop
    lhu $v0, 0x6($a2)
    lhu $v1, 0xE($a2)
    lhu $a0, 0x10($a2)
    lhu $a1, 0x12($a2)
    addu $v0, $v0, $v1
    sh $v0, 0x6($a2)
    lhu $v0, 0x8($a2)
    lhu $v1, 0xA($a2)
    addu $v0, $v0, $a0
    lhu $a0, 0x10($a2)
    sh $v0, 0x8($a2)
    lh $v0, 0x0($a2)
    addu $v1, $v1, $a1
    sh $v1, 0xA($a2)
    addiu $a1, $a0, 0x14
    addu $v1, $v0, $zero
    bne $v0, $zero, .L801B050C
     sh $a1, 0x10($a2)
    sll $v0, $a0, 16
    bgez $v0, .L801B052C
     sll $v0, $a1, 16
    bltz $v0, .L801B052C
     nop
    j .L801B052C
     sh $t0, 0x0($a2)
.L801B050C:
    addiu $v0, $v1, 0x1
    sh $v0, 0x0($a2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x10
    bne $v0, $v1, .L801B052C
     nop
    sh $zero, 0x0($s2)
.L801B052C:
    addiu $a3, $a3, 0x1
.L801B0530:
    addiu $a2, $a2, 0x18
    addiu $v0, $s3, 0x1
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x12C
    bne $v0, $zero, .L801B0498
     addiu $s2, $s2, 0x18
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3D
    bne $v0, $zero, .L801B0580
     sll $v0, $a3, 16
    bne $v0, $zero, .L801B0580
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B0580:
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

# @routine m_chikasui 801B05AC RunGroundWater
# WHAT IT DOES: Runs the attack against one target.
# HOW: The first frame starts the fountain, frame 60 shows the hit, and ten frames later the task ends.
# Entry: nothing; the running task holds the target. Exit: nothing.
.section .text.RunGroundWater, "ax", @progbits
.globl RunGroundWater
RunGroundWater:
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
    bne $a0, $zero, .L801B063C
     addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B05FC
     nop
    lui $a0, %hi(RunGroundWaterFountain)
    addiu $a0, $a0, %lo(RunGroundWaterFountain)
    jal StartEffectTask
     nop
.L801B05FC:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x3C
    bne $v1, $v0, .L801B0618
     nop
    lh $a0, 0x18($s0)
    jal ShowTargetHit
     nop
.L801B0618:
    lhu $v0, 0x2($s0)
    ori $v1, $zero, 0x46
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B063C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B063C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_chikasui 801B0650 StartGroundWaterOnTarget
# WHAT IT DOES: Starts the attack against one target.
# HOW: Keeps the place of the attacker's part for the fountain, and the target's middle in the task's step.
# Entry: the target, the attacker. Exit: nothing.
.section .text.StartGroundWaterOnTarget, "ax", @progbits
.globl StartGroundWaterOnTarget
StartGroundWaterOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunGroundWater)
    addiu $a0, $a0, %lo(RunGroundWater)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    addu $a0, $s0, $zero
    lui $a2, %hi(ground_water_place)
    addiu $a2, $a2, %lo(ground_water_place)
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
    lui $at, %hi(D_80151D14)
    addiu $at, $at, %lo(D_80151D14)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $s0, $s0, $v0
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
    sh $s1, 0x18($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_chikasui 801B0714 StartGroundWater
# WHAT IT DOES: Starts Ground Water.
# HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, starts one attack for each target with four
#      frames between them, plays the sound and frees all drops.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartGroundWater, "ax", @progbits
.globl StartGroundWater
StartGroundWater:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(GroundWaterPacketBufferTask)
    addiu $a0, $a0, %lo(GroundWaterPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(ground_water_textures)
    addiu $a0, $a0, %lo(ground_water_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartGroundWaterOnTarget)
    addiu $a3, $a3, %lo(StartGroundWaterOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x10B
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    addu $a0, $zero, $zero
    sll $v1, $a0, 16
.L801B0780:
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(ground_water_drops)
    addiu $at, $at, %lo(ground_water_drops)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $v0, $a0, 0x1
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x12C
    bne $v0, $zero, .L801B0780
     sll $v1, $a0, 16
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
