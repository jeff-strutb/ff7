# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_alex 801B5C14 RaiseAlexander
# WHAT IT DOES: Lets the summon rise out of the ground.
# HOW: For 40 frames it comes up from 20000 below, fast at first and slower at the end; in the first 30 it also grows from half to full size
#      and becomes solid. In frames 30 to 39 it trembles along z more and more. Then it sinks by 200 for five frames.
# Entry: nothing; the running task counts the frames. Exit: place, size and transparency of the summon.
.section .text.RaiseAlexander, "ax", @progbits
.globl RaiseAlexander
RaiseAlexander:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B5E80
     addu $s1, $v0, $v1
    lhu $a1, 0x2($s1)
    nop
    addiu $v0, $a1, -0x1E
    sltiu $v0, $v0, 0xA
    beq $v0, $zero, .L801B5CF4
     sll $v0, $a1, 16
    sra $v0, $v0, 16
    addiu $v1, $v0, -0x1E
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $a0, $v0, $v1
    andi $v0, $a1, 0x1
    beq $v0, $zero, .L801B5CC4
     sll $v0, $a0, 5
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $v1, %hi(D_801EDB4C)
    lhu $v1, %lo(D_801EDB4C)($v1)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_80153D24)
    sh $v1, %lo(D_80153D24)($at)
    j .L801B5D08
     nop
.L801B5CC4:
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $v1, %hi(D_801EDB4C)
    lhu $v1, %lo(D_801EDB4C)($v1)
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    lui $at, %hi(D_80153D24)
    sh $v1, %lo(D_80153D24)($at)
    j .L801B5D08
     nop
.L801B5CF4:
    lui $v0, %hi(D_801EDB4C)
    lhu $v0, %lo(D_801EDB4C)($v0)
    nop
    lui $at, %hi(D_80153D24)
    sh $v0, %lo(D_80153D24)($at)
.L801B5D08:
    lh $a0, 0x2($s1)
    nop
    slti $v0, $a0, 0x1E
    beq $v0, $zero, .L801B5D98
     lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    addiu $v0, $a0, 0x1
    sll $v0, $v0, 12
    mult $v0, $v1
    addu $s0, $zero, $zero
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 4
    sra $v0, $v0, 31
    subu $a0, $v1, $v0
    ori $v0, $zero, 0x1000
    subu $a0, $v0, $a0
.L801B5D4C:
    bgez $a0, .L801B5D58
     addu $v0, $a0, $zero
    addiu $v0, $a0, 0x3
.L801B5D58:
    jal rsin
     sra $a0, $v0, 2
    addu $a0, $v0, $zero
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x2
    bne $v0, $zero, .L801B5D4C
     ori $v1, $zero, 0x1000
    subu $a0, $v1, $a0
    sll $v0, $a0, 11
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x800
    subu $v1, $v1, $a0
    lui $at, %hi(D_80153BBE)
    sh $v0, %lo(D_80153BBE)($at)
    lui $at, %hi(D_80153BCC)
    sh $v1, %lo(D_80153BCC)($at)
.L801B5D98:
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x28
    beq $v0, $zero, .L801B5E40
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    addiu $v1, $v1, 0x1
    sll $v1, $v1, 12
    mult $v1, $v0
    addu $s0, $zero, $zero
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 4
    subu $a0, $v0, $v1
    ori $v0, $zero, 0x1000
    subu $a0, $v0, $a0
.L801B5DD8:
    bgez $a0, .L801B5DE4
     addu $v0, $a0, $zero
    addiu $v0, $a0, 0x3
.L801B5DE4:
    jal rsin
     sra $a0, $v0, 2
    addu $a0, $v0, $zero
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x2
    bne $v0, $zero, .L801B5DD8
     nop
    ori $v0, $zero, 0x1000
    subu $a0, $v0, $a0
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x4E20
    lui $at, %hi(D_80153D22)
    sh $v0, %lo(D_80153D22)($at)
    j .L801B5E70
     nop
.L801B5E40:
    addiu $v1, $v1, -0x28
    slti $v0, $v1, 0x5
    bne $v0, $zero, .L801B5E58
     addiu $v0, $zero, -0x1
    j .L801B5E80
     sh $v0, 0x0($s1)
.L801B5E58:
    lui $v1, %hi(D_80153D22)
    addiu $v1, $v1, %lo(D_80153D22)
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0xC8
    sh $v0, 0x0($v1)
.L801B5E70:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B5E80:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_alex 801B5E98 RunAlexanderScene
# WHAT IT DOES: The timetable of the summon: starts every part of it at its frame.
# HOW: The frames are counted in sections, each taking its length from the count: the ground breaks, the summon rises, pieces and puffs fall from it,
#      the puffs fly apart where it stands, the jets, the two rays, the flash and its spokes, the dome with 40 pieces and 100 cracks at random
#      places, the last sprite. At the end the stage comes back and all targets are hit. In every frame it also works out the view of the summon's
#      own space.
# Entry: nothing; the running task counts the frames. Exit: the matrix summon_view, the tasks it starts.
.section .text.RunAlexanderScene, "ax", @progbits
.globl RunAlexanderScene
RunAlexanderScene:
    addiu $sp, $sp, -0x40
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a1, %hi(summon_space)
    addiu $a1, $a1, %lo(summon_space)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a2, %hi(summon_view)
    addiu $a2, $a2, %lo(summon_view)
    sw $s0, 0x18($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x3C($sp)
    sw $fp, 0x38($sp)
    sw $s7, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sll $v0, $v0, 5
    jal CompMatrix
     addu $fp, $v0, $s0
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B6A7C
     ori $v0, $zero, 0x69
    lh $v1, 0x2($fp)
    nop
    bne $v1, $v0, .L801B5F3C
     ori $a0, $zero, 0x400
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0x32
.L801B5F3C:
    lh $s3, 0x2($fp)
    nop
    slti $v0, $s3, 0x5
    bne $v0, $zero, .L801B6A6C
     addiu $s3, $s3, -0x5
    slti $v0, $s3, 0xA
    beq $v0, $zero, .L801B5FB8
     nop
    bne $s3, $zero, .L801B6A6C
     nop
    lui $a0, %hi(RunAlexanderGround)
    addiu $a0, $a0, %lo(RunAlexanderGround)
    jal StartEffectTask
     nop
    lui $a0, %hi(StartAlexanderSmoke)
    addiu $a0, $a0, %lo(StartAlexanderSmoke)
    jal StartEffectTask
     nop
    lui $a0, %hi(ShakeAlexanderCamera)
    addiu $a0, $a0, %lo(ShakeAlexanderCamera)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x20F
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x20D
    jal PlayEffectSound
     ori $a3, $zero, 0x20E
    j .L801B6A6C
     nop
.L801B5FB8:
    addiu $s3, $s3, -0xA
    slti $v0, $s3, 0x1E
    beq $v0, $zero, .L801B6050
     ori $v0, $zero, 0x1C
    bne $s3, $v0, .L801B6010
     ori $v0, $zero, 0x1D
    jal NewEffectMessage
     ori $a0, $zero, 0x1
    addu $v1, $v0, $zero
    ori $v0, $zero, 0x4E20
    sh $zero, 0x4($v1)
    sh $v0, 0x6($v1)
    lui $v0, %hi(D_801EDB4C)
    lhu $v0, %lo(D_801EDB4C)($v0)
    nop
    sh $v0, 0x8($v1)
    lui $v0, %hi(D_801EDB52)
    lhu $v0, %lo(D_801EDB52)($v0)
    nop
    addiu $v0, $v0, 0x800
    sh $v0, 0x10($v1)
    ori $v0, $zero, 0x1D
.L801B6010:
    bne $s3, $v0, .L801B6A6C
     ori $v0, $zero, 0x1000
    lui $a0, %hi(RaiseAlexander)
    addiu $a0, $a0, %lo(RaiseAlexander)
    lui $at, %hi(D_80153BE2)
    sb $zero, %lo(D_80153BE2)($at)
    lui $at, %hi(D_80153BE1)
    sb $zero, %lo(D_80153BE1)($at)
    lui $at, %hi(D_80153BE0)
    sb $zero, %lo(D_80153BE0)($at)
    lui $at, %hi(D_80153BCC)
    sh $v0, %lo(D_80153BCC)($at)
    jal StartEffectTask
     nop
    j .L801B6A6C
     nop
.L801B6050:
    addiu $s3, $s3, -0x1E
    slti $v0, $s3, 0x1E
    bne $v0, $zero, .L801B6A6C
     addiu $s3, $s3, -0x1E
    slti $v0, $s3, 0x1E
    beq $v0, $zero, .L801B60B0
     nop
    bne $s3, $zero, .L801B6088
     ori $v0, $zero, 0xA
    lui $a0, %hi(StartAlexanderFallingPieces)
    addiu $a0, $a0, %lo(StartAlexanderFallingPieces)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0xA
.L801B6088:
    bne $s3, $v0, .L801B6A6C
     ori $v0, $zero, 0x212
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x210
    jal PlayEffectSound
     ori $a3, $zero, 0x211
    j .L801B6A6C
     nop
.L801B60B0:
    addiu $s3, $s3, -0x1E
    slti $v0, $s3, 0x28
    beq $v0, $zero, .L801B60E0
     nop
    bne $s3, $zero, .L801B6A6C
     nop
    lui $a0, %hi(StartAlexanderBodySmoke)
    addiu $a0, $a0, %lo(StartAlexanderBodySmoke)
    jal StartEffectTask
     nop
    j .L801B6A6C
     nop
.L801B60E0:
    addiu $s3, $s3, -0x28
    slti $v0, $s3, 0xA
    bne $v0, $zero, .L801B6A6C
     addiu $s3, $s3, -0xA
    slti $v0, $s3, 0x23
    beq $v0, $zero, .L801B6318
     ori $v0, $zero, 0x18
    bne $s3, $v0, .L801B62F0
     nop
    lui $a0, %hi(ShakeAlexanderCameraStep)
    addiu $a0, $a0, %lo(ShakeAlexanderCameraStep)
    jal StartEffectTask
     addu $s5, $zero, $zero
    lui $s6, 0x6666
    ori $s6, $s6, 0x6667
    sll $v1, $s5, 12
.L801B6120:
    mult $v1, $s6
    addu $s4, $zero, $zero
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $s7, $v0, $v1
.L801B6138:
    lui $a0, %hi(RunAlexanderBlownSmoke)
    addiu $a0, $a0, %lo(RunAlexanderBlownSmoke)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s2, $v0, $v1
    lui $v1, 0xA0A0
    ori $v1, $v1, 0xA0A1
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $s1, $s7, $v0
    jal rsin
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 5
    lui $at, %hi(landing_puff_places)
    addiu $at, $at, %lo(landing_puff_places)
    addu $at, $at, $s4
    lhu $a1, 0x0($at)
    sra $v1, $v1, 12
    sh $zero, 0x6($s2)
    addu $a1, $a1, $v1
    jal rcos
     sh $a1, 0x4($s2)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 5
    lui $at, %hi(D_801EE16C)
    addiu $at, $at, %lo(D_801EE16C)
    addu $at, $at, $s4
    lhu $v0, 0x0($at)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x8($s2)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    addu $a0, $s1, $zero
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 4
    subu $a1, $a1, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    addu $v1, $v1, $a1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    jal rsin
     addiu $s0, $v0, 0x32
    mult $s0, $v0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0xC($s2)
    mult $v0, $s6
    addu $a0, $s1, $zero
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 3
    subu $a1, $a1, $v1
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1E
    subu $v0, $zero, $v0
    jal rcos
     sh $v0, 0xE($s2)
    mult $s0, $v0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x10($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B62C0
     addiu $s4, $s4, 0x8
    addiu $v0, $v1, 0x1FFF
.L801B62C0:
    sra $v0, $v0, 13
    sll $v0, $v0, 13
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x2000
    sh $v0, 0x18($s2)
    slti $v0, $s4, 0x10
    bne $v0, $zero, .L801B6138
     nop
    addiu $s5, $s5, 0x1
    slti $v0, $s5, 0x14
    bne $v0, $zero, .L801B6120
     sll $v1, $s5, 12
.L801B62F0:
    bne $s3, $zero, .L801B6A6C
     ori $v0, $zero, 0x215
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x213
    jal PlayEffectSound
     ori $a3, $zero, 0x214
    j .L801B6A6C
     nop
.L801B6318:
    addiu $s3, $s3, -0x23
    slti $v0, $s3, 0x19
    beq $v0, $zero, .L801B6348
     nop
    bne $s3, $zero, .L801B6A6C
     nop
    lui $a0, %hi(StartAlexanderSparks)
    addiu $a0, $a0, %lo(StartAlexanderSparks)
    jal StartEffectTask
     nop
    j .L801B6A6C
     nop
.L801B6348:
    addiu $s3, $s3, -0x19
    slti $v0, $s3, 0x1E
    beq $v0, $zero, .L801B65D8
     nop
    bne $s3, $zero, .L801B637C
     ori $v0, $zero, 0x1
    lui $a0, %hi(alexander_light_textures)
    addiu $a0, $a0, %lo(alexander_light_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    ori $v0, $zero, 0x1
.L801B637C:
    bne $s3, $v0, .L801B63A4
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x7
    addu $v1, $v0, $zero
    ori $v0, $zero, 0x1
    sh $v0, 0x10($v1)
    lui $v0, %hi(alexander_textures)
    addiu $v0, $v0, %lo(alexander_textures)
    sw $v0, 0xC($v1)
.L801B63A4:
    bne $s3, $zero, .L801B6A6C
     nop
    lui $s4, %hi(RunAlexanderRay)
    addiu $s4, $s4, %lo(RunAlexanderRay)
    jal StartEffectTask
     addu $a0, $s4, $zero
    sll $v0, $v0, 5
    lui $s5, %hi(effect_tasks)
    addiu $s5, $s5, %lo(effect_tasks)
    addu $s2, $v0, $s5
    jal func_80042DA8
     sh $zero, 0x0($s2)
    andi $v0, $v0, 0xFFF
    addu $s1, $v0, $zero
    ori $s6, $zero, 0x77
    sh $s1, 0x4($s2)
    jal func_80042DA8
     sh $s6, 0xC($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B6400
     sra $v0, $v0, 11
    addiu $v0, $v1, 0x7FF
    sra $v0, $v0, 11
.L801B6400:
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x400
    jal func_80042DA8
     sh $v0, 0x6($s2)
    bgez $v0, .L801B6420
     addu $v1, $v0, $zero
    addiu $v1, $v0, 0x1FFF
.L801B6420:
    lui $s3, 0x8888
    ori $s3, $s3, 0x8889
    sra $v1, $v1, 13
    sll $v1, $v1, 13
    subu $v1, $v0, $v1
    addiu $v1, $v1, 0x1000
    subu $v1, $zero, $v1
    mult $v1, $s3
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0xE($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B646C
     lui $s0, 0x1062
    addiu $v0, $v1, 0xFF
.L801B646C:
    sra $v0, $v0, 8
    sll $v0, $v0, 8
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x180
    jal func_80042DA8
     sh $v0, 0x8($s2)
    ori $s0, $s0, 0x4DD3
    mult $v0, $s0
    addu $a0, $s4, $zero
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 6
    subu $a1, $a1, $v1
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x3E8
    jal StartEffectTask
     sh $v0, 0x18($s2)
    sll $v0, $v0, 5
    addu $s2, $v0, $s5
    ori $v0, $zero, 0x1
    jal func_80042DA8
     sh $v0, 0x0($s2)
    andi $v0, $v0, 0x7FF
    addu $v0, $s1, $v0
    addiu $v0, $v0, 0x400
    sh $v0, 0x4($s2)
    jal func_80042DA8
     sh $s6, 0xC($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B6504
     sra $v0, $v0, 11
    addiu $v0, $v1, 0x7FF
    sra $v0, $v0, 11
.L801B6504:
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x400
    jal func_80042DA8
     sh $v0, 0x6($s2)
    bgez $v0, .L801B6524
     addu $v1, $v0, $zero
    addiu $v1, $v0, 0x1FFF
.L801B6524:
    sra $v1, $v1, 13
    sll $v1, $v1, 13
    subu $v1, $v0, $v1
    addiu $v1, $v1, 0x1000
    mult $v1, $s3
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0xE($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B6568
     sra $v0, $v0, 8
    addiu $v0, $v1, 0xFF
    sra $v0, $v0, 8
.L801B6568:
    sll $v0, $v0, 8
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x180
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0x8($s2)
    mult $v0, $s0
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x216
    ori $a3, $zero, 0x217
    sra $v1, $v0, 31
    mfhi $t0
    sra $t0, $t0, 6
    subu $t0, $t0, $v1
    sll $v1, $t0, 5
    subu $v1, $v1, $t0
    sll $v1, $v1, 2
    addu $v1, $v1, $t0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x3E8
    sh $v0, 0x18($s2)
    ori $v0, $zero, 0x218
    jal PlayEffectSound
     sw $v0, 0x10($sp)
    j .L801B6A6C
     nop
.L801B65D8:
    addiu $s3, $s3, -0x1E
    slti $v0, $s3, 0x5
    beq $v0, $zero, .L801B662C
     nop
    bne $s3, $zero, .L801B6A6C
     nop
    lui $a0, %hi(RunAlexanderFlash)
    addiu $a0, $a0, %lo(RunAlexanderFlash)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s2, $v0, $s0
    lui $a0, %hi(StartAlexanderBeams)
    addiu $a0, $a0, %lo(StartAlexanderBeams)
    ori $v0, $zero, 0x1388
    sh $zero, 0x4($s2)
    sh $zero, 0x6($s2)
    jal StartEffectTask
     sh $v0, 0x8($s2)
    j .L801B6A6C
     nop
.L801B662C:
    addiu $s3, $s3, -0x5
    slti $v0, $s3, 0x14
    beq $v0, $zero, .L801B69BC
     nop
    bne $s3, $zero, .L801B698C
     ori $v0, $zero, 0x13
    lui $a0, %hi(RunAlexanderBlast)
    addiu $a0, $a0, %lo(RunAlexanderBlast)
    jal StartEffectTask
     addu $s5, $zero, $zero
    lui $s4, 0x1B4E
    ori $s4, $s4, 0x81B5
.L801B665C:
    lui $a0, %hi(RunAlexanderBlastPiece)
    addiu $a0, $a0, %lo(RunAlexanderBlastPiece)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s2, $v0, $v1
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x0($s2)
    jal func_80042DA8
     andi $s1, $v0, 0xFFF
    lui $v1, 0x7482
    ori $v1, $v1, 0x296B
    mult $v0, $v1
    addu $a0, $s1, $zero
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 11
    subu $a1, $a1, $v1
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $a1, $v1, 4
    subu $a1, $a1, $v1
    sll $v1, $a1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    jal rsin
     addiu $s0, $v0, 0x1F4
    mult $s0, $v0
    addu $a0, $s1, $zero
    sh $zero, 0x6($s2)
    mflo $v0
    sra $v0, $v0, 12
    jal rcos
     sh $v0, 0x4($s2)
    mult $s0, $v0
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x1388
    jal func_80042DA8
     sh $v0, 0x8($s2)
    mult $v0, $s4
    sra $a0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x64
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0xE($s2)
    mult $v0, $s4
    sra $a0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xC8
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0x1A($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B67B8
     addiu $s5, $s5, 0x1
    addiu $v0, $v1, 0x1FF
.L801B67B8:
    sra $v0, $v0, 9
    sll $v0, $v0, 9
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x50
    jal func_80042DA8
     sh $v0, 0x18($s2)
    lui $v1, 0xFF
    ori $v1, $v1, 0xFFFF
    and $v0, $v0, $v1
    sw $v0, 0x14($s2)
    slti $v0, $s5, 0x28
    bne $v0, $zero, .L801B665C
     nop
    addu $s5, $zero, $zero
    addu $s4, $zero, $zero
.L801B67F4:
    jal func_80042DA8
     addu $s2, $zero, $zero
    jal func_80042DA8
     andi $s1, $v0, 0xFFF
    lui $v1, 0x7482
    ori $v1, $v1, 0x296B
    mult $v0, $v1
    addu $a0, $s1, $zero
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 11
    subu $a1, $a1, $v1
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $a1, $v1, 4
    subu $a1, $a1, $v1
    sll $v1, $a1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    jal rsin
     addiu $s0, $v0, 0x1F4
    mult $s0, $v0
    addu $a0, $s1, $zero
    lui $v1, %hi(ground_crack_middle)
    lw $v1, %lo(ground_crack_middle)($v1)
    mflo $v0
    sra $v0, $v0, 12
    jal rcos
     sh $v0, 0x0($v1)
    mult $s0, $v0
    addu $s0, $s4, $zero
    lui $v1, %hi(ground_crack_middle)
    lw $v1, %lo(ground_crack_middle)($v1)
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x1388
    sh $v0, 0x4($v1)
.L801B688C:
    jal func_80042DA8
     addiu $s2, $s2, 0x1
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    addiu $a1, $s1, 0x200
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    addu $s1, $a1, $v0
    jal rsin
     addu $a0, $s1, $zero
    lui $v1, %hi(ground_crack_middle)
    lw $v1, %lo(ground_crack_middle)($v1)
    nop
    lhu $a1, 0x0($v1)
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    sra $v1, $v1, 12
    lui $at, %hi(D_801F1C2A)
    addiu $at, $at, %lo(D_801F1C2A)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
    addu $a1, $a1, $v1
    lui $at, %hi(ground_cracks)
    addiu $at, $at, %lo(ground_cracks)
    addu $at, $at, $s0
    sh $a1, 0x0($at)
    jal rcos
     addu $a0, $s1, $zero
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lui $v0, %hi(ground_crack_middle)
    lw $v0, %lo(ground_crack_middle)($v0)
    sll $v1, $v1, 3
    lhu $v0, 0x4($v0)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    lui $at, %hi(D_801F1C2C)
    addiu $at, $at, %lo(D_801F1C2C)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    slti $v0, $s2, 0x3
    bne $v0, $zero, .L801B688C
     addiu $s0, $s0, 0x8
    addiu $s5, $s5, 0x1
    slti $v0, $s5, 0x64
    bne $v0, $zero, .L801B67F4
     addiu $s4, $s4, 0x18
    lui $a0, %hi(DrawAlexanderDarkTriangles)
    addiu $a0, $a0, %lo(DrawAlexanderDarkTriangles)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x13
.L801B698C:
    bne $s3, $v0, .L801B6A6C
     nop
    jal WaitForEffectLoad
     nop
    lui $a0, %hi(alexander_textures)
    addiu $a0, $a0, %lo(alexander_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    j .L801B6A6C
     nop
.L801B69BC:
    addiu $s3, $s3, -0x14
    slti $v0, $s3, 0x15
    beq $v0, $zero, .L801B6A20
     nop
    bne $s3, $zero, .L801B69E8
     ori $v0, $zero, 0x2
    lui $a0, %hi(RunAlexanderExplosionPicture)
    addiu $a0, $a0, %lo(RunAlexanderExplosionPicture)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x2
.L801B69E8:
    bne $s3, $v0, .L801B69FC
     ori $v0, $zero, 0x13
    jal FadeScreenToWhite
     ori $a0, $zero, 0xA
    ori $v0, $zero, 0x13
.L801B69FC:
    bne $s3, $v0, .L801B6A6C
     nop
    addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0x1
    jal NewEffectMessage
     ori $a0, $zero, 0x2
    j .L801B6A6C
     nop
.L801B6A20:
    lui $at, %hi(stage_hide_flags)
    sb $zero, %lo(stage_hide_flags)($at)
    jal FadeScreenFromWhite
     ori $a0, $zero, 0x8
    addu $s5, $zero, $zero
.L801B6A34:
    lui $v0, %hi(summon_targets)
    lw $v0, %lo(summon_targets)($v0)
    nop
    srav $v0, $v0, $s5
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B6A58
     nop
    jal ShowTargetHit
     addu $a0, $s5, $zero
.L801B6A58:
    addiu $s5, $s5, 0x1
    slti $v0, $s5, 0xA
    bne $v0, $zero, .L801B6A34
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($fp)
.L801B6A6C:
    lhu $v0, 0x2($fp)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($fp)
.L801B6A7C:
    lw $ra, 0x3C($sp)
    lw $fp, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_alex 801B6AB0 StartAlexanderScene
# WHAT IT DOES: Starts the summon.
# HOW: The summon stands 5000 away from the middle of the targets, on the side of the actor that called it, and is
#      turned round for one of the two sides. One of two camera scripts is taken by chance. Then the timetable starts and a part of the stage
#      is hidden.
# Entry: the targets as bits, the actor that called it. Exit: the matrix of the summon's own space.
.section .text.StartAlexanderScene, "ax", @progbits
.globl StartAlexanderScene
StartAlexanderScene:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(alexander_textures)
    addiu $a0, $a0, %lo(alexander_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x20($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    lui $at, %hi(summon_targets)
    sw $a0, %lo(summon_targets)($at)
    jal GetTargetsCentre
     addiu $a1, $sp, 0x10
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    lh $v1, 0x14($sp)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    slt $v0, $v1, $v0
    beq $v0, $zero, .L801B6B44
     ori $v0, $zero, 0x800
    lui $at, %hi(D_801EDB52)
    sh $v0, %lo(D_801EDB52)($at)
    j .L801B6B48
     addiu $v0, $v1, 0x1388
.L801B6B44:
    addiu $v0, $v1, -0x1388
.L801B6B48:
    lui $at, %hi(D_801EDB4C)
    sw $v0, %lo(D_801EDB4C)($at)
    lui $a0, %hi(summon_turn)
    addiu $a0, $a0, %lo(summon_turn)
    lui $s0, %hi(summon_space)
    addiu $s0, $s0, %lo(summon_space)
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    jal ParticlesClear
     nop
    lui $a0, %hi(RunAlexanderParticles)
    addiu $a0, $a0, %lo(RunAlexanderParticles)
    jal StartEffectTask
     nop
    jal func_80042DA8
     nop
    andi $v0, $v0, 0x100
    lui $a0, %hi(alexander_camera_script_b)
    addiu $a0, $a0, %lo(alexander_camera_script_b)
    beq $v0, $zero, .L801B6BA4
     addu $a1, $s0, $zero
    lui $a0, %hi(alexander_camera_script_a)
    addiu $a0, $a0, %lo(alexander_camera_script_a)
.L801B6BA4:
    jal CameraScriptStart
     addu $a2, $s1, $zero
    lui $a0, %hi(RunAlexanderScene)
    addiu $a0, $a0, %lo(RunAlexanderScene)
    jal StartEffectTask
     nop
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    nop
    ori $v0, $v0, 0x8
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
