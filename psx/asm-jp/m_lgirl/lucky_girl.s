# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_lgirl 801B0078 PushLuckyGirlTrail
# WHAT IT DOES: Puts a place at the head of the token's trail.
# HOW: The head goes round the ring. When the ring is full, the oldest place is given up.
# Entry: the ring, the place. Exit: the ring with the place in it.
.section .text.PushLuckyGirlTrail, "ax", @progbits
.globl PushLuckyGirlTrail
PushLuckyGirlTrail:
    addu $a2, $a0, $zero
    lw $t1, 0x4($a2)
    lw $a0, 0x0($a2)
    lw $t0, 0x8($a2)
    lw $v1, 0x10($a2)
    addu $a3, $a0, $zero
    sll $v0, $a3, 2
    addiu $a3, $a3, 0x1
    sw $v1, 0x14($a2)
    lw $v1, 0xC($a2)
    addu $v0, $v0, $a2
    sw $a0, 0x10($a2)
    sw $a1, 0x18($v0)
    slt $v0, $a3, $v1
    bne $v0, $zero, .L801B00BC
     addiu $t0, $t0, 0x1
    addu $a3, $zero, $zero
.L801B00BC:
    slt $v0, $t0, $v1
    bne $v0, $zero, .L801B00CC
     nop
    addu $t0, $v1, $zero
.L801B00CC:
    bne $a3, $t1, .L801B00E8
     sw $a3, 0x0($a2)
    addiu $t1, $t1, 0x1
    slt $v0, $t1, $v1
    bne $v0, $zero, .L801B00E8
     addiu $t0, $t0, -0x1
    addu $t1, $zero, $zero
.L801B00E8:
    sw $t1, 0x4($a2)
    sw $t0, 0x8($a2)
    jr $ra
     sw $v1, 0xC($a2)

# @routine m_lgirl 801B00F8 DrawLuckyGirlFigure
# WHAT IT DOES: Draws the figure over the attacker.
# HOW: It comes up out of black over 8 frames and goes back from frame 42 on, half clear both times. In between it is solid. The pieces of the
#      picture are set the same way. The task ends after frame 50. While the battle is paused it is drawn but does not go on.
# Entry: nothing; the running task holds the place and the size. Exit: the packet pointer moves on.
.section .text.DrawLuckyGirlFigure, "ax", @progbits
.globl DrawLuckyGirlFigure
DrawLuckyGirlFigure:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B0148
     ori $v0, $zero, 0x2E
    lui $at, %hi(D_801D0E9F)
    sb $v0, %lo(D_801D0E9F)($at)
    lh $v0, 0x2($s0)
    ori $a2, $zero, 0x1
    j .L801B018C
     sll $v0, $v0, 4
.L801B0148:
    slti $v0, $v1, 0x2A
    bne $v0, $zero, .L801B017C
     addu $a2, $zero, $zero
    ori $v0, $zero, 0x2E
    ori $a2, $zero, 0x1
    lui $at, %hi(D_801D0E9F)
    sb $v0, %lo(D_801D0E9F)($at)
    lh $v0, 0x2($s0)
    addiu $v1, $zero, -0x80
    addiu $v0, $v0, -0x2A
    sll $v0, $v0, 4
    j .L801B018C
     subu $v0, $v1, $v0
.L801B017C:
    ori $v0, $zero, 0x2C
    lui $at, %hi(D_801D0E9F)
    sb $v0, %lo(D_801D0E9F)($at)
    ori $v0, $zero, 0x80
.L801B018C:
    lui $v1, %hi(lucky_girl_picture)
    addiu $v1, $v1, %lo(lucky_girl_picture)
    lbu $a1, 0x0($v1)
    lui $at, %hi(D_801D0E9E)
    sb $v0, %lo(D_801D0E9E)($at)
    lui $at, %hi(D_801D0E9D)
    sb $v0, %lo(D_801D0E9D)($at)
    lui $at, %hi(D_801D0E9C)
    sb $v0, %lo(D_801D0E9C)($at)
    beq $a1, $zero, .L801B01DC
     addu $a0, $zero, $zero
    addiu $v1, $v1, 0x3
.L801B01BC:
    lbu $v0, 0x0($v1)
    addiu $a0, $a0, 0x1
    andi $v0, $v0, 0xFE
    or $v0, $v0, $a2
    sb $v0, 0x0($v1)
    slt $v0, $a0, $a1
    bne $v0, $zero, .L801B01BC
     addiu $v1, $v1, 0x14
.L801B01DC:
    lhu $a2, 0x14($s0)
    addiu $a0, $s0, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $a0, %hi(lucky_girl_figure_request)
    addiu $a0, $a0, %lo(lucky_girl_figure_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(lucky_girl_packet_pointer)
    lw $a3, %lo(lucky_girl_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s0)
    lui $at, %hi(lucky_girl_packet_pointer)
    sw $v0, %lo(lucky_girl_packet_pointer)($at)
    slti $v1, $v1, 0x32
    bne $v1, $zero, .L801B0238
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0238:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B025C
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B025C:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_lgirl 801B0270 DrawLuckyGirlToken
# WHAT IT DOES: Draws the thrown token with its trail and moves it.
# HOW: The token's place counts from the figure. Every frame puts it into the ring. The token is drawn first, then the places before it, each at two
#      thirds of the size and the light of the one before. It comes up over 6 frames, is solid, and goes from frame 14 on. It flies along one angle,
#      faster and faster, and rocks up and down on a wave that gets wider and slower, while it grows. The task ends after frame 20. While the battle
#      is paused it is drawn but does not move.
# Entry: nothing; the running task is the token. Its place.pad is the wave's height, step the place without the wave, step.pad the speed, valueD the
#        wave's angle and target the trail's number. Exit: the packet pointer moves on.
.section .text.DrawLuckyGirlToken, "ax", @progbits
.globl DrawLuckyGirlToken
DrawLuckyGirlToken:
    addiu $sp, $sp, -0xA8
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0xA4($sp)
    sw $fp, 0xA0($sp)
    sw $s7, 0x9C($sp)
    sw $s6, 0x98($sp)
    sw $s5, 0x94($sp)
    sw $s4, 0x90($sp)
    sw $s3, 0x8C($sp)
    sw $s2, 0x88($sp)
    sw $s1, 0x84($sp)
    sw $s0, 0x80($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $a0, 0x1C($s2)
    lui $v1, %hi(lucky_girl_trails)
    addiu $v1, $v1, %lo(lucky_girl_trails)
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $a0, $a0, 6
    sw $v0, 0x68($sp)
    lui $v0, %hi(lucky_girl_trail_places)
    addiu $v0, $v0, %lo(lucky_girl_trail_places)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    nop
    bne $v1, $zero, .L801B0340
     addu $a3, $a0, $v0
    lw $t0, 0x68($sp)
    nop
    lw $v0, 0x0($t0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a3
    lwl $v1, 0x7($s2)
    lwr $v1, 0x4($s2)
    lwl $a0, 0xB($s2)
    lwr $a0, 0x8($s2)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    lw $a1, 0x0($t0)
    lw $a0, 0x68($sp)
    sll $a1, $a1, 3
    jal PushLuckyGirlTrail
     addu $a1, $a3, $a1
.L801B0340:
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0x6
    beq $v0, $zero, .L801B0378
     ori $v0, $zero, 0x2E
    lui $at, %hi(D_801D0EAB)
    sb $v0, %lo(D_801D0EAB)($at)
    lh $v1, 0x2($s2)
    ori $s6, $zero, 0x1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    j .L801B03C8
     addu $s5, $v0, $v1
.L801B0378:
    slti $v0, $v1, 0xE
    bne $v0, $zero, .L801B03B8
     ori $v0, $zero, 0x2C
    ori $v0, $zero, 0x2E
    lui $at, %hi(D_801D0EAB)
    sb $v0, %lo(D_801D0EAB)($at)
    lh $v1, 0x2($s2)
    ori $s6, $zero, 0x1
    addiu $v1, $v1, -0xE
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    addiu $v1, $zero, -0x80
    j .L801B03C8
     subu $s5, $v1, $v0
.L801B03B8:
    lui $at, %hi(D_801D0EAB)
    sb $v0, %lo(D_801D0EAB)($at)
    addu $s6, $zero, $zero
    ori $s5, $zero, 0x80
.L801B03C8:
    lui $v0, %hi(lucky_girl_picture)
    addiu $v0, $v0, %lo(lucky_girl_picture)
    lbu $a0, 0x0($v0)
    lui $at, %hi(D_801D0EAA)
    sb $s5, %lo(D_801D0EAA)($at)
    lui $at, %hi(D_801D0EA9)
    sb $s5, %lo(D_801D0EA9)($at)
    lui $at, %hi(D_801D0EA8)
    sb $s5, %lo(D_801D0EA8)($at)
    beq $a0, $zero, .L801B0418
     addu $s1, $zero, $zero
    addiu $v1, $v0, 0x3
.L801B03F8:
    lbu $v0, 0x0($v1)
    addiu $s1, $s1, 0x1
    andi $v0, $v0, 0xFE
    or $v0, $v0, $s6
    sb $v0, 0x0($v1)
    slt $v0, $s1, $a0
    bne $v0, $zero, .L801B03F8
     addiu $v1, $v1, 0x14
.L801B0418:
    addiu $a0, $sp, 0x10
    addiu $s7, $sp, 0x18
    addu $a1, $s7, $zero
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    jal RotMatrix
     sh $zero, 0x14($sp)
    lui $a0, %hi(lucky_girl_figure_place)
    addiu $a0, $a0, %lo(lucky_girl_figure_place)
    addu $a1, $zero, $zero
    jal PlaceBillboard
     addu $a2, $s7, $zero
    lw $v0, 0x18($sp)
    lw $v1, 0x1C($sp)
    lw $a0, 0x20($sp)
    lw $a1, 0x24($sp)
    sw $v0, 0x38($sp)
    sw $v1, 0x3C($sp)
    sw $a0, 0x40($sp)
    sw $a1, 0x44($sp)
    lw $v0, 0x28($sp)
    lw $v1, 0x2C($sp)
    lw $a0, 0x30($sp)
    lw $a1, 0x34($sp)
    sw $v0, 0x48($sp)
    sw $v1, 0x4C($sp)
    sw $a0, 0x50($sp)
    sw $a1, 0x54($sp)
    addiu $s0, $sp, 0x38
    addu $a0, $s0, $zero
    lh $v0, 0x14($s2)
    addiu $a1, $sp, 0x58
    sw $v0, 0x60($sp)
    sw $v0, 0x5C($sp)
    jal ScaleMatrix
     sw $v0, 0x58($sp)
    addu $a0, $s7, $zero
    lh $v0, 0x4($s2)
    addu $a1, $s0, $zero
    sw $v0, 0x4C($sp)
    lh $v0, 0x6($s2)
    addu $a2, $s0, $zero
    sw $v0, 0x50($sp)
    lhu $v1, 0x14($s2)
    lh $v0, 0x8($s2)
    sll $v1, $v1, 16
    sra $v1, $v1, 19
    subu $v0, $v0, $v1
    jal CompMatrix
     sw $v0, 0x54($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(lucky_girl_token_request)
    addiu $a0, $a0, %lo(lucky_girl_token_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(lucky_girl_packet_pointer)
    lw $a3, %lo(lucky_girl_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lw $t0, 0x68($sp)
    nop
    lw $v1, 0x8($t0)
    lui $at, %hi(lucky_girl_packet_pointer)
    sw $v0, %lo(lucky_girl_packet_pointer)($at)
    slti $v0, $v1, 0x2
    bne $v0, $zero, .L801B0690
     nop
    addiu $s6, $v1, -0x1
    lw $s1, 0x14($t0)
    lh $s3, 0x14($s2)
    blez $s6, .L801B0690
     ori $fp, $zero, 0x1
    addu $s4, $s0, $zero
    sw $s7, 0x70($sp)
    lui $t0, %hi(lucky_girl_token_request)
    addiu $t0, $t0, %lo(lucky_girl_token_request)
    addiu $s7, $t0, 0x4
.L801B055C:
    bgez $s1, .L801B0578
     addiu $fp, $fp, 0x1
    lw $t0, 0x68($sp)
    nop
    lw $v0, 0xC($t0)
    nop
    addiu $s1, $v0, -0x1
.L801B0578:
    lui $v0, 0x5555
    ori $v0, $v0, 0x5556
    mult $s3, $v0
    lw $t0, 0x68($sp)
    sll $v0, $s1, 2
    addu $v0, $v0, $t0
    lw $s0, 0x18($v0)
    lw $v0, 0x18($sp)
    lw $v1, 0x1C($sp)
    lw $a0, 0x20($sp)
    lw $a1, 0x24($sp)
    sw $v0, 0x38($sp)
    sw $v1, 0x3C($sp)
    sw $a0, 0x40($sp)
    sw $a1, 0x44($sp)
    lw $v0, 0x28($sp)
    lw $v1, 0x2C($sp)
    lw $a0, 0x30($sp)
    lw $a1, 0x34($sp)
    sw $v0, 0x48($sp)
    sw $v1, 0x4C($sp)
    sw $a0, 0x50($sp)
    sw $a1, 0x54($sp)
    addu $a0, $s4, $zero
    addiu $a1, $sp, 0x58
    sra $v1, $s3, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sll $s3, $v0, 1
    sw $s3, 0x60($sp)
    sw $s3, 0x5C($sp)
    jal ScaleMatrix
     sw $s3, 0x58($sp)
    lh $v0, 0x0($s0)
    lw $a0, 0x70($sp)
    sw $v0, 0x4C($sp)
    lh $v0, 0x2($s0)
    addu $a1, $s4, $zero
    sw $v0, 0x50($sp)
    lh $v0, 0x4($s0)
    addu $a2, $s4, $zero
    jal CompMatrix
     sw $v0, 0x54($sp)
    jal SetRotMatrix
     addu $a0, $s4, $zero
    jal SetTransMatrix
     addu $a0, $s4, $zero
    lui $v1, 0xAAAA
    ori $v1, $v1, 0xAAAB
    andi $v0, $s5, 0xFF
    multu $v0, $v1
    addiu $s1, $s1, -0x1
    addiu $a0, $s7, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(lucky_girl_packet_pointer)
    lw $a3, %lo(lucky_girl_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    mfhi $v0
    andi $s5, $v0, 0xFE
    sb $s5, 0x2($s7)
    sb $s5, 0x1($s7)
    jal DrawEffectSpriteFrame
     sb $s5, 0x0($s7)
    lui $at, %hi(lucky_girl_packet_pointer)
    sw $v0, %lo(lucky_girl_packet_pointer)($at)
    slt $v0, $s6, $fp
    beq $v0, $zero, .L801B055C
     nop
.L801B0690:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x14
    bne $v0, $zero, .L801B06A8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B06A8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B07A0
     nop
    jal rsin
     ori $a0, $zero, 0x514
    lh $v1, 0x12($s2)
    nop
    mult $v1, $v0
    ori $a0, $zero, 0x514
    lhu $v1, 0xC($s2)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    jal rcos
     sh $v1, 0xC($s2)
    lh $v1, 0x12($s2)
    nop
    mult $v1, $v0
    lhu $a1, 0xC($s2)
    lh $a0, 0x18($s2)
    lhu $v1, 0x12($s2)
    sh $a1, 0x4($s2)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    addu $v1, $v1, $v0
    sh $v1, 0x12($s2)
    lhu $v1, 0xE($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rsin
     sh $v1, 0xE($s2)
    lhu $a2, 0x2($s2)
    lh $v1, 0xA($s2)
    lhu $a0, 0xA($s2)
    lhu $a1, 0x16($s2)
    mult $v1, $v0
    sll $v0, $a0, 16
    sra $v0, $v0, 20
    addu $a0, $a0, $v0
    lhu $v1, 0x14($s2)
    lhu $v0, 0x18($s2)
    sh $a0, 0xA($s2)
    lhu $a0, 0x1A($s2)
    addiu $a2, $a2, 0x1
    sh $a2, 0x2($s2)
    addu $v1, $v1, $a1
    sh $v1, 0x14($s2)
    lhu $v1, 0x1A($s2)
    addu $v0, $v0, $a0
    sh $v0, 0x18($s2)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    subu $v1, $v1, $v0
    sh $v1, 0x1A($s2)
    lhu $v1, 0xE($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x6($s2)
.L801B07A0:
    lw $ra, 0xA4($sp)
    lw $fp, 0xA0($sp)
    lw $s7, 0x9C($sp)
    lw $s6, 0x98($sp)
    lw $s5, 0x94($sp)
    lw $s4, 0x90($sp)
    lw $s3, 0x8C($sp)
    lw $s2, 0x88($sp)
    lw $s1, 0x84($sp)
    lw $s0, 0x80($sp)
    addiu $sp, $sp, 0xA8
    jr $ra
     nop

# @routine m_lgirl 801B07D4 DrawLuckyGirlBurst
# WHAT IT DOES: Draws the flash on one target.
# HOW: The flash grows along a sine, ever slower, and from frame 6 on it goes to black. The task ends after frame 12. While the battle is paused it
#      is drawn but does not go on.
# Entry: nothing; the running task holds the place, the size, the largest size in stepC and the angle in valueD. Exit: the packet pointer moves on.
.section .text.DrawLuckyGirlBurst, "ax", @progbits
.globl DrawLuckyGirlBurst
DrawLuckyGirlBurst:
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
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x6
    bne $v0, $zero, .L801B082C
     addiu $v0, $v1, -0x6
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    addiu $v0, $zero, -0x80
    j .L801B0830
     subu $v0, $v0, $v1
.L801B082C:
    ori $v0, $zero, 0x80
.L801B0830:
    lui $s0, %hi(D_801D0EB4)
    addiu $s0, $s0, %lo(D_801D0EB4)
    lui $at, %hi(D_801D0EB6)
    sb $v0, %lo(D_801D0EB6)($at)
    lui $at, %hi(D_801D0EB5)
    sb $v0, %lo(D_801D0EB5)($at)
    sb $v0, 0x0($s0)
    lhu $a2, 0x14($s1)
    addiu $a0, $s1, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s0, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(lucky_girl_packet_pointer)
    lw $a3, %lo(lucky_girl_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(lucky_girl_packet_pointer)
    sw $v0, %lo(lucky_girl_packet_pointer)($at)
    slti $v1, $v1, 0xC
    bne $v1, $zero, .L801B08A4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B08A4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0924
     nop
    lh $a0, 0x18($s1)
    jal rsin
     nop
    lh $v1, 0x16($s1)
    nop
    mult $v1, $v0
    lhu $a3, 0x1A($s1)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mflo $a2
    sll $a1, $a3, 16
    sra $v0, $a1, 16
    mult $v0, $v1
    lhu $a0, 0x1A($s1)
    sra $a1, $a1, 31
    lhu $v0, 0x18($s1)
    lhu $v1, 0x2($s1)
    sra $a2, $a2, 12
    sh $a2, 0x14($s1)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0x18($s1)
    sh $v1, 0x2($s1)
    mfhi $v0
    subu $v0, $v0, $a1
    subu $a3, $a3, $v0
    sh $a3, 0x1A($s1)
.L801B0924:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_lgirl 801B093C RunLuckyGirl
# WHAT IT DOES: The timetable of Lucky Girl.
# HOW: Frame 6 shows the figure, frame 14 throws the token with a sound, frame 30 makes a flash on every target with a sound, frame 55 hits the
#      targets, and the task ends after frame 60. Nothing happens while the battle is paused.
# Entry: nothing; the targets and the figure's place are in globals. Exit: nothing.
.section .text.RunLuckyGirl, "ax", @progbits
.globl RunLuckyGirl
RunLuckyGirl:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B0BD8
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s3, $v0, $s1
    lh $v0, 0x2($s3)
    ori $s2, $zero, 0x6
    bne $v0, $s2, .L801B09D4
     nop
    lui $a0, %hi(DrawLuckyGirlFigure)
    addiu $a0, $a0, %lo(DrawLuckyGirlFigure)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s1
    lui $a1, %hi(lucky_girl_figure_place)
    addiu $a1, $a1, %lo(lucky_girl_figure_place)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    ori $v0, $zero, 0xC00
    sh $v0, 0x14($s0)
.L801B09D4:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0xE
    bne $v1, $v0, .L801B0AB8
     ori $v0, $zero, 0x1E
    lui $a0, %hi(DrawLuckyGirlToken)
    addiu $a0, $a0, %lo(DrawLuckyGirlToken)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s1
    ori $v0, $zero, 0xE6
    sh $v0, 0x4($s0)
    addiu $v0, $zero, -0x10E
    sh $v0, 0x6($s0)
    addiu $v0, $zero, -0x258
    sh $v0, 0x8($s0)
    ori $v0, $zero, 0xC8
    sh $v0, 0xA($s0)
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0xF($s0)
    swr $v0, 0xC($s0)
    swl $v1, 0x13($s0)
    swr $v1, 0x10($s0)
    lui $a0, %hi(lucky_girl_figure_place)
    addiu $a0, $a0, %lo(lucky_girl_figure_place)
    ori $v0, $zero, 0x3C
    sh $v0, 0x12($s0)
    ori $v0, $zero, 0x199
    sh $v0, 0x16($s0)
    sh $v0, 0x14($s0)
    ori $v0, $zero, 0x800
    sh $v0, 0x18($s0)
    ori $v0, $zero, 0x1F4
    sh $v0, 0x1A($s0)
    addiu $v0, $zero, -0x1
    sh $zero, 0x1C($s0)
    lui $at, %hi(D_801E8EDC)
    sw $zero, %lo(D_801E8EDC)($at)
    lui $at, %hi(D_801E8ED8)
    sw $zero, %lo(D_801E8ED8)($at)
    lui $at, %hi(lucky_girl_trails)
    sw $zero, %lo(lucky_girl_trails)($at)
    lui $at, %hi(D_801E8EE4)
    sw $v0, %lo(D_801E8EE4)($at)
    lui $at, %hi(D_801E8EE0)
    sw $s2, %lo(D_801E8EE0)($at)
    jal GetSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x10D
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x1E
.L801B0AB8:
    bne $v1, $v0, .L801B0B68
     nop
    addu $s1, $zero, $zero
    ori $s4, $zero, 0x15E
    addu $s2, $zero, $zero
.L801B0ACC:
    ori $v0, $zero, 0x1
    lui $v1, %hi(lucky_girl_targets)
    lw $v1, %lo(lucky_girl_targets)($v1)
    sllv $v0, $v0, $s1
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B0B38
     nop
    lui $a0, %hi(DrawLuckyGirlBurst)
    addiu $a0, $a0, %lo(DrawLuckyGirlBurst)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    addu $a0, $s1, $zero
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s2
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    ori $v0, $zero, 0x4B00
    sh $zero, 0x14($s0)
    sh $v0, 0x16($s0)
    sh $s4, 0x1A($s0)
    sh $s4, 0x18($s0)
.L801B0B38:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L801B0ACC
     addiu $s2, $s2, 0xB9C
    lui $a0, %hi(lucky_girl_targets)
    lw $a0, %lo(lucky_girl_targets)($a0)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x11C
.L801B0B68:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x37
    bne $v1, $v0, .L801B0BB0
     nop
    addu $s1, $zero, $zero
    ori $s0, $zero, 0x1
.L801B0B80:
    lui $v1, %hi(lucky_girl_targets)
    lw $v1, %lo(lucky_girl_targets)($v1)
    sllv $v0, $s0, $s1
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B0BA0
     nop
    jal ShowTargetHit
     addu $a0, $s1, $zero
.L801B0BA0:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L801B0B80
     nop
.L801B0BB0:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x3C
    bne $v0, $zero, .L801B0BC8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0BC8:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B0BD8:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_lgirl 801B0BFC PrepareLuckyGirl
# WHAT IT DOES: Finds the place over the attacker where the figure appears, and starts the timetable.
# HOW: 800 above the attacker's middle. The task ends at once.
# Entry: nothing; the attacker is in a global. Exit: the place in a global.
.section .text.PrepareLuckyGirl, "ax", @progbits
.globl PrepareLuckyGirl
PrepareLuckyGirl:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(lucky_girl_attacker)
    lw $a0, %lo(lucky_girl_attacker)($a0)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x10($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    lui $a2, %hi(lucky_girl_figure_place)
    addiu $a2, $a2, %lo(lucky_girl_figure_place)
    jal GetActorBonePosition
     nop
    lui $v0, %hi(D_801E8ECE)
    lhu $v0, %lo(D_801E8ECE)($v0)
    lui $a0, %hi(RunLuckyGirl)
    addiu $a0, $a0, %lo(RunLuckyGirl)
    addiu $v0, $v0, -0x320
    lui $at, %hi(D_801E8ECE)
    sh $v0, %lo(D_801E8ECE)($at)
    jal StartEffectTask
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
