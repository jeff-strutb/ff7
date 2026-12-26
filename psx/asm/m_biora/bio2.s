# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_biora 801B0020 RunBio2Blob
# WHAT IT DOES: Draws one blob of poison with a surface that ripples.
# HOW: Its width and height swing with a sine each. It grows for 5 frames, stays for 20 and shrinks for 5. Every point of the model is its place
#      at rest plus a sine of its number and the frame. The height would ripple in the same way, but its share is multiplied by 0.
# Entry: nothing; the running task holds the place and which model it is. Exit: the packet pointer moves on.
.section .text.RunBio2Blob, "ax", @progbits
.globl RunBio2Blob
RunBio2Blob:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lh $a0, 0x0($s4)
    lh $v1, 0x2($s4)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    addu $v1, $v1, $v0
    sll $a0, $v1, 4
    addu $a0, $a0, $v1
    sll $a0, $a0, 4
    jal rsin
     addu $a0, $a0, $v1
    lui $s0, %hi(bio2_blob_matrix)
    addiu $s0, $s0, %lo(bio2_blob_matrix)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    sra $v1, $v1, 12
    addiu $v1, $v1, 0x1000
    sh $v1, 0x0($s0)
    lh $a0, 0x0($s4)
    lh $v1, 0x2($s4)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    addu $v1, $v1, $v0
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $v0, $a0, 4
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    jal rsin
     addu $a0, $a0, $v1
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    sra $v1, $v1, 12
    addiu $a3, $v1, 0x1000
    sh $a3, 0x8($s0)
    lh $v1, 0x2($s4)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B0154
     lui $a0, 0x6666
    lh $v0, 0x0($s0)
    nop
    mult $v0, $v1
    mflo $v1
    ori $a0, $a0, 0x6667
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    sh $v0, 0x0($s0)
    sll $v0, $a3, 16
    lh $v1, 0x2($s4)
    sra $v0, $v0, 16
    mult $v0, $v1
    mflo $v1
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    j .L801B01D0
     subu $v0, $v0, $v1
.L801B0154:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x14
    bne $v0, $zero, .L801B01D4
     addiu $v1, $v1, -0x14
    slti $v0, $v1, 0x5
    bne $v0, $zero, .L801B017C
     ori $a0, $zero, 0x5
    addiu $v0, $zero, -0x1
    j .L801B0328
     sh $v0, 0x0($s4)
.L801B017C:
    lh $v0, 0x0($s0)
    subu $a0, $a0, $v1
    mult $v0, $a0
    mflo $a1
    lui $a2, 0x6666
    ori $a2, $a2, 0x6667
    mult $a1, $a2
    mfhi $v1
    sll $v0, $a3, 16
    sra $v0, $v0, 16
    mult $v0, $a0
    mflo $a0
    mult $a0, $a2
    sra $a1, $a1, 31
    sra $v1, $v1, 1
    subu $v1, $v1, $a1
    sh $v1, 0x0($s0)
    sra $a0, $a0, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $a0
.L801B01D0:
    sh $v0, 0x8($s0)
.L801B01D4:
    lh $v0, 0x0($s4)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(bio2_blob_models)
    addiu $at, $at, %lo(bio2_blob_models)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    lui $at, %hi(bio2_blob_rest_shapes)
    addiu $at, $at, %lo(bio2_blob_rest_shapes)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    lw $a0, 0x0($v1)
    addiu $v1, $v1, 0x4
    bgez $a0, .L801B0214
     addiu $v0, $v0, 0x4
    addiu $a0, $a0, 0x7
.L801B0214:
    sra $s5, $a0, 3
    blez $s5, .L801B0298
     addu $s2, $zero, $zero
    addu $s1, $v1, $zero
    addu $s0, $v0, $zero
    addu $s3, $zero, $zero
.L801B022C:
    lh $v1, 0x2($s4)
    addiu $s2, $s2, 0x1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $a0, $v0, 4
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal rsin
     addu $a0, $s3, $a0
    addu $a0, $zero, $zero
    addiu $s3, $s3, 0x1F4
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    lhu $v0, 0x0($s0)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    jal rcos
     sh $v0, 0x0($s1)
    lh $v0, 0x2($s0)
    addiu $s0, $s0, 0x8
    sh $v0, 0x2($s1)
    slt $v0, $s2, $s5
    bne $v0, $zero, .L801B022C
     addiu $s1, $s1, 0x8
.L801B0298:
    addiu $a0, $s4, 0x8
    addu $a1, $zero, $zero
    lui $s0, %hi(bio2_blob_matrix)
    addiu $s0, $s0, %lo(bio2_blob_matrix)
    jal PlaceBillboard
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(bio2_blob_request)
    addiu $a0, $a0, %lo(bio2_blob_request)
    ori $a2, $zero, 0xC
    lh $v0, 0x0($s4)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(bio2_next_packet)
    lw $a3, %lo(bio2_next_packet)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(bio2_blob_models)
    addiu $at, $at, %lo(bio2_blob_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, 0x0($a0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(bio2_next_packet)
    sw $v0, %lo(bio2_next_packet)($at)
    bne $v1, $zero, .L801B0328
     nop
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B0328:
    lw $ra, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_biora 801B0588 RunBio2FumeSource
# WHAT IT DOES: Lets fumes rise from the ground round the target.
# HOW: Starts one at a random place every fourth frame, with a size and a speed of its own, and ends after 20 frames.
# Entry: nothing; the running task holds the target's place. Exit: nothing.
.section .text.RunBio2FumeSource, "ax", @progbits
.globl RunBio2FumeSource
RunBio2FumeSource:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0718
     addu $s2, $v0, $s1
    lhu $v0, 0x2($s2)
    nop
    andi $v0, $v0, 0x3
    bne $v0, $zero, .L801B06F0
     nop
    lui $a0, %hi(RunBio2Fume)
    addiu $a0, $a0, %lo(RunBio2Fume)
    jal StartEffectTask
     nop
    sll $s0, $v0, 5
    jal func_80042DA8
     addu $s0, $s0, $s1
    lui $s1, 0x1062
    ori $s1, $s1, 0x4DD3
    mult $v0, $s1
    lhu $a1, 0x8($s2)
    sra $v1, $v0, 31
    sh $zero, 0xA($s0)
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0x3E8
    jal func_80042DA8
     sh $a1, 0x8($s0)
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    lhu $a0, 0xC($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x3E8
    jal func_80042DA8
     sh $a0, 0xC($s0)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1000
    jal func_80042DA8
     sh $v0, 0x10($s0)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x32
    sh $v0, 0x12($s0)
.L801B06F0:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x14
    bne $v0, $zero, .L801B0718
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0718:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_biora 801B0734 RunBio2Effect
# WHAT IT DOES: Runs the spell at one target.
# HOW: Four blobs come up in the first eight frames, one with each model, and a bubble every other frame until frame 20, all at random places
#      round the target. The fumes start at frame 0. At frame 20 the battle is told of the hit and the task ends.
# Entry: nothing; the running task holds the target and its place. Exit: nothing.
.section .text.RunBio2Effect, "ax", @progbits
.globl RunBio2Effect
RunBio2Effect:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0A78
     addu $s1, $v0, $s0
    lhu $v0, 0x2($s1)
    nop
    sltiu $v0, $v0, 0x8
    beq $v0, $zero, .L801B0890
     nop
    lhu $v0, 0x2($s1)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B0890
     nop
    lui $a0, %hi(RunBio2Blob)
    addiu $a0, $a0, %lo(RunBio2Blob)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s2, $v0, $s0
    lui $s0, 0x51EB
    lhu $v1, 0x2($s1)
    ori $s0, $s0, 0x851F
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    srl $v1, $v1, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    jal func_80042DA8
     sh $v0, 0x0($s2)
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
    lhu $a0, 0x8($s1)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x320
    jal func_80042DA8
     sh $a0, 0x8($s2)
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
    lhu $a0, 0xA($s1)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x320
    jal func_80042DA8
     sh $a0, 0xA($s2)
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
    lhu $a0, 0xC($s1)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x320
    sh $a0, 0xC($s2)
.L801B0890:
    lhu $v0, 0x2($s1)
    nop
    sltiu $v0, $v0, 0x14
    beq $v0, $zero, .L801B09C4
     nop
    lhu $v0, 0x2($s1)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B09C4
     nop
    lui $a0, %hi(RunBio2Bubble)
    addiu $a0, $a0, %lo(RunBio2Bubble)
    jal StartEffectTask
     lui $s0, 0x1B4E
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s2, $v0, $v1
    ori $s0, $s0, 0x81B5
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
    lhu $v1, 0x8($s1)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042DA8
     sh $v1, 0x8($s2)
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
    lhu $v1, 0xA($s1)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042DA8
     sh $v1, 0xA($s2)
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
    lhu $v1, 0xC($s1)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042DA8
     sh $v1, 0xC($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B09B4
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B09B4:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x1000
    sh $v0, 0x10($s2)
.L801B09C4:
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B0A38
     nop
    lui $a0, %hi(RunBio2FumeSource)
    addiu $a0, $a0, %lo(RunBio2FumeSource)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    lwl $a0, 0xF($s1)
    lwr $a0, 0xC($s1)
    lui $at, %hi(D_80162983)
    addiu $at, $at, %lo(D_80162983)
    addu $at, $at, $v0
    swl $v1, 0x0($at)
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $v0
    swr $v1, 0x0($at)
    lui $at, %hi(D_80162987)
    addiu $at, $at, %lo(D_80162987)
    addu $at, $at, $v0
    swl $a0, 0x0($at)
    lui $at, %hi(D_80162984)
    addiu $at, $at, %lo(D_80162984)
    addu $at, $at, $v0
    swr $a0, 0x0($at)
.L801B0A38:
    lh $s0, 0x2($s1)
    ori $v0, $zero, 0x14
    bne $s0, $v0, .L801B0A68
     nop
    lh $a0, 0x4($s1)
    jal ShowTargetHit
     nop
    lh $v0, 0x2($s1)
    nop
    bne $v0, $s0, .L801B0A68
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0A68:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0A78:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_biora 801B0A94 StartBio2OnTarget
# WHAT IT DOES: Starts the spell at one target.
# HOW: The task gets the middle of the target's body as its place. The sound comes from the middle of the picture.
# Entry: the target's number, the attacker's number. Exit: nothing.
.section .text.StartBio2OnTarget, "ax", @progbits
.globl StartBio2OnTarget
StartBio2OnTarget:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(RunBio2Effect)
    addiu $a0, $a0, %lo(RunBio2Effect)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    addu $a0, $s0, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    sll $a1, $a0, 1
    addu $a1, $a1, $a0
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    sh $a0, 0x4($v0)
    sh $s1, 0x6($v0)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $v0, 0x8
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x40
    jal PlayEffectSound
     ori $a2, $zero, 0x5A
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_biora 801B0B90 StartBio2
# WHAT IT DOES: Starts the spell.
# HOW: Loads the textures, starts the task that gives out the packet buffers, and has the battle start the spell at every target in turn, four
#      frames apart.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartBio2, "ax", @progbits
.globl StartBio2
StartBio2:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(bio2_textures)
    addiu $a0, $a0, %lo(bio2_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(Bio2PacketBufferTask)
    addiu $a0, $a0, %lo(Bio2PacketBufferTask)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartBio2OnTarget)
    addiu $a3, $a3, %lo(StartBio2OnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
