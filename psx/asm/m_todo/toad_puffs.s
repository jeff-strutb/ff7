# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_todo 801B0074 DrawToadPuffs
# WHAT IT DOES: Draws the four puffs of one frame's making.
# HOW: Animated sprites that face the camera, each drawn nearer by a quarter of its size. They stand next to each other in the ring of puffs.
# Entry: nothing; the running task says which is the first. Exit: the packet pointer moves on.
.section .text.DrawToadPuffs, "ax", @progbits
.globl DrawToadPuffs
DrawToadPuffs:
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
    lhu $v0, 0x2($s2)
    nop
    lui $at, %hi(D_801B6990)
    sh $v0, %lo(D_801B6990)($at)
    lh $v0, 0x18($s2)
    addu $s1, $zero, $zero
    sll $s0, $v0, 3
.L801B00BC:
    lui $a0, %hi(toad_puffs)
    addiu $a0, $a0, %lo(toad_puffs)
    addu $a0, $s0, $a0
    lui $at, %hi(D_801CE9A6)
    addiu $at, $at, %lo(D_801CE9A6)
    addu $at, $at, $s0
    lhu $a2, 0x0($at)
    addiu $s0, $s0, 0x8
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 18
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $a0, %hi(toad_puff_request)
    addiu $a0, $a0, %lo(toad_puff_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(toad_packet)
    lw $a3, %lo(toad_packet)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(toad_packet)
    sw $v0, %lo(toad_packet)($at)
    slti $v0, $s0, 0xDE0
    bne $v0, $zero, .L801B012C
     addiu $s1, $s1, 0x1
    addu $s0, $zero, $zero
.L801B012C:
    slti $v0, $s1, 0x4
    bne $v0, $zero, .L801B00BC
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0xB
    bne $v0, $zero, .L801B0150
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0150:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0174
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B0174:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_todo 801B0190 RunToad
# WHAT IT DOES: Runs the spell on one target.
# HOW: In frames 2 to 27 it makes four puffs at random places in a box round the target, with random sizes. In frame 12 the target is shown
#      as hit. The task ends in frame 40.
# Entry: nothing; the running task holds the middle of the target, half the box's width, its width, its height, the sprite's size and the target.
# Exit: nothing.
.section .text.RunToad, "ax", @progbits
.globl RunToad
RunToad:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B03D0
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x2
    sltiu $v0, $v0, 0x1A
    beq $v0, $zero, .L801B038C
     nop
    lui $a0, %hi(DrawToadPuffs)
    addiu $a0, $a0, %lo(DrawToadPuffs)
    lui $s3, %hi(toad_next_puff)
    lw $s3, %lo(toad_next_puff)($s3)
    jal StartEffectTask
     addu $s4, $zero, $zero
    sll $v0, $v0, 5
    addu $v0, $v0, $s0
    sll $s2, $s3, 3
    sh $s3, 0x18($v0)
.L801B0210:
    jal func_80042DA8
     nop
    bgez $v0, .L801B0224
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0224:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    jal func_80042DA8
     addiu $s0, $s0, 0x800
    lh $v1, 0xE($s1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0250
     nop
    break 7
.L801B0250:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0268
     lui $at, 0x8000
    bne $v0, $at, .L801B0268
     nop
    break 6
.L801B0268:
    mfhi $a0
    lhu $v0, 0x4($s1)
    lhu $v1, 0xC($s1)
    addu $v0, $v0, $a0
    subu $v0, $v0, $v1
    lui $at, %hi(toad_puffs)
    addiu $at, $at, %lo(toad_puffs)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal func_80042DA8
     addiu $s3, $s3, 0x1
    lh $v1, 0x10($s1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B02AC
     nop
    break 7
.L801B02AC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B02C4
     lui $at, 0x8000
    bne $v0, $at, .L801B02C4
     nop
    break 6
.L801B02C4:
    mfhi $v1
    nop
    subu $v1, $zero, $v1
    lui $at, %hi(D_801CE9A2)
    addiu $at, $at, %lo(D_801CE9A2)
    addu $at, $at, $s2
    sh $v1, 0x0($at)
    jal func_80042DA8
     nop
    lh $v1, 0xE($s1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0300
     nop
    break 7
.L801B0300:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0318
     lui $at, 0x8000
    bne $v0, $at, .L801B0318
     nop
    break 6
.L801B0318:
    mfhi $a0
    lhu $v0, 0x8($s1)
    lhu $v1, 0xC($s1)
    addu $v0, $v0, $a0
    subu $v0, $v0, $v1
    lui $at, %hi(D_801CE9A4)
    addiu $at, $at, %lo(D_801CE9A4)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lh $v0, 0x14($s1)
    nop
    mult $v0, $s0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801CE9A6)
    addiu $at, $at, %lo(D_801CE9A6)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    slti $v0, $s3, 0x1BC
    bne $v0, $zero, .L801B0374
     addiu $s2, $s2, 0x8
    addu $s2, $zero, $zero
    addu $s3, $zero, $zero
.L801B0374:
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x4
    bne $v0, $zero, .L801B0210
     nop
    lui $at, %hi(toad_next_puff)
    sw $s3, %lo(toad_next_puff)($at)
.L801B038C:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0xC
    bne $v1, $v0, .L801B03A8
     nop
    lh $a0, 0x18($s1)
    jal ShowTargetHit
     nop
.L801B03A8:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x28
    bne $v0, $zero, .L801B03C0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B03C0:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B03D0:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_todo 801B03F4 StartToadOnTarget
# WHAT IT DOES: Starts the spell on one target.
# HOW: The puffs go into a box round it: 224 wider on each side than its body, but not more than 1266, and twice as high as its middle.
# Entry: the target. Exit: nothing.
.section .text.StartToadOnTarget, "ax", @progbits
.globl StartToadOnTarget
StartToadOnTarget:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    lui $a0, %hi(RunToad)
    addiu $a0, $a0, %lo(RunToad)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    addu $a0, $s2, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    sll $v0, $s2, 1
    addu $v0, $v0, $s2
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $s2
    sll $s0, $s0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    addiu $v1, $v0, 0xE0
    slti $v0, $v1, 0x4F3
    bne $v0, $zero, .L801B0488
     lui $v0, 0x91A2
    ori $v1, $zero, 0x4F2
.L801B0488:
    ori $v0, $v0, 0xB3C5
    sll $a0, $v1, 12
    mult $a0, $v0
    lhu $v0, 0x6($s1)
    sh $v1, 0xC($s1)
    sll $v1, $v1, 1
    sh $v1, 0xE($s1)
    sh $s2, 0x18($s1)
    sll $v0, $v0, 1
    subu $v0, $zero, $v0
    sh $v0, 0x10($s1)
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 8
    sra $a0, $a0, 31
    subu $v0, $v0, $a0
    sh $v0, 0x14($s1)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
