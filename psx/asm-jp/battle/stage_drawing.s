# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800B9568 DrawBattleStage
# WHAT IT DOES: Draws the stage of the battle for one picture and moves its moving parts.
# HOW: The kind of the stage chooses which parts are drawn and which of them move: 0 is a landscape that passes by, 3
#      has three parts that turn, 2 two rows that pass in opposite directions, 4 three parts that roll, and 1 and 5
#      stand still. Four flags leave the near parts, the walls, the ground or the rain of stage 58 out.
# Entry: nothing. Exit: nothing; stage_ground_model holds the second part of the stage's file.
.section .text.DrawBattleStage, "ax", @progbits
.globl DrawBattleStage
DrawBattleStage:
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    andi $v0, $v0, 0x8
    bne $v0, $zero, .L800B95A8
     sw $s0, 0x10($sp)
    lui $v1, %hi(battleSetup)
    lhu $v1, %lo(battleSetup)($v1)
    ori $v0, $zero, 0x3A
    bne $v1, $v0, .L800B95A8
     nop
    jal DrawStageRain
     nop
.L800B95A8:
    lui $a0, %hi(stage_colour_red)
    lbu $a0, %lo(stage_colour_red)($a0)
    lui $a1, %hi(stage_colour_green)
    lbu $a1, %lo(stage_colour_green)($a1)
    lui $a2, %hi(stage_colour_blue)
    lbu $a2, %lo(stage_colour_blue)($a2)
    jal SetFarColor
     nop
    lui $a0, %hi(D_800F8574)
    addiu $a0, $a0, %lo(D_800F8574)
    addiu $s0, $a0, -0x20
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    jal ApplyChildMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(D_801594E4)
    addiu $v0, $v0, %lo(D_801594E4)
    lw $v1, 0x0($v0)
    addiu $v0, $v0, -0x4
    addu $s1, $v1, $v0
    lbu $v1, 0x0($s1)
    nop
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L800BA100
     sll $v0, $v1, 2
    lui $at, %hi(D_800A065C)
    addiu $at, $at, %lo(D_800A065C)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800B9628:
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L800B96D8
     lui $a0, 0x7FFF
    jal RattleStage
     nop
    ori $a0, $zero, 0x1
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x70
    ori $a0, $zero, 0x5
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x70
    ori $a0, $zero, 0x6
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x70
    ori $a0, $zero, 0x7
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x70
    ori $a0, $zero, 0xB
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x70
    lui $a0, 0x7FFF
.L800B96D8:
    lui $v1, %hi(D_801594E8)
    addiu $v1, $v1, %lo(D_801594E8)
    ori $a0, $a0, 0xFFFF
    lw $v0, 0x0($v1)
    addiu $v1, $v1, -0x8
    and $v0, $v0, $a0
    lui $a0, %hi(stage_hide_flags)
    lbu $a0, %lo(stage_hide_flags)($a0)
    addu $v0, $v0, $v1
    lui $at, %hi(stage_ground_model)
    sw $v0, %lo(stage_ground_model)($at)
    andi $v0, $a0, 0x1
    bne $v0, $zero, .L800BA100
     andi $v0, $a0, 0x4
    bne $v0, $zero, .L800B978C
     ori $a0, $zero, 0x2
    lui $a0, %hi(D_800F85A8)
    addiu $a0, $a0, %lo(D_800F85A8)
    addiu $s0, $a0, -0x20
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    jal ApplyChildMatrix
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x4
    ori $a2, $zero, 0x4
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x40A4
    ori $a0, $zero, 0x3
    ori $a2, $zero, 0x4
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x40A4
    ori $a0, $zero, 0x2
    ori $a2, $zero, 0x4
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x40A4
    ori $a0, $zero, 0x2
.L800B978C:
    ori $a1, $zero, 0x3E8
    ori $a2, $zero, 0x7530
    jal DrawPassingLandscape
     addiu $a3, $zero, -0x63C0
    ori $a0, $zero, 0x3
    ori $a1, $zero, 0x3E8
    ori $a2, $zero, 0x4E20
    jal DrawPassingLandscape
     ori $a3, $zero, 0x7530
    ori $a0, $zero, 0x4
    ori $a1, $zero, 0x3E8
    ori $a2, $zero, 0x2710
    jal DrawPassingLandscape
     ori $a3, $zero, 0x4E20
    ori $a0, $zero, 0x5
    ori $a1, $zero, 0x3E8
    addu $a2, $zero, $zero
    jal DrawPassingLandscape
     ori $a3, $zero, 0x2710
    ori $a0, $zero, 0x6
    ori $a1, $zero, 0x3E8
    addiu $a2, $zero, -0x2710
    jal DrawPassingLandscape
     addu $a3, $zero, $zero
    ori $a0, $zero, 0x7
    ori $a1, $zero, 0x3E8
    addiu $a2, $zero, -0x4E20
    jal DrawPassingLandscape
     addiu $a3, $zero, -0x2710
    ori $a0, $zero, 0x8
    ori $a1, $zero, 0x3E8
    addiu $a2, $zero, -0x7530
    jal DrawPassingLandscape
     addiu $a3, $zero, -0x4E20
    ori $a0, $zero, 0x9
    ori $a1, $zero, 0x3E8
    ori $a2, $zero, 0x63C0
    jal DrawPassingLandscape
     addiu $a3, $zero, -0x7530
    j .L800BA100
     nop
.L800B9830:
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L800B9860
     ori $a0, $zero, 0x1
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x4070
.L800B9860:
    lui $v1, %hi(stage_hide_flags)
    lbu $v1, %lo(stage_hide_flags)($v1)
    nop
    andi $v0, $v1, 0x1
    bne $v0, $zero, .L800B99B8
     lui $a0, 0x7FFF
    andi $v0, $v1, 0x4
    bne $v0, $zero, .L800B98D4
     ori $a0, $zero, 0x2
    ori $a2, $zero, 0x4
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x40A4
    ori $a0, $zero, 0x3
    ori $a2, $zero, 0x4
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x40A4
    ori $a0, $zero, 0x4
    ori $a2, $zero, 0x4
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x40A4
.L800B98D4:
    lui $s0, %hi(D_800F85AA)
    addiu $s0, $s0, %lo(D_800F85AA)
    addiu $a0, $s0, -0x2
    addiu $s1, $s0, -0x22
    lhu $v0, 0x0($s0)
    addu $a1, $s1, $zero
    addiu $v0, $v0, 0x1
    jal RotMatrixYXZ
     sh $v0, 0x0($s0)
    jal ApplyChildMatrix
     addu $a0, $s1, $zero
    ori $a0, $zero, 0x5
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x70
    addiu $a0, $s0, 0x32
    addiu $s1, $s0, 0x12
    lui $v0, %hi(D_800F85DE)
    lhu $v0, %lo(D_800F85DE)($v0)
    nop
    addiu $v0, $v0, 0x2
    lui $at, %hi(D_800F85DE)
    sh $v0, %lo(D_800F85DE)($at)
    jal RotMatrixYXZ
     addu $a1, $s1, $zero
    jal ApplyChildMatrix
     addu $a0, $s1, $zero
    ori $a0, $zero, 0x6
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x70
    addiu $a0, $s0, 0x66
    addiu $s0, $s0, 0x46
    lui $v0, %hi(D_800F8612)
    lhu $v0, %lo(D_800F8612)($v0)
    nop
    addiu $v0, $v0, 0x4
    lui $at, %hi(D_800F8612)
    sh $v0, %lo(D_800F8612)($at)
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    jal ApplyChildMatrix
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x7
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x70
    lui $a0, 0x7FFF
.L800B99B8:
    lui $v1, %hi(D_801594E8)
    addiu $v1, $v1, %lo(D_801594E8)
    ori $a0, $a0, 0xFFFF
    lw $v0, 0x0($v1)
    addiu $v1, $v1, -0x8
    and $v0, $v0, $a0
    addu $v0, $v0, $v1
    lui $at, %hi(stage_ground_model)
    sw $v0, %lo(stage_ground_model)($at)
    j .L800BA100
     nop
.L800B99E4:
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L800B9A60
     lui $v1, 0x7FFF
    ori $a0, $zero, 0x1
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x4070
    lbu $v0, 0x1($s1)
    ori $s0, $zero, 0x5
    slt $v0, $s0, $v0
    beq $v0, $zero, .L800B9A60
     lui $v1, 0x7FFF
    addu $a0, $s0, $zero
.L800B9A30:
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x4070
    lbu $v0, 0x1($s1)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800B9A30
     addu $a0, $s0, $zero
    lui $v1, 0x7FFF
.L800B9A60:
    lui $s0, %hi(D_801594E8)
    addiu $s0, $s0, %lo(D_801594E8)
    ori $v1, $v1, 0xFFFF
    lw $v0, 0x0($s0)
    lui $a0, %hi(stage_hide_flags)
    lbu $a0, %lo(stage_hide_flags)($a0)
    and $v0, $v0, $v1
    addiu $v1, $s0, -0x8
    addu $v0, $v0, $v1
    lui $at, %hi(stage_ground_model)
    sw $v0, %lo(stage_ground_model)($at)
    andi $v0, $a0, 0x1
    bne $v0, $zero, .L800BA100
     andi $v0, $a0, 0x4
    bne $v0, $zero, .L800B9AF0
     ori $a0, $zero, 0x2
    ori $a2, $zero, 0x4
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x40A4
    ori $a0, $zero, 0x3
    ori $a2, $zero, 0x4
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x40A4
    ori $a0, $zero, 0x4
    ori $a2, $zero, 0x4
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x40A4
.L800B9AF0:
    lw $v0, -0x8($s0)
    lbu $s0, 0x1($s1)
    addiu $v0, $v0, -0x1
    slt $v0, $s0, $v0
    beq $v0, $zero, .L800BA100
     addu $a0, $s0, $zero
.L800B9B08:
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x70
    lui $v0, %hi(stageFile)
    lw $v0, %lo(stageFile)($v0)
    addiu $s0, $s0, 0x1
    addiu $v0, $v0, -0x1
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800B9B08
     addu $a0, $s0, $zero
    j .L800BA100
     nop
.L800B9B44:
    lui $v1, 0x7FFF
    lui $a0, %hi(D_801594E8)
    addiu $a0, $a0, %lo(D_801594E8)
    ori $v1, $v1, 0xFFFF
    lw $v0, 0x0($a0)
    addiu $a0, $a0, -0x8
    and $v0, $v0, $v1
    lui $v1, %hi(stage_hide_flags)
    lbu $v1, %lo(stage_hide_flags)($v1)
    addu $v0, $v0, $a0
    lui $at, %hi(stage_ground_model)
    sw $v0, %lo(stage_ground_model)($at)
    andi $v1, $v1, 0x1
    bne $v1, $zero, .L800BA100
     ori $a0, $zero, 0x1
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x70
    ori $a0, $zero, 0x7
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x70
    lui $s0, %hi(D_800F85A8)
    addiu $s0, $s0, %lo(D_800F85A8)
    addu $a0, $s0, $zero
    addiu $s1, $s0, -0x20
    jal RotMatrixYXZ
     addu $a1, $s1, $zero
    jal ApplyChildMatrix
     addu $a0, $s1, $zero
    ori $a0, $zero, 0x2
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x70
    ori $a0, $zero, 0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x70
    addiu $a0, $s0, 0x34
    addiu $s0, $s0, 0x14
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    jal ApplyChildMatrix
     addu $a0, $s0, $zero
    lui $v1, %hi(D_800F85E6)
    lh $v1, %lo(D_800F85E6)($v1)
    addiu $v0, $zero, -0x30D4
    bne $v1, $v0, .L800B9C40
     ori $s0, $zero, 0x3
    lui $at, %hi(D_800F85E6)
    sh $zero, %lo(D_800F85E6)($at)
.L800B9C40:
    lui $v0, %hi(D_800F85E6)
    lhu $v0, %lo(D_800F85E6)($v0)
    nop
    addiu $v0, $v0, -0x64
    lui $at, %hi(D_800F85E6)
    sh $v0, %lo(D_800F85E6)($at)
    addu $a0, $s0, $zero
.L800B9C5C:
    ori $a2, $zero, 0xC
    addu $a3, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addiu $s0, $s0, 0x1
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x70
    slti $v0, $s0, 0x6
    bne $v0, $zero, .L800B9C5C
     addu $a0, $s0, $zero
    ori $s0, $zero, 0x9
.L800B9C88:
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    addu $a3, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addiu $s0, $s0, 0x1
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x70
    slti $v0, $s0, 0xB
    bne $v0, $zero, .L800B9C88
     nop
    lui $a0, %hi(D_800F8644)
    addiu $a0, $a0, %lo(D_800F8644)
    addiu $s0, $a0, -0x20
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    jal ApplyChildMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(D_800F864E)
    lh $v0, %lo(D_800F864E)($v0)
    nop
    bne $v0, $zero, .L800B9CF0
     ori $s0, $zero, 0x3
    ori $v0, $zero, 0x30D4
    lui $at, %hi(D_800F864E)
    sh $v0, %lo(D_800F864E)($at)
.L800B9CF0:
    lui $v0, %hi(D_800F864E)
    lhu $v0, %lo(D_800F864E)($v0)
    nop
    addiu $v0, $v0, -0x64
    lui $at, %hi(D_800F864E)
    sh $v0, %lo(D_800F864E)($at)
    addu $a0, $s0, $zero
.L800B9D0C:
    ori $a2, $zero, 0xC
    addu $a3, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addiu $s0, $s0, 0x1
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x70
    slti $v0, $s0, 0x6
    bne $v0, $zero, .L800B9D0C
     addu $a0, $s0, $zero
    ori $s0, $zero, 0x9
    addu $a0, $s0, $zero
.L800B9D3C:
    ori $a2, $zero, 0xC
    addu $a3, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addiu $s0, $s0, 0x1
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x70
    slti $v0, $s0, 0xB
    bne $v0, $zero, .L800B9D3C
     addu $a0, $s0, $zero
    lui $a0, %hi(D_800F8610)
    addiu $a0, $a0, %lo(D_800F8610)
    addiu $s0, $a0, -0x20
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    jal ApplyChildMatrix
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x6
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x70
    jal SwayStageNode
     addu $a0, $zero, $zero
    jal SwayStageNode
     ori $a0, $zero, 0x1
    j .L800BA100
     nop
.L800B9DB4:
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L800B9E08
     lui $a0, 0x7FFF
    ori $a0, $zero, 0x1
    ori $a2, $zero, 0x3
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x40A4
    ori $a0, $zero, 0x5
    ori $a2, $zero, 0x3
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x40A4
    lui $a0, 0x7FFF
.L800B9E08:
    lui $v1, %hi(D_801594E8)
    addiu $v1, $v1, %lo(D_801594E8)
    ori $a0, $a0, 0xFFFF
    lw $v0, 0x0($v1)
    addiu $v1, $v1, -0x8
    and $v0, $v0, $a0
    lui $a0, %hi(stage_hide_flags)
    lbu $a0, %lo(stage_hide_flags)($a0)
    addu $v0, $v0, $v1
    lui $at, %hi(stage_ground_model)
    sw $v0, %lo(stage_ground_model)($at)
    andi $v0, $a0, 0x1
    bne $v0, $zero, .L800BA100
     andi $v0, $a0, 0x4
    bne $v0, $zero, .L800B9EB8
     addiu $s2, $zero, -0x9C4
    ori $a0, $zero, 0x2
    ori $a2, $zero, 0x4
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x40A4
    lui $a0, %hi(D_800F8644)
    addiu $a0, $a0, %lo(D_800F8644)
    addiu $s0, $a0, -0x20
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    jal ApplyChildMatrix
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x3
    ori $a2, $zero, 0x4
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x40A4
    ori $a0, $zero, 0x4
    ori $a2, $zero, 0x4
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x40A4
.L800B9EB8:
    lui $s0, %hi(D_800F85AC)
    addiu $s0, $s0, %lo(D_800F85AC)
    addiu $a0, $s0, -0x4
    addiu $s1, $s0, -0x24
    addu $a1, $s1, $zero
    lhu $v0, 0x0($s0)
    lui $at, %hi(D_800F85B2)
    sh $s2, %lo(D_800F85B2)($at)
    addiu $v0, $v0, 0x8
    jal RotMatrixYXZ
     sh $v0, 0x0($s0)
    jal ApplyChildMatrix
     addu $a0, $s1, $zero
    ori $a0, $zero, 0x6
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x4070
    addiu $a0, $s0, 0x30
    addiu $s1, $s0, 0x10
    lui $v0, %hi(D_800F85E0)
    lhu $v0, %lo(D_800F85E0)($v0)
    lui $at, %hi(D_800F85E6)
    sh $s2, %lo(D_800F85E6)($at)
    addiu $v0, $v0, 0x6
    lui $at, %hi(D_800F85E0)
    sh $v0, %lo(D_800F85E0)($at)
    jal RotMatrixYXZ
     addu $a1, $s1, $zero
    jal ApplyChildMatrix
     addu $a0, $s1, $zero
    ori $a0, $zero, 0x7
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x4070
    addiu $a0, $s0, 0x64
    addiu $s0, $s0, 0x44
    lui $v0, %hi(D_800F8614)
    lhu $v0, %lo(D_800F8614)($v0)
    lui $at, %hi(D_800F861A)
    sh $s2, %lo(D_800F861A)($at)
    addiu $v0, $v0, 0x4
    lui $at, %hi(D_800F8614)
    sh $v0, %lo(D_800F8614)($at)
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    jal ApplyChildMatrix
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x8
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x4070
    j .L800BA100
     nop
.L800B9FB0:
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L800BA02C
     lui $v1, 0x7FFF
    ori $a0, $zero, 0x1
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x70
    lbu $v0, 0x1($s1)
    ori $s0, $zero, 0x5
    slt $v0, $s0, $v0
    beq $v0, $zero, .L800BA02C
     lui $v1, 0x7FFF
    addu $a0, $s0, $zero
.L800B9FFC:
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x70
    lbu $v0, 0x1($s1)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800B9FFC
     addu $a0, $s0, $zero
    lui $v1, 0x7FFF
.L800BA02C:
    lui $s0, %hi(D_801594E8)
    addiu $s0, $s0, %lo(D_801594E8)
    ori $v1, $v1, 0xFFFF
    lw $v0, 0x0($s0)
    lui $a0, %hi(stage_hide_flags)
    lbu $a0, %lo(stage_hide_flags)($a0)
    and $v0, $v0, $v1
    addiu $v1, $s0, -0x8
    addu $v0, $v0, $v1
    lui $at, %hi(stage_ground_model)
    sw $v0, %lo(stage_ground_model)($at)
    andi $v0, $a0, 0x1
    bne $v0, $zero, .L800BA100
     andi $v0, $a0, 0x4
    bne $v0, $zero, .L800BA0BC
     ori $a0, $zero, 0x2
    ori $a2, $zero, 0x4
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x40A4
    ori $a0, $zero, 0x3
    ori $a2, $zero, 0x4
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x40A4
    ori $a0, $zero, 0x4
    ori $a2, $zero, 0x4
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x40A4
.L800BA0BC:
    lw $v0, -0x8($s0)
    lbu $s0, 0x1($s1)
    j .L800BA0F4
     addiu $v0, $v0, -0x1
.L800BA0CC:
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x70
    lui $v0, %hi(stageFile)
    lw $v0, %lo(stageFile)($v0)
    addiu $s0, $s0, 0x1
    addiu $v0, $v0, -0x1
.L800BA0F4:
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800BA0CC
     addu $a0, $s0, $zero
.L800BA100:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @table battle 800A065C D_800A065C
.section .rodata.D_800A065C, "a", @progbits
.globl D_800A065C
D_800A065C:
    .word .L800B9628
    .word .L800B99E4
    .word .L800B9B44
    .word .L800B9830
    .word .L800B9DB4
    .word .L800B9FB0

# @routine battle 800BA11C DrawPassingLandscape
# WHAT IT DOES: Draws one stretch of a landscape that passes by, and moves it on.
# HOW: The stretch goes back to its start when it has come exactly to its end. Every stretch is the same three parts.
# Entry: the node of the stretch, the step, where it starts and where it ends. Exit: nothing.
.section .text.DrawPassingLandscape, "ax", @progbits
.globl DrawPassingLandscape
DrawPassingLandscape:
    addiu $sp, $sp, -0x28
    sw $s4, 0x20($sp)
    addu $s4, $a1, $zero
    andi $a0, $a0, 0xFF
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sw $s2, 0x18($sp)
    sll $s2, $v0, 2
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_800F8574)
    addiu $s0, $s0, %lo(D_800F8574)
    addu $a0, $s2, $s0
    addiu $s0, $s0, -0x20
    addu $s0, $s2, $s0
    addu $a1, $s0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a3, $zero
    sw $s3, 0x1C($sp)
    sw $ra, 0x24($sp)
    jal RotMatrixYXZ
     addu $s3, $a2, $zero
    jal ApplyChildMatrix
     addu $a0, $s0, $zero
    sll $s1, $s1, 16
    lui $at, %hi(D_800F8580)
    addiu $at, $at, %lo(D_800F8580)
    addu $at, $at, $s2
    lh $v0, 0x0($at)
    sra $s1, $s1, 16
    bne $v0, $s1, .L800BA1B0
     ori $a0, $zero, 0x8
    lui $at, %hi(D_800F8580)
    addiu $at, $at, %lo(D_800F8580)
    addu $at, $at, $s2
    sh $s3, 0x0($at)
.L800BA1B0:
    ori $a2, $zero, 0xC
    addu $a3, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $at, %hi(D_800F8580)
    addiu $at, $at, %lo(D_800F8580)
    addu $at, $at, $s2
    lhu $v0, 0x0($at)
    nop
    addu $v0, $s4, $v0
    lui $at, %hi(D_800F8580)
    addiu $at, $at, %lo(D_800F8580)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x70
    ori $a0, $zero, 0x9
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x70
    ori $a0, $zero, 0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $zero, $zero
    jal DrawFadedStagePart
     addiu $a1, $a1, 0x70
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800BA24C RattleStage
# WHAT IT DOES: Makes the stage rattle as on a train.
# HOW: Two counters, one of 4 pictures and one of 32. The stage is 40 higher when the first is 0 and 80 when the
#      second is.
# Entry: nothing. Exit: nothing.
.section .text.RattleStage, "ax", @progbits
.globl RattleStage
RattleStage:
    addiu $sp, $sp, -0x10
    lui $a2, %hi(stageShakeCounter)
    addiu $a2, $a2, %lo(stageShakeCounter)
    lh $v0, 0x0($a2)
    lui $v1, %hi(D_800F857E)
    addiu $v1, $v1, %lo(D_800F857E)
    sh $zero, 0x0($v1)
    bne $v0, $zero, .L800BA278
     addu $a1, $v0, $zero
    addiu $v0, $zero, -0x28
    sh $v0, 0x0($v1)
.L800BA278:
    lh $v0, 0x2($a2)
    nop
    bne $v0, $zero, .L800BA298
     addu $a0, $v0, $zero
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, -0x50
    sh $v0, 0x0($v1)
.L800BA298:
    addiu $v0, $a1, -0x1
    andi $v0, $v0, 0x3
    sh $v0, 0x0($a2)
    addiu $v0, $a0, -0x1
    andi $v0, $v0, 0x1F
    sh $v0, 0x2($a2)
    addiu $sp, $sp, 0x10
    jr $ra
     nop

# @routine battle 800BA2BC SwayStageNode
# WHAT IT DOES: Lets one node of the stage sway up and down.
# HOW: Its counter runs from 31 to 0; the node goes up by 25 in the one half and down in the other.
# Entry: the node, 0 or 1. Exit: nothing.
.section .text.SwayStageNode, "ax", @progbits
.globl SwayStageNode
SwayStageNode:
    sll $v1, $a0, 1
    lui $at, %hi(stageShakeCounter)
    addiu $at, $at, %lo(stageShakeCounter)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L800BA304
     addu $v0, $v1, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_800F857E)
    addiu $at, $at, %lo(D_800F857E)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    j .L800BA328
     addiu $v1, $v1, -0x19
.L800BA304:
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_800F857E)
    addiu $at, $at, %lo(D_800F857E)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    addiu $v1, $v1, 0x19
.L800BA328:
    lui $at, %hi(D_800F857E)
    addiu $at, $at, %lo(D_800F857E)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $v0, %hi(stageShakeCounter)
    addiu $v0, $v0, %lo(stageShakeCounter)
    sll $v1, $a0, 1
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, -0x1
    andi $v0, $v0, 0x1F
    jr $ra
     sh $v0, 0x0($v1)

# @routine battle 800BA360 DrawFadedStagePart
# WHAT IT DOES: Draws one part of the stage with the stage's fade.
# HOW: Fills a request in fast RAM. The top bit of the part's place in the file makes it half clear.
# Entry: the part, the drawing list, how far depths are shifted, more flags. Exit: the packet pointer moves on.
.section .text.DrawFadedStagePart, "ax", @progbits
.globl DrawFadedStagePart
DrawFadedStagePart:
    addiu $sp, $sp, -0x20
    lui $t0, 0x7FFF
    ori $t0, $t0, 0xFFFF
    sll $v0, $a0, 2
    lui $a0, 0x1F80
    sw $ra, 0x18($sp)
    lui $at, %hi(D_801594E4)
    addiu $at, $at, %lo(D_801594E4)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F80032C)
    sh $v0, %lo(D_1F80032C)($at)
    lui $v0, %hi(stageFile)
    addiu $v0, $v0, %lo(stageFile)
    ori $a3, $a3, 0x180
    and $t0, $v1, $t0
    addu $t0, $t0, $v0
    slti $v1, $v1, 0x0
    sll $v1, $v1, 3
    or $v1, $v1, $a3
    lui $v0, %hi(stage_fade_level)
    lhu $v0, %lo(stage_fade_level)($v0)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lui $at, %hi(D_1F80032E)
    sh $zero, %lo(D_1F80032E)($at)
    lui $at, %hi(D_1F800328)
    sh $zero, %lo(D_1F800328)($at)
    lui $at, %hi(D_1F800320)
    sw $t0, %lo(D_1F800320)($at)
    lui $at, %hi(D_1F800324)
    sw $v1, %lo(D_1F800324)($at)
    lui $at, %hi(D_1F80032A)
    sh $v0, %lo(D_1F80032A)($at)
    jal DrawEffectModel
     ori $a0, $a0, 0x320
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
