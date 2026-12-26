# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_atomic 801B1050 RunAtomic
# WHAT IT DOES: Runs Atomic Ray against one target.
# HOW: Frame 0 lights the ground and darkens the stage. Rings of smoke come every fifth frame from 10 to 25. In frame 20 the ball starts to
#      rise, in the frames 30 to 37 lightning strikes. Frame 30 also starts the beam, turned from the ball to the target and as
#      long as the way there, and the lights at its ends; frame 50 starts six sparks in circles that lie one above the other.
#      Bursts at random places at the target follow. The hit comes in frame 90, with larger bursts round it, and frame 100 is the end.
# Entry: nothing; the running task holds the target's middle in step. Exit: nothing.
.section .text.RunAtomic, "ax", @progbits
.globl RunAtomic
RunAtomic:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x70
    sw $s0, 0x50($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s5, 0x64($sp)
    sw $s4, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1890
     addu $s5, $v0, $s0
    lh $v0, 0x2($s5)
    nop
    bne $v0, $zero, .L801B10EC
     nop
    lui $a0, %hi(DrawAtomicGround)
    addiu $a0, $a0, %lo(DrawAtomicGround)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s4, $v0, $s0
    ori $a0, $zero, 0x1000
    sh $zero, 0x4($s4)
    sh $zero, 0x6($s4)
    sh $zero, 0x8($s4)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0x14
.L801B10EC:
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0x14
    bne $v1, $v0, .L801B1134
     nop
    lui $a0, %hi(DrawAtomicBall)
    addiu $a0, $a0, %lo(DrawAtomicBall)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s4, $v0, $s0
    addiu $v0, $zero, -0x190
    sh $v0, 0x6($s4)
    addiu $v0, $zero, -0x8C
    lui $at, %hi(atomic_ball_task)
    sw $s4, %lo(atomic_ball_task)($at)
    sh $zero, 0x4($s4)
    sh $zero, 0x8($s4)
    sh $v0, 0xE($s4)
.L801B1134:
    lhu $a0, 0x2($s5)
    nop
    addiu $v0, $a0, -0xA
    sltiu $v0, $v0, 0x14
    beq $v0, $zero, .L801B11A8
     lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    sll $v0, $a0, 16
    sra $a0, $v0, 16
    mult $a0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    bne $a0, $zero, .L801B11A8
     nop
    lui $a0, %hi(DrawAtomicSmokeRing)
    addiu $a0, $a0, %lo(DrawAtomicSmokeRing)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s4, $v0, $s0
    sh $zero, 0x4($s4)
    sh $zero, 0x6($s4)
    sh $zero, 0x8($s4)
.L801B11A8:
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, -0x1E
    sltiu $v0, $v0, 0x8
    beq $v0, $zero, .L801B12A0
     nop
    lui $a0, %hi(DrawAtomicLightning)
    addiu $a0, $a0, %lo(DrawAtomicLightning)
    jal StartEffectTask
     lui $s0, 0x1062
    sll $v0, $v0, 5
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s4, $v0, $s1
    ori $s0, $s0, 0x4DD3
    mult $v0, $s0
    sra $v1, $v0, 31
    sh $zero, 0x6($s4)
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x7D0
    jal func_80042BE0
     sh $v0, 0x4($s4)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x7D0
    jal func_80042BE0
     sh $v0, 0x8($s4)
    lui $a0, %hi(DrawAtomicDome)
    addiu $a0, $a0, %lo(DrawAtomicDome)
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    jal StartEffectTask
     sh $v0, 0x16($s4)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s4)
    addu $s0, $v0, $s1
    sh $zero, 0x6($s0)
    sh $v1, 0x4($s0)
    lhu $v0, 0x8($s4)
    nop
    sh $v0, 0x8($s0)
.L801B12A0:
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0x1E
    bne $v1, $v0, .L801B14B4
     ori $v0, $zero, 0x32
    lui $s3, %hi(DrawAtomicLight)
    addiu $s3, $s3, %lo(DrawAtomicLight)
    jal StartEffectTask
     addu $a0, $s3, $zero
    sll $v0, $v0, 5
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    addu $s4, $v0, $s2
    addiu $s1, $sp, 0x18
    lui $a1, %hi(atomic_ball_task)
    lw $a1, %lo(atomic_ball_task)($a1)
    lhu $v1, 0xC($s5)
    lhu $a0, 0x4($a1)
    lui $s0, %hi(atomic_beam_direction)
    addiu $s0, $s0, %lo(atomic_beam_direction)
    subu $v1, $v1, $a0
    sh $v1, 0x18($sp)
    lhu $v0, 0xE($s5)
    lhu $v1, 0x6($a1)
    addu $a0, $s1, $zero
    subu $v0, $v0, $v1
    sh $v0, 0x1A($sp)
    lhu $v0, 0x10($s5)
    lhu $v1, 0x8($a1)
    addu $a1, $s0, $zero
    subu $v0, $v0, $v1
    jal BuildDirectionMatrix
     sh $v0, 0x1C($sp)
    lui $v1, %hi(atomic_ball_task)
    lw $v1, %lo(atomic_ball_task)($v1)
    nop
    lh $v0, 0x4($v1)
    nop
    lui $at, %hi(D_801D6A94)
    sw $v0, %lo(D_801D6A94)($at)
    lh $v0, 0x6($v1)
    nop
    lui $at, %hi(D_801D6A98)
    sw $v0, %lo(D_801D6A98)($at)
    lh $v0, 0x8($v1)
    nop
    lui $at, %hi(D_801D6A9C)
    sw $v0, %lo(D_801D6A9C)($at)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s1, $zero
    addiu $a1, $s4, 0x4
    addiu $a2, $sp, 0x48
    ori $v0, $zero, 0x258
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    jal RotTransSV
     sh $v0, 0x1C($sp)
    lui $a0, %hi(DrawAtomicBeam)
    addiu $a0, $a0, %lo(DrawAtomicBeam)
    jal StartEffectTask
     sh $zero, 0x16($s4)
    lhu $a0, 0xC($s5)
    lhu $v1, 0x4($s4)
    nop
    subu $a0, $a0, $v1
    sll $v1, $a0, 16
    sra $v1, $v1, 16
    mult $v1, $v1
    sh $a0, 0x10($sp)
    lhu $a0, 0xE($s5)
    lhu $v1, 0x6($s4)
    nop
    subu $a0, $a0, $v1
    mflo $a1
    sll $v1, $a0, 16
    sra $v1, $v1, 16
    mult $v1, $v1
    sh $a0, 0x12($sp)
    lhu $a0, 0x10($s5)
    lhu $v1, 0x8($s4)
    nop
    subu $a0, $a0, $v1
    mflo $a2
    sll $v1, $a0, 16
    sra $v1, $v1, 16
    mult $v1, $v1
    sll $v0, $v0, 5
    addu $s0, $v0, $s2
    sh $a0, 0x14($sp)
    addu $a1, $a1, $a2
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    lui $v1, 0x91A2
    ori $v1, $v1, 0xB3C5
    sll $v0, $v0, 16
    sra $v0, $v0, 4
    mult $v0, $v1
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 9
    sra $v0, $v0, 31
    subu $v1, $v1, $v0
    sh $v1, 0x18($s0)
    lhu $v0, 0x4($s4)
    nop
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s4)
    addu $a0, $s3, $zero
    sh $v0, 0x6($s0)
    lhu $v1, 0x8($s4)
    addiu $v0, $zero, -0x400
    sh $v0, 0xE($s0)
    ori $v0, $zero, 0x400
    sh $zero, 0xC($s0)
    sh $v0, 0x10($s0)
    jal StartEffectTask
     sh $v1, 0x8($s0)
    sll $v0, $v0, 5
    lhu $v1, 0xC($s5)
    addu $s4, $v0, $s2
    sh $v1, 0x4($s4)
    lhu $v0, 0xE($s5)
    nop
    sh $v0, 0x6($s4)
    lhu $v1, 0x10($s5)
    ori $v0, $zero, 0x1
    sh $v0, 0x16($s4)
    sh $v1, 0x8($s4)
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0x32
.L801B14B4:
    bne $v1, $v0, .L801B1590
     nop
    addu $s0, $zero, $zero
.L801B14C0:
    lui $a0, %hi(DrawAtomicSpark)
    addiu $a0, $a0, %lo(DrawAtomicSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s4, $v0, $v1
    lhu $a0, 0xC($s5)
    sll $v1, $s0, 16
    sh $a0, 0x4($s4)
    lhu $v0, 0xE($s5)
    sra $v1, $v1, 16
    sh $v0, 0x6($s4)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v1, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    lhu $a0, 0x10($s5)
    addiu $v0, $v0, -0x200
    sh $zero, 0xE($s4)
    sh $zero, 0xC($s4)
    sh $v0, 0x10($s4)
    jal func_80042BE0
     sh $a0, 0x8($s4)
    addu $v1, $v0, $zero
    bgez $v1, .L801B153C
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B153C:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042BE0
     sh $v0, 0x14($s4)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1560
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L801B1560:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    sll $v0, $v0, 9
    addiu $v0, $v0, 0x1800
    sh $v0, 0x18($s4)
    addiu $v0, $s0, 0x1
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L801B14C0
     nop
.L801B1590:
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, -0x33
    sltiu $v0, $v0, 0x1D
    beq $v0, $zero, .L801B16F0
     nop
    lui $a0, %hi(DrawAtomicHit)
    addiu $a0, $a0, %lo(DrawAtomicHit)
    jal StartEffectTask
     lui $s0, 0x1062
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s4, $v0, $v1
    addiu $a2, $s4, 0x4
    lh $a0, 0x1C($s5)
    nop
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
     ori $s0, $s0, 0x4DD3
    jal func_80042BE0
     nop
    mult $v0, $s0
    lhu $a1, 0x4($s4)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s4)
    mult $v0, $s0
    lhu $a1, 0x6($s4)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s4)
    mult $v0, $s0
    lhu $a1, 0x8($s4)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x8($s4)
    addu $v1, $v0, $zero
    bgez $v1, .L801B16E4
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L801B16E4:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    sh $v0, 0x16($s4)
.L801B16F0:
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, -0x57
    sltiu $v0, $v0, 0x7
    beq $v0, $zero, .L801B1834
     nop
    lui $a0, %hi(DrawAtomicHit)
    addiu $a0, $a0, %lo(DrawAtomicHit)
    jal StartEffectTask
     lui $s0, 0x1062
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s4, $v0, $v1
    addiu $a2, $s4, 0x4
    lh $a0, 0x1C($s5)
    nop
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
     ori $s0, $s0, 0x4DD3
    jal func_80042BE0
     nop
    mult $v0, $s0
    lhu $a1, 0x4($s4)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s4)
    mult $v0, $s0
    lhu $a1, 0x6($s4)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s4)
    mult $v0, $s0
    lhu $a1, 0x8($s4)
    ori $v1, $zero, 0x4
    sh $v1, 0x16($s4)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    sh $a1, 0x8($s4)
.L801B1834:
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0x5A
    bne $v1, $v0, .L801B186C
     nop
    lh $a0, 0x1C($s5)
    jal ShowTargetHit
     nop
    ori $a0, $zero, 0xFA
    lh $a1, 0x1C($s5)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0x14
.L801B186C:
    lhu $v0, 0x2($s5)
    ori $v1, $zero, 0x64
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1890
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B1890:
    lw $ra, 0x68($sp)
    lw $s5, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_atomic 801B18B8 StartAtomicOnTarget
# WHAT IT DOES: Starts the attack on one target.
# HOW: Its task starts with the middle of the attacker's body as its place and the middle of the target's body in step.
# Entry: the target's number, the attacker's number. Exit: nothing.
.section .text.StartAtomicOnTarget, "ax", @progbits
.globl StartAtomicOnTarget
StartAtomicOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunAtomic)
    addiu $a0, $a0, %lo(RunAtomic)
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
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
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

# @routine m_atomic 801B1978 PlayAtomic
# WHAT IT DOES: Starts Atomic Ray.
# HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, starts one attack for each target with four
#      frames between them, and plays the sound.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.PlayAtomic, "ax", @progbits
.globl PlayAtomic
PlayAtomic:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(AtomicPacketBufferTask)
    addiu $a0, $a0, %lo(AtomicPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(atomic_textures)
    addiu $a0, $a0, %lo(atomic_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartAtomicOnTarget)
    addiu $a3, $a3, %lo(StartAtomicOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0xCF
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
