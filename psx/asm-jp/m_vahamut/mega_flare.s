# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut 801B2464 DrawBahamutCharge
# WHAT IT DOES: Draws the light that gathers before the summon's mouth.
# HOW: One flat model that is turned to the camera, drawn before everything else. It grows for 25 frames, waits for five, then grows
#      to more than ten times the size in five frames while it fades out.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawBahamutCharge, "ax", @progbits
.globl DrawBahamutCharge
DrawBahamutCharge:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a0, 0x2($s0)
    nop
    slti $v0, $a0, 0x19
    beq $v0, $zero, .L801B24CC
     lui $v0, 0x51EB
    ori $v0, $v0, 0x851F
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 7
    mult $v1, $v0
    lui $at, %hi(D_801EF1C6)
    sh $zero, %lo(D_801EF1C6)($at)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    j .L801B255C
     subu $v1, $v0, $v1
.L801B24CC:
    addiu $a0, $a0, -0x19
    slti $v0, $a0, 0x5
    beq $v0, $zero, .L801B24EC
     ori $v1, $zero, 0x180
    lui $at, %hi(D_801EF1C6)
    sh $zero, %lo(D_801EF1C6)($at)
    j .L801B255C
     nop
.L801B24EC:
    addiu $a0, $a0, -0x5
    slti $v0, $a0, 0x5
    beq $v0, $zero, .L801B2550
     lui $a1, 0x6666
    ori $a1, $a1, 0x6667
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 7
    mult $v0, $a1
    mfhi $v1
    sll $a0, $a0, 12
    mult $a0, $a1
    sra $v0, $v0, 31
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    sra $a0, $a0, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $a0
    lui $at, %hi(D_801EF1C6)
    sh $v0, %lo(D_801EF1C6)($at)
    j .L801B255C
     addiu $v1, $v1, 0x180
.L801B2550:
    addiu $v0, $zero, -0x1
    j .L801B25D0
     sh $v0, 0x0($s0)
.L801B255C:
    lui $a0, %hi(mouth_place)
    addiu $a0, $a0, %lo(mouth_place)
    sll $a1, $v1, 16
    sra $a1, $a1, 16
    jal PlaceBahamutBillboard
     addu $a2, $zero, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(mouth_light_request)
    addiu $a0, $a0, %lo(mouth_light_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4084
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B25D0
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B25D0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_vahamut 801B25E4 DrawBahamutStreak
# WHAT IT DOES: Draws one line that runs into the light before the summon's mouth.
# HOW: The line lies on the x axis of a turned space with the light in its middle. Its near end goes a tenth of the way in each frame.
#      The line gets shorter from 500 to nothing over its ten frames. The near end is yellow, the far end half as bright.
# Entry: nothing; the running task holds the turn (step), the distance (place.vx) and its change (place.vy). Exit: the packet pointer
#        moves on.
.section .text.DrawBahamutStreak, "ax", @progbits
.globl DrawBahamutStreak
DrawBahamutStreak:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B262C
     addu $s1, $v0, $v1
    lhu $v0, 0x4($s1)
    lhu $v1, 0x6($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
.L801B262C:
    lui $a1, %hi(mouth_line_work)
    lw $a1, %lo(mouth_line_work)($a1)
    addiu $a0, $s1, 0xC
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x10
    lui $v0, %hi(mouth_line_work)
    lw $v0, %lo(mouth_line_work)($v0)
    lui $v1, %hi(mouth_place)
    lh $v1, %lo(mouth_place)($v1)
    lui $a0, %hi(summon_view)
    addiu $a0, $a0, %lo(summon_view)
    sw $v1, 0x24($v0)
    lui $v1, %hi(D_801DB952)
    lh $v1, %lo(D_801DB952)($v1)
    addiu $a1, $v0, 0x10
    sw $v1, 0x28($v0)
    lui $v1, %hi(D_801DB954)
    lh $v1, %lo(D_801DB954)($v1)
    addu $a2, $a1, $zero
    jal CompMatrix
     sw $v1, 0x2C($v0)
    lui $a0, %hi(mouth_line_work)
    lw $a0, %lo(mouth_line_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(mouth_line_work)
    lw $a0, %lo(mouth_line_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    lui $v1, 0x6666
    lh $v0, 0x2($s1)
    ori $v1, $v1, 0x6667
    sll $v0, $v0, 12
    mult $v0, $v1
    ori $a1, $zero, 0x1FF
    lui $s0, %hi(battle_packet_pointer)
    lw $s0, %lo(battle_packet_pointer)($s0)
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 2
    jal EaseBahamutMove
     subu $a0, $a0, $v0
    lui $a0, %hi(mouth_line_work)
    lw $a0, %lo(mouth_line_work)($a0)
    lhu $v1, 0x4($s1)
    addiu $a1, $a0, 0x8
    addu $a2, $a1, $zero
    sh $v1, 0x0($a0)
    ori $v1, $zero, 0x1000
    subu $v1, $v1, $v0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    sh $zero, 0x2($a0)
    sh $zero, 0x4($a0)
    lhu $a3, 0x4($s1)
    sra $v0, $v0, 12
    sh $zero, 0xC($a0)
    sh $zero, 0xA($a0)
    addu $a3, $a3, $v0
    addiu $v0, $s0, 0x10
    sh $a3, 0x8($a0)
    sw $v0, 0x10($sp)
    sw $v0, 0x14($sp)
    addiu $v0, $a0, 0x34
    sw $v0, 0x18($sp)
    addiu $v0, $a0, 0x38
    addiu $a3, $s0, 0x8
    jal RotTransPers3
     sw $v0, 0x1C($sp)
    lui $a1, %hi(mouth_line_work)
    lw $a1, %lo(mouth_line_work)($a1)
    nop
    sw $v0, 0x30($a1)
    lw $v0, 0x38($a1)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B27BC
     lui $v1, 0x200
    lui $a0, 0x5200
    ori $a0, $a0, 0xFFFF
    ori $v1, $v1, 0x8080
    lui $v0, 0x400
    sw $v0, 0x0($s0)
    sw $a0, 0x4($s0)
    sw $v1, 0xC($s0)
    lw $a0, 0x30($a1)
    addu $a1, $s0, $zero
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s0, 0x14
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B27BC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B27F8
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B27F8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B27F8:
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_vahamut 801B2810 StartBahamutStreaks
# WHAT IT DOES: Sends lines into the light before the summon's mouth for 30 frames.
# HOW: Four in each frame, from random sides and from 1000 to 1500 away.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.StartBahamutStreaks, "ax", @progbits
.globl StartBahamutStreaks
StartBahamutStreaks:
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
    bne $a0, $zero, .L801B2954
     addu $s2, $v0, $v1
    ori $s1, $zero, 0x400
    slti $v0, $s1, 0x100
    bne $v0, $zero, .L801B292C
     nop
.L801B2858:
    lui $a0, %hi(DrawBahamutStreak)
    addiu $a0, $a0, %lo(DrawBahamutStreak)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s0, $v0, $v1
    andi $v0, $v0, 0xFFF
    sh $v0, 0xC($s0)
    addiu $v0, $zero, -0x400
    jal func_80042BE0
     sh $v0, 0xE($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B28A0
     addiu $s1, $s1, -0x100
    addiu $v0, $v1, 0x7FF
.L801B28A0:
    sra $v0, $v0, 11
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x400
    jal func_80042BE0
     sh $v0, 0x10($s0)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    lui $a1, 0x6666
    ori $a1, $a1, 0x6667
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x3E8
    sll $v1, $v0, 16
    sra $v1, $v1, 16
    subu $v1, $zero, $v1
    mult $v1, $a1
    sra $v1, $v1, 31
    sh $v0, 0x4($s0)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0x6($s0)
    slti $v0, $s1, 0x100
    beq $v0, $zero, .L801B2858
     nop
.L801B292C:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B2954
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B2954:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_vahamut 801B2BEC DrawBahamutBreathRing
# WHAT IT DOES: Draws one ring round the beam.
# HOW: Stands where the beam's tip was when it was made. It grows for ten frames, fast at first, and fades out in the last five.
# Entry: nothing; the running task holds the beam's matrix and the distance. Exit: the packet pointer moves on.
.section .text.DrawBahamutBreathRing, "ax", @progbits
.globl DrawBahamutBreathRing
DrawBahamutBreathRing:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B2C34
     addiu $v1, $v1, -0x5
    lui $at, %hi(D_801EF236)
    sh $zero, %lo(D_801EF236)($at)
    j .L801B2C78
     nop
.L801B2C34:
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B2C6C
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    lui $at, %hi(D_801EF236)
    sh $v0, %lo(D_801EF236)($at)
    j .L801B2C78
     nop
.L801B2C6C:
    addiu $v0, $zero, -0x1
    j .L801B2D94
     sh $v0, 0x0($s0)
.L801B2C78:
    lui $a0, %hi(summon_view)
    addiu $a0, $a0, %lo(summon_view)
    lui $a2, %hi(beam_ring_work)
    lw $a2, %lo(beam_ring_work)($a2)
    lw $a1, 0x18($s0)
    jal CompMatrix
     addiu $a2, $a2, 0x18
    lui $v1, %hi(D_801EF258)
    addiu $v1, $v1, %lo(D_801EF258)
    addiu $a1, $v1, -0x1C
    lui $a0, %hi(beam_ring_work)
    lw $a0, %lo(beam_ring_work)($a0)
    lh $v0, 0x8($s0)
    addiu $a0, $a0, 0x18
    addu $a2, $a0, $zero
    subu $v0, $zero, $v0
    jal CompMatrix
     sw $v0, 0x0($v1)
    lui $v1, 0x6666
    lh $v0, 0x2($s0)
    ori $v1, $v1, 0x6667
    sll $v0, $v0, 12
    mult $v0, $v1
    ori $a1, $zero, 0x3FF
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 2
    jal EaseBahamutMove
     subu $a0, $a0, $v0
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 9
    lui $a1, %hi(beam_ring_work)
    lw $a1, %lo(beam_ring_work)($a1)
    sra $v1, $v1, 12
    addiu $a0, $a1, 0x18
    sw $v1, 0x8($a1)
    sw $v1, 0x4($a1)
    jal ScaleMatrix
     sw $v1, 0x0($a1)
    lui $a0, %hi(beam_ring_work)
    lw $a0, %lo(beam_ring_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(beam_ring_work)
    lw $a0, %lo(beam_ring_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(beam_ring_request)
    addiu $a0, $a0, %lo(beam_ring_request)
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
    bne $v1, $zero, .L801B2D94
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B2D94:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_vahamut 801B2DA8 DrawBahamutBreath
# WHAT IT DOES: Shoots the beam from the summon's mouth at the targets.
# HOW: The beam points down along its own z axis. Its tip runs out 15000 in 30 frames, and every fifth frame a ring starts there. Then the tip
#      stays, a flash goes off there, and the beam gets shorter towards it and fades out in five frames. The body is one model that is made
#      longer and turns round itself; the tip is a small model that keeps its size.
# Entry: nothing; the running task counts the frames and holds the body's turn (step). Exit: the packet pointer moves on.
.section .text.DrawBahamutBreath, "ax", @progbits
.globl DrawBahamutBreath
DrawBahamutBreath:
    addiu $sp, $sp, -0x28
    lui $a0, %hi(summon_view)
    addiu $a0, $a0, %lo(summon_view)
    sw $s1, 0x14($sp)
    lui $s1, %hi(beam_matrix)
    addiu $s1, $s1, %lo(beam_matrix)
    lui $a2, %hi(beam_work)
    lw $a2, %lo(beam_work)($a2)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addu $a1, $s1, $zero
    sw $s0, 0x10($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    addiu $a2, $a2, 0x8
    sll $v0, $v0, 5
    jal CompMatrix
     addu $s2, $v0, $s0
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B2E2C
     addu $a1, $s1, $zero
    lui $a0, %hi(beam_work)
    lw $a0, %lo(beam_work)($a0)
    ori $v0, $zero, 0x630
    sh $v0, 0x0($a0)
    sh $zero, 0x2($a0)
    jal RotMatrixYXZ
     sh $zero, 0x4($a0)
.L801B2E2C:
    lhu $v0, 0x2($s2)
    nop
    sll $a2, $v0, 16
    sra $a1, $a2, 16
    slti $v0, $a1, 0x1E
    beq $v0, $zero, .L801B2EFC
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $a1, 12
    mult $v1, $v0
    lui $at, %hi(D_801EF27A)
    sh $zero, %lo(D_801EF27A)($at)
    lui $at, %hi(D_801EF26A)
    sh $zero, %lo(D_801EF26A)($at)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $a0, $v0, $v1
    sll $v0, $a0, 5
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    sra $s3, $v1, 12
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3014
     addu $s4, $s3, $zero
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $a1, $v0
    sra $v0, $a2, 31
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    bne $a1, $v0, .L801B3014
     nop
    lui $a0, %hi(DrawBahamutBreathRing)
    addiu $a0, $a0, %lo(DrawBahamutBreathRing)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s0
    sw $s1, 0x18($s0)
    j .L801B3014
     sh $s3, 0x8($s0)
.L801B2EFC:
    addiu $a1, $a1, -0x1E
    slti $v0, $a1, 0x5
    bne $v0, $zero, .L801B2F18
     lui $v0, 0x6666
    addiu $v0, $zero, -0x1
    j .L801B31B4
     sh $v0, 0x0($s2)
.L801B2F18:
    ori $v0, $v0, 0x6667
    sll $v1, $a1, 12
    mult $v1, $v0
    ori $s4, $zero, 0x3A98
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $a0, $v0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $s3, $v0, 0x3A98
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addu $v0, $a0, $zero
    lui $at, %hi(D_801EF27A)
    sh $v0, %lo(D_801EF27A)($at)
    lui $at, %hi(D_801EF26A)
    sh $v0, %lo(D_801EF26A)($at)
    bne $v1, $zero, .L801B3014
     nop
    bne $a1, $zero, .L801B3014
     nop
    lui $a0, %hi(DrawBahamutLight)
    addiu $a0, $a0, %lo(DrawBahamutLight)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s0
    lui $a1, %hi(beam_work)
    lw $a1, %lo(beam_work)($a1)
    addiu $v0, $zero, -0x3A98
    addiu $a0, $a1, 0x8
    addu $a2, $a1, $zero
    sh $zero, 0x0($a1)
    sh $zero, 0x2($a1)
    jal ApplyMatrixSV
     sh $v0, 0x4($a1)
    lui $a0, %hi(beam_work)
    lw $a0, %lo(beam_work)($a0)
    nop
    lhu $v0, 0x0($a0)
    lhu $v1, 0x1C($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x2($a0)
    lhu $v1, 0x20($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s0)
    lhu $v1, 0x4($a0)
    lhu $a0, 0x24($a0)
    ori $v0, $zero, 0x2000
    sh $v0, 0x14($s0)
    addu $v1, $v1, $a0
    sh $v1, 0x8($s0)
.L801B3014:
    lui $v1, %hi(D_801EF2BC)
    addiu $v1, $v1, %lo(D_801EF2BC)
    addiu $s0, $v1, -0x1C
    addu $a1, $s0, $zero
    subu $s1, $zero, $s4
    lui $a2, %hi(beam_work)
    lw $a2, %lo(beam_work)($a2)
    addiu $v0, $s1, 0x3E8
    sw $v0, 0x0($v1)
    addiu $a0, $a2, 0x8
    jal CompMatrix
     addiu $a2, $a2, 0x28
    lui $a0, %hi(beam_work)
    lw $a0, %lo(beam_work)($a0)
    lui $a1, %hi(beam_tip_scale)
    addiu $a1, $a1, %lo(beam_tip_scale)
    jal ScaleMatrix
     addiu $a0, $a0, 0x28
    jal SetRotMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(beam_work)
    lw $a0, %lo(beam_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x28
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(beam_tip_request)
    addiu $a0, $a0, %lo(beam_tip_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $a1, %hi(beam_work)
    lw $a1, %lo(beam_work)($a1)
    addiu $a0, $s2, 0xC
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x28
    lui $v0, %hi(beam_work)
    lw $v0, %lo(beam_work)($v0)
    nop
    addiu $a0, $v0, 0x8
    addiu $a1, $v0, 0x28
    addu $a2, $a1, $zero
    sw $zero, 0x3C($v0)
    sw $zero, 0x40($v0)
    jal CompMatrix
     sw $s1, 0x44($v0)
    lui $v0, 0x91A2
    ori $v0, $v0, 0xB3C5
    sll $v1, $s3, 12
    mult $v1, $v0
    lui $a2, %hi(D_801EF2D8)
    addiu $a2, $a2, %lo(D_801EF2D8)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 10
    sra $v1, $v1, 31
    subu $v1, $v0, $v1
    ori $v0, $zero, 0x7FFF
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B312C
     addiu $a1, $a2, -0x8
    ori $v1, $zero, 0x7FFF
.L801B312C:
    lui $a0, %hi(beam_work)
    lw $a0, %lo(beam_work)($a0)
    sw $v1, 0x0($a2)
    jal ScaleMatrix
     addiu $a0, $a0, 0x28
    lui $a0, %hi(beam_work)
    lw $a0, %lo(beam_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x28
    lui $a0, %hi(beam_work)
    lw $a0, %lo(beam_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x28
    lui $a0, %hi(beam_request)
    addiu $a0, $a0, %lo(beam_request)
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
    bne $v1, $zero, .L801B31B4
     nop
    lhu $v0, 0x2($s2)
    lhu $v1, 0x10($s2)
    addiu $v0, $v0, 0x1
    addiu $v1, $v1, 0x80
    sh $v0, 0x2($s2)
    sh $v1, 0x10($s2)
.L801B31B4:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
