# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut2 801B33C0 RunNeoBahamutLightning
# WHAT IT DOES: Draws one flash of lightning at the edge of the piece of ground.
# HOW: Runs its animation once, a little nearer to the camera than its place, and is gone at the latest when the piece of ground begins to climb.
#      Before the sprite the battle is asked for another way to blend; what it gets as the place in the order table is the order's
#      entry itself, not its address.
# Entry: nothing; the running task holds the place, the size (valueD) and the frame of the timetable it began in (state).
# Exit: the packet pointer moves on.
.section .text.RunNeoBahamutLightning, "ax", @progbits
.globl RunNeoBahamutLightning
RunNeoBahamutLightning:
    addiu $sp, $sp, -0x18
    addiu $a2, $zero, -0x3E8
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x18($s0)
    jal PlaceNeoBahamutBillboard
     addiu $a0, $s0, 0x4
    lw $v0, 0x1C($v0)
    nop
    blez $v0, .L801B3458
     sra $v0, $v0, 4
    lui $v1, %hi(battle_frame)
    lw $v1, %lo(battle_frame)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $a0, 0x70($v0)
    jal ChangeTexturePage
     ori $a1, $zero, 0x20
    lui $v1, %hi(D_801EF19C)
    addiu $v1, $v1, %lo(D_801EF19C)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B3458:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B34B4
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801D8C2C)
    lbu $v1, %lo(D_801D8C2C)($v1)
    sra $a0, $v0, 16
    slt $v1, $a0, $v1
    beq $v1, $zero, .L801B34B0
     addiu $v0, $zero, -0x1
    lh $v0, 0x0($s0)
    nop
    addu $v0, $a0, $v0
    slti $v0, $v0, 0x2D
    bne $v0, $zero, .L801B34B4
     addiu $v0, $zero, -0x1
.L801B34B0:
    sh $v0, 0x0($s0)
.L801B34B4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_vahamut2 801B34C8 PickNeoBahamutEdgePlace
# WHAT IT DOES: Finds a random place on the edge of the piece of ground.
# HOW: Takes one of the 24 points of its rim and the one after it, and a random part of the way between them.
# Entry: where the place goes. Exit: the place.
.section .text.PickNeoBahamutEdgePlace, "ax", @progbits
.globl PickNeoBahamutEdgePlace
PickNeoBahamutEdgePlace:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    jal func_80042DA8
     sw $s0, 0x10($sp)
    lui $a1, 0x2AAA
    ori $a1, $a1, 0xAAAB
    mult $v0, $a1
    sra $a0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 2
    subu $a2, $v1, $a0
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sll $v1, $v1, 3
    subu $a2, $v0, $v1
    addiu $s0, $a2, 0x1
    mult $s0, $a1
    lui $a0, %hi(ground_block_points)
    addiu $a0, $a0, %lo(ground_block_points)
    sll $s1, $a2, 3
    addiu $s1, $s1, 0x188
    addu $s1, $s1, $a0
    sra $v0, $s0, 31
    mfhi $v1
    sra $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    addiu $s0, $s0, 0x188
    jal func_80042DA8
     addu $s0, $s0, $a0
    lh $v1, 0x0($s1)
    andi $a2, $v0, 0xFFF
    mult $v1, $a2
    ori $a0, $zero, 0x1000
    mflo $v1
    lh $v0, 0x0($s0)
    subu $a0, $a0, $a2
    mult $v0, $a0
    mflo $v0
    addu $v1, $v1, $v0
    sra $v1, $v1, 12
    sh $v1, 0x0($s2)
    lh $v0, 0x2($s1)
    nop
    mult $v0, $a2
    mflo $v0
    lh $v1, 0x2($s0)
    nop
    mult $v1, $a0
    mflo $v1
    addu $v0, $v0, $v1
    sra $v0, $v0, 12
    sh $v0, 0x2($s2)
    lh $v0, 0x4($s1)
    nop
    mult $v0, $a2
    mflo $v0
    lh $v1, 0x4($s0)
    nop
    mult $v1, $a0
    mflo $v1
    addu $v0, $v0, $v1
    sra $v0, $v0, 12
    sh $v0, 0x4($s2)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_vahamut2 801B3600 StartNeoBahamutLightning
# WHAT IT DOES: Lets lightning flash round the edge of the piece of ground for 45 frames.
# HOW: The rate grows for 20 frames from one flash in two frames to one in each.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.StartNeoBahamutLightning, "ax", @progbits
.globl StartNeoBahamutLightning
StartNeoBahamutLightning:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B3734
     addu $s2, $v0, $v1
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0x14
    beq $v0, $zero, .L801B367C
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 7
    sra $v0, $v0, 12
    j .L801B3698
     addiu $s1, $v0, 0x80
.L801B367C:
    addiu $v1, $v1, -0x14
    slti $v0, $v1, 0x19
    bne $v0, $zero, .L801B3698
     ori $s1, $zero, 0x100
    addiu $v0, $zero, -0x1
    j .L801B3734
     sh $v0, 0x0($s2)
.L801B3698:
    lh $v0, 0x2($s2)
    nop
    mult $s1, $v0
    mflo $v0
    andi $v0, $v0, 0xFF
    addu $s1, $s1, $v0
    slti $v0, $s1, 0x100
    bne $v0, $zero, .L801B3724
     nop
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
.L801B36C4:
    lui $a0, %hi(RunNeoBahamutLightning)
    addiu $a0, $a0, %lo(RunNeoBahamutLightning)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s3
    lhu $v0, 0x2($s2)
    addiu $a0, $s0, 0x4
    jal PickNeoBahamutEdgePlace
     sh $v0, 0x0($s0)
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B3704
     addiu $s1, $s1, -0x100
    addiu $v0, $v1, 0xFFF
.L801B3704:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x3000
    sh $v0, 0x18($s0)
    slti $v0, $s1, 0x100
    beq $v0, $zero, .L801B36C4
     nop
.L801B3724:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B3734:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_vahamut2 801B3754 RunNeoBahamutDust
# WHAT IT DOES: Draws one cloud of dust at the edge of the piece of ground.
# HOW: Runs its animation once, with a palette of its own. It goes on while the battle halts.
# Entry: nothing; the running task holds the place and the size (valueD). Exit: the packet pointer moves on.
.section .text.RunNeoBahamutDust, "ax", @progbits
.globl RunNeoBahamutDust
RunNeoBahamutDust:
    addiu $sp, $sp, -0x18
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x18($s0)
    jal PlaceNeoBahamutBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801EF1A8)
    addiu $v1, $v1, %lo(D_801EF1A8)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x2($s0)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    ori $v0, $v0, 0x8000
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lhu $v1, 0x2($s0)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($s0)
    sll $v1, $v1, 16
    lui $v0, %hi(D_801D8DDC)
    lbu $v0, %lo(D_801D8DDC)($v0)
    sra $v1, $v1, 16
    slt $v1, $v1, $v0
    bne $v1, $zero, .L801B37F0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B37F0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_vahamut2 801B3804 StartNeoBahamutDust
# WHAT IT DOES: Throws up dust round the edge of the piece of ground for four frames.
# HOW: Four clouds in each frame, at random places and of random sizes.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.StartNeoBahamutDust, "ax", @progbits
.globl StartNeoBahamutDust
StartNeoBahamutDust:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $a0, %hi(effect_tasks)
    addiu $a0, $a0, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B38E4
     addu $s2, $v0, $a0
    ori $s1, $zero, 0x400
    slti $v0, $s1, 0x100
    bne $v0, $zero, .L801B38BC
     nop
    addu $s3, $a0, $zero
.L801B3854:
    lui $a0, %hi(RunNeoBahamutDust)
    addiu $a0, $a0, %lo(RunNeoBahamutDust)
    jal StartEffectTask
     addiu $s1, $s1, -0x100
    sll $s0, $v0, 5
    addu $s0, $s0, $s3
    jal PickNeoBahamutEdgePlace
     addiu $a0, $s0, 0x4
    jal func_80042DA8
     nop
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 11
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 12
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x5000
    sh $v0, 0x18($s0)
    slti $v0, $s1, 0x100
    beq $v0, $zero, .L801B3854
     nop
.L801B38BC:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L801B38E4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B38E4:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
