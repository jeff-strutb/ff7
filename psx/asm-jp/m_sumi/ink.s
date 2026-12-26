# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sumi 801B006C InkDropTask
# WHAT IT DOES: Draws one drop that comes off the splash of ink.
# HOW: One of four animated sprites that faces the camera, one picture for each frame.
# Entry: nothing; the running task holds the place, the size in valueC and, in stepC, which sprite. Exit: the packet pointer moves on.
.section .text.InkDropTask, "ax", @progbits
.globl InkDropTask
InkDropTask:
    addiu $sp, $sp, -0x28
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x14($s0)
    addiu $a0, $s0, 0x4
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 3
    addu $a1, $a1, $v0
    sll $a1, $a1, 19
    jal PlaceScaledBillboard
     sra $a1, $a1, 16
    lui $v1, %hi(D_801B5028)
    addiu $v1, $v1, %lo(D_801B5028)
    addiu $a0, $v1, -0x8
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    lh $v0, 0x16($s0)
    lui $a3, %hi(ink_packet_pointer)
    lw $a3, %lo(ink_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(ink_drop_animations)
    addiu $at, $at, %lo(ink_drop_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($v1)
    lui $at, %hi(ink_packet_pointer)
    sw $v0, %lo(ink_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(ink_drop_animations)
    addiu $s1, $s1, %lo(ink_drop_animations)
    bne $v0, $zero, .L801B015C
     nop
    lhu $v0, 0x2($s0)
    lh $v1, 0x16($s0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sh $v0, 0x2($s0)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B015C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B015C:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_sumi 801B0174 DrawInkSplash
# WHAT IT DOES: Draws the splash of ink at the target and lets drops come off it.
# HOW: The size follows half a sine wave over 30 frames. The splash is drawn only in front of the camera; the drawing mode for its depth goes in
#      first. Each frame starts one drop on the splash's edge: a point at a random angle, turned by a random angle about the upright axis.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawInkSplash, "ax", @progbits
.globl DrawInkSplash
DrawInkSplash:
    addiu $sp, $sp, -0x58
    sw $s0, 0x48($sp)
    lui $s0, %hi(D_801B5044)
    addiu $s0, $s0, %lo(D_801B5044)
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x0($s0)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lh $v0, 0x2($s1)
    nop
    sll $a0, $v0, 4
    addu $a0, $a0, $v0
    jal rsin
     sll $a0, $a0, 2
    addiu $a0, $s1, 0x4
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    sra $v1, $v1, 12
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 3
    addu $a1, $a1, $v0
    sll $a1, $a1, 20
    sra $a1, $a1, 16
    addu $a2, $zero, $zero
    jal PlaceScaledBillboard
     sh $v1, 0x14($s1)
    lw $v0, 0x1C($v0)
    nop
    blez $v0, .L801B0258
     sra $v0, $v0, 4
    lui $v1, %hi(battle_frame)
    lw $v1, %lo(battle_frame)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $a0, 0x70($v0)
    jal ChangeTexturePage
     ori $a1, $zero, 0x20
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(ink_packet_pointer)
    lw $a3, %lo(ink_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(ink_packet_pointer)
    sw $v0, %lo(ink_packet_pointer)($at)
.L801B0258:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B03CC
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L801B028C
     nop
    lhu $v0, 0x14($s1)
    j .L801B0298
     addiu $v0, $v0, 0x4
.L801B028C:
    lhu $v0, 0x14($s1)
    nop
    addiu $v0, $v0, -0x1
.L801B0298:
    lui $a0, %hi(InkDropTask)
    addiu $a0, $a0, %lo(InkDropTask)
    jal StartEffectTask
     sh $v0, 0x14($s1)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s2, $v0, $v1
    andi $s0, $v0, 0xFFF
    jal rcos
     addu $a0, $s0, $zero
    lh $v1, 0x14($s1)
    nop
    mult $v0, $v1
    addu $a0, $s0, $zero
    mflo $v1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    srl $v0, $v0, 11
    jal rsin
     sh $v0, 0x30($sp)
    lh $v1, 0x14($s1)
    nop
    mult $v0, $v1
    sh $zero, 0x34($sp)
    sh $zero, 0x3C($sp)
    sh $zero, 0x38($sp)
    mflo $v1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    srl $v0, $v0, 11
    jal func_80042BE0
     sh $v0, 0x32($sp)
    addiu $a0, $sp, 0x38
    addiu $a1, $sp, 0x10
    andi $v0, $v0, 0xFFF
    jal RotMatrixYXZ
     sh $v0, 0x3A($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addiu $a0, $sp, 0x10
    jal SetRotMatrix
     sw $v0, 0x2C($sp)
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addiu $a0, $sp, 0x30
    addiu $a1, $s2, 0x4
    jal RotTransSV
     addiu $a2, $sp, 0x40
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B0390
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L801B0390:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    sh $v0, 0x16($s2)
    lhu $v0, 0x14($s1)
    nop
    sh $v0, 0x14($s2)
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x1E
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B03CC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B03CC:
    lw $ra, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_sumi 801B03E8 InkLumpTask
# WHAT IT DOES: Draws one lump of ink on its way and moves it on.
# HOW: A sprite whose size comes from a table. It is drawn only in front of the camera; the drawing mode for its depth goes in first. It ends
#      after 12 frames.
# Entry: nothing; the running task holds the place, the step and, in valueC, which lump it is. Exit: the packet pointer moves on.
.section .text.InkLumpTask, "ax", @progbits
.globl InkLumpTask
InkLumpTask:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x14($s0)
    addu $a2, $zero, $zero
    sll $v0, $v0, 1
    lui $at, %hi(ink_lump_sizes)
    addiu $at, $at, %lo(ink_lump_sizes)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addiu $a0, $s0, 0x4
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 15
    jal PlaceScaledBillboard
     sra $a1, $a1, 16
    lw $v0, 0x1C($v0)
    nop
    blez $v0, .L801B0498
     sra $v0, $v0, 4
    lui $v1, %hi(battle_frame)
    lw $v1, %lo(battle_frame)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $a0, 0x70($v0)
    jal ChangeTexturePage
     ori $a1, $zero, 0x20
    lui $a0, %hi(ink_lump_request)
    addiu $a0, $a0, %lo(ink_lump_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(ink_packet_pointer)
    lw $a3, %lo(ink_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(ink_packet_pointer)
    sw $v0, %lo(ink_packet_pointer)($at)
.L801B0498:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0500
     nop
    lhu $v0, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0x8($s0)
    lhu $a0, 0x10($s0)
    sh $v0, 0x4($s0)
    lhu $v0, 0x2($s0)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x8($s0)
    ori $v1, $zero, 0xC
    bne $v0, $v1, .L801B0500
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0500:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_sumi 801B0514 RunInkEffect
# WHAT IT DOES: Runs the ink against one target.
# HOW: Each frame starts two lumps, the second half a step behind the first. With gaps, three frames of every four do so for 12 frames, and hit
#      and splash come in frame 12. At once, only the first 3 frames do so, the splash comes in frame 8 and the hit in frame 10. The task ends
#      after 40 frames.
# Entry: nothing; the running task holds the start in place, the step, and the target's number in valueD. Exit: nothing.
.section .text.RunInkEffect, "ax", @progbits
.globl RunInkEffect
RunInkEffect:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0948
     addu $s1, $v0, $v1
    lui $v1, %hi(ink_way)
    lh $v1, %lo(ink_way)($v1)
    nop
    beq $v1, $zero, .L801B0570
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L801B0760
     nop
    j .L801B0948
     nop
.L801B0570:
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0xC
    beq $v0, $zero, .L801B06D4
     nop
    bgez $v1, .L801B0590
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x3
.L801B0590:
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x3
    beq $v0, $v1, .L801B06D4
     nop
    addu $s2, $zero, $zero
.L801B05B4:
    lui $a0, %hi(InkLumpTask)
    addiu $a0, $a0, %lo(InkLumpTask)
    jal StartEffectTask
     nop
    lhu $v1, 0xC($s1)
    nop
    sll $v1, $v1, 16
    sra $a0, $v1, 16
    srl $v1, $v1, 31
    addu $a0, $a0, $v1
    sra $a0, $a0, 1
    mult $s2, $a0
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lhu $v0, 0x4($s1)
    mflo $v1
    subu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0xE($s1)
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    mult $s2, $v1
    lhu $v0, 0x6($s1)
    mflo $v1
    subu $v0, $v0, $v1
    sh $v0, 0x6($s0)
    lhu $v0, 0x10($s1)
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    mult $s2, $v1
    lhu $v0, 0x8($s1)
    mflo $v1
    subu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    lhu $v0, 0xC($s1)
    nop
    sh $v0, 0xC($s0)
    lhu $v0, 0xE($s1)
    nop
    sh $v0, 0xE($s0)
    lhu $v0, 0x10($s1)
    nop
    sh $v0, 0x10($s0)
    lh $v1, 0x2($s1)
    nop
    bgez $v1, .L801B069C
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x3
.L801B069C:
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    sll $v0, $v0, 16
    sra $v0, $v0, 15
    addu $v0, $s2, $v0
    sh $v0, 0x14($s0)
    addiu $v0, $s2, 0x1
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L801B05B4
     nop
.L801B06D4:
    lh $s0, 0x2($s1)
    ori $v0, $zero, 0xC
    bne $s0, $v0, .L801B0924
     nop
    lh $a0, 0x18($s1)
    jal ShowTargetHit
     nop
    lh $v0, 0x2($s1)
    nop
    bne $v0, $s0, .L801B0924
     nop
    lui $a0, %hi(DrawInkSplash)
    addiu $a0, $a0, %lo(DrawInkSplash)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lh $a0, 0x18($s1)
    addu $s0, $v0, $v1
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
    j .L801B0924
     sh $zero, 0x14($s0)
.L801B0760:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x3
    beq $v0, $zero, .L801B08A0
     nop
    addu $s2, $zero, $zero
.L801B0778:
    lui $a0, %hi(InkLumpTask)
    addiu $a0, $a0, %lo(InkLumpTask)
    jal StartEffectTask
     nop
    lhu $v1, 0xC($s1)
    nop
    sll $v1, $v1, 16
    sra $a0, $v1, 16
    srl $v1, $v1, 31
    addu $a0, $a0, $v1
    sra $a0, $a0, 1
    mult $s2, $a0
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lhu $v0, 0x4($s1)
    mflo $v1
    subu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0xE($s1)
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    mult $s2, $v1
    lhu $v0, 0x6($s1)
    mflo $v1
    subu $v0, $v0, $v1
    sh $v0, 0x6($s0)
    lhu $v0, 0x10($s1)
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    mult $s2, $v1
    lhu $v0, 0x8($s1)
    mflo $v1
    subu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    lhu $v0, 0xC($s1)
    nop
    sh $v0, 0xC($s0)
    lhu $v0, 0xE($s1)
    nop
    sh $v0, 0xE($s0)
    lhu $v0, 0x10($s1)
    lui $v1, 0x5555
    sh $v0, 0x10($s0)
    lhu $v0, 0x2($s1)
    ori $v1, $v1, 0x5556
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    mult $a0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    sra $a0, $a0, 15
    addu $a0, $s2, $a0
    addiu $v0, $s2, 0x1
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L801B0778
     sh $a0, 0x14($s0)
.L801B08A0:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L801B08C4
     ori $v0, $zero, 0x8
    lh $a0, 0x18($s1)
    jal ShowTargetHit
     nop
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x8
.L801B08C4:
    bne $v1, $v0, .L801B0924
     nop
    lui $a0, %hi(DrawInkSplash)
    addiu $a0, $a0, %lo(DrawInkSplash)
    jal StartEffectTask
     nop
    lui $s0, %hi(D_80162D78)
    addiu $s0, $s0, %lo(D_80162D78)
    sll $v0, $v0, 5
    lh $a0, 0x18($s1)
    addu $a2, $v0, $s0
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
     nop
.L801B0924:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x28
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0948
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0948:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_sumi 801B0964 InkTargetStart
# WHAT IT DOES: Starts the ink against one target.
# HOW: Starts the task that runs it at the part of the attacker's body the ink comes from. The step takes a lump to the target's middle in 12
#      frames, or in 10 when all fly at once.
# Entry: target, attacker. Exit: nothing.
.section .text.InkTargetStart, "ax", @progbits
.globl InkTargetStart
InkTargetStart:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x18($sp)
    lui $a0, %hi(RunInkEffect)
    addiu $a0, $a0, %lo(RunInkEffect)
    sw $ra, 0x20($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    addu $a0, $s0, $zero
    sll $a1, $a0, 1
    addu $a1, $a1, $a0
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    sll $v0, $v0, 5
    lui $at, %hi(D_80151D14)
    addiu $at, $at, %lo(D_80151D14)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s1, $zero
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $sp, 0x10
    lui $v1, %hi(ink_way)
    lh $v1, %lo(ink_way)($v1)
    nop
    beq $v1, $zero, .L801B0A30
     lui $a0, 0x2AAA
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801B0AA4
     lui $a0, 0x6666
    j .L801B0B20
     sh $s1, 0x18($s0)
.L801B0A30:
    lh $v1, 0x10($sp)
    lh $v0, 0x4($s0)
    ori $a0, $a0, 0xAAAB
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    lh $v1, 0x12($sp)
    lh $v0, 0x6($s0)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    sh $v0, 0xE($s0)
    lh $v1, 0x14($sp)
    lh $v0, 0x8($s0)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    j .L801B0B14
     sra $v0, $v0, 1
.L801B0AA4:
    lh $v1, 0x10($sp)
    lh $v0, 0x4($s0)
    ori $a0, $a0, 0x6667
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    lh $v1, 0x12($sp)
    lh $v0, 0x6($s0)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0xE($s0)
    lh $v1, 0x14($sp)
    lh $v0, 0x8($s0)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
.L801B0B14:
    subu $v0, $v0, $v1
    sh $v0, 0x10($s0)
    sh $s1, 0x18($s0)
.L801B0B20:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_sumi 801B0BB4 InkStart
# WHAT IT DOES: Starts the attack Ink with all lumps at once.
# HOW: Starts the task for the packet buffers, sends the pictures to the texture memory, starts the ink against each target 4 frames apart and
#      plays the sound. The way the lumps fly is chosen last. Nothing known in the program calls this routine.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.InkStart, "ax", @progbits
.globl InkStart
InkStart:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(InkPacketBufferTask)
    addiu $a0, $a0, %lo(InkPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(ink_textures)
    addiu $a0, $a0, %lo(ink_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(InkTargetStart)
    addiu $a3, $a3, %lo(InkTargetStart)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x8A
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    ori $v0, $zero, 0x1
    lui $at, %hi(ink_way)
    sh $v0, %lo(ink_way)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
