# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_catastro 801B1D00 ShakeCatastropheCamera
# WHAT IT DOES: Shakes the camera while the beam burns.
# HOW: It stands above its place in one frame and below it in the next, for a hundred frames.
# Entry: nothing; the running task holds the frame. Exit: how far the camera is moved up or down; 0 at the end.
.section .text.ShakeCatastropheCamera, "ax", @progbits
.globl ShakeCatastropheCamera
ShakeCatastropheCamera:
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B1D74
     addu $v1, $v0, $v1
    lhu $v0, 0x2($v1)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B1D3C
     ori $v0, $zero, 0x64
    addiu $v0, $zero, -0x64
.L801B1D3C:
    lui $at, %hi(cameraShakeY)
    sh $v0, %lo(cameraShakeY)($at)
    lhu $v0, 0x2($v1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($v1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x64
    bne $v0, $zero, .L801B1D74
     addiu $v0, $zero, -0x1
    lui $at, %hi(cameraShakeY)
    sh $zero, %lo(cameraShakeY)($at)
    sh $v0, 0x0($v1)
.L801B1D74:
    jr $ra
     nop

# @routine m_catastro 801B42A8 MoveCatastropheActor
# WHAT IT DOES: Moves Barret through his jump.
# HOW: He waits for 54 frames, less one, goes up for ten with less speed in each, stays there while the beam burns, and falls for ten. Dust
#      starts as he leaves the ground and as he is back. For a part of the time in the air a bit of his looks is set.
# Entry: nothing; the running task holds the frame. Exit: his place among the actors.
.section .text.MoveCatastropheActor, "ax", @progbits
.globl MoveCatastropheActor
MoveCatastropheActor:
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
    bne $a0, $zero, .L801B4520
     addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    addiu $s0, $v1, 0x1
    slti $v0, $s0, 0x36
    bne $v0, $zero, .L801B4510
     addiu $s0, $v1, -0x35
    slti $v0, $s0, 0xA
    beq $v0, $zero, .L801B438C
     nop
    bne $s0, $zero, .L801B431C
     mult $s0, $s0
    lui $a0, %hi(StartCatastropheDust)
    addiu $a0, $a0, %lo(StartCatastropheDust)
    jal StartEffectTask
     nop
    mult $s0, $s0
.L801B431C:
    lui $v1, %hi(catastrophe_actor)
    lw $v1, %lo(catastrophe_actor)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    mflo $v0
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    sll $v0, $s0, 5
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 4
    subu $v1, $v1, $v0
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    j .L801B4510
     nop
.L801B438C:
    addiu $s0, $v1, -0x3F
    slti $v0, $s0, 0x13
    bne $v0, $zero, .L801B4510
     addiu $s0, $v1, -0x52
    slti $v0, $s0, 0x73
    beq $v0, $zero, .L801B4458
     ori $v0, $zero, 0x31
    bne $s0, $v0, .L801B4400
     ori $v0, $zero, 0x72
    lui $v0, %hi(catastrophe_actor)
    lw $v0, %lo(catastrophe_actor)($v0)
    nop
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    ori $v0, $v0, 0x2
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L801B4510
     nop
.L801B4400:
    bne $s0, $v0, .L801B4510
     nop
    lui $v0, %hi(catastrophe_actor)
    lw $v0, %lo(catastrophe_actor)($v0)
    nop
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0xFFFD
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L801B4510
     nop
.L801B4458:
    addiu $s0, $v1, -0xC5
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B44BC
     mult $s0, $s0
    lui $a0, %hi(StartCatastropheDust)
    addiu $a0, $a0, %lo(StartCatastropheDust)
    jal StartEffectTask
     nop
    lui $a0, %hi(catastrophe_actor)
    lw $a0, %lo(catastrophe_actor)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $v0, $zero, -0x1
    j .L801B4520
     sh $v0, 0x0($s1)
.L801B44BC:
    lui $a0, %hi(catastrophe_actor)
    lw $a0, %lo(catastrophe_actor)($a0)
    nop
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    mflo $a0
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addiu $v0, $v0, -0x2710
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L801B4510:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B4520:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_catastro 801B4538 WhitenCatastropheScreen
# WHAT IT DOES: Hides the end of the beam behind a white screen.
# HOW: The screen goes white in four frames, then the stage gets its light back, and the white goes away again in five.
# Entry: nothing; the running task holds the frame. Exit: nothing.
.section .text.WhitenCatastropheScreen, "ax", @progbits
.globl WhitenCatastropheScreen
WhitenCatastropheScreen:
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
    bne $a0, $zero, .L801B45C8
     addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B4580
     nop
    jal FadeScreenToWhite
     ori $a0, $zero, 0x4
.L801B4580:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L801B459C
     ori $v0, $zero, 0x5
    lui $at, %hi(stage_fade_level)
    sh $zero, %lo(stage_fade_level)($at)
    lh $v1, 0x2($s0)
.L801B459C:
    nop
    bne $v1, $v0, .L801B45B8
     nop
    jal FadeScreenFromWhite
     ori $a0, $zero, 0x5
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B45B8:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B45C8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_catastro 801B45DC RunCatastrophe
# WHAT IT DOES: Runs the timetable of Catastrophe.
# HOW: Every frame works out where the muzzle of the gun is. The stage turns dark, smoke trails the gun, the ground is made ready while
#      Barret is in the air, and the beam starts with its flash, its sound and the shaking of the camera. While it burns
#      the battle is told of one hit in every nine frames, ten at most. At last the screen goes white for a moment and he
#      lands with a sound.
# Entry: nothing; the running task holds the frame. Exit: the muzzle's place.
.section .text.RunCatastrophe, "ax", @progbits
.globl RunCatastrophe
RunCatastrophe:
    addiu $sp, $sp, -0x28
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a1, %hi(catastrophe_actor)
    lw $a1, %lo(catastrophe_actor)($a1)
    lui $a2, %hi(catastrophe_work_matrix)
    lw $a2, %lo(catastrophe_work_matrix)($a2)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(actorWeapons)
    addiu $v1, $v1, %lo(actorWeapons)
    sw $s2, 0x18($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $a1, $a1, 6
    addu $a1, $a1, $v1
    sll $v0, $v0, 5
    jal MakeMatrixRelative
     addu $s3, $v0, $s2
    lui $a1, %hi(muzzle_offset)
    addiu $a1, $a1, %lo(muzzle_offset)
    lui $s1, %hi(catastrophe_muzzle)
    addiu $s1, $s1, %lo(catastrophe_muzzle)
    lui $a0, %hi(catastrophe_work_matrix)
    lw $a0, %lo(catastrophe_work_matrix)($a0)
    jal ApplyMatrixSV
     addu $a2, $s1, $zero
    lui $a0, %hi(catastrophe_work_matrix)
    lw $a0, %lo(catastrophe_work_matrix)($a0)
    lhu $v0, 0x0($s1)
    lhu $v1, 0x14($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($s1)
    lui $v0, %hi(D_801C8832)
    lhu $v0, %lo(D_801C8832)($v0)
    lhu $v1, 0x18($a0)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_801C8832)
    sh $v0, %lo(D_801C8832)($at)
    lui $v0, %hi(D_801C8834)
    lhu $v0, %lo(D_801C8834)($v0)
    lhu $v1, 0x1C($a0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    addu $v0, $v0, $v1
    lui $at, %hi(D_801C8834)
    sh $v0, %lo(D_801C8834)($at)
    bne $a0, $zero, .L801B49AC
     nop
    lh $s0, 0x2($s3)
    nop
    slti $v0, $s0, 0x36
    beq $v0, $zero, .L801B476C
     nop
    bne $s0, $zero, .L801B4704
     ori $v0, $zero, 0x1E
    ori $a0, $zero, 0x500
    ori $v0, $zero, 0x40
    lui $at, %hi(stage_colour_red)
    sb $v0, %lo(stage_colour_red)($at)
    ori $v0, $zero, 0x10
    lui $at, %hi(stage_colour_green)
    sb $v0, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    ori $v0, $zero, 0x1E
.L801B4704:
    bne $s0, $v0, .L801B499C
     nop
    lui $a0, %hi(StartCatastropheSmoke)
    addiu $a0, $a0, %lo(StartCatastropheSmoke)
    jal StartEffectTask
     nop
    lui $v1, %hi(catastrophe_actor)
    lw $v1, %lo(catastrophe_actor)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v0, %hi(D_80151A4C)
    addiu $v0, $v0, %lo(D_80151A4C)
    jal GetSoundPan
     addu $a0, $a0, $v0
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x18C
    j .L801B499C
     nop
.L801B476C:
    addiu $s0, $s0, -0x36
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B499C
     addiu $s0, $s0, -0xA
    slti $v0, $s0, 0x13
    beq $v0, $zero, .L801B47B8
     nop
    bne $s0, $zero, .L801B499C
     nop
    lui $a0, %hi(RunCatastropheGround)
    addiu $a0, $a0, %lo(RunCatastropheGround)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $v0, $v0, $s2
    lui $at, %hi(burning_ground_task)
    sw $v0, %lo(burning_ground_task)($at)
    j .L801B499C
     nop
.L801B47B8:
    addiu $s0, $s0, -0x13
    slti $v0, $s0, 0x73
    beq $v0, $zero, .L801B48F4
     nop
    bne $s0, $zero, .L801B4834
     ori $v0, $zero, 0xF
    lui $a0, %hi(DrawCatastropheBeam)
    addiu $a0, $a0, %lo(DrawCatastropheBeam)
    jal StartEffectTask
     nop
    lui $a0, %hi(DrawCatastropheMuzzleFlash)
    addiu $a0, $a0, %lo(DrawCatastropheMuzzleFlash)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $v0, $v0, $s2
    lwl $v1, 0x3($s1)
    lwr $v1, 0x0($s1)
    lwl $a0, 0x7($s1)
    lwr $a0, 0x4($s1)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    jal GetSoundPan
     addu $a0, $s1, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x182
    ori $v0, $zero, 0xF
.L801B4834:
    bne $s0, $v0, .L801B4850
     slti $v0, $s0, 0xF
    lui $a0, %hi(ShakeCatastropheCamera)
    addiu $a0, $a0, %lo(ShakeCatastropheCamera)
    jal StartEffectTask
     nop
    slti $v0, $s0, 0xF
.L801B4850:
    bne $v0, $zero, .L801B499C
     addiu $s0, $s0, -0xF
    lui $v0, 0x38E3
    ori $v0, $v0, 0x8E39
    mult $s0, $v0
    sra $v1, $s0, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    addiu $v0, $s0, -0x4
    bne $v1, $v0, .L801B499C
     nop
    lui $v0, %hi(catastrophe_next_hit)
    lw $v0, %lo(catastrophe_next_hit)($v0)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L801B499C
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0xA
    lui $v1, %hi(catastrophe_next_hit)
    lw $v1, %lo(catastrophe_next_hit)($v1)
    nop
    sll $a1, $v1, 2
    lui $at, %hi(catastrophe_hits)
    addiu $at, $at, %lo(catastrophe_hits)
    addu $at, $at, $a1
    lhu $a0, 0x0($at)
    nop
    sh $a0, 0x0($v0)
    lui $at, %hi(D_801D88CE)
    addiu $at, $at, %lo(D_801D88CE)
    addu $at, $at, $a1
    lhu $a0, 0x0($at)
    addiu $v1, $v1, 0x1
    lui $at, %hi(catastrophe_next_hit)
    sw $v1, %lo(catastrophe_next_hit)($at)
    j .L801B499C
     sh $a0, 0x10($v0)
.L801B48F4:
    addiu $s0, $s0, -0x73
    slti $v0, $s0, 0xA
    beq $v0, $zero, .L801B4924
     nop
    bne $s0, $zero, .L801B499C
     nop
    lui $a0, %hi(WhitenCatastropheScreen)
    addiu $a0, $a0, %lo(WhitenCatastropheScreen)
    jal StartEffectTask
     nop
    j .L801B499C
     nop
.L801B4924:
    addiu $s0, $s0, -0xA
    slti $v0, $s0, 0xA
    beq $v0, $zero, .L801B498C
     nop
    bne $s0, $zero, .L801B499C
     nop
    lui $v1, %hi(catastrophe_actor)
    lw $v1, %lo(catastrophe_actor)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v0, %hi(D_80151A4C)
    addiu $v0, $v0, %lo(D_80151A4C)
    jal GetSoundPan
     addu $a0, $a0, $v0
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x38
    j .L801B499C
     nop
.L801B498C:
    addiu $v0, $zero, -0x1
    lui $at, %hi(stage_hide_flags)
    sb $zero, %lo(stage_hide_flags)($at)
    sh $v0, 0x0($s3)
.L801B499C:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B49AC:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_catastro 801B49CC WaitForCatastropheEnd
# WHAT IT DOES: Gives the smoke its own drawing memory in every frame and notices the end of the show.
# HOW: Changes between two halves of the memory. When no other task is left, the menu's text comes back.
# Entry: nothing; the running task holds the half. Exit: the program's own packet pointer.
.section .text.WaitForCatastropheEnd, "ax", @progbits
.globl WaitForCatastropheEnd
WaitForCatastropheEnd:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $a0, $v0, $v1
    lh $v0, 0x2($a0)
    lui $v1, %hi(catastrophe_packets)
    addiu $v1, $v1, %lo(catastrophe_packets)
    sll $v0, $v0, 15
    addu $v0, $v0, $v1
    lui $at, %hi(catastrophe_packet)
    sw $v0, %lo(catastrophe_packet)($at)
    lhu $v0, 0x2($a0)
    lui $v1, %hi(effect_task_count)
    lh $v1, %lo(effect_task_count)($v1)
    xori $v0, $v0, 0x1
    slti $v1, $v1, 0x2
    beq $v1, $zero, .L801B4A2C
     sh $v0, 0x2($a0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($a0)
    lui $at, %hi(cinematicEffectActive)
    sb $zero, %lo(cinematicEffectActive)($at)
.L801B4A2C:
    jr $ra
     nop

# @routine m_catastro 801B4A34 ListCatastropheHits
# WHAT IT DOES: Lists the ten hits in the order of the targets.
# HOW: For each actor it goes through the battle's list of targets and takes down every hit that is his.
# Entry: nothing. Exit: the list of hits, each with its target and its number.
.section .text.ListCatastropheHits, "ax", @progbits
.globl ListCatastropheHits
ListCatastropheHits:
    addu $a2, $zero, $zero
    addu $a1, $zero, $zero
.L801B4A3C:
    addu $v1, $zero, $zero
    sll $a0, $a2, 2
.L801B4A44:
    lui $at, %hi(effectTargetList)
    addiu $at, $at, %lo(effectTargetList)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $a1, .L801B4A88
     nop
    lui $at, %hi(catastrophe_hits)
    addiu $at, $at, %lo(catastrophe_hits)
    addu $at, $at, $a0
    sh $a1, 0x0($at)
    lui $at, %hi(D_801D88CE)
    addiu $at, $at, %lo(D_801D88CE)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    addiu $a0, $a0, 0x4
    addiu $a2, $a2, 0x1
.L801B4A88:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B4A44
     nop
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0xA
    bne $v0, $zero, .L801B4A3C
     nop
    jr $ra
     nop

# @routine m_catastro 801B4AB0 StartCatastrophe
# WHAT IT DOES: Starts Catastrophe.
# HOW: Sends the pictures to the texture memory, makes the space of the show at the depth of the targets' middle and turned to their side,
#      shares the beam's frames out among the targets, and starts the timetable, the jump and the camera's script.
# Entry: the targets as bits, Barret's number. Exit: nothing.
.section .text.StartCatastrophe, "ax", @progbits
.globl StartCatastrophe
StartCatastrophe:
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    lui $a0, %hi(catastrophe_textures)
    addiu $a0, $a0, %lo(catastrophe_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    jal EffectTexturesLoad
     sw $s0, 0x10($sp)
    lui $a0, %hi(WaitForCatastropheEnd)
    addiu $a0, $a0, %lo(WaitForCatastropheEnd)
    jal StartEffectTask
     nop
    addu $a0, $s1, $zero
    lui $s3, %hi(catastrophe_centre)
    addiu $s3, $s3, %lo(catastrophe_centre)
    lui $at, %hi(catastrophe_targets)
    sw $s1, %lo(catastrophe_targets)($at)
    lui $at, %hi(catastrophe_actor)
    sw $s2, %lo(catastrophe_actor)($at)
    jal GetTargetsCentre
     addu $a1, $s3, $zero
    sll $v1, $s2, 1
    addu $v1, $v1, $s2
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s2
    sll $v0, $v0, 2
    lui $v1, %hi(D_801C882C)
    lh $v1, %lo(D_801C882C)($v1)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    slt $v1, $v1, $v0
    beq $v1, $zero, .L801B4B68
     ori $v0, $zero, 0x800
    lui $at, %hi(D_801C8726)
    sh $v0, %lo(D_801C8726)($at)
.L801B4B68:
    lui $a0, %hi(catastrophe_turn)
    addiu $a0, $a0, %lo(catastrophe_turn)
    lui $s0, %hi(catastrophe_space)
    addiu $s0, $s0, %lo(catastrophe_space)
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    lui $v0, %hi(D_801C882C)
    lh $v0, %lo(D_801C882C)($v0)
    lui $at, %hi(D_801D8890)
    sw $zero, %lo(D_801D8890)($at)
    lui $at, %hi(D_801D8894)
    sw $zero, %lo(D_801D8894)($at)
    lui $at, %hi(D_801D8898)
    sw $v0, %lo(D_801D8898)($at)
    jal CountTargets
     addu $a0, $s1, $zero
    ori $v1, $zero, 0x5A
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B4BBC
     nop
    break 7
.L801B4BBC:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B4BD4
     lui $at, 0x8000
    bne $v1, $at, .L801B4BD4
     nop
    break 6
.L801B4BD4:
    mflo $v1
    nop
    srl $v0, $v1, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    lui $at, %hi(catastrophe_target_frames)
    sw $v1, %lo(catastrophe_target_frames)($at)
    subu $v1, $v1, $v0
    lui $at, %hi(catastrophe_first_frames)
    sw $v0, %lo(catastrophe_first_frames)($at)
    lui $at, %hi(catastrophe_second_frames)
    sw $v1, %lo(catastrophe_second_frames)($at)
    jal ListCatastropheHits
     nop
    lui $a0, %hi(RunCatastrophe)
    addiu $a0, $a0, %lo(RunCatastrophe)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lwl $v1, 0x3($s3)
    lwr $v1, 0x0($s3)
    lwl $a0, 0x7($s3)
    lwr $a0, 0x4($s3)
    lui $at, %hi(D_8016297F)
    addiu $at, $at, %lo(D_8016297F)
    addu $at, $at, $v0
    swl $v1, 0x0($at)
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $v0
    swr $v1, 0x0($at)
    lui $at, %hi(D_80162983)
    addiu $at, $at, %lo(D_80162983)
    addu $at, $at, $v0
    swl $a0, 0x0($at)
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $v0
    swr $a0, 0x0($at)
    lui $a0, %hi(MoveCatastropheActor)
    addiu $a0, $a0, %lo(MoveCatastropheActor)
    jal StartEffectTask
     nop
    lui $a0, %hi(catastrophe_camera_script)
    addiu $a0, $a0, %lo(catastrophe_camera_script)
    addu $a1, $s0, $zero
    jal StartCatastropheCamera
     addu $a2, $s2, $zero
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    ori $v1, $zero, 0x1
    lui $at, %hi(cinematicEffectActive)
    sb $v1, %lo(cinematicEffectActive)($at)
    ori $v0, $v0, 0x8
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
