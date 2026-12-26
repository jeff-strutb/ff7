# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_debucho 801B1A98 RunFatChocoboScene
# WHAT IT DOES: Runs the summon by its timetable.
# HOW: Frame 1 starts the shadow and the sounds. In frame 30 the battle is told to show the chocobo 10000 above the ground. It falls from
#      frame 31 on, and in frame 46 the ring, the smoke and the shaking start. From frame 76 on it fades out in 15 frames. Then the targets show
#      their damage and the stage comes back.
# Entry: nothing; the running task holds the frame. Exit: nothing.
.section .text.RunFatChocoboScene, "ax", @progbits
.globl RunFatChocoboScene
RunFatChocoboScene:
    addiu $sp, $sp, -0x30
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a1, %hi(fat_chocobo_space)
    addiu $a1, $a1, %lo(fat_chocobo_space)
    lui $a2, %hi(fat_chocobo_view)
    addiu $a2, $a2, %lo(fat_chocobo_view)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    jal CompMatrix
     addu $s1, $v0, $v1
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1D4C
     nop
    lh $a0, 0x2($s1)
    nop
    blez $a0, .L801B1D3C
     nop
    addiu $a0, $a0, -0x1
    slti $v0, $a0, 0xF
    beq $v0, $zero, .L801B1B4C
     nop
    bne $a0, $zero, .L801B1D3C
     nop
    lui $a0, %hi(RunFatChocoboShadow)
    addiu $a0, $a0, %lo(RunFatChocoboShadow)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x1FD
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x1FB
    jal PlayEffectSound
     ori $a3, $zero, 0x1FC
    j .L801B1D3C
     nop
.L801B1B4C:
    addiu $a0, $a0, -0xF
    slti $v0, $a0, 0xF
    beq $v0, $zero, .L801B1B98
     ori $v0, $zero, 0xE
    bne $a0, $v0, .L801B1D3C
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x1
    addiu $v1, $zero, -0x2710
    sh $zero, 0x4($v0)
    sh $v1, 0x6($v0)
    lui $v1, %hi(D_801C404C)
    lhu $v1, %lo(D_801C404C)($v1)
    nop
    sh $v1, 0x8($v0)
    lui $v1, %hi(D_801C4052)
    lhu $v1, %lo(D_801C4052)($v1)
    j .L801B1D3C
     sh $v1, 0x10($v0)
.L801B1B98:
    addiu $a0, $a0, -0xF
    slti $v0, $a0, 0xC
    beq $v0, $zero, .L801B1BD8
     nop
    bne $a0, $zero, .L801B1D3C
     nop
    lui $a0, %hi(DropFatChocobo)
    addiu $a0, $a0, %lo(DropFatChocobo)
    jal StartEffectTask
     nop
    lui $a0, %hi(DrawFatChocoboSky)
    addiu $a0, $a0, %lo(DrawFatChocoboSky)
    jal StartEffectTask
     nop
    j .L801B1D3C
     nop
.L801B1BD8:
    addiu $a0, $a0, -0xC
    slti $v0, $a0, 0x30
    beq $v0, $zero, .L801B1CF8
     slti $v0, $a0, 0x3
    bne $v0, $zero, .L801B1D3C
     nop
    addiu $a0, $a0, -0x3
    slti $v0, $a0, 0x1E
    beq $v0, $zero, .L801B1C40
     nop
    bne $a0, $zero, .L801B1D3C
     nop
    lui $a0, %hi(RunFatChocoboRing)
    addiu $a0, $a0, %lo(RunFatChocoboRing)
    jal StartEffectTask
     nop
    lui $a0, %hi(StartFatChocoboSmoke)
    addiu $a0, $a0, %lo(StartFatChocoboSmoke)
    jal StartEffectTask
     nop
    lui $a0, %hi(ShakeFatChocoboCamera)
    addiu $a0, $a0, %lo(ShakeFatChocoboCamera)
    jal StartEffectTask
     nop
    j .L801B1D3C
     nop
.L801B1C40:
    addiu $a0, $a0, -0x1E
    slti $v0, $a0, 0xF
    beq $v0, $zero, .L801B1D3C
     nop
    bne $a0, $zero, .L801B1CB4
     lui $v0, 0x8888
    addu $s0, $zero, $zero
    lui $v0, %hi(D_80153BC8)
    lh $v0, %lo(D_80153BC8)($v0)
    lui $v1, %hi(D_80153BE0)
    addiu $v1, $v1, %lo(D_80153BE0)
    lui $at, %hi(D_80153BE2)
    sb $zero, %lo(D_80153BE2)($at)
    lui $at, %hi(D_80153BE1)
    sb $zero, %lo(D_80153BE1)($at)
    blez $v0, .L801B1CB0
     sb $zero, 0x0($v1)
    addiu $a1, $v1, -0x18
    addiu $v1, $v1, 0x17
.L801B1C8C:
    lbu $v0, 0x0($v1)
    addiu $s0, $s0, 0x1
    ori $v0, $v0, 0x8
    sb $v0, 0x0($v1)
    lh $v0, 0x0($a1)
    nop
    slt $v0, $s0, $v0
    bne $v0, $zero, .L801B1C8C
     addiu $v1, $v1, 0x1
.L801B1CB0:
    lui $v0, 0x8888
.L801B1CB4:
    ori $v0, $v0, 0x8889
    sll $v1, $a0, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    lui $at, %hi(D_80153BCC)
    sh $v0, %lo(D_80153BCC)($at)
    ori $v0, $zero, 0xE
    bne $a0, $v0, .L801B1D3C
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x2
    j .L801B1D3C
     nop
.L801B1CF8:
    addu $s0, $zero, $zero
.L801B1CFC:
    lui $v0, %hi(fat_chocobo_targets)
    lw $v0, %lo(fat_chocobo_targets)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B1D20
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B1D20:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B1CFC
     addiu $v0, $zero, -0x1
    lui $at, %hi(stage_hide_flags)
    sb $zero, %lo(stage_hide_flags)($at)
    sh $v0, 0x0($s1)
.L801B1D3C:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B1D4C:
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_debucho 801B1D64 StartFatChocoboScene
# WHAT IT DOES: Starts the summon.
# HOW: Loads the textures, puts the scene at the depth of the targets' middle, turned round when they stand on the near side of the actor
#      that summons, and starts the timetable and one of two camera scripts by chance. A part of the stage is hidden.
# Entry: the targets as bits, the actor that summons. Exit: nothing.
.section .text.StartFatChocoboScene, "ax", @progbits
.globl StartFatChocoboScene
StartFatChocoboScene:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(fat_chocobo_textures)
    addiu $a0, $a0, %lo(fat_chocobo_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x20($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    lui $at, %hi(fat_chocobo_targets)
    sw $a0, %lo(fat_chocobo_targets)($at)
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
    slt $v1, $v1, $v0
    beq $v1, $zero, .L801B1DF0
     ori $v0, $zero, 0x800
    lui $at, %hi(D_801C4052)
    sh $v0, %lo(D_801C4052)($at)
.L801B1DF0:
    lui $a0, %hi(fat_chocobo_turn)
    addiu $a0, $a0, %lo(fat_chocobo_turn)
    lui $v1, %hi(D_801C404C)
    addiu $v1, $v1, %lo(D_801C404C)
    addiu $s0, $v1, -0x1C
    lh $v0, 0x14($sp)
    addu $a1, $s0, $zero
    jal RotMatrix
     sw $v0, 0x0($v1)
    lui $a0, %hi(RunFatChocoboScene)
    addiu $a0, $a0, %lo(RunFatChocoboScene)
    jal StartEffectTask
     nop
    jal func_80042DA8
     nop
    andi $v0, $v0, 0x100
    lui $a0, %hi(fat_chocobo_camera_script_b)
    addiu $a0, $a0, %lo(fat_chocobo_camera_script_b)
    beq $v0, $zero, .L801B1E48
     addu $a1, $s0, $zero
    lui $a0, %hi(fat_chocobo_camera_script_a)
    addiu $a0, $a0, %lo(fat_chocobo_camera_script_a)
.L801B1E48:
    jal StartFatChocoboCamera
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
