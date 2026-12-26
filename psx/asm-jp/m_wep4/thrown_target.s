# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wep4 801B0074 GetAireTamActorHeights
# WHAT IT DOES: Finds the highest and the lowest body part of an actor.
# HOW: Goes through all body parts and compares their places along y. The caller does not use the result.
# Entry: the actor and two numbers to fill. Exit: the y of the highest part and the y of the lowest.
.section .text.GetAireTamActorHeights, "ax", @progbits
.globl GetAireTamActorHeights
GetAireTamActorHeights:
    addiu $sp, $sp, -0x40
    sw $s5, 0x34($sp)
    addu $s5, $a1, $zero
    sw $s6, 0x38($sp)
    addu $s6, $a2, $zero
    sw $s1, 0x24($sp)
    ori $s1, $zero, 0x7FFF
    sw $s2, 0x28($sp)
    addiu $s2, $zero, -0x8000
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v1, $v0, 2
    sw $ra, 0x3C($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s0, 0x20($sp)
    lui $at, %hi(actor_bodies)
    addiu $at, $at, %lo(actor_bodies)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    blez $v0, .L801B0144
     addu $s0, $zero, $zero
    addu $s4, $a0, $zero
    addu $s3, $v1, $zero
    addu $a0, $s4, $zero
.L801B00F4:
    addu $a1, $s0, $zero
    jal GetActorBonePosition
     addiu $a2, $sp, 0x10
    lh $v1, 0x12($sp)
    nop
    slt $v0, $v1, $s1
    beq $v0, $zero, .L801B0118
     slt $v0, $s2, $v1
    addu $s1, $v1, $zero
.L801B0118:
    beq $v0, $zero, .L801B0124
     nop
    addu $s2, $v1, $zero
.L801B0124:
    lui $at, %hi(actor_bodies)
    addiu $at, $at, %lo(actor_bodies)
    addu $at, $at, $s3
    lh $v0, 0x0($at)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $v0
    bne $v0, $zero, .L801B00F4
     addu $a0, $s4, $zero
.L801B0144:
    sh $s1, 0x0($s5)
    sh $s2, 0x0($s6)
    lw $ra, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_wep4 801B0178 RunAireTamThrownTarget
# WHAT IT DOES: Throws one target into the air, lets it fall on its back and puts it back.
# HOW: On the first frame it keeps the place, the turn and the flags of the actor, takes away its cursor and shadow and picks random speeds. Then the
#      actor flies up, slows down and falls while it tumbles about its middle. When it is back at its first height it lies upside down with a random
#      turn and shows its hit. After 30 frames place, turn and flags are set back. It halts while the battle is paused.
# Entry: nothing; the running task holds the target. Exit: the actor's record is changed.
.section .text.RunAireTamThrownTarget, "ax", @progbits
.globl RunAireTamThrownTarget
RunAireTamThrownTarget:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x68
    sw $ra, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    bne $v0, $zero, .L801B08A8
     sw $s0, 0x48($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    lh $s3, 0x1C($s2)
    bne $v0, $zero, .L801B0440
     addiu $s0, $sp, 0x28
    sll $s1, $s3, 3
    sll $v0, $s3, 1
    addu $v0, $v0, $s3
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $s3
    sll $s0, $s0, 2
    lui $v0, %hi(D_80151E48)
    addiu $v0, $v0, %lo(D_80151E48)
    addu $v1, $s0, $v0
    lwl $a0, 0x3($v1)
    lwr $a0, 0x0($v1)
    lwl $a1, 0x7($v1)
    lwr $a1, 0x4($v1)
    lui $at, %hi(D_801EF53B)
    addiu $at, $at, %lo(D_801EF53B)
    addu $at, $at, $s1
    swl $a0, 0x0($at)
    lui $at, %hi(aire_tam_kept_places)
    addiu $at, $at, %lo(aire_tam_kept_places)
    addu $at, $at, $s1
    swr $a0, 0x0($at)
    lui $at, %hi(D_801EF53F)
    addiu $at, $at, %lo(D_801EF53F)
    addu $at, $at, $s1
    swl $a1, 0x0($at)
    lui $at, %hi(D_801EF53C)
    addiu $at, $at, %lo(D_801EF53C)
    addu $at, $at, $s1
    swr $a1, 0x0($at)
    addiu $v0, $v0, -0x8
    addu $v0, $s0, $v0
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    lui $at, %hi(D_801EF58B)
    addiu $at, $at, %lo(D_801EF58B)
    addu $at, $at, $s1
    swl $v1, 0x0($at)
    lui $at, %hi(aire_tam_kept_turns)
    addiu $at, $at, %lo(aire_tam_kept_turns)
    addu $at, $at, $s1
    swr $v1, 0x0($at)
    lui $at, %hi(D_801EF58F)
    addiu $at, $at, %lo(D_801EF58F)
    addu $at, $at, $s1
    swl $a0, 0x0($at)
    lui $at, %hi(D_801EF58C)
    addiu $at, $at, %lo(D_801EF58C)
    addu $at, $at, $s1
    swr $a0, 0x0($at)
    addu $a0, $s3, $zero
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    addiu $a1, $s2, 0xC
    lui $at, %hi(aire_tam_kept_flags)
    addiu $at, $at, %lo(aire_tam_kept_flags)
    addu $at, $at, $s3
    sb $v0, 0x0($at)
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    ori $v0, $v0, 0x11
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    jal GetAireTamActorHeights
     addiu $a2, $sp, 0x10
    addu $a0, $s3, $zero
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s2, 0x4
    jal func_80042BE0
     nop
    lui $v1, 0xB60B
    ori $v1, $v1, 0x60B7
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $a3
    addu $v1, $a3, $v0
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xA8
    jal func_80042BE0
     sh $v0, 0x14($s2)
    lui $v1, 0x4EC4
    ori $v1, $v1, 0xEC4F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a3
    sra $a0, $a3, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x96
    jal func_80042BE0
     sh $v0, 0x16($s2)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a3
    sra $a0, $a3, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x226
    subu $v0, $zero, $v0
    jal func_80042BE0
     sh $v0, 0x18($s2)
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a3
    addu $a0, $a3, $v0
    sra $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x22
    sh $v0, 0x1A($s2)
    lhu $v0, 0x2($s2)
    lui $at, %hi(D_801EF53A)
    addiu $at, $at, %lo(D_801EF53A)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    j .L801B08A8
     sh $v1, 0x12($s2)
.L801B0440:
    lui $s5, %hi(D_80151E20)
    addiu $s5, $s5, %lo(D_80151E20)
    addu $a1, $s0, $zero
    lhu $v0, 0x12($s2)
    lhu $v1, 0x18($s2)
    lhu $a0, 0x1A($s2)
    addu $v0, $v0, $v1
    sh $v0, 0x12($s2)
    lhu $v0, 0x18($s2)
    lhu $v1, 0x1A($s2)
    addu $v0, $v0, $a0
    sh $v0, 0x18($s2)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    addu $v1, $v1, $v0
    sh $v1, 0x1A($s2)
    sll $v1, $s3, 1
    addu $v1, $v1, $s3
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s3
    sll $s4, $v0, 2
    lui $at, %hi(actor_stands)
    addiu $at, $at, %lo(actor_stands)
    addu $at, $at, $s4
    lhu $v0, 0x0($at)
    lhu $v1, 0x14($s2)
    addu $a0, $s4, $s5
    addu $v0, $v0, $v1
    lui $at, %hi(actor_stands)
    addiu $at, $at, %lo(actor_stands)
    addu $at, $at, $s4
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151E44)
    addiu $at, $at, %lo(D_80151E44)
    addu $at, $at, $s4
    lhu $v0, 0x0($at)
    lhu $v1, 0x16($s2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_80151E44)
    addiu $at, $at, %lo(D_80151E44)
    addu $at, $at, $s4
    sh $v0, 0x0($at)
    jal RotMatrixYXZ
     addiu $a0, $a0, 0x20
    sll $s1, $s3, 3
    lhu $v0, 0x4($s2)
    lui $at, %hi(aire_tam_kept_places)
    addiu $at, $at, %lo(aire_tam_kept_places)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    addu $a0, $s0, $zero
    subu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lhu $v0, 0x6($s2)
    lui $at, %hi(D_801EF53A)
    addiu $at, $at, %lo(D_801EF53A)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    addiu $a1, $sp, 0x10
    subu $v0, $v0, $v1
    sh $v0, 0x12($sp)
    lhu $v0, 0x8($s2)
    lui $at, %hi(D_801EF53C)
    addiu $at, $at, %lo(D_801EF53C)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    addiu $a2, $sp, 0x18
    subu $v0, $v0, $v1
    jal ApplyMatrixSV
     sh $v0, 0x14($sp)
    lui $at, %hi(aire_tam_kept_places)
    addiu $at, $at, %lo(aire_tam_kept_places)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lhu $v1, 0x10($sp)
    lhu $a0, 0x18($sp)
    addu $v0, $v0, $v1
    subu $v0, $v0, $a0
    sh $v0, 0x20($sp)
    lui $at, %hi(D_801EF53A)
    addiu $at, $at, %lo(D_801EF53A)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    lhu $v0, 0x12($sp)
    lhu $a0, 0x1A($sp)
    addu $v1, $v1, $v0
    subu $v1, $v1, $a0
    lhu $v0, 0x12($s2)
    lhu $a0, 0x6($s2)
    addu $v0, $v0, $v1
    subu $v0, $v0, $a0
    sh $v0, 0x22($sp)
    lui $at, %hi(D_801EF53C)
    addiu $at, $at, %lo(D_801EF53C)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lhu $v1, 0x14($sp)
    lhu $a0, 0x1C($sp)
    addu $v0, $v0, $v1
    subu $v0, $v0, $a0
    sh $v0, 0x24($sp)
    lh $v0, 0x12($s2)
    lui $at, %hi(D_801EF53A)
    addiu $at, $at, %lo(D_801EF53A)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B0640
     nop
    lh $v0, 0x14($s2)
    nop
    beq $v0, $zero, .L801B071C
     addiu $v0, $s5, 0x28
    addu $v0, $s4, $v0
    lwl $v1, 0x23($sp)
    lwr $v1, 0x20($sp)
    lwl $a0, 0x27($sp)
    lwr $a0, 0x24($sp)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    j .L801B071C
     nop
.L801B0640:
    lh $v0, 0x14($s2)
    nop
    beq $v0, $zero, .L801B071C
     nop
    lh $v0, 0x16($s2)
    nop
    beq $v0, $zero, .L801B071C
     addiu $v0, $s5, 0x28
    addu $v0, $s4, $v0
    lui $at, %hi(D_801EF53B)
    addiu $at, $at, %lo(D_801EF53B)
    addu $at, $at, $s1
    lwl $v1, 0x0($at)
    lui $at, %hi(aire_tam_kept_places)
    addiu $at, $at, %lo(aire_tam_kept_places)
    addu $at, $at, $s1
    lwr $v1, 0x0($at)
    lui $at, %hi(D_801EF53F)
    addiu $at, $at, %lo(D_801EF53F)
    addu $at, $at, $s1
    lwl $a0, 0x0($at)
    lui $at, %hi(D_801EF53C)
    addiu $at, $at, %lo(D_801EF53C)
    addu $at, $at, $s1
    lwr $a0, 0x0($at)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lhu $v1, 0x6($s2)
    ori $v0, $zero, 0x800
    lui $at, %hi(actor_stands)
    addiu $at, $at, %lo(actor_stands)
    addu $at, $at, $s4
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151E4A)
    addiu $at, $at, %lo(D_80151E4A)
    addu $at, $at, $s4
    sh $v1, 0x0($at)
    lhu $v0, 0x14($s2)
    lhu $v1, 0x16($s2)
    addu $a0, $s3, $zero
    lui $at, %hi(D_80151E44)
    addiu $at, $at, %lo(D_80151E44)
    addu $at, $at, $s4
    sh $zero, 0x0($at)
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $s4
    sh $v0, 0x0($at)
    sh $zero, 0x16($s2)
    jal ShowTargetHit
     sh $zero, 0x14($s2)
.L801B071C:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B0898
     sll $v1, $s3, 1
    addu $v1, $v1, $s3
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s3
    sll $t1, $v0, 2
    sll $a0, $s3, 3
    lui $v0, %hi(D_80151E48)
    addiu $v0, $v0, %lo(D_80151E48)
    addu $v1, $t1, $v0
    lui $at, %hi(D_801EF53B)
    addiu $at, $at, %lo(D_801EF53B)
    addu $at, $at, $a0
    lwl $a1, 0x0($at)
    lui $at, %hi(aire_tam_kept_places)
    addiu $at, $at, %lo(aire_tam_kept_places)
    addu $at, $at, $a0
    lwr $a1, 0x0($at)
    lui $at, %hi(D_801EF53F)
    addiu $at, $at, %lo(D_801EF53F)
    addu $at, $at, $a0
    lwl $a2, 0x0($at)
    lui $at, %hi(D_801EF53C)
    addiu $at, $at, %lo(D_801EF53C)
    addu $at, $at, $a0
    lwr $a2, 0x0($at)
    swl $a1, 0x3($v1)
    swr $a1, 0x0($v1)
    swl $a2, 0x7($v1)
    swr $a2, 0x4($v1)
    addiu $v0, $v0, -0x8
    addu $v0, $t1, $v0
    lui $at, %hi(D_801EF58B)
    addiu $at, $at, %lo(D_801EF58B)
    addu $at, $at, $a0
    lwl $v1, 0x0($at)
    lui $at, %hi(aire_tam_kept_turns)
    addiu $at, $at, %lo(aire_tam_kept_turns)
    addu $at, $at, $a0
    lwr $v1, 0x0($at)
    lui $at, %hi(D_801EF58F)
    addiu $at, $at, %lo(D_801EF58F)
    addu $at, $at, $a0
    lwl $a1, 0x0($at)
    lui $at, %hi(D_801EF58C)
    addiu $at, $at, %lo(D_801EF58C)
    addu $at, $at, $a0
    lwr $a1, 0x0($at)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a1, 0x7($v0)
    swr $a1, 0x4($v0)
    lui $at, %hi(aire_tam_kept_flags)
    addiu $at, $at, %lo(aire_tam_kept_flags)
    addu $at, $at, $s3
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x10
    bne $v0, $zero, .L801B0848
     nop
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $t1
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0xEF
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $t1
    sb $v0, 0x0($at)
.L801B0848:
    lui $at, %hi(aire_tam_kept_flags)
    addiu $at, $at, %lo(aire_tam_kept_flags)
    addu $at, $at, $s3
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B0894
     addiu $v0, $zero, -0x1
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $t1
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0xFE
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $t1
    sb $v0, 0x0($at)
    addiu $v0, $zero, -0x1
.L801B0894:
    sh $v0, 0x0($s2)
.L801B0898:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B08A8:
    lw $ra, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop
