# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut 801B31D8 RunBahamutScene
# WHAT IT DOES: The timetable of the summon: starts every part of it at its frame.
# HOW: The frames are counted in sections, each taking its length from the count. The stage goes dark and is hidden; the sky opens and
#      flashes; the whirl brings the summon down; the stage comes back at half its light; light gathers before the summon's mouth, the
#      beam goes out, and for fifteen frames bursts go off, with a ball of fire, a blast wave and a flash together in every other of the
#      first ten. Then all targets are hit, and 30 frames later the stage is bright again. In every frame it also works out the view of the
#      summon's own space.
# Entry: nothing; the running task counts the frames. Exit: the matrix summon_view, the tasks it starts.
.section .text.RunBahamutScene, "ax", @progbits
.globl RunBahamutScene
RunBahamutScene:
    addiu $sp, $sp, -0x30
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a1, %hi(summon_space)
    addiu $a1, $a1, %lo(summon_space)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a2, %hi(summon_view)
    addiu $a2, $a2, %lo(summon_view)
    sw $s3, 0x24($sp)
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    jal CompMatrix
     addu $s4, $v0, $s3
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B37D4
     nop
    lh $s1, 0x2($s4)
    nop
    slti $v0, $s1, 0xA
    beq $v0, $zero, .L801B32A8
     nop
    bne $s1, $zero, .L801B3280
     ori $v0, $zero, 0x9
    ori $a0, $zero, 0x1000
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0x5
    ori $v0, $zero, 0x9
.L801B3280:
    bne $s1, $v0, .L801B37C4
     nop
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    nop
    ori $v0, $v0, 0x7
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
    j .L801B37C4
     nop
.L801B32A8:
    addiu $s1, $s1, -0xA
    slti $v0, $s1, 0x2D
    beq $v0, $zero, .L801B3304
     nop
    bne $s1, $zero, .L801B37C4
     nop
    lui $a0, %hi(StartBahamutFlashes)
    addiu $a0, $a0, %lo(StartBahamutFlashes)
    jal StartEffectTask
     nop
    lui $a0, %hi(DrawBahamutSky)
    addiu $a0, $a0, %lo(DrawBahamutSky)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x27E
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x27C
    jal PlayEffectSound
     ori $a3, $zero, 0x27D
    j .L801B37C4
     nop
.L801B3304:
    addiu $s1, $s1, -0x2D
    slti $v0, $s1, 0x1E
    bne $v0, $zero, .L801B37C4
     addiu $s1, $s1, -0x1E
    slti $v0, $s1, 0xA
    beq $v0, $zero, .L801B3340
     nop
    bne $s1, $zero, .L801B37C4
     nop
    lui $a0, %hi(DrawBahamutWind)
    addiu $a0, $a0, %lo(DrawBahamutWind)
    jal StartEffectTask
     nop
    j .L801B37C4
     nop
.L801B3340:
    addiu $s1, $s1, -0xA
    slti $v0, $s1, 0x3C
    beq $v0, $zero, .L801B3378
     ori $v0, $zero, 0x32
    bne $s1, $v0, .L801B37C4
     ori $v0, $zero, 0x281
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x27F
    jal PlayEffectSound
     ori $a3, $zero, 0x280
    j .L801B37C4
     nop
.L801B3378:
    addiu $s1, $s1, -0x3C
    slti $v0, $s1, 0x37
    beq $v0, $zero, .L801B341C
     nop
    bne $s1, $zero, .L801B33AC
     ori $v0, $zero, 0x36
    jal NewEffectMessage
     ori $a0, $zero, 0x7
    lui $v1, %hi(bahamut_textures)
    addiu $v1, $v1, %lo(bahamut_textures)
    sh $zero, 0x10($v0)
    sw $v1, 0xC($v0)
    ori $v0, $zero, 0x36
.L801B33AC:
    bne $s1, $v0, .L801B33D4
     nop
    jal WaitForEffectLoad
     nop
    lui $a0, %hi(bahamut_textures)
    addiu $a0, $a0, %lo(bahamut_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
.L801B33D4:
    bne $s1, $zero, .L801B37C4
     ori $a0, $zero, 0x800
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    nop
    andi $v0, $v0, 0xF8
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0x37
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    j .L801B37C4
     nop
.L801B341C:
    addiu $s1, $s1, -0x37
    slti $v0, $s1, 0x23
    bne $v0, $zero, .L801B37C4
     addiu $s1, $s1, -0x23
    slti $v0, $s1, 0x28
    beq $v0, $zero, .L801B3494
     ori $s0, $zero, 0xA
    bne $s1, $s0, .L801B3454
     ori $v0, $zero, 0x5
    lui $a0, %hi(DrawBahamutCharge)
    addiu $a0, $a0, %lo(DrawBahamutCharge)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x5
.L801B3454:
    bne $s1, $v0, .L801B346C
     nop
    lui $a0, %hi(StartBahamutStreaks)
    addiu $a0, $a0, %lo(StartBahamutStreaks)
    jal StartEffectTask
     nop
.L801B346C:
    bne $s1, $s0, .L801B37C4
     ori $v0, $zero, 0x284
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x282
    jal PlayEffectSound
     ori $a3, $zero, 0x283
    j .L801B37C4
     nop
.L801B3494:
    addiu $s1, $s1, -0x28
    slti $v0, $s1, 0x5
    beq $v0, $zero, .L801B34D4
     nop
    bne $s1, $zero, .L801B37C4
     nop
    lui $a0, %hi(DrawBahamutBreath)
    addiu $a0, $a0, %lo(DrawBahamutBreath)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s2, $v0, $s3
    sh $zero, 0x10($s2)
    sh $zero, 0xE($s2)
    j .L801B37C4
     sh $zero, 0xC($s2)
.L801B34D4:
    addiu $s1, $s1, -0x5
    slti $v0, $s1, 0xF
    bne $v0, $zero, .L801B37C4
     addiu $s1, $s1, -0xF
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L801B37C4
     addiu $s1, $s1, -0xA
    slti $v0, $s1, 0xF
    beq $v0, $zero, .L801B3758
     nop
    bne $s1, $zero, .L801B352C
     slti $v0, $s1, 0xA
    lui $a0, %hi(StartBahamutBombs)
    addiu $a0, $a0, %lo(StartBahamutBombs)
    jal StartEffectTask
     nop
    ori $a0, $zero, 0x64
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xF
    jal StartBahamutCameraShake
     ori $a3, $zero, 0x1E
    slti $v0, $s1, 0xA
.L801B352C:
    beq $v0, $zero, .L801B3730
     andi $v0, $s1, 0x1
    bne $v0, $zero, .L801B3730
     nop
    lui $a0, %hi(DrawBahamutBlast)
    addiu $a0, $a0, %lo(DrawBahamutBlast)
    jal StartEffectTask
     lui $s0, 0x576
    sll $v0, $v0, 5
    jal func_80042BE0
     addu $s2, $v0, $s3
    ori $s0, $s0, 0x19F1
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0xBB8
    jal func_80042BE0
     sh $v0, 0x4($s2)
    lui $v1, 0x68DB
    ori $v1, $v1, 0x8BAD
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 11
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x1388
    jal func_80042BE0
     sh $v0, 0x6($s2)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1B58
    jal func_80042BE0
     sh $v0, 0x8($s2)
    andi $v0, $v0, 0xFFF
    jal func_80042BE0
     sh $v0, 0xC($s2)
    andi $v0, $v0, 0xFFF
    jal func_80042BE0
     sh $v0, 0xE($s2)
    andi $v0, $v0, 0xFFF
    jal func_80042BE0
     sh $v0, 0x10($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B365C
     sra $v0, $v0, 7
    addiu $v0, $v1, 0x7F
    sra $v0, $v0, 7
.L801B365C:
    sll $v0, $v0, 7
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x100
    lui $a0, %hi(DrawBahamutBlastRing)
    addiu $a0, $a0, %lo(DrawBahamutBlastRing)
    sh $v0, 0x16($s2)
    jal StartEffectTask
     sh $v0, 0x14($s2)
    sll $v0, $v0, 5
    addu $s0, $v0, $s3
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    lwl $v0, 0xF($s2)
    lwr $v0, 0xC($s2)
    lwl $v1, 0x13($s2)
    lwr $v1, 0x10($s2)
    swl $v0, 0xF($s0)
    swr $v0, 0xC($s0)
    swl $v1, 0x13($s0)
    swr $v1, 0x10($s0)
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B36E0
     sra $v0, $v0, 9
    addiu $v0, $v1, 0x1FF
    sra $v0, $v0, 9
.L801B36E0:
    sll $v0, $v0, 9
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x400
    lui $a0, %hi(DrawBahamutLight)
    addiu $a0, $a0, %lo(DrawBahamutLight)
    sh $v0, 0x16($s0)
    jal StartEffectTask
     sh $v0, 0x14($s0)
    sll $v0, $v0, 5
    addu $s0, $v0, $s3
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    ori $v0, $zero, 0x1000
    sh $v0, 0x14($s0)
.L801B3730:
    bne $s1, $zero, .L801B37C4
     ori $v0, $zero, 0x287
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x285
    jal PlayEffectSound
     ori $a3, $zero, 0x286
    j .L801B37C4
     nop
.L801B3758:
    addiu $s1, $s1, -0xF
    slti $v0, $s1, 0x1E
    beq $v0, $zero, .L801B37AC
     addu $a0, $zero, $zero
    bne $s1, $zero, .L801B37C4
     addu $s0, $zero, $zero
.L801B3770:
    lui $v0, %hi(summon_targets)
    lw $v0, %lo(summon_targets)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B3794
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B3794:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    beq $v0, $zero, .L801B37C4
     nop
    j .L801B3770
     nop
.L801B37AC:
    jal FadeStageBrightness
     ori $a1, $zero, 0x5
    addiu $v0, $zero, -0x1
    lui $at, %hi(stage_hide_flags)
    sb $zero, %lo(stage_hide_flags)($at)
    sh $v0, 0x0($s4)
.L801B37C4:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B37D4:
    lw $ra, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_vahamut 801B3AB8 StartBahamutScene
# WHAT IT DOES: Starts the summon.
# HOW: The summon stands 10000 away from the middle of the targets, on the side of the actor that called it, and is turned round for one of the
#      two sides. The flight and the timetable start, one of two camera scripts is taken by chance, and the stage's rain is hidden.
# Entry: the targets as bits, the actor that called it. Exit: the matrix of the summon's own space.
.section .text.StartBahamutScene, "ax", @progbits
.globl StartBahamutScene
StartBahamutScene:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(bahamut_textures)
    addiu $a0, $a0, %lo(bahamut_textures)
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
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    slt $v0, $v1, $v0
    beq $v0, $zero, .L801B3B58
     addiu $v0, $v1, 0x2710
    lui $at, %hi(D_801EEE9C)
    sw $v0, %lo(D_801EEE9C)($at)
    ori $v0, $zero, 0x800
    lui $at, %hi(D_801EEE7A)
    sh $v0, %lo(D_801EEE7A)($at)
    j .L801B3B64
     nop
.L801B3B58:
    addiu $v0, $v1, -0x2710
    lui $at, %hi(D_801EEE9C)
    sw $v0, %lo(D_801EEE9C)($at)
.L801B3B64:
    lui $a0, %hi(summon_turn)
    addiu $a0, $a0, %lo(summon_turn)
    lui $s0, %hi(summon_space)
    addiu $s0, $s0, %lo(summon_space)
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    lui $a0, %hi(MoveBahamut)
    addiu $a0, $a0, %lo(MoveBahamut)
    jal StartEffectTask
     nop
    lui $a0, %hi(RunBahamutScene)
    addiu $a0, $a0, %lo(RunBahamutScene)
    jal StartEffectTask
     nop
    jal func_80042BE0
     nop
    andi $v0, $v0, 0x100
    lui $a0, %hi(bahamut_camera_script_b)
    addiu $a0, $a0, %lo(bahamut_camera_script_b)
    beq $v0, $zero, .L801B3BC0
     addu $a1, $s0, $zero
    lui $a0, %hi(bahamut_camera_script_a)
    addiu $a0, $a0, %lo(bahamut_camera_script_a)
.L801B3BC0:
    jal CameraScriptStart
     addu $a2, $s1, $zero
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
