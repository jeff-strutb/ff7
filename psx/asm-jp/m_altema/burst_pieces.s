# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_altema 801B0074 RunUltimaSpark
# WHAT IT DOES: Draws one spark and moves it on.
# HOW: It has four pictures, each shown for four frames; they run the other way when the task says so. The place is measured from the camera,
#      so the matrix holds only the size and the place. It ends after 15 frames.
# Entry: nothing; the running task is the spark. Exit: the packet pointer moves on.
.section .text.RunUltimaSpark, "ax", @progbits
.globl RunUltimaSpark
RunUltimaSpark:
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
    lh $v0, 0x16($s1)
    nop
    beq $v0, $zero, .L801B00C0
     ori $v0, $zero, 0xF
    lh $v1, 0x2($s1)
    nop
    subu $v0, $v0, $v1
    j .L801B00D0
     sra $v0, $v0, 2
.L801B00C0:
    lhu $v0, 0x2($s1)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 18
.L801B00D0:
    sll $v0, $v0, 5
    lui $at, %hi(D_801C1DF0)
    sb $v0, %lo(D_801C1DF0)($at)
    lhu $v0, 0x12($s1)
    lui $s0, %hi(ultima_spark_matrix)
    addiu $s0, $s0, %lo(ultima_spark_matrix)
    lui $at, %hi(D_801C1E04)
    sh $v0, %lo(D_801C1E04)($at)
    sh $v0, 0x0($s0)
    lh $v0, 0x4($s1)
    nop
    lui $at, %hi(D_801C1E10)
    sw $v0, %lo(D_801C1E10)($at)
    lh $v0, 0x6($s1)
    nop
    lui $at, %hi(D_801C1E14)
    sw $v0, %lo(D_801C1E14)($at)
    lh $v0, 0x8($s1)
    nop
    lui $at, %hi(D_801C1E18)
    sw $v0, %lo(D_801C1E18)($at)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(ultima_spark_request)
    addiu $a0, $a0, %lo(ultima_spark_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(ultima_packet)
    lw $a3, %lo(ultima_packet)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(ultima_packet)
    sw $v0, %lo(ultima_packet)($at)
    bne $v1, $zero, .L801B01C8
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xF
    bne $v0, $zero, .L801B0198
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0198:
    lhu $v0, 0x4($s1)
    lhu $v1, 0xC($s1)
    lhu $a0, 0xE($s1)
    lhu $a1, 0x10($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s1)
    lhu $v1, 0x8($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x6($s1)
    sh $v1, 0x8($s1)
.L801B01C8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_altema 801B01E0 RunUltimaTunnel
# WHAT IT DOES: Draws one piece of the tunnel and moves it on.
# HOW: The model is turned by a quarter and moves along until it has gone its own length. The last piece starts the next one that length behind
#      itself as soon as its place is not below zero, so the tunnel has no gap. From frame 28 on it fades, and in frame 40 all pieces end.
# Entry: nothing; the running task is the piece. Exit: the packet pointer moves on.
.section .text.RunUltimaTunnel, "ax", @progbits
.globl RunUltimaTunnel
RunUltimaTunnel:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    ori $v0, $zero, 0x400
    sw $s2, 0x50($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x54($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $v0, 0x14($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s1, $v1, $s2
    lh $v1, 0x10($s1)
    addiu $v0, $zero, -0x1E
    sw $v0, 0x30($sp)
    sw $v1, 0x2C($sp)
    lh $v0, 0xE($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0xC($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(ultima_tunnel_model)
    addiu $v0, $v0, %lo(ultima_tunnel_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x8
    ori $a0, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $a0, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x1C
    bne $v0, $zero, .L801B02E4
     ori $a2, $zero, 0xC
    addiu $v1, $v1, -0x1C
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $v0, $a0, $v0
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B02E4:
    lui $a0, 0x1F80
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(ultima_packet)
    lw $a3, %lo(ultima_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(ultima_packet)
    sw $v0, %lo(ultima_packet)($at)
    slti $v1, $v1, 0x28
    bne $v1, $zero, .L801B031C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B031C:
    lh $v0, 0x10($s1)
    lh $v1, 0x14($s1)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0338
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0338:
    lh $v0, 0x16($s1)
    nop
    beq $v0, $zero, .L801B03D4
     addiu $v0, $zero, -0x1
    lh $v1, 0x0($s1)
    nop
    beq $v1, $v0, .L801B03D4
     nop
    lh $v0, 0x10($s1)
    nop
    bltz $v0, .L801B03D4
     nop
    lui $a0, %hi(RunUltimaTunnel)
    addiu $a0, $a0, %lo(RunUltimaTunnel)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x2($s1)
    addu $v0, $v0, $s2
    sh $v1, 0x2($v0)
    lhu $v1, 0xC($s1)
    nop
    sh $v1, 0xC($v0)
    lhu $v1, 0xE($s1)
    nop
    sh $v1, 0xE($v0)
    lhu $v1, 0x10($s1)
    lhu $a0, 0x14($s1)
    nop
    subu $v1, $v1, $a0
    sh $v1, 0x10($v0)
    lhu $v1, 0x12($s1)
    nop
    sh $v1, 0x12($v0)
    lhu $a0, 0x14($s1)
    ori $v1, $zero, 0x1
    sh $v1, 0x16($v0)
    sh $a0, 0x14($v0)
    sh $zero, 0x16($s1)
.L801B03D4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0404
     nop
    lhu $v0, 0x10($s1)
    lhu $v1, 0x2($s1)
    lhu $a0, 0x12($s1)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0x10($s1)
    sh $v1, 0x2($s1)
.L801B0404:
    lw $ra, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_altema 801B0420 RunUltimaLight
# WHAT IT DOES: Draws the light in the middle.
# HOW: A half clear model with its own shade that grows for 20 frames and stays for 13 more.
# Entry: nothing; the running task is the light. Exit: the packet pointer moves on.
.section .text.RunUltimaLight, "ax", @progbits
.globl RunUltimaLight
RunUltimaLight:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s1, $v1, $v0
    addu $a0, $s0, $zero
    addiu $v0, $zero, -0x1E
    sw $v0, 0x30($sp)
    ori $v0, $zero, 0x200
    sw $zero, 0x2C($sp)
    sw $v0, 0x34($sp)
    lh $v0, 0xC($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x1F80
    lui $v0, %hi(ultima_light_model)
    addiu $v0, $v0, %lo(ultima_light_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x88
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(ultima_packet)
    lw $a3, %lo(ultima_packet)($a3)
    ori $a2, $zero, 0xC
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(ultima_packet)
    sw $v0, %lo(ultima_packet)($at)
    slti $v1, $v1, 0x20
    bne $v1, $zero, .L801B051C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B051C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0568
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x14
    beq $v0, $zero, .L801B0558
     nop
    lhu $v0, 0xC($s1)
    lhu $v1, 0xE($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0xC($s1)
.L801B0558:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0568:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop
