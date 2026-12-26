# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wep4 801B08D0 DrawAireTamRock
# WHAT IT DOES: Moves and draws one rock that flies up from the ground.
# HOW: It is one of three kinds and tumbles about x and z. It rises, slows down and then goes on rising by 50 units a frame. In its last 6 frames it
#      fades. While the battle is paused it is drawn but does not move.
# Entry: nothing; the running task is the rock: step.vx and step.vz are its turns, valueC its size, valueD its kind, target its last frame and
#        otherActor the frame in which it starts to fade. Exit: the packet pointer moves on.
.section .text.DrawAireTamRock, "ax", @progbits
.globl DrawAireTamRock
DrawAireTamRock:
    addiu $sp, $sp, -0x78
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $a0, $sp, 0x10
    sw $ra, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0xC($s1)
    addiu $s0, $sp, 0x18
    sh $zero, 0x12($sp)
    sh $v0, 0x10($sp)
    lhu $v0, 0x10($s1)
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
    lh $v0, 0x14($s1)
    addiu $a1, $sp, 0x58
    sw $v0, 0x60($sp)
    sw $v0, 0x5C($sp)
    jal ScaleMatrix
     sw $v0, 0x58($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $v0, 0x18($s1)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(aire_tam_rock_models)
    addiu $at, $at, %lo(aire_tam_rock_models)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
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
    lui $at, %hi(D_1F800000)
    sw $v1, %lo(D_1F800000)($at)
    lh $v0, 0x2($s1)
    lh $v1, 0x1E($s1)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0A24
     lui $a0, 0x1F80
    ori $v0, $zero, 0x8
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lh $v1, 0x2($s1)
    lh $v0, 0x1E($s1)
    nop
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x80
    subu $v1, $v1, $v0
    lui $at, %hi(D_1F80000A)
    sh $v1, %lo(D_1F80000A)($at)
.L801B0A24:
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(aire_tam_packet_pointer)
    lw $a3, %lo(aire_tam_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lh $a0, 0x1C($s1)
    lui $at, %hi(aire_tam_packet_pointer)
    sw $v0, %lo(aire_tam_packet_pointer)($at)
    slt $v1, $v1, $a0
    bne $v1, $zero, .L801B0A60
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0A60:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0AF4
     nop
    lhu $v1, 0x6($s1)
    lhu $a0, 0xE($s1)
    lhu $v0, 0xE($s1)
    lhu $a1, 0x12($s1)
    addu $v1, $v1, $a0
    addu $v0, $v0, $a1
    sh $v0, 0xE($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, -0x31
    bne $v0, $zero, .L801B0AB0
     sh $v1, 0x6($s1)
    addiu $v0, $zero, -0x32
    j .L801B0AC8
     sh $v0, 0xE($s1)
.L801B0AB0:
    lhu $v1, 0x12($s1)
    nop
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    addu $v1, $v1, $v0
    sh $v1, 0x12($s1)
.L801B0AC8:
    lhu $a0, 0x2($s1)
    lhu $v0, 0xC($s1)
    lhu $a1, 0x16($s1)
    lhu $v1, 0x10($s1)
    lhu $a2, 0x1A($s1)
    addiu $a0, $a0, 0x1
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0xC($s1)
    sh $v1, 0x10($s1)
    sh $a0, 0x2($s1)
.L801B0AF4:
    lw $ra, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_wep4 801B0B0C DrawAireTamBlast
# WHAT IT DOES: Draws one pillar of the blast.
# HOW: It waits its own number of frames first. The model stands on the ground and turns about the upright axis. Its height grows from 0 by half of
#      the size, then by half of that and so on, while its width stays. It fades from frame 12 on and ends after frame 20. While the battle is paused
#      it is drawn but does not go on.
# Entry: nothing; the running task is the pillar: target is its wait, step.vx its turn, valueC its width and valueD its height. Exit: the packet
#        pointer moves on.
.section .text.DrawAireTamBlast, "ax", @progbits
.globl DrawAireTamBlast
DrawAireTamBlast:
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
    lh $v0, 0x1C($s1)
    nop
    blez $v0, .L801B0B60
     addu $v1, $v0, $zero
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0D04
     addiu $v0, $v1, -0x1
    j .L801B0D04
     sh $v0, 0x1C($s1)
.L801B0B60:
    addiu $a0, $sp, 0x10
    addiu $s0, $sp, 0x18
    sh $zero, 0x10($sp)
    lhu $v0, 0xC($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    nop
    sw $v0, 0x34($sp)
    lh $v0, 0x14($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x40($sp)
    sw $v0, 0x38($sp)
    lh $v0, 0x18($s1)
    addiu $a1, $sp, 0x38
    jal ScaleMatrix
     sw $v0, 0x3C($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(aire_tam_blast_model)
    addiu $v0, $v0, %lo(aire_tam_blast_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x8
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0xC
    bne $v0, $zero, .L801B0C58
     lui $a0, 0x1F80
    addiu $v1, $v1, -0xC
    sll $v1, $v1, 4
    ori $v0, $zero, 0x80
    subu $v0, $v0, $v1
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B0C58:
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(aire_tam_packet_pointer)
    lw $a3, %lo(aire_tam_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(aire_tam_packet_pointer)
    sw $v0, %lo(aire_tam_packet_pointer)($at)
    slti $v1, $v1, 0x14
    bne $v1, $zero, .L801B0C90
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0C90:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0D04
     nop
    lhu $v0, 0xC($s1)
    lhu $v1, 0xE($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0xC($s1)
    lhu $v0, 0x18($s1)
    lhu $v1, 0x1A($s1)
    lhu $a0, 0x1A($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x18($s1)
    sll $v0, $a0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    lh $v0, 0x18($s1)
    subu $a0, $a0, $v1
    bgez $v0, .L801B0CF4
     sh $a0, 0x1A($s1)
    sh $zero, 0x18($s1)
.L801B0CF4:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0D04:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop
