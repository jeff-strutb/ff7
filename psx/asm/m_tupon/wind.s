# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tupon 801B2460 DrawTyphonWind
# WHAT IT DOES: Draws one streak of the wind and moves it on.
# HOW: It comes out of the dark in five frames, stays for five and goes again in five, while it shrinks to half its size. When the whole wind is at
#      its end, which the streak's state tells, it widens to twice its size and fades in ten frames instead.
# Entry: nothing; the running task has the streak. Exit: the packet pointer moves on.
.section .text.DrawTyphonWind, "ax", @progbits
.globl DrawTyphonWind
DrawTyphonWind:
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
    lh $v0, 0x0($s1)
    nop
    addu $v1, $a0, $v0
    slti $v0, $v1, 0x5A
    bne $v0, $zero, .L801B2538
     slti $v0, $a0, 0x5
    addiu $v1, $v1, -0x5A
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B25A4
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    addu $s0, $zero, $zero
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v1, $v0, $v1
    lui $at, %hi(D_801EDAD6)
    sh $v1, %lo(D_801EDAD6)($at)
.L801B24DC:
    bgez $v1, .L801B24E8
     addu $a0, $v1, $zero
    addiu $a0, $v1, 0x3
.L801B24E8:
    jal rsin
     sra $a0, $a0, 2
    addu $v1, $v0, $zero
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801B24DC
     sll $v0, $v1, 12
    sra $v0, $v0, 12
    lh $v1, 0x18($s1)
    addiu $v0, $v0, 0x1000
    mult $v1, $v0
    lui $v1, %hi(typhon_wind_work)
    lw $v1, %lo(typhon_wind_work)($v1)
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x10($v1)
    sw $v0, 0x8($v1)
    lh $v0, 0x18($s1)
    j .L801B2630
     sw $v0, 0xC($v1)
.L801B2538:
    addu $v1, $a0, $zero
    beq $v0, $zero, .L801B2578
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v1, $v0, $v1
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
    lui $at, %hi(D_801EDAD6)
    sh $v0, %lo(D_801EDAD6)($at)
    j .L801B25D8
     lui $v1, 0x8888
.L801B2578:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B2598
     addiu $v1, $a0, -0xA
    lui $at, %hi(D_801EDAD6)
    sh $zero, %lo(D_801EDAD6)($at)
    j .L801B25D8
     lui $v1, 0x8888
.L801B2598:
    slti $v0, $v1, 0x5
    bne $v0, $zero, .L801B25B0
     lui $v0, 0x6666
.L801B25A4:
    addiu $v0, $zero, -0x1
    j .L801B2748
     sh $v0, 0x0($s1)
.L801B25B0:
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v1, $v0, $v1
    lui $at, %hi(D_801EDAD6)
    sh $v1, %lo(D_801EDAD6)($at)
    lui $v1, 0x8888
.L801B25D8:
    lh $v0, 0x2($s1)
    ori $v1, $v1, 0x8889
    sll $v0, $v0, 12
    mult $v0, $v1
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 3
    sra $v0, $v0, 31
    subu $v1, $v1, $v0
    sll $v0, $v1, 11
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    lh $v1, 0x18($s1)
    addiu $v0, $v0, 0x1000
    mult $v1, $v0
    lui $v1, %hi(typhon_wind_work)
    lw $v1, %lo(typhon_wind_work)($v1)
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x10($v1)
    sw $v0, 0xC($v1)
    sw $v0, 0x8($v1)
.L801B2630:
    lbu $v0, 0x14($s1)
    lui $a0, %hi(typhon_wind_work)
    lw $a0, %lo(typhon_wind_work)($a0)
    sll $v0, $v0, 4
    sh $v0, 0x0($a0)
    lbu $v0, 0x15($s1)
    nop
    sll $v0, $v0, 4
    sh $v0, 0x2($a0)
    lbu $v0, 0x16($s1)
    addiu $a1, $a0, 0x18
    sll $v0, $v0, 4
    jal RotMatrixYXZ
     sh $v0, 0x4($a0)
    lui $a1, %hi(typhon_wind_work)
    lw $a1, %lo(typhon_wind_work)($a1)
    nop
    addiu $a0, $a1, 0x18
    jal ScaleMatrix
     addiu $a1, $a1, 0x8
    lui $v0, %hi(typhon_wind_work)
    lw $v0, %lo(typhon_wind_work)($v0)
    lh $v1, 0x4($s1)
    lui $a0, %hi(typhon_scene_view_matrix)
    addiu $a0, $a0, %lo(typhon_scene_view_matrix)
    sw $v1, 0x2C($v0)
    lh $v1, 0x6($s1)
    addiu $a1, $v0, 0x18
    sw $v1, 0x30($v0)
    lh $v1, 0x8($s1)
    addu $a2, $a1, $zero
    jal CompMatrix
     sw $v1, 0x34($v0)
    lui $a0, %hi(typhon_wind_work)
    lw $a0, %lo(typhon_wind_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(typhon_wind_work)
    lw $a0, %lo(typhon_wind_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(typhon_wind_request)
    addiu $a0, $a0, %lo(typhon_wind_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B2748
     nop
    lhu $v0, 0x2($s1)
    lhu $a0, 0xE($s1)
    lbu $v1, 0x15($s1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    lhu $v0, 0x6($s1)
    addiu $v1, $v1, 0x10
    sb $v1, 0x15($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s1)
.L801B2748:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_tupon 801B2760 StartTyphonWind
# WHAT IT DOES: Sends out the streaks of the wind.
# HOW: For 60 frames they become more, higher and larger; 25 frames more it goes on at full strength. How many there are is counted in 256ths of a
#      streak. They start in a circle around the middle, high up, and sink.
# Entry: nothing; the running task counts the frames. Exit: the streaks run as tasks.
.section .text.StartTyphonWind, "ax", @progbits
.globl StartTyphonWind
StartTyphonWind:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B2A24
     addu $s5, $v0, $v1
    lh $a0, 0x2($s5)
    nop
    slti $v0, $a0, 0x3C
    beq $v0, $zero, .L801B2804
     lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    sll $v0, $a0, 12
    mult $v0, $v1
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 5
    sra $v0, $v0, 31
    subu $v1, $v1, $v0
    sll $v0, $v1, 7
    sra $v0, $v0, 12
    addiu $s3, $v0, 0x80
    addu $s4, $v1, $zero
    sll $v0, $s4, 1
    addu $v0, $v0, $s4
    sll $v0, $v0, 10
    sra $v0, $v0, 12
    j .L801B2828
     addiu $s6, $v0, 0x400
.L801B2804:
    addiu $a0, $a0, -0x3C
    slti $v0, $a0, 0x19
    bne $v0, $zero, .L801B2820
     ori $s3, $zero, 0x100
    addiu $v0, $zero, -0x1
    j .L801B2A24
     sh $v0, 0x0($s5)
.L801B2820:
    ori $s4, $zero, 0x1000
    ori $s6, $zero, 0x1000
.L801B2828:
    lh $v0, 0x2($s5)
    nop
    mult $s3, $v0
    mflo $v0
    andi $v0, $v0, 0xFF
    addu $s3, $s3, $v0
    slti $v0, $s3, 0x100
    bne $v0, $zero, .L801B2A14
     nop
.L801B284C:
    lui $a0, %hi(DrawTyphonWind)
    addiu $a0, $a0, %lo(DrawTyphonWind)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x2($s5)
    addu $s2, $v0, $v1
    jal func_80042DA8
     sh $a0, 0x0($s2)
    jal func_80042DA8
     andi $s0, $v0, 0xFFF
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    mult $v0, $v1
    addu $a0, $s0, $zero
    sra $a1, $v0, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $s1, $v1, $a1
    sll $a1, $s1, 2
    addu $a1, $a1, $s1
    sll $v1, $a1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    jal rsin
     subu $s1, $v0, $v1
    mult $s1, $v0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x4($s2)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x1F40
    mult $v0, $s4
    addu $a0, $s0, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal rcos
     sh $v0, 0x6($s2)
    mult $s1, $v0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x8($s2)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1E
    mult $v0, $s4
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0xE($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B298C
     sra $v0, $v0, 6
    addiu $v0, $v1, 0x3F
    sra $v0, $v0, 6
.L801B298C:
    sll $v0, $v0, 6
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x20
    sra $v0, $v0, 4
    jal func_80042DA8
     sb $v0, 0x14($s2)
    jal func_80042DA8
     sb $v0, 0x15($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B29C0
     sra $v0, $v0, 6
    addiu $v0, $v1, 0x3F
    sra $v0, $v0, 6
.L801B29C0:
    sll $v0, $v0, 6
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x20
    sra $v0, $v0, 4
    jal func_80042DA8
     sb $v0, 0x16($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B29E8
     addiu $s3, $s3, -0x100
    addiu $v0, $v1, 0x1FF
.L801B29E8:
    sra $v0, $v0, 9
    sll $v0, $v0, 9
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x700
    mult $v0, $s6
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x18($s2)
    slti $v0, $s3, 0x100
    beq $v0, $zero, .L801B284C
     nop
.L801B2A14:
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
.L801B2A24:
    lw $ra, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_tupon 801B2A50 DrawTyphonWindRing
# WHAT IT DOES: Draws one ring of the wind and turns it.
# HOW: As a streak, but it stays in its place, each of its three times is ten frames long, and it does not shrink. Its height is always a
#      quarter of the model's.
# Entry: nothing; the running task has the ring. Exit: the packet pointer moves on.
.section .text.DrawTyphonWindRing, "ax", @progbits
.globl DrawTyphonWindRing
DrawTyphonWindRing:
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
    lh $v0, 0x0($s1)
    nop
    addu $v1, $a0, $v0
    slti $v0, $v1, 0x5A
    bne $v0, $zero, .L801B2B28
     slti $v0, $a0, 0xA
    addiu $v1, $v1, -0x5A
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B2B94
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    addu $s0, $zero, $zero
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v1, $v0, $v1
    lui $at, %hi(D_801EDAEA)
    sh $v1, %lo(D_801EDAEA)($at)
.L801B2ACC:
    bgez $v1, .L801B2AD8
     addu $a0, $v1, $zero
    addiu $a0, $v1, 0x3
.L801B2AD8:
    jal rsin
     sra $a0, $a0, 2
    addu $v1, $v0, $zero
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L801B2ACC
     sll $v0, $v1, 12
    sra $v0, $v0, 12
    lh $v1, 0x18($s1)
    addiu $v0, $v0, 0x1000
    mult $v1, $v0
    lui $v1, %hi(typhon_wind_ring_work)
    lw $v1, %lo(typhon_wind_ring_work)($v1)
    ori $v0, $zero, 0x400
    sw $v0, 0x4($v1)
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x8($v1)
    j .L801B2BE4
     sw $v0, 0x0($v1)
.L801B2B28:
    addu $v1, $a0, $zero
    beq $v0, $zero, .L801B2B68
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v1, $v0, $v1
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
    lui $at, %hi(D_801EDAEA)
    sh $v0, %lo(D_801EDAEA)($at)
    j .L801B2BC4
     nop
.L801B2B68:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B2B88
     addiu $v1, $a0, -0x14
    lui $at, %hi(D_801EDAEA)
    sh $zero, %lo(D_801EDAEA)($at)
    j .L801B2BC4
     nop
.L801B2B88:
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B2BA0
     lui $v0, 0x6666
.L801B2B94:
    addiu $v0, $zero, -0x1
    j .L801B2CB8
     sh $v0, 0x0($s1)
.L801B2BA0:
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v1, $v0, $v1
    lui $at, %hi(D_801EDAEA)
    sh $v1, %lo(D_801EDAEA)($at)
.L801B2BC4:
    lui $v0, %hi(typhon_wind_ring_work)
    lw $v0, %lo(typhon_wind_ring_work)($v0)
    lh $v1, 0x18($s1)
    nop
    sw $v1, 0x8($v0)
    sw $v1, 0x0($v0)
    ori $v1, $zero, 0x400
    sw $v1, 0x4($v0)
.L801B2BE4:
    lui $a1, %hi(typhon_wind_ring_work)
    lw $a1, %lo(typhon_wind_ring_work)($a1)
    addiu $a0, $s1, 0xC
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x10
    lui $a1, %hi(typhon_wind_ring_work)
    lw $a1, %lo(typhon_wind_ring_work)($a1)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x24($a1)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x28($a1)
    lh $v0, 0x8($s1)
    addiu $a0, $a1, 0x10
    jal ScaleMatrix
     sw $v0, 0x2C($a1)
    lui $a1, %hi(typhon_wind_ring_work)
    lw $a1, %lo(typhon_wind_ring_work)($a1)
    lui $a0, %hi(typhon_scene_view_matrix)
    addiu $a0, $a0, %lo(typhon_scene_view_matrix)
    addiu $a1, $a1, 0x10
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(typhon_wind_ring_work)
    lw $a0, %lo(typhon_wind_ring_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(typhon_wind_ring_work)
    lw $a0, %lo(typhon_wind_ring_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(typhon_wind_ring_request)
    addiu $a0, $a0, %lo(typhon_wind_ring_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B2CB8
     nop
    lhu $v0, 0x2($s1)
    lhu $v1, 0xE($s1)
    addiu $v0, $v0, 0x1
    addiu $v1, $v1, 0x40
    sh $v0, 0x2($s1)
    sh $v1, 0xE($s1)
.L801B2CB8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_tupon 801B2CD0 StartTyphonWindRings
# WHAT IT DOES: Sends out the rings of the wind.
# HOW: As the streaks, with a quarter as many at the most. A ring has any angle about the upright axis and does not sink.
# Entry: nothing; the running task counts the frames. Exit: the rings run as tasks.
.section .text.StartTyphonWindRings, "ax", @progbits
.globl StartTyphonWindRings
StartTyphonWindRings:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B2F20
     addu $s4, $v0, $v1
    lh $a0, 0x2($s4)
    nop
    slti $v0, $a0, 0x3C
    beq $v0, $zero, .L801B2D74
     lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    sll $v0, $a0, 12
    mult $v0, $v1
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 5
    sra $v0, $v0, 31
    subu $a0, $a0, $v0
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 4
    sra $v0, $v0, 12
    addiu $s3, $v0, 0x10
    addu $s6, $a0, $zero
    sll $v1, $v1, 10
    sra $v1, $v1, 12
    j .L801B2D98
     addiu $s5, $v1, 0x400
.L801B2D74:
    addiu $a0, $a0, -0x3C
    slti $v0, $a0, 0x19
    bne $v0, $zero, .L801B2D90
     ori $s3, $zero, 0x40
    addiu $v0, $zero, -0x1
    j .L801B2F20
     sh $v0, 0x0($s4)
.L801B2D90:
    ori $s6, $zero, 0x1000
    ori $s5, $zero, 0x1000
.L801B2D98:
    lh $v0, 0x2($s4)
    nop
    mult $s3, $v0
    mflo $v0
    andi $v0, $v0, 0xFF
    addu $s3, $s3, $v0
    slti $v0, $s3, 0x100
    bne $v0, $zero, .L801B2F10
     nop
.L801B2DBC:
    lui $a0, %hi(DrawTyphonWindRing)
    addiu $a0, $a0, %lo(DrawTyphonWindRing)
    jal StartEffectTask
     addiu $s3, $s3, -0x100
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    lhu $v1, 0x2($s4)
    addu $s0, $s0, $v0
    jal func_80042DA8
     sh $v1, 0x0($s0)
    jal func_80042DA8
     andi $s1, $v0, 0xFFF
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    addu $a0, $s1, $zero
    sra $a1, $v0, 31
    mfhi $v1
    sra $v1, $v1, 6
    subu $s2, $v1, $a1
    sll $v1, $s2, 1
    addu $v1, $v1, $s2
    sll $v1, $v1, 3
    addu $v1, $v1, $s2
    sll $v1, $v1, 3
    jal rsin
     subu $s2, $v0, $v1
    mult $s2, $v0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x4($s0)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x1F40
    mult $v0, $s6
    addu $a0, $s1, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal rcos
     sh $v0, 0x6($s0)
    mult $s2, $v0
    sh $zero, 0xC($s0)
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x8($s0)
    andi $v0, $v0, 0xFFF
    sh $v0, 0xE($s0)
    jal func_80042DA8
     sh $zero, 0x10($s0)
    lui $v1, 0xDD67
    ori $v1, $v1, 0xC8A7
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x600
    mult $v0, $s5
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x18($s0)
    slti $v0, $s3, 0x100
    beq $v0, $zero, .L801B2DBC
     nop
.L801B2F10:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B2F20:
    lw $ra, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
