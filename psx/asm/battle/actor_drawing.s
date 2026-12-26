# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800BA40C QueuePartyModels
# WHAT IT DOES: Draws the party.
# HOW: Members whose script is halted are left out. One that has a weapon gets it after its body.
# Entry: nothing. Exit: nothing.
.section .text.QueuePartyModels, "ax", @progbits
.globl QueuePartyModels
QueuePartyModels:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s1, 0x14($sp)
.L800BA42C:
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $s2
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L800BA498
     nop
    andi $s3, $s0, 0xFF
    jal UpdateActorStatusLook
     addu $a0, $s3, $zero
    sll $v0, $s0, 16
    sra $s1, $v0, 16
    jal DrawBattleActor
     addu $a0, $s1, $zero
    lui $at, %hi(D_8015190B)
    addiu $at, $at, %lo(D_8015190B)
    addu $at, $at, $s2
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L800BA498
     nop
    jal DrawActorWeapon
     addu $a0, $s3, $zero
    jal WeaponDraw
     addu $a0, $s1, $zero
.L800BA498:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800BA42C
     addiu $s2, $s2, 0xB9C
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800BA4C8 QueueEnemyModels
# WHAT IT DOES: Draws the enemies.
# HOW: Only those whose place is in use and whose script is not halted.
# Entry: nothing. Exit: nothing.
.section .text.QueueEnemyModels, "ax", @progbits
.globl QueueEnemyModels
QueueEnemyModels:
    lui $v0, %hi(picture_enemy_count)
    lbu $v0, %lo(picture_enemy_count)($v0)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    ori $s1, $zero, 0x4
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    addiu $v0, $v0, 0x4
    slt $v0, $s1, $v0
    beq $v0, $zero, .L800BA57C
     sw $s0, 0x10($sp)
    ori $s2, $zero, 0x2E70
.L800BA4F8:
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $s2
    lbu $v1, 0x0($at)
    nop
    andi $v0, $v1, 0x80
    beq $v0, $zero, .L800BA560
     andi $v0, $v1, 0x2
    bne $v0, $zero, .L800BA560
     nop
    jal UpdateActorStatusLook
     andi $a0, $s1, 0xFF
    sll $v0, $s1, 16
    sra $s0, $v0, 16
    jal DrawBattleActor
     addu $a0, $s0, $zero
    lui $at, %hi(D_8015190B)
    addiu $at, $at, %lo(D_8015190B)
    addu $at, $at, $s2
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L800BA560
     nop
    jal WeaponDraw
     addu $a0, $s0, $zero
.L800BA560:
    lui $v0, %hi(picture_enemy_count)
    lbu $v0, %lo(picture_enemy_count)($v0)
    addiu $s1, $s1, 0x1
    addiu $v0, $v0, 0x4
    slt $v0, $s1, $v0
    bne $v0, $zero, .L800BA4F8
     addiu $s2, $s2, 0xB9C
.L800BA57C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800BA598 DrawBattleActor
# WHAT IT DOES: Draws a unit with its colour, its size, the shift of its texture and its transparency, and the shadow
#      under it.
# HOW: Turns and scales the root, then every part, joins each part to the one it hangs on and draws it. The shadow is
#      a model of its own that hangs on the root. The root is laid flat on the ground for it and put back
#      afterwards. A unit that cannot be aimed at has a paler shadow.
# Entry: the unit. Exit: the packet pointer moves on.
.section .text.DrawBattleActor, "ax", @progbits
.globl DrawBattleActor
DrawBattleActor:
    addiu $sp, $sp, -0x48
    sw $s6, 0x38($sp)
    lui $s6, 0x1F80
    ori $s6, $s6, 0x220
    sw $s5, 0x34($sp)
    lui $s5, 0x1F80
    ori $s5, $s5, 0x320
    sll $v0, $a0, 16
    sra $a1, $v0, 16
    sll $v0, $a1, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sll $a2, $v0, 2
    sw $ra, 0x40($sp)
    sw $s7, 0x3C($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    lui $at, %hi(D_1F80000C)
    sw $zero, %lo(D_1F80000C)($at)
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800BA6DC
     addu $s7, $a0, $zero
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(D_80151238)
    addiu $at, $at, %lo(D_80151238)
    addu $at, $at, $a2
    lh $a0, 0x0($at)
    lui $at, %hi(D_801518EA)
    addiu $at, $at, %lo(D_801518EA)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    mult $a0, $v0
    lui $at, %hi(D_8015123A)
    addiu $at, $at, %lo(D_8015123A)
    addu $at, $at, $a2
    lh $a0, 0x0($at)
    mflo $a1
    lui $at, %hi(D_801518EA)
    addiu $at, $at, %lo(D_801518EA)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    mult $a0, $v0
    lui $at, %hi(D_8015123C)
    addiu $at, $at, %lo(D_8015123C)
    addu $at, $at, $a2
    lh $a2, 0x0($at)
    mflo $a0
    lui $at, %hi(D_801518EA)
    addiu $at, $at, %lo(D_801518EA)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    mult $a2, $v0
    sra $a1, $a1, 12
    lui $at, %hi(D_1F800000)
    sw $a1, %lo(D_1F800000)($at)
    sra $a0, $a0, 12
    lui $at, %hi(D_1F800004)
    sw $a0, %lo(D_1F800004)($at)
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    j .L800BA728
     sll $a0, $s7, 16
.L800BA6DC:
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(D_801518EA)
    addiu $at, $at, %lo(D_801518EA)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    sll $a0, $s7, 16
.L800BA728:
    sra $a0, $a0, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $s1, $v0, 2
    lui $s0, %hi(D_80151A24)
    addiu $s0, $s0, %lo(D_80151A24)
    addu $s0, $s1, $s0
    addiu $a0, $s0, 0x20
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    jal ApplyChildMatrix
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    jal ScaleAndUseMatrix
     lui $a1, 0x1F80
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $s1
    lbu $a0, 0x0($at)
    lui $at, %hi(D_8015190D)
    addiu $at, $at, %lo(D_8015190D)
    addu $at, $at, $s1
    lbu $a1, 0x0($at)
    lui $at, %hi(D_8015190E)
    addiu $at, $at, %lo(D_8015190E)
    addu $at, $at, $s1
    lbu $a2, 0x0($at)
    jal SetFarColor
     addu $s2, $zero, $zero
    jal DrawActorStatusMarks
     andi $a0, $s7, 0xFF
    lui $at, %hi(actor_bodies)
    addiu $at, $at, %lo(actor_bodies)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    blez $v0, .L800BA80C
     addu $s0, $s1, $zero
    addu $s1, $zero, $zero
.L800BA7D4:
    lui $a1, %hi(actor_part_nodes)
    addiu $a1, $a1, %lo(actor_part_nodes)
    addu $a1, $s0, $a1
    addu $a1, $a1, $s1
    jal RotMatrixYXZ
     addiu $a0, $a1, 0x20
    lui $at, %hi(actor_bodies)
    addiu $at, $at, %lo(actor_bodies)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $v0
    bne $v0, $zero, .L800BA7D4
     addiu $s1, $s1, 0x34
.L800BA80C:
    sll $v0, $s7, 16
    sra $s0, $v0, 16
    jal ActorPartsJoin
     addu $a0, $s0, $zero
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $v1, $v0, 2
    lui $at, %hi(actor_bodies)
    addiu $at, $at, %lo(actor_bodies)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    blez $v0, .L800BA9F8
     addu $s2, $zero, $zero
    addu $s4, $s0, $zero
    addu $s0, $v1, $zero
    addu $s1, $zero, $zero
    addu $s3, $zero, $zero
.L800BA864:
    lui $a0, %hi(D_8015195C)
    addiu $a0, $a0, %lo(D_8015195C)
    addu $v0, $s0, $a0
    addu $v0, $s1, $v0
    lw $v0, 0x0($v0)
    nop
    beq $v0, $zero, .L800BA9D4
     addiu $v0, $a0, 0xFC
    addu $v0, $s0, $v0
    addu $v0, $v0, $s3
    lw $t4, 0x0($v0)
    lw $t5, 0x4($v0)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($v0)
    lw $t5, 0xC($v0)
    lw $t6, 0x10($v0)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($v0)
    lw $t5, 0x18($v0)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($v0)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    lui $at, %hi(battleModels)
    addiu $at, $at, %lo(battleModels)
    addu $at, $at, $s0
    lh $v1, 0x0($at)
    ori $v0, $zero, 0x9E
    bne $v1, $v0, .L800BA8FC
     addiu $v0, $a0, -0x39
    addu $v0, $s0, $v0
    addu $v0, $v0, $s2
    lbu $v0, 0x0($v0)
    j .L800BA910
     ori $v0, $v0, 0x1B8
.L800BA8FC:
    addu $v0, $s0, $v0
    addu $v0, $v0, $s2
    lbu $v0, 0x0($v0)
    nop
    ori $v0, $v0, 0x190
.L800BA910:
    sw $v0, 0x4($s5)
    lui $v0, %hi(D_8015195C)
    addiu $v0, $v0, %lo(D_8015195C)
    addu $v0, $s0, $v0
    addu $v0, $s1, $v0
    lw $v0, 0x0($v0)
    nop
    sw $v0, 0x0($s5)
    sll $v0, $s4, 3
    subu $v0, $v0, $s4
    sll $v0, $v0, 2
    addu $v0, $v0, $s4
    sll $v0, $v0, 2
    lui $at, %hi(actor_texture_scrolls)
    addiu $at, $at, %lo(actor_texture_scrolls)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x8($s5)
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    ori $v0, $zero, 0x20
    sh $v0, 0xC($s5)
    sh $v1, 0xA($s5)
    lui $at, %hi(D_801518FA)
    addiu $at, $at, %lo(D_801518FA)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0xE($s5)
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x4
    bne $v0, $zero, .L800BA9D4
     addu $a0, $s5, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L800BA9D4:
    addiu $s1, $s1, 0x4
    lui $at, %hi(actor_bodies)
    addiu $at, $at, %lo(actor_bodies)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $v0
    bne $v0, $zero, .L800BA864
     addiu $s3, $s3, 0x34
.L800BA9F8:
    sll $v0, $s7, 16
    sra $a0, $v0, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $a1, $v0, 2
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    nop
    andi $v0, $v1, 0x4
    bne $v0, $zero, .L800BACBC
     andi $v0, $v1, 0x10
    bne $v0, $zero, .L800BACBC
     nop
    lui $v0, %hi(D_8016375A)
    lhu $v0, %lo(D_8016375A)($v0)
    nop
    srav $v0, $v0, $a0
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800BAA84
     addu $a0, $zero, $zero
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $a1
    lbu $a0, 0x0($at)
    nop
    srl $a0, $a0, 2
    addu $a1, $a0, $zero
    j .L800BAA8C
     addu $a2, $a0, $zero
.L800BAA84:
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
.L800BAA8C:
    jal SetFarColor
     nop
    addiu $a0, $s6, 0x34
    sll $a1, $s7, 16
    sra $a1, $a1, 16
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $s1, $v0, 2
    lui $s0, %hi(D_80151A24)
    addiu $s0, $s0, %lo(D_80151A24)
    addu $s0, $s1, $s0
    addu $a1, $s0, $zero
    jal MemoryCopyFast
     ori $a2, $zero, 0x34
    sw $s0, 0x30($s6)
    sh $zero, 0x24($s6)
    sh $zero, 0x22($s6)
    sh $zero, 0x20($s6)
    lui $at, %hi(D_801518F0)
    addiu $at, $at, %lo(D_801518F0)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    addiu $v0, $zero, -0x1
    lui $at, %hi(D_1F80000C)
    sw $zero, %lo(D_1F80000C)($at)
    bne $v1, $v0, .L800BAB28
     nop
    sh $zero, 0x2A($s6)
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $s1
    sh $zero, 0x0($at)
    sh $zero, 0x28($s6)
    j .L800BAB7C
     sh $zero, 0x2C($s6)
.L800BAB28:
    sh $zero, 0x2A($s6)
    lui $at, %hi(D_80151A80)
    addiu $at, $at, %lo(D_80151A80)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $s1
    sh $zero, 0x0($at)
    sh $v0, 0x28($s6)
    lui $at, %hi(D_80151A84)
    addiu $at, $at, %lo(D_80151A84)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801518F0)
    addiu $at, $at, %lo(D_801518F0)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x2C($s6)
.L800BAB7C:
    lui $s3, 0x1F80
    ori $s3, $s3, 0x4
    lui $s4, 0x1F80
    ori $s4, $s4, 0x8
    sll $v1, $s7, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $v1
    sll $s0, $s0, 2
    lui $s1, %hi(D_80151A24)
    addiu $s1, $s1, %lo(D_80151A24)
    addu $s1, $s0, $s1
    addiu $a0, $s1, 0x20
    addu $a1, $s1, $zero
    lui $at, %hi(D_801518EA)
    addiu $at, $at, %lo(D_801518EA)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    lui $s2, %hi(D_1F800000)
    sw $v0, 0x0($s4)
    sw $v0, 0x0($s3)
    jal RotMatrixYXZ
     sw $v0, %lo(D_1F800000)($s2)
    jal ApplyChildMatrix
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    jal ScaleAndUseMatrix
     lui $a1, 0x1F80
    addiu $a0, $s6, 0x20
    lui $at, %hi(D_801518EC)
    addiu $at, $at, %lo(D_801518EC)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    ori $v0, $zero, 0x1000
    sw $v0, 0x0($s3)
    sw $v1, %lo(D_1F800000)($s2)
    lui $at, %hi(D_801518EE)
    addiu $at, $at, %lo(D_801518EE)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    addu $a1, $s6, $zero
    jal RotMatrixYXZ
     sw $v0, 0x0($s4)
    jal ApplyChildMatrix
     addu $a0, $s6, $zero
    addu $a0, $s6, $zero
    jal ScaleAndUseMatrix
     lui $a1, 0x1F80
    addu $a0, $s5, $zero
    addu $a2, $zero, $zero
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lui $v0, %hi(shadow_model)
    addiu $v0, $v0, %lo(shadow_model)
    sw $v0, 0x0($a0)
    ori $v0, $zero, 0x190
    sw $v0, 0x4($a0)
    sh $zero, 0xE($a0)
    sh $zero, 0x8($a0)
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $v0, $zero, 0x20
    sh $v0, 0xC($a0)
    addiu $a1, $a1, 0x4078
    jal DrawEffectModel
     sh $v1, 0xA($a0)
    addu $a0, $s1, $zero
    addiu $a1, $s6, 0x34
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal MemoryCopyFast
     ori $a2, $zero, 0x34
.L800BACBC:
    lw $ra, 0x40($sp)
    lw $s7, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine battle 800BACEC ActorPartsJoin
# WHAT IT DOES: Joins every part of a unit to the part it hangs on.
# HOW: Copies the parent's matrix to fast RAM and lets the geometry processor multiply; the parts lie in an order in
#      which a parent is always done before.
# Entry: the unit. Exit: the parts' matrices lead to the screen.
.section .text.ActorPartsJoin, "ax", @progbits
.globl ActorPartsJoin
ActorPartsJoin:
    addiu $sp, $sp, -0x10
    addu $t3, $a0, $zero
    lui $t9, 0x1F80
    ori $t9, $t9, 0x20
    sll $t2, $t3, 1
    addu $v0, $t2, $t3
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $t3
    sll $v1, $v1, 2
    sw $s0, 0x8($sp)
    lui $at, %hi(actor_bodies)
    addiu $at, $at, %lo(actor_bodies)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    blez $v0, .L800BAF24
     addu $t1, $zero, $zero
    lui $s0, %hi(actor_part_nodes)
    addiu $s0, $s0, %lo(actor_part_nodes)
    lui $t8, 0x1F80
    ori $t8, $t8, 0x24
    addu $t7, $zero, $zero
.L800BAD4C:
    addu $v0, $t2, $t3
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $t3
    sll $a0, $a0, 2
    addu $v1, $a0, $s0
    addu $v1, $v1, $t7
    lw $v0, 0x30($v1)
    nop
    sw $v0, 0x0($t9)
    lw $a1, 0x0($v0)
    lw $a2, 0x4($v0)
    lw $a3, 0x8($v0)
    lw $t0, 0xC($v0)
    sw $a1, 0x4($t9)
    sw $a2, 0x8($t9)
    sw $a3, 0xC($t9)
    sw $t0, 0x10($t9)
    lw $a1, 0x10($v0)
    lw $a2, 0x14($v0)
    lw $a3, 0x18($v0)
    lw $t0, 0x1C($v0)
    sw $a1, 0x14($t9)
    sw $a2, 0x18($t9)
    sw $a3, 0x1C($t9)
    sw $t0, 0x20($t9)
    lw $t4, 0x0($t8)
    lw $t5, 0x4($t8)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($t8)
    lw $t5, 0xC($t8)
    lw $t6, 0x10($t8)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lhu $t4, 0x0($v1)
    lhu $t5, 0x6($v1)
    lhu $t6, 0xC($v1)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($v1)
    sh $t5, 0x6($v1)
    sh $t6, 0xC($v1)
    addiu $v0, $v1, 0x2
    lhu $t4, 0x0($v0)
    lhu $t5, 0x6($v0)
    lhu $t6, 0xC($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($v0)
    sh $t5, 0x6($v0)
    sh $t6, 0xC($v0)
    addiu $v0, $v1, 0x4
    lhu $t4, 0x0($v0)
    lhu $t5, 0x6($v0)
    lhu $t6, 0xC($v0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x0($v0)
    sh $t5, 0x6($v0)
    sh $t6, 0xC($v0)
    lw $t4, 0x0($t8)
    lw $t5, 0x4($t8)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($t8)
    lw $t5, 0xC($t8)
    lw $t6, 0x10($t8)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($t8)
    lw $t5, 0x18($t8)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($t8)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    addiu $v0, $v1, 0x28
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addiu $v1, $v1, 0x14
    swc2 $25, 0x0($v1)
    swc2 $26, 0x4($v1)
    swc2 $27, 0x8($v1)
    lui $at, %hi(actor_bodies)
    addiu $at, $at, %lo(actor_bodies)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    addiu $t1, $t1, 0x1
    slt $v0, $t1, $v0
    bne $v0, $zero, .L800BAD4C
     addiu $t7, $t7, 0x34
.L800BAF24:
    lw $s0, 0x8($sp)
    addiu $sp, $sp, 0x10
    jr $ra
     nop

# @routine battle 800BAF34 ApplyChildMatrix
# WHAT IT DOES: Joins a node to the node it hangs on and sets the result for drawing.
# HOW: Works on a copy of the parent's matrix, which the product of the turns and the node's place go through.
# Entry: the node, its own turn already in its matrix. Exit: its matrix leads to the screen.
.section .text.ApplyChildMatrix, "ax", @progbits
.globl ApplyChildMatrix
ApplyChildMatrix:
    addiu $sp, $sp, -0x20
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    lui $a0, 0x1F80
    ori $a0, $a0, 0x24
    sw $ra, 0x1C($sp)
    lw $v0, 0x30($s0)
    nop
    lui $at, %hi(D_1F800020)
    sw $v0, %lo(D_1F800020)($at)
    lui $t0, 0x1F80
    ori $t0, $t0, 0x24
    lw $v1, 0x0($v0)
    lw $a2, 0x4($v0)
    lw $a3, 0x8($v0)
    sw $v1, 0x0($t0)
    sw $a2, 0x4($t0)
    sw $a3, 0x8($t0)
    lw $v1, 0xC($v0)
    lw $a2, 0x10($v0)
    lw $a3, 0x14($v0)
    sw $v1, 0xC($t0)
    sw $a2, 0x10($t0)
    sw $a3, 0x14($t0)
    lw $v1, 0x18($v0)
    lw $a2, 0x1C($v0)
    sw $v1, 0x18($t0)
    sw $a2, 0x1C($t0)
    jal MulMatrix2
     addu $a1, $s0, $zero
    lui $a0, 0x1F80
    jal SetRotMatrix
     ori $a0, $a0, 0x24
    lui $a0, 0x1F80
    jal SetTransMatrix
     ori $a0, $a0, 0x24
    addiu $a0, $s0, 0x28
    addiu $a1, $s0, 0x14
    jal RotTrans
     addiu $a2, $sp, 0x10
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800BAFF8 ScaleAndUseMatrix
# WHAT IT DOES: Scales a node's matrix and sets it for drawing.
# HOW: Three calls of the library.
# Entry: the node, the scale. Exit: nothing.
.section .text.ScaleAndUseMatrix, "ax", @progbits
.globl ScaleAndUseMatrix
ScaleAndUseMatrix:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    sw $ra, 0x14($sp)
    jal ScaleMatrix
     addu $s0, $a0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800BB030 WeaponDraw
# WHAT IT DOES: Draws the weapon in a unit's hand.
# HOW: As for the unit itself: colour, turns, places, then each part that has a model.
# Entry: the unit. Exit: the packet pointer moves on.
.section .text.WeaponDraw, "ax", @progbits
.globl WeaponDraw
WeaponDraw:
    addiu $sp, $sp, -0x48
    addu $v1, $a0, $zero
    sw $s3, 0x2C($sp)
    lui $s3, 0x1F80
    ori $s3, $s3, 0x20
    sw $s1, 0x24($sp)
    sll $s1, $v1, 16
    sra $s1, $s1, 16
    sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sw $s0, 0x20($sp)
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $s1
    sll $s0, $s0, 2
    sw $ra, 0x40($sp)
    sw $s7, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s2, 0x28($sp)
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    lui $at, %hi(D_8015190D)
    addiu $at, $at, %lo(D_8015190D)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    lui $at, %hi(D_8015190E)
    addiu $at, $at, %lo(D_8015190E)
    addu $at, $at, $s0
    lbu $a2, 0x0($at)
    jal SetFarColor
     addu $s6, $v1, $zero
    lui $v0, %hi(D_80151A24)
    addiu $v0, $v0, %lo(D_80151A24)
    addu $s0, $s0, $v0
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    sll $s1, $s1, 6
    lui $at, %hi(D_800FA714)
    addiu $at, $at, %lo(D_800FA714)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    blez $v0, .L800BB134
     addu $s2, $zero, $zero
    lui $v0, %hi(actorWeapons)
    addiu $v0, $v0, %lo(actorWeapons)
    addu $s0, $s1, $v0
.L800BB108:
    addiu $a0, $s0, 0x20
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    lui $at, %hi(D_800FA714)
    addiu $at, $at, %lo(D_800FA714)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $v0
    bne $v0, $zero, .L800BB108
     addiu $s0, $s0, 0x34
.L800BB134:
    sll $v1, $s6, 16
    sra $v0, $v1, 10
    lui $at, %hi(D_800FA714)
    addiu $at, $at, %lo(D_800FA714)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    blez $v0, .L800BB278
     addu $s2, $zero, $zero
    lui $s5, %hi(actorWeapons)
    addiu $s5, $s5, %lo(actorWeapons)
    addiu $s7, $s5, 0x36
    addu $s4, $zero, $zero
    sra $s1, $v1, 16
.L800BB16C:
    sll $s0, $s1, 6
    addu $a0, $s0, $s5
    jal ApplyChildMatrix
     addu $a0, $a0, $s4
    addiu $v0, $s5, -0x4
    sll $v1, $s2, 2
    addu $v0, $s0, $v0
    addu $v1, $v1, $v0
    lw $v1, 0x0($v1)
    nop
    beq $v1, $zero, .L800BB250
     addiu $s4, $s4, 0x34
    addu $v0, $s0, $s7
    addu $v0, $v0, $s2
    sw $v1, 0x0($s3)
    lbu $v0, 0x0($v0)
    sh $zero, 0x8($s3)
    ori $v0, $v0, 0x180
    sw $v0, 0x4($s3)
    sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $s1
    sll $v1, $v1, 2
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $v1
    lhu $a0, 0x0($at)
    ori $v0, $zero, 0x20
    sh $v0, 0xC($s3)
    sh $a0, 0xA($s3)
    lui $at, %hi(D_801518FA)
    addiu $at, $at, %lo(D_801518FA)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0xE($s3)
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x4
    bne $v0, $zero, .L800BB254
     sll $v1, $s6, 16
    addu $a0, $s3, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L800BB250:
    sll $v1, $s6, 16
.L800BB254:
    sra $v0, $v1, 10
    lui $at, %hi(D_800FA714)
    addiu $at, $at, %lo(D_800FA714)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $v0
    bne $v0, $zero, .L800BB16C
     sra $s1, $v1, 16
.L800BB278:
    lw $ra, 0x40($sp)
    lw $s7, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine battle 800BB2A8 DrawActorWeapon
# WHAT IT DOES: Gives Cloud's last sword the brightness that GetCloudHpRatio asks for.
# HOW: Only for the first character with weapon model 15, and only when the value has changed. The three corner
#      colours of 34 faces are made grey from their red part, then masked with the new value.
# Entry: the unit. Exit: nothing; the colours in the character's file are changed.
.section .text.DrawActorWeapon, "ax", @progbits
.globl DrawActorWeapon
DrawActorWeapon:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    andi $s0, $a0, 0xFF
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $s0
    sll $v1, $v1, 2
    sw $ra, 0x14($sp)
    lui $at, %hi(battleModels)
    addiu $at, $at, %lo(battleModels)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800BB41C
     nop
    jal GetMemberBattleRecord
     addu $a0, $s0, $zero
    lbu $v0, 0x411($v0)
    ori $v1, $zero, 0xF
    andi $v0, $v0, 0xF
    bne $v0, $v1, .L800BB41C
     nop
    jal GetCloudHpRatio
     nop
    lui $at, %hi(sword_shade)
    sh $v0, %lo(sword_shade)($at)
    lui $v1, %hi(sword_shade)
    lhu $v1, %lo(sword_shade)($v1)
    lui $v0, %hi(sword_shade_before)
    lhu $v0, %lo(sword_shade_before)($v0)
    nop
    beq $v1, $v0, .L800BB408
     nop
    srl $a2, $v1, 8
    sll $v0, $a2, 8
    addu $v0, $v0, $a2
    lui $v1, 0xFFFF
    or $a2, $v0, $v1
    addu $t0, $zero, $zero
    sll $v0, $s0, 8
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    subu $v0, $v0, $s0
    sll $t3, $v0, 2
    lui $t4, %hi(partyWeaponModels)
    addiu $t4, $t4, %lo(partyWeaponModels)
    lui $t2, 0xFFFF
    lui $t1, 0xFF
    lui $a3, %hi(sword_face_places)
    addiu $a3, $a3, %lo(sword_face_places)
.L800BB37C:
    lw $a1, 0x0($a3)
    nop
    addu $a1, $a1, $t4
    addu $a1, $t3, $a1
    lw $v0, 0x0($a1)
    addiu $t0, $t0, 0x1
    and $v1, $v0, $t2
    and $v0, $v0, $t1
    srl $a0, $v0, 8
    or $v1, $v1, $a0
    srl $v0, $v0, 16
    or $v1, $v1, $v0
    lw $v0, 0x4($a1)
    and $v1, $v1, $a2
    sw $v1, 0x0($a1)
    and $v1, $v0, $t2
    and $v0, $v0, $t1
    srl $a0, $v0, 8
    or $v1, $v1, $a0
    srl $v0, $v0, 16
    or $v1, $v1, $v0
    lw $a0, 0x8($a1)
    and $v1, $v1, $a2
    sw $v1, 0x4($a1)
    and $v0, $a0, $t2
    and $a0, $a0, $t1
    srl $v1, $a0, 8
    or $v0, $v0, $v1
    srl $a0, $a0, 16
    or $v0, $v0, $a0
    and $v0, $v0, $a2
    sw $v0, 0x8($a1)
    slti $v0, $t0, 0x22
    bne $v0, $zero, .L800BB37C
     addiu $a3, $a3, 0x4
.L800BB408:
    lui $v0, %hi(sword_shade)
    lhu $v0, %lo(sword_shade)($v0)
    nop
    lui $at, %hi(sword_shade_before)
    sh $v0, %lo(sword_shade_before)($at)
.L800BB41C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800BB430 SetActorPicturePlace
# WHAT IT DOES: Tells the models of a unit's parts where their picture lies in video memory.
# HOW: Hands the value to ModelMovePage for each part that has a model.
# Entry: the unit, the value. Exit: nothing.
.section .text.SetActorPicturePlace, "ax", @progbits
.globl SetActorPicturePlace
SetActorPicturePlace:
    addiu $sp, $sp, -0x28
    sw $s2, 0x20($sp)
    addu $s2, $a1, $zero
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v1, $v0, 2
    sw $ra, 0x24($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    lui $at, %hi(actor_bodies)
    addiu $at, $at, %lo(actor_bodies)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    blez $v0, .L800BB4DC
     addu $s0, $zero, $zero
    addu $s1, $v1, $zero
.L800BB48C:
    lui $v0, %hi(D_8015195C)
    addiu $v0, $v0, %lo(D_8015195C)
    sll $v1, $s0, 2
    addu $v0, $s1, $v0
    addu $v1, $v1, $v0
    lw $a0, 0x0($v1)
    nop
    beq $a0, $zero, .L800BB4BC
     addiu $s0, $s0, 0x1
    sll $a1, $s2, 16
    jal ModelMovePage
     sra $a1, $a1, 16
.L800BB4BC:
    lui $at, %hi(actor_bodies)
    addiu $at, $at, %lo(actor_bodies)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800BB48C
     nop
.L800BB4DC:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800BB4F8 StagePictureLoad
# WHAT IT DOES: Sends the picture of the stage to video memory.
# HOW: The picture is the last part of the stage's file, which was read to 801B0000: its count says which.
# Entry: nothing. Exit: nothing.
.section .text.StagePictureLoad, "ax", @progbits
.globl StagePictureLoad
StagePictureLoad:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(StartLoadedProgram)
    addu $a1, $zero, $zero
    sw $ra, 0x10($sp)
    lw $v0, %lo(StartLoadedProgram)($a0)
    addu $a2, $zero, $zero
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    lw $v0, 0x0($v0)
    addu $a3, $zero, $zero
    jal EffectTexturesLoad
     addu $a0, $v0, $a0
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800BB538 ResetActorMatrices
# WHAT IT DOES: Hangs a unit's model on the right node of the stage and puts it in its first pose.
# HOW: On a stage of kind 2 the two sides stand on nodes of their own. The unit in the fourth place, which a summon
#      takes, hangs on the camera.
# Entry: the unit, its skeleton, whether it is an enemy. Exit: nothing.
.section .text.ResetActorMatrices, "ax", @progbits
.globl ResetActorMatrices
ResetActorMatrices:
    addiu $sp, $sp, -0x28
    addu $a3, $a0, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $a1, $zero
    lui $v0, %hi(D_801590E8)
    addiu $v0, $v0, %lo(D_801590E8)
    sw $ra, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $v1, 0x0($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v1, -0x4($v0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800BB5AC
     addu $s2, $a3, $zero
    bne $a2, $zero, .L800BB598
     nop
    lui $a0, %hi(stagePartMatrices)
    addiu $a0, $a0, %lo(stagePartMatrices)
    sll $v1, $a3, 16
    j .L800BB5E0
     sra $v1, $v1, 16
.L800BB598:
    lui $a0, %hi(D_800F818C)
    addiu $a0, $a0, %lo(D_800F818C)
    sll $v1, $a3, 16
    j .L800BB5E0
     sra $v1, $v1, 16
.L800BB5AC:
    sll $v0, $a3, 16
    sra $v1, $v0, 16
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800BB5D8
     nop
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a1, %hi(D_80153CF8)
    addiu $a1, $a1, %lo(D_80153CF8)
    j .L800BB608
     nop
.L800BB5D8:
    lui $a0, %hi(stagePartMatrices)
    addiu $a0, $a0, %lo(stagePartMatrices)
.L800BB5E0:
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a1, $v0, 5
    subu $a1, $a1, $v0
    sll $a1, $a1, 3
    subu $a1, $a1, $v1
    sll $a1, $a1, 2
    lui $v0, %hi(D_80151A24)
    addiu $v0, $v0, %lo(D_80151A24)
    addu $a1, $a1, $v0
.L800BB608:
    jal SetMatrixParent
     sll $s2, $s2, 16
    sra $s2, $s2, 16
    sll $v0, $s2, 1
    addu $v0, $v0, $s2
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $s2
    sll $s0, $s0, 2
    lui $s1, %hi(D_80151A24)
    addiu $s1, $s1, %lo(D_80151A24)
    addu $a0, $s0, $s1
    addiu $a1, $s1, 0x34
    jal SetMatrixParent
     addu $a1, $s0, $a1
    addiu $s1, $s1, -0x130
    addu $a0, $s0, $s1
    addu $a1, $s3, $zero
    jal SetupActorSkeleton
     addu $a2, $s2, $zero
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800BB67C SetMatrixParent
# WHAT IT DOES: Hangs one node on another.
# HOW: Notes the parent in the child.
# Entry: the parent, the child. Exit: nothing.
.section .text.SetMatrixParent, "ax", @progbits
.globl SetMatrixParent
SetMatrixParent:
    jr $ra
     sw $a0, 0x30($a1)
