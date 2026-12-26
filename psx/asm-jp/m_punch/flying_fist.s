# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_punch 801B0010 StartBothFistsEffect
# WHAT IT DOES: Starts the attack with both fists.
# HOW: Sets how many frames a fist flies, and that there are two.
# Entry: a bit for each target, the attacker. Exit: nothing.
.section .text.StartBothFistsEffect, "ax", @progbits
.globl StartBothFistsEffect
StartBothFistsEffect:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x6
    lui $at, %hi(flying_fist_frames)
    sh $v0, %lo(flying_fist_frames)($at)
    ori $v0, $zero, 0x1
    sw $ra, 0x10($sp)
    lui $at, %hi(flying_fist_both)
    sh $v0, %lo(flying_fist_both)($at)
    jal StartFlyingFistOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_punch 801B0048 StartOneFistEffect
# WHAT IT DOES: Starts the attack with one fist.
# HOW: Sets how many frames a fist flies. That there is one is what the program is loaded with.
# Entry: a bit for each target, the attacker. Exit: nothing.
.section .text.StartOneFistEffect, "ax", @progbits
.globl StartOneFistEffect
StartOneFistEffect:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x6
    sw $ra, 0x10($sp)
    lui $at, %hi(flying_fist_frames)
    sh $v0, %lo(flying_fist_frames)($at)
    jal StartFlyingFistOnTargets
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_punch 801B00E0 RunFlyingFistFlash
# WHAT IT DOES: Flashes the screen red and shakes the camera as a fist hits.
# HOW: The red goes down in each frame. The camera's target moves down and up in turn, by less each time. It ends after 4 frames.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.RunFlyingFistFlash, "ax", @progbits
.globl RunFlyingFistFlash
RunFlyingFistFlash:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $a1, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(flying_fist_flash_red)
    lh $a0, %lo(flying_fist_flash_red)($a0)
    addu $a2, $zero, $zero
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal AddScreenColour
     sll $a0, $a0, 4
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B01C4
     ori $a2, $zero, 0x4
    lhu $v0, 0x2($s0)
    ori $v1, $zero, 0x1
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    subu $a1, $a2, $a0
    srl $v0, $v0, 31
    addu $v0, $a0, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    sra $a0, $a0, 15
    subu $v1, $v1, $a0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    mult $a1, $v0
    lui $a0, %hi(D_801035E6)
    addiu $a0, $a0, %lo(D_801035E6)
    lhu $v0, 0x0($a0)
    mflo $v1
    addu $v0, $v0, $v1
    lui $v1, %hi(flying_fist_flash_red)
    lhu $v1, %lo(flying_fist_flash_red)($v1)
    sh $v0, 0x0($a0)
    lhu $v0, 0x2($s0)
    addiu $v1, $v1, -0x2
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(flying_fist_flash_red)
    sh $v1, %lo(flying_fist_flash_red)($at)
    bne $v0, $a2, .L801B01C4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B01C4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_punch 801B01D8 DrawFlyingFistImage
# WHAT IT DOES: Draws a fist at a place of its flight, for 4 frames, so that a trail stays behind it.
# HOW: The model is turned to the way the fist flies. In the first frame it is solid. After that it is half clear and goes to black.
# Entry: nothing; the running task has the place, the way in step and the fist in stepC. Exit: the program's packet pointer moves on.
.section .text.DrawFlyingFistImage, "ax", @progbits
.globl DrawFlyingFistImage
DrawFlyingFistImage:
    addiu $sp, $sp, -0x98
    sw $ra, 0x90($sp)
    sw $s1, 0x8C($sp)
    sw $s0, 0x88($sp)
    lui $a1, %hi(D_801B0000)
    addiu $a1, $a1, %lo(D_801B0000)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0x78($sp)
    sw $v1, 0x7C($sp)
    sw $a0, 0x80($sp)
    lw $v0, 0xC($a1)
    nop
    sw $v0, 0x84($sp)
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    jal BuildDirectionMatrix
     addiu $a0, $s1, 0xC
    lui $a0, %hi(flying_fist_angles)
    addiu $a0, $a0, %lo(flying_fist_angles)
    addiu $s0, $sp, 0x30
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    addiu $a0, $sp, 0x10
    addu $a1, $s0, $zero
    jal MulMatrix0
     addu $a2, $s0, $zero
    addu $a0, $s0, $zero
    jal ScaleMatrix
     addiu $a1, $sp, 0x78
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addu $a1, $s0, $zero
    sw $v0, 0x44($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x50
    sw $v0, 0x48($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x4C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $t0, %hi(D_801B177C)
    addiu $t0, $t0, %lo(D_801B177C)
    ori $v0, $zero, 0x80
    sw $v0, 0x0($t0)
    lh $v0, 0x2($s1)
    nop
    beq $v0, $zero, .L801B02DC
     ori $v1, $zero, 0x80
    ori $v1, $zero, 0x88
.L801B02DC:
    addiu $a0, $t0, -0x4
    ori $a2, $zero, 0xC
    sw $v1, 0x0($t0)
    lh $v1, 0x2($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 8
    lui $at, %hi(D_801B1782)
    sh $v0, %lo(D_801B1782)($at)
    lh $v0, 0x16($s1)
    lui $a3, %hi(flying_fist_packet_pointer)
    lw $a3, %lo(flying_fist_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(flying_fist_models)
    addiu $at, $at, %lo(flying_fist_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, -0x4($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(flying_fist_packet_pointer)
    sw $v0, %lo(flying_fist_packet_pointer)($at)
    bne $v1, $zero, .L801B0370
     ori $v1, $zero, 0x4
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0370
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0370:
    lw $ra, 0x90($sp)
    lw $s1, 0x8C($sp)
    lw $s0, 0x88($sp)
    addiu $sp, $sp, 0x98
    jr $ra
     nop

# @routine m_punch 801B0388 MoveFlyingFist
# WHAT IT DOES: Moves a flying fist on and leaves an image of it at every place.
# HOW: The image is a task of its own that gets the place, the way and which fist it is.
# Entry: nothing; the running task has the place, the step and the fist. Exit: nothing; the task ends when the fist has arrived.
.section .text.MoveFlyingFist, "ax", @progbits
.globl MoveFlyingFist
MoveFlyingFist:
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
    bne $v1, $zero, .L801B0478
     addu $s0, $v0, $s1
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lhu $a0, 0xE($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x8($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    lui $a0, %hi(DrawFlyingFistImage)
    addiu $a0, $a0, %lo(DrawFlyingFistImage)
    sh $v0, 0x6($s0)
    jal StartEffectTask
     sh $v1, 0x8($s0)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s0)
    addu $v0, $v0, $s1
    sh $v1, 0x4($v0)
    lhu $v1, 0x6($s0)
    nop
    sh $v1, 0x6($v0)
    lhu $v1, 0x8($s0)
    nop
    sh $v1, 0x8($v0)
    lhu $v1, 0xC($s0)
    nop
    sh $v1, 0xC($v0)
    lhu $v1, 0xE($s0)
    nop
    sh $v1, 0xE($v0)
    lhu $v1, 0x10($s0)
    nop
    sh $v1, 0x10($v0)
    lhu $v1, 0x16($s0)
    nop
    sh $v1, 0x16($v0)
    lhu $v0, 0x2($s0)
    lui $v1, %hi(flying_fist_frames)
    lh $v1, %lo(flying_fist_frames)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0478
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0478:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_punch 801B0490 RunFlyingFist
# WHAT IT DOES: Runs the attack on one target: sends the fists off and shows the hit when they arrive.
# HOW: A fist starts at the part of the attacker it belongs to, with a mark there, and its step brings it to the target in the frames it
#      is given. The hit is a flash, a mark, the target's own answer to it and a sound.
# Entry: nothing; the running task has the target's place in step, the target and the attacker. Exit: nothing; it ends after 30 frames.
.section .text.RunFlyingFist, "ax", @progbits
.globl RunFlyingFist
RunFlyingFist:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x50
    sw $s3, 0x44($sp)
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    sw $ra, 0x4C($sp)
    sw $s4, 0x48($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    sw $s0, 0x38($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B07C8
     addu $s2, $v0, $s3
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B0750
     nop
    lui $s4, %hi(MoveFlyingFist)
    addiu $s4, $s4, %lo(MoveFlyingFist)
    jal StartEffectTask
     addu $a0, $s4, $zero
    sll $v0, $v0, 5
    addu $s1, $v0, $s3
    lh $a0, 0x1E($s2)
    addiu $s0, $s1, 0x4
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D11)
    addiu $at, $at, %lo(D_80151D11)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s0, $zero
    lh $v0, 0xC($s2)
    lh $v1, 0x4($s1)
    lui $a0, %hi(flying_fist_frames)
    lh $a0, %lo(flying_fist_frames)($a0)
    subu $v0, $v0, $v1
    div $zero, $v0, $a0
    bne $a0, $zero, .L801B0558
     nop
    break 7
.L801B0558:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B0570
     lui $at, 0x8000
    bne $v0, $at, .L801B0570
     nop
    break 6
.L801B0570:
    mflo $v0
    lh $v1, 0x6($s1)
    sh $v0, 0xC($s1)
    lh $v0, 0xE($s2)
    nop
    subu $v0, $v0, $v1
    div $zero, $v0, $a0
    bne $a0, $zero, .L801B0598
     nop
    break 7
.L801B0598:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B05B0
     lui $at, 0x8000
    bne $v0, $at, .L801B05B0
     nop
    break 6
.L801B05B0:
    mflo $v0
    nop
    sh $v0, 0xE($s1)
    lh $v1, 0x10($s2)
    lh $v0, 0x8($s1)
    nop
    subu $v1, $v1, $v0
    div $zero, $v1, $a0
    bne $a0, $zero, .L801B05DC
     nop
    break 7
.L801B05DC:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B05F4
     lui $at, 0x8000
    bne $v1, $at, .L801B05F4
     nop
    break 6
.L801B05F4:
    mflo $v1
    ori $a1, $zero, 0x27
    addu $a2, $zero, $zero
    sh $zero, 0x16($s1)
    addu $a0, $s0, $zero
    jal StartHitMarkAt
     sh $v1, 0x10($s1)
    lui $v1, %hi(flying_fist_both)
    lh $v1, %lo(flying_fist_both)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801B0750
     nop
    jal StartEffectTask
     addu $a0, $s4, $zero
    sll $v0, $v0, 5
    addu $s1, $v0, $s3
    lh $a0, 0x1E($s2)
    addiu $s0, $s1, 0x4
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D12)
    addiu $at, $at, %lo(D_80151D12)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s0, $zero
    lh $v0, 0xC($s2)
    lh $v1, 0x4($s1)
    lui $a0, %hi(flying_fist_frames)
    lh $a0, %lo(flying_fist_frames)($a0)
    subu $v0, $v0, $v1
    div $zero, $v0, $a0
    bne $a0, $zero, .L801B0694
     nop
    break 7
.L801B0694:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B06AC
     lui $at, 0x8000
    bne $v0, $at, .L801B06AC
     nop
    break 6
.L801B06AC:
    mflo $v0
    lh $v1, 0x6($s1)
    sh $v0, 0xC($s1)
    lh $v0, 0xE($s2)
    nop
    subu $v0, $v0, $v1
    div $zero, $v0, $a0
    bne $a0, $zero, .L801B06D4
     nop
    break 7
.L801B06D4:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B06EC
     lui $at, 0x8000
    bne $v0, $at, .L801B06EC
     nop
    break 6
.L801B06EC:
    mflo $v0
    nop
    sh $v0, 0xE($s1)
    lh $v1, 0x10($s2)
    lh $v0, 0x8($s1)
    nop
    subu $v1, $v1, $v0
    div $zero, $v1, $a0
    bne $a0, $zero, .L801B0718
     nop
    break 7
.L801B0718:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B0730
     lui $at, 0x8000
    bne $v1, $at, .L801B0730
     nop
    break 6
.L801B0730:
    mflo $v1
    ori $a1, $zero, 0x27
    addu $a2, $zero, $zero
    addu $a0, $s0, $zero
    ori $v0, $zero, 0x1
    sh $v0, 0x16($s1)
    jal StartHitMarkAt
     sh $v1, 0x10($s1)
.L801B0750:
    lh $v1, 0x2($s2)
    lui $v0, %hi(flying_fist_frames)
    lh $v0, %lo(flying_fist_frames)($v0)
    nop
    bne $v1, $v0, .L801B07A4
     nop
    lui $a0, %hi(RunFlyingFistFlash)
    addiu $a0, $a0, %lo(RunFlyingFistFlash)
    jal StartEffectTask
     nop
    ori $a1, $zero, 0x3A
    lh $a0, 0x1C($s2)
    jal StartHitMarkScaled
     ori $a2, $zero, 0x1000
    lh $a0, 0x1C($s2)
    jal ShowTargetHit
     nop
    ori $a0, $zero, 0x14
    lh $a1, 0x1C($s2)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
.L801B07A4:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x1E
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B07C8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B07C8:
    lw $ra, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_punch 801B07EC StartFlyingFistOnTarget
# WHAT IT DOES: Starts the attack on one target.
# HOW: The task that runs it gets the middle of the target, the target and the attacker.
# Entry: the target, the attacker. Exit: nothing.
.section .text.StartFlyingFistOnTarget, "ax", @progbits
.globl StartFlyingFistOnTarget
StartFlyingFistOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    lui $a0, %hi(RunFlyingFist)
    addiu $a0, $a0, %lo(RunFlyingFist)
    sw $ra, 0x1C($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    addu $a0, $s1, $zero
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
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
    sh $s2, 0x1E($s0)
    sh $s1, 0x1C($s0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_punch 801B0880 StartFlyingFistOnTargets
# WHAT IT DOES: Starts the attack on every target.
# HOW: Starts the task that gives the program its own packet memory, then one attack for each target, 4 frames apart, and the sound.
# Entry: a bit for each target, the attacker. Exit: nothing.
.section .text.StartFlyingFistOnTargets, "ax", @progbits
.globl StartFlyingFistOnTargets
StartFlyingFistOnTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(FlyingFistPacketBufferTask)
    addiu $a0, $a0, %lo(FlyingFistPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartFlyingFistOnTarget)
    addiu $a3, $a3, %lo(StartFlyingFistOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x163
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
