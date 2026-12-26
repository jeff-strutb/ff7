# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_odin1 801B5088 RunOdinLanceZoom
# WHAT IT DOES: A task that takes the distance of the screen from one value to another.
# HOW: In equal steps.
# Entry: nothing; the running task has the first value, the last one and the number of frames in place, and the frame. Exit: battleViewDistance.
.section .text.RunOdinLanceZoom, "ax", @progbits
.globl RunOdinLanceZoom
RunOdinLanceZoom:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $a1, $v0, $v1
    lh $v1, 0x2($a1)
    lh $v0, 0x8($a1)
    sll $v1, $v1, 12
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B50BC
     nop
    break 7
.L801B50BC:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B50D4
     lui $at, 0x8000
    bne $v1, $at, .L801B50D4
     nop
    break 6
.L801B50D4:
    mflo $v1
    lh $a0, 0x4($a1)
    lh $v0, 0x6($a1)
    nop
    subu $v0, $v0, $a0
    mult $v0, $v1
    addiu $sp, $sp, -0x8
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    mflo $v0
    sra $v0, $v0, 12
    addu $a0, $a0, $v0
    lui $at, %hi(battleViewDistance)
    sh $a0, %lo(battleViewDistance)($at)
    bne $v1, $zero, .L801B513C
     nop
    lhu $v0, 0x2($a1)
    lh $v1, 0x8($a1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B513C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($a1)
.L801B513C:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine m_odin1 801B5148 StartOdinLanceZoom
# WHAT IT DOES: Starts the task that takes the distance of the screen from one value to another.
# HOW: The task keeps the three numbers in its place.
# Entry: the first value, the last one, the number of frames. Exit: nothing.
.section .text.StartOdinLanceZoom, "ax", @progbits
.globl StartOdinLanceZoom
StartOdinLanceZoom:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x18($sp)
    lui $a0, %hi(RunOdinLanceZoom)
    addiu $a0, $a0, %lo(RunOdinLanceZoom)
    sw $ra, 0x1C($sp)
    jal StartEffectTask
     addu $s2, $a2, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    sh $s0, 0x4($v0)
    sh $s1, 0x6($v0)
    sh $s2, 0x8($v0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_odin1 801B5D14 RunOdinLanceScene
# WHAT IT DOES: The timetable of the summon: starts every part of it at its frame.
# HOW: The frames are counted in sections, each taking its length from the count. Rain and lightning come and the stage goes dark; Odin rides in
#      with his lance and the dust rises; he throws it. The sky opens with rays of light, the stage goes white and the lance comes down: winds, a
#      ring, a flash and smoke, and the target is hit. In every frame it also works out the view of the summon's own space.
# Entry: nothing; the running task counts the frames and has the target's place. Exit: the matrix odin_lance_view_matrix, the tasks it starts.
.section .text.RunOdinLanceScene, "ax", @progbits
.globl RunOdinLanceScene
RunOdinLanceScene:
    addiu $sp, $sp, -0x38
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a1, %hi(odin_lance_summon_matrix)
    addiu $a1, $a1, %lo(odin_lance_summon_matrix)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a2, %hi(odin_lance_view_matrix)
    addiu $a2, $a2, %lo(odin_lance_view_matrix)
    sw $s0, 0x18($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sll $v0, $v0, 5
    jal CompMatrix
     addu $s5, $v0, $s0
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B6578
     nop
    lh $s3, 0x2($s5)
    nop
    slti $v0, $s3, 0x5
    bne $v0, $zero, .L801B6568
     addiu $s3, $s3, -0x5
    slti $v0, $s3, 0x41
    beq $v0, $zero, .L801B5E4C
     nop
    bne $s3, $zero, .L801B5DE4
     ori $v0, $zero, 0xF
    lui $a0, %hi(DrawOdinLanceCentreModel)
    addiu $a0, $a0, %lo(DrawOdinLanceCentreModel)
    jal StartEffectTask
     nop
    lui $a0, %hi(RunOdinLanceRain)
    addiu $a0, $a0, %lo(RunOdinLanceRain)
    jal StartEffectTask
     nop
    lui $a0, %hi(FlashOdinLanceLightning)
    addiu $a0, $a0, %lo(FlashOdinLanceLightning)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s2, $v0, $s0
    sh $zero, 0x0($s2)
    ori $v0, $zero, 0xF
.L801B5DE4:
    bne $s3, $v0, .L801B5E24
     nop
    lui $a0, %hi(RunOdinLanceWhirl)
    addiu $a0, $a0, %lo(RunOdinLanceWhirl)
    jal StartEffectTask
     nop
    ori $a0, $zero, 0xFF0
    jal FadeStageBrightness
     ori $a1, $zero, 0x6E
    ori $v0, $zero, 0x10
    lui $at, %hi(stage_colour_red)
    sb $v0, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_green)
    sb $v0, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
.L801B5E24:
    bne $s3, $zero, .L801B6568
     ori $v0, $zero, 0x255
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x253
    jal PlayEffectSound
     ori $a3, $zero, 0x254
    j .L801B6568
     nop
.L801B5E4C:
    addiu $s3, $s3, -0x41
    slti $v0, $s3, 0xF
    bne $v0, $zero, .L801B6568
     addiu $s3, $s3, -0xF
    slti $v0, $s3, 0xF
    beq $v0, $zero, .L801B5E88
     ori $v0, $zero, 0xE
    bne $s3, $v0, .L801B6568
     nop
    lui $a0, %hi(MoveOdinLanceRider)
    addiu $a0, $a0, %lo(MoveOdinLanceRider)
    jal StartEffectTask
     nop
    j .L801B6568
     nop
.L801B5E88:
    addiu $s3, $s3, -0xF
    slti $v0, $s3, 0xF
    beq $v0, $zero, .L801B5EC8
     nop
    bne $s3, $zero, .L801B6568
     nop
    lui $a0, %hi(MoveOdinLance)
    addiu $a0, $a0, %lo(MoveOdinLance)
    jal StartEffectTask
     nop
    lui $a0, %hi(StartOdinLanceVapour)
    addiu $a0, $a0, %lo(StartOdinLanceVapour)
    jal StartEffectTask
     nop
    j .L801B6568
     nop
.L801B5EC8:
    addiu $s3, $s3, -0xF
    slti $v0, $s3, 0xF
    bne $v0, $zero, .L801B6568
     addiu $s3, $s3, -0xF
    slti $v0, $s3, 0x3C
    beq $v0, $zero, .L801B5F18
     nop
    bne $s3, $zero, .L801B6568
     nop
    lui $a0, %hi(StartOdinLanceDust)
    addiu $a0, $a0, %lo(StartOdinLanceDust)
    jal StartEffectTask
     nop
    ori $a0, $zero, 0x21
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x256
    jal PlayEffectSound
     ori $a3, $zero, 0x257
    j .L801B6568
     nop
.L801B5F18:
    addiu $s3, $s3, -0x3C
    slti $v0, $s3, 0xF
    beq $v0, $zero, .L801B5F50
     nop
    bne $s3, $zero, .L801B6568
     ori $v0, $zero, 0x25A
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x258
    jal PlayEffectSound
     ori $a3, $zero, 0x259
    j .L801B6568
     nop
.L801B5F50:
    addiu $s3, $s3, -0xF
    slti $v0, $s3, 0x19
    bne $v0, $zero, .L801B6568
     addiu $s3, $s3, -0x19
    slti $v0, $s3, 0x14
    bne $v0, $zero, .L801B6568
     addiu $s3, $s3, -0x14
    slti $v0, $s3, 0xC
    beq $v0, $zero, .L801B5F94
     ori $v0, $zero, 0xB
    bne $s3, $v0, .L801B6568
     ori $a0, $zero, 0x80
    ori $a1, $zero, 0x80
    jal StartOdinLanceZoom
     ori $a2, $zero, 0x12
    j .L801B6568
     nop
.L801B5F94:
    addiu $s3, $s3, -0xC
    slti $v0, $s3, 0x12
    beq $v0, $zero, .L801B5FF0
     nop
    bne $s3, $zero, .L801B5FCC
     ori $v0, $zero, 0x11
    jal NewEffectMessage
     ori $a0, $zero, 0x7
    ori $v1, $zero, 0x2
    sh $v1, 0x10($v0)
    lui $v1, %hi(odin_lance_textures)
    addiu $v1, $v1, %lo(odin_lance_textures)
    sw $v1, 0xC($v0)
    ori $v0, $zero, 0x11
.L801B5FCC:
    bne $s3, $v0, .L801B6568
     addu $a1, $zero, $zero
    lui $a0, %hi(odin_lance_textures)
    addiu $a0, $a0, %lo(odin_lance_textures)
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    j .L801B62BC
     ori $v0, $zero, 0x200
.L801B5FF0:
    addiu $s3, $s3, -0x12
    slti $v0, $s3, 0x14
    beq $v0, $zero, .L801B6028
     nop
    bne $s3, $zero, .L801B6568
     nop
    lui $a0, %hi(DrawOdinLanceSky)
    addiu $a0, $a0, %lo(DrawOdinLanceSky)
    jal StartEffectTask
     nop
    lui $at, %hi(odin_lance_sky_opening)
    sw $zero, %lo(odin_lance_sky_opening)($at)
    j .L801B6568
     nop
.L801B6028:
    addiu $s3, $s3, -0x14
    slti $v0, $s3, 0xF
    beq $v0, $zero, .L801B61A4
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $s3, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    lui $at, %hi(odin_lance_sky_opening)
    sw $v0, %lo(odin_lance_sky_opening)($at)
    bgez $v0, .L801B606C
     nop
    addiu $v0, $v0, 0x3
.L801B606C:
    jal rsin
     sra $a0, $v0, 2
    bgez $v0, .L801B6080
     nop
    addiu $v0, $v0, 0x3
.L801B6080:
    jal rsin
     sra $a0, $v0, 2
    bgez $v0, .L801B6094
     nop
    addiu $v0, $v0, 0x3
.L801B6094:
    jal rsin
     sra $a0, $v0, 2
    bgez $v0, .L801B60A8
     nop
    addiu $v0, $v0, 0x3
.L801B60A8:
    jal rsin
     sra $a0, $v0, 2
    lui $a0, %hi(DrawOdinLanceSkyRay)
    addiu $a0, $a0, %lo(DrawOdinLanceSkyRay)
    lui $at, %hi(odin_lance_sky_opening)
    sw $v0, %lo(odin_lance_sky_opening)($at)
    sll $v0, $v0, 8
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x400
    lui $at, %hi(odin_lance_ray_tilt)
    sw $v0, %lo(odin_lance_ray_tilt)($at)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s2, $v0, $v1
    addiu $v0, $zero, -0x55F0
    sh $s3, 0x0($s2)
    sh $zero, 0x4($s2)
    sh $v0, 0x6($s2)
    sh $zero, 0x8($s2)
    jal func_80042BE0
     sh $zero, 0xC($s2)
    ori $v1, $zero, 0x380
    ori $a0, $zero, 0x1000
    sh $v1, 0x10($s2)
    lui $v1, %hi(odin_lance_ray_angle)
    lw $v1, %lo(odin_lance_ray_angle)($v1)
    andi $v0, $v0, 0x7FF
    sh $a0, 0x14($s2)
    addiu $v1, $v1, 0x400
    addu $v1, $v1, $v0
    lui $at, %hi(odin_lance_ray_angle)
    sw $v1, %lo(odin_lance_ray_angle)($at)
    jal func_80042BE0
     sh $v1, 0xE($s2)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x64
    bne $s3, $zero, .L801B6568
     sh $v0, 0x16($s2)
    ori $v0, $zero, 0x25D
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x25B
    jal PlayEffectSound
     ori $a3, $zero, 0x25C
    j .L801B6568
     nop
.L801B61A4:
    addiu $s3, $s3, -0xF
    slti $v0, $s3, 0x19
    beq $v0, $zero, .L801B62A4
     nop
    bne $s3, $zero, .L801B61CC
     nop
    lui $a0, %hi(LightOdinLanceStage)
    addiu $a0, $a0, %lo(LightOdinLanceStage)
    jal StartEffectTask
     nop
.L801B61CC:
    lui $a0, %hi(DrawOdinLanceFallRay)
    addiu $a0, $a0, %lo(DrawOdinLanceFallRay)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s2, $v0, $v1
    addiu $v0, $zero, -0x2328
    sh $v0, 0x6($s2)
    ori $v0, $zero, 0xD48
    sh $s3, 0x0($s2)
    sh $zero, 0x4($s2)
    sh $v0, 0x8($s2)
    jal func_80042BE0
     sh $zero, 0xC($s2)
    lui $v1, %hi(odin_lance_ray_angle)
    lw $v1, %lo(odin_lance_ray_angle)($v1)
    andi $v0, $v0, 0x7FF
    addiu $v1, $v1, 0x400
    addu $v1, $v1, $v0
    lui $at, %hi(odin_lance_ray_angle)
    sw $v1, %lo(odin_lance_ray_angle)($at)
    jal func_80042BE0
     sh $v1, 0xE($s2)
    andi $v0, $v0, 0x7F
    addiu $v0, $v0, 0x280
    sh $v0, 0x10($s2)
    ori $v0, $zero, 0x4000
    jal func_80042BE0
     sh $v0, 0x14($s2)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x64
    sh $v0, 0x16($s2)
    ori $v0, $zero, 0x18
    bne $s3, $v0, .L801B6568
     ori $a0, $zero, 0x100
    ori $a1, $zero, 0x100
    jal StartOdinLanceZoom
     ori $a2, $zero, 0xF
    j .L801B6568
     nop
.L801B62A4:
    addiu $s3, $s3, -0x19
    slti $v0, $s3, 0xF
    beq $v0, $zero, .L801B62CC
     ori $v0, $zero, 0xE
    bne $s3, $v0, .L801B6568
     ori $v0, $zero, 0x200
.L801B62BC:
    lui $at, %hi(battleViewDistance)
    sh $v0, %lo(battleViewDistance)($at)
    j .L801B6568
     nop
.L801B62CC:
    addiu $s3, $s3, -0xF
    slti $v0, $s3, 0xA
    beq $v0, $zero, .L801B6368
     nop
    bne $s3, $zero, .L801B6568
     addu $s4, $zero, $zero
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    lui $s1, %hi(odin_lance_wind_sizes)
    addiu $s1, $s1, %lo(odin_lance_wind_sizes)
    lui $s0, %hi(odin_lance_wind_places)
    addiu $s0, $s0, %lo(odin_lance_wind_places)
.L801B62FC:
    lui $a0, %hi(DrawOdinLanceWind)
    addiu $a0, $a0, %lo(DrawOdinLanceWind)
    jal StartEffectTask
     addiu $s4, $s4, 0x1
    sll $v0, $v0, 5
    addu $s2, $v0, $s3
    lwl $v0, 0x3($s0)
    lwr $v0, 0x0($s0)
    lwl $v1, 0x7($s0)
    lwr $v1, 0x4($s0)
    swl $v0, 0x7($s2)
    swr $v0, 0x4($s2)
    swl $v1, 0xB($s2)
    swr $v1, 0x8($s2)
    jal func_80042BE0
     sh $zero, 0xC($s2)
    andi $v0, $v0, 0xFFF
    sh $v0, 0xE($s2)
    sh $zero, 0x10($s2)
    lhu $v0, 0x0($s1)
    addiu $s1, $s1, 0x2
    sh $v0, 0x14($s2)
    slti $v0, $s4, 0x4
    bne $v0, $zero, .L801B62FC
     addiu $s0, $s0, 0x8
    j .L801B6568
     nop
.L801B6368:
    addiu $s3, $s3, -0xA
    slti $v0, $s3, 0x1E
    beq $v0, $zero, .L801B6558
     nop
    bne $s3, $zero, .L801B6568
     nop
    lui $a0, %hi(DrawOdinLanceRing)
    addiu $a0, $a0, %lo(DrawOdinLanceRing)
    jal StartEffectTask
     addu $s4, $zero, $zero
    lui $a0, %hi(DrawOdinLanceFlash)
    addiu $a0, $a0, %lo(DrawOdinLanceFlash)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lwl $v1, 0x7($s5)
    lwr $v1, 0x4($s5)
    lwl $a0, 0xB($s5)
    lwr $a0, 0x8($s5)
    lui $at, %hi(D_80162D7B)
    addiu $at, $at, %lo(D_80162D7B)
    addu $at, $at, $v0
    swl $v1, 0x0($at)
    lui $at, %hi(D_80162D78)
    addiu $at, $at, %lo(D_80162D78)
    addu $at, $at, $v0
    swr $v1, 0x0($at)
    lui $at, %hi(D_80162D7F)
    addiu $at, $at, %lo(D_80162D7F)
    addu $at, $at, $v0
    swl $a0, 0x0($at)
    lui $at, %hi(D_80162D7C)
    addiu $at, $at, %lo(D_80162D7C)
    addu $at, $at, $v0
    swr $a0, 0x0($at)
.L801B63F4:
    lui $a0, %hi(DrawOdinLanceImpactSmoke)
    addiu $a0, $a0, %lo(DrawOdinLanceImpactSmoke)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s2, $v0, $v1
    ori $v0, $zero, 0xD48
    sh $zero, 0x4($s2)
    sh $zero, 0x6($s2)
    jal func_80042BE0
     sh $v0, 0x8($s2)
    lui $a0, 0x6666
    ori $a0, $a0, 0x6667
    sll $v1, $s4, 12
    mult $v1, $a0
    mfhi $s1
    lui $a0, 0xA0A0
    ori $a0, $a0, 0xA0A1
    mult $v0, $a0
    sra $v1, $v1, 31
    sra $s1, $s1, 3
    subu $s1, $s1, $v1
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
    jal func_80042BE0
     addu $s1, $s1, $v0
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    addu $s0, $v0, $zero
    mult $s0, $v1
    addu $a0, $s1, $zero
    sra $v0, $s0, 31
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $s0, $s0, $v0
    jal rsin
     addiu $s0, $s0, 0xC8
    mult $v0, $s0
    addu $a0, $s1, $zero
    sh $zero, 0xE($s2)
    mflo $v0
    sra $v0, $v0, 12
    jal rcos
     sh $v0, 0xC($s2)
    mult $v0, $s0
    addiu $s4, $s4, 0x1
    ori $v0, $zero, 0x4000
    sh $v0, 0x14($s2)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x10($s2)
    slti $v0, $s4, 0x14
    bne $v0, $zero, .L801B63F4
     ori $a0, $zero, 0xC8
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal StartOdinLanceShake
     ori $a3, $zero, 0xA
    lui $a0, %hi(odin_lance_target)
    lw $a0, %lo(odin_lance_target)($a0)
    jal ShowTargetHit
     nop
    bne $s3, $zero, .L801B6568
     ori $v0, $zero, 0x260
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x25E
    jal PlayEffectSound
     ori $a3, $zero, 0x25F
    j .L801B6568
     nop
.L801B6558:
    addiu $v0, $zero, -0x1
    lui $at, %hi(stage_hide_flags)
    sb $zero, %lo(stage_hide_flags)($at)
    sh $v0, 0x0($s5)
.L801B6568:
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
.L801B6578:
    lw $ra, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_odin1 801B65A0 StartOdinLanceScene
# WHAT IT DOES: Starts the summon Odin with his lance on one target.
# HOW: The first target of the set is taken. The summon's space is laid 3400 before it, on the side of the actor who calls him. The ways between
#      the two shapes of the sky are worked out, the timetable starts, and one of two camera scripts is taken by chance.
# Entry: the targets as a set of bits, the actor who summons. Exit: the rain of the stage is not drawn any more.
.section .text.StartOdinLanceScene, "ax", @progbits
.globl StartOdinLanceScene
StartOdinLanceScene:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(odin_lance_textures)
    addiu $a0, $a0, %lo(odin_lance_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x20($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $v1, $zero, $zero
    srav $v0, $s0, $v1
.L801B65D8:
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B667C
     nop
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B65D8
     srav $v0, $s0, $v1
.L801B65F4:
    lui $a0, %hi(odin_lance_target)
    lw $a0, %lo(odin_lance_target)($a0)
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
     addiu $a2, $sp, 0x10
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
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B668C
     addiu $v0, $v1, -0xD48
    j .L801B669C
     nop
.L801B667C:
    lui $at, %hi(odin_lance_target)
    sw $v1, %lo(odin_lance_target)($at)
    j .L801B65F4
     nop
.L801B668C:
    ori $v0, $zero, 0x800
    lui $at, %hi(D_801DD61A)
    sh $v0, %lo(D_801DD61A)($at)
    addiu $v0, $v1, 0xD48
.L801B669C:
    lui $at, %hi(D_801DD63C)
    sw $v0, %lo(D_801DD63C)($at)
    lui $a0, %hi(odin_lance_summon_turn)
    addiu $a0, $a0, %lo(odin_lance_summon_turn)
    lui $v1, %hi(D_801DD634)
    addiu $v1, $v1, %lo(D_801DD634)
    addiu $s0, $v1, -0x14
    lh $v0, 0x10($sp)
    addu $a1, $s0, $zero
    jal RotMatrixYXZ
     sw $v0, 0x0($v1)
    lui $a0, %hi(odin_lance_left_sky_mesh)
    addiu $a0, $a0, %lo(odin_lance_left_sky_mesh)
    lui $a1, %hi(odin_lance_left_sky_shape)
    addiu $a1, $a1, %lo(odin_lance_left_sky_shape)
    lui $a2, %hi(odin_lance_left_sky_ways)
    addiu $a2, $a2, %lo(odin_lance_left_sky_ways)
    jal PrepareOdinLanceSkyShifts
     nop
    lui $a0, %hi(odin_lance_right_sky_mesh)
    addiu $a0, $a0, %lo(odin_lance_right_sky_mesh)
    lui $a1, %hi(odin_lance_right_sky_shape)
    addiu $a1, $a1, %lo(odin_lance_right_sky_shape)
    lui $a2, %hi(odin_lance_right_sky_ways)
    addiu $a2, $a2, %lo(odin_lance_right_sky_ways)
    jal PrepareOdinLanceSkyShifts
     nop
    lui $a0, %hi(RunOdinLanceScene)
    addiu $a0, $a0, %lo(RunOdinLanceScene)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lwl $v1, 0x13($sp)
    lwr $v1, 0x10($sp)
    lwl $a0, 0x17($sp)
    lwr $a0, 0x14($sp)
    lui $at, %hi(D_80162D7B)
    addiu $at, $at, %lo(D_80162D7B)
    addu $at, $at, $v0
    swl $v1, 0x0($at)
    lui $at, %hi(D_80162D78)
    addiu $at, $at, %lo(D_80162D78)
    addu $at, $at, $v0
    swr $v1, 0x0($at)
    lui $at, %hi(D_80162D7F)
    addiu $at, $at, %lo(D_80162D7F)
    addu $at, $at, $v0
    swl $a0, 0x0($at)
    lui $at, %hi(D_80162D7C)
    addiu $at, $at, %lo(D_80162D7C)
    addu $at, $at, $v0
    swr $a0, 0x0($at)
    jal func_80042BE0
     nop
    andi $v0, $v0, 0x100
    lui $a0, %hi(odin_lance_camera_script_2)
    addiu $a0, $a0, %lo(odin_lance_camera_script_2)
    beq $v0, $zero, .L801B6790
     addu $a1, $s0, $zero
    lui $a0, %hi(odin_lance_camera_script_1)
    addiu $a0, $a0, %lo(odin_lance_camera_script_1)
.L801B6790:
    jal StartOdinLanceCamera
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
