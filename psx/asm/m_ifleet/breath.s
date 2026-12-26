# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_ifleet 801B2E1C MoveIfrit
# WHAT IT DOES: Moves Ifrit through the summon.
# HOW: He rises for 30 frames, waits for 100, draws back a little for 15, jumps down and forward in three, and then goes past the enemies in 20.
#      His place is worked out in the summon's own space and given to his actor through its matrix.
# Entry: nothing; the running task counts the frames. Exit: the place of the summoned actor.
.section .text.MoveIfrit, "ax", @progbits
.globl MoveIfrit
MoveIfrit:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B3004
     addu $s1, $v0, $v1
    lh $a0, 0x2($s1)
    nop
    slti $v0, $a0, 0x1E
    beq $v0, $zero, .L801B2EA8
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $zero, $v1
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    lui $at, %hi(D_801F0236)
    sh $v0, %lo(D_801F0236)($at)
    j .L801B2F94
     nop
.L801B2EA8:
    addiu $a0, $a0, -0x1E
    slti $v0, $a0, 0x64
    bne $v0, $zero, .L801B2F94
     addiu $a0, $a0, -0x64
    slti $v0, $a0, 0xF
    beq $v0, $zero, .L801B2EF4
     addiu $a0, $a0, -0xF
    lui $v1, %hi(ifrit_place)
    addiu $v1, $v1, %lo(ifrit_place)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x0($v1)
    lui $v0, %hi(D_801F0236)
    lhu $v0, %lo(D_801F0236)($v0)
    lui $v1, %hi(D_801F0238)
    lhu $v1, %lo(D_801F0238)($v1)
    addiu $v0, $v0, -0xA
    j .L801B2F2C
     addiu $v1, $v1, -0x14
.L801B2EF4:
    slti $v0, $a0, 0x3
    beq $v0, $zero, .L801B2F44
     addiu $a0, $a0, -0x3
    lui $v1, %hi(ifrit_place)
    addiu $v1, $v1, %lo(ifrit_place)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x0($v1)
    lui $v0, %hi(D_801F0236)
    lhu $v0, %lo(D_801F0236)($v0)
    lui $v1, %hi(D_801F0238)
    lhu $v1, %lo(D_801F0238)($v1)
    addiu $v0, $v0, 0x3E8
    addiu $v1, $v1, 0x7D0
.L801B2F2C:
    lui $at, %hi(D_801F0236)
    sh $v0, %lo(D_801F0236)($at)
    lui $at, %hi(D_801F0238)
    sh $v1, %lo(D_801F0238)($at)
    j .L801B2F94
     nop
.L801B2F44:
    slti $v0, $a0, 0x14
    bne $v0, $zero, .L801B2F5C
     ori $v0, $zero, 0x1F4
    addiu $v0, $zero, -0x1
    j .L801B3004
     sh $v0, 0x0($s1)
.L801B2F5C:
    lui $at, %hi(D_801F0236)
    sh $v0, %lo(D_801F0236)($at)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    subu $v0, $v0, $a0
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addiu $v0, $v0, -0x1388
    lui $at, %hi(ifrit_place)
    sh $zero, %lo(ifrit_place)($at)
    lui $at, %hi(D_801F0238)
    sh $v0, %lo(D_801F0238)($at)
.L801B2F94:
    lui $s0, %hi(ifrit_summon_matrix)
    addiu $s0, $s0, %lo(ifrit_summon_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a1, %hi(ifrit_place_work)
    lw $a1, %lo(ifrit_place_work)($a1)
    lui $a0, %hi(ifrit_place)
    addiu $a0, $a0, %lo(ifrit_place)
    jal RotTrans
     addiu $a2, $a1, 0x10
    lui $v1, %hi(ifrit_place_work)
    lw $v1, %lo(ifrit_place_work)($v1)
    nop
    lhu $v0, 0x0($v1)
    lui $at, %hi(battle_creature_place)
    sh $v0, %lo(battle_creature_place)($at)
    lhu $v0, 0x4($v1)
    lui $at, %hi(D_80153D22)
    sh $v0, %lo(D_80153D22)($at)
    lhu $v0, 0x8($v1)
    lui $at, %hi(D_80153D24)
    sh $v0, %lo(D_80153D24)($at)
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B3004:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_ifleet 801B301C RunIfritGatheringFire
# WHAT IT DOES: Draws the fire that gathers round Ifrit before his rush.
# HOW: It flickers: every other frame starts from half black. In 15 frames it comes near black, whatever it started from, and in the last three it is
#      drawn plain. It moves as he does, turns faster and faster and gets longer.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.RunIfritGatheringFire, "ax", @progbits
.globl RunIfritGatheringFire
RunIfritGatheringFire:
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
    lhu $v1, 0x2($s2)
    nop
    andi $v0, $v1, 0x1
    sltiu $v0, $v0, 0x1
    sll $s1, $v0, 11
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v0, $v1, 0xF
    beq $v0, $zero, .L801B30DC
     addiu $v0, $s1, -0x1000
    mult $v0, $v1
    mflo $v1
    lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    nop
    bne $v1, $zero, .L801B3144
     addiu $s1, $v0, 0x1000
    lui $v1, %hi(D_801F027C)
    addiu $v1, $v1, %lo(D_801F027C)
    lw $v0, 0x0($v1)
    nop
    sw $v0, 0x0($v1)
    lui $v0, %hi(D_801F0280)
    lw $v0, %lo(D_801F0280)($v0)
    lui $v1, %hi(D_801F0284)
    lw $v1, %lo(D_801F0284)($v1)
    addiu $v0, $v0, -0xA
    j .L801B3134
     addiu $v1, $v1, -0x14
.L801B30DC:
    addiu $v1, $v1, -0xF
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L801B30F4
     addiu $v0, $zero, -0x1
    j .L801B3284
     sh $v0, 0x0($s2)
.L801B30F4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3144
     addu $s1, $zero, $zero
    lui $v1, %hi(D_801F027C)
    addiu $v1, $v1, %lo(D_801F027C)
    lw $v0, 0x0($v1)
    nop
    sw $v0, 0x0($v1)
    lui $v0, %hi(D_801F0280)
    lw $v0, %lo(D_801F0280)($v0)
    lui $v1, %hi(D_801F0284)
    lw $v1, %lo(D_801F0284)($v1)
    addiu $v0, $v0, 0x3E8
    addiu $v1, $v1, 0x7D0
.L801B3134:
    lui $at, %hi(D_801F0280)
    sw $v0, %lo(D_801F0280)($at)
    lui $at, %hi(D_801F0284)
    sw $v1, %lo(D_801F0284)($at)
.L801B3144:
    lui $a0, %hi(ifrit_gathering_fire_turn)
    addiu $a0, $a0, %lo(ifrit_gathering_fire_turn)
    lui $s0, %hi(ifrit_gathering_fire_matrix)
    addiu $s0, $s0, %lo(ifrit_gathering_fire_matrix)
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    lui $a1, %hi(ifrit_gathering_fire_scale)
    addiu $a1, $a1, %lo(ifrit_gathering_fire_scale)
    jal ScaleMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(ifrit_summon_view_matrix)
    addiu $a0, $a0, %lo(ifrit_summon_view_matrix)
    lui $a2, %hi(ifrit_gathering_fire_work)
    lw $a2, %lo(ifrit_gathering_fire_work)($a2)
    jal CompMatrix
     addu $a1, $s0, $zero
    lui $a0, %hi(ifrit_gathering_fire_work)
    lw $a0, %lo(ifrit_gathering_fire_work)($a0)
    jal SetRotMatrix
     nop
    lui $a0, %hi(ifrit_gathering_fire_work)
    lw $a0, %lo(ifrit_gathering_fire_work)($a0)
    jal SetTransMatrix
     nop
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $v0, %hi(D_801F024A)
    addiu $v0, $v0, %lo(D_801F024A)
    addiu $a0, $v0, -0xA
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    ori $a2, $zero, 0xC
    sh $s1, 0x0($v0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B3284
     lui $a1, 0x38E3
    lhu $a0, 0x2($s2)
    ori $a1, $a1, 0x8E39
    addiu $a0, $a0, 0x1
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    mult $v1, $a1
    lui $a1, 0x8888
    sh $a0, 0x2($s2)
    lui $a0, %hi(D_801F0254)
    lhu $a0, %lo(D_801F0254)($a0)
    sra $v1, $v1, 31
    addiu $a0, $a0, 0x10
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    lui $at, %hi(D_801F0254)
    sh $a0, %lo(D_801F0254)($at)
    lh $v0, 0x2($s2)
    ori $a1, $a1, 0x8889
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 8
    mult $v1, $a1
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x100
    lui $at, %hi(D_801F0260)
    sw $v0, %lo(D_801F0260)($at)
.L801B3284:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_ifleet 801B32A0 RunIfritFlameRing
# WHAT IT DOES: Draws one ring of flames round Ifrit.
# HOW: It comes out of the black in 10 frames and goes back in 10. Its width swells to four times by a sine while its height stays.
# Entry: nothing; the running task is the ring. Exit: the packet pointer moves on.
.section .text.RunIfritFlameRing, "ax", @progbits
.globl RunIfritFlameRing
RunIfritFlameRing:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B330C
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    subu $v1, $zero, $v1
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1000
    lui $at, %hi(D_801F0296)
    sh $v0, %lo(D_801F0296)($at)
    j .L801B3354
     lui $v0, 0x6666
.L801B330C:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B3348
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    lui $at, %hi(D_801F0296)
    sh $v0, %lo(D_801F0296)($at)
    j .L801B3354
     lui $v0, 0x6666
.L801B3348:
    addiu $v0, $zero, -0x1
    j .L801B3498
     sh $v0, 0x0($s0)
.L801B3354:
    lh $v1, 0x2($s0)
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    bgez $v0, .L801B3380
     nop
    addiu $v0, $v0, 0x3
.L801B3380:
    jal rsin
     sra $a0, $v0, 2
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 12
    sra $v1, $v1, 12
    lh $v0, 0x14($s0)
    addiu $v1, $v1, 0x1000
    mult $v0, $v1
    lui $a1, %hi(ifrit_ring_work)
    lw $a1, %lo(ifrit_ring_work)($a1)
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x28($a1)
    sw $v0, 0x20($a1)
    lh $v0, 0x14($s0)
    addiu $a0, $s0, 0xC
    jal RotMatrixYXZ
     sw $v0, 0x24($a1)
    lui $a0, %hi(ifrit_ring_work)
    lw $a0, %lo(ifrit_ring_work)($a0)
    lh $v0, 0x4($s0)
    nop
    sw $v0, 0x14($a0)
    lh $v0, 0x6($s0)
    nop
    sw $v0, 0x18($a0)
    lh $v0, 0x8($s0)
    addiu $a1, $a0, 0x20
    jal ScaleMatrix
     sw $v0, 0x1C($a0)
    lui $a1, %hi(ifrit_ring_work)
    lw $a1, %lo(ifrit_ring_work)($a1)
    lui $a0, %hi(ifrit_summon_view_matrix)
    addiu $a0, $a0, %lo(ifrit_summon_view_matrix)
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(ifrit_ring_work)
    lw $a0, %lo(ifrit_ring_work)($a0)
    jal SetRotMatrix
     nop
    lui $a0, %hi(ifrit_ring_work)
    lw $a0, %lo(ifrit_ring_work)($a0)
    jal SetTransMatrix
     nop
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(ifrit_ring_request)
    addiu $a0, $a0, %lo(ifrit_ring_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B3498
     nop
    lhu $v0, 0x2($s0)
    lhu $v1, 0xE($s0)
    addiu $v0, $v0, 0x1
    addiu $v1, $v1, 0x80
    sh $v0, 0x2($s0)
    sh $v1, 0xE($s0)
.L801B3498:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_ifleet 801B34AC RunIfritBreathSpark
# WHAT IT DOES: Draws one flame of Ifrit's breath and moves it on.
# HOW: A sprite of 16 pictures that faces the camera. Its way is told in the summon's own space, where forward and sideways count the other way. It
#      loses a sixteenth of its speed each frame and is pushed forward a little.
# Entry: nothing; the running task is the flame. Exit: the packet pointer moves on.
.section .text.RunIfritBreathSpark, "ax", @progbits
.globl RunIfritBreathSpark
RunIfritBreathSpark:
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
    lh $a1, 0x14($s0)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801F02C8)
    addiu $v1, $v1, %lo(D_801F02C8)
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
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B35E8
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B3554
     addiu $v0, $zero, -0x1
    j .L801B35E8
     sh $v0, 0x0($s0)
.L801B3554:
    lui $a0, %hi(ifrit_summon_matrix)
    addiu $a0, $a0, %lo(ifrit_summon_matrix)
    lui $a2, %hi(ifrit_breath_work)
    lw $a2, %lo(ifrit_breath_work)($a2)
    jal ApplyMatrixSV
     addiu $a1, $s0, 0xC
    lui $a1, %hi(ifrit_breath_work)
    lw $a1, %lo(ifrit_breath_work)($a1)
    lhu $v0, 0x4($s0)
    lhu $v1, 0x0($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x2($a1)
    lh $a0, 0xC($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x6($s0)
    sll $v0, $a0, 4
    subu $v0, $v0, $a0
    lhu $a0, 0x4($a1)
    lh $v1, 0xE($s0)
    sra $v0, $v0, 4
    sh $v0, 0xC($s0)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    lh $v1, 0x10($s0)
    sra $v0, $v0, 4
    sh $v0, 0xE($s0)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sra $v0, $v0, 4
    lhu $v1, 0x8($s0)
    addiu $v0, $v0, 0x5
    sh $v0, 0x10($s0)
    subu $v1, $v1, $a0
    sh $v1, 0x8($s0)
.L801B35E8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
