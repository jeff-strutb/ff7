# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wep4 801B164C RunAireTamMinusSparks
# WHAT IT DOES: Runs the electric sparks on the side of negative x.
# HOW: Draws the sparks that are in use, moves them, slows them by an eighth a frame and frees them after 8 pictures. From frame 32 to 111 two new
#      ones a frame start at the ninth body part of the attacker and two at the eleventh, at random places around them, and fly toward negative x and
#      down. All stand at the depth of the attacker: the random depth is written to the place, which is then replaced, and not to the shift it is
#      worked out from. It ends after frame 118. While the battle is paused the sparks are drawn but do not move.
# Entry: nothing; the running task holds the number of its list. Exit: the packet pointer moves on.
.section .text.RunAireTamMinusSparks, "ax", @progbits
.globl RunAireTamMinusSparks
RunAireTamMinusSparks:
    addiu $sp, $sp, -0x88
    ori $a1, $zero, 0x8
    addiu $a2, $sp, 0x10
    sw $s1, 0x6C($sp)
    addiu $s1, $sp, 0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x80($sp)
    sw $s5, 0x7C($sp)
    sw $s4, 0x78($sp)
    sw $s3, 0x74($sp)
    sw $s2, 0x70($sp)
    sw $s0, 0x68($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lh $v1, 0x1C($s4)
    lui $a0, %hi(aire_tam_user)
    lw $a0, %lo(aire_tam_user)($a0)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 5
    lui $v0, %hi(aire_tam_particles)
    addiu $v0, $v0, %lo(aire_tam_particles)
    jal GetActorBonePosition
     addu $s3, $v1, $v0
    ori $a1, $zero, 0xA
    addiu $a2, $sp, 0x18
    lui $a0, %hi(aire_tam_user)
    lw $a0, %lo(aire_tam_user)($a0)
    jal GetActorBonePosition
     addu $s0, $s3, $zero
    ori $v0, $zero, 0x800
    sh $zero, 0x20($sp)
    sh $v0, 0x22($sp)
    sh $zero, 0x24($sp)
.L801B16E8:
    lh $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L801B1838
     nop
    lhu $v0, 0x2($s0)
    nop
    lui $at, %hi(D_801D4F2C)
    sh $v0, %lo(D_801D4F2C)($at)
    lh $v1, 0x10($s0)
    nop
    andi $v0, $v1, 0x1
    beq $v0, $zero, .L801B172C
     nop
    lui $v0, %hi(D_801ECF88)
    lhu $v0, %lo(D_801ECF88)($v0)
    j .L801B173C
     addu $v0, $v0, $v1
.L801B172C:
    lui $v0, %hi(D_801ECF88)
    lhu $v0, %lo(D_801ECF88)($v0)
    nop
    subu $v0, $v0, $v1
.L801B173C:
    sh $v0, 0x8($s0)
    addiu $a0, $sp, 0x20
    jal RotMatrix
     addu $a1, $s1, $zero
    addu $a0, $s1, $zero
    lh $v0, 0x16($s0)
    addiu $a1, $sp, 0x48
    sw $v0, 0x50($sp)
    sw $v0, 0x4C($sp)
    jal ScaleMatrix
     sw $v0, 0x48($sp)
    addiu $a0, $s0, 0x4
    lhu $a1, 0x16($s0)
    addu $a2, $s1, $zero
    sll $a1, $a1, 16
    sra $a1, $a1, 19
    jal PlaceBillboard
     subu $a1, $zero, $a1
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $a0, %hi(aire_tam_minus_spark_request)
    addiu $a0, $a0, %lo(aire_tam_minus_spark_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(aire_tam_packet_pointer)
    lw $a3, %lo(aire_tam_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(aire_tam_packet_pointer)
    sw $v0, %lo(aire_tam_packet_pointer)($at)
    bne $v1, $zero, .L801B1838
     nop
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lhu $a0, 0xE($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lhu $v1, 0xC($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s0)
    sll $v0, $v1, 16
    sra $v0, $v0, 19
    lhu $a0, 0xE($s0)
    subu $v1, $v1, $v0
    sh $v1, 0xC($s0)
    lh $v1, 0x2($s0)
    sll $v0, $a0, 16
    sra $v0, $v0, 19
    subu $a0, $a0, $v0
    slti $v1, $v1, 0x7
    bne $v1, $zero, .L801B1828
     sh $a0, 0xE($s0)
    sh $zero, 0x0($s0)
.L801B1828:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B1838:
    addiu $s0, $s0, 0x18
    addiu $v0, $s3, 0x960
    slt $v0, $s0, $v0
    bne $v0, $zero, .L801B16E8
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1CB8
     nop
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x76
    bne $v0, $zero, .L801B1878
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B1878:
    lhu $v1, 0x2($s4)
    nop
    addiu $v0, $v1, -0x20
    sltiu $v0, $v0, 0x50
    beq $v0, $zero, .L801B1CA8
     sll $v0, $v1, 16
    sra $s2, $v0, 20
    bne $s2, $zero, .L801B18A0
     ori $s5, $zero, 0x1900
    ori $s2, $zero, 0x1
.L801B18A0:
    slti $v0, $s2, 0x2
    bne $v0, $zero, .L801B18B0
     nop
    ori $s2, $zero, 0x2
.L801B18B0:
    blez $s2, .L801B1AB8
     addu $s1, $zero, $zero
    addu $v1, $zero, $zero
.L801B18BC:
    addu $a0, $s3, $zero
.L801B18C0:
    lh $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L801B18E4
     slti $v0, $v1, 0x64
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x64
    bne $v0, $zero, .L801B18C0
     addiu $a0, $a0, 0x18
    slti $v0, $v1, 0x64
.L801B18E4:
    beq $v0, $zero, .L801B1AB8
     sll $s0, $v1, 1
    addu $s0, $s0, $v1
    sll $s0, $s0, 3
    addu $s0, $s0, $s3
    ori $v0, $zero, 0x1
    sh $v0, 0x0($s0)
    jal func_80042DA8
     sh $zero, 0x2($s0)
    lui $v1, 0x7728
    ori $v1, $v1, 0x773
    mult $v0, $v1
    lhu $a1, 0x10($sp)
    sra $v1, $v0, 31
    addiu $a1, $a1, 0x2BC
    mfhi $t0
    sra $a0, $t0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    subu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x4($s0)
    lui $v1, 0x5D9F
    ori $v1, $v1, 0x7391
    mult $v0, $v1
    lhu $a1, 0x12($sp)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x384
    mfhi $t0
    sra $a0, $t0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x6($s0)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $t0
    sra $a0, $t0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x2BC
    jal func_80042DA8
     sh $v0, 0x8($s0)
    lui $v1, 0x94F
    ori $v1, $v1, 0x2095
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $t0
    sra $a0, $t0, 1
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1E
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0xC($s0)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $t0
    sra $a0, $t0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1C
    jal func_80042DA8
     sh $v0, 0xE($s0)
    lui $v1, 0x2E8B
    ori $v1, $v1, 0xA2E9
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $t0
    sra $a0, $t0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xB00
    mult $s5, $v0
    addiu $s1, $s1, 0x1
    mflo $t0
    sra $v0, $t0, 12
    sh $v0, 0x16($s0)
    slt $v0, $s1, $s2
    bne $v0, $zero, .L801B18BC
     addu $v1, $zero, $zero
.L801B1AB8:
    blez $s2, .L801B1CA8
     addu $s1, $zero, $zero
    addu $v1, $zero, $zero
.L801B1AC4:
    addu $a0, $s3, $zero
.L801B1AC8:
    lh $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L801B1AEC
     slti $v0, $v1, 0x64
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x64
    bne $v0, $zero, .L801B1AC8
     addiu $a0, $a0, 0x18
    slti $v0, $v1, 0x64
.L801B1AEC:
    beq $v0, $zero, .L801B1CA8
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $s0, $v0, $s3
    ori $v0, $zero, 0x1
    sh $v0, 0x0($s0)
    jal func_80042DA8
     sh $zero, 0x2($s0)
    lui $v1, 0x7CD4
    ori $v1, $v1, 0x9A17
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $t0
    sra $a0, $t0, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lhu $a0, 0x18($sp)
    subu $v0, $v0, $v1
    subu $a0, $a0, $v0
    addiu $a0, $a0, 0x7D0
    jal func_80042DA8
     sh $a0, 0x4($s0)
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    mult $v0, $v1
    lhu $a2, 0x1A($sp)
    sra $v1, $v0, 31
    addiu $a2, $a2, -0x258
    mfhi $t0
    sra $a1, $t0, 7
    subu $a1, $a1, $v1
    sll $a0, $a1, 2
    addu $a0, $a0, $a1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a2, $a2, $v0
    jal func_80042DA8
     sh $a2, 0x6($s0)
    lui $v1, 0x91A2
    ori $v1, $v1, 0xB3C5
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $t0
    addu $a0, $t0, $v0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 5
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x2BC
    jal func_80042DA8
     sh $v0, 0x8($s0)
    lui $v1, 0x9C09
    ori $v1, $v1, 0xC09D
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $t0
    addu $v1, $t0, $v0
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x3C
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0xC($s0)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $t0
    sra $a0, $t0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1C
    jal func_80042DA8
     sh $v0, 0xE($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1C7C
     sra $v0, $v0, 11
    addiu $v0, $v1, 0x7FF
    sra $v0, $v0, 11
.L801B1C7C:
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0xA00
    mult $s5, $v0
    addiu $s1, $s1, 0x1
    mflo $t0
    sra $v0, $t0, 12
    sh $v0, 0x16($s0)
    slt $v0, $s1, $s2
    bne $v0, $zero, .L801B1AC4
     addu $v1, $zero, $zero
.L801B1CA8:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B1CB8:
    lw $ra, 0x80($sp)
    lw $s5, 0x7C($sp)
    lw $s4, 0x78($sp)
    lw $s3, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine m_wep4 801B1CE0 RunAireTamPlusSparks
# WHAT IT DOES: Runs the electric sparks on the side of positive x.
# HOW: Draws the sparks that are in use, moves them, slows them by an eighth a frame and frees them after 8 pictures. From frame 32 to 111 two new
#      ones a frame start at the 22nd body part of the attacker and two at the 24th, at random places around them, and fly toward positive x and
#      down. All stand at the depth of the attacker: the random depth is written to the place, which is then replaced, and not to the shift it is
#      worked out from. It ends after frame 118. While the battle is paused the sparks are drawn but do not move.
# Entry: nothing; the running task holds the number of its list. Exit: the packet pointer moves on.
.section .text.RunAireTamPlusSparks, "ax", @progbits
.globl RunAireTamPlusSparks
RunAireTamPlusSparks:
    addiu $sp, $sp, -0x50
    ori $a1, $zero, 0x15
    addiu $a2, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x48($sp)
    sw $s5, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lh $v1, 0x1C($s4)
    lui $a0, %hi(aire_tam_user)
    lw $a0, %lo(aire_tam_user)($a0)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 5
    lui $v0, %hi(aire_tam_particles)
    addiu $v0, $v0, %lo(aire_tam_particles)
    jal GetActorBonePosition
     addu $s3, $v1, $v0
    ori $a1, $zero, 0x17
    addiu $a2, $sp, 0x18
    lui $a0, %hi(aire_tam_user)
    lw $a0, %lo(aire_tam_user)($a0)
    jal GetActorBonePosition
     addu $s0, $s3, $zero
.L801B1D68:
    lh $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L801B1E80
     nop
    lhu $v0, 0x2($s0)
    nop
    lui $at, %hi(D_801D4F38)
    sh $v0, %lo(D_801D4F38)($at)
    lh $v1, 0x10($s0)
    nop
    andi $v0, $v1, 0x1
    beq $v0, $zero, .L801B1DAC
     nop
    lui $v0, %hi(D_801ECF88)
    lhu $v0, %lo(D_801ECF88)($v0)
    j .L801B1DBC
     addu $v0, $v0, $v1
.L801B1DAC:
    lui $v0, %hi(D_801ECF88)
    lhu $v0, %lo(D_801ECF88)($v0)
    nop
    subu $v0, $v0, $v1
.L801B1DBC:
    sh $v0, 0x8($s0)
    lhu $a2, 0x16($s0)
    addiu $a0, $s0, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $a0, %hi(aire_tam_plus_spark_request)
    addiu $a0, $a0, %lo(aire_tam_plus_spark_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(aire_tam_packet_pointer)
    lw $a3, %lo(aire_tam_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(aire_tam_packet_pointer)
    sw $v0, %lo(aire_tam_packet_pointer)($at)
    bne $v1, $zero, .L801B1E80
     nop
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lhu $a0, 0xE($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lhu $v1, 0xC($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s0)
    sll $v0, $v1, 16
    sra $v0, $v0, 19
    lhu $a0, 0xE($s0)
    subu $v1, $v1, $v0
    sh $v1, 0xC($s0)
    lh $v1, 0x2($s0)
    sll $v0, $a0, 16
    sra $v0, $v0, 19
    subu $a0, $a0, $v0
    slti $v1, $v1, 0x7
    bne $v1, $zero, .L801B1E70
     sh $a0, 0xE($s0)
    sh $zero, 0x0($s0)
.L801B1E70:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B1E80:
    addiu $s0, $s0, 0x18
    addiu $v0, $s3, 0x960
    slt $v0, $s0, $v0
    bne $v0, $zero, .L801B1D68
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B22F8
     nop
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x76
    bne $v0, $zero, .L801B1EC0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B1EC0:
    lhu $v1, 0x2($s4)
    nop
    addiu $v0, $v1, -0x20
    sltiu $v0, $v0, 0x50
    beq $v0, $zero, .L801B22E8
     sll $v0, $v1, 16
    sra $s2, $v0, 20
    bne $s2, $zero, .L801B1EE8
     ori $s5, $zero, 0x1900
    ori $s2, $zero, 0x1
.L801B1EE8:
    slti $v0, $s2, 0x2
    bne $v0, $zero, .L801B1EF8
     nop
    ori $s2, $zero, 0x2
.L801B1EF8:
    blez $s2, .L801B20FC
     addu $s1, $zero, $zero
    addu $v1, $zero, $zero
.L801B1F04:
    addu $a0, $s3, $zero
.L801B1F08:
    lh $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L801B1F2C
     slti $v0, $v1, 0x64
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x64
    bne $v0, $zero, .L801B1F08
     addiu $a0, $a0, 0x18
    slti $v0, $v1, 0x64
.L801B1F2C:
    beq $v0, $zero, .L801B20FC
     sll $s0, $v1, 1
    addu $s0, $s0, $v1
    sll $s0, $s0, 3
    addu $s0, $s0, $s3
    ori $v0, $zero, 0x1
    sh $v0, 0x0($s0)
    jal func_80042DA8
     sh $zero, 0x2($s0)
    lui $v1, 0x7728
    ori $v1, $v1, 0x773
    mult $v0, $v1
    lhu $a1, 0x10($sp)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x2BC
    mfhi $t0
    sra $a0, $t0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x4($s0)
    lui $v1, 0x5D9F
    ori $v1, $v1, 0x7391
    mult $v0, $v1
    lhu $a1, 0x12($sp)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x384
    mfhi $t0
    sra $a0, $t0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x6($s0)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $t0
    sra $a0, $t0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x2BC
    jal func_80042DA8
     sh $v0, 0x8($s0)
    lui $v1, 0x94F
    ori $v1, $v1, 0x2095
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $t0
    sra $a0, $t0, 1
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1E
    jal func_80042DA8
     sh $v0, 0xC($s0)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $t0
    sra $a0, $t0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1C
    jal func_80042DA8
     sh $v0, 0xE($s0)
    lui $v1, 0x2E8B
    ori $v1, $v1, 0xA2E9
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $t0
    sra $a0, $t0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xB00
    mult $s5, $v0
    addiu $s1, $s1, 0x1
    mflo $t0
    sra $v0, $t0, 12
    sh $v0, 0x16($s0)
    slt $v0, $s1, $s2
    bne $v0, $zero, .L801B1F04
     addu $v1, $zero, $zero
.L801B20FC:
    blez $s2, .L801B22E8
     addu $s1, $zero, $zero
    addu $v1, $zero, $zero
.L801B2108:
    addu $a0, $s3, $zero
.L801B210C:
    lh $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L801B2130
     slti $v0, $v1, 0x64
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x64
    bne $v0, $zero, .L801B210C
     addiu $a0, $a0, 0x18
    slti $v0, $v1, 0x64
.L801B2130:
    beq $v0, $zero, .L801B22E8
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $s0, $v0, $s3
    ori $v0, $zero, 0x1
    sh $v0, 0x0($s0)
    jal func_80042DA8
     sh $zero, 0x2($s0)
    lui $v1, 0x7CD4
    ori $v1, $v1, 0x9A17
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $t0
    sra $a0, $t0, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lhu $a0, 0x18($sp)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x7D0
    jal func_80042DA8
     sh $a0, 0x4($s0)
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    mult $v0, $v1
    lhu $a2, 0x1A($sp)
    sra $v1, $v0, 31
    addiu $a2, $a2, -0x258
    mfhi $t0
    sra $a1, $t0, 7
    subu $a1, $a1, $v1
    sll $a0, $a1, 2
    addu $a0, $a0, $a1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a2, $a2, $v0
    jal func_80042DA8
     sh $a2, 0x6($s0)
    lui $v1, 0x91A2
    ori $v1, $v1, 0xB3C5
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $t0
    addu $a0, $t0, $v0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 5
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x2BC
    jal func_80042DA8
     sh $v0, 0x8($s0)
    lui $v1, 0x9C09
    ori $v1, $v1, 0xC09D
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $t0
    addu $v1, $t0, $v0
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x3C
    jal func_80042DA8
     sh $v0, 0xC($s0)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $t0
    sra $a0, $t0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1C
    jal func_80042DA8
     sh $v0, 0xE($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B22BC
     sra $v0, $v0, 11
    addiu $v0, $v1, 0x7FF
    sra $v0, $v0, 11
.L801B22BC:
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0xA00
    mult $s5, $v0
    addiu $s1, $s1, 0x1
    mflo $t0
    sra $v0, $t0, 12
    sh $v0, 0x16($s0)
    slt $v0, $s1, $s2
    bne $v0, $zero, .L801B2108
     addu $v1, $zero, $zero
.L801B22E8:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B22F8:
    lw $ra, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_wep4 801B2320 RunAireTamSmoke
# WHAT IT DOES: Runs the smoke that comes out on both sides.
# HOW: Draws the puffs that are in use, moves them, slows them by a sixteenth a frame and frees them after 16 pictures. From frame 1 to 76 one to
#      three new puffs a frame start on each side, 400 to 3000 units from the middle of the stage and 400 above the middle of the attacker, and fly
#      outward and down. It ends after frame 91. While the battle is paused the puffs are drawn but do not move.
# Entry: nothing; the running task holds the number of its list. Exit: the packet pointer moves on.
.section .text.RunAireTamSmoke, "ax", @progbits
.globl RunAireTamSmoke
RunAireTamSmoke:
    addiu $sp, $sp, -0x40
    sw $s1, 0x24($sp)
    addu $s1, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    addu $s5, $v0, $v1
    lh $v1, 0x1C($s5)
    lui $s2, %hi(D_801D4F44)
    addiu $s2, $s2, %lo(D_801D4F44)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 5
    lui $v0, %hi(aire_tam_particles)
    addiu $v0, $v0, %lo(aire_tam_particles)
    addu $s3, $v1, $v0
    addu $s0, $s3, $zero
.L801B2390:
    lh $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L801B248C
     addiu $a0, $s0, 0x4
    lhu $v0, 0x2($s0)
    nop
    sh $v0, 0x0($s2)
    lhu $a2, 0x16($s0)
    nop
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s2, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(aire_tam_packet_pointer)
    lw $a3, %lo(aire_tam_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(aire_tam_packet_pointer)
    sw $v0, %lo(aire_tam_packet_pointer)($at)
    bne $v1, $zero, .L801B248C
     nop
    lhu $v0, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s0)
    lhu $v0, 0x8($s0)
    lhu $a0, 0x10($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0xC($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x8($s0)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    lhu $a0, 0xE($s0)
    subu $v1, $v1, $v0
    sh $v1, 0xC($s0)
    lh $v1, 0x2($s0)
    sll $v0, $a0, 16
    sra $v0, $v0, 20
    subu $a0, $a0, $v0
    sll $v0, $a1, 16
    sra $v0, $v0, 20
    subu $a1, $a1, $v0
    slti $v1, $v1, 0xF
    sh $a0, 0xE($s0)
    bne $v1, $zero, .L801B247C
     sh $a1, 0x10($s0)
    sh $zero, 0x0($s0)
.L801B247C:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B248C:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x64
    bne $v0, $zero, .L801B2390
     addiu $s0, $s0, 0x18
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B28EC
     nop
    lh $v0, 0x2($s5)
    nop
    slti $v0, $v0, 0x5B
    bne $v0, $zero, .L801B24C8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B24C8:
    lhu $v1, 0x2($s5)
    nop
    addiu $v0, $v1, -0x1
    sltiu $v0, $v0, 0x4C
    beq $v0, $zero, .L801B28DC
     sll $v0, $v1, 16
    sra $s2, $v0, 19
    bne $s2, $zero, .L801B24F0
     ori $s6, $zero, 0x1900
    ori $s2, $zero, 0x1
.L801B24F0:
    slti $v0, $s2, 0x3
    bne $v0, $zero, .L801B2500
     nop
    ori $s2, $zero, 0x3
.L801B2500:
    blez $s2, .L801B26EC
     addu $s1, $zero, $zero
    lui $s4, %hi(D_801ECF86)
    addiu $s4, $s4, %lo(D_801ECF86)
    addu $v1, $zero, $zero
.L801B2514:
    addu $a0, $s3, $zero
.L801B2518:
    lh $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L801B253C
     slti $v0, $v1, 0x64
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x64
    bne $v0, $zero, .L801B2518
     addiu $a0, $a0, 0x18
    slti $v0, $v1, 0x64
.L801B253C:
    beq $v0, $zero, .L801B26EC
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $s0, $v0, $s3
    ori $v0, $zero, 0x1
    sh $v0, 0x0($s0)
    jal func_80042DA8
     sh $zero, 0x2($s0)
    lui $v1, 0x64D3
    ori $v1, $v1, 0x19FF
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $t0
    sra $a0, $t0, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 6
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x190
    sh $v0, 0x4($s0)
    lhu $v0, 0x0($s4)
    nop
    addiu $v0, $v0, -0x190
    jal func_80042DA8
     sh $v0, 0x6($s0)
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    mult $v0, $v1
    lhu $a2, 0x2($s4)
    sra $v1, $v0, 31
    addiu $a2, $a2, -0x96
    mfhi $t0
    sra $a1, $t0, 5
    subu $a1, $a1, $v1
    sll $a0, $a1, 2
    addu $a0, $a0, $a1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $a2, $a2, $v0
    jal func_80042DA8
     sh $a2, 0x8($s0)
    lui $v1, 0x94F
    ori $v1, $v1, 0x2095
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $t0
    sra $a0, $t0, 1
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1E
    jal func_80042DA8
     sh $v0, 0xC($s0)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $t0
    sra $a0, $t0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xA0
    jal func_80042DA8
     sh $v0, 0xE($s0)
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $t0
    addu $a0, $t0, $v0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x14
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0x10($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B26C0
     sra $v0, $v0, 11
    addiu $v0, $v1, 0x7FF
    sra $v0, $v0, 11
.L801B26C0:
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0xB00
    mult $s6, $v0
    addiu $s1, $s1, 0x1
    mflo $t0
    sra $v0, $t0, 12
    sh $v0, 0x16($s0)
    slt $v0, $s1, $s2
    bne $v0, $zero, .L801B2514
     addu $v1, $zero, $zero
.L801B26EC:
    blez $s2, .L801B28DC
     addu $s1, $zero, $zero
    lui $s4, %hi(D_801ECF86)
    addiu $s4, $s4, %lo(D_801ECF86)
    addu $v1, $zero, $zero
.L801B2700:
    addu $a0, $s3, $zero
.L801B2704:
    lh $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L801B2728
     slti $v0, $v1, 0x64
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x64
    bne $v0, $zero, .L801B2704
     addiu $a0, $a0, 0x18
    slti $v0, $v1, 0x64
.L801B2728:
    beq $v0, $zero, .L801B28DC
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $s0, $v0, $s3
    ori $v0, $zero, 0x1
    sh $v0, 0x0($s0)
    jal func_80042DA8
     sh $zero, 0x2($s0)
    lui $v1, 0x64D3
    ori $v1, $v1, 0x19FF
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $t0
    sra $a0, $t0, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 6
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x190
    subu $v0, $zero, $v0
    sh $v0, 0x4($s0)
    lhu $v0, 0x0($s4)
    nop
    addiu $v0, $v0, -0x190
    jal func_80042DA8
     sh $v0, 0x6($s0)
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    mult $v0, $v1
    lhu $a2, 0x2($s4)
    sra $v1, $v0, 31
    addiu $a2, $a2, 0x96
    mfhi $t0
    sra $a1, $t0, 5
    subu $a1, $a1, $v1
    sll $a0, $a1, 2
    addu $a0, $a0, $a1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    subu $a2, $a2, $v0
    jal func_80042DA8
     sh $a2, 0x8($s0)
    lui $v1, 0x94F
    ori $v1, $v1, 0x2095
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $t0
    sra $a0, $t0, 1
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1E
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0xC($s0)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $t0
    sra $a0, $t0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xA0
    jal func_80042DA8
     sh $v0, 0xE($s0)
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $t0
    addu $a0, $t0, $v0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x14
    jal func_80042DA8
     sh $v0, 0x10($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B28B0
     sra $v0, $v0, 11
    addiu $v0, $v1, 0x7FF
    sra $v0, $v0, 11
.L801B28B0:
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0xB00
    mult $s6, $v0
    addiu $s1, $s1, 0x1
    mflo $t0
    sra $v0, $t0, 12
    sh $v0, 0x16($s0)
    slt $v0, $s1, $s2
    bne $v0, $zero, .L801B2700
     addu $v1, $zero, $zero
.L801B28DC:
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
.L801B28EC:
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

# @routine m_wep4 801B2918 AireTamUnusedPuffDraw
# WHAT IT DOES: Moves and draws one sprite that slows down.
# HOW: The sprite faces the camera. It loses a sixteenth of its speed each frame and ends after 15 frames. While the battle is paused it is drawn but
#      does not move. Nothing known starts it.
# Entry: nothing; the running task is the sprite, valueC its size. Exit: the packet pointer moves on.
.section .text.AireTamUnusedPuffDraw, "ax", @progbits
.globl AireTamUnusedPuffDraw
AireTamUnusedPuffDraw:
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
    lhu $v0, 0x2($s1)
    lui $s0, %hi(D_801D4F50)
    addiu $s0, $s0, %lo(D_801D4F50)
    sh $v0, 0x0($s0)
    lhu $a2, 0x14($s1)
    addiu $a0, $s1, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(aire_tam_packet_pointer)
    lw $a3, %lo(aire_tam_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(aire_tam_packet_pointer)
    sw $v0, %lo(aire_tam_packet_pointer)($at)
    slti $v1, $v1, 0xF
    bne $v1, $zero, .L801B29A8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B29A8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2A34
     nop
    lhu $a2, 0x2($s1)
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0xE($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s1)
    lhu $v0, 0x8($s1)
    lhu $a0, 0x10($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s1)
    lhu $v1, 0xC($s1)
    addiu $a2, $a2, 0x1
    sh $a2, 0x2($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x8($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    lhu $a0, 0xE($s1)
    subu $v1, $v1, $v0
    sh $v1, 0xC($s1)
    lhu $v1, 0x10($s1)
    sll $v0, $a0, 16
    sra $v0, $v0, 20
    subu $a0, $a0, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    subu $v1, $v1, $v0
    sh $a0, 0xE($s1)
    sh $v1, 0x10($s1)
.L801B2A34:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
