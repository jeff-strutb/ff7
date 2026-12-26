# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_dia1 801B0F9C DrawDiamondCoinLights
# WHAT IT DOES: Draws four lights round the target.
# HOW: Each is an animated sprite with its own place and size, nearer to the camera by an eighth of its size. Ends after three frames.
# Entry: nothing; the running task holds the first of the four places. Exit: the packet pointer moves on.
.section .text.DrawDiamondCoinLights, "ax", @progbits
.globl DrawDiamondCoinLights
DrawDiamondCoinLights:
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
    lhu $v0, 0x2($s2)
    nop
    lui $at, %hi(D_801C6F84)
    sh $v0, %lo(D_801C6F84)($at)
    lh $v0, 0x1C($s2)
    addu $s1, $zero, $zero
    sll $s0, $v0, 3
.L801B0FE4:
    lui $a0, %hi(diamond_coin_glitters)
    addiu $a0, $a0, %lo(diamond_coin_glitters)
    addu $a0, $s0, $a0
    lui $at, %hi(D_801DEFB2)
    addiu $at, $at, %lo(D_801DEFB2)
    addu $at, $at, $s0
    lhu $a2, 0x0($at)
    addiu $s0, $s0, 0x8
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $a0, %hi(diamond_coin_light_request)
    addiu $a0, $a0, %lo(diamond_coin_light_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(diamond_coin_packet_pointer)
    lw $a3, %lo(diamond_coin_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(diamond_coin_packet_pointer)
    sw $v0, %lo(diamond_coin_packet_pointer)($at)
    slti $v0, $s0, 0x640
    bne $v0, $zero, .L801B1054
     addiu $s1, $s1, 0x1
    addu $s0, $zero, $zero
.L801B1054:
    slti $v0, $s1, 0x4
    bne $v0, $zero, .L801B0FE4
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L801B1078
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B1078:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B109C
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B109C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_dia1 801B10B8 DrawDiamondCoinSparks
# WHAT IT DOES: Draws two sparks where the coins come out.
# HOW: As the lights, with another sprite, for eight frames.
# Entry: nothing; the running task holds the first of the two places. Exit: the packet pointer moves on.
.section .text.DrawDiamondCoinSparks, "ax", @progbits
.globl DrawDiamondCoinSparks
DrawDiamondCoinSparks:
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
    lhu $v0, 0x2($s2)
    nop
    lui $at, %hi(D_801C6F90)
    sh $v0, %lo(D_801C6F90)($at)
    lh $v0, 0x1C($s2)
    addu $s1, $zero, $zero
    sll $s0, $v0, 3
.L801B1100:
    lui $a0, %hi(diamond_coin_glitters)
    addiu $a0, $a0, %lo(diamond_coin_glitters)
    addu $a0, $s0, $a0
    lui $at, %hi(D_801DEFB2)
    addiu $at, $at, %lo(D_801DEFB2)
    addu $at, $at, $s0
    lhu $a2, 0x0($at)
    addiu $s0, $s0, 0x8
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $a0, %hi(diamond_coin_spark_request)
    addiu $a0, $a0, %lo(diamond_coin_spark_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(diamond_coin_packet_pointer)
    lw $a3, %lo(diamond_coin_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(diamond_coin_packet_pointer)
    sw $v0, %lo(diamond_coin_packet_pointer)($at)
    slti $v0, $s0, 0x640
    bne $v0, $zero, .L801B1170
     addiu $s1, $s1, 0x1
    addu $s0, $zero, $zero
.L801B1170:
    slti $v0, $s1, 0x2
    bne $v0, $zero, .L801B1100
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x7
    bne $v0, $zero, .L801B1194
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B1194:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B11B8
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B11B8:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_dia1 801B11D4 DrawDiamondCoin
# WHAT IT DOES: Draws one coin and moves it on.
# HOW: The coin turns about two axes. It is thrown up and falls faster and faster; on the ground it springs up again by a chance part and loses a
#      third of its way to the side. From frame 24 on it goes to the far colour, and ends after 31 frames.
# Entry: nothing; the running task holds place, steps, turns (valueC, valueD) and size (valueE). Exit: the packet pointer moves on.
.section .text.DrawDiamondCoin, "ax", @progbits
.globl DrawDiamondCoin
DrawDiamondCoin:
    addiu $sp, $sp, -0x60
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $a0, $sp, 0x10
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x14($s1)
    addiu $s0, $sp, 0x18
    sh $zero, 0x12($sp)
    sh $v0, 0x10($sp)
    lhu $v0, 0x18($s1)
    addu $a1, $s0, $zero
    jal RotMatrix
     sh $v0, 0x14($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x1C($s1)
    addiu $a1, $sp, 0x38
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
    lui $v0, %hi(diamond_coin_model)
    addiu $v0, $v0, %lo(diamond_coin_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800004)
    sw $zero, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x18
    bne $v0, $zero, .L801B130C
     lui $a0, 0x1F80
    ori $v0, $zero, 0x8
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lh $v1, 0x2($s1)
    nop
    addiu $v1, $v1, -0x18
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x80
    subu $v1, $v1, $v0
    lui $at, %hi(D_1F80000A)
    sh $v1, %lo(D_1F80000A)($at)
.L801B130C:
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(diamond_coin_packet_pointer)
    lw $a3, %lo(diamond_coin_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(diamond_coin_packet_pointer)
    sw $v0, %lo(diamond_coin_packet_pointer)($at)
    slti $v1, $v1, 0x1E
    bne $v1, $zero, .L801B1344
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1344:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B14E8
     nop
    lhu $v0, 0x4($s1)
    lhu $v1, 0xC($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0x8($s1)
    lhu $v1, 0x10($s1)
    lh $a0, 0x6($s1)
    addu $v0, $v0, $v1
    addu $v1, $a0, $zero
    bgez $a0, .L801B13BC
     sh $v0, 0x8($s1)
    lhu $v0, 0xE($s1)
    lhu $a0, 0x12($s1)
    addu $v0, $v1, $v0
    sh $v0, 0x6($s1)
    lhu $v0, 0xE($s1)
    lhu $v1, 0x12($s1)
    addu $v0, $v0, $a0
    sh $v0, 0xE($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    subu $v1, $v1, $v0
    j .L801B14BC
     sh $v1, 0x12($s1)
.L801B13BC:
    lui $a2, 0x5555
    lhu $a0, 0xC($s1)
    ori $a2, $a2, 0x5556
    sll $a0, $a0, 16
    sra $v0, $a0, 16
    mult $v0, $a2
    lhu $a1, 0x10($s1)
    mfhi $v0
    sll $a1, $a1, 16
    sra $v1, $a1, 16
    mult $v1, $a2
    sra $a0, $a0, 31
    sra $a1, $a1, 31
    subu $v0, $v0, $a0
    sll $v0, $v0, 16
    sra $v0, $v0, 15
    sh $v0, 0xC($s1)
    mfhi $v0
    subu $v0, $v0, $a1
    sll $v0, $v0, 16
    sra $v0, $v0, 15
    jal func_80042DA8
     sh $v0, 0x10($s1)
    lui $v1, 0xB60B
    ori $v1, $v1, 0x60B7
    mult $v0, $v1
    lhu $a1, 0xE($s1)
    sra $a0, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 18
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    subu $a1, $zero, $a1
    jal func_80042DA8
     sh $a1, 0xE($s1)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    lhu $v1, 0x6($s1)
    lhu $a0, 0xE($s1)
    lhu $a1, 0x12($s1)
    addu $v1, $v1, $a0
    sll $a1, $a1, 16
    sra $a1, $a1, 19
    sh $v1, 0x6($s1)
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    sh $a1, 0x12($s1)
.L801B14BC:
    lhu $a0, 0x2($s1)
    lhu $v0, 0x14($s1)
    lhu $a1, 0x16($s1)
    lhu $v1, 0x18($s1)
    lhu $a2, 0x1A($s1)
    addiu $a0, $a0, 0x1
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0x14($s1)
    sh $v1, 0x18($s1)
    sh $a0, 0x2($s1)
.L801B14E8:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_dia1 801B1500 RunDiamondCoinShower
# WHAT IT DOES: Runs the shower of coins frame by frame.
# HOW: Six coins in each of the frames 4 to 10, each to a chance side; two sparks at the source in each of the frames 1 to 13; four lights over the
#      whole target in each of the frames 8 to 19. The target is hit in 35 and the task ends in 40. Nothing happens while the battle is paused.
# Entry: nothing; the running task holds the source and the target's reach (valueE). Exit: nothing.
.section .text.RunDiamondCoinShower, "ax", @progbits
.globl RunDiamondCoinShower
RunDiamondCoinShower:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x48
    sw $ra, 0x40($sp)
    sw $s7, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    bne $v0, $zero, .L801B1B9C
     sw $s0, 0x20($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, -0x4
    sltiu $v0, $v0, 0x7
    beq $v0, $zero, .L801B17D0
     nop
    addu $s5, $zero, $zero
.L801B1568:
    lui $a0, %hi(DrawDiamondCoin)
    addiu $a0, $a0, %lo(DrawDiamondCoin)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    lwl $v0, 0x7($s4)
    lwr $v0, 0x4($s4)
    lwl $v1, 0xB($s4)
    lwr $v1, 0x8($s4)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B15C4
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B15C4:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    sw $v0, 0x10($sp)
    jal func_80042DA8
     sw $zero, 0x14($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B15EC
     addiu $a0, $sp, 0x10
    addiu $v0, $v1, 0xFFF
.L801B15EC:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    addu $a1, $a0, $zero
    jal func_8003A08C
     sw $v0, 0x18($sp)
    jal func_80042DA8
     nop
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    lw $v1, 0x10($sp)
    addiu $s3, $v0, 0x3C
    mult $s3, $v1
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0xC($s1)
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0xA5
    subu $v0, $zero, $v0
    sh $v0, 0xE($s1)
    lw $v0, 0x18($sp)
    nop
    mult $s3, $v0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x10($s1)
    lui $v1, 0x2E8B
    ori $v1, $v1, 0xA2E9
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 2
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1A
    jal func_80042DA8
     sh $v0, 0x12($s1)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $s0, $v0, -0x3
    bne $s0, $zero, .L801B1728
     nop
    ori $s0, $zero, 0x3
.L801B1728:
    jal func_80042DA8
     addiu $s5, $s5, 0x1
    lui $v1, 0x38E3
    ori $v1, $v1, 0x8E39
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x54
    mult $v0, $s0
    mflo $v0
    sh $v0, 0x16($s1)
    sll $v0, $v0, 1
    jal func_80042DA8
     sh $v0, 0x14($s1)
    lui $v1, 0x7A4
    ori $v1, $v1, 0x4C6B
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 1
    subu $a0, $a0, $v1
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x2E
    mult $v0, $s0
    ori $v0, $zero, 0x492
    sh $v0, 0x1C($s1)
    mflo $v0
    sh $v0, 0x1A($s1)
    sh $v0, 0x18($s1)
    slti $v0, $s5, 0x6
    bne $v0, $zero, .L801B1568
     nop
.L801B17D0:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0xD
    beq $v0, $zero, .L801B1984
     nop
    lui $a0, %hi(DrawDiamondCoinSparks)
    addiu $a0, $a0, %lo(DrawDiamondCoinSparks)
    lui $s0, %hi(diamond_coin_next_glitter)
    lw $s0, %lo(diamond_coin_next_glitter)($s0)
    jal StartEffectTask
     ori $s3, $zero, 0x100
    ori $s2, $zero, 0x200
    ori $s7, $zero, 0x1400
    addu $s5, $zero, $zero
    sll $v0, $v0, 5
    sll $s1, $s0, 3
    lui $at, %hi(D_80162994)
    addiu $at, $at, %lo(D_80162994)
    addu $at, $at, $v0
    sh $s0, 0x0($at)
.L801B1824:
    jal func_80042DA8
     nop
    div $zero, $v0, $s2
    bne $s2, $zero, .L801B183C
     nop
    break 7
.L801B183C:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B1854
     lui $at, 0x8000
    bne $v0, $at, .L801B1854
     nop
    break 6
.L801B1854:
    mfhi $v1
    lhu $v0, 0x4($s4)
    subu $v1, $v1, $s3
    addu $v0, $v0, $v1
    lui $at, %hi(diamond_coin_glitters)
    addiu $at, $at, %lo(diamond_coin_glitters)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal func_80042DA8
     nop
    div $zero, $v0, $s2
    bne $s2, $zero, .L801B188C
     nop
    break 7
.L801B188C:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B18A4
     lui $at, 0x8000
    bne $v0, $at, .L801B18A4
     nop
    break 6
.L801B18A4:
    mfhi $v1
    lhu $v0, 0x6($s4)
    subu $v1, $v1, $s3
    addu $v0, $v0, $v1
    lui $at, %hi(D_801DEFAE)
    addiu $at, $at, %lo(D_801DEFAE)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal func_80042DA8
     nop
    div $zero, $v0, $s2
    bne $s2, $zero, .L801B18DC
     nop
    break 7
.L801B18DC:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B18F4
     lui $at, 0x8000
    bne $v0, $at, .L801B18F4
     nop
    break 6
.L801B18F4:
    mfhi $v1
    lhu $v0, 0x8($s4)
    subu $v1, $v1, $s3
    addu $v0, $v0, $v1
    lui $at, %hi(D_801DEFB0)
    addiu $at, $at, %lo(D_801DEFB0)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B192C
     addiu $s0, $s0, 0x1
    addiu $v0, $v1, 0xFFF
.L801B192C:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0xA00
    mult $s7, $v0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801DEFB2)
    addiu $at, $at, %lo(D_801DEFB2)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    slti $v0, $s0, 0xC8
    bne $v0, $zero, .L801B196C
     addiu $s1, $s1, 0x8
    addu $s1, $zero, $zero
    addu $s0, $zero, $zero
.L801B196C:
    addiu $s5, $s5, 0x1
    slti $v0, $s5, 0x2
    bne $v0, $zero, .L801B1824
     nop
    lui $at, %hi(diamond_coin_next_glitter)
    sw $s0, %lo(diamond_coin_next_glitter)($at)
.L801B1984:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, -0x8
    sltiu $v0, $v0, 0xC
    beq $v0, $zero, .L801B1B54
     nop
    lui $a0, %hi(DrawDiamondCoinLights)
    addiu $a0, $a0, %lo(DrawDiamondCoinLights)
    lui $s0, %hi(diamond_coin_next_glitter)
    lw $s0, %lo(diamond_coin_next_glitter)($s0)
    jal StartEffectTask
     ori $s7, $zero, 0x1400
    addu $s5, $zero, $zero
    sll $v0, $v0, 5
    sll $s1, $s0, 3
    lui $at, %hi(D_80162994)
    addiu $at, $at, %lo(D_80162994)
    addu $at, $at, $v0
    sh $s0, 0x0($at)
    lh $s3, 0x1C($s4)
    lh $v0, 0x6($s4)
    sll $s2, $s3, 1
    subu $s6, $zero, $v0
.L801B19E0:
    jal func_80042DA8
     addiu $s0, $s0, 0x1
    div $zero, $v0, $s2
    bne $s2, $zero, .L801B19F8
     nop
    break 7
.L801B19F8:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B1A10
     lui $at, 0x8000
    bne $v0, $at, .L801B1A10
     nop
    break 6
.L801B1A10:
    mfhi $v1
    lhu $v0, 0x4($s4)
    subu $v1, $v1, $s3
    addu $v0, $v0, $v1
    lui $at, %hi(diamond_coin_glitters)
    addiu $at, $at, %lo(diamond_coin_glitters)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal func_80042DA8
     nop
    div $zero, $v0, $s6
    bne $s6, $zero, .L801B1A48
     nop
    break 7
.L801B1A48:
    addiu $at, $zero, -0x1
    bne $s6, $at, .L801B1A60
     lui $at, 0x8000
    bne $v0, $at, .L801B1A60
     nop
    break 6
.L801B1A60:
    mfhi $v1
    lhu $v0, 0x6($s4)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_801DEFAE)
    addiu $at, $at, %lo(D_801DEFAE)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal func_80042DA8
     nop
    div $zero, $v0, $s2
    bne $s2, $zero, .L801B1A98
     nop
    break 7
.L801B1A98:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B1AB0
     lui $at, 0x8000
    bne $v0, $at, .L801B1AB0
     nop
    break 6
.L801B1AB0:
    mfhi $v1
    lhu $v0, 0x8($s4)
    subu $v1, $v1, $s3
    addu $v0, $v0, $v1
    lui $at, %hi(D_801DEFB0)
    addiu $at, $at, %lo(D_801DEFB0)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal func_80042DA8
     nop
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 11
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 9
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x800
    mult $s7, $v0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801DEFB2)
    addiu $at, $at, %lo(D_801DEFB2)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    slti $v0, $s0, 0xC8
    bne $v0, $zero, .L801B1B3C
     addiu $s1, $s1, 0x8
    addu $s1, $zero, $zero
    addu $s0, $zero, $zero
.L801B1B3C:
    addiu $s5, $s5, 0x1
    slti $v0, $s5, 0x4
    bne $v0, $zero, .L801B19E0
     nop
    lui $at, %hi(diamond_coin_next_glitter)
    sw $s0, %lo(diamond_coin_next_glitter)($at)
.L801B1B54:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x23
    bne $v1, $v0, .L801B1B74
     nop
    lui $a0, %hi(diamond_coin_target)
    lw $a0, %lo(diamond_coin_target)($a0)
    jal ShowTargetHit
     nop
.L801B1B74:
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x28
    bne $v0, $zero, .L801B1B8C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B1B8C:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B1B9C:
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

# @routine m_dia1 801B1BCC StartDiamondCoinShower
# WHAT IT DOES: Starts the shower of coins at one target.
# HOW: The coins come from over the target's middle, 512 higher than its tenth body part. The lights reach 768 further than its body, 1900 at most.
# Entry: the target, the attacker (not used). Exit: the task runs.
.section .text.StartDiamondCoinShower, "ax", @progbits
.globl StartDiamondCoinShower
StartDiamondCoinShower:
    addiu $sp, $sp, -0x30
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    lui $a0, %hi(RunDiamondCoinShower)
    addiu $a0, $a0, %lo(RunDiamondCoinShower)
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    jal StartEffectTask
     sw $s0, 0x18($sp)
    addu $a0, $s1, $zero
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $s0, $v1, 5
    subu $s0, $s0, $v1
    sll $s0, $s0, 3
    subu $s0, $s0, $s1
    sll $s0, $s0, 2
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s2, $v0, $v1
    addiu $s3, $s2, 0x4
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s3, $zero
    addu $a0, $s1, $zero
    lui $at, %hi(D_80151919)
    addiu $at, $at, %lo(D_80151919)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $sp, 0x10
    lhu $v0, 0x12($sp)
    nop
    addiu $v0, $v0, -0x200
    sh $v0, 0x6($s2)
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    addiu $v1, $v0, 0x300
    slti $v0, $v1, 0x76D
    bne $v0, $zero, .L801B1C94
     nop
    ori $v1, $zero, 0x76C
.L801B1C94:
    sh $v1, 0x1C($s2)
    lui $at, %hi(diamond_coin_next_glitter)
    sw $zero, %lo(diamond_coin_next_glitter)($at)
    jal GetSoundPan
     addu $a0, $s3, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1DB
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
