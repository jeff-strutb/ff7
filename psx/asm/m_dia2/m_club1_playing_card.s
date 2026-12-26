# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_dia2 801B048C DrawDiamondSilenceDrawnCard
# WHAT IT DOES: Draws the card that swings up beside the attacker and flies off.
# HOW: The card swings about an axis at the attacker's side by a quarter turn in eight frames. Then it goes up, faster by a sixth each frame,
#      and ends in frame 18.
# Entry: nothing; the running task has the axis' place, how far the card is from it in place.pad, the speed in step.vy and the size in valueD. Exit:
#        the packet pointer moves on.
.section .text.DrawDiamondSilenceDrawnCard, "ax", @progbits
.globl DrawDiamondSilenceDrawnCard
DrawDiamondSilenceDrawnCard:
    addiu $sp, $sp, -0x88
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x84($sp)
    sw $s2, 0x80($sp)
    sw $s1, 0x7C($sp)
    sw $s0, 0x78($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0x9
    beq $v0, $zero, .L801B04D0
     ori $s1, $zero, 0x400
    sll $s1, $v1, 7
.L801B04D0:
    addiu $a0, $sp, 0x18
    addiu $s0, $sp, 0x28
    lui $v0, %hi(D_801E5C6A)
    lhu $v0, %lo(D_801E5C6A)($v0)
    addu $a1, $s0, $zero
    sh $zero, 0x18($sp)
    sh $zero, 0x1C($sp)
    jal RotMatrix
     sh $v0, 0x1A($sp)
    subu $a0, $zero, $s1
    addiu $s1, $sp, 0x48
    lui $a2, %hi(diamond_silence_swing_axis)
    addiu $a2, $a2, %lo(diamond_silence_swing_axis)
    jal BuildAxisAngleMatrix
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    jal MulMatrix2
     addu $a1, $s1, $zero
    addu $a0, $s1, $zero
    addiu $a1, $sp, 0x20
    sh $zero, 0x20($sp)
    lhu $v0, 0xA($s2)
    addu $a2, $a1, $zero
    sh $zero, 0x24($sp)
    jal ApplyMatrixSV
     sh $v0, 0x22($sp)
    addiu $a0, $sp, 0x10
    addu $a1, $s0, $zero
    ori $v0, $zero, 0x800
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    jal RotMatrix
     sh $v0, 0x14($sp)
    addu $a0, $s1, $zero
    jal MulMatrix2
     addu $a1, $s0, $zero
    lh $v0, 0x4($s2)
    lh $v1, 0x20($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x3C($sp)
    lh $v0, 0x6($s2)
    lh $v1, 0x22($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x40($sp)
    lh $v0, 0x8($s2)
    lh $v1, 0x24($sp)
    addu $a0, $s0, $zero
    addu $v0, $v0, $v1
    sw $v0, 0x44($sp)
    lh $v0, 0x18($s2)
    addiu $a1, $sp, 0x68
    sw $v0, 0x70($sp)
    sw $v0, 0x6C($sp)
    jal ScaleMatrix
     sw $v0, 0x68($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(diamond_silence_packet_pointer)
    lw $a3, %lo(diamond_silence_packet_pointer)($a3)
    lui $v0, %hi(diamond_silence_card_model)
    addiu $v0, $v0, %lo(diamond_silence_card_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800004)
    sw $zero, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s2)
    lui $at, %hi(diamond_silence_packet_pointer)
    sw $v0, %lo(diamond_silence_packet_pointer)($at)
    slti $v1, $v1, 0x12
    bne $v1, $zero, .L801B0654
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0654:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B06C4
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L801B06B4
     lui $v1, 0x2AAA
    lhu $a1, 0xE($s2)
    ori $v1, $v1, 0xAAAB
    sll $a0, $a1, 16
    sra $v0, $a0, 16
    mult $v0, $v1
    lhu $v0, 0x6($s2)
    lhu $v1, 0xE($s2)
    sra $a0, $a0, 31
    addu $v0, $v0, $v1
    sh $v0, 0x6($s2)
    mfhi $v0
    subu $v0, $v0, $a0
    addu $a1, $a1, $v0
    sh $a1, 0xE($s2)
.L801B06B4:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B06C4:
    lw $ra, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine m_dia2 801B06E0 DrawDiamondSilenceScreenCard
# WHAT IT DOES: Draws the card in front of the camera.
# HOW: It hangs at a distance of 896 from the camera. It comes down for eight frames, floats up and down, turns about itself for twelve frames in
#      the middle of that, and falls out of the picture from frame 40 on. It ends in frame 48.
# Entry: nothing; the running task has the height, the speed in step.vy and the turn in valueC. Exit: the packet pointer moves on.
.section .text.DrawDiamondSilenceScreenCard, "ax", @progbits
.globl DrawDiamondSilenceScreenCard
DrawDiamondSilenceScreenCard:
    addiu $sp, $sp, -0x88
    addiu $a0, $sp, 0x10
    sw $s1, 0x7C($sp)
    addiu $s1, $sp, 0x28
    addu $a1, $s1, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    ori $v0, $zero, 0x400
    sh $v0, 0x10($sp)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x84($sp)
    sw $s2, 0x80($sp)
    sw $s0, 0x78($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s2, $v1, $v0
    addiu $a0, $sp, 0x18
    ori $v0, $zero, 0x380
    sw $zero, 0x3C($sp)
    lh $v1, 0x6($s2)
    addiu $s0, $sp, 0x48
    sw $v0, 0x44($sp)
    sh $zero, 0x18($sp)
    addiu $v1, $v1, -0x28
    sw $v1, 0x40($sp)
    lhu $v0, 0x14($s2)
    addu $a1, $s0, $zero
    sh $zero, 0x1C($sp)
    jal RotMatrix
     sh $v0, 0x1A($sp)
    addu $a0, $s0, $zero
    jal MulMatrix2
     addu $a1, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $a0, 0x1F80
    lui $v0, %hi(diamond_silence_card_model)
    addiu $v0, $v0, %lo(diamond_silence_card_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    ori $v0, $zero, 0x20
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(diamond_silence_packet_pointer)
    lw $a3, %lo(diamond_silence_packet_pointer)($a3)
    ori $a2, $zero, 0xC
    lui $at, %hi(D_1F800004)
    sw $zero, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s2)
    lui $at, %hi(diamond_silence_packet_pointer)
    sw $v0, %lo(diamond_silence_packet_pointer)($at)
    slti $v1, $v1, 0x30
    bne $v1, $zero, .L801B07FC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B07FC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B08DC
     nop
    lh $a0, 0x2($s2)
    nop
    slti $v0, $a0, 0x8
    beq $v0, $zero, .L801B0864
     slti $v0, $a0, 0x28
    lhu $v0, 0x6($s2)
    lhu $a0, 0xE($s2)
    lhu $v1, 0xE($s2)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s2)
    sll $v0, $v1, 16
    sra $v0, $v0, 21
    subu $v1, $v1, $v0
    sh $v1, 0xE($s2)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x2
    beq $v1, $zero, .L801B08CC
     ori $v0, $zero, 0x1
    j .L801B08CC
     sh $v0, 0xE($s2)
.L801B0864:
    beq $v0, $zero, .L801B08A8
     addiu $a0, $a0, -0x8
    jal rsin
     sll $a0, $a0, 7
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lhu $v0, 0x2($s2)
    srl $v1, $v1, 9
    addiu $v0, $v0, -0x16
    sltiu $v0, $v0, 0xC
    beq $v0, $zero, .L801B08CC
     sh $v1, 0x6($s2)
    lhu $v0, 0x14($s2)
    nop
    addiu $v0, $v0, -0xAA
    j .L801B08CC
     sh $v0, 0x14($s2)
.L801B08A8:
    lhu $v0, 0x6($s2)
    lhu $a0, 0xE($s2)
    lhu $v1, 0xE($s2)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s2)
    sll $v0, $v1, 16
    sra $v0, $v0, 18
    addu $v1, $v1, $v0
    sh $v1, 0xE($s2)
.L801B08CC:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B08DC:
    lw $ra, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine m_dia2 801B08F8 DrawDiamondSilenceFlyingCard
# WHAT IT DOES: Draws the card that is thrown at the target.
# HOW: It flies on, faster by a sixteenth each frame. Frame 10 makes the mark on the target, one for each side of the screen, and its sound. From
#      frame 12 on the card fades; it ends in frame 20.
# Entry: nothing; the running task has place and step, the turn in valueC and the size in valueD. Exit: the packet pointer moves on.
.section .text.DrawDiamondSilenceFlyingCard, "ax", @progbits
.globl DrawDiamondSilenceFlyingCard
DrawDiamondSilenceFlyingCard:
    addiu $sp, $sp, -0x88
    addiu $a0, $sp, 0x10
    sw $s0, 0x78($sp)
    addiu $s0, $sp, 0x28
    addu $a1, $s0, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x80($sp)
    sw $s1, 0x7C($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v1, 0x14($s1)
    ori $v0, $zero, 0x800
    sh $v0, 0x14($sp)
    jal RotMatrix
     sh $v1, 0x12($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x3C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x40($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x44($sp)
    lh $v0, 0x18($s1)
    addiu $a1, $sp, 0x68
    sw $v0, 0x70($sp)
    sw $v0, 0x6C($sp)
    jal ScaleMatrix
     sw $v0, 0x68($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(diamond_silence_card_model)
    addiu $v0, $v0, %lo(diamond_silence_card_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800004)
    sw $zero, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0xC
    bne $v0, $zero, .L801B0A20
     lui $a0, 0x1F80
    ori $v0, $zero, 0x8
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x80
    addiu $v1, $v1, -0xC
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B0A20:
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(diamond_silence_packet_pointer)
    lw $a3, %lo(diamond_silence_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(diamond_silence_packet_pointer)
    sw $v0, %lo(diamond_silence_packet_pointer)($at)
    slti $v1, $v1, 0x14
    bne $v1, $zero, .L801B0A58
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0A58:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0B18
     ori $v0, $zero, 0xA
    lh $v1, 0x2($s1)
    nop
    bne $v1, $v0, .L801B0AC4
     nop
    jal GetSoundPan
     addiu $a0, $s1, 0x4
    addu $s0, $v0, $zero
    slti $v0, $s0, 0x41
    bne $v0, $zero, .L801B0AA4
     ori $a1, $zero, 0x18
    lui $a0, %hi(diamond_silence_target)
    lw $a0, %lo(diamond_silence_target)($a0)
    j .L801B0AAC
     ori $a1, $zero, 0x118
.L801B0AA4:
    lui $a0, %hi(diamond_silence_target)
    lw $a0, %lo(diamond_silence_target)($a0)
.L801B0AAC:
    jal StartHitMark
     nop
    ori $a0, $zero, 0x20
    addu $a1, $s0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1D8
.L801B0AC4:
    lhu $v0, 0x4($s1)
    lhu $a1, 0x2($s1)
    lhu $v1, 0xC($s1)
    lhu $a0, 0xC($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0x8($s1)
    lhu $v1, 0x10($s1)
    addiu $a1, $a1, 0x1
    sh $a1, 0x2($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s1)
    sll $v0, $a0, 16
    sra $v0, $v0, 20
    lhu $v1, 0x10($s1)
    addu $a0, $a0, $v0
    sh $a0, 0xC($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    addu $v1, $v1, $v0
    sh $v1, 0x10($s1)
.L801B0B18:
    lw $ra, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine m_dia2 801B0B30 RunDiamondSilenceCard
# WHAT IT DOES: Runs the card from its first sight to the throw.
# HOW: Frame 2 draws it beside the attacker, frame 24 shows it in front of the camera. Frame 72 throws it from the camera's place, at the height of
#      the target, so that it needs twelve frames at its first speed; it is turned the way it flies. The task ends in frame 90.
# Entry: nothing; the running task counts the frames. Exit: the tasks it starts.
.section .text.RunDiamondSilenceCard, "ax", @progbits
.globl RunDiamondSilenceCard
RunDiamondSilenceCard:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x80
    sw $s0, 0x58($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x7C($sp)
    sw $fp, 0x78($sp)
    sw $s7, 0x74($sp)
    sw $s6, 0x70($sp)
    sw $s5, 0x6C($sp)
    sw $s4, 0x68($sp)
    sw $s3, 0x64($sp)
    sw $s2, 0x60($sp)
    sw $s1, 0x5C($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0E68
     addu $s6, $v0, $s0
    lh $v1, 0x2($s6)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B0C54
     ori $v0, $zero, 0x18
    lui $a0, %hi(DrawDiamondSilenceDrawnCard)
    addiu $a0, $a0, %lo(DrawDiamondSilenceDrawnCard)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a3, $v0, $s0
    lui $a2, %hi(diamond_silence_card_place)
    addiu $a2, $a2, %lo(diamond_silence_card_place)
    lwl $v0, 0x3($a2)
    lwr $v0, 0x0($a2)
    lwl $v1, 0x7($a2)
    lwr $v1, 0x4($a2)
    swl $v0, 0x7($a3)
    swr $v0, 0x4($a3)
    swl $v1, 0xB($a3)
    swr $v1, 0x8($a3)
    lui $a0, %hi(diamond_silence_attacker)
    lw $a0, %lo(diamond_silence_attacker)($a0)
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
    lh $v1, 0x0($at)
    lui $v0, %hi(D_801E5C66)
    lh $v0, %lo(D_801E5C66)($v0)
    nop
    subu $s4, $v1, $v0
    bgez $s4, .L801B0C24
     addu $a0, $a2, $zero
    subu $s4, $zero, $s4
.L801B0C24:
    addiu $v0, $zero, -0x12C
    sh $v0, 0xE($a3)
    ori $v0, $zero, 0x2000
    sh $s4, 0xA($a3)
    jal GetSoundPan
     sh $v0, 0x18($a3)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1D5
    lh $v1, 0x2($s6)
    ori $v0, $zero, 0x18
.L801B0C54:
    bne $v1, $v0, .L801B0CA0
     nop
    lui $a0, %hi(DrawDiamondSilenceScreenCard)
    addiu $a0, $a0, %lo(DrawDiamondSilenceScreenCard)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $a3, $v0, $v1
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x1D6
    addiu $v0, $zero, -0x10A
    sh $v0, 0x6($a3)
    ori $v0, $zero, 0x21
    sh $v0, 0xE($a3)
    jal PlayEffectSound
     sh $zero, 0x14($a3)
.L801B0CA0:
    lh $v1, 0x2($s6)
    ori $v0, $zero, 0x48
    bne $v1, $v0, .L801B0E40
     addiu $fp, $s6, 0x4
    lui $a0, %hi(diamond_silence_target)
    lw $a0, %lo(diamond_silence_target)($a0)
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
     addu $a2, $fp, $zero
    lui $s7, %hi(camera_eye)
    addiu $s7, $s7, %lo(camera_eye)
    addiu $s2, $sp, 0x38
    lh $v0, 0x4($s6)
    lh $v1, 0x0($s7)
    addu $a0, $s2, $zero
    sw $zero, 0x3C($sp)
    subu $v0, $v0, $v1
    sw $v0, 0x38($sp)
    lh $v0, 0x8($s6)
    lh $v1, 0x4($s7)
    addu $a1, $s2, $zero
    subu $v0, $v0, $v1
    jal func_8003A08C
     sw $v0, 0x40($sp)
    jal SquareRoot0
     addu $a0, $v0, $zero
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    lui $s3, %hi(diamond_silence_forward_axis)
    addiu $s3, $s3, %lo(diamond_silence_forward_axis)
    addu $a0, $s3, $zero
    addu $a1, $s2, $zero
    addiu $s1, $sp, 0x48
    addu $a2, $s1, $zero
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 1
    jal AngleBetweenVectors
     subu $s4, $v1, $v0
    addu $s5, $v0, $zero
    addu $a0, $s5, $zero
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    jal BuildAxisAngleMatrix
     addu $a2, $s1, $zero
    addu $a0, $s0, $zero
    addu $a1, $s3, $zero
    jal ApplyMatrixLV
     addu $a2, $s2, $zero
    lw $v0, 0x4C($sp)
    nop
    bgez $v0, .L801B0DA8
     nop
    subu $s5, $zero, $s5
.L801B0DA8:
    lui $a0, %hi(DrawDiamondSilenceFlyingCard)
    addiu $a0, $a0, %lo(DrawDiamondSilenceFlyingCard)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x0($s7)
    addu $a3, $v0, $v1
    sh $a0, 0x4($a3)
    lhu $v0, 0x6($s6)
    nop
    sh $v0, 0x6($a3)
    lhu $v0, 0x4($s7)
    nop
    sh $v0, 0x8($a3)
    lw $v0, 0x38($sp)
    nop
    mult $s4, $v0
    sh $zero, 0xE($a3)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0xC($a3)
    lw $v0, 0x40($sp)
    nop
    mult $s4, $v0
    addu $a0, $fp, $zero
    sh $s5, 0x14($a3)
    ori $v0, $zero, 0x2666
    sh $v0, 0x18($a3)
    mflo $v0
    sra $v0, $v0, 12
    jal GetSoundPan
     sh $v0, 0x10($a3)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1D7
.L801B0E40:
    lh $v0, 0x2($s6)
    nop
    slti $v0, $v0, 0x5A
    bne $v0, $zero, .L801B0E58
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s6)
.L801B0E58:
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s6)
.L801B0E68:
    lw $ra, 0x7C($sp)
    lw $fp, 0x78($sp)
    lw $s7, 0x74($sp)
    lw $s6, 0x70($sp)
    lw $s5, 0x6C($sp)
    lw $s4, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @routine m_dia2 801B0E9C NoteDiamondSilencePlaces
# WHAT IT DOES: Notes where the attacker holds the card and which way the attacker looks.
# HOW: The place is 224 above a part of the attacker; the attacker's turn goes into its fourth word. Two axes are turned with the attacker.
# Entry: nothing. Exit: the place of the card and the two turned axes, which nothing in this program reads.
.section .text.NoteDiamondSilencePlaces, "ax", @progbits
.globl NoteDiamondSilencePlaces
NoteDiamondSilencePlaces:
    lui $a0, %hi(diamond_silence_attacker)
    lw $a0, %lo(diamond_silence_attacker)($a0)
    addiu $sp, $sp, -0x40
    sw $ra, 0x3C($sp)
    sw $s0, 0x38($sp)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151919)
    addiu $at, $at, %lo(D_80151919)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    lui $a2, %hi(diamond_silence_card_place)
    addiu $a2, $a2, %lo(diamond_silence_card_place)
    jal GetActorBonePosition
     nop
    addiu $a0, $sp, 0x10
    addiu $s0, $sp, 0x18
    lui $v0, %hi(D_801E5C66)
    lhu $v0, %lo(D_801E5C66)($v0)
    lui $a1, %hi(diamond_silence_attacker)
    lw $a1, %lo(diamond_silence_attacker)($a1)
    addiu $v0, $v0, -0xE0
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    lui $at, %hi(D_801E5C66)
    sh $v0, %lo(D_801E5C66)($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addu $a1, $s0, $zero
    sh $zero, 0x10($sp)
    sh $zero, 0x14($sp)
    lui $at, %hi(D_801E5C6A)
    sh $v0, %lo(D_801E5C6A)($at)
    jal RotMatrix
     sh $v0, 0x12($sp)
    lui $a1, %hi(diamond_silence_forward_axis)
    addiu $a1, $a1, %lo(diamond_silence_forward_axis)
    lui $a2, %hi(diamond_silence_turned_forward)
    addiu $a2, $a2, %lo(diamond_silence_turned_forward)
    jal ApplyMatrixLV
     addu $a0, $s0, $zero
    lui $a1, %hi(diamond_silence_swing_axis)
    addiu $a1, $a1, %lo(diamond_silence_swing_axis)
    lui $a2, %hi(diamond_silence_turned_swing)
    addiu $a2, $a2, %lo(diamond_silence_turned_swing)
    jal ApplyMatrixLV
     addu $a0, $s0, $zero
    lw $ra, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop
