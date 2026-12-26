# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_timedmg 801B0F74 DrawTimeDamageLightRing
# WHAT IT DOES: Draws one ring of sixteen lights and turns it.
# HOW: The ring is wavy and turns about all three axes in a space of its own in front of the camera. Each light is projected from there, and drawn
#      at that place without a turn, moved to the disc's middle. The ring opens and lights up in ten frames, stays for 25, and flies apart
#      in ten while the lights go out. It stops turning before that.
# Entry: nothing; the running task holds the three angles. Exit: the packet pointer moves on.
.section .text.DrawTimeDamageLightRing, "ax", @progbits
.globl DrawTimeDamageLightRing
DrawTimeDamageLightRing:
    addiu $sp, $sp, -0x48
    sw $s6, 0x38($sp)
    lui $s6, 0x1F80
    ori $s6, $s6, 0x8
    sw $s4, 0x30($sp)
    lui $s4, 0x1F80
    ori $s4, $s4, 0x10
    sw $s7, 0x3C($sp)
    lui $s7, 0x1F80
    ori $s7, $s7, 0x30
    sw $s5, 0x34($sp)
    lui $s5, 0x1F80
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x44($sp)
    sw $fp, 0x40($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $a0, 0x2($s3)
    nop
    slti $v0, $a0, 0xA
    beq $v0, $zero, .L801B1020
     ori $s5, $s5, 0x34
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $a0, 7
    mult $v1, $v0
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    sll $s2, $v0, 2
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    j .L801B1090
     subu $v0, $v0, $v1
.L801B1020:
    addiu $a0, $a0, -0xA
    slti $v0, $a0, 0x19
    beq $v0, $zero, .L801B1038
     ori $s2, $zero, 0x3E8
    j .L801B1090
     ori $v0, $zero, 0x80
.L801B1038:
    addiu $a0, $a0, -0x19
    slti $v0, $a0, 0xA
    bne $v0, $zero, .L801B1054
     lui $v0, 0x6666
    addiu $v0, $zero, -0x1
    j .L801B1258
     sh $v0, 0x0($s3)
.L801B1054:
    ori $v0, $v0, 0x6667
    sll $v1, $a0, 7
    subu $v1, $zero, $v1
    mult $v1, $v0
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    addiu $s2, $v0, 0x3E8
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x80
.L801B1090:
    lui $at, %hi(D_801B318E)
    sb $v0, %lo(D_801B318E)($at)
    lui $at, %hi(D_801B318D)
    sb $v0, %lo(D_801B318D)($at)
    lui $at, %hi(D_801B318C)
    sb $v0, %lo(D_801B318C)($at)
    addiu $a0, $sp, 0x10
    jal ReadGeomOffset
     addiu $a1, $sp, 0x14
    addiu $a0, $s3, 0xC
    jal RotMatrixYXZ
     addu $a1, $s4, $zero
    sw $zero, 0x14($s4)
    jal ReadGeomScreen
     sw $zero, 0x18($s4)
    addu $s1, $zero, $zero
    lui $fp, %hi(time_damage_centre)
    addiu $fp, $fp, %lo(time_damage_centre)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sw $v1, 0x1C($s4)
.L801B10E4:
    jal SetRotMatrix
     addu $a0, $s4, $zero
    jal SetTransMatrix
     addu $a0, $s4, $zero
    sll $s0, $s1, 8
    jal rsin
     addu $a0, $s0, $zero
    mult $v0, $s2
    sll $a0, $s1, 10
    mflo $v0
    sra $v0, $v0, 12
    jal rsin
     sh $v0, 0x0($s6)
    mult $v0, $s2
    addu $a0, $s0, $zero
    mflo $v0
    sra $v0, $v0, 15
    jal rcos
     sh $v0, 0x2($s6)
    mult $v0, $s2
    addiu $s1, $s1, 0x1
    addu $a0, $s6, $zero
    addu $a1, $s7, $zero
    addiu $a2, $sp, 0x18
    addiu $a3, $sp, 0x1C
    mflo $v0
    sra $v0, $v0, 12
    jal RotTransPers
     sh $v0, 0x4($s6)
    lui $a0, %hi(time_damage_light_matrix)
    addiu $a0, $a0, %lo(time_damage_light_matrix)
    lh $a2, 0x0($s7)
    lw $v0, 0x10($sp)
    lh $v1, 0x0($fp)
    lhu $a1, 0x2($s7)
    subu $a2, $a2, $v0
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    addu $a2, $a2, $v0
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    sw $a2, 0x14($s5)
    lw $v0, 0x14($sp)
    lh $v1, 0x2($fp)
    subu $a1, $a1, $v0
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lw $v1, 0x1C($s4)
    addu $a1, $a1, $v0
    sw $a1, 0x18($s5)
    jal SetRotMatrix
     sw $v1, 0x1C($s5)
    jal SetTransMatrix
     addu $a0, $s5, $zero
    lui $a0, %hi(time_damage_light_request)
    addiu $a0, $a0, %lo(time_damage_light_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(time_damage_packet)
    lw $a3, %lo(time_damage_packet)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x4088
    lui $at, %hi(time_damage_packet)
    sw $v0, %lo(time_damage_packet)($at)
    slti $v0, $s1, 0x10
    bne $v0, $zero, .L801B10E4
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1258
     nop
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x23
    beq $v0, $zero, .L801B1248
     nop
    lhu $v0, 0xC($s3)
    lhu $v1, 0x10($s3)
    addiu $v0, $v0, 0x10
    sh $v0, 0xC($s3)
    lhu $v0, 0xE($s3)
    addiu $v1, $v1, 0x40
    sh $v1, 0x10($s3)
    addiu $v0, $v0, 0xC0
    sh $v0, 0xE($s3)
.L801B1248:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B1258:
    lw $ra, 0x44($sp)
    lw $fp, 0x40($sp)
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

# @routine m_timedmg 801B128C DrawTimeDamageClockHands
# WHAT IT DOES: Draws the two hands of the clock.
# HOW: One sprite with two sizes. The long hand makes a sixteenth of a turn in each frame, the short one goes twelve times as slowly. They come out
#      of nothing in ten frames, are solid for 25 and fade in ten.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawTimeDamageClockHands, "ax", @progbits
.globl DrawTimeDamageClockHands
DrawTimeDamageClockHands:
    addiu $sp, $sp, -0x30
    sw $s2, 0x20($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $v1, 0x2($s3)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B1308
     lui $s1, %hi(D_1F80001C)
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    mult $v1, $v0
    ori $v0, $zero, 0x2E
    sra $v1, $v1, 31
    lui $at, %hi(D_801B31C3)
    sb $v0, %lo(D_801B31C3)($at)
    mfhi $v0
    sra $v0, $v0, 2
    j .L801B136C
     subu $v0, $v0, $v1
.L801B1308:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0x19
    beq $v0, $zero, .L801B132C
     lui $v0, 0x2C80
    ori $v0, $v0, 0x8080
    lui $at, %hi(D_801B31C0)
    sw $v0, %lo(D_801B31C0)($at)
    j .L801B1398
     addiu $a0, $sp, 0x10
.L801B132C:
    addiu $v1, $v1, -0x19
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B138C
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    subu $v1, $zero, $v1
    mult $v1, $v0
    ori $v0, $zero, 0x2E
    sra $v1, $v1, 31
    lui $at, %hi(D_801B31C3)
    sb $v0, %lo(D_801B31C3)($at)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x80
.L801B136C:
    lui $at, %hi(D_801B31C2)
    sb $v0, %lo(D_801B31C2)($at)
    lui $at, %hi(D_801B31C1)
    sb $v0, %lo(D_801B31C1)($at)
    lui $at, %hi(D_801B31C0)
    sb $v0, %lo(D_801B31C0)($at)
    j .L801B1398
     addiu $a0, $sp, 0x10
.L801B138C:
    addiu $v0, $zero, -0x1
    j .L801B14E4
     sh $v0, 0x0($s3)
.L801B1398:
    jal ReadGeomOffset
     addiu $a1, $sp, 0x14
    addu $a0, $s2, $zero
    sh $zero, 0x0($s2)
    sh $zero, 0x2($s2)
    lh $v0, 0x2($s3)
    addu $a1, $s1, $zero
    sll $v0, $v0, 8
    jal RotMatrixYXZ
     sh $v0, 0x4($s2)
    lui $a1, %hi(time_damage_long_hand_scale)
    addiu $a1, $a1, %lo(time_damage_long_hand_scale)
    jal ScaleMatrix
     addu $a0, $s1, $zero
    lui $v0, %hi(time_damage_centre)
    lh $v0, %lo(time_damage_centre)($v0)
    lw $v1, 0x10($sp)
    lw $a0, 0x14($sp)
    subu $v0, $v0, $v1
    lui $v1, %hi(D_801B9A6A)
    lh $v1, %lo(D_801B9A6A)($v1)
    sll $v0, $v0, 2
    sw $v0, %lo(D_1F800014)($s1)
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    jal ReadGeomScreen
     sw $v1, %lo(D_1F800018)($s1)
    addu $a0, $s1, $zero
    sll $v0, $v0, 2
    jal SetRotMatrix
     sw $v0, %lo(D_1F80001C)($s1)
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $s0, %hi(time_damage_hand_request)
    addiu $s0, $s0, %lo(time_damage_hand_request)
    addu $a0, $s0, $zero
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(time_damage_packet)
    lw $a3, %lo(time_damage_packet)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x4084
    lui $a0, 0x2AAA
    lhu $a2, 0x4($s2)
    ori $a0, $a0, 0xAAAB
    sll $a2, $a2, 16
    sra $v1, $a2, 16
    mult $v1, $a0
    addu $a1, $s1, $zero
    lui $at, %hi(time_damage_packet)
    sw $v0, %lo(time_damage_packet)($at)
    addu $a0, $s2, $zero
    sra $a2, $a2, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $a2
    jal RotMatrixYXZ
     sh $v0, 0x4($a0)
    lui $a1, %hi(time_damage_hour_hand_scale)
    addiu $a1, $a1, %lo(time_damage_hour_hand_scale)
    jal ScaleMatrix
     addu $a0, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    addu $a0, $s0, $zero
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(time_damage_packet)
    lw $a3, %lo(time_damage_packet)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x4084
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(time_damage_packet)
    sw $v0, %lo(time_damage_packet)($at)
    bne $v1, $zero, .L801B14E4
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B14E4:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
