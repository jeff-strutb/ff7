# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sldfang 801B1720 DrawBloodFangSmokeTask
# WHAT IT DOES: Draws one cloud of smoke of Blood Fang and moves it.
# HOW: The picture lies flat, turned with the attacker, and is twice as long as wide. It gets slower by a sixteenth in each frame. Eight pictures.
# Entry: nothing; the running task is the cloud. Exit: the packet pointer moves on.
.section .text.DrawBloodFangSmokeTask, "ax", @progbits
.globl DrawBloodFangSmokeTask
DrawBloodFangSmokeTask:
    addiu $sp, $sp, -0xA0
    addiu $a0, $sp, 0x10
    sw $s1, 0x8C($sp)
    addiu $s1, $sp, 0x18
    addu $a1, $s1, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s2, 0x90($sp)
    lui $s2, %hi(D_801BCDB4)
    addiu $s2, $s2, %lo(D_801BCDB4)
    sw $ra, 0x98($sp)
    sw $s3, 0x94($sp)
    sw $s0, 0x88($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lhu $v1, 0x2($s3)
    ori $v0, $zero, 0x400
    sh $v0, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v1, 0x0($s2)
    addiu $a0, $sp, 0x10
    lh $v0, 0x4($s3)
    lui $a1, %hi(fang_attacker)
    lw $a1, %lo(fang_attacker)($a1)
    addiu $s0, $sp, 0x38
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s3)
    sll $v1, $a1, 1
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s3)
    addu $v1, $v1, $a1
    sh $zero, 0x10($sp)
    sw $v0, 0x34($sp)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    addu $a0, $s0, $zero
    jal MulMatrix2
     addu $a1, $s1, $zero
    addu $a0, $s1, $zero
    lh $v0, 0x14($s3)
    addiu $a1, $sp, 0x58
    sw $v0, 0x60($sp)
    sw $v0, 0x58($sp)
    sll $v0, $v0, 1
    jal ScaleMatrix
     sw $v0, 0x5C($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s1, $zero
    jal CompMatrix
     addu $a2, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    addiu $a0, $s2, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(fang_packet_pointer)
    lw $a3, %lo(fang_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s3)
    lui $at, %hi(fang_packet_pointer)
    sw $v0, %lo(fang_packet_pointer)($at)
    slti $v1, $v1, 0x7
    bne $v1, $zero, .L801B1874
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B1874:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B18DC
     nop
    lhu $v0, 0x4($s3)
    lhu $a1, 0x2($s3)
    lhu $v1, 0xC($s3)
    lhu $a0, 0xC($s3)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s3)
    lhu $v0, 0x8($s3)
    lhu $v1, 0x10($s3)
    addiu $a1, $a1, 0x1
    sh $a1, 0x2($s3)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s3)
    sll $v0, $a0, 16
    sra $v0, $v0, 20
    lhu $v1, 0x10($s3)
    subu $a0, $a0, $v0
    sh $a0, 0xC($s3)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    subu $v1, $v1, $v0
    sh $v1, 0x10($s3)
.L801B18DC:
    lw $ra, 0x98($sp)
    lw $s3, 0x94($sp)
    lw $s2, 0x90($sp)
    lw $s1, 0x8C($sp)
    lw $s0, 0x88($sp)
    addiu $sp, $sp, 0xA0
    jr $ra
     nop

# @routine m_sldfang 801B18FC DrawFangShardsTask
# WHAT IT DOES: Draws one group of shards and moves them.
# HOW: The shards stand in a list that goes round. Each faces the camera and gets slower by a sixteenth in each frame. The picture changes every
#      four frames. While the battle is paused the first shard of the group is drawn in place of all.
# Entry: nothing; the running task has the first shard and how many they are. Exit: the packet pointer moves on.
.section .text.DrawFangShardsTask, "ax", @progbits
.globl DrawFangShardsTask
DrawFangShardsTask:
    addiu $sp, $sp, -0x88
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x84($sp)
    sw $fp, 0x80($sp)
    sw $s7, 0x7C($sp)
    sw $s6, 0x78($sp)
    sw $s5, 0x74($sp)
    sw $s4, 0x70($sp)
    sw $s3, 0x6C($sp)
    sw $s2, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    addu $t0, $v0, $v1
    lh $v0, 0x2($t0)
    nop
    bgez $v0, .L801B1954
     sw $zero, 0x48($sp)
    addiu $v0, $v0, 0x3
.L801B1954:
    sra $v0, $v0, 2
    lui $at, %hi(D_801BCDC0)
    sh $v0, %lo(D_801BCDC0)($at)
    lh $v0, 0xC($t0)
    lh $fp, 0x14($t0)
    blez $v0, .L801B1AF0
     sll $v1, $fp, 1
    addu $v1, $v1, $fp
    sll $v1, $v1, 3
    lui $v0, %hi(D_801D4DEC)
    addiu $v0, $v0, %lo(D_801D4DEC)
    addu $s5, $v1, $v0
    addiu $a0, $v0, -0x2
    addu $s4, $v1, $a0
    addiu $a0, $v0, -0x4
    addu $s0, $v1, $a0
    addiu $a0, $v0, -0x8
    addu $s7, $v1, $a0
    addiu $a0, $v0, -0xA
    addu $s6, $v1, $a0
    addiu $v0, $v0, -0xC
    addu $s3, $v1, $v0
    addu $s1, $v1, $zero
.L801B19B0:
    lui $s2, %hi(D_801D4DE0)
    addiu $s2, $s2, %lo(D_801D4DE0)
    lui $at, %hi(D_801D4DF2)
    addiu $at, $at, %lo(D_801D4DF2)
    addu $at, $at, $s1
    lhu $a2, 0x0($at)
    addu $a0, $s1, $s2
    sw $t0, 0x58($sp)
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $a0, %hi(fang_shard_request)
    addiu $a0, $a0, %lo(fang_shard_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(fang_packet_pointer)
    lw $a3, %lo(fang_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lw $t0, 0x58($sp)
    lui $at, %hi(fang_packet_pointer)
    sw $v0, %lo(fang_packet_pointer)($at)
    bne $v1, $zero, .L801B1AD8
     nop
    addiu $s1, $s1, 0x18
    lhu $v0, 0x0($s3)
    lhu $v1, 0x0($s0)
    addiu $fp, $fp, 0x1
    addu $v0, $v0, $v1
    sh $v0, 0x0($s3)
    lhu $v0, 0x0($s6)
    lhu $v1, 0x0($s4)
    addiu $s3, $s3, 0x18
    addu $v0, $v0, $v1
    sh $v0, 0x0($s6)
    lhu $v0, 0x0($s7)
    lhu $v1, 0x0($s5)
    addiu $s6, $s6, 0x18
    addu $v0, $v0, $v1
    sh $v0, 0x0($s7)
    lhu $v1, 0x0($s0)
    addiu $s7, $s7, 0x18
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    subu $v1, $v1, $v0
    sh $v1, 0x0($s0)
    lhu $v1, 0x0($s4)
    addiu $s0, $s0, 0x18
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    subu $v1, $v1, $v0
    sh $v1, 0x0($s4)
    lhu $v1, 0x0($s5)
    addiu $s4, $s4, 0x18
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    subu $v1, $v1, $v0
    sh $v1, 0x0($s5)
    slti $v0, $fp, 0xDE
    bne $v0, $zero, .L801B1AD8
     addiu $s5, $s5, 0x18
    addiu $s5, $s2, 0xC
    addiu $s4, $s2, 0xA
    addiu $s0, $s2, 0x8
    addiu $s7, $s2, 0x4
    addiu $s6, $s2, 0x2
    addu $s3, $s2, $zero
    addu $s1, $zero, $zero
    addu $fp, $zero, $zero
.L801B1AD8:
    lw $t1, 0x48($sp)
    lh $v0, 0xC($t0)
    addiu $t1, $t1, 0x1
    slt $v0, $t1, $v0
    bne $v0, $zero, .L801B19B0
     sw $t1, 0x48($sp)
.L801B1AF0:
    lh $v0, 0x2($t0)
    nop
    slti $v0, $v0, 0xB
    bne $v0, $zero, .L801B1B08
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($t0)
.L801B1B08:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1B2C
     nop
    lhu $v0, 0x2($t0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($t0)
.L801B1B2C:
    lw $ra, 0x84($sp)
    lw $fp, 0x80($sp)
    lw $s7, 0x7C($sp)
    lw $s6, 0x78($sp)
    lw $s5, 0x74($sp)
    lw $s4, 0x70($sp)
    lw $s3, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine m_sldfang 801B1B60 DrawFangShardDotsTask
# WHAT IT DOES: Draws 18 shards as single grey dots and moves them. Nothing is known to start it.
# HOW: A shard that is out of the view gets its mark, and none of the shards behind it is reached then. The dots do not get slower. The task ends
#      after its fifth frame.
# Entry: nothing; the running task has the first shard. Exit: the packet pointer moves on.
.section .text.DrawFangShardDotsTask, "ax", @progbits
.globl DrawFangShardDotsTask
DrawFangShardDotsTask:
    addiu $sp, $sp, -0x58
    sw $s0, 0x30($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    lui $t0, 0xFF
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    ori $t0, $t0, 0xFFFF
    sw $s2, 0x38($sp)
    lui $s2, %hi(fang_packet_pointer)
    lw $s2, %lo(fang_packet_pointer)($s2)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x54($sp)
    sw $fp, 0x50($sp)
    sw $s7, 0x4C($sp)
    sw $s6, 0x48($sp)
    sw $s5, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s1, 0x34($sp)
    sw $zero, 0x20($sp)
    sw $t0, 0x28($sp)
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    jal SetRotMatrix
     sw $v0, 0x18($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $s7, $s2, 0x7
    lw $t0, 0x18($sp)
    lui $v1, %hi(D_801D4DE4)
    addiu $v1, $v1, %lo(D_801D4DE4)
    lh $s6, 0x14($t0)
    addiu $a0, $v1, -0x2
    sll $v0, $s6, 1
    addu $v0, $v0, $s6
    sll $v0, $v0, 3
    addu $s5, $v0, $v1
    addu $s4, $v0, $a0
    addiu $a0, $v1, -0x4
    addu $s1, $v0, $a0
    addiu $v1, $v1, -0x8
    addu $s3, $v0, $v1
    addu $s0, $v0, $zero
.L801B1C18:
    lh $v0, 0x0($s3)
    nop
    bne $v0, $zero, .L801B1D68
     addiu $a1, $s2, 0x8
    lui $fp, %hi(D_801D4DE0)
    addiu $fp, $fp, %lo(D_801D4DE0)
    addu $a0, $s0, $fp
    addiu $a2, $sp, 0x10
    jal RotTransPers
     addiu $a3, $sp, 0x14
    addu $a0, $v0, $zero
    lw $v0, 0x14($sp)
    lui $v1, 0x6
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B1C60
     ori $v0, $zero, 0x1
    j .L801B1D68
     sh $v0, 0x0($s3)
.L801B1C60:
    lui $v0, 0x68
    ori $v0, $v0, 0x6868
    sw $v0, -0x3($s7)
    ori $v0, $zero, 0x2
    sb $v0, -0x4($s7)
    ori $v0, $zero, 0x6A
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    lui $t0, 0xFF00
    sb $v0, 0x0($s7)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lw $v1, 0x0($s2)
    addu $a0, $a0, $v0
    and $v1, $v1, $t0
    lw $v0, 0x70($a0)
    lw $t0, 0x28($sp)
    addiu $s7, $s7, 0xC
    and $v0, $v0, $t0
    or $v1, $v1, $v0
    and $a1, $s2, $t0
    sw $v1, 0x0($s2)
    addiu $s2, $s2, 0xC
    lui $t0, 0xFF00
    lw $v0, 0x70($a0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    and $v0, $v0, $t0
    or $v0, $v0, $a1
    bne $v1, $zero, .L801B1D68
     sw $v0, 0x70($a0)
    addiu $s3, $s3, 0x18
    lhu $v0, 0x0($s1)
    lui $at, %hi(D_801D4DE8)
    addiu $at, $at, %lo(D_801D4DE8)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    addiu $s6, $s6, 0x1
    addu $v0, $v0, $v1
    sh $v0, 0x0($s1)
    lhu $v0, 0x0($s4)
    lui $at, %hi(D_801D4DEA)
    addiu $at, $at, %lo(D_801D4DEA)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    addiu $s1, $s1, 0x18
    addu $v0, $v0, $v1
    sh $v0, 0x0($s4)
    addiu $s4, $s4, 0x18
    lhu $v0, 0x0($s5)
    lui $at, %hi(D_801D4DEC)
    addiu $at, $at, %lo(D_801D4DEC)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    addiu $s0, $s0, 0x18
    addu $v0, $v0, $v1
    sh $v0, 0x0($s5)
    slti $v0, $s6, 0xDE
    bne $v0, $zero, .L801B1D68
     addiu $s5, $s5, 0x18
    addiu $s5, $fp, 0x4
    addiu $s4, $fp, 0x2
    addu $s1, $fp, $zero
    addiu $s3, $s1, -0x4
    addu $s0, $zero, $zero
    addu $s6, $zero, $zero
.L801B1D68:
    lw $t0, 0x20($sp)
    nop
    addiu $t0, $t0, 0x1
    slti $v0, $t0, 0x12
    bne $v0, $zero, .L801B1C18
     sw $t0, 0x20($sp)
    lw $t0, 0x18($sp)
    nop
    lh $v0, 0x2($t0)
    lui $at, %hi(fang_packet_pointer)
    sw $s2, %lo(fang_packet_pointer)($at)
    slti $v0, $v0, 0x5
    bne $v0, $zero, .L801B1DA4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($t0)
.L801B1DA4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1DD0
     nop
    lw $t0, 0x18($sp)
    nop
    lhu $v0, 0x2($t0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($t0)
.L801B1DD0:
    lw $ra, 0x54($sp)
    lw $fp, 0x50($sp)
    lw $s7, 0x4C($sp)
    lw $s6, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_sldfang 801B1E04 StartSledFangShardsTask
# WHAT IT DOES: Throws the shards of Sled Fang off the target.
# HOW: Eight in each of the first three frames, in one group. They fly towards the side the attacker came from, spread to all others, and start up to
#      260 away from the middle. Speed and size are random. The task ends after frame 6.
# Entry: nothing; the running task has the target's place. Exit: new shards and the tasks that draw them.
.section .text.StartSledFangShardsTask, "ax", @progbits
.globl StartSledFangShardsTask
StartSledFangShardsTask:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x78
    sw $ra, 0x70($sp)
    sw $s5, 0x6C($sp)
    sw $s4, 0x68($sp)
    sw $s3, 0x64($sp)
    sw $s2, 0x60($sp)
    sw $s1, 0x5C($sp)
    bne $v0, $zero, .L801B2190
     sw $s0, 0x58($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s2, $v0, $s0
    lhu $v0, 0x2($s2)
    nop
    sltiu $v0, $v0, 0x3
    beq $v0, $zero, .L801B2168
     nop
    lui $a0, %hi(DrawFangShardsTask)
    addiu $a0, $a0, %lo(DrawFangShardsTask)
    lui $s1, %hi(fang_next_shard)
    lw $s1, %lo(fang_next_shard)($s1)
    jal StartEffectTask
     ori $s5, $zero, 0xDDD
    addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x18
    addu $s4, $zero, $zero
    sll $v0, $v0, 5
    addu $v0, $v0, $s0
    lui $a2, %hi(fang_attacker)
    lw $a2, %lo(fang_attacker)($a2)
    ori $v1, $zero, 0x8
    sh $v1, 0xC($v0)
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sh $s1, 0x14($v0)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    sh $zero, 0x10($sp)
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addiu $s3, $sp, 0x38
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $s0, $v0, 3
.L801B1EE8:
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B1F04
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B1F04:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    jal func_80042DA8
     sw $v0, 0x38($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1F2C
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B1F2C:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    jal func_80042DA8
     sw $v0, 0x3C($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1F50
     addu $a0, $s3, $zero
    addiu $v0, $v1, 0x7FF
.L801B1F50:
    addu $a1, $s3, $zero
    sra $v0, $v0, 11
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x800
    subu $v0, $zero, $v0
    jal func_8003A08C
     sw $v0, 0x40($sp)
    addiu $a0, $sp, 0x18
    addu $a1, $s3, $zero
    jal ApplyMatrixLV
     addu $a2, $s3, $zero
    lui $at, %hi(fang_shards)
    addiu $at, $at, %lo(fang_shards)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
    jal func_80042DA8
     addiu $s1, $s1, 0x1
    lui $v1, 0x7E07
    ori $v1, $v1, 0xE07F
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 7
    subu $a1, $v1, $a0
    sll $v1, $a1, 6
    addu $v1, $v1, $a1
    sll $v1, $v1, 2
    lw $a0, 0x38($sp)
    subu $a1, $v0, $v1
    mult $a1, $a0
    lhu $v1, 0x4($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801D4DE0)
    addiu $at, $at, %lo(D_801D4DE0)
    addu $at, $at, $s0
    sh $v1, 0x0($at)
    lw $v0, 0x3C($sp)
    nop
    mult $a1, $v0
    lhu $v1, 0x6($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801D4DE2)
    addiu $at, $at, %lo(D_801D4DE2)
    addu $at, $at, $s0
    sh $v1, 0x0($at)
    lw $v0, 0x40($sp)
    nop
    mult $a1, $v0
    lhu $v1, 0x8($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801D4DE4)
    addiu $at, $at, %lo(D_801D4DE4)
    addu $at, $at, $s0
    sh $v1, 0x0($at)
    jal func_80042DA8
     nop
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $v0, $v0, $a0
    lw $v1, 0x38($sp)
    addiu $a1, $v0, 0x122
    mult $a1, $v1
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801D4DE8)
    addiu $at, $at, %lo(D_801D4DE8)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lw $v0, 0x3C($sp)
    nop
    mult $a1, $v0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801D4DEA)
    addiu $at, $at, %lo(D_801D4DEA)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lw $v0, 0x40($sp)
    nop
    mult $a1, $v0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801D4DEC)
    addiu $at, $at, %lo(D_801D4DEC)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal func_80042DA8
     nop
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 10
    subu $v0, $v0, $v1
    addiu $a1, $v0, 0xC00
    mult $s5, $a1
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801D4DF2)
    addiu $at, $at, %lo(D_801D4DF2)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    slti $v0, $s1, 0xDE
    bne $v0, $zero, .L801B2150
     addiu $s0, $s0, 0x18
    addu $s0, $zero, $zero
    addu $s1, $zero, $zero
.L801B2150:
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x8
    bne $v0, $zero, .L801B1EE8
     nop
    lui $at, %hi(fang_next_shard)
    sw $s1, %lo(fang_next_shard)($at)
.L801B2168:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L801B2180
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B2180:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B2190:
    lw $ra, 0x70($sp)
    lw $s5, 0x6C($sp)
    lw $s4, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_sldfang 801B21B8 StartBloodFangBurstTask
# WHAT IT DOES: Throws the smoke and the shards of Blood Fang.
# HOW: In frames 1 to 4 four clouds each, near the ground on one side of the target, which drift off where the attacker looks. In the first three
#      frames eleven shards each, made as those of Sled Fang. The task ends after frame 14.
# Entry: nothing; the running task has the target's place. Exit: new shards and tasks.
.section .text.StartBloodFangBurstTask, "ax", @progbits
.globl StartBloodFangBurstTask
StartBloodFangBurstTask:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x78
    sw $ra, 0x70($sp)
    sw $s5, 0x6C($sp)
    sw $s4, 0x68($sp)
    sw $s3, 0x64($sp)
    sw $s2, 0x60($sp)
    sw $s1, 0x5C($sp)
    bne $v0, $zero, .L801B2790
     sw $s0, 0x58($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L801B2440
     addiu $a0, $sp, 0x10
    ori $s5, $zero, 0x2333
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    ori $s3, $zero, 0x600
    lui $a2, %hi(fang_attacker)
    lw $a2, %lo(fang_attacker)($a2)
    addu $s4, $zero, $zero
    sh $zero, 0x10($sp)
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addiu $s1, $sp, 0x48
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    addu $a0, $s0, $zero
    lui $a1, %hi(fang_look_axis)
    addiu $a1, $a1, %lo(fang_look_axis)
    jal ApplyMatrixLV
     addiu $a2, $sp, 0x38
.L801B2284:
    lui $a0, %hi(DrawBloodFangSmokeTask)
    addiu $a0, $a0, %lo(DrawBloodFangSmokeTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $v0, $v1
    addu $v1, $v0, $zero
    bgez $v1, .L801B22BC
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B22BC:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    sw $v0, 0x48($sp)
    jal func_80042DA8
     sw $zero, 0x4C($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B22E4
     addu $a0, $s1, $zero
    addiu $v0, $v1, 0x7FF
.L801B22E4:
    addu $a1, $s1, $zero
    sra $v0, $v0, 11
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    jal func_8003A08C
     sw $v0, 0x50($sp)
    addiu $a0, $sp, 0x18
    addu $a1, $s1, $zero
    jal ApplyMatrixLV
     addu $a2, $s1, $zero
    jal func_80042DA8
     addiu $s4, $s4, 0x1
    div $zero, $v0, $s3
    bne $s3, $zero, .L801B2324
     nop
    break 7
.L801B2324:
    addiu $at, $zero, -0x1
    bne $s3, $at, .L801B233C
     lui $at, 0x8000
    bne $v0, $at, .L801B233C
     nop
    break 6
.L801B233C:
    mfhi $a0
    sra $v0, $s3, 1
    lw $v1, 0x48($sp)
    addu $a1, $v0, $a0
    mult $a1, $v1
    lhu $v1, 0x4($s2)
    addiu $v0, $zero, -0x50
    sh $v0, 0x6($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x4($s0)
    lw $v0, 0x50($sp)
    nop
    mult $a1, $v0
    lhu $v1, 0x8($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0x8($s0)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    lw $v1, 0x38($sp)
    addiu $a1, $v0, 0x64
    mult $a1, $v1
    sh $zero, 0xE($s0)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0xC($s0)
    lw $v0, 0x40($sp)
    nop
    mult $a1, $v0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x10($s0)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 10
    subu $v0, $v0, $v1
    addiu $a1, $v0, 0xA00
    mult $s5, $a1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x14($s0)
    slti $v0, $s4, 0x4
    bne $v0, $zero, .L801B2284
     nop
.L801B2440:
    lhu $v0, 0x2($s2)
    nop
    sltiu $v0, $v0, 0x3
    beq $v0, $zero, .L801B2768
     nop
    lui $a0, %hi(DrawFangShardsTask)
    addiu $a0, $a0, %lo(DrawFangShardsTask)
    lui $s1, %hi(fang_next_shard)
    lw $s1, %lo(fang_next_shard)($s1)
    jal StartEffectTask
     ori $s5, $zero, 0xDDD
    addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x18
    addu $s4, $zero, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $a2, %hi(fang_attacker)
    lw $a2, %lo(fang_attacker)($a2)
    ori $v1, $zero, 0xB
    sh $v1, 0xC($v0)
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sh $s1, 0x14($v0)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    sh $zero, 0x10($sp)
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addiu $s3, $sp, 0x38
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $s0, $v0, 3
.L801B24E8:
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B2504
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B2504:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    jal func_80042DA8
     sw $v0, 0x38($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B252C
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B252C:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    jal func_80042DA8
     sw $v0, 0x3C($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B2550
     addu $a0, $s3, $zero
    addiu $v0, $v1, 0x7FF
.L801B2550:
    addu $a1, $s3, $zero
    sra $v0, $v0, 11
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x800
    subu $v0, $zero, $v0
    jal func_8003A08C
     sw $v0, 0x40($sp)
    addiu $a0, $sp, 0x18
    addu $a1, $s3, $zero
    jal ApplyMatrixLV
     addu $a2, $s3, $zero
    lui $at, %hi(fang_shards)
    addiu $at, $at, %lo(fang_shards)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
    jal func_80042DA8
     addiu $s1, $s1, 0x1
    lui $v1, 0x7E07
    ori $v1, $v1, 0xE07F
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 7
    subu $a1, $v1, $a0
    sll $v1, $a1, 6
    addu $v1, $v1, $a1
    sll $v1, $v1, 2
    lw $a0, 0x38($sp)
    subu $a1, $v0, $v1
    mult $a1, $a0
    lhu $v1, 0x4($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801D4DE0)
    addiu $at, $at, %lo(D_801D4DE0)
    addu $at, $at, $s0
    sh $v1, 0x0($at)
    lw $v0, 0x3C($sp)
    nop
    mult $a1, $v0
    lhu $v1, 0x6($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801D4DE2)
    addiu $at, $at, %lo(D_801D4DE2)
    addu $at, $at, $s0
    sh $v1, 0x0($at)
    lw $v0, 0x40($sp)
    nop
    mult $a1, $v0
    lhu $v1, 0x8($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801D4DE4)
    addiu $at, $at, %lo(D_801D4DE4)
    addu $at, $at, $s0
    sh $v1, 0x0($at)
    jal func_80042DA8
     nop
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $v0, $v0, $a0
    lw $v1, 0x38($sp)
    addiu $a1, $v0, 0x122
    mult $a1, $v1
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801D4DE8)
    addiu $at, $at, %lo(D_801D4DE8)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lw $v0, 0x3C($sp)
    nop
    mult $a1, $v0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801D4DEA)
    addiu $at, $at, %lo(D_801D4DEA)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lw $v0, 0x40($sp)
    nop
    mult $a1, $v0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801D4DEC)
    addiu $at, $at, %lo(D_801D4DEC)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal func_80042DA8
     nop
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 10
    subu $v0, $v0, $v1
    addiu $a1, $v0, 0xC00
    mult $s5, $a1
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801D4DF2)
    addiu $at, $at, %lo(D_801D4DF2)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    slti $v0, $s1, 0xDE
    bne $v0, $zero, .L801B2750
     addiu $s0, $s0, 0x18
    addu $s0, $zero, $zero
    addu $s1, $zero, $zero
.L801B2750:
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0xB
    bne $v0, $zero, .L801B24E8
     nop
    lui $at, %hi(fang_next_shard)
    sw $s1, %lo(fang_next_shard)($at)
.L801B2768:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0xE
    bne $v0, $zero, .L801B2780
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B2780:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B2790:
    lw $ra, 0x70($sp)
    lw $s5, 0x6C($sp)
    lw $s4, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop
