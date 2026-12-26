# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hades 801BA354 ShowHadesHits
# WHAT IT DOES: A task that shows what the summon did to its targets, after 42 frames.
# HOW: Goes through the ten actors and takes those whose bit is set.
# Entry: nothing; the running task. Exit: the task ends with that.
.section .text.ShowHadesHits, "ax", @progbits
.globl ShowHadesHits
ShowHadesHits:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801BA3E8
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x2A
    bne $v1, $v0, .L801BA3D8
     nop
    addu $s0, $zero, $zero
    ori $s2, $zero, 0x1
.L801BA3A4:
    lui $v1, %hi(summon_targets)
    lw $v1, %lo(summon_targets)($v1)
    sllv $v0, $s2, $s0
    and $v0, $v0, $v1
    beq $v0, $zero, .L801BA3C4
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801BA3C4:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801BA3A4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801BA3D8:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801BA3E8:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_hades 801BA404 RunHadesSummon
# WHAT IT DOES: The task that runs the summon: starts each part and each sound at its time.
# HOW: The view of the summon's space and of Hades himself follow the camera also while the game is paused. The parts of the course
#      last 5, 40, 10, 60, 60, 30, 30, 48, 62 and 30 frames; the last goes on until the stage is lit again.
# Entry: nothing; the running task. Exit: the task ends 68 frames into the last part.
.section .text.RunHadesSummon, "ax", @progbits
.globl RunHadesSummon
RunHadesSummon:
    addiu $sp, $sp, -0x28
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a1, %hi(summon_space)
    addiu $a1, $a1, %lo(summon_space)
    sw $s0, 0x18($sp)
    lui $s0, %hi(summon_view)
    addiu $s0, $s0, %lo(summon_view)
    addu $a2, $s0, $zero
    sw $ra, 0x20($sp)
    jal CompMatrix
     sw $s1, 0x1C($sp)
    lui $a1, %hi(hades_matrix)
    addiu $a1, $a1, %lo(hades_matrix)
    lui $a2, %hi(hades_view)
    addiu $a2, $a2, %lo(hades_view)
    jal CompMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801BA744
     nop
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $s0, 0x2($s1)
    nop
    slti $v0, $s0, 0x5
    beq $v0, $zero, .L801BA4AC
     nop
    bne $s0, $zero, .L801BA734
     nop
    lui $a0, %hi(DarkenHadesStage)
    addiu $a0, $a0, %lo(DarkenHadesStage)
    jal StartEffectTask
     nop
    j .L801BA734
     nop
.L801BA4AC:
    addiu $s0, $s0, -0x5
    slti $v0, $s0, 0x28
    beq $v0, $zero, .L801BA508
     nop
    bne $s0, $zero, .L801BA734
     nop
    lui $a0, %hi(StartHadesFlames)
    addiu $a0, $a0, %lo(StartHadesFlames)
    jal StartEffectTask
     nop
    lui $a0, %hi(StartHadesLightBands)
    addiu $a0, $a0, %lo(StartHadesLightBands)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x296
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x294
    jal PlayEffectSound
     ori $a3, $zero, 0x295
    j .L801BA734
     nop
.L801BA508:
    addiu $s0, $s0, -0x28
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801BA734
     addiu $s0, $s0, -0xA
    slti $v0, $s0, 0x3C
    beq $v0, $zero, .L801BA544
     nop
    bne $s0, $zero, .L801BA734
     nop
    lui $a0, %hi(StartHadesGround)
    addiu $a0, $a0, %lo(StartHadesGround)
    jal StartEffectTask
     nop
    j .L801BA734
     nop
.L801BA544:
    addiu $s0, $s0, -0x3C
    slti $v0, $s0, 0x3C
    beq $v0, $zero, .L801BA574
     nop
    bne $s0, $zero, .L801BA734
     nop
    lui $a0, %hi(StartHadesPillars)
    addiu $a0, $a0, %lo(StartHadesPillars)
    jal StartEffectTask
     nop
    j .L801BA734
     nop
.L801BA574:
    addiu $s0, $s0, -0x3C
    slti $v0, $s0, 0x1E
    beq $v0, $zero, .L801BA5C8
     nop
    bne $s0, $zero, .L801BA5A0
     ori $v0, $zero, 0x3
    lui $a0, %hi(StartHadesFlameHolder)
    addiu $a0, $a0, %lo(StartHadesFlameHolder)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x3
.L801BA5A0:
    bne $s0, $v0, .L801BA734
     ori $v0, $zero, 0x299
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x297
    jal PlayEffectSound
     ori $a3, $zero, 0x298
    j .L801BA734
     nop
.L801BA5C8:
    addiu $s0, $s0, -0x1E
    slti $v0, $s0, 0x1E
    beq $v0, $zero, .L801BA620
     nop
    bne $s0, $zero, .L801BA734
     nop
    lui $at, %hi(shafts_started)
    sw $zero, %lo(shafts_started)($at)
    lui $a0, %hi(StartHadesLightShafts)
    addiu $a0, $a0, %lo(StartHadesLightShafts)
    jal StartEffectTask
     nop
    lui $a0, %hi(StartHadesLightWall)
    addiu $a0, $a0, %lo(StartHadesLightWall)
    jal StartEffectTask
     nop
    lui $a0, %hi(ShowHades)
    addiu $a0, $a0, %lo(ShowHades)
    jal StartEffectTask
     nop
    j .L801BA734
     nop
.L801BA620:
    addiu $s0, $s0, -0x1E
    slti $v0, $s0, 0x30
    beq $v0, $zero, .L801BA658
     ori $v0, $zero, 0x29
    bne $s0, $v0, .L801BA734
     ori $v0, $zero, 0x29C
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x29A
    jal PlayEffectSound
     ori $a3, $zero, 0x29B
    j .L801BA734
     nop
.L801BA658:
    addiu $s0, $s0, -0x30
    slti $v0, $s0, 0x3E
    bne $v0, $zero, .L801BA734
     addiu $s0, $s0, -0x3E
    slti $v0, $s0, 0x1E
    beq $v0, $zero, .L801BA6C8
     nop
    bne $s0, $zero, .L801BA6A0
     ori $v0, $zero, 0x3
    lui $a0, %hi(StartHadesLightColumns)
    addiu $a0, $a0, %lo(StartHadesLightColumns)
    jal StartEffectTask
     nop
    lui $a0, %hi(StartHadesCauldronSpray)
    addiu $a0, $a0, %lo(StartHadesCauldronSpray)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x3
.L801BA6A0:
    bne $s0, $v0, .L801BA734
     ori $v0, $zero, 0x29F
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x29D
    jal PlayEffectSound
     ori $a3, $zero, 0x29E
    j .L801BA734
     nop
.L801BA6C8:
    addiu $s0, $s0, -0x1E
    slti $v0, $s0, 0x3E7
    beq $v0, $zero, .L801BA734
     nop
    bne $s0, $zero, .L801BA714
     ori $v0, $zero, 0x44
    lui $a0, %hi(StartHadesSmokeCloud)
    addiu $a0, $a0, %lo(StartHadesSmokeCloud)
    jal StartEffectTask
     nop
    lui $a0, %hi(StartHadesTargetRings)
    addiu $a0, $a0, %lo(StartHadesTargetRings)
    jal StartEffectTask
     nop
    lui $a0, %hi(ShowHadesHits)
    addiu $a0, $a0, %lo(ShowHadesHits)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x44
.L801BA714:
    bne $s0, $v0, .L801BA734
     nop
    lui $a0, %hi(LightenHadesStage)
    addiu $a0, $a0, %lo(LightenHadesStage)
    jal StartEffectTask
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801BA734:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801BA744:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_hades 801BA75C SetUpHadesScene
# WHAT IT DOES: A task that makes the summon ready: where it stands, which way it looks, its palettes and its camera.
# HOW: The summon's space lies 5500 from the middle of the targets, on the side of the actor that called it, and looks at them. The 15
#      palettes hold the same 15 colours, each palette one place further.
# Entry: nothing; the running task. Exit: the task ends at once; the one that runs the summon and the camera's go on.
.section .text.SetUpHadesScene, "ax", @progbits
.globl SetUpHadesScene
SetUpHadesScene:
    addiu $sp, $sp, -0x38
    lui $a0, %hi(RunHadesSummon)
    addiu $a0, $a0, %lo(RunHadesSummon)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lui $a0, %hi(summon_targets)
    lw $a0, %lo(summon_targets)($a0)
    jal GetTargetsCentre
     addiu $a1, $s1, 0x4
    lui $a0, %hi(summon_turn)
    addiu $a0, $a0, %lo(summon_turn)
    lui $s0, %hi(hades_matrix)
    addiu $s0, $s0, %lo(hades_matrix)
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    ori $v0, $zero, 0xE00
    sw $v0, 0x18($sp)
    sw $v0, 0x14($sp)
    jal ScaleMatrix
     sw $v0, 0x10($sp)
    lui $a0, %hi(summon_caller)
    lw $a0, %lo(summon_caller)($a0)
    addiu $v0, $zero, -0x681
    lui $at, %hi(D_801F794C)
    sw $zero, %lo(D_801F794C)($at)
    lui $at, %hi(D_801F7950)
    sw $v0, %lo(D_801F7950)($at)
    lui $at, %hi(D_801F7954)
    sw $zero, %lo(D_801F7954)($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lh $v1, 0x8($s1)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    slt $v0, $v1, $v0
    bne $v0, $zero, .L801BA86C
     addiu $v0, $v1, 0x157C
    ori $v0, $zero, 0x800
    lui $at, %hi(D_801F0CA2)
    sh $v0, %lo(D_801F0CA2)($at)
    lh $v0, 0x8($s1)
    nop
    addiu $v0, $v0, -0x157C
.L801BA86C:
    lui $at, %hi(D_801F0C7C)
    sw $v0, %lo(D_801F0C7C)($at)
    lui $a0, %hi(summon_turn)
    addiu $a0, $a0, %lo(summon_turn)
    lui $a1, %hi(summon_space)
    addiu $a1, $a1, %lo(summon_space)
    jal RotMatrixYXZ
     nop
    addiu $a0, $sp, 0x20
    lui $a1, %hi(ground_matrix)
    addiu $a1, $a1, %lo(ground_matrix)
    ori $v0, $zero, 0x64
    sh $zero, 0x20($sp)
    sh $v0, 0x22($sp)
    jal RotMatrixYXZ
     sh $zero, 0x24($sp)
    lui $t2, %hi(cauldron_colours)
    addiu $t2, $t2, %lo(cauldron_colours)
    addu $a3, $zero, $zero
    lui $t4, %hi(cauldron_palettes)
    addiu $t4, $t4, %lo(cauldron_palettes)
    lui $t3, 0x8888
    ori $t3, $t3, 0x8889
    addu $t0, $zero, $zero
.L801BA8CC:
    lhu $t1, 0x0($t2)
    addiu $t2, $t2, 0x2
    addu $a1, $zero, $zero
    addu $a2, $t4, $zero
    lui $at, %hi(cauldron_palettes)
    addiu $at, $at, %lo(cauldron_palettes)
    addu $at, $at, $t0
    sh $zero, 0x0($at)
.L801BA8EC:
    addu $a0, $a1, $a3
    mult $a0, $t3
    addiu $a1, $a1, 0x1
    sra $v1, $a0, 31
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    subu $a0, $a0, $v1
    sll $a0, $a0, 1
    addu $a0, $a0, $a2
    sh $t1, 0x2($a0)
    slti $v0, $a1, 0xF
    bne $v0, $zero, .L801BA8EC
     addiu $a2, $a2, 0x20
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0xF
    bne $v0, $zero, .L801BA8CC
     addiu $t0, $t0, 0x20
    lui $a0, %hi(camera_script)
    addiu $a0, $a0, %lo(camera_script)
    lui $a2, %hi(summon_caller)
    lw $a2, %lo(summon_caller)($a2)
    lui $a1, %hi(summon_space)
    addiu $a1, $a1, %lo(summon_space)
    jal StartHadesCameraScript
     nop
    lw $ra, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_hades 801BA978 PrepareHadesScene
# WHAT IT DOES: Starts the summon.
# HOW: Hands the summon's pictures over to the texture memory; the dust and smoke use their place from then on.
# Entry: the targets as bits, the actor that calls. Exit: nothing.
.section .text.PrepareHadesScene, "ax", @progbits
.globl PrepareHadesScene
PrepareHadesScene:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    sw $s1, 0x14($sp)
    lui $s1, %hi(loaded_pictures)
    addiu $s1, $s1, %lo(loaded_pictures)
    addu $a0, $s1, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x1C($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(SetUpHadesScene)
    addiu $a0, $a0, %lo(SetUpHadesScene)
    jal StartEffectTask
     nop
    lui $at, %hi(particles)
    sw $s1, %lo(particles)($at)
    lui $at, %hi(summon_targets)
    sw $s0, %lo(summon_targets)($at)
    lui $at, %hi(summon_caller)
    sw $s2, %lo(summon_caller)($at)
    lui $at, %hi(summon_over)
    sw $zero, %lo(summon_over)($at)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
