# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_w_wind 801B0010 DrawWhiteWindPicture
# WHAT IT DOES: Draws one picture of White Wind and moves it along its curve.
# HOW: The picture has its full brightness for 13 frames and fades in the next four. Its speed is turned by its angles and a sixteenth of it added
#      to its place. It loses an eighth of the speed in each frame, turns sideways, and leans over to a quarter turn. While the battle is paused it
#      is drawn but does not move.
# Entry: nothing; the running task is the picture. Exit: the packet pointer moves on.
.section .text.DrawWhiteWindPicture, "ax", @progbits
.globl DrawWhiteWindPicture
DrawWhiteWindPicture:
    addiu $sp, $sp, -0x40
    sw $ra, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    lui $a1, %hi(D_801B0000)
    addiu $a1, $a1, %lo(D_801B0000)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    lwl $a0, 0xB($a1)
    lwr $a0, 0x8($a1)
    swl $v0, 0x13($sp)
    swr $v0, 0x10($sp)
    swl $v1, 0x17($sp)
    swr $v1, 0x14($sp)
    swl $a0, 0x1B($sp)
    swr $a0, 0x18($sp)
    lwl $v0, 0xF($a1)
    lwr $v0, 0xC($a1)
    nop
    swl $v0, 0x1F($sp)
    swr $v0, 0x1C($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x8
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0xD
    beq $v0, $zero, .L801B00AC
     lui $s1, %hi(D_1F800004)
    j .L801B00D4
     ori $v0, $zero, 0x80
.L801B00AC:
    addiu $v1, $v1, -0xD
    slti $v0, $v1, 0x4
    beq $v0, $zero, .L801B00E4
     sll $v0, $v1, 7
    subu $v0, $zero, $v0
    bgez $v0, .L801B00CC
     nop
    addiu $v0, $v0, 0x3
.L801B00CC:
    sra $v0, $v0, 2
    addiu $v0, $v0, -0x80
.L801B00D4:
    sb $v0, 0x1A($sp)
    sb $v0, 0x19($sp)
    j .L801B00F0
     sb $v0, 0x18($sp)
.L801B00E4:
    addiu $v0, $zero, -0x1
    j .L801B01EC
     sh $v0, 0x0($s0)
.L801B00F0:
    addiu $a0, $s0, 0x8
    lh $a1, 0x1A($s0)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    addiu $a0, $sp, 0x10
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(white_wind_packet_pointer)
    lw $a3, %lo(white_wind_packet_pointer)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(white_wind_packet_pointer)
    sw $v0, %lo(white_wind_packet_pointer)($at)
    bne $v1, $zero, .L801B01EC
     addiu $a0, $s0, 0x10
    addu $a1, $s2, $zero
    lhu $v0, 0x2($s0)
    lhu $v1, 0x18($s0)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sh $v1, %lo(D_1F800000)($s1)
    sh $zero, %lo(D_1F800002)($s1)
    jal RotMatrixYXZ
     sh $zero, %lo(D_1F800004)($s1)
    addu $a0, $s2, $zero
    addu $a1, $s1, $zero
    jal ApplyMatrixSV
     addu $a2, $s1, $zero
    lhu $v0, %lo(D_1F800000)($s1)
    lhu $v1, 0x8($s0)
    lh $a0, 0x18($s0)
    lhu $a2, 0x1C($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    addu $v1, $v1, $v0
    sh $v1, 0x8($s0)
    lhu $v1, %lo(D_1F800002)($s1)
    lhu $v0, 0xA($s0)
    sll $v1, $v1, 16
    sra $v1, $v1, 20
    addu $v0, $v0, $v1
    sh $v0, 0xA($s0)
    sra $v0, $a0, 3
    subu $a0, $a0, $v0
    lhu $a1, %lo(D_1F800004)($s1)
    addiu $v0, $zero, -0x400
    sh $a0, 0x18($s0)
    lh $a0, 0x14($s0)
    lhu $v1, 0x10($s0)
    subu $v0, $v0, $a0
    sra $v0, $v0, 3
    addu $a0, $a0, $v0
    addu $v1, $v1, $a2
    sll $a1, $a1, 16
    lhu $v0, 0xC($s0)
    sra $a1, $a1, 20
    sh $a0, 0x14($s0)
    sh $v1, 0x10($s0)
    addu $v0, $v0, $a1
    sh $v0, 0xC($s0)
.L801B01EC:
    lw $ra, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_w_wind 801B0208 RunWhiteWind
# WHAT IT DOES: Runs White Wind: sends out the pictures for ten frames and then shows the hits.
# HOW: The pictures of a frame leave the middle at equal angles, beginning at a random one, with a random size, speed and turn to the side. Frame 10
#      shows the hits and ends the task. It halts while the battle is paused.
# Entry: nothing; the running task has the place the wind comes from. Exit: nothing.
.section .text.RunWhiteWind, "ax", @progbits
.globl RunWhiteWind
RunWhiteWind:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0440
     addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L801B03F8
     addu $s1, $zero, $zero
    jal func_80042DA8
     nop
    lui $a0, %hi(D_801B483E)
    addiu $a0, $a0, %lo(D_801B483E)
    lui $v1, %hi(white_wind_pictures_per_frame)
    lw $v1, %lo(white_wind_pictures_per_frame)($v1)
    andi $v0, $v0, 0xFFF
    blez $v1, .L801B0430
     sh $v0, 0x0($a0)
    addiu $s3, $a0, -0x2
.L801B0280:
    lui $a0, %hi(DrawWhiteWindPicture)
    addiu $a0, $a0, %lo(DrawWhiteWindPicture)
    jal StartEffectTask
     addiu $s1, $s1, 0x1
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lwl $v0, 0xB($s2)
    lwr $v0, 0x8($s2)
    lwl $v1, 0xF($s2)
    lwr $v1, 0xC($s2)
    swl $v0, 0xB($s0)
    swr $v0, 0x8($s0)
    swl $v1, 0xF($s0)
    swr $v1, 0xC($s0)
    jal func_80042DA8
     nop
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
    addiu $v0, $v0, 0x400
    sh $v0, 0x1A($s0)
    lwl $v0, 0x3($s3)
    lwr $v0, 0x0($s3)
    lwl $v1, 0x7($s3)
    lwr $v1, 0x4($s3)
    swl $v0, 0x13($s0)
    swr $v0, 0x10($s0)
    swl $v1, 0x17($s0)
    swr $v1, 0x14($s0)
    jal func_80042DA8
     nop
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xC8
    sll $v0, $v0, 4
    jal func_80042DA8
     sh $v0, 0x18($s0)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    mfhi $a0
    lui $a2, %hi(white_wind_pictures_per_frame)
    lw $a2, %lo(white_wind_pictures_per_frame)($a2)
    ori $a1, $zero, 0x1000
    div $zero, $a1, $a2
    bne $a2, $zero, .L801B0394
     nop
    break 7
.L801B0394:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L801B03AC
     lui $at, 0x8000
    bne $a1, $at, .L801B03AC
     nop
    break 6
.L801B03AC:
    mflo $a1
    sra $a0, $a0, 5
    sra $v1, $v0, 31
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x32
    sh $v0, 0x1C($s0)
    lhu $v0, 0x2($s3)
    slt $a2, $s1, $a2
    addu $v0, $v0, $a1
    bne $a2, $zero, .L801B0280
     sh $v0, 0x2($s3)
    j .L801B0430
     nop
.L801B03F8:
    lui $v0, %hi(white_wind_targets)
    lw $v0, %lo(white_wind_targets)($v0)
    nop
    srav $v0, $v0, $s1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B041C
     nop
    jal ShowTargetHit
     addu $a0, $s1, $zero
.L801B041C:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L801B03F8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0430:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B0440:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_w_wind 801B04C0 StartWhiteWindEffect
# WHAT IT DOES: Starts the effect of the enemy skill White Wind.
# HOW: Loads the textures and starts the task that gives out the packet buffers. Six pictures a frame are to start with one target, three with
#      several. The wind comes from the actor that uses the skill when it is a target, or else from the middle one of the targets, at height 0.
# Entry: the mask of the targets, the actor that uses the skill. Exit: the targets and the number of pictures are kept.
.section .text.StartWhiteWindEffect, "ax", @progbits
.globl StartWhiteWindEffect
StartWhiteWindEffect:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    lui $a0, %hi(white_wind_textures)
    addiu $a0, $a0, %lo(white_wind_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    sw $ra, 0x1C($sp)
    jal EffectTexturesLoad
     sw $s2, 0x18($sp)
    lui $a0, %hi(GiveWhiteWindPacketBuffer)
    addiu $a0, $a0, %lo(GiveWhiteWindPacketBuffer)
    jal StartEffectTask
     nop
    jal CountTargets
     addu $a0, $s1, $zero
    addu $a0, $v0, $zero
    ori $v0, $zero, 0x1
    bne $a0, $v0, .L801B0520
     ori $v0, $zero, 0x3
    ori $v0, $zero, 0x6
.L801B0520:
    lui $at, %hi(white_wind_pictures_per_frame)
    sw $v0, %lo(white_wind_pictures_per_frame)($at)
    lui $at, %hi(white_wind_targets)
    sw $s1, %lo(white_wind_targets)($at)
    srav $v0, $s1, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B0550
     addiu $v0, $a0, -0x1
    j .L801B0588
     addu $s2, $s0, $zero
.L801B0548:
    j .L801B0588
     addu $s2, $v1, $zero
.L801B0550:
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $a0, $v0, 1
    addu $v1, $zero, $zero
    srav $v0, $s1, $v1
.L801B0564:
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B0578
     nop
    beq $a0, $zero, .L801B0548
     addiu $a0, $a0, -0x1
.L801B0578:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B0564
     srav $v0, $s1, $v1
.L801B0588:
    lui $a0, %hi(RunWhiteWind)
    addiu $a0, $a0, %lo(RunWhiteWind)
    jal StartEffectTask
     nop
    addu $a0, $s2, $zero
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    sh $a0, 0x4($s0)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x8
    addu $a0, $s1, $zero
    jal GetTargetsSoundPan
     sh $zero, 0xA($s0)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x81
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
