# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_daichi 801B0028 DrawBreathOfEarthSpark
# WHAT IT DOES: Draws one spark beside a light.
# HOW: An animated sprite that faces the camera, one picture for each frame. The task ends behind the last picture.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawBreathOfEarthSpark, "ax", @progbits
.globl DrawBreathOfEarthSpark
DrawBreathOfEarthSpark:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x1000
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x8
    lui $v1, %hi(D_801B7780)
    addiu $v1, $v1, %lo(D_801B7780)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(earth_breath_packet_pointer)
    lw $a3, %lo(earth_breath_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(earth_breath_packet_pointer)
    sw $v0, %lo(earth_breath_packet_pointer)($at)
    bne $v1, $zero, .L801B00D4
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801B6C14)
    lbu $v1, %lo(D_801B6C14)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B00D4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B00D4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_daichi 801B00E8 DrawBreathOfEarthTrail
# WHAT IT DOES: Draws the tail behind a light.
# HOW: An upright textured quad between each two places that follow each other. The first and the last piece have pictures of their own with a round
#      end. A quad that is spoiled by its place before the camera is left out.
# Entry: the tail, its brightness (0x1000 is all). Exit: the packet pointer moves on.
.section .text.DrawBreathOfEarthTrail, "ax", @progbits
.globl DrawBreathOfEarthTrail
DrawBreathOfEarthTrail:
    addiu $sp, $sp, -0x48
    sw $s4, 0x40($sp)
    addu $s4, $a0, $zero
    sw $s0, 0x30($sp)
    addu $s0, $a1, $zero
    sw $s1, 0x34($sp)
    lui $s1, %hi(battle_camera_matrix)
    addiu $s1, $s1, %lo(battle_camera_matrix)
    addu $a0, $s1, $zero
    sw $ra, 0x44($sp)
    sw $s3, 0x3C($sp)
    jal SetRotMatrix
     sw $s2, 0x38($sp)
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $a2, 0x30C3
    ori $a2, $a2, 0xC31
    sll $s0, $s0, 7
    sra $s0, $s0, 12
    sll $a0, $s0, 16
    sll $v0, $s0, 8
    lui $v1, 0x2E00
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    lui $v0, %hi(earth_breath_tail_work)
    lw $v0, %lo(earth_breath_tail_work)($v0)
    or $a0, $a0, $s0
    sw $a0, 0x2C($v0)
    lh $a1, 0x2($s4)
    lh $a0, 0x0($s4)
    addiu $v0, $a1, -0x15
    subu $a0, $a0, $v0
    addiu $a0, $a0, -0x1
    mult $a0, $a2
    addu $s3, $zero, $zero
    lui $s1, %hi(earth_breath_packet_pointer)
    lw $s1, %lo(earth_breath_packet_pointer)($s1)
    sra $v1, $a0, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $a3, $v0, $v1
    sll $v0, $a3, 2
    addu $v0, $v0, $a3
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    blez $a1, .L801B03B0
     subu $a3, $a0, $v0
    addiu $s0, $s1, 0x16
.L801B01A8:
    sll $v1, $a3, 3
    addu $v1, $s4, $v1
    lui $a2, 0x30C3
    lui $a0, %hi(earth_breath_tail_work)
    lw $a0, %lo(earth_breath_tail_work)($a0)
    lhu $v0, 0x4($v1)
    ori $a2, $a2, 0xC31
    sh $v0, 0x0($a0)
    lhu $v0, 0x6($v1)
    addiu $a1, $a3, 0x1
    addiu $v0, $v0, -0x64
    sh $v0, 0x2($a0)
    lhu $v0, 0x8($v1)
    mult $a1, $a2
    sh $v0, 0x4($a0)
    lhu $v0, 0x4($v1)
    nop
    sh $v0, 0x8($a0)
    lhu $v0, 0x6($v1)
    nop
    addiu $v0, $v0, 0x64
    sh $v0, 0xA($a0)
    lhu $v0, 0x8($v1)
    sra $v1, $a1, 31
    sh $v0, 0xC($a0)
    mfhi $v0
    sra $v0, $v0, 2
    subu $s2, $v0, $v1
    sll $v0, $s2, 2
    addu $v0, $v0, $s2
    sll $v0, $v0, 2
    addu $v0, $v0, $s2
    subu $s2, $a1, $v0
    sll $v1, $s2, 3
    addu $v1, $s4, $v1
    lhu $v0, 0x4($v1)
    nop
    sh $v0, 0x10($a0)
    lhu $v0, 0x6($v1)
    nop
    addiu $v0, $v0, -0x64
    sh $v0, 0x12($a0)
    lhu $v0, 0x8($v1)
    nop
    sh $v0, 0x14($a0)
    lhu $v0, 0x4($v1)
    addiu $a2, $a0, 0x10
    sh $v0, 0x18($a0)
    lhu $v0, 0x6($v1)
    addiu $a3, $a0, 0x18
    addiu $v0, $v0, 0x64
    sh $v0, 0x1A($a0)
    lhu $v0, 0x8($v1)
    addiu $a1, $a0, 0x8
    sh $v0, 0x1C($a0)
    addiu $v0, $s1, 0x8
    sw $v0, 0x10($sp)
    addiu $v0, $s1, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s1, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s1, 0x20
    sw $v0, 0x1C($sp)
    addiu $v0, $a0, 0x24
    sw $v0, 0x20($sp)
    addiu $v0, $a0, 0x28
    jal RotAverage4
     sw $v0, 0x24($sp)
    lui $a0, %hi(earth_breath_tail_work)
    lw $a0, %lo(earth_breath_tail_work)($a0)
    nop
    sw $v0, 0x20($a0)
    lw $v0, 0x28($a0)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B039C
     lui $v0, 0x900
    sw $v0, 0x0($s1)
    lw $v0, 0x2C($a0)
    bne $s3, $zero, .L801B030C
     sw $v0, -0x12($s0)
    ori $v0, $zero, 0x3F40
    sh $v0, -0xA($s0)
    ori $v0, $zero, 0x3F7F
    sh $v0, -0x2($s0)
    ori $v0, $zero, 0x40
    sh $v0, 0x6($s0)
    j .L801B0354
     ori $v0, $zero, 0x7F
.L801B030C:
    lh $v0, 0x2($s4)
    nop
    addiu $v0, $v0, -0x1
    bne $s3, $v0, .L801B033C
     ori $v0, $zero, 0x40
    sh $v0, -0xA($s0)
    ori $v0, $zero, 0x7F
    sh $v0, -0x2($s0)
    ori $v0, $zero, 0x3F40
    sh $v0, 0x6($s0)
    j .L801B0354
     ori $v0, $zero, 0x3F7F
.L801B033C:
    ori $v0, $zero, 0x3F
    sh $v0, -0x2($s0)
    ori $v0, $zero, 0x3F00
    sh $v0, 0x6($s0)
    ori $v0, $zero, 0x3F3F
    sh $zero, -0xA($s0)
.L801B0354:
    sh $v0, 0xE($s0)
    addu $a1, $s1, $zero
    ori $v0, $zero, 0x7848
    sh $v0, -0x8($s0)
    ori $v0, $zero, 0x2D
    sh $v0, 0x0($s0)
    addiu $s0, $s0, 0x28
    lui $v0, %hi(earth_breath_tail_work)
    lw $v0, %lo(earth_breath_tail_work)($v0)
    addiu $s1, $s1, 0x28
    lw $a0, 0x20($v0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
.L801B039C:
    lh $v0, 0x2($s4)
    addiu $s3, $s3, 0x1
    slt $v0, $s3, $v0
    bne $v0, $zero, .L801B01A8
     addu $a3, $s2, $zero
.L801B03B0:
    lui $at, %hi(earth_breath_packet_pointer)
    sw $s1, %lo(earth_breath_packet_pointer)($at)
    lw $ra, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine m_daichi 801B03DC DrawBreathOfEarthLight
# WHAT IT DOES: Moves one light on its circle, leaves sparks beside it and draws its tail.
# HOW: Two steps in each frame. For 30 steps the circle changes its size and the tail gets longer and brighter; for 60 more the light rises, and the
#      tail gets shorter and darker at the end. The smaller the circle, the faster it goes round. One spark starts in each frame near the light.
# Entry: nothing; the running task is the light. Exit: the light's place in the fast RAM; the tail is drawn.
.section .text.DrawBreathOfEarthLight, "ax", @progbits
.globl DrawBreathOfEarthLight
DrawBreathOfEarthLight:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B0498
     nop
    lh $a0, 0x14($s1)
    jal rcos
     nop
    lh $v1, 0x10($s1)
    nop
    mult $v1, $v0
    lw $v1, 0x4($s1)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x4($v1)
    lw $v0, 0x4($s1)
    nop
    sh $zero, 0x6($v0)
    lh $a0, 0x14($s1)
    jal rsin
     nop
    lh $v1, 0x10($s1)
    nop
    subu $v1, $zero, $v1
    mult $v1, $v0
    lw $v1, 0x4($s1)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x8($v1)
    lw $v0, 0x4($s1)
    nop
    sh $zero, 0x2($v0)
    lw $v1, 0x4($s1)
    ori $v0, $zero, 0x1
    sh $v0, 0x0($v1)
.L801B0498:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0828
     lui $v1, 0x1
    addu $s3, $zero, $zero
.L801B04B0:
    lh $v0, 0x10($s1)
    ori $v1, $v1, 0xF400
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B04C8
     nop
    break 7
.L801B04C8:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B04E0
     lui $at, 0x8000
    bne $v1, $at, .L801B04E0
     nop
    break 6
.L801B04E0:
    mflo $v1
    lhu $v0, 0x14($s1)
    lh $a0, 0x2($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x14($s1)
    slti $v0, $a0, 0x1E
    beq $v0, $zero, .L801B0558
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $a0, $a0, 12
    mult $a0, $v0
    lhu $v0, 0x10($s1)
    lhu $v1, 0x12($s1)
    lw $a2, 0x4($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x10($s1)
    lh $v1, 0x2($a2)
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 4
    sra $a0, $a0, 31
    subu $a1, $v0, $a0
    addu $v0, $v1, $zero
    slti $v1, $v1, 0x14
    beq $v1, $zero, .L801B0550
     addu $s0, $zero, $zero
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($a2)
.L801B0550:
    j .L801B0608
     addu $s4, $a1, $zero
.L801B0558:
    addiu $a0, $a0, -0x1E
    slti $v0, $a0, 0x3C
    beq $v0, $zero, .L801B05FC
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $a0, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 5
    sra $v1, $v1, 31
    subu $a1, $v0, $v1
    sll $v0, $a1, 5
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 4
    subu $v0, $zero, $v0
    sra $s0, $v0, 12
    slti $v0, $a0, 0x29
    bne $v0, $zero, .L801B05D0
     nop
    lw $a0, 0x4($s1)
    nop
    lh $v0, 0x2($a0)
    nop
    blez $v0, .L801B05D0
     addu $v1, $v0, $zero
    addiu $v0, $v1, -0x1
    sh $v0, 0x2($a0)
.L801B05D0:
    lw $v0, 0x4($s1)
    lui $a0, 0x6666
    lh $v1, 0x2($v0)
    ori $a0, $a0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    j .L801B0608
     subu $s4, $v0, $v1
.L801B05FC:
    addiu $v0, $zero, -0x1
    j .L801B0834
     sh $v0, 0x0($s1)
.L801B0608:
    lh $a0, 0x14($s1)
    jal rcos
     addiu $s3, $s3, 0x1
    lh $v1, 0x10($s1)
    nop
    mult $v1, $v0
    lw $a1, 0x4($s1)
    lui $a2, %hi(earth_breath_light_place)
    lw $a2, %lo(earth_breath_light_place)($a2)
    lh $a0, 0x0($a1)
    lhu $v0, 0x8($s1)
    sll $a0, $a0, 3
    addu $a1, $a1, $a0
    mflo $v1
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    sh $v0, 0x0($a2)
    sh $v0, 0x4($a1)
    lw $v1, 0x4($s1)
    nop
    lh $v0, 0x0($v1)
    addu $a0, $s0, $zero
    sh $a0, 0x2($a2)
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    sh $a0, 0x6($v1)
    lh $a0, 0x14($s1)
    jal rsin
     nop
    lh $v1, 0x10($s1)
    nop
    mult $v1, $v0
    lw $a2, 0x4($s1)
    lui $a1, %hi(earth_breath_light_place)
    lw $a1, %lo(earth_breath_light_place)($a1)
    lh $a0, 0x0($a2)
    lhu $v0, 0xC($s1)
    sll $a0, $a0, 3
    addu $a2, $a2, $a0
    mflo $v1
    sra $v1, $v1, 12
    subu $v0, $v0, $v1
    sh $v0, 0x4($a1)
    sh $v0, 0x8($a2)
    lw $a1, 0x4($s1)
    lui $v0, 0x30C3
    lh $a0, 0x0($a1)
    ori $v0, $v0, 0xC31
    addiu $a0, $a0, 0x1
    mult $a0, $v0
    sra $v0, $a0, 31
    mfhi $v1
    sra $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    sh $a0, 0x0($a1)
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    slti $v0, $s3, 0x2
    bne $v0, $zero, .L801B04B0
     lui $v1, 0x1
    addu $s3, $zero, $zero
    lui $s2, 0x1B4E
    ori $s2, $s2, 0x81B5
.L801B0720:
    lui $a0, %hi(DrawBreathOfEarthSpark)
    addiu $a0, $a0, %lo(DrawBreathOfEarthSpark)
    jal StartEffectTask
     addiu $s3, $s3, 0x1
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $s0, $v0
    mult $v0, $s2
    lui $v1, %hi(earth_breath_light_place)
    lw $v1, %lo(earth_breath_light_place)($v1)
    nop
    lhu $a1, 0x0($v1)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x12C
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x8($s0)
    mult $v0, $s2
    lui $v1, %hi(earth_breath_light_place)
    lw $v1, %lo(earth_breath_light_place)($v1)
    nop
    lhu $a1, 0x2($v1)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x12C
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0xA($s0)
    mult $v0, $s2
    lui $v1, %hi(earth_breath_light_place)
    lw $v1, %lo(earth_breath_light_place)($v1)
    nop
    lhu $a1, 0x4($v1)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x12C
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    blez $s3, .L801B0720
     sh $a1, 0xC($s0)
.L801B0828:
    lw $a0, 0x4($s1)
    jal DrawBreathOfEarthTrail
     addu $a1, $s4, $zero
.L801B0834:
    lw $ra, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_daichi 801B0858 RunBreathOfEarth
# WHAT IT DOES: Runs the effect on one target.
# HOW: Frame 0 starts two lights that circle the opposite ways round: a negative radius turns the way and the side. The next target's lights start
#      half a turn further on. Frame 15 tells the battle that the target is hit and ends the task. It stands still while the battle is paused.
# Entry: nothing; the running task holds the target and its place. Exit: the two lights run as tasks, each with a tail of its own.
.section .text.RunBreathOfEarth, "ax", @progbits
.globl RunBreathOfEarth
RunBreathOfEarth:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0A24
     addu $s0, $v0, $s1
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B09E4
     nop
    lui $s2, %hi(DrawBreathOfEarthLight)
    addiu $s2, $s2, %lo(DrawBreathOfEarthLight)
    jal StartEffectTask
     addu $a0, $s2, $zero
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    lwl $v0, 0xB($s0)
    lwr $v0, 0x8($s0)
    lwl $v1, 0xF($s0)
    lwr $v1, 0xC($s0)
    swl $v0, 0xB($a2)
    swr $v0, 0x8($a2)
    swl $v1, 0xF($a2)
    swr $v1, 0xC($a2)
    ori $v0, $zero, 0xBB8
    sh $v0, 0x10($a2)
    addiu $v0, $zero, -0x53
    lui $s3, %hi(earth_breath_tails)
    addiu $s3, $s3, %lo(earth_breath_tails)
    lui $v1, %hi(earth_breath_tail_count)
    lw $v1, %lo(earth_breath_tail_count)($v1)
    lui $s4, %hi(earth_breath_start_angle)
    addiu $s4, $s4, %lo(earth_breath_start_angle)
    sh $v0, 0x12($a2)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s3
    sw $v0, 0x4($a2)
    lhu $v0, 0x0($s4)
    nop
    sh $v0, 0x14($a2)
    lh $v0, 0x2($s0)
    addiu $v1, $v1, 0x1
    lui $at, %hi(earth_breath_tail_count)
    sw $v1, %lo(earth_breath_tail_count)($at)
    bne $v0, $zero, .L801B09E4
     nop
    jal StartEffectTask
     addu $a0, $s2, $zero
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    lwl $v0, 0xB($s0)
    lwr $v0, 0x8($s0)
    lwl $v1, 0xF($s0)
    lwr $v1, 0xC($s0)
    swl $v0, 0xB($a2)
    swr $v0, 0x8($a2)
    swl $v1, 0xF($a2)
    swr $v1, 0xC($a2)
    lui $v1, %hi(earth_breath_tail_count)
    lw $v1, %lo(earth_breath_tail_count)($v1)
    addiu $v0, $zero, -0xBB8
    sh $v0, 0x10($a2)
    ori $v0, $zero, 0x53
    sh $v0, 0x12($a2)
    addiu $v0, $v1, 0x1
    lui $at, %hi(earth_breath_tail_count)
    sw $v0, %lo(earth_breath_tail_count)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s3
    sw $v0, 0x4($a2)
    lui $v0, %hi(earth_breath_start_angle)
    lw $v0, %lo(earth_breath_start_angle)($v0)
    lhu $v1, 0x0($s4)
    xori $v0, $v0, 0x800
    lui $at, %hi(earth_breath_start_angle)
    sw $v0, %lo(earth_breath_start_angle)($at)
    sh $v1, 0x14($a2)
.L801B09E4:
    lh $s1, 0x2($s0)
    ori $v0, $zero, 0xF
    bne $s1, $v0, .L801B0A14
     nop
    lh $a0, 0x0($s0)
    jal ShowTargetHit
     nop
    lh $v0, 0x2($s0)
    nop
    bne $v0, $s1, .L801B0A14
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0A14:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0A24:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_daichi 801B0A48 BreathOfTheEarthStartOnTarget
# WHAT IT DOES: Starts the effect on one target.
# HOW: Starts the task that runs it and gives it the target and the target's middle.
# Entry: target. Exit: nothing.
.section .text.BreathOfTheEarthStartOnTarget, "ax", @progbits
.globl BreathOfTheEarthStartOnTarget
BreathOfTheEarthStartOnTarget:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(RunBreathOfEarth)
    addiu $a0, $a0, %lo(RunBreathOfEarth)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    sll $a1, $a0, 1
    addu $a1, $a1, $a0
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    sh $a0, 0x0($v0)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $v0, 0x8
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_daichi 801B0B28 StartBreathOfEarth
# WHAT IT DOES: Starts Breath of the Earth.
# HOW: Sends the textures to video RAM, starts the task for the drawing buffers, then the effect on every target, and plays the sound.
# Entry: targets as bits, the action's number. Exit: nothing.
.section .text.StartBreathOfEarth, "ax", @progbits
.globl StartBreathOfEarth
StartBreathOfEarth:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x18($sp)
    addu $s0, $a1, $zero
    lui $a0, %hi(earth_breath_textures)
    addiu $a0, $a0, %lo(earth_breath_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x20($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(BreathOfEarthPacketBufferTask)
    addiu $a0, $a0, %lo(BreathOfEarthPacketBufferTask)
    jal StartEffectTask
     nop
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    lui $a3, %hi(BreathOfTheEarthStartOnTarget)
    addiu $a3, $a3, %lo(BreathOfTheEarthStartOnTarget)
    jal ForEachTarget
     addu $a2, $zero, $zero
    jal GetTargetsSoundPan
     addu $a0, $s1, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1DB
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
