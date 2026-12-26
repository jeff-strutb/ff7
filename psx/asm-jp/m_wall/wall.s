# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wall 801B0020 DrawWall
# WHAT IT DOES: Draws the barrier in front of a target.
# HOW: It shrinks from three times its size to 1 in 16 frames, comes out of the dark in the first 8, stays for 16 and goes dark in the last 8 of its
#      32 frames. The spell's darkness is added to that. While the battle is paused it is drawn but does not go on.
# Entry: nothing; the running task is the barrier: place, and step for its turn. Exit: the packet pointer moves on.
.section .text.DrawWall, "ax", @progbits
.globl DrawWall
DrawWall:
    addiu $sp, $sp, -0x50
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x10
    beq $v0, $zero, .L801B007C
     sll $v0, $v1, 13
    subu $v0, $zero, $v0
    bgez $v0, .L801B0070
     nop
    addiu $v0, $v0, 0xF
.L801B0070:
    sra $v0, $v0, 4
    j .L801B0080
     addiu $v1, $v0, 0x3000
.L801B007C:
    ori $v1, $zero, 0x1000
.L801B0080:
    lui $v0, %hi(wall_size)
    lw $v0, %lo(wall_size)($v0)
    nop
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x18($sp)
    sw $v0, 0x14($sp)
    sw $v0, 0x10($sp)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B00C4
     ori $v0, $zero, 0x1000
    sll $v1, $v1, 9
    j .L801B00F0
     subu $s2, $v0, $v1
.L801B00C4:
    addiu $v1, $v1, -0x8
    slti $v0, $v1, 0x10
    beq $v0, $zero, .L801B00DC
     addiu $v1, $v1, -0x10
    j .L801B00EC
     addu $s2, $zero, $zero
.L801B00DC:
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B00F0
     ori $v0, $zero, 0x1000
    sll $s2, $v1, 9
.L801B00EC:
    ori $v0, $zero, 0x1000
.L801B00F0:
    lui $v1, %hi(wall_darkness)
    lw $v1, %lo(wall_darkness)($v1)
    subu $v0, $v0, $s2
    mult $v0, $v1
    addiu $a0, $s1, 0xC
    addiu $s0, $sp, 0x20
    addu $a1, $s0, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal RotMatrixYXZ
     addu $s2, $s2, $v0
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x34($sp)
    lh $v0, 0x6($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x38($sp)
    lh $v0, 0x8($s1)
    addiu $a1, $sp, 0x10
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
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $v0, %hi(D_801B16F6)
    addiu $v0, $v0, %lo(D_801B16F6)
    addiu $a0, $v0, -0xA
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(wall_packets)
    lw $a3, %lo(wall_packets)($a3)
    ori $a2, $zero, 0xC
    sh $s2, 0x0($v0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(wall_packets)
    sw $v0, %lo(wall_packets)($at)
    bne $v1, $zero, .L801B01E4
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x20
    bne $v0, $zero, .L801B01E4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B01E4:
    lw $ra, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_wall 801B0200 DrawWallEcho
# WHAT IT DOES: Draws one echo of the barrier.
# HOW: It shrinks like the barrier for 16 frames, but only comes out of the dark for 8 of them and goes back into it in the other 8. While the
#      battle is paused it is drawn but does not go on.
# Entry: nothing; the running task is the echo: place, and step for its turn. Exit: the packet pointer moves on.
.section .text.DrawWallEcho, "ax", @progbits
.globl DrawWallEcho
DrawWallEcho:
    addiu $sp, $sp, -0x50
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    nop
    sll $v0, $v0, 13
    subu $v0, $zero, $v0
    bgez $v0, .L801B0248
     nop
    addiu $v0, $v0, 0xF
.L801B0248:
    sra $v0, $v0, 4
    lui $v1, %hi(wall_size)
    lw $v1, %lo(wall_size)($v1)
    addiu $v0, $v0, 0x3000
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x18($sp)
    sw $v0, 0x14($sp)
    sw $v0, 0x10($sp)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B0290
     ori $v0, $zero, 0x1000
    sll $v1, $v1, 9
    j .L801B02A4
     subu $s2, $v0, $v1
.L801B0290:
    addiu $v1, $v1, -0x8
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B02A4
     ori $v0, $zero, 0x1000
    sll $s2, $v1, 9
.L801B02A4:
    lui $v1, %hi(wall_darkness)
    lw $v1, %lo(wall_darkness)($v1)
    subu $v0, $v0, $s2
    mult $v0, $v1
    addiu $a0, $s1, 0xC
    addiu $s0, $sp, 0x20
    addu $a1, $s0, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal RotMatrixYXZ
     addu $s2, $s2, $v0
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x34($sp)
    lh $v0, 0x6($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x38($sp)
    lh $v0, 0x8($s1)
    addiu $a1, $sp, 0x10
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
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $v0, %hi(D_801B1706)
    addiu $v0, $v0, %lo(D_801B1706)
    addiu $a0, $v0, -0xA
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(wall_packets)
    lw $a3, %lo(wall_packets)($a3)
    ori $a2, $zero, 0xC
    sh $s2, 0x0($v0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(wall_packets)
    sw $v0, %lo(wall_packets)($at)
    bne $v1, $zero, .L801B0398
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B0398
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0398:
    lw $ra, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_wall 801B03B4 RunWall
# WHAT IT DOES: The timetable of the spell on one target.
# HOW: The barrier begins in frame 0, its echoes in frames 4 and 8. In frame 16 the hit is shown and the timetable ends. Nothing happens while the
#      battle is paused.
# Entry: nothing; the running task is the timetable: valueC is the target. Exit: tasks of the barrier and its echoes.
.section .text.RunWall, "ax", @progbits
.globl RunWall
RunWall:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0554
     addu $s0, $v0, $s1
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B0450
     nop
    lui $a0, %hi(DrawWall)
    addiu $a0, $a0, %lo(DrawWall)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    lwl $v0, 0xF($s0)
    lwr $v0, 0xC($s0)
    lwl $v1, 0x13($s0)
    lwr $v1, 0x10($s0)
    swl $v0, 0xF($a2)
    swr $v0, 0xC($a2)
    swl $v1, 0x13($a2)
    swr $v1, 0x10($a2)
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
.L801B0450:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L801B04C0
     ori $v0, $zero, 0x8
    lui $a0, %hi(DrawWallEcho)
    addiu $a0, $a0, %lo(DrawWallEcho)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    lwl $v0, 0xF($s0)
    lwr $v0, 0xC($s0)
    lwl $v1, 0x13($s0)
    lwr $v1, 0x10($s0)
    swl $v0, 0xF($a2)
    swr $v0, 0xC($a2)
    swl $v1, 0x13($a2)
    swr $v1, 0x10($a2)
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x8
.L801B04C0:
    bne $v1, $v0, .L801B0520
     nop
    lui $a0, %hi(DrawWallEcho)
    addiu $a0, $a0, %lo(DrawWallEcho)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    lwl $v0, 0xF($s0)
    lwr $v0, 0xC($s0)
    lwl $v1, 0x13($s0)
    lwr $v1, 0x10($s0)
    swl $v0, 0xF($a2)
    swr $v0, 0xC($a2)
    swl $v1, 0x13($a2)
    swr $v1, 0x10($a2)
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
.L801B0520:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x10
    bne $v1, $v0, .L801B0544
     nop
    lh $a0, 0x14($s0)
    jal ShowTargetHit
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0544:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0554:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_wall 801B056C StartWallOnTarget
# WHAT IT DOES: Starts the timetable of the spell on one target.
# HOW: The barrier stands in front of the target, as far from its middle as its body reaches, and is turned like it.
# Entry: the target. Exit: the timetable's task runs.
.section .text.StartWallOnTarget, "ax", @progbits
.globl StartWallOnTarget
StartWallOnTarget:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    lui $a0, %hi(RunWall)
    addiu $a0, $a0, %lo(RunWall)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    addu $a0, $s2, $zero
    sll $s1, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s1, $s1, $v0
    sll $v0, $s2, 1
    addu $v0, $v0, $s2
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $s2
    sll $s0, $s0, 2
    lui $v0, %hi(battleModels)
    addiu $v0, $v0, %lo(battleModels)
    addu $s0, $s0, $v0
    lbu $a1, 0x2B($s0)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    lh $a0, 0x162($s0)
    jal rsin
     nop
    lh $v1, 0x12($s0)
    nop
    mult $v0, $v1
    lhu $v1, 0x4($s1)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sh $v1, 0x4($s1)
    lh $a0, 0x162($s0)
    jal rcos
     nop
    lh $v1, 0x12($s0)
    nop
    mult $v0, $v1
    lhu $v1, 0x8($s1)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sh $v1, 0x8($s1)
    lwl $v0, 0x163($s0)
    lwr $v0, 0x160($s0)
    lwl $v1, 0x167($s0)
    lwr $v1, 0x164($s0)
    swl $v0, 0xF($s1)
    swr $v0, 0xC($s1)
    swl $v1, 0x13($s1)
    swr $v1, 0x10($s1)
    sh $s2, 0x14($s1)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_wall 801B06D0 StartDarkWallTasks
# WHAT IT DOES: Starts a barrier of the model's own size, nearly all dark, on the targets.
# HOW: Sets size and darkness, starts the packet task and the timetable for every target, and plays the spell's sound. Nothing in the program
#      calls it.
# Entry: the targets, one bit each, and the actor who casts it. Exit: the spell's tasks run.
.section .text.StartDarkWallTasks, "ax", @progbits
.globl StartDarkWallTasks
StartDarkWallTasks:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(WallPacketBufferTask)
    addiu $a0, $a0, %lo(WallPacketBufferTask)
    ori $v0, $zero, 0x1000
    lui $at, %hi(wall_size)
    sw $v0, %lo(wall_size)($at)
    ori $v0, $zero, 0xD00
    sw $ra, 0x18($sp)
    lui $at, %hi(wall_darkness)
    sw $v0, %lo(wall_darkness)($at)
    jal StartEffectTask
     addu $s1, $a1, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartWallOnTarget)
    addiu $a3, $a3, %lo(StartWallOnTarget)
    jal ForEachTarget
     addu $a2, $zero, $zero
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x40
    jal PlayEffectSound
     ori $a2, $zero, 0x44
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_wall 801B074C StartWallTasks
# WHAT IT DOES: Starts the spell Wall: a barrier of one and a half times the model's size and half dark, on the targets.
# HOW: Sets size and darkness, starts the packet task and the timetable for every target, and plays the spell's sound.
# Entry: the targets, one bit each, and the actor who casts it. Exit: the spell's tasks run.
.section .text.StartWallTasks, "ax", @progbits
.globl StartWallTasks
StartWallTasks:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(WallPacketBufferTask)
    addiu $a0, $a0, %lo(WallPacketBufferTask)
    ori $v0, $zero, 0x1800
    lui $at, %hi(wall_size)
    sw $v0, %lo(wall_size)($at)
    ori $v0, $zero, 0x800
    sw $ra, 0x18($sp)
    lui $at, %hi(wall_darkness)
    sw $v0, %lo(wall_darkness)($at)
    jal StartEffectTask
     addu $s1, $a1, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartWallOnTarget)
    addiu $a3, $a3, %lo(StartWallOnTarget)
    jal ForEachTarget
     addu $a2, $zero, $zero
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x40
    jal PlayEffectSound
     ori $a2, $zero, 0x44
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_wall 801B07C8 StartBrightWallTasks
# WHAT IT DOES: Starts a bright barrier of twice the model's size on the targets, without a sound.
# HOW: Sets size and darkness, starts the packet task and the timetable for every target. Nothing in the program calls it.
# Entry: the targets, one bit each, and the actor who casts it. Exit: the spell's tasks run.
.section .text.StartBrightWallTasks, "ax", @progbits
.globl StartBrightWallTasks
StartBrightWallTasks:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(WallPacketBufferTask)
    addiu $a0, $a0, %lo(WallPacketBufferTask)
    ori $v0, $zero, 0x2000
    sw $ra, 0x18($sp)
    lui $at, %hi(wall_size)
    sw $v0, %lo(wall_size)($at)
    lui $at, %hi(wall_darkness)
    sw $zero, %lo(wall_darkness)($at)
    jal StartEffectTask
     addu $s1, $a1, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartWallOnTarget)
    addiu $a3, $a3, %lo(StartWallOnTarget)
    jal ForEachTarget
     addu $a2, $zero, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
