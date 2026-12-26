# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800D3AF0 DustPuffTask
# WHAT IT DOES: A task that draws a puff of dust at a point, in eight pictures.
# HOW: The puff faces the camera and is moved nearer by a sixteenth of its width. While the battle is halted it
#      stays as it is.
# Entry: nothing. Exit: nothing. The list of draw tasks calls it.
.section .text.DustPuffTask, "ax", @progbits
.globl DustPuffTask
DustPuffTask:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    lui $s1, %hi(D_800F01EC)
    addiu $s1, $s1, %lo(D_800F01EC)
    sll $v0, $v0, 5
    sb $v0, 0x0($s1)
    lhu $v0, 0xE($s2)
    lui $s0, %hi(dust_puff_matrix)
    addiu $s0, $s0, %lo(dust_puff_matrix)
    sh $v0, 0x0($s0)
    lhu $v0, 0x10($s2)
    addu $a2, $s0, $zero
    lui $at, %hi(D_800F0200)
    sh $v0, %lo(D_800F0200)($at)
    lh $a1, 0xE($s2)
    addiu $a0, $s2, 0x4
    subu $a1, $zero, $a1
    jal PlaceBillboard
     sra $a1, $a1, 4
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L800D3BD4
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x7
    bne $v0, $zero, .L800D3BD4
     sh $v1, 0x2($s2)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L800D3BD4:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800D3BF0 FootPuffTask
# WHAT IT DOES: A task that draws a puff of dust at a foot, in eight pictures.
# HOW: As DustPuffTask, but it grows by an eighth in each picture and is moved straight to the camera by a sixteenth
#      of its height.
# Entry: nothing. Exit: nothing. The list of draw tasks calls it.
.section .text.FootPuffTask, "ax", @progbits
.globl FootPuffTask
FootPuffTask:
    addiu $sp, $sp, -0x58
    sw $ra, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    lui $a1, %hi(D_800A0D98)
    addiu $a1, $a1, %lo(D_800A0D98)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0x10($sp)
    sw $v1, 0x14($sp)
    sw $a0, 0x18($sp)
    lw $v0, 0xC($a1)
    lw $v1, 0x10($a1)
    lw $a0, 0x14($a1)
    sw $v0, 0x1C($sp)
    sw $v1, 0x20($sp)
    sw $a0, 0x24($sp)
    lw $v0, 0x18($a1)
    lw $v1, 0x1C($a1)
    sw $v0, 0x28($sp)
    sw $v1, 0x2C($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    lui $s1, %hi(D_800F021C)
    addiu $s1, $s1, %lo(D_800F021C)
    sll $v0, $v0, 5
    jal SetRotMatrix
     sb $v0, 0x0($s1)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s2, 0x4
    addiu $a1, $sp, 0x24
    jal RotTrans
     addiu $a2, $sp, 0x30
    lhu $v0, 0x10($s2)
    lw $v1, 0x2C($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    subu $v1, $v1, $v0
    sw $v1, 0x2C($sp)
    lh $v1, 0xE($s2)
    lh $v0, 0x2($s2)
    nop
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 3
    addu $v1, $v1, $v0
    sh $v1, 0x10($sp)
    lh $v1, 0x10($s2)
    lh $v0, 0x2($s2)
    nop
    mult $v1, $v0
    addiu $s0, $sp, 0x10
    addu $a0, $s0, $zero
    mflo $v0
    sra $v0, $v0, 3
    addu $v1, $v1, $v0
    jal SetRotMatrix
     sh $v1, 0x18($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L800D3D6C
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x7
    bne $v0, $zero, .L800D3D6C
     sh $v1, 0x2($s2)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L800D3D6C:
    lw $ra, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine battle 800D3D88 FootDustTask
# WHAT IT DOES: A task that lets dust rise from a unit's feet for four pictures.
# HOW: Starts a puff under one foot and then under the other. A foot a model does not have is 255.
# Entry: nothing. Exit: nothing. The list of draw tasks calls it.
.section .text.FootDustTask, "ax", @progbits
.globl FootDustTask
FootDustTask:
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    lui $s3, %hi(drawTasks)
    addiu $s3, $s3, %lo(drawTasks)
    sw $ra, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $s3
    lh $s0, 0x0($s1)
    nop
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    lhu $v1, 0x2($s1)
    sll $v0, $v0, 2
    andi $v1, $v1, 0x1
    addu $v0, $v0, $v1
    lui $at, %hi(D_8015191A)
    addiu $at, $at, %lo(D_8015191A)
    addu $at, $at, $v0
    lbu $s2, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $s2, $v0, .L800D3E48
     nop
    lui $a0, %hi(FootPuffTask)
    addiu $a0, $a0, %lo(FootPuffTask)
    jal StartDrawTask
     nop
    addu $a0, $s0, $zero
    sll $s0, $v0, 5
    addu $s0, $s0, $s3
    addu $a1, $s2, $zero
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    sh $zero, 0x6($s0)
    lhu $v0, 0xE($s1)
    nop
    sh $v0, 0xE($s0)
    lhu $v0, 0x10($s1)
    nop
    sh $v0, 0x10($s0)
.L800D3E48:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x4
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L800D3E6C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L800D3E6C:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800D3E8C StartFootDust
# WHAT IT DOES: Starts the dust at the feet of a unit.
# HOW: The puffs are as large as the unit's scale.
# Entry: the unit. Exit: nothing.
.section .text.StartFootDust, "ax", @progbits
.globl StartFootDust
StartFootDust:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(FootDustTask)
    addiu $a0, $a0, %lo(FootDustTask)
    sw $ra, 0x14($sp)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    addu $v0, $v0, $v1
    sll $a0, $s0, 1
    addu $a0, $a0, $s0
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $s0
    sll $v1, $v1, 2
    sh $s0, 0x0($v0)
    lui $at, %hi(D_801518EA)
    addiu $at, $at, %lo(D_801518EA)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    nop
    sh $v1, 0x10($v0)
    sh $v1, 0xE($v0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800D3F0C StartDustPuff
# WHAT IT DOES: Starts a puff of dust at a point.
# HOW: Fills a task for DustPuffTask.
# Entry: the point, the width, the height. Exit: nothing.
.section .text.StartDustPuff, "ax", @progbits
.globl StartDustPuff
StartDustPuff:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x18($sp)
    lui $a0, %hi(DustPuffTask)
    addiu $a0, $a0, %lo(DustPuffTask)
    sw $ra, 0x1C($sp)
    jal StartDrawTask
     addu $s2, $a2, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    addu $v0, $v0, $v1
    lwl $v1, 0x3($s0)
    lwr $v1, 0x0($s0)
    lwl $a0, 0x7($s0)
    lwr $a0, 0x4($s0)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    sh $s1, 0xE($v0)
    sh $s2, 0x10($v0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800D3F8C ActorDustPuffTask
# WHAT IT DOES: A task that waits and then starts a puff of dust beside a unit.
# HOW: The place is kept as the unit sees it, so it is turned with the unit when the time has come.
# Entry: nothing. Exit: nothing. The list of draw tasks calls it.
.section .text.ActorDustPuffTask, "ax", @progbits
.globl ActorDustPuffTask
ActorDustPuffTask:
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    lui $s2, %hi(drawTasks)
    addiu $s2, $s2, %lo(drawTasks)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L800D4140
     addu $s1, $v0, $s2
    lhu $v0, 0xC($s1)
    addiu $v1, $zero, -0x1
    addiu $v0, $v0, -0x1
    sh $v0, 0xC($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L800D4140
     nop
    lui $a0, %hi(DustPuffTask)
    addiu $a0, $a0, %lo(DustPuffTask)
    jal StartDrawTask
     nop
    lui $a1, 0x1F80
    ori $a1, $a1, 0x8
    sll $s0, $v0, 5
    lh $a2, 0x12($s1)
    addu $s0, $s0, $s2
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sll $a0, $v1, 5
    subu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $a2
    sll $a0, $a0, 2
    lui $v1, %hi(actor_stands)
    addiu $v1, $v1, %lo(actor_stands)
    jal RotMatrixYXZ
     addu $a0, $a0, $v1
    lui $a0, 0x1F80
    ori $a0, $a0, 0x8
    addiu $a1, $s1, 0x4
    jal ApplyMatrixSV
     lui $a2, 0x1F80
    lh $a0, 0x12($s1)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    lui $v1, %hi(D_1F800000)
    lhu $v1, %lo(D_1F800000)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lh $a0, 0x12($s1)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    lui $v1, %hi(D_1F800002)
    lhu $v1, %lo(D_1F800002)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s0)
    lh $a0, 0x12($s1)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    lui $v1, %hi(D_1F800004)
    lhu $v1, %lo(D_1F800004)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    lhu $v0, 0xE($s1)
    nop
    sh $v0, 0xE($s0)
    lhu $v0, 0x10($s1)
    nop
    sh $v0, 0x10($s0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L800D4140:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800D415C StartActorDustPuff
# WHAT IT DOES: Starts a puff of dust beside a unit after a wait.
# HOW: Fills a task for ActorDustPuffTask.
# Entry: the unit, the place as the unit sees it, the wait, the width, the height. Exit: nothing.
.section .text.StartActorDustPuff, "ax", @progbits
.globl StartActorDustPuff
StartActorDustPuff:
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $a2, $zero
    sw $s4, 0x20($sp)
    sw $s0, 0x10($sp)
    lhu $s0, 0x38($sp)
    lui $a0, %hi(ActorDustPuffTask)
    addiu $a0, $a0, %lo(ActorDustPuffTask)
    sw $ra, 0x24($sp)
    jal StartDrawTask
     addu $s4, $a3, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    addu $v0, $v0, $v1
    sh $s1, 0x12($v0)
    lwl $v1, 0x3($s2)
    lwr $v1, 0x0($s2)
    lwl $a0, 0x7($s2)
    lwr $a0, 0x4($s2)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    sh $s3, 0xC($v0)
    sh $s4, 0xE($v0)
    sh $s0, 0x10($v0)
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
