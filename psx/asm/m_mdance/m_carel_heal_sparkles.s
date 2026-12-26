# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_mdance 801B007C DrawMogDanceSparkle
# WHAT IT DOES: Draws one sparkle of the healing effects.
# HOW: The sprite faces the camera and is put together in the fast RAM. A table gives the column of the texture for each frame. A sparkle lives 9
#      frames, one of row 128 only 8.
# Entry: nothing; the running task has the place, the size, and the row, the palette and the page of the texture. Exit: the packet pointer.
.section .text.DrawMogDanceSparkle, "ax", @progbits
.globl DrawMogDanceSparkle
DrawMogDanceSparkle:
    addiu $sp, $sp, -0x18
    addiu $a2, $zero, -0x1F4
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x10($s0)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $t0, 0x2E80
    addiu $v0, $zero, -0x10
    ori $t0, $t0, 0x8080
    lui $at, %hi(D_1F800002)
    sh $v0, %lo(D_1F800002)($at)
    lui $at, %hi(D_1F800000)
    sh $v0, %lo(D_1F800000)($at)
    lh $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(mog_dance_packet_pointer)
    lw $a3, %lo(mog_dance_packet_pointer)($a3)
    lui $at, %hi(mog_dance_sparkle_columns)
    addiu $at, $at, %lo(mog_dance_sparkle_columns)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    lui $a0, 0x1F80
    lui $at, %hi(D_1F800004)
    sb $v0, %lo(D_1F800004)($at)
    lbu $v1, 0xD($s0)
    ori $v0, $zero, 0x1F
    lui $at, %hi(D_1F800006)
    sb $v0, %lo(D_1F800006)($at)
    lui $at, %hi(D_1F800007)
    sb $v0, %lo(D_1F800007)($at)
    lui $at, %hi(D_1F800005)
    sb $v1, %lo(D_1F800005)($at)
    lhu $v0, 0x16($s0)
    ori $a2, $zero, 0xC
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lhu $v0, 0xE($s0)
    lui $at, %hi(D_1F800008)
    sw $t0, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000E)
    sh $v0, %lo(D_1F80000E)($at)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(mog_dance_packet_pointer)
    sw $v0, %lo(mog_dance_packet_pointer)($at)
    bne $v1, $zero, .L801B01A4
     nop
    lhu $v0, 0x2($s0)
    lbu $v1, 0xD($s0)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    ori $v0, $zero, 0x80
    bne $v1, $v0, .L801B0198
     slti $v0, $a0, 0x9
    slti $v0, $a0, 0x8
    beq $v0, $zero, .L801B01A0
     addiu $v0, $zero, -0x1
    j .L801B01A4
     nop
.L801B0198:
    bne $v0, $zero, .L801B01A4
     addiu $v0, $zero, -0x1
.L801B01A0:
    sh $v0, 0x0($s0)
.L801B01A4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_mdance 801B01B8 ThrowMogDanceSparkles
# WHAT IT DOES: Throws the coloured sparkles of the dance around a target for 30 frames.
# HOW: Makes two sparkles in each frame, each at another body part, moved by up to 250 to any side, with a random size, one of three rows and one of
#      five palettes. At the end the battle is told that the target is hit.
# Entry: nothing; the running task has the target. Exit: new sparkle tasks.
.section .text.ThrowMogDanceSparkles, "ax", @progbits
.globl ThrowMogDanceSparkles
ThrowMogDanceSparkles:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0440
     addu $s1, $v0, $v1
    addu $s3, $zero, $zero
    lui $s2, 0x1062
    ori $s2, $s2, 0x4DD3
.L801B0200:
    lui $a0, %hi(DrawMogDanceSparkle)
    addiu $a0, $a0, %lo(DrawMogDanceSparkle)
    jal StartEffectTask
     addiu $s3, $s3, 0x1
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $s0, $v0
    andi $v0, $v0, 0x3
    lh $a0, 0x14($s1)
    lh $a1, 0x12($s1)
    addu $a0, $a0, $v0
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(actor_bodies)
    addiu $at, $at, %lo(actor_bodies)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addiu $a0, $a0, 0x1
    div $zero, $a0, $v0
    bne $v0, $zero, .L801B0274
     nop
    break 7
.L801B0274:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B028C
     lui $at, 0x8000
    bne $a0, $at, .L801B028C
     nop
    break 6
.L801B028C:
    mfhi $a1
    lh $a0, 0x12($s1)
    addiu $a2, $s0, 0x4
    sh $a1, 0x14($s1)
    sll $a1, $a1, 16
    jal GetActorBonePosition
     sra $a1, $a1, 16
    jal func_80042DA8
     nop
    mult $v0, $s2
    lhu $a1, 0x4($s0)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0xFA
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x4($s0)
    mult $v0, $s2
    lhu $a1, 0x6($s0)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0xFA
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x6($s0)
    mult $v0, $s2
    lhu $a1, 0x8($s0)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0xFA
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x8($s0)
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    sll $v0, $v0, 5
    jal func_80042DA8
     sb $v0, 0xD($s0)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 1
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(mog_dance_sparkle_palettes)
    addiu $at, $at, %lo(mog_dance_sparkle_palettes)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    jal func_80042DA8
     sh $v0, 0xE($s0)
    andi $v0, $v0, 0xFFF
    addiu $v0, $v0, 0x1000
    sh $v0, 0x10($s0)
    lhu $v0, 0x16($s1)
    nop
    sh $v0, 0x16($s0)
    slti $v0, $s3, 0x2
    bne $v0, $zero, .L801B0200
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B0440
     nop
    lh $a0, 0x12($s1)
    jal ShowTargetHit
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0440:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_mdance 801B0460 StartMogDanceSparkles
# WHAT IT DOES: Starts the healing sparkles on one target.
# HOW: Makes a task. Row and palette are picked later, for each sparkle anew.
# Entry: the target. Exit: nothing.
.section .text.StartMogDanceSparkles, "ax", @progbits
.globl StartMogDanceSparkles
StartMogDanceSparkles:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(ThrowMogDanceSparkles)
    addiu $a0, $a0, %lo(ThrowMogDanceSparkles)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x3A
    sh $s0, 0x12($v0)
    sh $zero, 0x14($v0)
    sh $v1, 0x16($v0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
