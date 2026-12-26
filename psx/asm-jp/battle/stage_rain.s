# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800C57B0 SetupStageRain
# WHAT IT DOES: Gives the 256 drops of the rain their first places.
# HOW: All start high up, each at another height and another place around the middle of the stage.
# Entry: nothing. Exit: stageRain.
.section .text.SetupStageRain, "ax", @progbits
.globl SetupStageRain
SetupStageRain:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(stageRain)
    addiu $v0, $v0, %lo(stageRain)
    sw $s1, 0x14($sp)
    addiu $s1, $v0, 0x3800
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s0, 0x10($sp)
    addiu $s0, $v0, 0x30
    sw $ra, 0x1C($sp)
.L800C57D8:
    jal AiRandomWord
     addiu $s2, $s2, 0x1
    andi $v0, $v0, 0x3FFF
    addiu $v0, $v0, -0x2000
    jal AiRandomWord
     sh $v0, -0x8($s0)
    srl $v1, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    addiu $v0, $zero, -0x2710
    subu $v0, $v0, $v1
    jal AiRandomWord
     sh $v0, -0x6($s0)
    andi $v0, $v0, 0x3FFF
    addiu $v0, $v0, -0x2000
    sh $v0, -0x4($s0)
    lui $v0, %hi(battle_camera_matrix)
    addiu $v0, $v0, %lo(battle_camera_matrix)
    sh $zero, -0x10($s0)
    sh $zero, -0xE($s0)
    sh $zero, -0xC($s0)
    sw $v0, 0x0($s0)
    addiu $s0, $s0, 0x34
    sb $zero, 0x0($s1)
    sb $zero, 0x1($s1)
    slti $v0, $s2, 0x100
    bne $v0, $zero, .L800C57D8
     addiu $s1, $s1, 0x2
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800C5864 DrawStageRain
# WHAT IT DOES: Lets the rain fall and draws it.
# HOW: A drop falls 400 each picture. Below the ground it becomes a splash of seven pictures on the ground, then it starts
#      again from above.
# Entry: nothing. Exit: nothing.
.section .text.DrawStageRain, "ax", @progbits
.globl DrawStageRain
DrawStageRain:
    addiu $sp, $sp, -0x30
    sw $s2, 0x20($sp)
    lui $s2, %hi(stageRain)
    addiu $s2, $s2, %lo(stageRain)
    sw $s0, 0x18($sp)
    addiu $s0, $s2, 0x3800
    sw $s4, 0x28($sp)
    addu $s4, $zero, $zero
    sw $s3, 0x24($sp)
    addiu $s3, $s2, 0x3801
    sw $s1, 0x1C($sp)
    addiu $s1, $s2, 0x20
    sw $ra, 0x2C($sp)
.L800C5898:
    lbu $v1, 0x0($s0)
    nop
    beq $v1, $zero, .L800C58B8
     ori $v0, $zero, 0x8
    beq $v1, $v0, .L800C58E0
     nop
    j .L800C5900
     sh $zero, 0xA($s1)
.L800C58B8:
    lh $v0, 0xA($s1)
    nop
    blez $v0, .L800C58D4
     addu $v1, $v0, $zero
    ori $v0, $zero, 0x1
    j .L800C5900
     sb $v0, 0x0($s0)
.L800C58D4:
    addiu $v0, $v1, 0x190
    j .L800C5900
     sh $v0, 0xA($s1)
.L800C58E0:
    jal AiRandomWord
     sb $zero, 0x0($s0)
    srl $v1, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    addiu $v0, $zero, -0x2710
    subu $v0, $v0, $v1
    sh $v0, 0xA($s1)
.L800C5900:
    addu $a0, $s1, $zero
    jal RotMatrixYXZ
     addu $a1, $s2, $zero
    jal ApplyChildMatrix
     addu $a0, $s2, $zero
    lbu $v0, 0x0($s0)
    nop
    bne $v0, $zero, .L800C593C
     nop
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    jal DrawRainStreak
     addiu $a0, $a0, 0x70
    j .L800C5970
     nop
.L800C593C:
    lbu $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x1
    sb $v0, 0x0($s0)
    lbu $v0, 0x0($s3)
    nop
    addiu $v0, $v0, 0x20
    sb $v0, 0x0($s3)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lbu $a1, 0x0($s3)
    jal DrawRainSplash
     addiu $a0, $a0, 0x4078
.L800C5970:
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    addiu $s1, $s1, 0x34
    addiu $s2, $s2, 0x34
    addiu $s3, $s3, 0x2
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x100
    bne $v0, $zero, .L800C5898
     addiu $s0, $s0, 0x2
    lw $ra, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine battle 800C59B8 DrawRainSplash
# WHAT IT DOES: Draws the splash of a drop on the ground.
# HOW: A polygon of the picture whose corners are projected with the drop's place.
# Entry: the layer, the picture's place in the texture. Exit: the end of the packets.
.section .text.DrawRainSplash, "ax", @progbits
.globl DrawRainSplash
DrawRainSplash:
    addiu $sp, $sp, -0x38
    sw $s0, 0x28($sp)
    lui $s0, %hi(battle_packet_pointer)
    lw $s0, %lo(battle_packet_pointer)($s0)
    sw $s2, 0x30($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x2C($sp)
    addu $s1, $a1, $zero
    sw $ra, 0x34($sp)
    jal SetPolyFT4
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x140
    ori $a1, $zero, 0x1FE
    ori $v0, $zero, 0x28A
    jal GetClut
     sh $v0, 0x16($s0)
    lui $v1, 0x1F80
    ori $v1, $v1, 0x8
    lui $a0, %hi(rainSplashCorners)
    addiu $a0, $a0, %lo(rainSplashCorners)
    addiu $a1, $a0, 0x8
    sh $v0, 0xE($s0)
    ori $v0, $zero, 0x80
    sb $v0, 0x4($s0)
    sb $v0, 0x5($s0)
    sb $v0, 0x6($s0)
    addiu $v0, $s0, 0x8
    sw $v0, 0x10($sp)
    addiu $v0, $s0, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s0, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s0, 0x20
    sw $v0, 0x1C($sp)
    lui $v0, 0x1F80
    addiu $a2, $a0, 0x10
    addiu $a3, $a0, 0x18
    sw $v0, 0x20($sp)
    jal RotTransPers4
     sw $v1, 0x24($sp)
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    ori $v0, $zero, 0xA0
    sb $s1, 0xC($s0)
    addiu $v1, $s1, 0x20
    sb $v0, 0xD($s0)
    sb $v0, 0x15($s0)
    ori $v0, $zero, 0xC0
    sb $v1, 0x14($s0)
    sb $v1, 0x24($s0)
    lw $v1, 0x0($s0)
    lui $a1, 0xFF00
    sb $s1, 0x1C($s0)
    sb $v0, 0x1D($s0)
    sb $v0, 0x25($s0)
    lw $v0, 0x0($s2)
    and $v1, $v1, $a1
    and $v0, $v0, $a0
    or $v1, $v1, $v0
    addiu $v0, $s0, 0x28
    sw $v1, 0x0($s0)
    lw $v1, 0x0($s2)
    and $s0, $s0, $a0
    and $v1, $v1, $a1
    or $v1, $v1, $s0
    sw $v1, 0x0($s2)
    lw $ra, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine battle 800C5ADC DrawRainStreak
# WHAT IT DOES: Draws a drop that falls.
# HOW: A line from almost black to grey, sorted in by the depth of its end.
# Entry: the list by depth. Exit: the end of the packets.
.section .text.DrawRainStreak, "ax", @progbits
.globl DrawRainStreak
DrawRainStreak:
    addiu $sp, $sp, -0x30
    sw $s2, 0x20($sp)
    lui $s2, %hi(battle_packet_pointer)
    lw $s2, %lo(battle_packet_pointer)($s2)
    sw $s3, 0x24($sp)
    addu $s3, $a0, $zero
    sw $ra, 0x28($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    jal SetLineG2
     addu $a0, $s2, $zero
    lui $s1, %hi(rainStreakEnds)
    addiu $s1, $s1, %lo(rainStreakEnds)
    addu $a0, $s1, $zero
    addiu $a1, $s2, 0x8
    addiu $a2, $sp, 0x10
    addiu $s0, $sp, 0x14
    jal RotTransPers
     addu $a3, $s0, $zero
    addiu $a0, $s1, 0x8
    addiu $a1, $s2, 0x10
    addiu $a2, $sp, 0x10
    jal RotTransPers
     addu $a3, $s0, $zero
    ori $v1, $zero, 0x80
    sb $v1, 0xC($s2)
    sb $v1, 0xD($s2)
    sb $v1, 0xE($s2)
    ori $v1, $zero, 0x1
    sra $a0, $v0, 2
    slti $v0, $a0, 0x2
    sb $v1, 0x4($s2)
    sb $v1, 0x5($s2)
    bne $v0, $zero, .L800C5B7C
     sb $v1, 0x6($s2)
    slti $v0, $a0, 0x1001
    bne $v0, $zero, .L800C5B84
     lui $a1, 0xFF
    j .L800C5B84
     ori $a0, $zero, 0x1000
.L800C5B7C:
    ori $a0, $zero, 0x2
    lui $a1, 0xFF
.L800C5B84:
    ori $a1, $a1, 0xFFFF
    sll $a0, $a0, 2
    addu $a0, $a0, $s3
    lui $a2, 0xFF00
    lw $v0, 0x0($a0)
    lw $v1, 0x0($s2)
    lw $v0, 0x0($v0)
    and $v1, $v1, $a2
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    sw $v1, 0x0($s2)
    lw $a0, 0x0($a0)
    addiu $v0, $s2, 0x14
    lw $v1, 0x0($a0)
    and $a1, $s2, $a1
    and $v1, $v1, $a2
    or $v1, $v1, $a1
    sw $v1, 0x0($a0)
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
