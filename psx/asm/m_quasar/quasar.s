# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_quasar 801B0F74 RunKueisaBall
# WHAT IT DOES: Runs the ball of light: it rises for 15 frames, then the ring, the core and ten rays start from it.
# HOW: Its size goes up and down as it is drawn. When it stands still the way to the targets is worked out, as a matrix and as a distance.
#      Each ray gets a turn of its own that keeps it above that way, and one of two kinds. After that the ball gets darker.
# Entry: nothing; the running task has the place. Exit: the program's packet pointer moves on; the task ends after 30 frames.
.section .text.RunKueisaBall, "ax", @progbits
.globl RunKueisaBall
RunKueisaBall:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $sp, $sp, -0x28
    sw $s2, 0x20($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $s2
    lh $v0, 0x2($s1)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    jal rsin
     sll $a0, $a0, 8
    addiu $a0, $s1, 0x4
    sll $v0, $v0, 11
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x3000
    sll $v0, $v0, 16
    sra $a1, $v0, 16
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $t0, %hi(D_801D7510)
    addiu $t0, $t0, %lo(D_801D7510)
    addiu $a0, $t0, -0x8
    ori $a2, $zero, 0xC
    lui $v0, %hi(kueisa_ball_brightness)
    lh $v0, %lo(kueisa_ball_brightness)($v0)
    lui $v1, %hi(kueisa_ball_picture)
    lhu $v1, %lo(kueisa_ball_picture)($v1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(kueisa_packet_pointer)
    lw $a3, %lo(kueisa_packet_pointer)($a3)
    sll $v0, $v0, 3
    sh $v1, 0x0($t0)
    lui $at, %hi(D_801D750E)
    sb $v0, %lo(D_801D750E)($at)
    lui $at, %hi(D_801D750D)
    sb $v0, %lo(D_801D750D)($at)
    lui $at, %hi(D_801D750C)
    sb $v0, %lo(D_801D750C)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(kueisa_packet_pointer)
    sw $v0, %lo(kueisa_packet_pointer)($at)
    bne $v1, $zero, .L801B12FC
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0xF
    beq $v0, $zero, .L801B106C
     nop
    lhu $v0, 0x6($s1)
    nop
    addiu $v0, $v0, -0x64
    sh $v0, 0x6($s1)
.L801B106C:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0xF
    bne $v1, $v0, .L801B12AC
     nop
    lui $v0, %hi(kueisa_ball_picture)
    lhu $v0, %lo(kueisa_ball_picture)($v0)
    lui $a0, %hi(DrawKueisaRing)
    addiu $a0, $a0, %lo(DrawKueisaRing)
    addiu $v0, $v0, 0x1
    lui $at, %hi(kueisa_ball_picture)
    sh $v0, %lo(kueisa_ball_picture)($at)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s1)
    addu $s0, $v0, $s2
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s1)
    lui $a0, %hi(DrawKueisaCore)
    addiu $a0, $a0, %lo(DrawKueisaCore)
    sh $v0, 0x6($s0)
    lhu $v1, 0x8($s1)
    ori $v0, $zero, 0x800
    sh $v0, 0x18($s0)
    jal StartEffectTask
     sh $v1, 0x8($s0)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s1)
    addu $s0, $v0, $s2
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s1)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s1)
    nop
    sh $v0, 0x8($s0)
    lui $v0, %hi(kueisa_aim)
    lhu $v0, %lo(kueisa_aim)($v0)
    lhu $v1, 0x4($s1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lui $v0, %hi(D_801EF556)
    lhu $v0, %lo(D_801EF556)($v0)
    lhu $v1, 0x6($s1)
    addiu $a0, $sp, 0x10
    subu $v0, $v0, $v1
    sh $v0, 0x12($sp)
    lui $v0, %hi(D_801EF558)
    lhu $v0, %lo(D_801EF558)($v0)
    lhu $v1, 0x8($s1)
    lui $a1, %hi(kueisa_matrix)
    addiu $a1, $a1, %lo(kueisa_matrix)
    subu $v0, $v0, $v1
    jal BuildDirectionMatrix
     sh $v0, 0x14($sp)
    lh $v0, 0x10($sp)
    nop
    mult $v0, $v0
    mflo $v1
    lh $v0, 0x12($sp)
    nop
    mult $v0, $v0
    mflo $a0
    lh $v0, 0x14($sp)
    nop
    mult $v0, $v0
    addu $s2, $zero, $zero
    addu $v1, $v1, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $v1, $a0
    lui $at, %hi(kueisa_distance)
    sh $v0, %lo(kueisa_distance)($at)
.L801B1194:
    lui $a0, %hi(DrawKueisaRay)
    addiu $a0, $a0, %lo(DrawKueisaRay)
    jal StartEffectTask
     nop
    lui $v1, 0x1062
    lui $a1, %hi(kueisa_distance)
    lh $a1, %lo(kueisa_distance)($a1)
    ori $v1, $v1, 0x4DD3
    sll $a1, $a1, 12
    mult $a1, $v1
    sll $v0, $v0, 5
    lhu $a0, 0x4($s1)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    sh $a0, 0x4($s0)
    lhu $v0, 0x6($s1)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s1)
    sra $a1, $a1, 31
    sh $v0, 0x8($s0)
    mfhi $v0
    sra $v0, $v0, 7
    subu $v0, $v0, $a1
    jal func_80042DA8
     sh $v0, 0x18($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1214
     sra $v0, $v0, 10
    addiu $v0, $v1, 0x3FF
    sra $v0, $v0, 10
.L801B1214:
    sll $v0, $v0, 10
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x200
    jal func_80042DA8
     sh $v0, 0xC($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B123C
     sra $v0, $v0, 10
    addiu $v0, $v1, 0x3FF
    sra $v0, $v0, 10
.L801B123C:
    sll $v0, $v0, 10
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x200
    sh $v0, 0xE($s0)
    ori $v0, $zero, 0x400
    jal func_80042DA8
     sh $v0, 0x10($s0)
    addu $a1, $v0, $zero
    bgez $a1, .L801B1268
     sll $v1, $s2, 16
    addiu $v0, $a1, 0x7
.L801B1268:
    addiu $a0, $s2, 0x1
    addu $s2, $a0, $zero
    sra $v0, $v0, 3
    sll $v0, $v0, 3
    subu $v0, $a1, $v0
    sh $v0, 0x14($s0)
    sra $v0, $v1, 16
    srl $v1, $v1, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    slti $a0, $a0, 0xA
    bne $a0, $zero, .L801B1194
     sh $v0, 0x16($s0)
.L801B12AC:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B12D8
     ori $v1, $zero, 0x1E
    lui $v0, %hi(kueisa_ball_brightness)
    lhu $v0, %lo(kueisa_ball_brightness)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(kueisa_ball_brightness)
    sh $v0, %lo(kueisa_ball_brightness)($at)
.L801B12D8:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B12FC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B12FC:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_quasar 801B1318 RunKueisa
# WHAT IT DOES: Runs the effect: starts the ball, changes the light of the stage and the screen, and shows the hits.
# HOW: The stage is faded all the way from the first frame on, and comes back over 20 frames at the end. The screen goes white just before the
#      core starts, and then comes back. At frame 70 the targets show that they are hit.
# Entry: nothing; the running task has the place of the ball. Exit: nothing; it ends after 80 frames.
.section .text.RunKueisa, "ax", @progbits
.globl RunKueisa
RunKueisa:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x58
    sw $s0, 0x48($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1458
     addu $s1, $v0, $s0
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B13A0
     nop
    lui $a0, %hi(RunKueisaBall)
    addiu $a0, $a0, %lo(RunKueisaBall)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s1)
    addu $v0, $v0, $s0
    sh $v1, 0x4($v0)
    lhu $v1, 0x6($s1)
    nop
    sh $v1, 0x6($v0)
    lhu $v1, 0x8($s1)
    nop
    sh $v1, 0x8($v0)
    ori $v0, $zero, 0x1000
    lui $at, %hi(stage_fade_level)
    sh $v0, %lo(stage_fade_level)($at)
.L801B13A0:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0xD
    bne $v1, $v0, .L801B13C0
     ori $v0, $zero, 0xF
    jal FadeScreenToWhite
     ori $a0, $zero, 0x2
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0xF
.L801B13C0:
    bne $v1, $v0, .L801B13D0
     nop
    jal FadeScreenFromWhite
     ori $a0, $zero, 0xF
.L801B13D0:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x46
    bne $v1, $v0, .L801B1428
     nop
    addu $s0, $zero, $zero
.L801B13E4:
    lui $v1, %hi(kueisa_targets)
    lh $v1, %lo(kueisa_targets)($v1)
    sll $v0, $s0, 16
    sra $a0, $v0, 16
    srav $v1, $v1, $a0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B1410
     addiu $v0, $s0, 0x1
    jal ShowTargetHit
     nop
    addiu $v0, $s0, 0x1
.L801B1410:
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B13E4
     nop
.L801B1428:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x50
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1458
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0x14
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1458:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_quasar 801B1470 StartKueisaTask
# WHAT IT DOES: Starts the effect Quasar.
# HOW: Starts the task that gives the program its own packet memory, brings in the textures, and starts the task that runs the effect with the
#      place of the ball. The middle of the targets is kept for the ball.
# Entry: a bit for each target, the caster. Exit: nothing.
.section .text.StartKueisaTask, "ax", @progbits
.globl StartKueisaTask
StartKueisaTask:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(KueisaPacketBufferTask)
    addiu $a0, $a0, %lo(KueisaPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    lui $a0, %hi(kueisa_textures)
    addiu $a0, $a0, %lo(kueisa_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(RunKueisa)
    addiu $a0, $a0, %lo(RunKueisa)
    lui $at, %hi(kueisa_targets)
    sh $s1, %lo(kueisa_targets)($at)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    sll $a1, $s0, 1
    addu $a1, $a1, $s0
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $s0
    sll $v1, $v1, 2
    sll $v0, $v0, 5
    lui $a2, %hi(D_8016297C)
    addiu $a2, $a2, %lo(D_8016297C)
    lui $at, %hi(D_80151918)
    addiu $at, $at, %lo(D_80151918)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $v0, $a2
    lui $a1, %hi(kueisa_aim)
    addiu $a1, $a1, %lo(kueisa_aim)
    jal GetTargetsCentre
     addu $a0, $s1, $zero
    ori $a0, $zero, 0x131
    addu $a1, $s0, $zero
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
