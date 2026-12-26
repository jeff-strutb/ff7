# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_raise 801B0CCC RunLife2Creature
# WHAT IT DOES: Runs the creature of Life 2.
# HOW: Frame 1 tells the battle to show it, frame 26 to take it away. It moves with half its speed until frame 16 and then with all of it. The task
#      ends after frame 42.
# Entry: nothing; the running task holds the place, the turn in step.vx and the creature's step in valueC. Exit: nothing.
.section .text.RunLife2Creature, "ax", @progbits
.globl RunLife2Creature
RunLife2Creature:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    bne $v0, $zero, .L801B0DE0
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801B0D40
     ori $v0, $zero, 0x1A
    jal NewEffectMessage
     ori $a0, $zero, 0x1
    lwl $v1, 0x7($s0)
    lwr $v1, 0x4($s0)
    lwl $a0, 0xB($s0)
    lwr $a0, 0x8($s0)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    lhu $v1, 0xC($s0)
    j .L801B0D50
     sh $v1, 0x10($v0)
.L801B0D40:
    bne $v1, $v0, .L801B0D50
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x2
.L801B0D50:
    lhu $v1, 0x2($s0)
    nop
    addiu $v0, $v1, -0x2
    sltiu $v0, $v0, 0xE
    beq $v0, $zero, .L801B0D8C
     sll $v0, $v1, 16
    lui $a0, %hi(D_80153D22)
    addiu $a0, $a0, %lo(D_80153D22)
    lhu $v0, 0x14($s0)
    lhu $v1, 0x0($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    addu $v1, $v1, $v0
    j .L801B0DB8
     sh $v1, 0x0($a0)
.L801B0D8C:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B0DB8
     nop
    lui $v0, %hi(D_80153D22)
    addiu $v0, $v0, %lo(D_80153D22)
    lhu $v1, 0x0($v0)
    lhu $a0, 0x14($s0)
    nop
    addu $v1, $v1, $a0
    sh $v1, 0x0($v0)
.L801B0DB8:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x2A
    bne $v0, $zero, .L801B0DD0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0DD0:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0DE0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_raise 801B0DF4 RunLife2Mote
# WHAT IT DOES: Draws one mote of light and moves it on.
# HOW: It gets darker with every frame, moves up or down more and more slowly and ends after 16 frames.
# Entry: nothing; the running task holds the place, the size in stepY and the way in valueB. Exit: the packet pointer moves on.
.section .text.RunLife2Mote, "ax", @progbits
.globl RunLife2Mote
RunLife2Mote:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lhu $a2, 0xE($s0)
    addiu $a0, $s0, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $t0, %hi(D_801C3D00)
    addiu $t0, $t0, %lo(D_801C3D00)
    addiu $a0, $t0, -0x4
    ori $a2, $zero, 0xC
    lh $v1, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(revive_packets)
    lw $a3, %lo(revive_packets)($a3)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addiu $v1, $zero, -0x80
    subu $v1, $v1, $v0
    addiu $a1, $a1, 0x70
    lui $at, %hi(D_801C3D02)
    sb $v1, %lo(D_801C3D02)($at)
    lui $at, %hi(D_801C3D01)
    sb $v1, %lo(D_801C3D01)($at)
    jal DrawEffectSpriteFrame
     sb $v1, 0x0($t0)
    lh $v1, 0x2($s0)
    lui $at, %hi(revive_packets)
    sw $v0, %lo(revive_packets)($at)
    slti $v1, $v1, 0x10
    bne $v1, $zero, .L801B0EA4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0EA4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0EF4
     nop
    lhu $v0, 0x6($s0)
    lhu $v1, 0x12($s0)
    lh $a0, 0xE($s0)
    addu $v0, $v0, $v1
    bgez $a0, .L801B0ED4
     sh $v0, 0x6($s0)
    sh $zero, 0xE($s0)
.L801B0ED4:
    lhu $a0, 0x2($s0)
    lhu $v1, 0x12($s0)
    addiu $a0, $a0, 0x1
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    subu $v1, $v1, $v0
    sh $v1, 0x12($s0)
    sh $a0, 0x2($s0)
.L801B0EF4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_raise 801B0F08 RunLife2Beam
# WHAT IT DOES: Draws one beam of light and makes it wider and shorter.
# HOW: A half clear model whose light goes away from frame 2 on. The height sinks more and more slowly and stops at 0. It ends after 10 frames.
# Entry: nothing; the running task holds the place, the turn in stepX, the width in stepY and its growth in stepZ, the height in valueB and what it
#        loses in valueC. Exit: the packet pointer moves on.
.section .text.RunLife2Beam, "ax", @progbits
.globl RunLife2Beam
RunLife2Beam:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0xC($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x10($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    nop
    sw $v0, 0x34($sp)
    lh $v0, 0xE($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x40($sp)
    sw $v0, 0x38($sp)
    lh $v0, 0x12($s1)
    addiu $a1, $sp, 0x38
    jal ScaleMatrix
     sw $v0, 0x3C($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(D_1F800000)
    lui $v0, %hi(life_2_beam_model)
    addiu $v0, $v0, %lo(life_2_beam_model)
    sw $v0, %lo(D_1F800000)($a0)
    ori $v0, $zero, 0x8
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x2
    bne $v0, $zero, .L801B1014
     addiu $v1, $v1, -0x2
    sll $v1, $v1, 4
    ori $v0, $zero, 0x80
    j .L801B1018
     subu $v0, $v0, $v1
.L801B1014:
    ori $v0, $zero, 0x80
.L801B1018:
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(revive_packets)
    lw $a3, %lo(revive_packets)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(revive_packets)
    sw $v0, %lo(revive_packets)($at)
    slti $v1, $v1, 0xA
    bne $v1, $zero, .L801B1058
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1058:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B10B8
     nop
    lhu $v1, 0xE($s1)
    lhu $a0, 0x10($s1)
    lhu $v0, 0x12($s1)
    lhu $a1, 0x14($s1)
    addu $v1, $v1, $a0
    subu $v0, $v0, $a1
    sh $v0, 0x12($s1)
    sll $v0, $v0, 16
    bgez $v0, .L801B1098
     sh $v1, 0xE($s1)
    sh $zero, 0x12($s1)
.L801B1098:
    lhu $a0, 0x2($s1)
    lhu $v1, 0x14($s1)
    addiu $a0, $a0, 0x1
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    subu $v1, $v1, $v0
    sh $v1, 0x14($s1)
    sh $a0, 0x2($s1)
.L801B10B8:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_raise 801B10D0 RunLife2Darkness
# WHAT IT DOES: Makes the battle dark and light again.
# HOW: Frame 0 keeps how every actor looks. In frames 0 to 9 stage and actors fade away. The revived come back in frames 38 to 56, the others and the
#      stage from frame 67 on. The last frame puts every look back.
# Entry: nothing; the running task counts the frames. Exit: the looks of the actors and the stage's fade.
.section .text.RunLife2Darkness, "ax", @progbits
.globl RunLife2Darkness
RunLife2Darkness:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B14B4
     nop
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $t2, $v0, $v1
    lh $v0, 0x2($t2)
    nop
    bne $v0, $zero, .L801B1200
     addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    lui $v0, %hi(battleModels)
    addiu $v0, $v0, %lo(battleModels)
    addiu $t1, $v0, 0x28
    addu $a2, $v0, $zero
    addiu $t0, $v0, 0x14
    addiu $a3, $a2, 0x25
    addu $v1, $zero, $zero
.L801B112C:
    lhu $v0, 0x0($t0)
    nop
    lui $at, %hi(life_2_saved_looks)
    addiu $at, $at, %lo(life_2_saved_looks)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151908)
    addiu $at, $at, %lo(D_80151908)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(D_801DBD22)
    addiu $at, $at, %lo(D_801DBD22)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lbu $v0, 0x0($t1)
    nop
    lui $at, %hi(D_801DBD24)
    addiu $at, $at, %lo(D_801DBD24)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $at, %hi(D_8015190D)
    addiu $at, $at, %lo(D_8015190D)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    addiu $a1, $a1, 0x1
    lui $at, %hi(D_801DBD25)
    addiu $at, $at, %lo(D_801DBD25)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $at, %hi(D_8015190E)
    addiu $at, $at, %lo(D_8015190E)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    addiu $a0, $a0, 0xB9C
    lui $at, %hi(D_801DBD26)
    addiu $at, $at, %lo(D_801DBD26)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lbu $v0, 0x0($a3)
    addiu $v1, $v1, 0x8
    ori $v0, $v0, 0x1
    sb $v0, 0x0($a3)
    sh $zero, 0x0($t0)
    sb $zero, 0x2A($a2)
    sb $zero, 0x29($a2)
    sb $zero, 0x0($t1)
    addiu $t1, $t1, 0xB9C
    addiu $a2, $a2, 0xB9C
    addiu $t0, $t0, 0xB9C
    slti $v0, $a1, 0xA
    bne $v0, $zero, .L801B112C
     addiu $a3, $a3, 0xB9C
.L801B1200:
    lh $a0, 0x2($t2)
    nop
    slti $v0, $a0, 0xA
    beq $v0, $zero, .L801B1250
     sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v1, $v0, $a0
    ori $v0, $zero, 0x687C
.L801B122C:
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    addiu $v0, $v0, -0xB9C
    bltz $v0, .L801B12A8
     nop
    j .L801B122C
     nop
.L801B1250:
    slti $v0, $a0, 0x43
    bne $v0, $zero, .L801B12A8
     addiu $v0, $a0, -0x43
    sll $v0, $v0, 9
    ori $v1, $zero, 0x1000
    subu $v1, $v1, $v0
    addu $a1, $zero, $zero
    ori $a3, $zero, 0x1
    lui $a2, %hi(revive_targets)
    lw $a2, %lo(revive_targets)($a2)
    addu $a0, $zero, $zero
.L801B127C:
    sllv $v0, $a3, $a1
    and $v0, $v0, $a2
    bne $v0, $zero, .L801B129C
     addiu $a1, $a1, 0x1
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
.L801B129C:
    slti $v0, $a1, 0xA
    bne $v0, $zero, .L801B127C
     addiu $a0, $a0, 0xB9C
.L801B12A8:
    lhu $v1, 0x2($t2)
    nop
    addiu $v0, $v1, -0x26
    sltiu $v0, $v0, 0x13
    beq $v0, $zero, .L801B1328
     sll $v0, $v1, 16
    sra $v0, $v0, 16
    addiu $v0, $v0, -0x26
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $v1, $v0
    ori $v0, $zero, 0x1000
    subu $v1, $v0, $v1
    addu $a1, $zero, $zero
    ori $a3, $zero, 0x1
    lui $a2, %hi(revive_targets)
    lw $a2, %lo(revive_targets)($a2)
    addu $a0, $zero, $zero
.L801B12FC:
    sllv $v0, $a3, $a1
    and $v0, $v0, $a2
    beq $v0, $zero, .L801B131C
     addiu $a1, $a1, 0x1
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
.L801B131C:
    slti $v0, $a1, 0xA
    bne $v0, $zero, .L801B12FC
     addiu $a0, $a0, 0xB9C
.L801B1328:
    lh $v1, 0x2($t2)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B1378
     slti $v0, $v1, 0x43
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lh $v0, 0x2($t2)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $a0, $v1, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    j .L801B1394
     addu $v1, $v1, $v0
.L801B1378:
    bne $v0, $zero, .L801B1390
     addiu $v0, $v1, -0x43
    sll $v0, $v0, 9
    ori $v1, $zero, 0x1000
    j .L801B1394
     subu $v1, $v1, $v0
.L801B1390:
    ori $v1, $zero, 0x1000
.L801B1394:
    lui $at, %hi(stage_fade_level)
    sh $v1, %lo(stage_fade_level)($at)
    lh $v0, 0x2($t2)
    nop
    slti $v0, $v0, 0x4B
    bne $v0, $zero, .L801B14A4
     nop
    addu $a1, $zero, $zero
    addu $a0, $zero, $zero
    lui $a2, %hi(D_80151909)
    addiu $a2, $a2, %lo(D_80151909)
    addu $v1, $zero, $zero
.L801B13C4:
    lbu $v0, 0x0($a2)
    nop
    andi $v0, $v0, 0xFE
    sb $v0, 0x0($a2)
    lui $at, %hi(life_2_saved_looks)
    addiu $at, $at, %lo(life_2_saved_looks)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801DBD22)
    addiu $at, $at, %lo(D_801DBD22)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(D_80151908)
    addiu $at, $at, %lo(D_80151908)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $at, %hi(D_801DBD24)
    addiu $at, $at, %lo(D_801DBD24)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    addiu $a1, $a1, 0x1
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $at, %hi(D_801DBD25)
    addiu $at, $at, %lo(D_801DBD25)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    addiu $a2, $a2, 0xB9C
    lui $at, %hi(D_8015190D)
    addiu $at, $at, %lo(D_8015190D)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $at, %hi(D_801DBD26)
    addiu $at, $at, %lo(D_801DBD26)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    addiu $a0, $a0, 0x8
    lui $at, %hi(D_8015190E)
    addiu $at, $at, %lo(D_8015190E)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    slti $v0, $a1, 0xA
    bne $v0, $zero, .L801B13C4
     addiu $v1, $v1, 0xB9C
    addiu $v0, $zero, -0x1
    lui $at, %hi(stage_fade_level)
    sh $zero, %lo(stage_fade_level)($at)
    sh $v0, 0x0($t2)
.L801B14A4:
    lhu $v0, 0x2($t2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($t2)
.L801B14B4:
    jr $ra
     nop

# @routine m_raise 801B14BC RunLife2Light
# WHAT IT DOES: Runs the light of Life 2, which rises from the ground.
# HOW: A beam every third frame in frames 10 to 32, four or five rising motes a frame in frames 24 to 38, and the creature in frame 28. The targets
#      are treated as hit in frame 60; the task ends after frame 75.
# Entry: nothing; the running task holds the place, the turn in step.vx, the size in step.vy and in step.vz 1 for more targets than one. Exit:
#      nothing.
.section .text.RunLife2Light, "ax", @progbits
.globl RunLife2Light
RunLife2Light:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x38
    sw $ra, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    bne $v0, $zero, .L801B18B0
     sw $s0, 0x18($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s2, $v0, $s0
    lhu $v1, 0x2($s2)
    nop
    addiu $v0, $v1, -0xA
    sltiu $v0, $v0, 0x17
    beq $v0, $zero, .L801B15F4
     lui $s3, 0x5555
    ori $s3, $s3, 0x5556
    sll $v0, $v1, 16
    sra $a0, $v0, 16
    mult $a0, $s3
    sra $v0, $v0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    bne $a0, $zero, .L801B15F4
     lui $v0, 0x5D9F
    lh $v1, 0xE($s2)
    ori $v0, $v0, 0x7391
    sll $v1, $v1, 12
    mult $v1, $v0
    lui $a0, %hi(RunLife2Beam)
    addiu $a0, $a0, %lo(RunLife2Beam)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 8
    jal StartEffectTask
     subu $s1, $v0, $v1
    sll $v0, $v0, 5
    addu $s0, $v0, $s0
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    addu $v1, $s1, $zero
    ori $v0, $zero, 0x800
    sh $v0, 0xC($s0)
    sra $v0, $s1, 1
    bgez $s1, .L801B15BC
     sh $v0, 0xE($s0)
    addiu $v1, $s1, 0x7
.L801B15BC:
    mult $s1, $s3
    sra $v0, $v1, 3
    sra $v1, $s1, 31
    sh $v0, 0x10($s0)
    mfhi $v0
    subu $v0, $v0, $v1
    sll $v1, $v0, 17
    sra $v1, $v1, 16
    sll $v0, $v0, 1
    bgez $v1, .L801B15EC
     sh $v0, 0x12($s0)
    addiu $v1, $v1, 0x7
.L801B15EC:
    sra $v0, $v1, 3
    sh $v0, 0x14($s0)
.L801B15F4:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x18
    sltiu $v0, $v0, 0xF
    beq $v0, $zero, .L801B17E0
     nop
    addu $s1, $zero, $zero
    lh $s4, 0xE($s2)
    lh $v0, 0x10($s2)
    nop
    addiu $s5, $v0, 0x4
    blez $s5, .L801B17E0
     sll $s3, $s4, 1
.L801B1628:
    lui $a0, %hi(RunLife2Mote)
    addiu $a0, $a0, %lo(RunLife2Mote)
    jal StartEffectTask
     addiu $s1, $s1, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042DA8
     nop
    div $zero, $v0, $s3
    bne $s3, $zero, .L801B1680
     nop
    break 7
.L801B1680:
    addiu $at, $zero, -0x1
    bne $s3, $at, .L801B1698
     lui $at, 0x8000
    bne $v0, $at, .L801B1698
     nop
    break 6
.L801B1698:
    mfhi $v1
    lhu $v0, 0x4($s0)
    subu $v1, $v1, $s4
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x4($s0)
    lui $v1, 0x8CA2
    ori $v1, $v1, 0x9C05
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    lhu $a0, 0x6($s0)
    subu $v0, $v0, $v1
    subu $a0, $a0, $v0
    jal func_80042DA8
     sh $a0, 0x6($s0)
    div $zero, $v0, $s3
    bne $s3, $zero, .L801B170C
     nop
    break 7
.L801B170C:
    addiu $at, $zero, -0x1
    bne $s3, $at, .L801B1724
     lui $at, 0x8000
    bne $v0, $at, .L801B1724
     nop
    break 6
.L801B1724:
    mfhi $v1
    ori $v0, $zero, 0x555
    sh $v0, 0xE($s0)
    lhu $v0, 0x8($s0)
    subu $v1, $v1, $s4
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x8($s0)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 10
    subu $v0, $v0, $v1
    lh $v1, 0xE($s0)
    addiu $v0, $v0, 0x800
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0xE($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    jal func_80042DA8
     sh $v0, 0x10($s0)
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x64
    subu $v0, $zero, $v0
    sh $v0, 0x12($s0)
    slt $v0, $s1, $s5
    bne $v0, $zero, .L801B1628
     nop
.L801B17E0:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x1C
    bne $v1, $v0, .L801B1848
     ori $v0, $zero, 0x3C
    lui $a0, %hi(RunLife2Creature)
    addiu $a0, $a0, %lo(RunLife2Creature)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    lhu $v1, 0xC($s2)
    addiu $v0, $zero, -0x50
    sh $v0, 0x14($s0)
    sh $v1, 0xC($s0)
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x3C
.L801B1848:
    bne $v1, $v0, .L801B1888
     nop
    addu $s1, $zero, $zero
    ori $s0, $zero, 0x1
.L801B1858:
    lui $v1, %hi(revive_targets)
    lw $v1, %lo(revive_targets)($v1)
    sllv $v0, $s0, $s1
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B1878
     nop
    jal ShowTargetHit
     addu $a0, $s1, $zero
.L801B1878:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L801B1858
     nop
.L801B1888:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x4B
    bne $v0, $zero, .L801B18A0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B18A0:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B18B0:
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

# @routine m_raise 801B18D8 RunAngelWhisperLight
# WHAT IT DOES: Runs the light of Angel Whisper, which falls from above.
# HOW: As the light of Life 2, but the beams are not turned over, the motes start lower and fall, and the creature starts lower and comes down.
# Entry: nothing; the running task holds the place, the turn in step.vx, the size in step.vy and in step.vz 1 for more targets than one. Exit:
#      nothing.
.section .text.RunAngelWhisperLight, "ax", @progbits
.globl RunAngelWhisperLight
RunAngelWhisperLight:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x38
    sw $ra, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    bne $v0, $zero, .L801B1CDC
     sw $s0, 0x18($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s2, $v0, $s0
    lhu $v1, 0x2($s2)
    nop
    addiu $v0, $v1, -0xA
    sltiu $v0, $v0, 0x17
    beq $v0, $zero, .L801B1A0C
     lui $s3, 0x5555
    ori $s3, $s3, 0x5556
    sll $v0, $v1, 16
    sra $a0, $v0, 16
    mult $a0, $s3
    sra $v0, $v0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    bne $a0, $zero, .L801B1A0C
     lui $v0, 0x5D9F
    lh $v1, 0xE($s2)
    ori $v0, $v0, 0x7391
    sll $v1, $v1, 12
    mult $v1, $v0
    lui $a0, %hi(RunLife2Beam)
    addiu $a0, $a0, %lo(RunLife2Beam)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 8
    jal StartEffectTask
     subu $s1, $v0, $v1
    sll $v0, $v0, 5
    addu $s0, $v0, $s0
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    addu $v1, $s1, $zero
    sra $v0, $s1, 1
    sh $zero, 0xC($s0)
    bgez $s1, .L801B19D4
     sh $v0, 0xE($s0)
    addiu $v1, $s1, 0x7
.L801B19D4:
    mult $s1, $s3
    sra $v0, $v1, 3
    sra $v1, $s1, 31
    sh $v0, 0x10($s0)
    mfhi $v0
    subu $v0, $v0, $v1
    sll $v1, $v0, 17
    sra $v1, $v1, 16
    sll $v0, $v0, 1
    bgez $v1, .L801B1A04
     sh $v0, 0x12($s0)
    addiu $v1, $v1, 0x7
.L801B1A04:
    sra $v0, $v1, 3
    sh $v0, 0x14($s0)
.L801B1A0C:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x18
    sltiu $v0, $v0, 0xF
    beq $v0, $zero, .L801B1BFC
     nop
    addu $s1, $zero, $zero
    lh $s4, 0xE($s2)
    lh $v0, 0x10($s2)
    nop
    addiu $s5, $v0, 0x4
    blez $s5, .L801B1BFC
     sll $s3, $s4, 1
.L801B1A40:
    lui $a0, %hi(RunLife2Mote)
    addiu $a0, $a0, %lo(RunLife2Mote)
    jal StartEffectTask
     addiu $s1, $s1, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042DA8
     nop
    div $zero, $v0, $s3
    bne $s3, $zero, .L801B1A98
     nop
    break 7
.L801B1A98:
    addiu $at, $zero, -0x1
    bne $s3, $at, .L801B1AB0
     lui $at, 0x8000
    bne $v0, $at, .L801B1AB0
     nop
    break 6
.L801B1AB0:
    mfhi $v1
    lhu $v0, 0x4($s0)
    subu $v1, $v1, $s4
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x4($s0)
    lui $v1, 0x8CA2
    ori $v1, $v1, 0x9C05
    mult $v0, $v1
    lhu $a1, 0x6($s0)
    sra $v1, $v0, 31
    addiu $a1, $a1, 0x64
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x6($s0)
    div $zero, $v0, $s3
    bne $s3, $zero, .L801B1B28
     nop
    break 7
.L801B1B28:
    addiu $at, $zero, -0x1
    bne $s3, $at, .L801B1B40
     lui $at, 0x8000
    bne $v0, $at, .L801B1B40
     nop
    break 6
.L801B1B40:
    mfhi $v1
    ori $v0, $zero, 0x555
    sh $v0, 0xE($s0)
    lhu $v0, 0x8($s0)
    subu $v1, $v1, $s4
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x8($s0)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 10
    subu $v0, $v0, $v1
    lh $v1, 0xE($s0)
    addiu $v0, $v0, 0x800
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0xE($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    jal func_80042DA8
     sh $v0, 0x10($s0)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x5A
    sh $v0, 0x12($s0)
    slt $v0, $s1, $s5
    bne $v0, $zero, .L801B1A40
     nop
.L801B1BFC:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x1C
    bne $v1, $v0, .L801B1C74
     ori $v0, $zero, 0x3C
    lui $a0, %hi(RunLife2Creature)
    addiu $a0, $a0, %lo(RunLife2Creature)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    lhu $v0, 0x6($s0)
    nop
    addiu $v0, $v0, 0x200
    sh $v0, 0x6($s0)
    lhu $v1, 0xC($s2)
    ori $v0, $zero, 0x3C
    sh $v0, 0x14($s0)
    sh $v1, 0xC($s0)
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x3C
.L801B1C74:
    bne $v1, $v0, .L801B1CB4
     nop
    addu $s1, $zero, $zero
    ori $s0, $zero, 0x1
.L801B1C84:
    lui $v1, %hi(revive_targets)
    lw $v1, %lo(revive_targets)($v1)
    sllv $v0, $s0, $s1
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B1CA4
     nop
    jal ShowTargetHit
     addu $a0, $s1, $zero
.L801B1CA4:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L801B1C84
     nop
.L801B1CB4:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x4B
    bne $v0, $zero, .L801B1CCC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B1CCC:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B1CDC:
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

# @routine m_raise 801B1D04 SetUpLife2Scene
# WHAT IT DOES: Sets up the scene of Life 2 and Angel Whisper.
# HOW: Counts the targets. One target gets the light at its feet, or for Angel Whisper 2560 above it. More targets share one light of twice the size
#      at their middle, at the caster's height. Then the darkness starts and this task ends.
# Entry: nothing; targets, caster and form are in globals. Exit: the only target in a global.
.section .text.SetUpLife2Scene, "ax", @progbits
.globl SetUpLife2Scene
SetUpLife2Scene:
    addiu $sp, $sp, -0x18
    addu $v1, $zero, $zero
    addu $a0, $zero, $zero
    lui $a2, %hi(revive_targets)
    lw $a2, %lo(revive_targets)($a2)
    ori $a1, $zero, 0x1
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sllv $v0, $a1, $v1
.L801B1D28:
    and $v0, $v0, $a2
    beq $v0, $zero, .L801B1D48
     nop
    addiu $a0, $a0, 0x1
    bne $a0, $a1, .L801B1D48
     nop
    lui $at, %hi(life_2_only_target)
    sw $v1, %lo(life_2_only_target)($at)
.L801B1D48:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B1D28
     sllv $v0, $a1, $v1
    addiu $v1, $zero, -0x1
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v0, $zero, 0x1
    bne $a0, $v0, .L801B1F30
     nop
    lui $v0, %hi(revive_second_form)
    lw $v0, %lo(revive_second_form)($v0)
    nop
    beq $v0, $zero, .L801B1E3C
     nop
    lui $a0, %hi(RunAngelWhisperLight)
    addiu $a0, $a0, %lo(RunAngelWhisperLight)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $a0, %hi(life_2_only_target)
    lw $a0, %lo(life_2_only_target)($a0)
    addu $s0, $v0, $s0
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
     addiu $a2, $s0, 0x4
    lui $a0, %hi(life_2_only_target)
    lw $a0, %lo(life_2_only_target)($a0)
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
    lhu $v0, 0x0($at)
    lui $a0, %hi(revive_targets)
    lw $a0, %lo(revive_targets)($a0)
    j .L801B1ECC
     addiu $v0, $v0, -0xA00
.L801B1E3C:
    lui $a0, %hi(RunLife2Light)
    addiu $a0, $a0, %lo(RunLife2Light)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $a0, %hi(life_2_only_target)
    lw $a0, %lo(life_2_only_target)($a0)
    addu $s0, $v0, $s0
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
     addiu $a2, $s0, 0x4
    lui $a1, %hi(life_2_only_target)
    lw $a1, %lo(life_2_only_target)($a1)
    lui $a0, %hi(revive_targets)
    lw $a0, %lo(revive_targets)($a0)
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
.L801B1ECC:
    jal GetTargetsSoundPan
     sh $v0, 0x6($s0)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1A7
    lui $a0, %hi(life_2_only_target)
    lw $a0, %lo(life_2_only_target)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    ori $v0, $zero, 0x2BC
    sh $v0, 0xE($s0)
    sh $zero, 0x10($s0)
    j .L801B1FD4
     sh $v1, 0xC($s0)
.L801B1F30:
    lui $a0, %hi(RunLife2Light)
    addiu $a0, $a0, %lo(RunLife2Light)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s0
    lui $a0, %hi(revive_targets)
    lw $a0, %lo(revive_targets)($a0)
    jal GetTargetsCentre
     addiu $a1, $s0, 0x4
    lui $a1, %hi(revive_caster)
    lw $a1, %lo(revive_caster)($a1)
    lui $a0, %hi(revive_targets)
    lw $a0, %lo(revive_targets)($a0)
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    sh $v1, 0x6($s0)
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    ori $v0, $zero, 0x578
    sh $v0, 0xE($s0)
    ori $v0, $zero, 0x1
    sh $v0, 0x10($s0)
    jal GetTargetsSoundPan
     sh $v1, 0xC($s0)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1A7
.L801B1FD4:
    lui $a0, %hi(RunLife2Darkness)
    addiu $a0, $a0, %lo(RunLife2Darkness)
    jal StartEffectTask
     nop
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
