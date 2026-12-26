# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_blaster 801B12C8 RunBlaster
# WHAT IT DOES: Runs the attack at one target.
# HOW: Power gathers at the muzzle with a ball and three rings. Frame 30 fires: beam, shot, muzzle flash and a light over the screen. At 36 the
#      ball of fire stands at the target and the stage goes dark red. In frames 51 to 65 two explosions a frame fly off round the target. A
#      flash follows at 67, and at 72 the hit with four more explosions. The stage gets light again at 80, where the task ends.
# Entry: nothing; the running task holds the muzzle in place and the target's middle in step. Exit: nothing.
.section .text.RunBlaster, "ax", @progbits
.globl RunBlaster
RunBlaster:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x40
    sw $s0, 0x28($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B18B8
     addu $s3, $v0, $s0
    lhu $v0, 0x2($s3)
    nop
    sltiu $v0, $v0, 0xB
    beq $v0, $zero, .L801B1364
     nop
    lhu $v0, 0x2($s3)
    nop
    andi $v0, $v0, 0x3
    bne $v0, $zero, .L801B1364
     nop
    lui $a0, %hi(DrawBlasterRing)
    addiu $a0, $a0, %lo(DrawBlasterRing)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s3)
    addu $s2, $v0, $s0
    sh $v1, 0x4($s2)
    lhu $v0, 0x6($s3)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s3)
    nop
    sh $v0, 0x8($s2)
.L801B1364:
    lh $v0, 0x2($s3)
    nop
    bne $v0, $zero, .L801B13B4
     nop
    lui $a0, %hi(DrawBlasterCharge)
    addiu $a0, $a0, %lo(DrawBlasterCharge)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x4($s3)
    addu $s2, $v0, $v1
    sh $a0, 0x4($s2)
    lhu $v0, 0x6($s3)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s3)
    sh $zero, 0x18($s2)
    sh $v0, 0x8($s2)
.L801B13B4:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x1E
    bne $v1, $v0, .L801B153C
     ori $v0, $zero, 0x24
    lui $a0, %hi(DrawBlasterBeam)
    addiu $a0, $a0, %lo(DrawBlasterBeam)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    lhu $v1, 0x4($s3)
    addu $s2, $v0, $s1
    sh $v1, 0x4($s2)
    lhu $v0, 0x6($s3)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s3)
    nop
    sh $v0, 0x8($s2)
    lhu $v1, 0xC($s3)
    lhu $v0, 0x4($s2)
    nop
    subu $v1, $v1, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x10($sp)
    lhu $v1, 0xE($s3)
    lhu $v0, 0x6($s2)
    nop
    subu $v1, $v1, $v0
    mflo $a1
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x12($sp)
    lhu $v1, 0x10($s3)
    lhu $v0, 0x8($s2)
    nop
    subu $v1, $v1, $v0
    mflo $a0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x14($sp)
    addu $a1, $a1, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    lui $a0, 0x576
    ori $a0, $a0, 0x19F1
    addu $s0, $v0, $zero
    sll $v0, $s0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 9
    mult $v1, $a0
    lui $a0, %hi(DrawBlasterShot)
    addiu $a0, $a0, %lo(DrawBlasterShot)
    sra $v1, $v1, 31
    sh $zero, 0x1A($s2)
    mfhi $v0
    sra $v0, $v0, 6
    subu $v0, $v0, $v1
    jal StartEffectTask
     sh $v0, 0x18($s2)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s3)
    addu $s2, $v0, $s1
    sh $v1, 0x4($s2)
    lhu $v0, 0x6($s3)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s3)
    lui $a0, %hi(DrawBlasterMuzzleFlash)
    addiu $a0, $a0, %lo(DrawBlasterMuzzleFlash)
    sh $s0, 0x18($s2)
    sh $zero, 0x1A($s2)
    jal StartEffectTask
     sh $v0, 0x8($s2)
    sll $v0, $v0, 5
    addu $s2, $v0, $s1
    lhu $v0, 0x4($s3)
    ori $a0, $zero, 0x80
    sh $v0, 0x4($s2)
    lhu $v0, 0x6($s3)
    ori $a1, $zero, 0x80
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s3)
    ori $a2, $zero, 0x80
    jal AddScreenColour
     sh $v0, 0x8($s2)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x24
.L801B153C:
    bne $v1, $v0, .L801B15A8
     nop
    lui $a0, %hi(DrawBlasterFireball)
    addiu $a0, $a0, %lo(DrawBlasterFireball)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0xC($s3)
    addu $s2, $v0, $v1
    sh $a0, 0x4($s2)
    lhu $v0, 0xE($s3)
    ori $a1, $zero, 0xA
    sh $v0, 0x6($s2)
    lhu $v0, 0x10($s3)
    nop
    sh $v0, 0x8($s2)
    ori $v0, $zero, 0x20
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_red)
    sb $v0, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a0, $zero, 0x1000
.L801B15A8:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, -0x33
    sltiu $v0, $v0, 0xF
    beq $v0, $zero, .L801B16E8
     nop
    addu $s0, $zero, $zero
.L801B15C4:
    lui $a0, %hi(DrawBlasterExplosion)
    addiu $a0, $a0, %lo(DrawBlasterExplosion)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $a0, %hi(effect_tasks)
    addiu $a0, $a0, %lo(effect_tasks)
    lhu $v1, 0x2($s3)
    addu $s2, $v0, $a0
    sll $a0, $v1, 25
    sll $v1, $v1, 9
    lui $at, %hi(blaster_explosion_angle)
    sh $v1, %lo(blaster_explosion_angle)($at)
    jal rsin
     sra $a0, $a0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    lui $a0, %hi(blaster_explosion_angle)
    lh $a0, %lo(blaster_explosion_angle)($a0)
    srl $v1, $v1, 7
    jal rcos
     sh $v1, 0x18($sp)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 7
    sh $v1, 0x1C($sp)
    lhu $v0, 0xC($s3)
    lhu $v1, 0x18($sp)
    nop
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x4($s2)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    lhu $a0, 0xE($s3)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    sh $a0, 0x6($s2)
    lhu $v0, 0x10($s3)
    lhu $v1, 0x1C($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($s2)
    lhu $v0, 0x18($sp)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 18
    sh $v0, 0xC($s2)
    addiu $v0, $s0, 0x1
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lhu $v1, 0x1C($sp)
    slti $v0, $v0, 0x2
    sh $zero, 0x16($s2)
    sll $v1, $v1, 16
    sra $v1, $v1, 18
    bne $v0, $zero, .L801B15C4
     sh $v1, 0x10($s2)
.L801B16E8:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x43
    bne $v1, $v0, .L801B1740
     ori $v0, $zero, 0x48
    lui $a0, %hi(DrawBlasterFlash)
    addiu $a0, $a0, %lo(DrawBlasterFlash)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0xC($s3)
    addu $s2, $v0, $v1
    sh $a0, 0x4($s2)
    lhu $v0, 0xE($s3)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x10($s3)
    nop
    sh $v0, 0x8($s2)
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x48
.L801B1740:
    bne $v1, $v0, .L801B1888
     nop
    lh $a0, 0x1C($s3)
    addu $s0, $zero, $zero
    lui $s1, 0x1B4E
    jal ShowTargetHit
     ori $s1, $s1, 0x81B5
.L801B175C:
    lui $a0, %hi(DrawBlasterExplosion)
    addiu $a0, $a0, %lo(DrawBlasterExplosion)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0xC($s3)
    addu $s2, $v0, $v1
    sh $a0, 0x4($s2)
    lhu $v0, 0xE($s3)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x10($s3)
    jal func_80042BE0
     sh $v0, 0x8($s2)
    mult $v0, $s1
    lhu $a1, 0x4($s2)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x258
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s2)
    mult $v0, $s1
    lhu $a1, 0x6($s2)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x258
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s2)
    mult $v0, $s1
    addiu $a1, $s0, 0x1
    addu $s0, $a1, $zero
    ori $v1, $zero, 0x1
    sra $a0, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    lhu $a2, 0x8($s2)
    slti $a1, $a1, 0x4
    sh $v1, 0x16($s2)
    addiu $a2, $a2, -0x258
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a2, $a2, $v0
    bne $a1, $zero, .L801B175C
     sh $a2, 0x8($s2)
    ori $a0, $zero, 0xFA
    lh $a1, 0x1C($s3)
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
.L801B1888:
    lhu $v0, 0x2($s3)
    ori $v1, $zero, 0x50
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B18B8
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B18B8:
    lw $ra, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_blaster 801B18D8 StartBlasterOnTarget
# WHAT IT DOES: Starts the attack at one target.
# HOW: The task gets the muzzle as its place and the middle of the target's body in step. The way from one to the other becomes the matrix that
#      beam, shot and rings are turned with.
# Entry: the target's number, the attacker's number. Exit: the matrix in blaster_way_matrix.
.section .text.StartBlasterOnTarget, "ax", @progbits
.globl StartBlasterOnTarget
StartBlasterOnTarget:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x18($sp)
    lui $a0, %hi(RunBlaster)
    addiu $a0, $a0, %lo(RunBlaster)
    sw $ra, 0x20($sp)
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
    lhu $v0, 0xC($s0)
    lhu $v1, 0x4($s0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lhu $v0, 0xE($s0)
    lhu $v1, 0x6($s0)
    addiu $a0, $sp, 0x10
    subu $v0, $v0, $v1
    sh $v0, 0x12($sp)
    lhu $v0, 0x10($s0)
    lhu $v1, 0x8($s0)
    lui $a1, %hi(blaster_way_matrix)
    addiu $a1, $a1, %lo(blaster_way_matrix)
    subu $v0, $v0, $v1
    jal BuildDirectionMatrix
     sh $v0, 0x14($sp)
    sh $s1, 0x1C($s0)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_blaster 801B19DC StartBlaster
# WHAT IT DOES: Starts the attack.
# HOW: Starts the task that gives out the packet buffers, loads the textures, has the battle start the attack at every target in turn, four frames
#      apart, and plays the sound of the gathering power at the attacker.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartBlaster, "ax", @progbits
.globl StartBlaster
StartBlaster:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(SwitchBlasterPacketBuffer)
    addiu $a0, $a0, %lo(SwitchBlasterPacketBuffer)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(blaster_textures)
    addiu $a0, $a0, %lo(blaster_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartBlasterOnTarget)
    addiu $a3, $a3, %lo(StartBlasterOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x78
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
