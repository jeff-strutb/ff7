# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_knights 801B5E4C ShowKnightDamage
# WHAT IT DOES: Tells the battle that the next blow has fallen.
# HOW: Reads the list of the blows' targets, which ends with 255, and sends a message for the next one. It goes on as long as the numbers
#      grow, so all targets of one blow are told in the same frame.
# Entry: nothing. Exit: the place in the list moves on.
.section .text.ShowKnightDamage, "ax", @progbits
.globl ShowKnightDamage
ShowKnightDamage:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B5EEC
     sw $s0, 0x10($sp)
    ori $s3, $zero, 0xFF
    lui $s1, %hi(effectTargetList)
    addiu $s1, $s1, %lo(effectTargetList)
    addiu $s2, $s1, -0x1
.L801B5E80:
    lui $v0, %hi(blow_target_place)
    lw $v0, %lo(blow_target_place)($v0)
    nop
    addu $v0, $v0, $s1
    lbu $s0, 0x0($v0)
    nop
    beq $s0, $s3, .L801B5EEC
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0xA
    lui $a0, %hi(blow_target_place)
    lhu $a0, %lo(blow_target_place)($a0)
    lui $v1, %hi(blow_target_place)
    lw $v1, %lo(blow_target_place)($v1)
    sh $s0, 0x0($v0)
    addiu $v1, $v1, 0x1
    sh $a0, 0x10($v0)
    addu $v0, $v1, $s1
    lui $at, %hi(blow_target_place)
    sw $v1, %lo(blow_target_place)($at)
    addu $v1, $v1, $s2
    lbu $a0, 0x0($v0)
    lbu $v0, 0x0($v1)
    nop
    sltu $v0, $v0, $a0
    bne $v0, $zero, .L801B5E80
     nop
.L801B5EEC:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_knights 801B5F0C RunKnightSpark
# WHAT IT DOES: Runs a spark of a hit.
# HOW: Plays its pictures once while it flies on. Its step shrinks to 15 sixteenths in each frame.
# Entry: nothing; the running task holds the spark. Exit: the packet pointer moves on.
.section .text.RunKnightSpark, "ax", @progbits
.globl RunKnightSpark
RunKnightSpark:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x6000
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal SetKnightsSpriteMatrix
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801EC93C)
    addiu $v1, $v1, %lo(D_801EC93C)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B6028
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801C8F74)
    lbu $v1, %lo(D_801C8F74)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B5FBC
     addiu $v0, $zero, -0x1
    j .L801B6028
     sh $v0, 0x0($s0)
.L801B5FBC:
    lhu $v0, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s0)
    lhu $v0, 0x8($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0x10($s0)
    lh $a0, 0xC($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    sll $v0, $a0, 4
    subu $v0, $v0, $a0
    lh $v1, 0xE($s0)
    sra $v0, $v0, 4
    sh $v0, 0xC($s0)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    lh $v1, 0x10($s0)
    sra $v0, $v0, 4
    sh $v0, 0xE($s0)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sra $v0, $v0, 4
    sh $v0, 0x10($s0)
.L801B6028:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_knights 801B603C StartSparksFromPoint
# WHAT IT DOES: Sends three sparks out of every target of the summon.
# HOW: A spark starts at the target's middle and flies away from the given place, turned by a random angle on each axis.
# Entry: the place the hit comes from. Exit: nothing.
.section .text.StartSparksFromPoint, "ax", @progbits
.globl StartSparksFromPoint
StartSparksFromPoint:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x70
    sw $s4, 0x60($sp)
    addu $s4, $a0, $zero
    sw $ra, 0x6C($sp)
    sw $s6, 0x68($sp)
    sw $s5, 0x64($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    bne $v0, $zero, .L801B621C
     sw $s0, 0x50($sp)
    addu $s3, $zero, $zero
    addiu $s6, $sp, 0x10
    addu $s5, $zero, $zero
.L801B607C:
    lui $v0, %hi(knights_targets)
    lh $v0, %lo(knights_targets)($v0)
    nop
    srav $v0, $v0, $s3
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B620C
     nop
    addu $s1, $zero, $zero
.L801B609C:
    lui $a0, %hi(RunKnightSpark)
    addiu $a0, $a0, %lo(RunKnightSpark)
    jal StartEffectTask
     nop
    addu $a0, $s3, $zero
    addiu $a2, $sp, 0x10
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s5
    lbu $a1, 0x0($at)
    jal GetKnightsTargetPartPlace
     addu $s2, $v0, $v1
    lwl $v0, 0x13($sp)
    lwr $v0, 0x10($sp)
    lwl $v1, 0x17($sp)
    lwr $v1, 0x14($sp)
    swl $v0, 0x7($s2)
    swr $v0, 0x4($s2)
    swl $v1, 0xB($s2)
    swr $v1, 0x8($s2)
    lh $v0, 0x10($sp)
    lh $v1, 0x0($s4)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x20($sp)
    lh $v0, 0x12($sp)
    lh $v1, 0x2($s4)
    addiu $a0, $sp, 0x20
    subu $v0, $v0, $v1
    sw $v0, 0x24($sp)
    lh $v0, 0x14($sp)
    lh $v1, 0x4($s4)
    addu $a1, $s6, $zero
    subu $v0, $v0, $v1
    jal VectorNormalS
     sw $v0, 0x28($sp)
    lhu $v0, 0x10($sp)
    lhu $v1, 0x12($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    sll $v1, $v1, 16
    sh $v0, 0x10($sp)
    lhu $v0, 0x14($sp)
    sra $v1, $v1, 20
    sh $v1, 0x12($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    jal func_80042DA8
     sh $v0, 0x14($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B6180
     sra $v0, $v0, 9
    addiu $v0, $v1, 0x1FF
    sra $v0, $v0, 9
.L801B6180:
    sll $v0, $v0, 9
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x100
    jal func_80042DA8
     sh $v0, 0x18($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B61A8
     sra $v0, $v0, 9
    addiu $v0, $v1, 0x1FF
    sra $v0, $v0, 9
.L801B61A8:
    sll $v0, $v0, 9
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x100
    jal func_80042DA8
     sh $v0, 0x1A($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B61CC
     addiu $a0, $sp, 0x18
    addiu $v0, $v1, 0x1FF
.L801B61CC:
    sra $v0, $v0, 9
    sll $v0, $v0, 9
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x100
    sh $v0, 0x1C($sp)
    addiu $s0, $sp, 0x30
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    addu $a0, $s0, $zero
    addu $a1, $s6, $zero
    jal ApplyMatrixSV
     addiu $a2, $s2, 0xC
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L801B609C
     nop
.L801B620C:
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0xA
    bne $v0, $zero, .L801B607C
     addiu $s5, $s5, 0xB9C
.L801B621C:
    lw $ra, 0x6C($sp)
    lw $s6, 0x68($sp)
    lw $s5, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_knights 801B6248 FlashKnightHit
# WHAT IT DOES: Makes the screen flash at a hit.
# HOW: Takes it to white within one frame and brings it back within seven.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.FlashKnightHit, "ax", @progbits
.globl FlashKnightHit
FlashKnightHit:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B62C0
     addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    bne $v1, $zero, .L801B6298
     ori $v0, $zero, 0x1
    jal FadeScreenToWhite
     ori $a0, $zero, 0x1
    j .L801B62B0
     nop
.L801B6298:
    bne $v1, $v0, .L801B62B0
     nop
    jal FadeScreenFromWhite
     ori $a0, $zero, 0x7
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B62B0:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B62C0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_knights 801B62D4 StartKnightSparks
# WHAT IT DOES: Sends sparks out of the targets, away from a knight's weapon.
# HOW: Takes the end of the bone that holds the weapon.
# Entry: the knight. Exit: nothing.
.section .text.StartKnightSparks, "ax", @progbits
.globl StartKnightSparks
StartKnightSparks:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    lh $v1, 0xBB0($a0)
    addiu $a1, $sp, 0x10
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addiu $v0, $v0, 0x40
    jal GetKnightPartPlace
     addu $a0, $a0, $v0
    jal StartSparksFromPoint
     addiu $a0, $sp, 0x10
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801B631C DrawKnightsFadedModel
# WHAT IT DOES: Draws a model that fades to a colour while the colour fades to black. Nothing in the summon calls it.
# HOW: Mixes the colour with black, moves the model's own fade on by the same share, and draws it with the mixed colour as the far one.
# Entry: what to draw, the order table, the shift, the place for the packets, the colour, how far the fade is. Exit: nothing of use; what the
#        drawing routine gives back is lost.
.section .text.DrawKnightsFadedModel, "ax", @progbits
.globl DrawKnightsFadedModel
DrawKnightsFadedModel:
    addiu $sp, $sp, -0x40
    sw $s2, 0x28($sp)
    addu $s2, $a0, $zero
    sw $s3, 0x2C($sp)
    addu $s3, $a1, $zero
    sw $s4, 0x30($sp)
    addu $s4, $a2, $zero
    sw $s5, 0x34($sp)
    addu $s5, $a3, $zero
    addu $a0, $zero, $zero
    sw $s0, 0x20($sp)
    lw $s0, 0x50($sp)
    addu $a1, $zero, $zero
    sw $s1, 0x24($sp)
    lw $s1, 0x54($sp)
    sw $ra, 0x38($sp)
    jal SetFarColor
     addu $a2, $zero, $zero
    addiu $a2, $sp, 0x10
    addu $a0, $s0, $zero
    jal DpqColor
     addu $a1, $s1, $zero
    lh $v1, 0xA($s2)
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
    mult $v0, $s1
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0xA($s2)
    lbu $a0, 0x10($sp)
    lbu $a1, 0x11($sp)
    lbu $a2, 0x12($sp)
    jal SetFarColor
     nop
    addu $a0, $s2, $zero
    addu $a1, $s3, $zero
    addu $a2, $s4, $zero
    jal DrawEffectModel
     addu $a3, $s5, $zero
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

# @routine m_knights 801B63E4 RunKnightHitModel
# WHAT IT DOES: Runs a model that swells up where a knight hits.
# HOW: Its turn, its size and its fade each follow a curve of their own over the model's frames. It is tilted as well.
# Entry: nothing; the running task holds the place and the settings. Exit: the packet pointer moves on.
.section .text.RunKnightHitModel, "ax", @progbits
.globl RunKnightHitModel
RunKnightHitModel:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lw $s1, 0xC($s2)
    lh $s0, 0x2($s2)
    lh $v0, 0x4($s1)
    sll $s0, $s0, 12
    div $zero, $s0, $v0
    bne $v0, $zero, .L801B6430
     nop
    break 7
.L801B6430:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B6448
     lui $at, 0x8000
    bne $s0, $at, .L801B6448
     nop
    break 6
.L801B6448:
    mflo $s0
    lh $a1, 0x12($s1)
    jal EaseKnightsShare
     addu $a0, $s0, $zero
    lui $a0, %hi(hit_model_work)
    lw $a0, %lo(hit_model_work)($a0)
    nop
    sh $zero, 0x4($a0)
    sh $zero, 0x0($a0)
    lh $v1, 0x10($s1)
    nop
    mult $v1, $v0
    addiu $a1, $a0, 0x18
    mflo $v0
    sra $v0, $v0, 12
    jal RotMatrixYXZ
     sh $v0, 0x2($a0)
    lui $a1, %hi(hit_model_work)
    lw $a1, %lo(hit_model_work)($a1)
    addiu $a0, $s1, 0x14
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x38
    lui $a1, %hi(hit_model_work)
    lw $a1, %lo(hit_model_work)($a1)
    nop
    addiu $a0, $a1, 0x38
    jal MulMatrix2
     addiu $a1, $a1, 0x18
    lui $v1, %hi(hit_model_work)
    lw $v1, %lo(hit_model_work)($v1)
    lh $v0, 0x4($s2)
    nop
    sw $v0, 0x2C($v1)
    lh $v0, 0x6($s2)
    nop
    sw $v0, 0x30($v1)
    lh $v0, 0x8($s2)
    nop
    sw $v0, 0x34($v1)
    lh $a1, 0xA($s1)
    jal EaseKnightsShare
     addu $a0, $s0, $zero
    lh $a2, 0x6($s1)
    lh $v1, 0x8($s1)
    nop
    subu $v1, $v1, $a2
    mult $v1, $v0
    lui $v1, %hi(hit_model_work)
    lw $v1, %lo(hit_model_work)($v1)
    nop
    addiu $a0, $v1, 0x18
    addiu $a1, $v1, 0x8
    mflo $v0
    sra $v0, $v0, 12
    addu $a2, $a2, $v0
    sw $a2, 0x10($v1)
    sw $a2, 0xC($v1)
    jal ScaleMatrix
     sw $a2, 0x8($v1)
    lh $a1, 0xE($s1)
    jal EaseKnightsShare
     addu $a0, $s0, $zero
    lui $a0, %hi(knights_view)
    addiu $a0, $a0, %lo(knights_view)
    lui $a1, %hi(hit_model_work)
    lw $a1, %lo(hit_model_work)($a1)
    lui $s0, %hi(D_801EC94A)
    addiu $s0, $s0, %lo(D_801EC94A)
    sh $v0, 0x0($s0)
    addiu $a1, $a1, 0x18
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(hit_model_work)
    lw $a0, %lo(hit_model_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(hit_model_work)
    lw $a0, %lo(hit_model_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    lw $v0, 0x0($s1)
    addu $a2, $zero, $zero
    jal SetFarColor
     sw $v0, -0xA($s0)
    addiu $s0, $s0, -0xA
    addu $a0, $s0, $zero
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
    bne $v1, $zero, .L801B6608
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    lh $v1, 0x4($s1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B6608
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B6608:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801B6624 StartKnightHitModel
# WHAT IT DOES: Starts a model that swells up at a hit.
# HOW: Takes a free task and gives it the place and the settings.
# Entry: the settings, the place. Exit: nothing.
.section .text.StartKnightHitModel, "ax", @progbits
.globl StartKnightHitModel
StartKnightHitModel:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunKnightHitModel)
    addiu $a0, $a0, %lo(RunKnightHitModel)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x0($s0)
    addu $v0, $v0, $v1
    sh $a0, 0x4($v0)
    lhu $v1, 0x2($s0)
    nop
    sh $v1, 0x6($v0)
    lhu $v1, 0x4($s0)
    sw $s1, 0xC($v0)
    sh $v1, 0x8($v0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
