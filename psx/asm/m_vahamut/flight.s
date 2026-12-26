# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut 801B2970 DrawBahamutWind
# WHAT IT DOES: Draws the whirl the summon comes down in, for 55 frames.
# HOW: Two models at the summon's place. The first turns and is stretched so that it reaches most of the way up to where the summon came
#      from. The second turns the other way, and in every other frame it is a sixteenth nearer to black, so that it flickers. Both fade out from the
#      first frame on.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawBahamutWind, "ax", @progbits
.globl DrawBahamutWind
DrawBahamutWind:
    addiu $sp, $sp, -0x28
    lui $a0, 0x94F
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x2($s0)
    ori $a0, $a0, 0x2095
    sll $a1, $a1, 12
    mult $a1, $a0
    lui $s3, %hi(D_80153D22)
    addiu $s3, $s3, %lo(D_80153D22)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    lh $v0, 0x0($s3)
    mfhi $a0
    addiu $v0, $v0, 0x6B6C
    sll $v0, $v0, 12
    mult $v0, $v1
    lui $s2, %hi(D_801EF21C)
    addiu $s2, $s2, %lo(D_801EF21C)
    sra $a1, $a1, 31
    sra $v0, $v0, 31
    sra $a0, $a0, 1
    mfhi $v1
    sra $v1, $v1, 7
    subu $a2, $v1, $v0
    ori $v0, $zero, 0x7FFF
    slt $v0, $v0, $a2
    beq $v0, $zero, .L801B2A0C
     subu $s1, $a0, $a1
    ori $a2, $zero, 0x7FFF
.L801B2A0C:
    lui $v1, %hi(D_801EF1F2)
    addiu $v1, $v1, %lo(D_801EF1F2)
    addiu $a0, $v1, -0x2
    sw $a2, 0x0($s2)
    lh $v0, 0x2($s0)
    lui $a1, 0x1F80
    sll $v0, $v0, 7
    jal RotMatrixYXZ
     sh $v0, 0x0($v1)
    lui $a0, 0x1F80
    jal ScaleMatrix
     addiu $a1, $s2, -0x4
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $v0, %hi(battle_creature_place)
    lh $v0, %lo(battle_creature_place)($v0)
    lui $v1, %hi(D_80153D24)
    lh $v1, %lo(D_80153D24)($v1)
    lui $a1, 0x1F80
    lui $at, %hi(D_1F800014)
    sw $v0, %lo(D_1F800014)($at)
    lh $v0, 0x0($s3)
    lui $at, %hi(D_1F80001C)
    sw $v1, %lo(D_1F80001C)($at)
    addiu $v0, $v0, 0x7D0
    lui $at, %hi(D_1F800018)
    sw $v0, %lo(D_1F800018)($at)
    jal CompMatrix
     lui $a2, 0x1F80
    jal SetRotMatrix
     lui $a0, 0x1F80
    jal SetTransMatrix
     lui $a0, 0x1F80
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $v0, %hi(D_801EF1DA)
    addiu $v0, $v0, %lo(D_801EF1DA)
    addiu $a0, $v0, -0xA
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    sh $s1, 0x0($v0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $a0, %hi(summon_view)
    addiu $a0, $a0, %lo(summon_view)
    lui $a1, %hi(whirl_flicker_matrix)
    addiu $a1, $a1, %lo(whirl_flicker_matrix)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal MulMatrix0
     lui $a2, 0x1F80
    jal SetRotMatrix
     lui $a0, 0x1F80
    lui $v0, %hi(whirl_flicker)
    lw $v0, %lo(whirl_flicker)($v0)
    nop
    beq $v0, $zero, .L801B2B18
     ori $v0, $zero, 0x1000
    lui $at, %hi(D_801EF1EA)
    sh $s1, %lo(D_801EF1EA)($at)
    j .L801B2B30
     nop
.L801B2B18:
    subu $v0, $v0, $s1
    sll $v0, $v0, 8
    sra $v0, $v0, 12
    addu $v0, $s1, $v0
    lui $at, %hi(D_801EF1EA)
    sh $v0, %lo(D_801EF1EA)($at)
.L801B2B30:
    lui $a0, %hi(whirl_flicker_request)
    addiu $a0, $a0, %lo(whirl_flicker_request)
    ori $a2, $zero, 0xC
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(whirl_flicker)
    lw $v0, %lo(whirl_flicker)($v0)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(whirl_flicker)
    sw $v0, %lo(whirl_flicker)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B2BCC
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x37
    bne $v0, $zero, .L801B2BB0
     addiu $a0, $zero, -0xA0
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B2BB0:
    lhu $v0, 0x6($s0)
    lhu $v1, 0xE($s0)
    lui $a1, %hi(whirl_flicker_matrix)
    addiu $a1, $a1, %lo(whirl_flicker_matrix)
    addu $v0, $v0, $v1
    jal RotMatrixY
     sh $v0, 0x6($s0)
.L801B2BCC:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_vahamut 801B37F8 MoveBahamut
# WHAT IT DOES: Moves the summon through its flight.
# HOW: In frame 84 the battle is told to bring in the summon, turned to the targets and at three quarters of its size. For 60 frames it comes down
#      from 27500 above the ground to 4000 and slows down on the way. In the next 65 it rises by 3000, slowly at first. After 104 more at 7000
#      the battle is told to take it away. The height is kept in the summon's own space and turned into the battle's in every frame.
# Entry: nothing; the running task counts the frames. Exit: place and size of the summon.
.section .text.MoveBahamut, "ax", @progbits
.globl MoveBahamut
MoveBahamut:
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
    bne $v0, $zero, .L801B3A98
     sw $s0, 0x10($sp)
    lh $s1, 0x2($s2)
    nop
    slti $v0, $s1, 0x54
    bne $v0, $zero, .L801B3A18
     addiu $s1, $s1, -0x54
    slti $v0, $s1, 0x3C
    beq $v0, $zero, .L801B3968
     nop
    bne $s1, $zero, .L801B3900
     lui $v1, 0x8888
    jal NewEffectMessage
     ori $a0, $zero, 0x1
    lui $a0, %hi(summon_space)
    addiu $a0, $a0, %lo(summon_space)
    lui $a1, %hi(flight_place)
    addiu $a1, $a1, %lo(flight_place)
    lui $a2, %hi(flight_work)
    lw $a2, %lo(flight_work)($a2)
    jal ApplyMatrixSV
     addu $s0, $v0, $zero
    lui $a0, %hi(flight_work)
    lw $a0, %lo(flight_work)($a0)
    lui $v1, %hi(D_801EEE94)
    lhu $v1, %lo(D_801EEE94)($v1)
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x2($a0)
    lui $v1, %hi(D_801EEE98)
    lhu $v1, %lo(D_801EEE98)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s0)
    lhu $v0, 0x4($a0)
    lui $v1, %hi(D_801EEE9C)
    lhu $v1, %lo(D_801EEE9C)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    lui $v0, %hi(D_801EEE7A)
    lhu $v0, %lo(D_801EEE7A)($v0)
    nop
    addiu $v0, $v0, 0x800
    sh $v0, 0x10($s0)
    ori $v0, $zero, 0xC00
    lui $at, %hi(D_80153BBE)
    sh $v0, %lo(D_80153BBE)($at)
    lui $v1, 0x8888
.L801B3900:
    ori $v1, $v1, 0x8889
    sll $v0, $s1, 12
    mult $v0, $v1
    ori $a1, $zero, 0x280
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 5
    sra $v0, $v0, 31
    jal EaseBahamutMove
     subu $a0, $a0, $v0
    addu $a0, $v0, $zero
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v0, $v1, 6
    subu $v0, $v0, $v1
    addu $v0, $v0, $a0
    sra $v0, $v0, 12
    addiu $v0, $v0, -0x6B6C
    lui $at, %hi(D_801EF2F2)
    sh $v0, %lo(D_801EF2F2)($at)
    j .L801B3A18
     nop
.L801B3968:
    addiu $s1, $s1, -0x3C
    slti $v0, $s1, 0x41
    beq $v0, $zero, .L801B39D8
     lui $v1, 0x7E07
    ori $v1, $v1, 0xE07F
    sll $v0, $s1, 12
    mult $v0, $v1
    addiu $a1, $zero, -0x1FF
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    jal EaseBahamutMove
     subu $a0, $a0, $v0
    addu $a0, $v0, $zero
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    subu $v0, $v0, $a0
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 3
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, -0xFA0
    lui $at, %hi(D_801EF2F2)
    sh $v0, %lo(D_801EF2F2)($at)
    j .L801B3A18
     nop
.L801B39D8:
    addiu $s1, $s1, -0x41
    slti $v0, $s1, 0x69
    beq $v0, $zero, .L801B3A18
     nop
    bne $s1, $zero, .L801B3A00
     ori $v0, $zero, 0x68
    addiu $v0, $zero, -0x1B58
    lui $at, %hi(D_801EF2F2)
    sh $v0, %lo(D_801EF2F2)($at)
    ori $v0, $zero, 0x68
.L801B3A00:
    bne $s1, $v0, .L801B3A18
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x2
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B3A18:
    lui $a0, %hi(summon_space)
    addiu $a0, $a0, %lo(summon_space)
    lui $a2, %hi(flight_work)
    lw $a2, %lo(flight_work)($a2)
    lui $a1, %hi(flight_place)
    addiu $a1, $a1, %lo(flight_place)
    jal ApplyMatrixSV
     nop
    lui $a0, %hi(flight_work)
    lw $a0, %lo(flight_work)($a0)
    lui $v1, %hi(D_801EEE94)
    lhu $v1, %lo(D_801EEE94)($v1)
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x168($s3)
    lhu $v0, 0x2($a0)
    lui $v1, %hi(D_801EEE98)
    lhu $v1, %lo(D_801EEE98)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x16A($s3)
    lhu $v0, 0x4($a0)
    lui $v1, %hi(D_801EEE9C)
    lhu $v1, %lo(D_801EEE9C)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x16C($s3)
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B3A98:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
