# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_debaria 801B0D6C RunDeBarrierWall
# WHAT IT DOES: Draws the breaking barrier in one frame.
# HOW: It stands in front of the target, turned the way the target looks. The hit shows in frame 22, and the task ends after 30.
# Entry: nothing; the running task is the barrier. Exit: the packet pointer moves on.
.section .text.RunDeBarrierWall, "ax", @progbits
.globl RunDeBarrierWall
RunDeBarrierWall:
    addiu $sp, $sp, -0x60
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    jal SetFarColor
     addu $s1, $v0, $v1
    lui $v0, %hi(debarrier_wall_model)
    addiu $v0, $v0, %lo(debarrier_wall_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0xC
    addiu $a0, $sp, 0x10
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lui $v1, %hi(debarrier_packet_pointer)
    lw $v1, %lo(debarrier_packet_pointer)($v1)
    addiu $v0, $v0, 0x70
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F80000C)
    sw $v1, %lo(D_1F80000C)($at)
    lh $v0, 0x14($s1)
    addiu $s0, $sp, 0x20
    sh $zero, 0x10($sp)
    lui $at, %hi(D_1F80002C)
    sw $v0, %lo(D_1F80002C)($at)
    lhu $v0, 0xC($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x18
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    lhu $v0, 0xE($s1)
    addiu $a2, $sp, 0x34
    subu $v0, $zero, $v0
    jal ApplyMatrix
     sh $v0, 0x1C($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    lw $v1, 0x34($sp)
    addu $a1, $s0, $zero
    addu $v0, $v0, $v1
    sw $v0, 0x34($sp)
    lh $v0, 0x6($s1)
    lw $v1, 0x38($sp)
    lui $a2, 0x1F80
    addu $v0, $v0, $v1
    sw $v0, 0x38($sp)
    lh $v0, 0x8($s1)
    lw $v1, 0x3C($sp)
    ori $a2, $a2, 0x30
    addu $v0, $v0, $v1
    jal CompMatrix
     sw $v0, 0x3C($sp)
    lui $a0, 0x1F80
    ori $a0, $a0, 0x30
    lui $a1, 0x1F80
    lh $v0, 0x10($s1)
    nop
    lui $at, %hi(D_1F800078)
    sw $v0, %lo(D_1F800078)($at)
    lui $at, %hi(D_1F800074)
    sw $v0, %lo(D_1F800074)($at)
    lui $at, %hi(D_1F800070)
    sw $v0, %lo(D_1F800070)($at)
    jal ScaleMatrix
     ori $a1, $a1, 0x70
    lh $a1, 0x2($s1)
    jal DrawDeBarrierWall
     lui $a0, 0x1F80
    lh $v1, 0x2($s1)
    lui $at, %hi(debarrier_packet_pointer)
    sw $v0, %lo(debarrier_packet_pointer)($at)
    slti $v1, $v1, 0x1E
    bne $v1, $zero, .L801B0ED8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0ED8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0F18
     ori $v0, $zero, 0x16
    lh $v1, 0x2($s1)
    nop
    bne $v1, $v0, .L801B0F08
     nop
    lh $a0, 0x12($s1)
    jal ShowTargetHit
     nop
.L801B0F08:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0F18:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_debaria 801B0F30 RunDeBarrierFlash
# WHAT IT DOES: Draws the flash in front of a barrier that is about to break.
# HOW: At half size, twice at full size and at half size again. The screen goes white in frame 1 and comes back from frame 2 on.
# Entry: nothing; the running task is the flash. Exit: the packet pointer moves on.
.section .text.RunDeBarrierFlash, "ax", @progbits
.globl RunDeBarrierFlash
RunDeBarrierFlash:
    addiu $sp, $sp, -0x78
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x68($sp)
    addiu $s0, $sp, 0x28
    sw $ra, 0x70($sp)
    sw $s1, 0x6C($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0xC($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x20
    sh $zero, 0x20($sp)
    sh $zero, 0x22($sp)
    lhu $v0, 0xE($s1)
    addu $a2, $a1, $zero
    subu $v0, $zero, $v0
    jal ApplyMatrixSV
     sh $v0, 0x24($sp)
    lhu $v0, 0x20($sp)
    lhu $v1, 0x4($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x20($sp)
    lhu $v0, 0x22($sp)
    lhu $v1, 0x6($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x22($sp)
    lhu $v0, 0x24($sp)
    lhu $v1, 0x8($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x24($sp)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x3
    beq $v0, $zero, .L801B1004
     nop
    bgtz $v1, .L801B1018
     nop
    beq $v1, $zero, .L801B1024
     nop
    j .L801B1034
     addu $v0, $zero, $zero
.L801B1004:
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L801B1024
     nop
    j .L801B1034
     addu $v0, $zero, $zero
.L801B1018:
    lhu $v0, 0x10($s1)
    j .L801B1038
     addiu $a0, $sp, 0x20
.L801B1024:
    lhu $v0, 0x10($s1)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 17
.L801B1034:
    addiu $a0, $sp, 0x20
.L801B1038:
    sll $a1, $v0, 16
    sra $a1, $a1, 16
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(debarrier_packet_pointer)
    lw $a3, %lo(debarrier_packet_pointer)($a3)
    lui $v0, %hi(debarrier_flash_model)
    addiu $v0, $v0, %lo(debarrier_flash_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x88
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
    lui $at, %hi(debarrier_packet_pointer)
    sw $v0, %lo(debarrier_packet_pointer)($at)
    slti $v1, $v1, 0x3
    bne $v1, $zero, .L801B10C0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B10C0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1114
     ori $v0, $zero, 0x1
    lh $v1, 0x2($s1)
    nop
    bne $v1, $v0, .L801B10F4
     ori $v0, $zero, 0x2
    jal FadeScreenToWhite
     ori $a0, $zero, 0x1
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x2
.L801B10F4:
    bne $v1, $v0, .L801B1104
     nop
    jal FadeScreenFromWhite
     ori $a0, $zero, 0x1
.L801B1104:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B1114:
    lw $ra, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_debaria 801B112C StartDeBarrierOnTarget
# WHAT IT DOES: Starts the flash and the breaking barrier at one target.
# HOW: Both stand in front of the target's middle, 224 beyond the edge of its body and at most 1900 away; the flash 250 farther out. Their
#      sizes grow with that distance up to 1266. Every target takes the next set of pieces.
# Entry: the target. Exit: two tasks run, the pieces are ready and the sound plays.
.section .text.StartDeBarrierOnTarget, "ax", @progbits
.globl StartDeBarrierOnTarget
StartDeBarrierOnTarget:
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    addu $s3, $a0, $zero
    lui $a0, %hi(RunDeBarrierFlash)
    addiu $a0, $a0, %lo(RunDeBarrierFlash)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    lui $a0, %hi(RunDeBarrierWall)
    addiu $a0, $a0, %lo(RunDeBarrierWall)
    sll $v0, $v0, 5
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    jal StartEffectTask
     addu $s2, $v0, $s1
    addu $a0, $s3, $zero
    addiu $s4, $s2, 0x4
    addu $a2, $s4, $zero
    sll $v1, $s3, 1
    addu $v1, $v1, $s3
    sll $s0, $v1, 5
    subu $s0, $s0, $v1
    sll $s0, $s0, 3
    subu $s0, $s0, $s3
    sll $s0, $s0, 2
    sll $v0, $v0, 5
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $s1, $v0, $s1
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0xC($s1)
    sh $v0, 0xC($s2)
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    addiu $a1, $v0, 0xE0
    slti $v0, $a1, 0x76D
    bne $v0, $zero, .L801B1220
     addiu $v0, $a1, 0xFA
    ori $a1, $zero, 0x76C
    addiu $v0, $a1, 0xFA
.L801B1220:
    sh $a1, 0xE($s1)
    sh $v0, 0xE($s2)
    slti $v0, $a1, 0x4F3
    bne $v0, $zero, .L801B1238
     lui $v1, 0x1062
    ori $a1, $zero, 0x4F2
.L801B1238:
    lui $v0, 0x576
    ori $v0, $v0, 0x19F1
    sll $a1, $a1, 12
    mult $a1, $v0
    mfhi $v0
    ori $v1, $v1, 0x4DD3
    mult $a1, $v1
    sra $v0, $v0, 3
    sra $a1, $a1, 31
    lui $v1, %hi(debarrier_next_set)
    lhu $v1, %lo(debarrier_next_set)($v1)
    subu $v0, $v0, $a1
    sh $v0, 0x10($s2)
    sh $s3, 0x12($s1)
    sh $v1, 0x14($s1)
    mfhi $v0
    sra $v0, $v0, 5
    subu $v0, $v0, $a1
    sh $v0, 0x10($s1)
    lui $v0, %hi(debarrier_wall_model)
    addiu $v0, $v0, %lo(debarrier_wall_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    lui $v0, %hi(debarrier_next_set)
    lw $v0, %lo(debarrier_next_set)($v0)
    lh $v1, 0x14($s1)
    addiu $v0, $v0, 0x1
    lui $at, %hi(debarrier_next_set)
    sw $v0, %lo(debarrier_next_set)($at)
    lui $at, %hi(D_1F80002C)
    sw $v1, %lo(D_1F80002C)($at)
    jal BreakDeBarrierWall
     lui $a0, 0x1F80
    jal GetSoundPan
     addu $a0, $s4, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x7F
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_debaria 801B12F8 StartDeBarrierOnTargets
# WHAT IT DOES: Starts DeBarrier.
# HOW: Starts the task that changes the packet buffers, then a barrier at each target, three frames apart.
# Entry: the targets as bits, the actor that attacks. Exit: nothing.
.section .text.StartDeBarrierOnTargets, "ax", @progbits
.globl StartDeBarrierOnTargets
StartDeBarrierOnTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(DeBarrierPacketBufferTask)
    addiu $a0, $a0, %lo(DeBarrierPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    addu $a0, $s0, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    addu $a1, $s1, $zero
    lui $a3, %hi(StartDeBarrierOnTarget)
    addiu $a3, $a3, %lo(StartDeBarrierOnTarget)
    lui $at, %hi(debarrier_buffer_task)
    sw $v0, %lo(debarrier_buffer_task)($at)
    jal ForEachTarget
     ori $a2, $zero, 0x3
    lui $at, %hi(debarrier_next_set)
    sw $zero, %lo(debarrier_next_set)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
