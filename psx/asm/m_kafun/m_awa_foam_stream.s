# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kafun 801B0308 TakeKahunGrain
# WHAT IT DOES: Finds a free place for a grain and marks it as used.
# HOW: Goes through the table from the front.
# Entry: nothing. Exit: the grain with its age set to 0, or NULL when all are used.
.section .text.TakeKahunGrain, "ax", @progbits
.globl TakeKahunGrain
TakeKahunGrain:
    addu $a0, $zero, $zero
    ori $a2, $zero, 0x1
    lui $a1, %hi(kahun_grains)
    addiu $a1, $a1, %lo(kahun_grains)
    sll $v0, $a0, 16
.L801B031C:
    sra $v1, $v0, 13
    lui $at, %hi(kahun_grains)
    addiu $at, $at, %lo(kahun_grains)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L801B0364
     addiu $v0, $a0, 0x1
    lui $at, %hi(kahun_grains)
    addiu $at, $at, %lo(kahun_grains)
    addu $at, $at, $v1
    sh $a2, 0x0($at)
    lui $at, %hi(D_801D16EE)
    addiu $at, $at, %lo(D_801D16EE)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    j .L801B0380
     addu $v0, $v1, $a1
.L801B0364:
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC8
    bne $v0, $zero, .L801B031C
     sll $v0, $a0, 16
    addu $v0, $zero, $zero
.L801B0380:
    jr $ra
     nop

# @routine m_kafun 801B08B4 DrawKahunCone
# WHAT IT DOES: Draws the swirl from the one actor to the other.
# HOW: A model that turns round its own length, is as long as the way between the two and gets wider. It gets lighter in
#      the first eight frames and darker in the last eight.
# Entry: nothing; the running task holds place, turn, length and width. Exit: the packet pointer moves on.
.section .text.DrawKahunCone, "ax", @progbits
.globl DrawKahunCone
DrawKahunCone:
    addiu $sp, $sp, -0x60
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x2($s1)
    addiu $a0, $s1, 0xC
    subu $v0, $zero, $v0
    sll $v0, $v0, 7
    jal RotMatrixYXZ
     sh $v0, 0xC($s1)
    addiu $a0, $sp, 0x10
    lh $v0, 0x18($s1)
    lui $a2, %hi(D_801D16CC)
    addiu $a2, $a2, %lo(D_801D16CC)
    sw $v0, 0x0($a2)
    lh $v1, 0x1A($s1)
    addiu $a1, $a2, -0x4
    addiu $v1, $v1, 0x100
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(D_801D16D0)
    sw $v0, %lo(D_801D16D0)($at)
    jal ScaleMatrix
     sw $v0, -0x4($a2)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v1, %hi(D_801D16E2)
    addiu $v1, $v1, %lo(D_801D16E2)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(kahun_cone_light)
    lhu $v0, %lo(kahun_cone_light)($v0)
    lui $a3, %hi(kahun_packet_pointer)
    lw $a3, %lo(kahun_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 4
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(kahun_packet_pointer)
    sw $v0, %lo(kahun_packet_pointer)($at)
    bne $v1, $zero, .L801B0A4C
     nop
    lhu $v0, 0x1A($s1)
    lh $v1, 0x2($s1)
    addiu $v0, $v0, 0x8
    slti $v1, $v1, 0x8
    beq $v1, $zero, .L801B09FC
     sh $v0, 0x1A($s1)
    lui $v0, %hi(kahun_cone_light)
    lhu $v0, %lo(kahun_cone_light)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(kahun_cone_light)
    sh $v0, %lo(kahun_cone_light)($at)
.L801B09FC:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x26
    bne $v0, $zero, .L801B0A28
     ori $v1, $zero, 0x2D
    lui $v0, %hi(kahun_cone_light)
    lhu $v0, %lo(kahun_cone_light)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(kahun_cone_light)
    sh $v0, %lo(kahun_cone_light)($at)
.L801B0A28:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0A4C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0A4C:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop
