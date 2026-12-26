# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_club1 801B0F9C DrawClubQuakeBlock
# WHAT IT DOES: Draws the block at the target.
# HOW: It grows for eight frames, stays for six and shrinks for eight. The hit comes in the frame in which it begins to shrink.
# Entry: nothing; the running task has the place, the radius in stepX, its step in stepY and the target in stepZ. Exit: the packet pointer moves
#        on.
.section .text.DrawClubQuakeBlock, "ax", @progbits
.globl DrawClubQuakeBlock
DrawClubQuakeBlock:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s1, $v1, $v0
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    lui $a0, 0x1B4E
    sw $v0, 0x34($sp)
    lh $v1, 0xC($s1)
    ori $a0, $a0, 0x81B5
    sll $v1, $v1, 12
    mult $v1, $a0
    addiu $a1, $sp, 0x38
    addu $a0, $s0, $zero
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 6
    subu $v0, $v0, $v1
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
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
    lui $a3, %hi(club_quake_packet_pointer)
    lw $a3, %lo(club_quake_packet_pointer)($a3)
    lui $v0, %hi(club_quake_block_model)
    addiu $v0, $v0, %lo(club_quake_block_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $zero, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(club_quake_packet_pointer)
    sw $v0, %lo(club_quake_packet_pointer)($at)
    slti $v1, $v1, 0x16
    bne $v1, $zero, .L801B10D8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B10D8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B115C
     ori $v0, $zero, 0xE
    lh $v1, 0x2($s1)
    nop
    bne $v1, $v0, .L801B1114
     slti $v0, $v1, 0x8
    lh $a0, 0x10($s1)
    jal ShowTargetHit
     nop
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x8
.L801B1114:
    beq $v0, $zero, .L801B112C
     nop
    lhu $v0, 0xC($s1)
    lhu $v1, 0xE($s1)
    j .L801B1148
     addu $v0, $v0, $v1
.L801B112C:
    slti $v0, $v1, 0xE
    bne $v0, $zero, .L801B114C
     nop
    lhu $v0, 0xC($s1)
    lhu $v1, 0xE($s1)
    nop
    subu $v0, $v0, $v1
.L801B1148:
    sh $v0, 0xC($s1)
.L801B114C:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B115C:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_club1 801B1174 StartClubQuakeBlock
# WHAT IT DOES: Puts the block on the ground under the target.
# HOW: It gets 224 wider than the target's body, but at most 1900, in eight equal steps.
# Entry: the target's number. Exit: nothing.
.section .text.StartClubQuakeBlock, "ax", @progbits
.globl StartClubQuakeBlock
StartClubQuakeBlock:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    lui $a0, %hi(DrawClubQuakeBlock)
    addiu $a0, $a0, %lo(DrawClubQuakeBlock)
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
    sh $zero, 0x6($s1)
    sh $zero, 0xC($s1)
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0xE0
    sh $v0, 0xE($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x76D
    bne $v0, $zero, .L801B121C
     ori $v0, $zero, 0x76C
    sh $v0, 0xE($s1)
.L801B121C:
    lh $v0, 0xE($s1)
    nop
    bgez $v0, .L801B1230
     nop
    addiu $v0, $v0, 0x7
.L801B1230:
    sra $v0, $v0, 3
    sh $v0, 0xE($s1)
    sh $s2, 0x10($s1)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_club1 801B1258 PlayClubQuakeBlock
# WHAT IT DOES: Starts the block and its sound.
# HOW: The sound comes from the side where the targets stand.
# Entry: the target's number and the attacker's, which is not used. Exit: nothing.
.section .text.PlayClubQuakeBlock, "ax", @progbits
.globl PlayClubQuakeBlock
PlayClubQuakeBlock:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartClubQuakeBlock
     nop
    lui $a0, %hi(club_quake_targets)
    lw $a0, %lo(club_quake_targets)($a0)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x47
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_club1 801B1298 AwaitClubQuakeCard
# WHAT IT DOES: A task that starts the attack when the card has reached the target.
# HOW: Waits until frame 90.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.AwaitClubQuakeCard, "ax", @progbits
.globl AwaitClubQuakeCard
AwaitClubQuakeCard:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B1308
     addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x5A
    bne $v1, $v0, .L801B12F8
     nop
    lui $a0, %hi(club_quake_target)
    lw $a0, %lo(club_quake_target)($a0)
    lui $a1, %hi(club_quake_attacker)
    lw $a1, %lo(club_quake_attacker)($a1)
    jal PlayClubQuakeBlock
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B12F8:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B1308:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_club1 801B131C BeginClubQuake
# WHAT IT DOES: Starts the card and the attack that follows it.
# HOW: Runs as a task for one frame. Both tasks it starts get the target's place.
# Entry: nothing. Exit: this task ends.
.section .text.BeginClubQuake, "ax", @progbits
.globl BeginClubQuake
BeginClubQuake:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(club_quake_target)
    lw $a0, %lo(club_quake_target)($a0)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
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
    lui $a0, %hi(RunClubQuakeCard)
    addiu $a0, $a0, %lo(RunClubQuakeCard)
    jal StartEffectTask
     nop
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $a2, $v0, $s0
    lwl $v0, 0x13($sp)
    lwr $v0, 0x10($sp)
    lwl $v1, 0x17($sp)
    lwr $v1, 0x14($sp)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    jal NoteClubQuakePlaces
     nop
    lui $a0, %hi(AwaitClubQuakeCard)
    addiu $a0, $a0, %lo(AwaitClubQuakeCard)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s0
    lwl $v0, 0x13($sp)
    lwr $v0, 0x10($sp)
    lwl $v1, 0x17($sp)
    lwr $v1, 0x14($sp)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_club1 801B1418 StartClubQuake
# WHAT IT DOES: Gets the attack with a card ready.
# HOW: Starts the task of the packet buffer, loads the textures and takes the first of the targets. The rest begins with the next frame.
# Entry: the targets as bits, the attacker's number. Exit: the globals of the attack are set.
.section .text.StartClubQuake, "ax", @progbits
.globl StartClubQuake
StartClubQuake:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(ClubQuakePacketBufferTask)
    addiu $a0, $a0, %lo(ClubQuakePacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(club_quake_textures)
    addiu $a0, $a0, %lo(club_quake_textures)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(club_quake_packet_task)
    sw $v0, %lo(club_quake_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $v1, $zero, $zero
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    lui $at, %hi(club_quake_targets)
    sw $s0, %lo(club_quake_targets)($at)
    srav $v0, $s0, $v1
.L801B1484:
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B14A4
     nop
    addiu $a0, $a0, 0x1
    bne $a0, $a1, .L801B14A4
     nop
    lui $at, %hi(club_quake_target)
    sw $v1, %lo(club_quake_target)($at)
.L801B14A4:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B1484
     srav $v0, $s0, $v1
    lui $at, %hi(club_quake_attacker)
    sw $s1, %lo(club_quake_attacker)($at)
    lui $a0, %hi(BeginClubQuake)
    addiu $a0, $a0, %lo(BeginClubQuake)
    jal StartEffectTask
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
