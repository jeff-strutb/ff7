# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_knights 801BA964 RunKnight13Flash
# WHAT IT DOES: Runs the light that opens at the king's blow.
# HOW: It grows in all directions for four frames, stays for four, and then gets twelve times as wide in 15. The screen goes
#      white over the last four of these frames and comes back when the light is gone.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.RunKnight13Flash, "ax", @progbits
.globl RunKnight13Flash
RunKnight13Flash:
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
    lh $s0, 0x2($s1)
    nop
    slti $v0, $s0, 0x4
    beq $v0, $zero, .L801BA9B4
     sll $v0, $s0, 12
    bgez $v0, .L801BA9AC
     nop
    addiu $v0, $v0, 0x3
.L801BA9AC:
    j .L801BA9C4
     srl $v0, $v0, 5
.L801BA9B4:
    addiu $s0, $s0, -0x4
    slti $v0, $s0, 0x4
    beq $v0, $zero, .L801BA9E4
     ori $v0, $zero, 0x200
.L801BA9C4:
    lui $at, %hi(D_801ECD94)
    sh $v0, %lo(D_801ECD94)($at)
    lui $at, %hi(D_801ECD8C)
    sh $v0, %lo(D_801ECD8C)($at)
    lui $at, %hi(king_light_matrix)
    sh $v0, %lo(king_light_matrix)($at)
    j .L801BAA80
     nop
.L801BA9E4:
    addiu $s0, $s0, -0x4
    slti $v0, $s0, 0xF
    bne $v0, $zero, .L801BAA08
     lui $v1, 0x8888
    jal FadeScreenFromWhite
     ori $a0, $zero, 0x5
    addiu $v0, $zero, -0x1
    j .L801BAAE4
     sh $v0, 0x0($s1)
.L801BAA08:
    ori $v1, $v1, 0x8889
    sll $v0, $s0, 12
    mult $v0, $v1
    ori $a1, $zero, 0x3FF
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 3
    sra $v0, $v0, 31
    jal EaseKnightsShare
     subu $a0, $a0, $v0
    addu $v1, $v0, $zero
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 9
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x200
    lui $at, %hi(king_light_matrix)
    sh $v0, %lo(king_light_matrix)($at)
    ori $v0, $zero, 0x200
    lui $at, %hi(D_801ECD94)
    sh $v0, %lo(D_801ECD94)($at)
    lui $at, %hi(D_801ECD8C)
    sh $v0, %lo(D_801ECD8C)($at)
    ori $v0, $zero, 0xB
    bne $s0, $v0, .L801BAA80
     nop
    jal FadeScreenToWhite
     ori $a0, $zero, 0x4
.L801BAA80:
    lui $s0, %hi(king_light_matrix)
    addiu $s0, $s0, %lo(king_light_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(king_light_request)
    addiu $a0, $a0, %lo(king_light_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4084
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801BAAE4
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801BAAE4:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801BAAFC ShowKnight13Hit
# WHAT IT DOES: Starts the model that swells up where the last knight hits a target.
# HOW: The model appears at the target's middle.
# Entry: the actor. Exit: nothing.
.section .text.ShowKnight13Hit, "ax", @progbits
.globl ShowKnight13Hit
ShowKnight13Hit:
    addiu $sp, $sp, -0x20
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    sw $ra, 0x18($sp)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetKnightsTargetPartPlace
     addiu $a2, $sp, 0x10
    lui $a0, %hi(king_hit_model)
    addiu $a0, $a0, %lo(king_hit_model)
    jal StartKnightHitModel
     addiu $a1, $sp, 0x10
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801BAB58 RunKnight13Glints
# WHAT IT DOES: Runs the two lights that shine up before the king's blow.
# HOW: Both are the same model at two places. They grow for five frames, then get wide and flat in twenty.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.RunKnight13Glints, "ax", @progbits
.globl RunKnight13Glints
RunKnight13Glints:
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
    lh $a0, 0x2($s1)
    nop
    slti $v0, $a0, 0x5
    beq $v0, $zero, .L801BABDC
     lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    sll $v0, $a0, 12
    mult $v0, $v1
    ori $a1, $zero, 0x1F0
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 1
    jal EaseKnightsShare
     subu $a0, $a0, $v0
    srl $v0, $v0, 2
    lui $at, %hi(D_801ECDF4)
    sh $v0, %lo(D_801ECDF4)($at)
    lui $at, %hi(D_801ECDEC)
    sh $v0, %lo(D_801ECDEC)($at)
    lui $at, %hi(king_glint_size)
    sh $v0, %lo(king_glint_size)($at)
    j .L801BAC68
     nop
.L801BABDC:
    addiu $a0, $a0, -0x5
    slti $v0, $a0, 0x14
    beq $v0, $zero, .L801BAC5C
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $a0, 12
    mult $v1, $v0
    addiu $a1, $zero, -0x1F0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $s0, $v0, $v1
    jal EaseKnightsShare
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 10
    sra $v1, $v1, 12
    addiu $v1, $v1, 0x400
    lui $at, %hi(king_glint_size)
    sh $v1, %lo(king_glint_size)($at)
    jal EaseKnightsShare
     ori $a1, $zero, 0x4FF
    sll $v0, $v0, 10
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x400
    lui $at, %hi(D_801ECDEC)
    sh $v0, %lo(D_801ECDEC)($at)
    j .L801BAC68
     nop
.L801BAC5C:
    addiu $v0, $zero, -0x1
    j .L801BAD60
     sh $v0, 0x0($s1)
.L801BAC68:
    lui $s0, %hi(knights_view)
    addiu $s0, $s0, %lo(knights_view)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a2, %hi(king_glint_work)
    lw $a2, %lo(king_glint_work)($a2)
    lui $a0, %hi(king_glint_place_a)
    addiu $a0, $a0, %lo(king_glint_place_a)
    addiu $a1, $a2, 0x14
    jal RotTrans
     addiu $a2, $a2, 0x40
    lui $a2, %hi(king_glint_work)
    lw $a2, %lo(king_glint_work)($a2)
    lui $a0, %hi(king_glint_place_b)
    addiu $a0, $a0, %lo(king_glint_place_b)
    addiu $a1, $a2, 0x34
    jal RotTrans
     addiu $a2, $a2, 0x40
    lui $a0, %hi(king_glint_size)
    addiu $a0, $a0, %lo(king_glint_size)
    jal SetRotMatrix
     nop
    lui $a0, %hi(king_glint_work)
    lw $a0, %lo(king_glint_work)($a0)
    jal SetTransMatrix
     nop
    lui $s0, %hi(king_glint_request)
    addiu $s0, $s0, %lo(king_glint_request)
    addu $a0, $s0, $zero
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4084
    lui $a0, %hi(king_glint_work)
    lw $a0, %lo(king_glint_work)($a0)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal SetTransMatrix
     addiu $a0, $a0, 0x20
    addu $a0, $s0, $zero
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4084
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801BAD60
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801BAD60:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801BAD78 RunKnight13
# WHAT IT DOES: Moves the king: he rises out of the depth, stands, and strikes once.
# HOW: For 48 frames he comes up by 12000, grows and gets his colours. For 18 his motion stands still while the two lights shine.
#      The blow's light starts in frame 110 and the hit falls in frame 112.
# Entry: nothing; the running task holds the knight. Exit: the knight's place, turn, size and bones.
.section .text.RunKnight13, "ax", @progbits
.globl RunKnight13
RunKnight13:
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
    lh $v0, 0x2($s1)
    lw $s0, 0x14($s1)
    beq $v0, $zero, .L801BADC0
     addu $a0, $s0, $zero
    jal DrawKnight
     addu $a0, $s0, $zero
    j .L801BADD0
     nop
.L801BADC0:
    lui $a2, %hi(king_trail)
    addiu $a2, $a2, %lo(king_trail)
    jal StartKnightTrail
     ori $a1, $zero, 0x78
.L801BADD0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801BAF68
     nop
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x6E
    bne $v1, $v0, .L801BAE0C
     ori $v0, $zero, 0x70
    lui $a0, %hi(RunKnight13Flash)
    addiu $a0, $a0, %lo(RunKnight13Flash)
    jal StartEffectTask
     nop
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x70
.L801BAE0C:
    bne $v1, $v0, .L801BAE3C
     addu $a1, $zero, $zero
    lui $a0, %hi(knights_targets)
    lh $a0, %lo(knights_targets)($a0)
    lui $a3, %hi(ShowKnight13Hit)
    addiu $a3, $a3, %lo(ShowKnight13Hit)
    jal ForEachTarget
     addu $a2, $zero, $zero
    jal StartKnightSparks
     addu $a0, $s0, $zero
    jal ShowKnightDamage
     nop
.L801BAE3C:
    lh $a0, 0x2($s1)
    nop
    slti $v0, $a0, 0x30
    beq $v0, $zero, .L801BAED0
     nop
    bne $a0, $zero, .L801BAE6C
     lui $v1, 0x2AAA
    addiu $v0, $zero, -0x1388
    sh $v0, 0x30($s0)
    ori $v0, $zero, 0x800
    sh $zero, 0x2C($s0)
    sh $v0, 0x26($s0)
.L801BAE6C:
    ori $v1, $v1, 0xAAAB
    sll $v0, $a0, 12
    mult $v0, $v1
    ori $a1, $zero, 0x180
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 3
    jal EaseKnightsShare
     subu $a0, $a0, $v0
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 5
    subu $v1, $zero, $v1
    sra $v1, $v1, 12
    addiu $v1, $v1, 0x2710
    sh $v1, 0x2E($s0)
    ori $v1, $zero, 0x1000
    subu $v1, $v1, $v0
    sh $v1, 0xBAA($s0)
    j .L801BAF38
     sh $v0, 0xBA6($s0)
.L801BAED0:
    addiu $a0, $a0, -0x30
    slti $v0, $a0, 0x12
    beq $v0, $zero, .L801BAF20
     nop
    bne $a0, $zero, .L801BAF00
     ori $v0, $zero, 0x5
    addiu $v0, $zero, -0x7D0
    sh $v0, 0x2E($s0)
    ori $v0, $zero, 0x1000
    sh $zero, 0xBAA($s0)
    sh $v0, 0xBA6($s0)
    ori $v0, $zero, 0x5
.L801BAF00:
    bne $a0, $v0, .L801BAF38
     nop
    lui $a0, %hi(RunKnight13Glints)
    addiu $a0, $a0, %lo(RunKnight13Glints)
    jal StartEffectTask
     nop
    j .L801BAF38
     nop
.L801BAF20:
    addiu $a0, $a0, -0x12
    slti $v0, $a0, 0x36
    bne $v0, $zero, .L801BAF38
     addiu $v0, $zero, -0x1
    j .L801BAF68
     sh $v0, 0x0($s1)
.L801BAF38:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x30
    sltiu $v0, $v0, 0x12
    bne $v0, $zero, .L801BAF58
     nop
    jal AdvanceKnight
     addu $a0, $s0, $zero
.L801BAF58:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801BAF68:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
