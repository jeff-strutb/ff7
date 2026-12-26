# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800D6394 DrawBarrierModel
# WHAT IT DOES: Draws a barrier from the model of one quarter of it.
# HOW: Four times, turned over from left to right, then from top to bottom too, then only from top to bottom. The first
#      three keep the matrix that is set.
# Entry: the model, how far it goes to black (0x1000 is all). Exit: nothing.
.section .text.DrawBarrierModel, "ax", @progbits
.globl DrawBarrierModel
DrawBarrierModel:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(barrier_request)
    addiu $s0, $s0, %lo(barrier_request)
    sw $ra, 0x14($sp)
    sw $a0, 0x0($s0)
    addu $a0, $zero, $zero
    lui $at, %hi(D_800F14DA)
    sh $a1, %lo(D_800F14DA)($at)
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    jal PushMatrix
     nop
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal PopMatrix
     nop
    jal PushMatrix
     nop
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(D_800F14D4)
    lw $v0, %lo(D_800F14D4)($v0)
    nop
    ori $v0, $v0, 0x1
    lui $at, %hi(D_800F14D4)
    sw $v0, %lo(D_800F14D4)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal PopMatrix
     nop
    jal PushMatrix
     nop
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(D_800F14D4)
    lw $v0, %lo(D_800F14D4)($v0)
    nop
    ori $v0, $v0, 0x2
    lui $at, %hi(D_800F14D4)
    sw $v0, %lo(D_800F14D4)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal PopMatrix
     nop
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    addiu $v1, $zero, -0x2
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lui $v0, %hi(D_800F14D4)
    lw $v0, %lo(D_800F14D4)($v0)
    nop
    and $v0, $v0, $v1
    lui $at, %hi(D_800F14D4)
    sw $v0, %lo(D_800F14D4)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lui $v0, %hi(D_800F14D4)
    lw $v0, %lo(D_800F14D4)($v0)
    addiu $v1, $zero, -0x3
    and $v0, $v0, $v1
    lui $at, %hi(D_800F14D4)
    sw $v0, %lo(D_800F14D4)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800D650C RunBarrier
# WHAT IT DOES: The task of a barrier: places it in front of the unit and draws it.
# HOW: It stands 100 before the unit's body, turned and sized like the unit. It lights up in 4 frames, stays for 8 and
#      goes out in 4.
# Entry: nothing. Exit: nothing; the task ends after 16 frames.
.section .text.RunBarrier, "ax", @progbits
.globl RunBarrier
RunBarrier:
    addiu $sp, $sp, -0x58
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $s1, 0x4C($sp)
    addiu $s1, $sp, 0x18
    sw $ra, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v1, 0x8($s2)
    addu $a1, $s1, $zero
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $v1
    sll $s0, $s0, 2
    lui $v0, %hi(battleModels)
    addiu $v0, $v0, %lo(battleModels)
    addu $s0, $s0, $v0
    jal RotMatrixYXZ
     addiu $a0, $s0, 0x160
    addu $a0, $s1, $zero
    lh $v0, 0x6($s0)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    lh $a0, 0x8($s2)
    lbu $a1, 0x2B($s0)
    jal GetActorBonePosition
     addiu $a2, $sp, 0x10
    lh $a0, 0x162($s0)
    jal rsin
     nop
    lh $v1, 0x12($s0)
    nop
    addiu $v1, $v1, 0x64
    mult $v0, $v1
    lhu $v1, 0x10($sp)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sh $v1, 0x10($sp)
    lh $a0, 0x162($s0)
    jal rcos
     nop
    lh $v1, 0x12($s0)
    nop
    addiu $v1, $v1, 0x64
    mult $v0, $v1
    lh $a0, 0x10($sp)
    lhu $v1, 0x14($sp)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sh $v1, 0x14($sp)
    lh $v0, 0x6($s0)
    nop
    mult $a0, $v0
    lh $a0, 0x12($sp)
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s0)
    nop
    mult $a0, $v0
    sll $v1, $v1, 16
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x30($sp)
    lh $v0, 0x6($s0)
    sra $v1, $v1, 16
    mult $v1, $v0
    addu $a1, $s1, $zero
    addu $a2, $s1, $zero
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    mflo $v0
    sra $v0, $v0, 12
    jal CompMatrix
     sw $v0, 0x34($sp)
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0x4
    beq $v0, $zero, .L800D66A8
     sll $v0, $v1, 12
    bgez $v0, .L800D669C
     sra $v1, $v0, 2
    addiu $v0, $v0, 0x3
    sra $v1, $v0, 2
.L800D669C:
    ori $v0, $zero, 0x1000
    j .L800D66E8
     subu $a1, $v0, $v1
.L800D66A8:
    addiu $v1, $v1, -0x4
    slti $v0, $v1, 0x8
    bne $v0, $zero, .L800D66E8
     addu $a1, $zero, $zero
    addiu $v1, $v1, -0x8
    slti $v0, $v1, 0x4
    beq $v0, $zero, .L800D66DC
     sll $v0, $v1, 12
    bgez $v0, .L800D66E8
     srl $a1, $v0, 2
    addiu $v0, $v0, 0x3
    j .L800D66E8
     srl $a1, $v0, 2
.L800D66DC:
    addiu $v0, $zero, -0x1
    j .L800D6718
     sh $v0, 0x0($s2)
.L800D66E8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L800D670C
     sll $a1, $a1, 16
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L800D670C:
    lw $a0, 0x4($s2)
    jal DrawBarrierModel
     sra $a1, $a1, 16
.L800D6718:
    lw $ra, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine battle 800D6734 StartBarrierTask
# WHAT IT DOES: Starts the task of a barrier on a unit.
# HOW: Picks one of three models: against blows, against magic, and the one of an attack that comes to nothing.
# Entry: the unit, the number of the model. Exit: nothing.
.section .text.StartBarrierTask, "ax", @progbits
.globl StartBarrierTask
StartBarrierTask:
    addiu $sp, $sp, -0x30
    sw $s1, 0x24($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x20($sp)
    addu $s0, $a1, $zero
    sw $ra, 0x28($sp)
    lui $a1, %hi(D_800A0DC8)
    addiu $a1, $a1, %lo(D_800A0DC8)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0x10($sp)
    sw $v1, 0x14($sp)
    sw $a0, 0x18($sp)
    lui $a0, %hi(RunBarrier)
    addiu $a0, $a0, %lo(RunBarrier)
    jal StartDrawTask
     sll $s0, $s0, 2
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    addu $v0, $v0, $v1
    addiu $v1, $sp, 0x10
    addu $s0, $s0, $v1
    sh $s1, 0x8($v0)
    lw $v1, 0x0($s0)
    nop
    sw $v1, 0x4($v0)
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine battle 800D67BC StartBarrierFlash
# WHAT IT DOES: Shows the barrier that weakens a blow.
# HOW: Half clear, in the colours of its own model, seen from the front only.
# Entry: the unit. Exit: nothing.
.section .text.StartBarrierFlash, "ax", @progbits
.globl StartBarrierFlash
StartBarrierFlash:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x88
    sw $ra, 0x10($sp)
    lui $at, %hi(D_800F14D4)
    sw $v0, %lo(D_800F14D4)($at)
    jal StartBarrierTask
     addu $a1, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800D67E8 StartMagicBarrierFlash
# WHAT IT DOES: Shows the barrier that weakens magic.
# HOW: As the one against blows, but both sides of its faces are drawn.
# Entry: the unit. Exit: nothing.
.section .text.StartMagicBarrierFlash, "ax", @progbits
.globl StartMagicBarrierFlash
StartMagicBarrierFlash:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0xA8
    sw $ra, 0x10($sp)
    lui $at, %hi(D_800F14D4)
    sw $v0, %lo(D_800F14D4)($at)
    jal StartBarrierTask
     ori $a1, $zero, 0x1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800D6814 StartBarrierEffect
# WHAT IT DOES: Shows the barrier of an attack that is stopped altogether.
# HOW: As the one against blows, with the third model.
# Entry: the unit. Exit: nothing.
.section .text.StartBarrierEffect, "ax", @progbits
.globl StartBarrierEffect
StartBarrierEffect:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x88
    sw $ra, 0x10($sp)
    lui $at, %hi(D_800F14D4)
    sw $v0, %lo(D_800F14D4)($at)
    jal StartBarrierTask
     ori $a1, $zero, 0x2
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
