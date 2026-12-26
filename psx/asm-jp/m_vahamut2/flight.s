# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut2 801B7340 MoveNeoBahamut
# WHAT IT DOES: Moves the summon through its flight.
# HOW: In frame 207 the battle is told to bring in the summon, turned to the targets. For 110 frames it rises from below the sea of clouds. It hangs
#      there for 112, then goes back 8000 in 15 frames, and its mouth goes with it. After 74 more the battle is told to take it away. The place is
#      kept in the summon's own space and turned into the battle's in every frame.
# Entry: nothing; the running task counts the frames. Exit: the place of the summon and of its mouth (neo_bahamut_mouth).
.section .text.MoveNeoBahamut, "ax", @progbits
.globl MoveNeoBahamut
MoveNeoBahamut:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B75F4
     addu $s2, $v0, $v1
    lh $s1, 0x2($s2)
    nop
    slti $v0, $s1, 0xCF
    beq $v0, $zero, .L801B7394
     addu $v1, $s1, $zero
    j .L801B75F0
     addiu $v0, $v1, 0x1
.L801B7394:
    addiu $s1, $s1, -0xCF
    slti $v0, $s1, 0x6E
    beq $v0, $zero, .L801B7498
     nop
    bne $s1, $zero, .L801B743C
     lui $v1, 0x94F
    jal NewEffectMessage
     ori $a0, $zero, 0x1
    lui $a0, %hi(neo_bahamut_space)
    addiu $a0, $a0, %lo(neo_bahamut_space)
    lui $a1, %hi(neo_bahamut_flight_place)
    addiu $a1, $a1, %lo(neo_bahamut_flight_place)
    lui $a2, %hi(neo_bahamut_flight_work)
    lw $a2, %lo(neo_bahamut_flight_work)($a2)
    jal ApplyMatrixSV
     addu $s0, $v0, $zero
    lui $a0, %hi(neo_bahamut_flight_work)
    lw $a0, %lo(neo_bahamut_flight_work)($a0)
    lui $v1, %hi(D_801EEDEC)
    lhu $v1, %lo(D_801EEDEC)($v1)
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x2($a0)
    lui $v1, %hi(D_801EEDF0)
    lhu $v1, %lo(D_801EEDF0)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s0)
    lhu $v0, 0x4($a0)
    lui $v1, %hi(D_801EEDF4)
    lhu $v1, %lo(D_801EEDF4)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    lui $v0, %hi(D_801EEDD2)
    lhu $v0, %lo(D_801EEDD2)($v0)
    nop
    addiu $v0, $v0, 0x800
    sh $v0, 0x10($s0)
    lui $v1, 0x94F
.L801B743C:
    ori $v1, $v1, 0x2095
    sll $v0, $s1, 12
    mult $v0, $v1
    ori $a1, $zero, 0x3E0
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 2
    jal EaseNeoBahamutValue
     subu $a0, $a0, $v0
    addu $v1, $v0, $zero
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 6
    sra $v0, $v0, 12
    addiu $v0, $v0, -0x2710
    lui $at, %hi(D_801EF49E)
    sh $v0, %lo(D_801EF49E)($at)
    j .L801B7570
     nop
.L801B7498:
    addiu $s1, $s1, -0x6E
    slti $v0, $s1, 0x70
    bne $v0, $zero, .L801B7570
     addiu $s1, $s1, -0x70
    slti $v0, $s1, 0xF
    beq $v0, $zero, .L801B7544
     lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    sll $v0, $s1, 12
    mult $v0, $v1
    ori $a1, $zero, 0x1C0
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 3
    sra $v0, $v0, 31
    jal EaseNeoBahamutValue
     subu $a0, $a0, $v0
    addu $v1, $v0, $zero
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $a0, $v0, -0x2710
    ori $v1, $zero, 0x4B0
    lui $at, %hi(D_801EF49E)
    sh $v1, %lo(D_801EF49E)($at)
    addiu $v1, $zero, -0x5DC
    addiu $v0, $v0, -0x1D4C
    lui $at, %hi(neo_bahamut_flight_place)
    sh $zero, %lo(neo_bahamut_flight_place)($at)
    lui $at, %hi(neo_bahamut_mouth)
    sh $zero, %lo(neo_bahamut_mouth)($at)
    lui $at, %hi(D_801EEDFA)
    sh $v1, %lo(D_801EEDFA)($at)
    lui $at, %hi(D_801EF4A0)
    sh $a0, %lo(D_801EF4A0)($at)
    lui $at, %hi(D_801EEDFC)
    sh $v0, %lo(D_801EEDFC)($at)
    j .L801B7570
     nop
.L801B7544:
    addiu $s1, $s1, -0xF
    slti $v0, $s1, 0x4B
    bne $v0, $zero, .L801B7560
     ori $v0, $zero, 0x4A
    addiu $v0, $zero, -0x1
    j .L801B75F4
     sh $v0, 0x0($s2)
.L801B7560:
    bne $s1, $v0, .L801B7570
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x2
.L801B7570:
    lui $a0, %hi(neo_bahamut_space)
    addiu $a0, $a0, %lo(neo_bahamut_space)
    lui $a2, %hi(neo_bahamut_flight_work)
    lw $a2, %lo(neo_bahamut_flight_work)($a2)
    lui $a1, %hi(neo_bahamut_flight_place)
    addiu $a1, $a1, %lo(neo_bahamut_flight_place)
    jal ApplyMatrixSV
     nop
    lui $a0, %hi(neo_bahamut_flight_work)
    lw $a0, %lo(neo_bahamut_flight_work)($a0)
    lui $v1, %hi(D_801EEDEC)
    lhu $v1, %lo(D_801EEDEC)($v1)
    lhu $v0, 0x0($a0)
    lui $a1, %hi(neo_bahamut_actor)
    lw $a1, %lo(neo_bahamut_actor)($a1)
    addu $v0, $v0, $v1
    sh $v0, 0x168($a1)
    lhu $v0, 0x2($a0)
    lui $v1, %hi(D_801EEDF0)
    lhu $v1, %lo(D_801EEDF0)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x16A($a1)
    lhu $v0, 0x4($a0)
    lui $v1, %hi(D_801EEDF4)
    lhu $v1, %lo(D_801EEDF4)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x16C($a1)
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
.L801B75F0:
    sh $v0, 0x2($s2)
.L801B75F4:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
