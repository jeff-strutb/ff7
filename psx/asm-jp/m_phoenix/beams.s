# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_phoenix 801B2138 RunPhoenixBeam
# WHAT IT DOES: Draws one beam for 45 frames.
# HOW: The beam is a strip of eight flat quads, one above the other. It gets wide in the first five frames and narrow in the last five, and
#      falls over in the last ten. The corners, the depth and the flag lie in the fast RAM.
# Entry: nothing; the running task has the place, the turn in step, half the width in valueC and how fast it falls in stepC. Exit: the
#        packet pointer moves on.
.section .text.RunPhoenixBeam, "ax", @progbits
.globl RunPhoenixBeam
RunPhoenixBeam:
    addiu $sp, $sp, -0x50
    sw $s6, 0x40($sp)
    lui $s6, 0x1F80
    ori $s6, $s6, 0x40
    sw $s7, 0x44($sp)
    lui $s7, 0x1F80
    ori $s7, $s7, 0x44
    sw $s5, 0x3C($sp)
    lui $s5, 0x1F80
    ori $s5, $s5, 0x48
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x48($sp)
    sw $s4, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $a1, 0x2($s2)
    nop
    slti $v0, $a1, 0x5
    beq $v0, $zero, .L801B21D4
     lui $s1, %hi(D_1F80001C)
    lh $v0, 0x14($s2)
    nop
    mult $v0, $a1
    mflo $v1
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    j .L801B22A0
     subu $v1, $v0, $v1
.L801B21D4:
    addiu $a1, $a1, -0x5
    slti $v0, $a1, 0x1E
    beq $v0, $zero, .L801B21F0
     addiu $a1, $a1, -0x1E
.L801B21E4:
    lh $v1, 0x14($s2)
    j .L801B22A4
     subu $v0, $zero, $v1
.L801B21F0:
    slti $v0, $a1, 0x5
    beq $v0, $zero, .L801B2228
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B21E4
     nop
    lhu $v0, 0xC($s2)
    lhu $v1, 0x16($s2)
    nop
    subu $v0, $v0, $v1
    j .L801B21E4
     sh $v0, 0xC($s2)
.L801B2228:
    addiu $a1, $a1, -0x5
    slti $v0, $a1, 0x5
    beq $v0, $zero, .L801B2298
     addiu $v0, $zero, -0x1
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2260
     nop
    lhu $v0, 0xC($s2)
    lhu $v1, 0x16($s2)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xC($s2)
.L801B2260:
    lh $a0, 0x14($s2)
    nop
    subu $v0, $zero, $a0
    mult $v0, $a1
    mflo $v1
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    j .L801B22A0
     addu $v1, $a0, $v0
.L801B2298:
    j .L801B2460
     sh $v0, 0x0($s2)
.L801B22A0:
    subu $v0, $zero, $v1
.L801B22A4:
    addiu $a0, $s2, 0xC
    lui $s0, %hi(phoenix_beam_corners)
    addiu $s0, $s0, %lo(phoenix_beam_corners)
    lui $at, %hi(D_801EC718)
    sh $v0, %lo(D_801EC718)($at)
    sh $v0, 0x0($s0)
    addu $v0, $v1, $zero
    lui $at, %hi(D_801EC720)
    sh $v0, %lo(D_801EC720)($at)
    lui $at, %hi(D_801EC710)
    sh $v0, %lo(D_801EC710)($at)
    jal RotMatrixYXZ
     addu $a1, $s1, $zero
    lui $a0, %hi(phoenix_view_matrix)
    addiu $a0, $a0, %lo(phoenix_view_matrix)
    addu $a1, $s1, $zero
    lh $v0, 0x4($s2)
    addu $a2, $s1, $zero
    sw $v0, %lo(D_1F800014)($s1)
    lh $v0, 0x6($s2)
    addu $s4, $zero, $zero
    sw $v0, %lo(D_1F800018)($s1)
    lh $v0, 0x8($s2)
    addu $s3, $s0, $zero
    jal CompMatrix
     sw $v0, %lo(D_1F80001C)($s1)
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $s0, %hi(battle_packet_pointer)
    lw $s0, %lo(battle_packet_pointer)($s0)
    addiu $v0, $zero, -0x3E8
    lui $at, %hi(D_801EC712)
    sh $v0, %lo(D_801EC712)($at)
    lui $at, %hi(D_801EC70A)
    sh $v0, %lo(D_801EC70A)($at)
    lui $at, %hi(D_801EC722)
    sh $zero, %lo(D_801EC722)($at)
    lui $at, %hi(D_801EC71A)
    sh $zero, %lo(D_801EC71A)($at)
    addiu $s1, $s0, 0x14
.L801B234C:
    addu $a0, $s3, $zero
    addiu $a1, $s3, 0x8
    addiu $a2, $s3, 0x10
    addiu $v0, $s0, 0x8
    sw $v0, 0x10($sp)
    addiu $v0, $s0, 0xC
    sw $v0, 0x14($sp)
    addiu $v0, $s0, 0x10
    addiu $a3, $s3, 0x18
    sw $v0, 0x18($sp)
    sw $s1, 0x1C($sp)
    sw $s7, 0x20($sp)
    jal RotAverage4
     sw $s5, 0x24($sp)
    sw $v0, 0x0($s6)
    lw $v0, 0x0($s5)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B23DC
     addiu $s4, $s4, 0x1
    lui $v1, 0x2A40
    ori $v1, $v1, 0x8080
    addu $a1, $s0, $zero
    lui $v0, 0x500
    sw $v0, 0x0($s0)
    sw $v1, -0x10($s1)
    addiu $s1, $s1, 0x18
    addiu $s0, $s0, 0x18
    lw $a0, 0x0($s6)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
.L801B23DC:
    lui $v0, %hi(D_801EC70A)
    lhu $v0, %lo(D_801EC70A)($v0)
    lui $v1, %hi(D_801EC712)
    lhu $v1, %lo(D_801EC712)($v1)
    addiu $v0, $v0, -0x3E8
    lui $at, %hi(D_801EC70A)
    sh $v0, %lo(D_801EC70A)($at)
    lui $v0, %hi(D_801EC71A)
    lhu $v0, %lo(D_801EC71A)($v0)
    addiu $v1, $v1, -0x3E8
    lui $at, %hi(D_801EC712)
    sh $v1, %lo(D_801EC712)($at)
    lui $v1, %hi(D_801EC722)
    lhu $v1, %lo(D_801EC722)($v1)
    addiu $v0, $v0, -0x3E8
    addiu $v1, $v1, -0x3E8
    lui $at, %hi(D_801EC71A)
    sh $v0, %lo(D_801EC71A)($at)
    slti $v0, $s4, 0x8
    lui $at, %hi(D_801EC722)
    sh $v1, %lo(D_801EC722)($at)
    bne $v0, $zero, .L801B234C
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $at, %hi(battle_packet_pointer)
    sw $s0, %lo(battle_packet_pointer)($at)
    bne $v0, $zero, .L801B2460
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B2460:
    lw $ra, 0x48($sp)
    lw $s7, 0x44($sp)
    lw $s6, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_phoenix 801B2490 StartPhoenixBeams
# WHAT IT DOES: Starts a beam in each of 20 frames.
# HOW: The circle has twenty places and each is used once: from any place it goes on to the next one that is free. The beam stands a little
#      beside its place, 1500 away from the middle, and faces outwards.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.StartPhoenixBeams, "ax", @progbits
.globl StartPhoenixBeams
StartPhoenixBeams:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B2744
     addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B24EC
     ori $v1, $zero, 0x13
    lui $v0, %hi(D_801EC8F3)
    addiu $v0, $v0, %lo(D_801EC8F3)
.L801B24DC:
    sb $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L801B24DC
     addiu $v0, $v0, -0x1
.L801B24EC:
    lui $a0, %hi(RunPhoenixBeam)
    addiu $a0, $a0, %lo(RunPhoenixBeam)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s0, $v0, $v1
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
    lui $at, %hi(phoenix_beam_place)
    sw $v0, %lo(phoenix_beam_place)($at)
    lui $at, %hi(phoenix_beam_places_used)
    addiu $at, $at, %lo(phoenix_beam_places_used)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    lui $a1, %hi(phoenix_beam_places_used)
    addiu $a1, $a1, %lo(phoenix_beam_places_used)
    beq $v0, $zero, .L801B25B8
     lui $a2, 0x6666
    ori $a2, $a2, 0x6667
.L801B2568:
    lui $a0, %hi(phoenix_beam_place)
    lw $a0, %lo(phoenix_beam_place)($a0)
    nop
    addiu $a0, $a0, 0x1
    mult $a0, $a2
    sra $v0, $a0, 31
    mfhi $v1
    sra $v1, $v1, 3
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $a0, $a0, $v0
    lui $at, %hi(phoenix_beam_place)
    sw $a0, %lo(phoenix_beam_place)($at)
    addu $a0, $a0, $a1
    lbu $v0, 0x0($a0)
    nop
    bne $v0, $zero, .L801B2568
     nop
.L801B25B8:
    lui $v1, %hi(phoenix_beam_place)
    lw $v1, %lo(phoenix_beam_place)($v1)
    ori $v0, $zero, 0x1
    lui $at, %hi(phoenix_beam_places_used)
    addiu $at, $at, %lo(phoenix_beam_places_used)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    jal func_80042BE0
     nop
    lui $a0, 0x6666
    lui $v1, %hi(phoenix_beam_place)
    lw $v1, %lo(phoenix_beam_place)($v1)
    ori $a0, $a0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $a0
    mfhi $a0
    lui $a1, 0xD62B
    ori $a1, $a1, 0x80D7
    mult $v0, $a1
    sra $v1, $v1, 31
    sra $a0, $a0, 3
    subu $a0, $a0, $v1
    sra $a1, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 7
    subu $v1, $v1, $a1
    sll $a1, $v1, 3
    addu $a1, $a1, $v1
    sll $v1, $a1, 4
    addu $a1, $a1, $v1
    subu $v0, $v0, $a1
    addu $a0, $a0, $v0
    lui $at, %hi(phoenix_beam_place)
    sw $a0, %lo(phoenix_beam_place)($at)
    jal rsin
     nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    srl $v1, $v1, 10
    lui $a0, %hi(phoenix_beam_place)
    lw $a0, %lo(phoenix_beam_place)($a0)
    addiu $v0, $zero, -0x1F4
    sh $v1, 0x4($s0)
    jal rcos
     sh $v0, 0x6($s0)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    lui $v0, %hi(phoenix_beam_place)
    lhu $v0, %lo(phoenix_beam_place)($v0)
    srl $v1, $v1, 10
    sh $v1, 0x8($s0)
    sh $zero, 0xC($s0)
    sh $zero, 0x10($s0)
    jal func_80042BE0
     sh $v0, 0xE($s0)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x32
    jal func_80042BE0
     sh $v0, 0x14($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B270C
     sra $v0, $v0, 4
    addiu $v0, $v1, 0xF
    sra $v0, $v0, 4
.L801B270C:
    sll $v0, $v0, 4
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x10
    sh $v0, 0x16($s0)
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x14
    bne $v0, $zero, .L801B2744
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B2744:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_phoenix 801B275C RunPhoenixRainbow
# WHAT IT DOES: Draws the rainbow for 15 frames.
# HOW: The model faces the camera and grows. It comes out of the far colour in five frames, stays for five, and goes back in five.
# Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
.section .text.RunPhoenixRainbow, "ax", @progbits
.globl RunPhoenixRainbow
RunPhoenixRainbow:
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
    beq $v0, $zero, .L801B27C8
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    subu $v1, $zero, $v1
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1000
    lui $at, %hi(D_801EC73A)
    sh $v0, %lo(D_801EC73A)($at)
    j .L801B282C
     lui $a0, 0x8888
.L801B27C8:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B27E8
     addiu $v1, $v1, -0x5
    lui $at, %hi(D_801EC73A)
    sh $zero, %lo(D_801EC73A)($at)
    j .L801B282C
     lui $a0, 0x8888
.L801B27E8:
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B2820
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    lui $at, %hi(D_801EC73A)
    sh $v0, %lo(D_801EC73A)($at)
    j .L801B282C
     lui $a0, 0x8888
.L801B2820:
    addiu $v0, $zero, -0x1
    j .L801B28BC
     sh $v0, 0x0($s0)
.L801B282C:
    lh $v1, 0x2($s0)
    ori $a0, $a0, 0x8889
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 8
    mult $v0, $a0
    addiu $a2, $zero, -0x3E8
    addiu $a0, $s0, 0x4
    mfhi $a1
    addu $a1, $a1, $v0
    sra $a1, $a1, 3
    sra $v0, $v0, 31
    subu $a1, $a1, $v0
    addiu $a1, $a1, 0x800
    sll $a1, $a1, 16
    jal SetPhoenixSpriteMatrix
     sra $a1, $a1, 16
    lui $a0, %hi(phoenix_rainbow_request)
    addiu $a0, $a0, %lo(phoenix_rainbow_request)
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
    bne $v1, $zero, .L801B28BC
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B28BC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
