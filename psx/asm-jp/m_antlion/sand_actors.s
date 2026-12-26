# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_antlion 801B30C4 PlaceWhirlsandActor
# WHAT IT DOES: Puts an actor on the sand and draws its shadow there.
# HOW: The shadow is drawn here because the battle's own would lie on the flat ground. It is left out when the actor had none before.
# Entry: the actor, its task. Exit: the battle's packet pointer moves on.
.section .text.PlaceWhirlsandActor, "ax", @progbits
.globl PlaceWhirlsandActor
PlaceWhirlsandActor:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $ra, 0x18($sp)
    jal GetWhirlsandDepth
     addiu $a0, $s0, 0x168
    lhu $v1, 0x6($s1)
    nop
    addu $v1, $v1, $v0
    sh $v1, 0x16A($s0)
    lhu $v0, 0x14($s1)
    nop
    andi $v0, $v0, 0x10
    bne $v0, $zero, .L801B3244
     nop
    lui $a0, %hi(whirlsand_shadow_work)
    lw $a0, %lo(whirlsand_shadow_work)($a0)
    nop
    addiu $a1, $a0, 0x18
    sh $zero, 0x4($a0)
    sh $zero, 0x2($a0)
    jal RotMatrixYXZ
     sh $zero, 0x0($a0)
    lh $v1, 0xC($s0)
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L801B3158
     nop
    lh $v0, 0x6($s1)
    lui $v1, %hi(whirlsand_shadow_work)
    lw $v1, %lo(whirlsand_shadow_work)($v1)
    subu $v0, $zero, $v0
    sw $v0, 0x30($v1)
    sw $v0, 0x2C($v1)
    j .L801B3190
     sw $zero, 0x34($v1)
.L801B3158:
    lui $a0, %hi(whirlsand_shadow_work)
    lw $a0, %lo(whirlsand_shadow_work)($a0)
    lh $v0, 0x19C($s0)
    nop
    sw $v0, 0x2C($a0)
    lh $v0, 0x6($s1)
    nop
    subu $v0, $zero, $v0
    sw $v0, 0x30($a0)
    lh $v0, 0x1A0($s0)
    lh $v1, 0xC($s0)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x34($a0)
.L801B3190:
    lui $v0, %hi(whirlsand_shadow_work)
    lw $v0, %lo(whirlsand_shadow_work)($v0)
    lhu $v1, 0x8($s0)
    addiu $a0, $v0, 0x18
    sw $v1, 0x8($v0)
    sw $zero, 0xC($v0)
    lhu $v1, 0xA($s0)
    addiu $a1, $v0, 0x8
    jal ScaleMatrix
     sw $v1, 0x10($v0)
    lui $a1, %hi(whirlsand_shadow_work)
    lw $a1, %lo(whirlsand_shadow_work)($a1)
    addiu $a0, $s0, 0x140
    addiu $a1, $a1, 0x18
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(whirlsand_shadow_work)
    lw $a0, %lo(whirlsand_shadow_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(whirlsand_shadow_work)
    lw $a0, %lo(whirlsand_shadow_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    ori $a1, $zero, 0x20
    jal ChangeTexturePage
     addiu $a0, $a0, 0x406C
    lui $a0, %hi(whirlsand_shadow_request)
    addiu $a0, $a0, %lo(whirlsand_shadow_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x406C
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    ori $a1, $zero, 0x40
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal ChangeTexturePage
     addiu $a0, $a0, 0x406C
.L801B3244:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_antlion 801B325C RunWhirlsandBystander
# WHAT IT DOES: Keeps an actor that is no target on the sand for as long as the pit is there.
# HOW: Hides the battle's own shadow. The last frame puts the actor's height and its display flags back.
# Entry: nothing; the running task holds the actor. Exit: nothing.
.section .text.RunWhirlsandBystander, "ax", @progbits
.globl RunWhirlsandBystander
RunWhirlsandBystander:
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
    lh $a0, 0x0($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(battleModels)
    addiu $v1, $v1, %lo(battleModels)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    nop
    bne $a0, $zero, .L801B3370
     addu $s0, $v0, $v1
    lh $s1, 0x2($s2)
    nop
    bne $s1, $zero, .L801B3318
     slti $v0, $s1, 0x78
    lwl $v0, 0x16B($s0)
    lwr $v0, 0x168($s0)
    lwl $v1, 0x16F($s0)
    lwr $v1, 0x16C($s0)
    swl $v0, 0x7($s2)
    swr $v0, 0x4($s2)
    swl $v1, 0xB($s2)
    swr $v1, 0x8($s2)
    lbu $v0, 0x25($s0)
    nop
    sh $v0, 0x14($s2)
    lbu $v0, 0x25($s0)
    nop
    ori $v0, $v0, 0x10
    j .L801B3360
     sb $v0, 0x25($s0)
.L801B3318:
    bne $v0, $zero, .L801B332C
     addu $a0, $s0, $zero
    addiu $v0, $zero, -0x1
    j .L801B3370
     sh $v0, 0x0($s2)
.L801B332C:
    jal PlaceWhirlsandActor
     addu $a1, $s2, $zero
    ori $v0, $zero, 0x77
    bne $s1, $v0, .L801B3360
     nop
    lhu $v0, 0x6($s2)
    lbu $v1, 0x25($s0)
    sh $v0, 0x16A($s0)
    lbu $v0, 0x14($s2)
    andi $v1, $v1, 0xEB
    andi $v0, $v0, 0x14
    or $v1, $v1, $v0
    sb $v1, 0x25($s0)
.L801B3360:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B3370:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_antlion 801B338C RunWhirlsandVictim
# WHAT IT DOES: Draws a target down to the middle of the pit.
# HOW: From frame 15 on the target circles round the middle, faster and faster, and comes nearer to it for 60 frames; the first of them shows the
#      hit. Then the target and its weapon fade away in 15 frames. At the end its place and its turn are put back and it is halted.
# Entry: nothing; the running task holds the target. Exit: nothing.
.section .text.RunWhirlsandVictim, "ax", @progbits
.globl RunWhirlsandVictim
RunWhirlsandVictim:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $a0, 0x0($s3)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(battleModels)
    addiu $v1, $v1, %lo(battleModels)
    addu $s1, $v0, $v1
    sll $a0, $a0, 6
    lui $v0, %hi(actor_weapons)
    addiu $v0, $v0, %lo(actor_weapons)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    nop
    bne $v1, $zero, .L801B36E4
     addu $s4, $a0, $v0
    lh $s2, 0x2($s3)
    nop
    bne $s2, $zero, .L801B3480
     addu $s0, $s2, $zero
    lwl $v0, 0x16B($s1)
    lwr $v0, 0x168($s1)
    lwl $v1, 0x16F($s1)
    lwr $v1, 0x16C($s1)
    swl $v0, 0x7($s3)
    swr $v0, 0x4($s3)
    swl $v1, 0xB($s3)
    swr $v1, 0x8($s3)
    lwl $v0, 0x163($s1)
    lwr $v0, 0x160($s1)
    lwl $v1, 0x167($s1)
    lwr $v1, 0x164($s1)
    swl $v0, 0xF($s3)
    swr $v0, 0xC($s3)
    swl $v1, 0x13($s3)
    swr $v1, 0x10($s3)
    lbu $v0, 0x25($s1)
    nop
    sh $v0, 0x14($s3)
    lbu $v0, 0x25($s1)
    nop
    ori $v0, $v0, 0x10
    j .L801B36D4
     sb $v0, 0x25($s1)
.L801B3480:
    slti $v0, $s0, 0x5A
    beq $v0, $zero, .L801B3678
     addu $a0, $s1, $zero
    jal PlaceWhirlsandActor
     addu $a1, $s3, $zero
    slti $v0, $s0, 0xF
    bne $v0, $zero, .L801B36D4
     addiu $s0, $s0, -0xF
    slti $v0, $s0, 0x3C
    beq $v0, $zero, .L801B35B8
     nop
    bne $s0, $zero, .L801B34C4
     lui $v0, 0x8888
    lh $a0, 0x0($s3)
    jal ShowTargetHit
     nop
    lui $v0, 0x8888
.L801B34C4:
    ori $v0, $v0, 0x8889
    sll $v1, $s0, 12
    mult $v1, $v0
    addiu $a1, $zero, -0x2FF
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 5
    sra $v1, $v1, 31
    subu $s0, $v0, $v1
    jal EaseWhirlsandShare
     addu $a0, $s0, $zero
    lui $a3, %hi(D_801E404E)
    addiu $a3, $a3, %lo(D_801E404E)
    addiu $a0, $a3, -0x2
    sll $v1, $s0, 8
    sra $v1, $v1, 12
    addu $s0, $v0, $zero
    lui $a1, %hi(whirlsand_victim_work)
    lw $a1, %lo(whirlsand_victim_work)($a1)
    lhu $a2, 0x0($a3)
    addiu $a1, $a1, 0x10
    addu $a2, $a2, $v1
    jal RotMatrix
     sh $a2, 0x0($a3)
    ori $a0, $zero, 0x1000
    lh $v0, 0x4($s3)
    subu $a0, $a0, $s0
    mult $v0, $a0
    lui $a1, %hi(whirlsand_victim_work)
    lw $a1, %lo(whirlsand_victim_work)($a1)
    lui $s0, %hi(D_801E3F28)
    addiu $s0, $s0, %lo(D_801E3F28)
    sh $zero, 0x2($a1)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x0($a1)
    lh $v0, 0x8($s3)
    lw $v1, 0x0($s0)
    nop
    subu $v0, $v0, $v1
    mult $v0, $a0
    addiu $a2, $a1, 0x8
    addiu $a0, $a1, 0x10
    mflo $v0
    sra $v0, $v0, 12
    jal ApplyMatrixSV
     sh $v0, 0x4($a1)
    lui $v1, %hi(whirlsand_victim_work)
    lw $v1, %lo(whirlsand_victim_work)($v1)
    nop
    lhu $v0, 0x8($v1)
    nop
    sh $v0, 0x168($s1)
    lhu $v1, 0xC($v1)
    lhu $v0, 0x162($s1)
    lhu $a0, 0x0($s0)
    addiu $v0, $v0, 0x100
    addu $v1, $v1, $a0
    sh $v0, 0x162($s1)
    j .L801B36D4
     sh $v1, 0x16C($s1)
.L801B35B8:
    addiu $s0, $s2, -0x4B
    slti $v0, $s0, 0xF
    beq $v0, $zero, .L801B36D4
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $s0, 12
    mult $v1, $v0
    lh $a0, 0x10($s1)
    addu $a1, $zero, $zero
    sb $zero, 0x2A($s1)
    sb $zero, 0x29($s1)
    sb $zero, 0x28($s1)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $s0, $v0, $v1
    blez $a0, .L801B362C
     sh $s0, 0x14($s1)
    addu $v0, $s1, $a1
.L801B3608:
    lbu $v1, 0x3F($v0)
    nop
    ori $v1, $v1, 0x8
    sb $v1, 0x3F($v0)
    lh $v0, 0x10($s1)
    addiu $a1, $a1, 0x1
    slt $v0, $a1, $v0
    bne $v0, $zero, .L801B3608
     addu $v0, $s1, $a1
.L801B362C:
    lh $v0, 0x3C($s4)
    nop
    blez $v0, .L801B3664
     addu $a1, $zero, $zero
    addu $v0, $s4, $a1
.L801B3640:
    lbu $v1, 0x3E($v0)
    nop
    ori $v1, $v1, 0x8
    sb $v1, 0x3E($v0)
    lh $v0, 0x3C($s4)
    addiu $a1, $a1, 0x1
    slt $v0, $a1, $v0
    bne $v0, $zero, .L801B3640
     addu $v0, $s4, $a1
.L801B3664:
    lhu $v0, 0x162($s1)
    nop
    addiu $v0, $v0, 0x100
    j .L801B36D4
     sh $v0, 0x162($s1)
.L801B3678:
    lwl $v0, 0x7($s3)
    lwr $v0, 0x4($s3)
    lwl $v1, 0xB($s3)
    lwr $v1, 0x8($s3)
    swl $v0, 0x16B($s1)
    swr $v0, 0x168($s1)
    swl $v1, 0x16F($s1)
    swr $v1, 0x16C($s1)
    lwl $v0, 0xF($s3)
    lwr $v0, 0xC($s3)
    lwl $v1, 0x13($s3)
    lwr $v1, 0x10($s3)
    swl $v0, 0x163($s1)
    swr $v0, 0x160($s1)
    swl $v1, 0x167($s1)
    swr $v1, 0x164($s1)
    lbu $v0, 0x25($s1)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x25($s1)
    addiu $v0, $zero, -0x1
    j .L801B36E4
     sh $v0, 0x0($s3)
.L801B36D4:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B36E4:
    lw $ra, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_antlion 801B3B24 StartWhirlsandActor
# WHAT IT DOES: Starts the task of one actor.
# HOW: Actors that are absent, hidden or halted get none. The others get the one for targets or the one for bystanders.
# Entry: the actor's number. Exit: nothing.
.section .text.StartWhirlsandActor, "ax", @progbits
.globl StartWhirlsandActor
StartWhirlsandActor:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $s0
    sll $v1, $v1, 2
    sw $ra, 0x14($sp)
    lui $at, %hi(D_80151D05)
    addu $at, $at, $v1
    lbu $v1, %lo(D_80151D05)($at)
    nop
    andi $v0, $v1, 0x80
    beq $v0, $zero, .L801B3BC4
     andi $v0, $v1, 0x4
    bne $v0, $zero, .L801B3BC4
     andi $v0, $v1, 0x2
    bne $v0, $zero, .L801B3BC4
     nop
    lui $v0, %hi(whirlsand_targets)
    lh $v0, %lo(whirlsand_targets)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    lui $a0, %hi(RunWhirlsandBystander)
    addiu $a0, $a0, %lo(RunWhirlsandBystander)
    beq $v0, $zero, .L801B3BA8
     nop
    lui $a0, %hi(RunWhirlsandVictim)
    addiu $a0, $a0, %lo(RunWhirlsandVictim)
.L801B3BA8:
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    sh $s0, 0x0($v0)
.L801B3BC4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
