# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_gravira 801B0108 MoveDemi2Flight
# WHAT IT DOES: Moves the ball to the target.
# HOW: It is not drawn itself; it leaves one ball of the trail at each place it comes to. It ends after 8 frames, at the target.
# Entry: nothing; the running task holds the place and the step. Exit: one task more a frame.
.section .text.MoveDemi2Flight, "ax", @progbits
.globl MoveDemi2Flight
MoveDemi2Flight:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B01C8
     addu $s0, $v0, $s1
    lhu $v0, 0x8($s0)
    lhu $v1, 0x10($s0)
    lhu $a0, 0x12($s0)
    lhu $a1, 0x14($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    lhu $v0, 0xA($s0)
    lhu $v1, 0xC($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    lui $a0, %hi(DrawDemi2Trail)
    addiu $a0, $a0, %lo(DrawDemi2Trail)
    sh $v0, 0xA($s0)
    jal StartEffectTask
     sh $v1, 0xC($s0)
    sll $v0, $v0, 5
    addu $v0, $v0, $s1
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    lwl $a0, 0xF($s0)
    lwr $a0, 0xC($s0)
    swl $v1, 0xB($v0)
    swr $v1, 0x8($v0)
    swl $a0, 0xF($v0)
    swr $a0, 0xC($v0)
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L801B01C8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B01C8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_gravira 801B033C DrawDemi2Ring
# WHAT IT DOES: Draws a ring of 16 sparks that turns round the target.
# HOW: The sparks lie on a circle of 500 units that turns about all three axes. The ring gets brighter for 5 frames, keeps its light for 15 and
#      goes dark in 5.
# Entry: nothing; the running task holds the place and, where others have their step, the turn. Exit: the packet pointer moves on.
.section .text.DrawDemi2Ring, "ax", @progbits
.globl DrawDemi2Ring
DrawDemi2Ring:
    addiu $sp, $sp, -0x58
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B03A0
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    j .L801B03F0
     subu $v0, $v0, $v1
.L801B03A0:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0xF
    bne $v0, $zero, .L801B03F0
     ori $v0, $zero, 0x80
    addiu $v1, $v1, -0xF
    slti $v0, $v1, 0x5
    bne $v0, $zero, .L801B03CC
     lui $v0, 0x6666
    addiu $v0, $zero, -0x1
    j .L801B0538
     sh $v0, 0x0($s1)
.L801B03CC:
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    subu $v1, $zero, $v1
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x80
.L801B03F0:
    lui $at, %hi(D_801D0F2E)
    sb $v0, %lo(D_801D0F2E)($at)
    lui $at, %hi(D_801D0F2D)
    sb $v0, %lo(D_801D0F2D)($at)
    lui $at, %hi(D_801D0F2C)
    sb $v0, %lo(D_801D0F2C)($at)
    addu $s2, $zero, $zero
    addiu $s3, $sp, 0x20
.L801B0410:
    sll $s0, $s2, 8
    jal rsin
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal rcos
     sh $v1, 0x10($sp)
    addiu $a0, $s1, 0x10
    addu $a1, $s3, $zero
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    sh $v1, 0x12($sp)
    jal RotMatrixYXZ
     sh $zero, 0x14($sp)
    addu $a0, $s3, $zero
    addiu $a1, $sp, 0x10
    jal ApplyMatrixSV
     addu $a2, $a1, $zero
    lhu $v0, 0x10($sp)
    lhu $v1, 0x8($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lhu $v0, 0x12($sp)
    lhu $v1, 0xA($s1)
    addiu $a0, $sp, 0x10
    addu $v0, $v0, $v1
    sh $v0, 0x12($sp)
    lhu $v0, 0x14($sp)
    lhu $v1, 0xC($s1)
    ori $a1, $zero, 0x600
    addu $v0, $v0, $v1
    sh $v0, 0x14($sp)
    lh $a2, 0x18($s1)
    jal PlaceScaledBillboard
     addiu $s2, $s2, 0x1
    lui $a0, %hi(demi_2_ring_request)
    addiu $a0, $a0, %lo(demi_2_ring_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(demi_2_packet_pointer)
    lw $a3, %lo(demi_2_packet_pointer)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $at, %hi(demi_2_packet_pointer)
    sw $v0, %lo(demi_2_packet_pointer)($at)
    slti $v0, $s2, 0x10
    bne $v0, $zero, .L801B0410
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0538
     nop
    lhu $a0, 0x2($s1)
    lhu $v0, 0x10($s1)
    lhu $v1, 0x14($s1)
    addiu $a0, $a0, 0x1
    addiu $v0, $v0, 0x50
    sh $v0, 0x10($s1)
    lhu $v0, 0x12($s1)
    addiu $v1, $v1, 0x50
    sh $v1, 0x14($s1)
    sh $a0, 0x2($s1)
    addiu $v0, $v0, 0x40
    sh $v0, 0x12($s1)
.L801B0538:
    lw $ra, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_gravira 801B0558 DrawDemi2Electricity
# WHAT IT DOES: Draws the electricity that crackles on the target.
# HOW: An animated sprite of 12 pictures that starts again. It gets brighter for 5 frames, keeps its light for 35 and goes dark in 5.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawDemi2Electricity, "ax", @progbits
.globl DrawDemi2Electricity
DrawDemi2Electricity:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B05B4
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    j .L801B05F8
     subu $v0, $v0, $v1
.L801B05B4:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x23
    bne $v0, $zero, .L801B05F8
     ori $v0, $zero, 0x80
    addiu $v1, $v1, -0x23
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B0618
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    subu $v1, $zero, $v1
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x80
.L801B05F8:
    lui $at, %hi(D_801D0F3A)
    sb $v0, %lo(D_801D0F3A)($at)
    lui $at, %hi(D_801D0F39)
    sb $v0, %lo(D_801D0F39)($at)
    lui $at, %hi(D_801D0F38)
    sb $v0, %lo(D_801D0F38)($at)
    j .L801B0624
     lui $v1, 0x2AAA
.L801B0618:
    addiu $v0, $zero, -0x1
    j .L801B06BC
     sh $v0, 0x0($s1)
.L801B0624:
    lhu $v0, 0x2($s1)
    ori $v1, $v1, 0xAAAB
    sll $v0, $v0, 16
    sra $a1, $v0, 16
    mult $a1, $v1
    addiu $a0, $s1, 0x8
    lui $s0, %hi(D_801D0F3C)
    addiu $s0, $s0, %lo(D_801D0F3C)
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $a1, $a1, $v0
    sh $a1, 0x0($s0)
    lh $a2, 0x18($s1)
    jal PlaceScaledBillboard
     ori $a1, $zero, 0x2000
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(demi_2_packet_pointer)
    lw $a3, %lo(demi_2_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(demi_2_packet_pointer)
    sw $v0, %lo(demi_2_packet_pointer)($at)
    bne $v1, $zero, .L801B06BC
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B06BC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_gravira 801B06D4 RunDemi2
# WHAT IT DOES: Runs the attack on one target frame by frame.
# HOW: Frame 0 sends the ball from the attacker with a sound. At frame 8 it arrives: the ball that closes, two rings of sparks, one of them turned a
#      quarter, the crackle and a second sound start, the battle is told of the hit, and the task ends.
# Entry: nothing; the running task holds the target and the attacker. Exit: nothing.
.section .text.RunDemi2, "ax", @progbits
.globl RunDemi2
RunDemi2:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x40
    sw $s0, 0x20($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0B28
     addu $s2, $v0, $s0
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B083C
     nop
    lui $a0, %hi(MoveDemi2Flight)
    addiu $a0, $a0, %lo(MoveDemi2Flight)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    lh $a0, 0x6($s2)
    addiu $s0, $s1, 0x8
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
     addu $a2, $s0, $zero
    lh $a0, 0x4($s2)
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
     addiu $a2, $sp, 0x10
    lh $v1, 0x10($sp)
    lh $v0, 0x8($s1)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B07D4
     nop
    addiu $v0, $v0, 0x7
.L801B07D4:
    sra $v0, $v0, 3
    sh $v0, 0x10($s1)
    lh $v1, 0x12($sp)
    lh $v0, 0xA($s1)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B07F8
     nop
    addiu $v0, $v0, 0x7
.L801B07F8:
    sra $v0, $v0, 3
    sh $v0, 0x12($s1)
    lh $v1, 0x14($sp)
    lh $v0, 0xC($s1)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B081C
     nop
    addiu $v0, $v0, 0x7
.L801B081C:
    sra $v0, $v0, 3
    sh $v0, 0x14($s1)
    jal GetSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x50
.L801B083C:
    lh $s3, 0x2($s2)
    ori $v0, $zero, 0x8
    bne $s3, $v0, .L801B0B00
     nop
    lui $a0, %hi(DrawDemi2Ball)
    addiu $a0, $a0, %lo(DrawDemi2Ball)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $s4, %hi(effect_tasks)
    addiu $s4, $s4, %lo(effect_tasks)
    addu $s1, $v0, $s4
    lh $a0, 0x4($s2)
    addiu $s0, $s1, 0x8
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
     addu $a2, $s0, $zero
    lh $a0, 0x4($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addu $a0, $s0, $zero
    subu $v0, $zero, $v0
    jal GetSoundPan
     sh $v0, 0x18($s1)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x4B
    lh $s5, 0x2($s2)
    nop
    bne $s5, $s3, .L801B0B00
     nop
    lh $a0, 0x4($s2)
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
     addiu $a2, $sp, 0x10
    lui $s0, %hi(DrawDemi2Ring)
    addiu $s0, $s0, %lo(DrawDemi2Ring)
    jal StartEffectTask
     addu $a0, $s0, $zero
    sll $v0, $v0, 5
    addu $s1, $v0, $s4
    lwl $v0, 0x13($sp)
    lwr $v0, 0x10($sp)
    lwl $v1, 0x17($sp)
    lwr $v1, 0x14($sp)
    swl $v0, 0xB($s1)
    swr $v0, 0x8($s1)
    swl $v1, 0xF($s1)
    swr $v1, 0xC($s1)
    lh $a0, 0x4($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addu $a0, $s0, $zero
    sh $zero, 0x14($s1)
    sh $zero, 0x12($s1)
    sh $zero, 0x10($s1)
    subu $v0, $zero, $v0
    jal StartEffectTask
     sh $v0, 0x18($s1)
    sll $v0, $v0, 5
    addu $s1, $v0, $s4
    lwl $v0, 0x13($sp)
    lwr $v0, 0x10($sp)
    lwl $v1, 0x17($sp)
    lwr $v1, 0x14($sp)
    swl $v0, 0xB($s1)
    swr $v0, 0x8($s1)
    swl $v1, 0xF($s1)
    swr $v1, 0xC($s1)
    lh $a0, 0x4($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    ori $v0, $zero, 0x400
    sh $zero, 0x10($s1)
    sh $v0, 0x12($s1)
    sh $zero, 0x14($s1)
    subu $v1, $zero, $v1
    sh $v1, 0x18($s1)
    lh $s0, 0x2($s2)
    nop
    bne $s0, $s5, .L801B0B00
     nop
    lui $a0, %hi(DrawDemi2Electricity)
    addiu $a0, $a0, %lo(DrawDemi2Electricity)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lh $a0, 0x4($s2)
    addu $s1, $v0, $s4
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
     addiu $a2, $s1, 0x8
    lh $a0, 0x4($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    subu $v0, $zero, $v0
    sh $v0, 0x18($s1)
    lh $v0, 0x2($s2)
    nop
    bne $v0, $s0, .L801B0B0C
     slti $v0, $v0, 0x8
    lh $a0, 0x4($s2)
    jal ShowTargetHit
     nop
.L801B0B00:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x8
.L801B0B0C:
    bne $v0, $zero, .L801B0B18
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0B18:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B0B28:
    lw $ra, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop
