# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_comet 801B0020 DrawCometSpark
# WHAT IT DOES: Draws one spark of the rock and moves it on.
# HOW: A single dot, red with a random part of green. It moves for six frames and ends after eight.
# Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
.section .text.DrawCometSpark, "ax", @progbits
.globl DrawCometSpark
DrawCometSpark:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addu $a0, $s0, $zero
    sw $s1, 0x1C($sp)
    lui $s1, %hi(comet_packet_pointer)
    lw $s1, %lo(comet_packet_pointer)($s1)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    sll $v0, $v0, 5
    jal SetRotMatrix
     addu $s2, $v0, $v1
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s2, 0x4
    addiu $a1, $s1, 0x8
    addiu $a2, $sp, 0x10
    jal RotTransPers
     addiu $a3, $sp, 0x14
    addu $s0, $v0, $zero
    lw $v0, 0x14($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B00E0
     nop
    jal SetTile1
     addu $a0, $s1, $zero
    ori $v0, $zero, 0xFF
    jal func_80042BE0
     sb $v0, 0x4($s1)
    addu $a1, $s1, $zero
    sra $a0, $s0, 2
    sll $a0, $a0, 2
    sb $v0, 0x5($s1)
    sb $zero, 0x6($s1)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s1, 0xC
    lui $at, %hi(comet_packet_pointer)
    sw $v0, %lo(comet_packet_pointer)($at)
.L801B00E0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0160
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x6
    beq $v0, $zero, .L801B0138
     nop
    lhu $v0, 0x4($s2)
    lhu $v1, 0xC($s2)
    lhu $a0, 0xE($s2)
    lhu $a1, 0x10($s2)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s2)
    lhu $v0, 0x6($s2)
    lhu $v1, 0x8($s2)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x6($s2)
    sh $v1, 0x8($s2)
.L801B0138:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L801B0160
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0160:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_comet 801B017C DrawCometRock
# WHAT IT DOES: Draws the rock on its way down and moves it on.
# HOW: Two models in the direction of the flight: the fire round the rock, whose texture changes every frame, and the rock itself, which turns
#      about three axes. A shadow lies on the ground. Each frame starts three sparks on a circle of 1000 round the rock that fly to its middle. It
#      ends after 15 frames.
# Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
.section .text.DrawCometRock, "ax", @progbits
.globl DrawCometRock
DrawCometRock:
    addiu $sp, $sp, -0x40
    sw $s4, 0x30($sp)
    lui $s4, 0x1F80
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lhu $v0, 0xC($s2)
    ori $s4, $s4, 0x60
    subu $v0, $zero, $v0
    sh $v0, 0x10($sp)
    lhu $v0, 0xE($s2)
    addiu $a0, $sp, 0x10
    subu $v0, $zero, $v0
    sh $v0, 0x12($sp)
    lhu $v0, 0x10($s2)
    lui $a1, 0x1F80
    subu $v0, $zero, $v0
    jal BuildDirectionMatrix
     sh $v0, 0x14($sp)
    lh $v0, 0x4($s2)
    lui $s1, 0x1F80
    lui $at, %hi(D_1F800014)
    sw $v0, %lo(D_1F800014)($at)
    lh $v0, 0x6($s2)
    nop
    lui $at, %hi(D_1F800018)
    sw $v0, %lo(D_1F800018)($at)
    lh $v0, 0x8($s2)
    lui $a1, %hi(comet_rock_scale)
    addiu $a1, $a1, %lo(comet_rock_scale)
    lui $at, %hi(D_1F80001C)
    sw $v0, %lo(D_1F80001C)($at)
    jal ScaleMatrix
     lui $a0, 0x1F80
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    lui $a1, 0x1F80
    lui $a2, 0x1F80
    jal CompMatrix
     ori $a2, $a2, 0x20
    lui $a0, 0x1F80
    jal SetRotMatrix
     ori $a0, $a0, 0x20
    lui $a0, 0x1F80
    jal SetTransMatrix
     ori $a0, $a0, 0x20
    lui $a0, %hi(comet_fire_request)
    addiu $a0, $a0, %lo(comet_fire_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(comet_packet_pointer)
    lw $a3, %lo(comet_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $a0, %hi(comet_rock_turn)
    addiu $a0, $a0, %lo(comet_rock_turn)
    lui $a1, 0x1F80
    lui $at, %hi(comet_packet_pointer)
    sw $v0, %lo(comet_packet_pointer)($at)
    jal RotMatrixYXZ
     ori $a1, $a1, 0x40
    lui $a0, 0x1F80
    ori $a0, $a0, 0x20
    lui $a1, 0x1F80
    ori $a1, $a1, 0x40
    lui $a2, 0x1F80
    jal CompMatrix
     ori $a2, $a2, 0x40
    lui $a0, 0x1F80
    jal SetRotMatrix
     ori $a0, $a0, 0x40
    lui $a0, %hi(comet_rock_request)
    addiu $a0, $a0, %lo(comet_rock_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(comet_packet_pointer)
    lw $a3, %lo(comet_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s0, $zero
    lui $a3, %hi(D_801D3424)
    addiu $a3, $a3, %lo(D_801D3424)
    addiu $a1, $a3, -0x14
    lh $v1, 0x4($s2)
    lui $a2, 0x1F80
    sw $v1, 0x0($a3)
    lh $v1, 0x8($s2)
    lui $at, %hi(comet_packet_pointer)
    sw $v0, %lo(comet_packet_pointer)($at)
    lui $at, %hi(D_801D342C)
    sw $v1, %lo(D_801D342C)($at)
    jal CompMatrix
     ori $a2, $a2, 0x20
    lui $a0, 0x1F80
    jal SetRotMatrix
     ori $a0, $a0, 0x20
    lui $a0, 0x1F80
    jal SetTransMatrix
     ori $a0, $a0, 0x20
    lui $a0, %hi(comet_rock_shadow_request)
    addiu $a0, $a0, %lo(comet_rock_shadow_request)
    ori $a2, $zero, 0x1
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(comet_packet_pointer)
    lw $a3, %lo(comet_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4078
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(comet_packet_pointer)
    sw $v0, %lo(comet_packet_pointer)($at)
    bne $v1, $zero, .L801B05E0
     ori $s1, $s1, 0x68
    jal SetRotMatrix
     lui $a0, 0x1F80
    jal SetTransMatrix
     lui $a0, 0x1F80
    addu $s3, $zero, $zero
    lui $s5, 0x2AAA
    ori $s5, $s5, 0xAAAB
.L801B0390:
    jal func_80042BE0
     nop
    lui $a0, 0x5555
    ori $a0, $a0, 0x5556
    sll $v1, $s3, 12
    mult $v1, $a0
    mfhi $s0
    lui $a0, 0xC00C
    ori $a0, $a0, 0xC1
    mult $v0, $a0
    sra $v1, $v1, 31
    subu $s0, $s0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 6
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    addu $s0, $s0, $v0
    jal rsin
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    srl $v1, $v1, 9
    jal rcos
     sh $v1, 0x0($s4)
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    sra $v1, $v1, 12
    jal func_80042BE0
     sh $v1, 0x2($s4)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    addu $a0, $s4, $zero
    addu $a1, $s1, $zero
    addiu $a2, $sp, 0x18
    sra $v1, $v0, 31
    mfhi $a3
    sra $a3, $a3, 6
    subu $a3, $a3, $v1
    sll $v1, $a3, 5
    subu $v1, $v1, $a3
    sll $v1, $v1, 2
    addu $v1, $v1, $a3
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    jal RotTrans
     sh $v0, 0x4($s4)
    lui $a0, %hi(DrawCometSpark)
    addiu $a0, $a0, %lo(DrawCometSpark)
    jal StartEffectTask
     addiu $s3, $s3, 0x1
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    lhu $v1, 0x0($s1)
    addu $s0, $s0, $v0
    sh $v1, 0x4($s0)
    lhu $v0, 0x4($s1)
    addu $a0, $s4, $zero
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s1)
    addu $a1, $s1, $zero
    sh $v0, 0x8($s0)
    jal ApplyRotMatrix
     sh $zero, 0x4($s4)
    lw $v1, 0x0($s1)
    nop
    subu $v1, $zero, $v1
    mult $v1, $s5
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    lw $v1, 0x4($s1)
    nop
    subu $v1, $zero, $v1
    mult $v1, $s5
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0xE($s0)
    lw $v1, 0x8($s1)
    nop
    subu $v1, $zero, $v1
    mult $v1, $s5
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x10($s0)
    slti $v0, $s3, 0x3
    bne $v0, $zero, .L801B0390
     nop
    lui $a0, %hi(D_801D33F0)
    addiu $a0, $a0, %lo(D_801D33F0)
    lui $a1, %hi(comet_rock_turn)
    addiu $a1, $a1, %lo(comet_rock_turn)
    lhu $v0, 0x0($a0)
    lhu $v1, 0x0($a1)
    xori $v0, $v0, 0x80
    addiu $v1, $v1, 0x80
    sh $v0, 0x0($a0)
    sh $v1, 0x0($a1)
    lui $v0, %hi(D_801D33FA)
    lhu $v0, %lo(D_801D33FA)($v0)
    lui $v1, %hi(D_801D33FC)
    lhu $v1, %lo(D_801D33FC)($v1)
    addiu $v0, $v0, 0x100
    addiu $v1, $v1, 0x180
    lui $at, %hi(D_801D33FA)
    sh $v0, %lo(D_801D33FA)($at)
    lui $at, %hi(D_801D33FC)
    sh $v1, %lo(D_801D33FC)($at)
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xF
    bne $v0, $zero, .L801B05B0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B05B0:
    lhu $v0, 0x4($s2)
    lhu $v1, 0xC($s2)
    lhu $a0, 0xE($s2)
    lhu $a1, 0x10($s2)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s2)
    lhu $v0, 0x6($s2)
    lhu $v1, 0x8($s2)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x6($s2)
    sh $v1, 0x8($s2)
.L801B05E0:
    lw $ra, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_comet 801B0608 DrawCometBlast
# WHAT IT DOES: Draws the blast where the rock comes down.
# HOW: Two models that grow all the time. In the first ten frames they go from white to their own colours, in the next 15 to black.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawCometBlast, "ax", @progbits
.globl DrawCometBlast
DrawCometBlast:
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
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B0688
     lui $s0, 0x1F80
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    subu $v1, $zero, $v1
    mult $v1, $v0
    ori $a0, $zero, 0xFF
    ori $a1, $zero, 0xFF
    ori $a2, $zero, 0xFF
    ori $v0, $zero, 0x88
    sra $v1, $v1, 31
    lui $at, %hi(D_801D3444)
    sw $v0, %lo(D_801D3444)($at)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    j .L801B06F0
     addiu $v0, $v0, 0x1000
.L801B0688:
    addiu $v1, $v1, -0xA
    bgez $v1, .L801B06B0
     slti $v0, $v1, 0xF
    ori $v0, $zero, 0x88
    lui $at, %hi(D_801D3444)
    sw $v0, %lo(D_801D3444)($at)
    lui $at, %hi(D_801D344A)
    sh $zero, %lo(D_801D344A)($at)
    j .L801B0714
     lui $a0, 0x51EB
.L801B06B0:
    beq $v0, $zero, .L801B0708
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $v0, $zero, 0x88
    lui $at, %hi(D_801D3444)
    sw $v0, %lo(D_801D3444)($at)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
.L801B06F0:
    lui $at, %hi(D_801D344A)
    sh $v0, %lo(D_801D344A)($at)
    jal SetFarColor
     nop
    j .L801B0714
     lui $a0, 0x51EB
.L801B0708:
    addiu $v0, $zero, -0x1
    j .L801B0838
     sh $v0, 0x0($s1)
.L801B0714:
    lh $v1, 0x2($s1)
    ori $a0, $a0, 0x851F
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 9
    mult $v0, $a0
    lui $a1, %hi(comet_blast_matrix)
    addiu $a1, $a1, %lo(comet_blast_matrix)
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 3
    subu $v1, $v1, $v0
    addiu $v1, $v1, 0xA00
    lui $at, %hi(D_801D3460)
    sh $v1, %lo(D_801D3460)($at)
    lui $at, %hi(D_801D3458)
    sh $v1, %lo(D_801D3458)($at)
    sh $v1, 0x0($a1)
    lh $v0, 0x4($s1)
    nop
    lui $at, %hi(D_801D3464)
    sw $v0, %lo(D_801D3464)($at)
    lh $v0, 0x8($s1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $at, %hi(D_801D346C)
    sw $v0, %lo(D_801D346C)($at)
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $s0, %hi(comet_blast_request)
    addiu $s0, $s0, %lo(comet_blast_request)
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(comet_packet_pointer)
    lw $a3, %lo(comet_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(comet_blast_model_1)
    addiu $v0, $v0, %lo(comet_blast_model_1)
    sw $v0, 0x0($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(comet_blast_model_2)
    addiu $v0, $v0, %lo(comet_blast_model_2)
    sw $v0, 0x0($a0)
    ori $v0, $zero, 0x88
    lui $at, %hi(comet_packet_pointer)
    sw $a3, %lo(comet_packet_pointer)($at)
    lui $at, %hi(D_801D3444)
    sw $v0, %lo(D_801D3444)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(comet_packet_pointer)
    sw $v0, %lo(comet_packet_pointer)($at)
    bne $v1, $zero, .L801B0838
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0838:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_comet 801B0850 DrawCometStone
# WHAT IT DOES: Draws one stone with its shadow and moves it on.
# HOW: It falls, turning. Each time it touches the ground it jumps up again with a quarter of its speed, and the rest of its movement is halved.
#      From the second touch on it fades and ends after eight frames.
# Entry: nothing; the running task is the stone. Exit: the packet pointer moves on.
.section .text.DrawCometStone, "ax", @progbits
.globl DrawCometStone
DrawCometStone:
    addiu $sp, $sp, -0x60
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x1E($s1)
    nop
    bne $v0, $zero, .L801B0898
     nop
    lui $v0, %hi(comet_stone_model_1)
    addiu $v0, $v0, %lo(comet_stone_model_1)
    j .L801B08A0
     nop
.L801B0898:
    lui $v0, %hi(comet_stone_model_2)
    addiu $v0, $v0, %lo(comet_stone_model_2)
.L801B08A0:
    lui $at, %hi(comet_stone_request)
    sw $v0, %lo(comet_stone_request)($at)
    lh $v0, 0x0($s1)
    nop
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L801B08D4
     ori $v0, $zero, 0x80
    lui $at, %hi(D_801D3474)
    sw $v0, %lo(D_801D3474)($at)
    lui $at, %hi(D_801D347A)
    sh $zero, %lo(D_801D347A)($at)
    j .L801B08F4
     nop
.L801B08D4:
    ori $v0, $zero, 0x88
    lui $at, %hi(D_801D3474)
    sw $v0, %lo(D_801D3474)($at)
    lh $v0, 0x2($s1)
    nop
    sll $v0, $v0, 9
    lui $at, %hi(D_801D347A)
    sh $v0, %lo(D_801D347A)($at)
.L801B08F4:
    lbu $v0, 0x14($s1)
    nop
    sll $v0, $v0, 4
    sh $v0, 0x40($sp)
    lbu $v0, 0x15($s1)
    addiu $a0, $sp, 0x40
    sll $v0, $v0, 4
    sh $v0, 0x42($sp)
    lbu $v0, 0x16($s1)
    addiu $a1, $sp, 0x10
    sll $v0, $v0, 4
    jal RotMatrixYXZ
     sh $v0, 0x44($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addiu $a0, $sp, 0x10
    sw $v0, 0x2C($sp)
    lh $v0, 0x1C($s1)
    addiu $a1, $sp, 0x30
    sw $v0, 0x38($sp)
    sw $v0, 0x34($sp)
    jal ScaleMatrix
     sw $v0, 0x30($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    jal CompMatrix
     addu $a2, $a1, $zero
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(comet_stone_request)
    addiu $a0, $a0, %lo(comet_stone_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(comet_packet_pointer)
    lw $a3, %lo(comet_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s0, $zero
    lui $v1, %hi(D_801D3494)
    addiu $v1, $v1, %lo(D_801D3494)
    lh $a2, 0x4($s1)
    addiu $a1, $v1, -0x14
    lui $at, %hi(D_801D3498)
    sw $zero, %lo(D_801D3498)($at)
    lui $at, %hi(comet_packet_pointer)
    sw $v0, %lo(comet_packet_pointer)($at)
    sw $a2, 0x0($v1)
    lh $v1, 0x8($s1)
    nop
    lui $at, %hi(D_801D349C)
    sw $v1, %lo(D_801D349C)($at)
    jal CompMatrix
     addiu $a2, $sp, 0x10
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(comet_stone_shadow_request)
    addiu $a0, $a0, %lo(comet_stone_shadow_request)
    ori $a2, $zero, 0x1
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(comet_packet_pointer)
    lw $a3, %lo(comet_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4078
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(comet_packet_pointer)
    sw $v0, %lo(comet_packet_pointer)($at)
    bne $v1, $zero, .L801B0B7C
     nop
    lh $v0, 0x0($s1)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L801B0A90
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L801B0A90
     nop
    addiu $v0, $zero, -0x1
    j .L801B0B7C
     sh $v0, 0x0($s1)
.L801B0A90:
    lhu $v0, 0x4($s1)
    lhu $v1, 0xC($s1)
    lhu $a0, 0xE($s1)
    lhu $a1, 0x10($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s1)
    lhu $v1, 0x8($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s1)
    lhu $v0, 0xE($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s1)
    lh $v1, 0x6($s1)
    addiu $v0, $v0, 0x32
    sh $v0, 0xE($s1)
    blez $v1, .L801B0B4C
     addu $v0, $v1, $zero
    lh $v1, 0xE($s1)
    subu $v0, $zero, $v0
    sh $v0, 0x6($s1)
    subu $v0, $zero, $v1
    bgez $v0, .L801B0AF4
     nop
    addiu $v0, $v0, 0x3
.L801B0AF4:
    lhu $a0, 0x0($s1)
    sra $v0, $v0, 2
    sh $v0, 0xE($s1)
    lhu $v0, 0xC($s1)
    lhu $v1, 0x10($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    sll $v1, $v1, 16
    sh $v0, 0xC($s1)
    lbu $v0, 0x18($s1)
    sra $v1, $v1, 17
    sh $v1, 0x10($s1)
    lbu $v1, 0x1A($s1)
    addiu $a0, $a0, 0x1
    sh $a0, 0x0($s1)
    srl $v0, $v0, 1
    sb $v0, 0x18($s1)
    lbu $v0, 0x19($s1)
    srl $v1, $v1, 1
    sb $v1, 0x1A($s1)
    srl $v0, $v0, 1
    sb $v0, 0x19($s1)
.L801B0B4C:
    lbu $v0, 0x14($s1)
    lbu $v1, 0x18($s1)
    lbu $a0, 0x19($s1)
    lbu $a1, 0x1A($s1)
    addu $v0, $v0, $v1
    sb $v0, 0x14($s1)
    lbu $v0, 0x15($s1)
    lbu $v1, 0x16($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sb $v0, 0x15($s1)
    sb $v1, 0x16($s1)
.L801B0B7C:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_comet 801B0B94 DrawCometSmoke
# WHAT IT DOES: Draws one puff of smoke until its animation ends.
# HOW: It does not move.
# Entry: nothing; the running task has the place and counts the frames. Exit: the packet pointer moves on.
.section .text.DrawCometSmoke, "ax", @progbits
.globl DrawCometSmoke
DrawCometSmoke:
    addiu $sp, $sp, -0x20
    ori $a1, $zero, 0x2800
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_801D34B8)
    addiu $s0, $s0, %lo(D_801D34B8)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x2($s1)
    addiu $a0, $s1, 0x4
    jal PlaceScaledBillboard
     sh $v0, 0x0($s0)
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(comet_packet_pointer)
    lw $a3, %lo(comet_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(comet_packet_pointer)
    sw $v0, %lo(comet_packet_pointer)($at)
    bne $v1, $zero, .L801B0C40
     nop
    lhu $v0, 0x2($s1)
    lui $v1, %hi(D_801D3314)
    lw $v1, %lo(D_801D3314)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0C40
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0C40:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
