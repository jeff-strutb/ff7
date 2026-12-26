# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_thunder2 801B0020 WaitForGroundLightningEnd
# WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame, and ends the effect.
# HOW: A task that changes between two buffers, as the other one is still being drawn. When no other effect task is left, it lets the stage get its
#      light back and ends.
# Entry: nothing; the running task has the buffer's number in frame. Exit: the packet pointer.
.section .text.WaitForGroundLightningEnd, "ax", @progbits
.globl WaitForGroundLightningEnd
WaitForGroundLightningEnd:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 14
    lui $v1, %hi(ground_lightning_packet_buffers)
    addiu $v1, $v1, %lo(ground_lightning_packet_buffers)
    addu $v0, $v0, $v1
    lui $at, %hi(ground_lightning_packet_pointer)
    sw $v0, %lo(ground_lightning_packet_pointer)($at)
    lhu $v0, 0x2($s0)
    lui $v1, %hi(effect_task_count)
    lh $v1, %lo(effect_task_count)($v1)
    xori $v0, $v0, 0x1
    slti $v1, $v1, 0x2
    beq $v1, $zero, .L801B009C
     sh $v0, 0x2($s0)
    addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B009C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_thunder2 801B06A8 DrawGroundLightningBolt
# WHAT IT DOES: Draws one bolt from the attacker to a place on the way, and a flash on the ground there.
# HOW: The bolt is a sprite that lies along the way and is stretched to its length. The flash is a model on the ground, turned along the way, and
#      gets smaller. Both go out in four frames.
# Entry: nothing; the running task holds the bolt's end in step and the picture in stepC. Exit: the packet pointers move on.
.section .text.DrawGroundLightningBolt, "ax", @progbits
.globl DrawGroundLightningBolt
DrawGroundLightningBolt:
    addiu $sp, $sp, -0xA8
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s2, 0x90($sp)
    lui $s2, %hi(ground_lightning_start_place)
    addiu $s2, $s2, %lo(ground_lightning_start_place)
    sw $ra, 0xA4($sp)
    sw $s6, 0xA0($sp)
    sw $s5, 0x9C($sp)
    sw $s4, 0x98($sp)
    sw $s3, 0x94($sp)
    sw $s1, 0x8C($sp)
    sw $s0, 0x88($sp)
    sll $v0, $v0, 5
    addu $s6, $v0, $v1
    lhu $v1, 0xC($s6)
    lhu $v0, 0x0($s2)
    nop
    subu $v1, $v1, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x70($sp)
    lhu $v1, 0xE($s6)
    lui $v0, %hi(D_801EA212)
    lhu $v0, %lo(D_801EA212)($v0)
    nop
    subu $v1, $v1, $v0
    mflo $a1
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x72($sp)
    lhu $v1, 0x10($s6)
    lui $v0, %hi(D_801EA214)
    lhu $v0, %lo(D_801EA214)($v0)
    nop
    subu $v1, $v1, $v0
    mflo $a0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x74($sp)
    addu $a1, $a1, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    addiu $s4, $sp, 0x70
    addu $a0, $s4, $zero
    addiu $a1, $sp, 0x10
    jal BuildDirectionMatrix
     addu $s0, $v0, $zero
    lui $a0, %hi(ground_lightning_bolt_turn)
    addiu $a0, $a0, %lo(ground_lightning_bolt_turn)
    addiu $s1, $sp, 0x30
    jal RotMatrix
     addu $a1, $s1, $zero
    addiu $a0, $sp, 0x10
    addu $a1, $s1, $zero
    jal MulMatrix0
     addu $a2, $s1, $zero
    lui $v0, 0x1062
    ori $v0, $v0, 0x4DD3
    sll $s0, $s0, 16
    sra $s0, $s0, 4
    mult $s0, $v0
    addu $a0, $s1, $zero
    addiu $s5, $sp, 0x78
    addu $a1, $s5, $zero
    ori $v0, $zero, 0x2000
    sra $s0, $s0, 31
    sw $v0, 0x80($sp)
    sw $v0, 0x7C($sp)
    mfhi $v0
    sra $v0, $v0, 7
    subu $v0, $v0, $s0
    jal ScaleMatrix
     sw $v0, 0x78($sp)
    lui $s3, %hi(battle_camera_matrix)
    addiu $s3, $s3, %lo(battle_camera_matrix)
    addu $a0, $s3, $zero
    addu $a1, $s1, $zero
    addiu $s0, $sp, 0x50
    lh $v0, 0x0($s2)
    lui $v1, %hi(D_801EA212)
    lh $v1, %lo(D_801EA212)($v1)
    lui $a3, %hi(D_801EA214)
    lh $a3, %lo(D_801EA214)($a3)
    addu $a2, $s0, $zero
    sw $v0, 0x44($sp)
    sw $v1, 0x48($sp)
    jal CompMatrix
     sw $a3, 0x4C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a1, %hi(D_801D21B8)
    addiu $a1, $a1, %lo(D_801D21B8)
    addiu $a0, $a1, -0x4
    ori $a2, $zero, 0xC
    addiu $v0, $zero, -0x80
    lh $v1, 0x2($s6)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D21BA)
    sb $v0, %lo(D_801D21BA)($at)
    lui $at, %hi(D_801D21B9)
    sb $v0, %lo(D_801D21B9)($at)
    sb $v0, 0x0($a1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x16($s6)
    nop
    lui $at, %hi(D_801D21BC)
    sh $v0, %lo(D_801D21BC)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lhu $v1, 0xC($s6)
    lhu $a1, 0x0($s2)
    lui $a2, %hi(D_801EA214)
    lhu $a2, %lo(D_801EA214)($a2)
    addu $a0, $s4, $zero
    sh $zero, 0x72($sp)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    subu $v1, $v1, $a1
    sh $v1, 0x70($sp)
    lhu $v1, 0x10($s6)
    addiu $a1, $sp, 0x10
    subu $v1, $v1, $a2
    jal BuildDirectionMatrix
     sh $v1, 0x74($sp)
    lui $a0, %hi(ground_lightning_flash_turn)
    addiu $a0, $a0, %lo(ground_lightning_flash_turn)
    jal RotMatrixYXZ
     addu $a1, $s1, $zero
    addiu $a0, $sp, 0x10
    addu $a1, $s1, $zero
    jal MulMatrix0
     addu $a2, $s1, $zero
    addu $a0, $s1, $zero
    addu $a1, $s5, $zero
    lh $v1, 0x2($s6)
    ori $v0, $zero, 0x1000
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    sw $v0, 0x80($sp)
    sw $v0, 0x7C($sp)
    jal ScaleMatrix
     sw $v0, 0x78($sp)
    addu $a0, $s3, $zero
    lh $v0, 0xC($s6)
    addu $a1, $s1, $zero
    sw $zero, 0x48($sp)
    sw $v0, 0x44($sp)
    lh $v0, 0x10($s6)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x4C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $t0, %hi(D_801D21DA)
    addiu $t0, $t0, %lo(D_801D21DA)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    lui $a3, %hi(ground_lightning_packet_pointer)
    lw $a3, %lo(ground_lightning_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v0, 0x2($s6)
    addiu $a1, $a1, 0x70
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    ori $v0, $zero, 0x60
    subu $v0, $v0, $v1
    jal DrawEffectModel
     sh $v0, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(ground_lightning_packet_pointer)
    sw $v0, %lo(ground_lightning_packet_pointer)($at)
    bne $v1, $zero, .L801B09C8
     ori $v1, $zero, 0x4
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s6)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B09C8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s6)
.L801B09C8:
    lw $ra, 0xA4($sp)
    lw $s6, 0xA0($sp)
    lw $s5, 0x9C($sp)
    lw $s4, 0x98($sp)
    lw $s3, 0x94($sp)
    lw $s2, 0x90($sp)
    lw $s1, 0x8C($sp)
    lw $s0, 0x88($sp)
    addiu $sp, $sp, 0xA8
    jr $ra
     nop

# @routine m_thunder2 801B0B50 MoveGroundLightning
# WHAT IT DOES: Moves the lightning over the ground to the target and a little past it.
# HOW: Each frame starts a bolt from the attacker to the place it has reached, then moves the place on. Every second frame throws up a glowing piece
#      there. It ends after 14 frames.
# Entry: nothing; the running task holds the place and the step. Exit: the tasks it starts.
.section .text.MoveGroundLightning, "ax", @progbits
.globl MoveGroundLightning
MoveGroundLightning:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0D28
     addu $s1, $v0, $s0
    lui $a0, %hi(DrawGroundLightningBolt)
    addiu $a0, $a0, %lo(DrawGroundLightningBolt)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s1)
    addu $s2, $v0, $s0
    sh $v1, 0xC($s2)
    lhu $v0, 0x8($s1)
    sh $zero, 0xE($s2)
    sh $v0, 0x10($s2)
    lh $v1, 0x2($s1)
    nop
    bgez $v1, .L801B0BC8
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x3
.L801B0BC8:
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x3
    sh $v0, 0x16($s2)
    lhu $v0, 0x4($s1)
    lhu $v1, 0xC($s1)
    lhu $a0, 0x10($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0x8($s1)
    lhu $v1, 0x2($s1)
    addu $v0, $v0, $a0
    andi $v1, $v1, 0x1
    bne $v1, $zero, .L801B0D04
     sh $v0, 0x8($s1)
    lui $a0, %hi(DrawGroundLightningFragment)
    addiu $a0, $a0, %lo(DrawGroundLightningFragment)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s1)
    addu $s2, $v0, $s0
    sh $v1, 0x4($s2)
    lhu $v0, 0x8($s1)
    sh $zero, 0x6($s2)
    jal func_80042DA8
     sh $v0, 0x8($s2)
    bgez $v0, .L801B0C44
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0C44:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal rsin
     sh $v1, 0xC($s2)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal func_80042DA8
     sh $v1, 0x10($s2)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    subu $v0, $zero, $v0
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x64
    jal func_80042DA8
     sh $v0, 0xE($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0CF4
     sra $v0, $v0, 4
    addiu $v0, $v1, 0xF
    sra $v0, $v0, 4
.L801B0CF4:
    sll $v0, $v0, 4
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x4
    sh $v0, 0x16($s2)
.L801B0D04:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0xE
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0D28
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0D28:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_thunder2 801B0D44 RunGroundLightning
# WHAT IT DOES: Runs Ground Lightning at one target frame by frame.
# HOW: Frame 0 starts the lightning on the ground, which needs ten frames to the target. Frame 10 lets twelve streaks fly up out of the ground there,
#      spread over three quarters of a turn. Frames 12, 16 and 20 start a whirl each round the target, frames 11 to 13 two clouds of smoke with a
#      sound, and frames 27 to 33 two explosions each. Frame 30 tells the battle of the hit. The task ends at 60.
# Entry: nothing; the running task holds the target's middle in step and its number. Exit: the tasks it starts.
.section .text.RunGroundLightning, "ax", @progbits
.globl RunGroundLightning
RunGroundLightning:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x68
    sw $s0, 0x48($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1390
     addu $s5, $v0, $s0
    lh $v0, 0x2($s5)
    nop
    bne $v0, $zero, .L801B0E2C
     nop
    lui $a0, %hi(MoveGroundLightning)
    addiu $a0, $a0, %lo(MoveGroundLightning)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $a0, %hi(ground_lightning_start_place)
    addiu $a0, $a0, %lo(ground_lightning_start_place)
    lhu $v1, 0x0($a0)
    addu $s4, $v0, $s0
    sh $zero, 0x6($s4)
    sh $v1, 0x4($s4)
    lui $v0, %hi(D_801EA214)
    lhu $v0, %lo(D_801EA214)($v0)
    lui $a1, 0x6666
    sh $v0, 0x8($s4)
    lh $v1, 0xC($s5)
    lh $v0, 0x0($a0)
    ori $a1, $a1, 0x6667
    subu $v1, $v1, $v0
    mult $v1, $a1
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0xC($s4)
    lh $v1, 0x10($s5)
    lui $v0, %hi(D_801EA214)
    lh $v0, %lo(D_801EA214)($v0)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a1
    sh $zero, 0xE($s4)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0x10($s4)
.L801B0E2C:
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L801B0F40
     addu $s1, $zero, $zero
    addiu $s2, $sp, 0x20
.L801B0E40:
    lui $a0, %hi(DrawGroundLightningSpark)
    addiu $a0, $a0, %lo(DrawGroundLightningSpark)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    lhu $a0, 0xC($s5)
    addu $s4, $v0, $v1
    sh $zero, 0x6($s4)
    sh $a0, 0x4($s4)
    lhu $v0, 0x10($s5)
    jal func_80042DA8
     sh $v0, 0x8($s4)
    subu $v1, $zero, $v0
    bgez $v1, .L801B0E88
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x3FF
.L801B0E88:
    sra $v0, $v0, 10
    sll $v0, $v0, 10
    subu $v0, $v1, $v0
    sll $s0, $v0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    jal rcos
     sh $v0, 0x14($s4)
    addu $a0, $s0, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    srl $v1, $v1, 7
    jal rsin
     sh $v1, 0x10($sp)
    sll $a2, $s1, 16
    srl $a2, $a2, 8
    addiu $a0, $sp, 0x18
    addu $a1, $s2, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    srl $v1, $v1, 7
    sh $v1, 0x12($sp)
    sh $zero, 0x14($sp)
    sh $zero, 0x1C($sp)
    sh $zero, 0x18($sp)
    sh $a2, 0x1A($sp)
    jal RotMatrixYXZ
     sh $a2, 0x16($s4)
    addu $a0, $s2, $zero
    sw $zero, 0x3C($sp)
    sw $zero, 0x38($sp)
    jal SetRotMatrix
     sw $zero, 0x34($sp)
    jal SetTransMatrix
     addu $a0, $s2, $zero
    addiu $a0, $sp, 0x10
    addiu $a1, $s4, 0xC
    jal RotTransSV
     addiu $a2, $sp, 0x40
    addiu $v0, $s1, 0x1
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC
    bne $v0, $zero, .L801B0E40
     nop
.L801B0F40:
    lhu $s1, 0x2($s5)
    nop
    addiu $v0, $s1, -0xA
    sltiu $v0, $v0, 0xC
    beq $v0, $zero, .L801B1008
     nop
    lhu $v0, 0x2($s5)
    nop
    andi $v0, $v0, 0x3
    bne $v0, $zero, .L801B1008
     sll $s1, $s1, 16
    lui $a0, %hi(DrawGroundLightningShockWave)
    addiu $a0, $a0, %lo(DrawGroundLightningShockWave)
    sra $s1, $s1, 16
    addiu $s1, $s1, -0xA
    jal StartEffectTask
     sra $s1, $s1, 2
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s4, $v0, $v1
    sll $s0, $s1, 2
    addu $s0, $s0, $s1
    sll $s0, $s0, 2
    addu $s0, $s0, $s1
    sll $v0, $s0, 6
    addu $s0, $s0, $v0
    jal rsin
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lhu $a1, 0xC($s5)
    sra $v0, $v0, 12
    sh $zero, 0x6($s4)
    addu $a1, $a1, $v0
    jal rcos
     sh $a1, 0x4($s4)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lhu $v1, 0x10($s5)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x8($s4)
.L801B1008:
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, -0xB
    sltiu $v0, $v0, 0x3
    beq $v0, $zero, .L801B1134
     nop
    addu $s1, $zero, $zero
    lui $s0, 0x51EB
    ori $s0, $s0, 0x851F
.L801B102C:
    lui $a0, %hi(DrawGroundLightningSmoke)
    addiu $a0, $a0, %lo(DrawGroundLightningSmoke)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s4, $v0, $v1
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lhu $a0, 0xC($s5)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x320
    jal func_80042DA8
     sh $a0, 0x4($s4)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    subu $v0, $zero, $v0
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x6($s4)
    mult $v0, $s0
    addiu $a1, $s1, 0x1
    addu $s1, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x2
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lhu $a0, 0x10($s5)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x320
    bne $a1, $zero, .L801B102C
     sh $a0, 0x8($s4)
    ori $a0, $zero, 0x7C
    lh $a1, 0x1C($s5)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
.L801B1134:
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, -0x1B
    sltiu $v0, $v0, 0x7
    beq $v0, $zero, .L801B1350
     nop
    lui $s1, %hi(DrawGroundLightningHit)
    addiu $s1, $s1, %lo(DrawGroundLightningHit)
    jal StartDrawTask
     addu $a0, $s1, $zero
    sll $v0, $v0, 5
    lui $s2, %hi(drawTasks)
    addiu $s2, $s2, %lo(drawTasks)
    jal func_80042DA8
     addu $s4, $v0, $s2
    lui $s0, 0x1B4E
    ori $s0, $s0, 0x81B5
    mult $v0, $s0
    lui $s3, 0x1062
    ori $s3, $s3, 0x4DD3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0xC($s5)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042DA8
     sh $v1, 0x4($s4)
    subu $v0, $zero, $v0
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lhu $a0, 0xE($s5)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0xC8
    jal func_80042DA8
     sh $a0, 0x6($s4)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0x10($s5)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042DA8
     sh $v1, 0x8($s4)
    addu $a0, $s1, $zero
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x2
    jal StartDrawTask
     sh $v0, 0x16($s4)
    sll $v0, $v0, 5
    jal func_80042DA8
     addu $s4, $v0, $s2
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0xC($s5)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042DA8
     sh $v1, 0x4($s4)
    subu $v0, $zero, $v0
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lhu $a0, 0xE($s5)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0xC8
    jal func_80042DA8
     sh $a0, 0x6($s4)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0x10($s5)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042DA8
     sh $v1, 0x8($s4)
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    sh $v0, 0x16($s4)
.L801B1350:
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0x1E
    bne $v1, $v0, .L801B136C
     nop
    lh $a0, 0x1C($s5)
    jal ShowTargetHit
     nop
.L801B136C:
    lhu $v0, 0x2($s5)
    ori $v1, $zero, 0x3C
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1390
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B1390:
    lw $ra, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_thunder2 801B13B8 StartGroundLightningOnTarget
# WHAT IT DOES: Starts the lightning at one target.
# HOW: Its task gets the middle of the target's body in step and the target's number. The place of one of the attacker's body parts goes into a
#      global.
# Entry: the target's number, the attacker's number. Exit: nothing.
.section .text.StartGroundLightningOnTarget, "ax", @progbits
.globl StartGroundLightningOnTarget
StartGroundLightningOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunGroundLightning)
    addiu $a0, $a0, %lo(RunGroundLightning)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    addu $a0, $s0, $zero
    lui $a2, %hi(ground_lightning_start_place)
    addiu $a2, $a2, %lo(ground_lightning_start_place)
    sll $a1, $a0, 1
    addu $a1, $a1, $a0
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    lui $at, %hi(D_80151918)
    addiu $at, $at, %lo(D_80151918)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $s0, $s0, $v0
    addu $a0, $s1, $zero
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0xC
    sh $s1, 0x1C($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_thunder2 801B147C StartGroundLightningOnTargets
# WHAT IT DOES: Starts the attack Ground Lightning.
# HOW: Starts the task that changes the packet buffers, loads the textures and has the battle start the lightning to each target 4 frames apart. The
#      sound comes from the attacker. The stage goes dark.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartGroundLightningOnTargets, "ax", @progbits
.globl StartGroundLightningOnTargets
StartGroundLightningOnTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(WaitForGroundLightningEnd)
    addiu $a0, $a0, %lo(WaitForGroundLightningEnd)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(ground_lightning_textures)
    addiu $a0, $a0, %lo(ground_lightning_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartGroundLightningOnTarget)
    addiu $a3, $a3, %lo(StartGroundLightningOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x119
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    ori $a0, $zero, 0xC00
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
