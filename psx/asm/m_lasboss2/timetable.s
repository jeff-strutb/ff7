# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_lasboss2 801B1024 RunSuperNova
# WHAT IT DOES: The timetable of the attack: starts every part of it at its frame.
# HOW: At 10 stage and actors are gone and the background comes. At 40 there are two shells and two turning lights, then more and more small lights
#      and shells. At 180 the last shell makes the picture white; behind it other textures are loaded and other lights come. At 320 stage and actors
#      come back, at 330 the targets are hit and at 350 all is over.
# Entry: nothing; the running task counts the frames. Exit: the tasks it starts.
.section .text.RunSuperNova, "ax", @progbits
.globl RunSuperNova
RunSuperNova:
    addiu $sp, $sp, -0x60
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s5, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B180C
     addu $s5, $v0, $v1
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L801B11B8
     ori $v0, $zero, 0x28
    addu $s3, $zero, $zero
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    lui $a2, %hi(super_nova_display_flags)
    addiu $a2, $a2, %lo(super_nova_display_flags)
    ori $v0, $v0, 0x7
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
    sll $a0, $s3, 16
.L801B109C:
    sra $a0, $a0, 16
    sll $a1, $a0, 1
    addu $v0, $a1, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    addu $a1, $a1, $a2
    sh $v0, 0x0($a1)
    addiu $v0, $s3, 0x1
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    slti $v0, $v0, 0xA
    ori $a0, $a0, 0x2
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v1
    sb $a0, 0x0($at)
    bne $v0, $zero, .L801B109C
     sll $a0, $s3, 16
    jal NewEffectMessage
     ori $a0, $zero, 0x7
    ori $v1, $zero, 0x1B
    sh $v1, 0x10($v0)
    lui $v1, %hi(super_nova_textures)
    addiu $v1, $v1, %lo(super_nova_textures)
    sw $v1, 0xC($v0)
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L801B11B8
     ori $v0, $zero, 0x28
    lui $s0, %hi(DrawSuperNovaBackdrop)
    addiu $s0, $s0, %lo(DrawSuperNovaBackdrop)
    jal StartEffectTask
     addu $a0, $s0, $zero
    sll $v0, $v0, 5
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    addu $s4, $v0, $s1
    addu $a0, $s0, $zero
    addiu $v0, $zero, -0x640
    sh $v0, 0x4($s4)
    addiu $v0, $zero, -0x320
    ori $s0, $zero, 0x1388
    sh $v0, 0x6($s4)
    sh $s0, 0x8($s4)
    sh $zero, 0x14($s4)
    jal StartEffectTask
     sh $zero, 0x1A($s4)
    sll $v0, $v0, 5
    addu $s4, $v0, $s1
    ori $v0, $zero, 0x140
    sh $v0, 0x4($s4)
    addiu $v0, $zero, -0x47E
    sh $v0, 0x6($s4)
    ori $v0, $zero, 0x1
    sh $s0, 0x8($s4)
    sh $v0, 0x14($s4)
    sh $zero, 0x1A($s4)
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0x28
.L801B11B8:
    bne $v1, $v0, .L801B129C
     nop
    lui $a0, %hi(DrawSuperNovaFirstShell)
    addiu $a0, $a0, %lo(DrawSuperNovaFirstShell)
    jal StartEffectTask
     addiu $s2, $zero, -0x12C
    sll $v0, $v0, 5
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    addu $s4, $v0, $s0
    lui $a0, %hi(DrawSuperNovaPulseShell)
    addiu $a0, $a0, %lo(DrawSuperNovaPulseShell)
    ori $s1, $zero, 0x12C0
    sh $zero, 0x4($s4)
    sh $s2, 0x6($s4)
    jal StartEffectTask
     sh $s1, 0x8($s4)
    sll $v0, $v0, 5
    addu $s4, $v0, $s0
    addu $s3, $zero, $zero
    sh $zero, 0x4($s4)
    sh $s2, 0x6($s4)
    sh $s1, 0x8($s4)
.L801B1214:
    lui $a0, %hi(DrawSuperNovaTurningLight)
    addiu $a0, $a0, %lo(DrawSuperNovaTurningLight)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s4, $v0, $s0
    sll $v1, $s3, 16
    addiu $a0, $s3, 0x1
    addu $s3, $a0, $zero
    addiu $v0, $zero, -0x12C
    sh $v0, 0x6($s4)
    ori $v0, $zero, 0x12C0
    sra $v1, $v1, 14
    addiu $v1, $v1, 0x8
    subu $v1, $zero, $v1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    slti $a0, $a0, 0x2
    sh $zero, 0x4($s4)
    sh $v0, 0x8($s4)
    sh $v1, 0x14($s4)
    bne $a0, $zero, .L801B1214
     sh $zero, 0x1A($s4)
    ori $v0, $zero, 0x28
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x28F
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
.L801B129C:
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, -0x50
    sltiu $v0, $v0, 0x3C
    beq $v0, $zero, .L801B1380
     nop
    lhu $v0, 0x2($s5)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B1380
     nop
    lui $a0, %hi(DrawSuperNovaShrinkingLight)
    addiu $a0, $a0, %lo(DrawSuperNovaShrinkingLight)
    jal StartEffectTask
     lui $s0, 0x51EB
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s4, $v0, $v1
    ori $s0, $s0, 0x851F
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
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0xC8
    jal func_80042DA8
     sh $v0, 0x4($s4)
    mult $v0, $s0
    ori $v1, $zero, 0x12C0
    sh $v1, 0x8($s4)
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x1F4
    jal func_80042DA8
     sh $v0, 0x6($s4)
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    sh $v0, 0x14($s4)
.L801B1380:
    lhu $a0, 0x2($s5)
    nop
    addiu $v0, $a0, -0x78
    sltiu $v0, $v0, 0x28
    beq $v0, $zero, .L801B1470
     lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    sll $v0, $a0, 16
    sra $a0, $v0, 16
    mult $a0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    bne $a0, $zero, .L801B1470
     nop
    lui $a0, %hi(DrawSuperNovaSmallShell)
    addiu $a0, $a0, %lo(DrawSuperNovaSmallShell)
    jal StartEffectTask
     lui $s0, 0x51EB
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s4, $v0, $v1
    ori $s0, $s0, 0x851F
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x190
    jal func_80042DA8
     sh $v0, 0x4($s4)
    mult $v0, $s0
    ori $v1, $zero, 0x12C0
    sh $v1, 0x8($s4)
    sra $v1, $v0, 31
    sh $zero, 0x1A($s4)
    sh $zero, 0x18($s4)
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x2BC
    sh $v0, 0x6($s4)
.L801B1470:
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, -0xA8
    sltiu $v0, $v0, 0x8
    beq $v0, $zero, .L801B153C
     nop
    lhu $v0, 0x2($s5)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B153C
     nop
    lui $a0, %hi(DrawSuperNovaStayingShell)
    addiu $a0, $a0, %lo(DrawSuperNovaStayingShell)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $a0, %hi(effect_tasks)
    addiu $a0, $a0, %lo(effect_tasks)
    lui $v1, %hi(super_nova_shell_index)
    lhu $v1, %lo(super_nova_shell_index)($v1)
    addu $s4, $v0, $a0
    sll $v0, $v1, 16
    sra $v0, $v0, 15
    lui $at, %hi(super_nova_shell_row)
    addiu $at, $at, %lo(super_nova_shell_row)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addiu $v1, $v1, 0x1
    lui $at, %hi(super_nova_shell_index)
    sh $v1, %lo(super_nova_shell_index)($at)
    addiu $v0, $v0, -0x258
    jal func_80042DA8
     sh $v0, 0x4($s4)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    ori $v1, $zero, 0x12C0
    sh $v1, 0x8($s4)
    sra $v1, $v0, 31
    sh $zero, 0x18($s4)
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x2BC
    sh $v0, 0x6($s4)
.L801B153C:
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0xB4
    bne $v1, $v0, .L801B15B8
     ori $v0, $zero, 0xC4
    lui $a0, %hi(DrawSuperNovaWhiteShell)
    addiu $a0, $a0, %lo(DrawSuperNovaWhiteShell)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s4, $v0, $v1
    addiu $v0, $zero, -0x12C
    sh $v0, 0x6($s4)
    ori $v0, $zero, 0x12C0
    sh $v0, 0x8($s4)
    ori $v0, $zero, 0x28
    sh $zero, 0x4($s4)
    sh $zero, 0x18($s4)
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x182
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0xC4
.L801B15B8:
    bne $v1, $v0, .L801B15E0
     nop
    jal WaitForEffectLoad
     nop
    lui $a0, %hi(super_nova_textures)
    addiu $a0, $a0, %lo(super_nova_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
.L801B15E0:
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0xC8
    bne $v1, $v0, .L801B16A0
     ori $v0, $zero, 0xF5
    lui $a0, %hi(DrawSuperNovaStillGlow)
    addiu $a0, $a0, %lo(DrawSuperNovaStillGlow)
    jal StartEffectTask
     addiu $s3, $zero, -0x12C
    sll $v0, $v0, 5
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    addu $s4, $v0, $s1
    lui $a0, %hi(DrawSuperNovaTurningGlow)
    addiu $a0, $a0, %lo(DrawSuperNovaTurningGlow)
    ori $s2, $zero, 0x1388
    ori $s0, $zero, 0x40
    sh $zero, 0x4($s4)
    sh $s3, 0x6($s4)
    sh $s2, 0x8($s4)
    jal StartEffectTask
     sh $s0, 0x1A($s4)
    sll $v0, $v0, 5
    addu $s4, $v0, $s1
    lui $a0, %hi(DrawSuperNovaBrightGlow)
    addiu $a0, $a0, %lo(DrawSuperNovaBrightGlow)
    sh $zero, 0x4($s4)
    sh $s3, 0x6($s4)
    sh $s2, 0x8($s4)
    jal StartEffectTask
     sh $s0, 0x1A($s4)
    sll $v0, $v0, 5
    addu $s4, $v0, $s1
    lui $a0, %hi(RunSuperNovaSpecks)
    addiu $a0, $a0, %lo(RunSuperNovaSpecks)
    ori $v0, $zero, 0x32
    sh $v0, 0x4($s4)
    addiu $v0, $zero, -0x190
    sh $v0, 0x6($s4)
    ori $v0, $zero, 0x12C0
    ori $s0, $zero, 0x80
    sh $v0, 0x8($s4)
    jal StartEffectTask
     sh $s0, 0x1A($s4)
    sll $v0, $v0, 5
    addu $s4, $v0, $s1
    sh $s0, 0x1A($s4)
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0xF5
.L801B16A0:
    bne $v1, $v0, .L801B16D0
     ori $v0, $zero, 0x28
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x145
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
.L801B16D0:
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0x140
    bne $v1, $v0, .L801B1790
     ori $v0, $zero, 0x14A
    addu $s3, $zero, $zero
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    lui $a2, %hi(super_nova_display_flags)
    addiu $a2, $a2, %lo(super_nova_display_flags)
    andi $v0, $v0, 0xF8
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
    sll $a0, $s3, 16
.L801B1704:
    sra $a0, $a0, 16
    sll $a1, $a0, 1
    addu $v1, $a1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $a1, $a1, $a2
    addiu $v1, $s3, 0x1
    addu $s3, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0xA
    lui $at, %hi(D_80151922)
    addiu $at, $at, %lo(D_80151922)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    lbu $a1, 0x0($a1)
    ori $a0, $a0, 0x4
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v0
    sb $a1, 0x0($at)
    lui $at, %hi(D_80151922)
    addiu $at, $at, %lo(D_80151922)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    bne $v1, $zero, .L801B1704
     sll $a0, $s3, 16
    addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0x10
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0x14A
.L801B1790:
    bne $v1, $v0, .L801B17E0
     nop
    addu $s3, $zero, $zero
    sll $v1, $s3, 16
.L801B17A0:
    lui $v0, %hi(super_nova_targets)
    lw $v0, %lo(super_nova_targets)($v0)
    sra $a0, $v1, 16
    srav $v0, $v0, $a0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B17C8
     addiu $v0, $s3, 0x1
    jal ShowTargetHit
     nop
    addiu $v0, $s3, 0x1
.L801B17C8:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B17A0
     sll $v1, $s3, 16
.L801B17E0:
    lhu $v0, 0x2($s5)
    ori $v1, $zero, 0x15E
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B180C
     addiu $v0, $zero, -0x1
    lui $at, %hi(cinematicEffectActive)
    sb $zero, %lo(cinematicEffectActive)($at)
    sh $v0, 0x0($s5)
.L801B180C:
    lw $ra, 0x58($sp)
    lw $s5, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_lasboss2 801B1834 StartSuperNova
# WHAT IT DOES: Starts the attack.
# HOW: The stage goes black over 16 frames and the actors fade out. The timetable's task is told where the attacker and the targets are. All specks
#      are free at first.
# Entry: the targets, one bit each, and the attacker. Exit: the tasks it starts.
.section .text.StartSuperNova, "ax", @progbits
.globl StartSuperNova
StartSuperNova:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(SuperNovaPacketBufferTask)
    addiu $a0, $a0, %lo(SuperNovaPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    lui $a0, %hi(super_nova_textures)
    addiu $a0, $a0, %lo(super_nova_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(super_nova_targets)
    sw $s1, %lo(super_nova_targets)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(RunSuperNova)
    addiu $a0, $a0, %lo(RunSuperNova)
    jal StartEffectTask
     nop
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
    lui $at, %hi(D_80151918)
    addiu $at, $at, %lo(D_80151918)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s1, $zero
    jal GetTargetsCentre
     addiu $a1, $s0, 0xC
    ori $a0, $zero, 0x1000
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0x10
    addu $a1, $zero, $zero
    sll $a0, $a1, 16
.L801B1908:
    sra $a0, $a0, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addiu $v0, $a1, 0x1
    addu $a1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(D_80151922)
    addiu $at, $at, %lo(D_80151922)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    slti $v0, $v0, 0xA
    ori $a0, $a0, 0x2
    lui $at, %hi(D_80151922)
    addiu $at, $at, %lo(D_80151922)
    addu $at, $at, $v1
    sb $a0, 0x0($at)
    bne $v0, $zero, .L801B1908
     sll $a0, $a1, 16
    addu $a1, $zero, $zero
    sll $v1, $a1, 16
.L801B1970:
    sra $v1, $v1, 16
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(super_nova_specks)
    addiu $at, $at, %lo(super_nova_specks)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $v0, $a1, 0x1
    addu $a1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x64
    bne $v0, $zero, .L801B1970
     sll $v1, $a1, 16
    ori $v0, $zero, 0x29
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x28C
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0x1
    lui $at, %hi(cinematicEffectActive)
    sb $v0, %lo(cinematicEffectActive)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
