# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_brizara 801B0000 DrawIce2Gathering
# WHAT IT DOES: Draws a crystal that turns and gets smaller until it is gone.
# HOW: It gets smaller by the same amount in each frame. Its fade goes from 0 to 128 in the first five frames and stays there. Ends at 15.
# Entry: nothing; the running task holds place and turn. Exit: the packet pointer moves on.
.section .text.DrawIce2Gathering, "ax", @progbits
.globl DrawIce2Gathering
DrawIce2Gathering:
    addiu $sp, $sp, -0x20
    lui $a0, 0x8888
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    ori $a0, $a0, 0x8889
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 10
    subu $v1, $zero, $v1
    mult $v1, $a0
    lui $s1, 0x1F80
    lui $s2, %hi(D_1F800000)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xC00
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    sw $v0, %lo(D_1F800000)($s2)
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B00C4
     ori $s1, $s1, 0x10
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    lui $at, %hi(D_801B8F82)
    sh $v0, %lo(D_801B8F82)($at)
    j .L801B00F0
     addiu $a0, $s0, 0x8
.L801B00C4:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B00E4
     ori $v0, $zero, 0x80
    lui $at, %hi(D_801B8F82)
    sh $v0, %lo(D_801B8F82)($at)
    j .L801B00F0
     addiu $a0, $s0, 0x8
.L801B00E4:
    addiu $v0, $zero, -0x1
    j .L801B01AC
     sh $v0, 0x0($s0)
.L801B00F0:
    jal RotMatrixYXZ
     addu $a1, $s1, $zero
    addu $a0, $s1, $zero
    jal ScaleMatrix
     addu $a1, $s2, $zero
    lh $v0, 0x10($s0)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x14($s1)
    lh $v0, 0x12($s0)
    addu $a1, $s1, $zero
    sw $v0, 0x18($s1)
    lh $v0, 0x14($s0)
    addu $a2, $s1, $zero
    jal CompMatrix
     sw $v0, 0x1C($s1)
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $a0, %hi(ice2_gathering_request)
    addiu $a0, $a0, %lo(ice2_gathering_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(ice2_next_packet)
    lw $a3, %lo(ice2_next_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(ice2_next_packet)
    sw $v0, %lo(ice2_next_packet)($at)
    bne $v1, $zero, .L801B01AC
     nop
    lhu $v0, 0x2($s0)
    lhu $v1, 0x8($s0)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    lhu $v0, 0xA($s0)
    addiu $v1, $v1, 0x100
    sh $v1, 0x8($s0)
    lhu $v1, 0xC($s0)
    addiu $v0, $v0, 0x80
    addiu $v1, $v1, 0x40
    sh $v0, 0xA($s0)
    sh $v1, 0xC($s0)
.L801B01AC:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_brizara 801B01C8 DrawIce2Crystal
# WHAT IT DOES: Draws a crystal that grows, stands and fades.
# HOW: It grows for five frames and stands for five more and the number in its state. Then its fade goes from 128 to 0 in five frames, and it ends.
# Entry: nothing; the running task holds place, turn and how long it stands. Exit: the packet pointer moves on.
.section .text.DrawIce2Crystal, "ax", @progbits
.globl DrawIce2Crystal
DrawIce2Crystal:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    lui $s0, 0x1F80
    ori $s0, $s0, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B0240
     lui $s2, %hi(D_1F800000)
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 11
    mult $v1, $v0
    ori $v0, $zero, 0x80
    sra $v1, $v1, 31
    lui $at, %hi(D_801B8F92)
    sh $v0, %lo(D_801B8F92)($at)
    mfhi $v0
    sra $v0, $v0, 1
    j .L801B0264
     subu $v0, $v0, $v1
.L801B0240:
    lh $a0, 0x0($s1)
    addiu $v1, $v1, -0x5
    addiu $v0, $a0, 0x5
    slt $v0, $v1, $v0
    beq $v0, $zero, .L801B027C
     ori $v0, $zero, 0x80
    lui $at, %hi(D_801B8F92)
    sh $v0, %lo(D_801B8F92)($at)
    ori $v0, $zero, 0x800
.L801B0264:
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    j .L801B02E8
     sw $v0, %lo(D_1F800000)($s2)
.L801B027C:
    addiu $v0, $v1, -0x5
    subu $v1, $v0, $a0
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B02DC
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    subu $v1, $zero, $v1
    mult $v1, $v0
    ori $v0, $zero, 0x800
    sra $v1, $v1, 31
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    sw $v0, %lo(D_1F800000)($s2)
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x80
    lui $at, %hi(D_801B8F92)
    sh $v0, %lo(D_801B8F92)($at)
    j .L801B02EC
     addiu $a0, $s1, 0x8
.L801B02DC:
    addiu $v0, $zero, -0x1
    j .L801B0388
     sh $v0, 0x0($s1)
.L801B02E8:
    addiu $a0, $s1, 0x8
.L801B02EC:
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    addu $a0, $s0, $zero
    jal ScaleMatrix
     addu $a1, $s2, $zero
    lh $v0, 0x10($s1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x14($s0)
    lh $v0, 0x12($s1)
    addu $a1, $s0, $zero
    sw $v0, 0x18($s0)
    lh $v0, 0x14($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x1C($s0)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(ice2_crystal_request)
    addiu $a0, $a0, %lo(ice2_crystal_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(ice2_next_packet)
    lw $a3, %lo(ice2_next_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(ice2_next_packet)
    sw $v0, %lo(ice2_next_packet)($at)
    bne $v1, $zero, .L801B0388
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0388:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_brizara 801B03A4 RunIce2
# WHAT IT DOES: Runs the spell at one target.
# HOW: Three crystals with different turns begin to get smaller at frame 0. At 15, 17 and 19 three others come with the same turns, all to begin
#      fading at about the same time. The battle is told of the hit at 25, where the task ends.
# Entry: nothing; the running task holds the target and its place. Exit: nothing.
.section .text.RunIce2, "ax", @progbits
.globl RunIce2
RunIce2:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0614
     addu $s2, $v0, $s3
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B04B4
     nop
    lui $s0, %hi(DrawIce2Gathering)
    addiu $s0, $s0, %lo(DrawIce2Gathering)
    jal StartEffectTask
     addu $a0, $s0, $zero
    sll $v0, $v0, 5
    addu $a2, $v0, $s3
    lwl $v0, 0x13($s2)
    lwr $v0, 0x10($s2)
    lwl $v1, 0x17($s2)
    lwr $v1, 0x14($s2)
    swl $v0, 0x13($a2)
    swr $v0, 0x10($a2)
    swl $v1, 0x17($a2)
    swr $v1, 0x14($a2)
    addu $a0, $s0, $zero
    sh $zero, 0xC($a2)
    sh $zero, 0xA($a2)
    jal StartEffectTask
     sh $zero, 0x8($a2)
    sll $v0, $v0, 5
    addu $a2, $v0, $s3
    lwl $v0, 0x13($s2)
    lwr $v0, 0x10($s2)
    lwl $v1, 0x17($s2)
    lwr $v1, 0x14($s2)
    swl $v0, 0x13($a2)
    swr $v0, 0x10($a2)
    swl $v1, 0x17($a2)
    swr $v1, 0x14($a2)
    addu $a0, $s0, $zero
    ori $s1, $zero, 0x200
    addiu $s0, $zero, -0x200
    sh $s1, 0xA($a2)
    sh $s1, 0x8($a2)
    jal StartEffectTask
     sh $s0, 0xC($a2)
    sll $v0, $v0, 5
    addu $a2, $v0, $s3
    lwl $v0, 0x13($s2)
    lwr $v0, 0x10($s2)
    lwl $v1, 0x17($s2)
    lwr $v1, 0x14($s2)
    swl $v0, 0x13($a2)
    swr $v0, 0x10($a2)
    swl $v1, 0x17($a2)
    swr $v1, 0x14($a2)
    sh $s0, 0xA($a2)
    sh $s0, 0x8($a2)
    sh $s1, 0xC($a2)
.L801B04B4:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0xF
    bne $v1, $v0, .L801B0518
     ori $v0, $zero, 0x11
    lui $a0, %hi(DrawIce2Crystal)
    addiu $a0, $a0, %lo(DrawIce2Crystal)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s3
    ori $v0, $zero, 0x4
    sh $v0, 0x0($a2)
    lwl $v0, 0x13($s2)
    lwr $v0, 0x10($s2)
    lwl $v1, 0x17($s2)
    lwr $v1, 0x14($s2)
    swl $v0, 0x13($a2)
    swr $v0, 0x10($a2)
    swl $v1, 0x17($a2)
    swr $v1, 0x14($a2)
    sh $zero, 0xC($a2)
    sh $zero, 0xA($a2)
    sh $zero, 0x8($a2)
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x11
.L801B0518:
    bne $v1, $v0, .L801B0574
     nop
    lui $a0, %hi(DrawIce2Crystal)
    addiu $a0, $a0, %lo(DrawIce2Crystal)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s3
    ori $v0, $zero, 0x2
    sh $v0, 0x0($a2)
    lwl $v0, 0x13($s2)
    lwr $v0, 0x10($s2)
    lwl $v1, 0x17($s2)
    lwr $v1, 0x14($s2)
    swl $v0, 0x13($a2)
    swr $v0, 0x10($a2)
    swl $v1, 0x17($a2)
    swr $v1, 0x14($a2)
    ori $v0, $zero, 0x200
    sh $v0, 0xA($a2)
    sh $v0, 0x8($a2)
    addiu $v0, $zero, -0x200
    sh $v0, 0xC($a2)
.L801B0574:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x13
    bne $v1, $v0, .L801B05D4
     nop
    lui $a0, %hi(DrawIce2Crystal)
    addiu $a0, $a0, %lo(DrawIce2Crystal)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s3
    sh $zero, 0x0($a2)
    lwl $v0, 0x13($s2)
    lwr $v0, 0x10($s2)
    lwl $v1, 0x17($s2)
    lwr $v1, 0x14($s2)
    swl $v0, 0x13($a2)
    swr $v0, 0x10($a2)
    swl $v1, 0x17($a2)
    swr $v1, 0x14($a2)
    addiu $v0, $zero, -0x200
    sh $v0, 0xA($a2)
    sh $v0, 0x8($a2)
    ori $v0, $zero, 0x200
    sh $v0, 0xC($a2)
.L801B05D4:
    lh $s0, 0x2($s2)
    ori $v0, $zero, 0x19
    bne $s0, $v0, .L801B0604
     nop
    lh $a0, 0x4($s2)
    jal ShowTargetHit
     nop
    lh $v0, 0x2($s2)
    nop
    bne $v0, $s0, .L801B0604
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0604:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B0614:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_brizara 801B0634 StartIce2OnTarget
# WHAT IT DOES: Starts the spell at one target, for the battle's round over the targets.
# HOW: The task gets the target's number and the middle of its body.
# Entry: the target's number. Exit: nothing.
.section .text.StartIce2OnTarget, "ax", @progbits
.globl StartIce2OnTarget
StartIce2OnTarget:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(RunIce2)
    addiu $a0, $a0, %lo(RunIce2)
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
    sh $a0, 0x4($v0)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $v0, 0x10
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_brizara 801B0714 StartIce2Effect
# WHAT IT DOES: Starts the spell.
# HOW: Loads the textures, starts the task that gives out the packet buffers, has the battle start the spell at every target, all at once, and plays
#      its sound from the targets' side of the picture. The battle calls it.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartIce2Effect, "ax", @progbits
.globl StartIce2Effect
StartIce2Effect:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(ice2_textures)
    addiu $a0, $a0, %lo(ice2_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(SwitchIce2PacketBuffer)
    addiu $a0, $a0, %lo(SwitchIce2PacketBuffer)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartIce2OnTarget)
    addiu $a3, $a3, %lo(StartIce2OnTarget)
    jal ForEachTarget
     addu $a2, $zero, $zero
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1D
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
