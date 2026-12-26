# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_altema 801B0850 RunUltimaScreen
# WHAT IT DOES: Runs the screen: makes it white, hides the stage behind it, opens it on the tunnel and brings the stage back.
# HOW: The bands get brighter for 32 frames. Then two tunnels start, the larger one the faster, and the stage goes black; the white opens from the
#      middle. From frame 74 on the stage gets its light back. Every target is hit in frame 78, and frame 84 ends it.
# Entry: nothing; the running task holds the colours. Exit: the packet pointer moves on; the stage's colour, fade and flags are set.
.section .text.RunUltimaScreen, "ax", @progbits
.globl RunUltimaScreen
RunUltimaScreen:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x20
    beq $v0, $zero, .L801B08EC
     ori $v0, $zero, 0x6
    lui $at, %hi(D_1F80003C)
    sw $v0, %lo(D_1F80003C)($at)
    ori $v0, $zero, 0x1E
    lui $at, %hi(D_1F800040)
    sw $v0, %lo(D_1F800040)($at)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lui $v1, %hi(ultima_packet)
    lw $v1, %lo(ultima_packet)($v1)
    addiu $v0, $v0, 0x70
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    lui $at, %hi(D_1F800008)
    sw $v1, %lo(D_1F800008)($at)
    lw $v0, 0x4($s2)
    nop
    lui $at, %hi(D_1F800044)
    sw $v0, %lo(D_1F800044)($at)
    lh $a1, 0x2($s2)
    jal DrawUltimaWhiteBands
     lui $a0, 0x1F80
    j .L801B0948
     nop
.L801B08EC:
    ori $v0, $zero, 0x3
    lui $at, %hi(D_1F80003C)
    sw $v0, %lo(D_1F80003C)($at)
    ori $v0, $zero, 0x1E
    lui $at, %hi(D_1F800040)
    sw $v0, %lo(D_1F800040)($at)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lui $v1, %hi(ultima_packet)
    lw $v1, %lo(ultima_packet)($v1)
    addiu $v0, $v0, 0x70
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    lui $at, %hi(D_1F800008)
    sw $v1, %lo(D_1F800008)($at)
    lw $v0, 0x8($s2)
    nop
    lui $at, %hi(D_1F800044)
    sw $v0, %lo(D_1F800044)($at)
    lh $a1, 0x2($s2)
    lui $a0, 0x1F80
    jal DrawUltimaOpeningBands
     addiu $a1, $a1, -0x20
.L801B0948:
    lui $at, %hi(ultima_packet)
    sw $v0, %lo(ultima_packet)($at)
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x20
    bne $v1, $v0, .L801B0A28
     slti $v0, $v1, 0x4A
    lui $s0, %hi(RunUltimaTunnel)
    addiu $s0, $s0, %lo(RunUltimaTunnel)
    jal StartEffectTask
     addu $a0, $s0, $zero
    sll $v0, $v0, 5
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    addu $v1, $v0, $s1
    addu $a0, $s0, $zero
    ori $v0, $zero, 0xB6
    sh $v0, 0xC($v1)
    ori $v0, $zero, 0x200
    sh $v0, 0xE($v1)
    ori $v0, $zero, 0xA
    sh $v0, 0x12($v1)
    ori $v0, $zero, 0x107
    ori $s0, $zero, 0x1
    sh $zero, 0x10($v1)
    sh $v0, 0x14($v1)
    jal StartEffectTask
     sh $s0, 0x16($v1)
    sll $v0, $v0, 5
    addu $v1, $v0, $s1
    ori $v0, $zero, 0xDA
    sh $v0, 0xC($v1)
    ori $v0, $zero, 0x228
    sh $v0, 0xE($v1)
    ori $v0, $zero, 0x4
    sh $v0, 0x12($v1)
    ori $v0, $zero, 0x13B
    sh $v0, 0x14($v1)
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    sh $zero, 0x10($v1)
    sh $s0, 0x16($v1)
    ori $v1, $zero, 0x1000
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lui $at, %hi(ultima_stage_level)
    sh $v1, %lo(ultima_stage_level)($at)
    ori $v0, $v0, 0x7
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0x4A
.L801B0A28:
    bne $v0, $zero, .L801B0A98
     ori $v0, $zero, 0x4B
    bne $v1, $v0, .L801B0A50
     nop
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    nop
    andi $v0, $v0, 0xF8
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
.L801B0A50:
    lh $a0, 0x2($s2)
    nop
    addiu $a0, $a0, -0x4A
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    ori $v1, $zero, 0x1000
    subu $v1, $v1, $v0
    lui $at, %hi(ultima_stage_level)
    sh $v1, %lo(ultima_stage_level)($at)
    sll $v1, $v1, 16
    bgez $v1, .L801B0A98
     nop
    lui $at, %hi(ultima_stage_level)
    sh $zero, %lo(ultima_stage_level)($at)
.L801B0A98:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x54
    bne $v0, $zero, .L801B0AB8
     addiu $v0, $zero, -0x1
    lui $at, %hi(ultima_stage_level)
    sh $zero, %lo(ultima_stage_level)($at)
    sh $v0, 0x0($s2)
.L801B0AB8:
    lui $v0, %hi(ultima_stage_level)
    lhu $v0, %lo(ultima_stage_level)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(stage_fade_level)
    sh $v0, %lo(stage_fade_level)($at)
    bne $v1, $zero, .L801B0BA0
     ori $v0, $zero, 0x4E
    lh $v1, 0x2($s2)
    nop
    bne $v1, $v0, .L801B0B20
     nop
    addu $s0, $zero, $zero
    ori $s1, $zero, 0x1
.L801B0AF0:
    lui $v1, %hi(ultima_targets)
    lw $v1, %lo(ultima_targets)($v1)
    sllv $v0, $s1, $s0
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B0B10
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B0B10:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B0AF0
     nop
.L801B0B20:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x20
    beq $v0, $zero, .L801B0B60
     lui $v1, 0x8
    ori $v1, $v1, 0x808
    lui $a0, 0xFF
    lw $v0, 0x4($s2)
    ori $a0, $a0, 0xFFFF
    addu $v0, $v0, $v1
    sw $v0, 0x4($s2)
    slt $v0, $a0, $v0
    beq $v0, $zero, .L801B0B90
     nop
    j .L801B0B90
     sw $a0, 0x4($s2)
.L801B0B60:
    lui $a0, 0xFFFD
    ori $a0, $a0, 0xFDFE
    lui $v1, 0x1
    lw $v0, 0x8($s2)
    ori $v1, $v1, 0x100
    addu $v0, $v0, $a0
    slt $v1, $v1, $v0
    bne $v1, $zero, .L801B0B90
     sw $v0, 0x8($s2)
    lui $v0, 0x1
    ori $v0, $v0, 0x101
    sw $v0, 0x8($s2)
.L801B0B90:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B0BA0:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_altema 801B0BBC RunUltimaBurst
# WHAT IT DOES: Runs the burst of sparks for three frames and then starts the light and the screen's bands.
# HOW: 24 sparks in each frame, all from one place far before the camera. Those of the first frame fly as tables say, the
#      others at random. Turn and size of a spark are random; bit 3 of the size gives the way its pictures run.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.RunUltimaBurst, "ax", @progbits
.globl RunUltimaBurst
RunUltimaBurst:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B0E58
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lh $v0, 0x2($s4)
    nop
    bgtz $v0, .L801B0CEC
     slti $v0, $v0, 0x3
    lh $s0, 0x16($s4)
    addu $s2, $zero, $zero
    lui $v1, %hi(ultima_spark_steps_x)
    addiu $v1, $v1, %lo(ultima_spark_steps_x)
    sll $v0, $s0, 1
    addu $s3, $v0, $v1
.L801B0C24:
    lui $a0, %hi(RunUltimaSpark)
    addiu $a0, $a0, %lo(RunUltimaSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    addiu $v0, $zero, -0x1E
    sh $v0, 0x6($s1)
    ori $v0, $zero, 0x1000
    sh $zero, 0x4($s1)
    sh $v0, 0x8($s1)
    lhu $v0, 0x0($s3)
    sll $v1, $s0, 1
    sll $v0, $v0, 1
    sh $v0, 0xC($s1)
    lui $at, %hi(ultima_spark_steps_y)
    addiu $at, $at, %lo(ultima_spark_steps_y)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    sll $v0, $v0, 1
    sh $v0, 0xE($s1)
    lui $at, %hi(ultima_spark_steps_z)
    addiu $at, $at, %lo(ultima_spark_steps_z)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    sll $v0, $v0, 2
    jal func_80042DA8
     sh $v0, 0x10($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0CB4
     addiu $s2, $s2, 0x1
    addiu $v0, $v1, 0xFFF
.L801B0CB4:
    addiu $s3, $s3, 0x2
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x800
    sh $v0, 0x12($s1)
    srl $v0, $v0, 3
    andi $v0, $v0, 0x1
    sh $v0, 0x16($s1)
    slti $v0, $s2, 0x18
    bne $v0, $zero, .L801B0C24
     addiu $s0, $s0, 0x1
    j .L801B0DD8
     sh $s0, 0x16($s4)
.L801B0CEC:
    beq $v0, $zero, .L801B0DD8
     nop
    addu $s2, $zero, $zero
.L801B0CF8:
    lui $a0, %hi(RunUltimaSpark)
    addiu $a0, $a0, %lo(RunUltimaSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    addiu $v0, $zero, -0x1E
    sh $v0, 0x6($s1)
    ori $v0, $zero, 0x1000
    sh $zero, 0x4($s1)
    jal func_80042DA8
     sh $v0, 0x8($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0D44
     sra $v0, $v0, 7
    addiu $v0, $v1, 0x7F
    sra $v0, $v0, 7
.L801B0D44:
    sll $v0, $v0, 7
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x40
    sll $v0, $v0, 1
    jal func_80042DA8
     sh $v0, 0xC($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0D70
     sra $v0, $v0, 7
    addiu $v0, $v1, 0x7F
    sra $v0, $v0, 7
.L801B0D70:
    sll $v0, $v0, 7
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x40
    lhu $v1, 0xC($s1)
    sll $v0, $v0, 1
    sh $v0, 0xE($s1)
    andi $v1, $v1, 0xF
    addiu $v1, $v1, 0xA
    sll $v1, $v1, 2
    jal func_80042DA8
     sh $v1, 0x10($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0DAC
     addiu $s2, $s2, 0x1
    addiu $v0, $v1, 0xFFF
.L801B0DAC:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x800
    sh $v0, 0x12($s1)
    srl $v0, $v0, 3
    andi $v0, $v0, 0x1
    sh $v0, 0x16($s1)
    slti $v0, $s2, 0x18
    bne $v0, $zero, .L801B0CF8
     nop
.L801B0DD8:
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L801B0E48
     nop
    lui $a0, %hi(RunUltimaLight)
    addiu $a0, $a0, %lo(RunUltimaLight)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    addu $s1, $v0, $s0
    lui $a0, %hi(RunUltimaScreen)
    addiu $a0, $a0, %lo(RunUltimaScreen)
    ori $v0, $zero, 0x12
    sh $zero, 0xC($s1)
    sh $v0, 0xE($s1)
    jal StartEffectTask
     sh $zero, 0x16($s1)
    lui $v1, 0x24
    ori $v1, $v1, 0x2424
    sll $v0, $v0, 5
    addu $v0, $v0, $s0
    sw $zero, 0x4($v0)
    sw $v1, 0x8($v0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B0E48:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B0E58:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_altema 801B0E7C SetUpUltima
# WHAT IT DOES: Puts the burst in its own place, one frame after the start.
# HOW: Ends itself and starts the burst's task.
# Entry: nothing. Exit: nothing.
.section .text.SetUpUltima, "ax", @progbits
.globl SetUpUltima
SetUpUltima:
    addiu $sp, $sp, -0x18
    addiu $v1, $zero, -0x1
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(RunUltimaBurst)
    addiu $a0, $a0, %lo(RunUltimaBurst)
    sw $ra, 0x10($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_altema 801B0EC4 StartUltimaTasks
# WHAT IT DOES: Starts the spell Ultima.
# HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, and plays the two sounds.
# Entry: the targets as bits. Exit: the targets are kept for the hit.
.section .text.StartUltimaTasks, "ax", @progbits
.globl StartUltimaTasks
StartUltimaTasks:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(UltimaPacketBufferTask)
    addiu $a0, $a0, %lo(UltimaPacketBufferTask)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    lui $a0, %hi(ultima_textures)
    addiu $a0, $a0, %lo(ultima_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $at, %hi(ultima_buffer_task)
    sw $v0, %lo(ultima_buffer_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(SetUpUltima)
    addiu $a0, $a0, %lo(SetUpUltima)
    jal StartEffectTask
     nop
    ori $a0, $zero, 0x21
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x136
    lui $at, %hi(ultima_targets)
    sw $s0, %lo(ultima_targets)($at)
    jal PlayEffectSound
     ori $a3, $zero, 0x137
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
