# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kaen 801B0AEC RunKaen
# WHAT IT DOES: Runs the attack against one target.
# HOW: Frame 0 starts a burst at the attacker and the ball, which is at the target in eight frames. Frame 8 throws eight pieces up and plays the
#      sound. The frames 12 to 18 start bursts at random places round the target. The hit comes in frame 15, and frame 30 is the end.
# Entry: nothing; the running task holds the start in place and the target's middle in step. Exit: nothing.
.section .text.RunKaen, "ax", @progbits
.globl RunKaen
RunKaen:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x58
    sw $s0, 0x40($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0E8C
     addu $s2, $v0, $s0
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B0C18
     nop
    lui $a0, %hi(DrawKaenFlame)
    addiu $a0, $a0, %lo(DrawKaenFlame)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    lhu $a0, 0x4($s2)
    addu $s1, $v0, $v1
    sh $a0, 0x4($s1)
    lhu $v0, 0x6($s2)
    lui $a0, %hi(DrawKaenBall)
    addiu $a0, $a0, %lo(DrawKaenBall)
    sh $v0, 0x6($s1)
    lhu $v1, 0x8($s2)
    ori $v0, $zero, 0x2
    sh $v0, 0x16($s1)
    jal StartEffectTask
     sh $v1, 0x8($s1)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s0
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($s1)
    lh $v1, 0xC($s2)
    lh $v0, 0x4($s2)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0BC8
     nop
    addiu $v0, $v0, 0x7
.L801B0BC8:
    sra $v0, $v0, 3
    sh $v0, 0xC($s1)
    lh $v1, 0xE($s2)
    lh $v0, 0x6($s2)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0BEC
     nop
    addiu $v0, $v0, 0x7
.L801B0BEC:
    sra $v0, $v0, 3
    sh $v0, 0xE($s1)
    lh $v1, 0x10($s2)
    lh $v0, 0x8($s2)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0C10
     nop
    addiu $v0, $v0, 0x7
.L801B0C10:
    sra $v0, $v0, 3
    sh $v0, 0x10($s1)
.L801B0C18:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x8
    bne $v1, $v0, .L801B0D48
     nop
    addu $s3, $zero, $zero
    lui $s0, 0x51EB
    ori $s0, $s0, 0x851F
.L801B0C34:
    lui $a0, %hi(DrawKaenStone)
    addiu $a0, $a0, %lo(DrawKaenStone)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s1, $v0, $v1
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    lhu $a0, 0xC($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0xC8
    jal func_80042BE0
     sh $a0, 0x4($s1)
    mult $v0, $s0
    addiu $a0, $zero, -0xFA
    ori $a1, $zero, 0x64
    addiu $a2, $s1, 0xC
    lhu $t0, 0x10($s2)
    sra $v1, $v0, 31
    sh $zero, 0x6($s1)
    mfhi $a3
    sra $a3, $a3, 7
    subu $a3, $a3, $v1
    sll $v1, $a3, 1
    addu $v1, $v1, $a3
    sll $v1, $v1, 3
    addu $v1, $v1, $a3
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $t0, $t0, $v0
    addiu $t0, $t0, -0xC8
    jal RandomPointOnSphere
     sh $t0, 0x8($s1)
    jal func_80042BE0
     nop
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    addiu $a1, $s3, 0x1
    addu $s3, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x8
    mfhi $a0
    sra $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    bne $a1, $zero, .L801B0C34
     sh $v0, 0x16($s1)
    ori $a0, $zero, 0xFA
    lh $a1, 0x1C($s2)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
.L801B0D48:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0xC
    sltiu $v0, $v0, 0x7
    beq $v0, $zero, .L801B0E4C
     nop
    lui $a0, %hi(DrawKaenFlame)
    addiu $a0, $a0, %lo(DrawKaenFlame)
    jal StartDrawTask
     lui $s0, 0x1B4E
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    jal func_80042BE0
     addu $s1, $v0, $v1
    ori $s0, $s0, 0x81B5
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0xC($s2)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042BE0
     sh $v1, 0x4($s1)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0xE($s2)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042BE0
     sh $v1, 0x6($s1)
    mult $v0, $s0
    ori $v1, $zero, 0x1
    lhu $a1, 0x10($s2)
    sra $a0, $v0, 31
    sh $v1, 0x16($s1)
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
    addiu $a1, $a1, -0x258
    sh $a1, 0x8($s1)
.L801B0E4C:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0xF
    bne $v1, $v0, .L801B0E68
     nop
    lh $a0, 0x1C($s2)
    jal ShowTargetHit
     nop
.L801B0E68:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x1E
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0E8C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0E8C:
    lw $ra, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_kaen 801B0EAC StartKaenOnTarget
# WHAT IT DOES: Starts the fireball at one target.
# HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number.
# Entry: the target's number, the attacker's number. Exit: nothing.
.section .text.StartKaenOnTarget, "ax", @progbits
.globl StartKaenOnTarget
StartKaenOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunKaen)
    addiu $a0, $a0, %lo(RunKaen)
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
    lui $at, %hi(D_80151D13)
    addiu $at, $at, %lo(D_80151D13)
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

# @routine m_kaen 801B0F6C StartKaenTargets
# WHAT IT DOES: Starts the attack.
# HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, starts one attack for each target with four frames between
#      them, and plays the sound.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartKaenTargets, "ax", @progbits
.globl StartKaenTargets
StartKaenTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(KaenPacketBufferTask)
    addiu $a0, $a0, %lo(KaenPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(kaen_textures)
    addiu $a0, $a0, %lo(kaen_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartKaenOnTarget)
    addiu $a3, $a3, %lo(StartKaenOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x163
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
