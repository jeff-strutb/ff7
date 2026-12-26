# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut0 801B7320 MoveBahamutZeroTask
# WHAT IT DOES: Moves the summon through its flight.
# HOW: In frame 264 the battle is told to bring in the summon, very small. It flies for 25 frames and grows to an eighth of its size, then
#      turns half round over 20 frames and gets slower. For 50 frames it stands at its full size. For the next 120 it is lit
#      white and goes clear and solid by turns, small again in the first 45 of them. After 15 more it stands tilted at another
#      place for 35 frames, and the battle is told to take it away.
# Entry: nothing; the running task counts the frames. Exit: place, turn, size and light of the summon.
.section .text.MoveBahamutZeroTask, "ax", @progbits
.globl MoveBahamutZeroTask
MoveBahamutZeroTask:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s3, %hi(D_80153BB8)
    addiu $s3, $s3, %lo(D_80153BB8)
    sw $ra, 0x20($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B7900
     sw $s0, 0x10($sp)
    lh $s1, 0x2($s2)
    nop
    slti $v0, $s1, 0x108
    bne $v0, $zero, .L801B7880
     addiu $s1, $s1, -0x108
    slti $v0, $s1, 0x19
    beq $v0, $zero, .L801B7514
     nop
    bne $s1, $zero, .L801B7420
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x1
    lui $a0, %hi(bahamut_zero_space)
    addiu $a0, $a0, %lo(bahamut_zero_space)
    lui $a1, %hi(bahamut_zero_flight_place)
    addiu $a1, $a1, %lo(bahamut_zero_flight_place)
    lui $a2, %hi(bahamut_zero_flight_work)
    lw $a2, %lo(bahamut_zero_flight_work)($a2)
    jal ApplyMatrixSV
     addu $s0, $v0, $zero
    lui $a0, %hi(bahamut_zero_flight_work)
    lw $a0, %lo(bahamut_zero_flight_work)($a0)
    lui $v1, %hi(D_801FC8D4)
    lhu $v1, %lo(D_801FC8D4)($v1)
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x2($a0)
    lui $v1, %hi(D_801FC8D8)
    lhu $v1, %lo(D_801FC8D8)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s0)
    lhu $v0, 0x4($a0)
    lui $v1, %hi(D_801FC8DC)
    lhu $v1, %lo(D_801FC8DC)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    lui $v0, %hi(D_801FC8BA)
    lhu $v0, %lo(D_801FC8BA)($v0)
    nop
    sh $v0, 0x10($s0)
    ori $v0, $zero, 0x10
    lui $at, %hi(D_80153BBE)
    sh $v0, %lo(D_80153BBE)($at)
.L801B7420:
    lui $a0, %hi(bahamut_zero_flight_work)
    lw $a0, %lo(bahamut_zero_flight_work)($a0)
    ori $v0, $zero, 0x1000
    sh $v0, 0x2($a0)
    slti $v0, $s1, 0x2
    sh $zero, 0x4($a0)
    bne $v0, $zero, .L801B74D0
     sh $zero, 0x0($a0)
    jal RotMatrixYXZ
     addiu $a1, $a0, 0x8
    lui $a1, %hi(bahamut_zero_flight_work)
    lw $a1, %lo(bahamut_zero_flight_work)($a1)
    ori $v0, $zero, 0x28
    addiu $a0, $a1, 0x8
    addu $a2, $a1, $zero
    sh $v0, 0x0($a1)
    addiu $v0, $zero, -0xC8
    sh $v0, 0x2($a1)
    addiu $v0, $zero, -0x168
    jal ApplyMatrixSV
     sh $v0, 0x4($a1)
    lui $a1, %hi(bahamut_zero_flight_place)
    addiu $a1, $a1, %lo(bahamut_zero_flight_place)
    lui $a0, %hi(bahamut_zero_flight_work)
    lw $a0, %lo(bahamut_zero_flight_work)($a0)
    lhu $v0, 0x0($a1)
    lhu $v1, 0x0($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($a1)
    lui $v0, %hi(D_801FD08A)
    lhu $v0, %lo(D_801FD08A)($v0)
    lhu $v1, 0x2($a0)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_801FD08A)
    sh $v0, %lo(D_801FD08A)($at)
    lui $v0, %hi(D_801FD08C)
    lhu $v0, %lo(D_801FD08C)($v0)
    lhu $v1, 0x4($a0)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_801FD08C)
    sh $v0, %lo(D_801FD08C)($at)
.L801B74D0:
    lui $v0, 0x51EB
    ori $v0, $v0, 0x851F
    sll $v1, $s1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $a2, $v0, $v1
    sll $v0, $a2, 5
    subu $v0, $v0, $a2
    sll $v0, $v0, 4
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x10
    lui $at, %hi(D_80153BBE)
    sh $v0, %lo(D_80153BBE)($at)
    j .L801B7880
     nop
.L801B7514:
    addiu $s1, $s1, -0x19
    slti $v0, $s1, 0x37
    beq $v0, $zero, .L801B771C
     nop
    bne $s1, $zero, .L801B7538
     addu $s0, $s1, $zero
    ori $v0, $zero, 0x200
    lui $at, %hi(D_80153BBE)
    sh $v0, %lo(D_80153BBE)($at)
.L801B7538:
    slti $v0, $s1, 0xF
    beq $v0, $zero, .L801B7574
     lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    sll $v0, $s1, 12
    mult $v0, $v1
    addiu $a1, $zero, -0x1FF
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 3
    sra $v0, $v0, 31
    jal EaseBahamutZeroProgress
     subu $a0, $a0, $v0
    j .L801B760C
     nop
.L801B7574:
    addiu $s1, $s1, -0xF
    slti $v0, $s1, 0x14
    beq $v0, $zero, .L801B75C8
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $s1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $a2, $v0, $v1
    sll $v0, $a2, 11
    subu $v0, $zero, $v0
    lui $v1, %hi(D_801FC8BA)
    lhu $v1, %lo(D_801FC8BA)($v1)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_80153D1A)
    sh $v1, %lo(D_80153D1A)($at)
    j .L801B760C
     nop
.L801B75C8:
    addiu $s1, $s1, -0x14
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    sll $v0, $s1, 12
    mult $v0, $v1
    ori $a1, $zero, 0x1FF
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 3
    jal EaseBahamutZeroProgress
     subu $a0, $a0, $v0
    lui $v0, %hi(D_801FC8BA)
    lhu $v0, %lo(D_801FC8BA)($v0)
    nop
    addiu $v0, $v0, -0x800
    lui $at, %hi(D_80153D1A)
    sh $v0, %lo(D_80153D1A)($at)
.L801B760C:
    lui $a0, %hi(bahamut_zero_flight_work)
    lw $a0, %lo(bahamut_zero_flight_work)($a0)
    nop
    sh $zero, 0x4($a0)
    sh $zero, 0x0($a0)
    lhu $v0, 0x162($s3)
    lui $v1, %hi(D_801FC8BA)
    lhu $v1, %lo(D_801FC8BA)($v1)
    addiu $a1, $a0, 0x8
    subu $v0, $v0, $v1
    jal RotMatrixYXZ
     sh $v0, 0x2($a0)
    lui $a1, %hi(bahamut_zero_flight_work)
    lw $a1, %lo(bahamut_zero_flight_work)($a1)
    ori $v0, $zero, 0x28
    addiu $a0, $a1, 0x8
    addu $a2, $a1, $zero
    sh $v0, 0x0($a1)
    addiu $v0, $zero, -0xC8
    sh $v0, 0x2($a1)
    addiu $v0, $zero, -0x168
    jal ApplyMatrixSV
     sh $v0, 0x4($a1)
    lui $v1, 0x94F
    ori $v1, $v1, 0x2095
    sll $v0, $s0, 12
    mult $v0, $v1
    ori $a1, $zero, 0x2C0
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 1
    jal EaseBahamutZeroProgress
     subu $a0, $a0, $v0
    lui $a1, %hi(bahamut_zero_flight_work)
    lw $a1, %lo(bahamut_zero_flight_work)($a1)
    ori $v1, $zero, 0x1000
    lh $a0, 0x0($a1)
    subu $a2, $v1, $v0
    mult $a0, $a2
    lui $a0, %hi(bahamut_zero_flight_place)
    addiu $a0, $a0, %lo(bahamut_zero_flight_place)
    lhu $v1, 0x0($a0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x0($a0)
    lh $v0, 0x2($a1)
    nop
    mult $v0, $a2
    lui $v1, %hi(D_801FD08A)
    lhu $v1, %lo(D_801FD08A)($v1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801FD08A)
    sh $v1, %lo(D_801FD08A)($at)
    lh $v0, 0x4($a1)
    nop
    mult $v0, $a2
    lui $v1, %hi(D_801FD08C)
    lhu $v1, %lo(D_801FD08C)($v1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801FD08C)
    sh $v1, %lo(D_801FD08C)($at)
    j .L801B7880
     nop
.L801B771C:
    addiu $s1, $s1, -0x37
    slti $v0, $s1, 0x32
    beq $v0, $zero, .L801B7764
     nop
    bne $s1, $zero, .L801B7880
     addiu $v0, $zero, -0x2616
    lui $at, %hi(D_801FD08A)
    sh $v0, %lo(D_801FD08A)($at)
    addiu $v0, $zero, -0x2904
    lui $at, %hi(D_801FD08C)
    sh $v0, %lo(D_801FD08C)($at)
    ori $v0, $zero, 0x1000
    lui $at, %hi(bahamut_zero_flight_place)
    sh $zero, %lo(bahamut_zero_flight_place)($at)
    lui $at, %hi(D_80153BBE)
    sh $v0, %lo(D_80153BBE)($at)
    j .L801B7880
     nop
.L801B7764:
    addiu $s1, $s1, -0x32
    slti $v0, $s1, 0x78
    beq $v0, $zero, .L801B77EC
     nop
    bne $s1, $zero, .L801B77A4
     sll $a0, $s1, 12
    ori $v0, $zero, 0xFF
    lui $at, %hi(D_80153BE0)
    sb $v0, %lo(D_80153BE0)($at)
    lui $at, %hi(D_80153BE1)
    sb $v0, %lo(D_80153BE1)($at)
    lui $at, %hi(D_80153BE2)
    sb $v0, %lo(D_80153BE2)($at)
    ori $v0, $zero, 0x200
    lui $at, %hi(D_80153BBE)
    sh $v0, %lo(D_80153BBE)($at)
.L801B77A4:
    bgez $a0, .L801B77B0
     nop
    addiu $a0, $a0, 0x7
.L801B77B0:
    jal rsin
     sra $a0, $a0, 3
    addiu $v0, $v0, 0x1000
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    srl $v0, $v0, 3
    lui $at, %hi(D_80153BCC)
    sh $v0, %lo(D_80153BCC)($at)
    ori $v0, $zero, 0x2D
    bne $s1, $v0, .L801B7880
     ori $v0, $zero, 0x1000
    lui $at, %hi(D_80153BBE)
    sh $v0, %lo(D_80153BBE)($at)
    j .L801B7880
     nop
.L801B77EC:
    addiu $s1, $s1, -0x78
    slti $v0, $s1, 0xF
    beq $v0, $zero, .L801B7814
     nop
    bne $s1, $zero, .L801B7880
     nop
    lui $at, %hi(D_80153BCC)
    sh $zero, %lo(D_80153BCC)($at)
    j .L801B7880
     nop
.L801B7814:
    addiu $s1, $s1, -0xF
    slti $v0, $s1, 0x23
    beq $v0, $zero, .L801B7880
     nop
    bne $s1, $zero, .L801B7868
     ori $v0, $zero, 0x22
    addiu $v0, $zero, -0x2742
    lui $at, %hi(D_801FD08A)
    sh $v0, %lo(D_801FD08A)($at)
    addiu $v0, $zero, -0x299A
    lui $at, %hi(D_801FD08C)
    sh $v0, %lo(D_801FD08C)($at)
    ori $v0, $zero, 0x180
    lui $at, %hi(battle_creature_turn_x)
    sh $v0, %lo(battle_creature_turn_x)($at)
    ori $v0, $zero, 0x200
    lui $at, %hi(bahamut_zero_flight_place)
    sh $zero, %lo(bahamut_zero_flight_place)($at)
    lui $at, %hi(D_80153BBE)
    sh $v0, %lo(D_80153BBE)($at)
    ori $v0, $zero, 0x22
.L801B7868:
    bne $s1, $v0, .L801B7880
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x2
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B7880:
    lui $a0, %hi(bahamut_zero_space)
    addiu $a0, $a0, %lo(bahamut_zero_space)
    lui $a2, %hi(bahamut_zero_flight_work)
    lw $a2, %lo(bahamut_zero_flight_work)($a2)
    lui $a1, %hi(bahamut_zero_flight_place)
    addiu $a1, $a1, %lo(bahamut_zero_flight_place)
    jal ApplyMatrixSV
     nop
    lui $a0, %hi(bahamut_zero_flight_work)
    lw $a0, %lo(bahamut_zero_flight_work)($a0)
    lui $v1, %hi(D_801FC8D4)
    lhu $v1, %lo(D_801FC8D4)($v1)
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x168($s3)
    lhu $v0, 0x2($a0)
    lui $v1, %hi(D_801FC8D8)
    lhu $v1, %lo(D_801FC8D8)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x16A($s3)
    lhu $v0, 0x4($a0)
    lui $v1, %hi(D_801FC8DC)
    lhu $v1, %lo(D_801FC8DC)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x16C($s3)
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B7900:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_vahamut0 801B7920 StageBahamutZeroSummon
# WHAT IT DOES: Starts the summon.
# HOW: The summon's space lies at the middle of the targets and is turned round for one of the two sides. The timetable, the flight and the camera
#      script start, and the stage's rain is hidden. A random number is drawn for the script, but both ways are the same script.
# Entry: the targets as bits, the actor that called it. Exit: the matrix of the summon's own space.
.section .text.StageBahamutZeroSummon, "ax", @progbits
.globl StageBahamutZeroSummon
StageBahamutZeroSummon:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(bahamut_zero_archive)
    addiu $a0, $a0, %lo(bahamut_zero_archive)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x20($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    lui $at, %hi(bahamut_zero_targets)
    sw $a0, %lo(bahamut_zero_targets)($at)
    jal GetTargetsCentre
     addiu $a1, $sp, 0x10
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    lh $v1, 0x14($sp)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    slt $v1, $v1, $v0
    beq $v1, $zero, .L801B79AC
     ori $v0, $zero, 0x800
    lui $at, %hi(D_801FC8BA)
    sh $v0, %lo(D_801FC8BA)($at)
.L801B79AC:
    lui $a0, %hi(bahamut_zero_turn)
    addiu $a0, $a0, %lo(bahamut_zero_turn)
    lui $s0, %hi(bahamut_zero_space)
    addiu $s0, $s0, %lo(bahamut_zero_space)
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    lh $v0, 0x14($sp)
    lui $a0, %hi(LeadBahamutZeroSummon)
    addiu $a0, $a0, %lo(LeadBahamutZeroSummon)
    lui $at, %hi(D_801FC8DC)
    sw $v0, %lo(D_801FC8DC)($at)
    jal StartEffectTask
     nop
    lui $a0, %hi(MoveBahamutZeroTask)
    addiu $a0, $a0, %lo(MoveBahamutZeroTask)
    jal StartEffectTask
     nop
    jal func_80042DA8
     nop
    lui $a0, %hi(bahamut_zero_camera_script)
    addiu $a0, $a0, %lo(bahamut_zero_camera_script)
    addu $a1, $s0, $zero
    jal StartBahamutZeroCameraScript
     addu $a2, $s1, $zero
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    nop
    ori $v0, $v0, 0x8
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
