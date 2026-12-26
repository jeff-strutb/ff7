# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_berserk 801B0038 RunBerserkAura
# WHAT IT DOES: Draws the light that turns round the target.
# HOW: Four pictures in the texture follow one another. The light turns by 80 in a frame, gets darker from frame 12 on and ends after frame 22. While
#      the battle is paused it is drawn but does not go on.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.RunBerserkAura, "ax", @progbits
.globl RunBerserkAura
RunBerserkAura:
    addiu $sp, $sp, -0x78
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x74($sp)
    sw $s0, 0x70($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lhu $v1, 0x2($s0)
    nop
    andi $v1, $v1, 0x3
    andi $v0, $v1, 0x1
    sll $v0, $v0, 7
    srl $v1, $v1, 1
    ori $v1, $v1, 0x20
    lui $at, %hi(D_801D1324)
    sh $v0, %lo(D_801D1324)($at)
    lui $at, %hi(D_801D1328)
    sh $v1, %lo(D_801D1328)($at)
    lh $v1, 0x2($s0)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    andi $v0, $v0, 0xFFF
    lui $at, %hi(D_801D132E)
    sh $v0, %lo(D_801D132E)($at)
    lh $v0, 0x2($s0)
    nop
    bgez $v0, .L801B00F0
     sll $v0, $v0, 12
    addu $v1, $zero, $zero
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B00CC
     nop
    break 7
.L801B00CC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B00E4
     lui $at, 0x8000
    bne $v0, $at, .L801B00E4
     nop
    break 6
.L801B00E4:
    mflo $v0
    j .L801B00F8
     sw $v0, 0x38($sp)
.L801B00F0:
    ori $v0, $zero, 0x1000
    sw $v0, 0x38($sp)
.L801B00F8:
    sw $v0, 0x34($sp)
    sw $v0, 0x30($sp)
    lh $a0, 0x2($s0)
    nop
    slti $v0, $a0, 0xC
    bne $v0, $zero, .L801B0140
     ori $v0, $zero, 0x80
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    addiu $v0, $a0, -0xC
    sll $v0, $v0, 7
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 2
    subu $v1, $v1, $v0
    ori $v0, $zero, 0x80
    subu $v0, $v0, $v1
.L801B0140:
    lui $at, %hi(D_801D1326)
    sh $v0, %lo(D_801D1326)($at)
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(berserk_aura_turn)
    addiu $a0, $a0, %lo(berserk_aura_turn)
    jal RotMatrixYXZ
     addiu $a1, $sp, 0x10
    addiu $a0, $sp, 0x10
    jal ScaleMatrix
     addiu $a1, $sp, 0x30
    lh $v0, 0x8($s0)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x24($sp)
    lh $v0, 0xA($s0)
    addiu $a1, $sp, 0x10
    sw $v0, 0x28($sp)
    lh $v0, 0xC($s0)
    addu $a2, $a1, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(berserk_aura_request)
    addiu $a0, $a0, %lo(berserk_aura_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(berserk_packet_pointer)
    lw $a3, %lo(berserk_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(berserk_packet_pointer)
    sw $v0, %lo(berserk_packet_pointer)($at)
    bne $v1, $zero, .L801B0214
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x16
    bne $v0, $zero, .L801B0214
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0214:
    lw $ra, 0x74($sp)
    lw $s0, 0x70($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_berserk 801B0228 RunBerserkLightning
# WHAT IT DOES: Draws the lightning at the target.
# HOW: Four pictures follow one another. It gets darker from frame 12 on and ends after frame 17. While the battle is paused it is drawn but does not
#      go on.
# Entry: nothing; the running task holds the place and how much nearer it is drawn. Exit: the packet pointer moves on.
.section .text.RunBerserkLightning, "ax", @progbits
.globl RunBerserkLightning
RunBerserkLightning:
    addiu $sp, $sp, -0x28
    sw $ra, 0x24($sp)
    sw $s0, 0x20($sp)
    lui $a2, %hi(D_801B0000)
    addiu $a2, $a2, %lo(D_801B0000)
    lw $v1, 0x0($a2)
    lw $a0, 0x4($a2)
    lw $a1, 0x8($a2)
    sw $v1, 0x10($sp)
    sw $a0, 0x14($sp)
    sw $a1, 0x18($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lhu $v0, 0x2($s0)
    nop
    andi $v0, $v0, 0x3
    sh $v0, 0x18($sp)
    lh $a0, 0x2($s0)
    nop
    slti $v0, $a0, 0xC
    bne $v0, $zero, .L801B02BC
     ori $v0, $zero, 0x80
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    addiu $v0, $a0, -0xC
    sll $v0, $v0, 7
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    addiu $v0, $zero, -0x80
    subu $v0, $v0, $v1
.L801B02BC:
    sb $v0, 0x16($sp)
    sb $v0, 0x15($sp)
    sb $v0, 0x14($sp)
    addiu $a0, $s0, 0x8
    lh $a2, 0x18($s0)
    jal PlaceScaledBillboard
     ori $a1, $zero, 0x2500
    addiu $a0, $sp, 0x10
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(berserk_packet_pointer)
    lw $a3, %lo(berserk_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(berserk_packet_pointer)
    sw $v0, %lo(berserk_packet_pointer)($at)
    bne $v1, $zero, .L801B0338
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x11
    bne $v0, $zero, .L801B0338
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0338:
    lw $ra, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_berserk 801B034C RunBerserkSmoke
# WHAT IT DOES: Draws one cloud of smoke and moves it.
# HOW: It flies straight to its side and faster upwards by 8 in every frame. It ends after 14 frames. While the battle is paused it is drawn but does
#      not move.
# Entry: nothing; the running task holds the place and the step. Exit: the packet pointer moves on.
.section .text.RunBerserkSmoke, "ax", @progbits
.globl RunBerserkSmoke
RunBerserkSmoke:
    addiu $sp, $sp, -0x28
    sw $ra, 0x24($sp)
    sw $s0, 0x20($sp)
    lui $a1, %hi(D_801B000C)
    addiu $a1, $a1, %lo(D_801B000C)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0x10($sp)
    sw $v1, 0x14($sp)
    sw $a0, 0x18($sp)
    ori $a1, $zero, 0x1500
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lhu $v0, 0x2($s0)
    addiu $a0, $s0, 0x8
    jal PlaceScaledBillboard
     sh $v0, 0x18($sp)
    addiu $a0, $sp, 0x10
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(berserk_packet_pointer)
    lw $a3, %lo(berserk_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(berserk_packet_pointer)
    sw $v0, %lo(berserk_packet_pointer)($at)
    bne $v1, $zero, .L801B0440
     nop
    lhu $v0, 0x8($s0)
    lhu $v1, 0x10($s0)
    lhu $a0, 0x12($s0)
    lhu $a1, 0x14($s0)
    addu $v0, $v0, $v1
    lhu $v1, 0xC($s0)
    sh $v0, 0x8($s0)
    lhu $v0, 0xA($s0)
    addu $v1, $v1, $a1
    sh $v1, 0xC($s0)
    lhu $v1, 0x12($s0)
    addu $v0, $v0, $a0
    sh $v0, 0xA($s0)
    lhu $v0, 0x2($s0)
    addiu $v1, $v1, -0x8
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xE
    bne $v0, $zero, .L801B0440
     sh $v1, 0x12($s0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0440:
    lw $ra, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_berserk 801B0454 RunBerserkEffect
# WHAT IT DOES: Runs Berserk on one target frame by frame.
# HOW: The first frame starts the light on the ground and the lightning. Each of the first 8 frames starts three clouds of smoke on a circle round
#      the feet, which fly outwards. Frame 8 ends the task. Nothing happens while the battle is paused.
# Entry: nothing; the running task holds the target and its middle. Exit: nothing.
.section .text.RunBerserkEffect, "ax", @progbits
.globl RunBerserkEffect
RunBerserkEffect:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0690
     addu $s2, $v0, $s0
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B0564
     nop
    lui $a0, %hi(RunBerserkAura)
    addiu $a0, $a0, %lo(RunBerserkAura)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    lwl $v0, 0xB($s2)
    lwr $v0, 0x8($s2)
    lwl $v1, 0xF($s2)
    lwr $v1, 0xC($s2)
    swl $v0, 0xB($s1)
    swr $v0, 0x8($s1)
    swl $v1, 0xF($s1)
    swr $v1, 0xC($s1)
    sh $zero, 0xA($s1)
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B0564
     nop
    lui $a0, %hi(RunBerserkLightning)
    addiu $a0, $a0, %lo(RunBerserkLightning)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    lwl $v0, 0xB($s2)
    lwr $v0, 0x8($s2)
    lwl $v1, 0xF($s2)
    lwr $v1, 0xC($s2)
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
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    subu $v0, $zero, $v0
    sh $v0, 0x18($s1)
.L801B0564:
    lhu $v0, 0x2($s2)
    nop
    sltiu $v0, $v0, 0x8
    beq $v0, $zero, .L801B066C
     nop
    addu $s3, $zero, $zero
.L801B057C:
    lui $a0, %hi(RunBerserkSmoke)
    addiu $a0, $a0, %lo(RunBerserkSmoke)
    jal StartEffectTask
     addiu $s3, $s3, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    lwl $v0, 0xB($s2)
    lwr $v0, 0x8($s2)
    lwl $v1, 0xF($s2)
    lwr $v1, 0xC($s2)
    swl $v0, 0xB($s1)
    swr $v0, 0x8($s1)
    swl $v1, 0xF($s1)
    swr $v1, 0xC($s1)
    jal func_80042DA8
     sh $zero, 0xA($s1)
    andi $s0, $v0, 0xFFF
    jal rsin
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    lhu $v0, 0x8($s1)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    jal rcos
     sh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    lhu $v0, 0xC($s1)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    jal rsin
     sh $v0, 0xC($s1)
    addu $a0, $s0, $zero
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $v1, $v0
    srl $v1, $v1, 11
    jal rcos
     sh $v1, 0x10($s1)
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $v1, $v0
    srl $v1, $v1, 11
    slti $v0, $s3, 0x3
    sh $v1, 0x14($s1)
    bne $v0, $zero, .L801B057C
     sh $zero, 0x12($s1)
.L801B066C:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x8
    bne $v1, $v0, .L801B0680
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0680:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B0690:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_berserk 801B06B0 StartBerserkOnTarget
# WHAT IT DOES: Starts Berserk on one target.
# HOW: The task takes the target's middle. The battle is told of the hit at once, and the sound comes from where the target stands.
# Entry: the target, the number of the action. Exit: nothing.
.section .text.StartBerserkOnTarget, "ax", @progbits
.globl StartBerserkOnTarget
StartBerserkOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunBerserkEffect)
    addiu $a0, $a0, %lo(RunBerserkEffect)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    addu $a0, $s1, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sh $s0, 0x6($v0)
    sll $s0, $v1, 5
    subu $s0, $s0, $v1
    sll $s0, $s0, 3
    subu $s0, $s0, $s1
    sll $s0, $s0, 2
    sh $s1, 0x4($v0)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $v0, 0x8
    jal ShowTargetHit
     addu $a0, $s1, $zero
    lui $a0, %hi(D_80151A4C)
    addiu $a0, $a0, %lo(D_80151A4C)
    jal GetSoundPan
     addu $a0, $s0, $a0
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x42
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_berserk 801B0764 BerserkPacketBufferTask
# WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
# HOW: A task that changes between two buffers, as the other one is still being drawn. It ends itself when fewer than two effects' tasks are left.
# Entry: nothing. Exit: the buffer's address in the effect's global.
.section .text.BerserkPacketBufferTask, "ax", @progbits
.globl BerserkPacketBufferTask
BerserkPacketBufferTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $a0, $v0, $v1
    lh $v1, 0x2($a0)
    nop
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 12
    lui $v1, %hi(berserk_packet_buffers)
    addiu $v1, $v1, %lo(berserk_packet_buffers)
    addu $v0, $v0, $v1
    lui $at, %hi(berserk_packet_pointer)
    sw $v0, %lo(berserk_packet_pointer)($at)
    lhu $v0, 0x2($a0)
    lui $v1, %hi(effect_task_count)
    lh $v1, %lo(effect_task_count)($v1)
    xori $v0, $v0, 0x1
    slti $v1, $v1, 0x2
    beq $v1, $zero, .L801B07C8
     sh $v0, 0x2($a0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($a0)
.L801B07C8:
    jr $ra
     nop

# @routine m_berserk 801B07D0 StartBerserkEffect
# WHAT IT DOES: Starts Berserk.
# HOW: Loads the textures and starts the task for the drawing memory. Up to three targets begin in the same frame; more of them begin 8 frames apart.
# Entry: the targets as bits, the number of the action. Exit: nothing.
.section .text.StartBerserkEffect, "ax", @progbits
.globl StartBerserkEffect
StartBerserkEffect:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    sw $ra, 0x1C($sp)
    jal CountTargets
     sw $s1, 0x14($sp)
    lui $a0, %hi(berserk_textures)
    addiu $a0, $a0, %lo(berserk_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    slti $s1, $v0, 0x4
    xori $s1, $s1, 0x1
    jal EffectTexturesLoad
     sll $s1, $s1, 3
    lui $a0, %hi(BerserkPacketBufferTask)
    addiu $a0, $a0, %lo(BerserkPacketBufferTask)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    addu $a1, $s2, $zero
    lui $a3, %hi(StartBerserkOnTarget)
    addiu $a3, $a3, %lo(StartBerserkOnTarget)
    jal ForEachTarget
     addu $a2, $s1, $zero
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
