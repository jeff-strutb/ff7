# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_ito 801B008C DrawItoFlash
# WHAT IT DOES: Draws the flash where the threads leave the caster.
# HOW: A sprite that faces the camera at three times its size, for 10 frames. Its pictures begin again when there are fewer than that.
# Entry: nothing; the running task is the flash. Exit: the packet pointer moves on.
.section .text.DrawItoFlash, "ax", @progbits
.globl DrawItoFlash
DrawItoFlash:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x3000
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lh $v0, 0x2($s0)
    lui $v1, %hi(D_801B551C)
    lw $v1, %lo(D_801B551C)($v1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B00E0
     nop
    break 7
.L801B00E0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B00F8
     lui $at, 0x8000
    bne $v0, $at, .L801B00F8
     nop
    break 6
.L801B00F8:
    mfhi $v1
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(ito_next_packet)
    lw $a3, %lo(ito_next_packet)($a3)
    lui $v0, %hi(D_801B555C)
    addiu $v0, $v0, %lo(D_801B555C)
    addiu $a0, $v0, -0x8
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v1, 0x0($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(ito_next_packet)
    sw $v0, %lo(ito_next_packet)($at)
    bne $v1, $zero, .L801B0164
     ori $v1, $zero, 0xA
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0164
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0164:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_ito 801B0178 DrawItoTuft
# WHAT IT DOES: Draws one tuft of thread at the target.
# HOW: A sprite that faces the camera at twice its size. The task holds which animation it is; it ends after that one's last picture.
# Entry: nothing; the running task is the tuft. Exit: the packet pointer moves on.
.section .text.DrawItoTuft, "ax", @progbits
.globl DrawItoTuft
DrawItoTuft:
    addiu $sp, $sp, -0x28
    ori $a1, $zero, 0x2000
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801B5568)
    addiu $v1, $v1, %lo(D_801B5568)
    addiu $a0, $v1, -0x8
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    lh $v0, 0x16($s0)
    lui $a3, %hi(ito_next_packet)
    lw $a3, %lo(ito_next_packet)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(ito_tuft_animations)
    addiu $at, $at, %lo(ito_tuft_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($v1)
    lui $at, %hi(ito_next_packet)
    sw $v0, %lo(ito_next_packet)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(ito_tuft_animations)
    addiu $s1, $s1, %lo(ito_tuft_animations)
    bne $v0, $zero, .L801B0250
     nop
    lhu $v0, 0x2($s0)
    lh $v1, 0x16($s0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sh $v0, 0x2($s0)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0250
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0250:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_ito 801B0268 TakeItoPiece
# WHAT IT DOES: Takes a free piece of thread.
# HOW: Goes through the list from its start.
# Entry: nothing. Exit: the piece, with its age at 0, or 0 when all are in use.
.section .text.TakeItoPiece, "ax", @progbits
.globl TakeItoPiece
TakeItoPiece:
    addu $a0, $zero, $zero
    ori $a2, $zero, 0x1
    lui $a1, %hi(ito_thread_pieces)
    addiu $a1, $a1, %lo(ito_thread_pieces)
    sll $v0, $a0, 16
.L801B027C:
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(ito_thread_pieces)
    addiu $at, $at, %lo(ito_thread_pieces)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L801B02D0
     addiu $v0, $a0, 0x1
    lui $at, %hi(ito_thread_pieces)
    addiu $at, $at, %lo(ito_thread_pieces)
    addu $at, $at, $v1
    sh $a2, 0x0($at)
    lui $at, %hi(D_801CD57E)
    addiu $at, $at, %lo(D_801CD57E)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    j .L801B02EC
     addu $v0, $v1, $a1
.L801B02D0:
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC8
    bne $v0, $zero, .L801B027C
     sll $v0, $a0, 16
    addu $v0, $zero, $zero
.L801B02EC:
    jr $ra
     nop

# @routine m_ito 801B02F4 DrawItoThreads
# WHAT IT DOES: Draws all pieces of thread in use.
# HOW: Each is a half clear grey line between its two ends. A line whose second end is behind the camera is left out.
# Entry: the shade, twice as bright as it is drawn. Exit: the packet pointer moves on.
.section .text.DrawItoThreads, "ax", @progbits
.globl DrawItoThreads
DrawItoThreads:
    addiu $sp, $sp, -0x38
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x18($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    sw $ra, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    jal SetRotMatrix
     sw $s2, 0x20($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $s3, $zero, $zero
    addiu $s4, $sp, 0x14
    lui $s5, %hi(D_801CD580)
    addiu $s5, $s5, %lo(D_801CD580)
    addiu $s6, $s5, 0x8
    srl $s2, $s1, 1
    sll $v0, $s3, 16
.L801B0350:
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $s1, $v1, 2
    lui $at, %hi(ito_thread_pieces)
    addiu $at, $at, %lo(ito_thread_pieces)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B03FC
     addiu $v0, $s3, 0x1
    lui $s0, %hi(ito_next_packet)
    lw $s0, %lo(ito_next_packet)($s0)
    jal SetLineF2
     addu $a0, $s0, $zero
    addu $a0, $s1, $s5
    addiu $a1, $s0, 0x8
    addiu $a2, $sp, 0x10
    addu $a3, $s4, $zero
    ori $v0, $zero, 0x42
    jal RotTransPers
     sb $v0, 0x7($s0)
    addu $a0, $s1, $s6
    addiu $a1, $s0, 0xC
    addiu $a2, $sp, 0x10
    jal RotTransPers
     addu $a3, $s4, $zero
    blez $v0, .L801B03F8
     addu $a1, $s0, $zero
    sra $a0, $v0, 2
    sll $a0, $a0, 2
    sb $s2, 0x6($s0)
    sb $s2, 0x5($s0)
    sb $s2, 0x4($s0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s0, 0x10
    lui $at, %hi(ito_next_packet)
    sw $v0, %lo(ito_next_packet)($at)
.L801B03F8:
    addiu $v0, $s3, 0x1
.L801B03FC:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC8
    bne $v0, $zero, .L801B0350
     sll $v0, $s3, 16
    lw $ra, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_ito 801B0440 RunItoThreads
# WHAT IT DOES: Draws the threads for 40 frames and lets their pieces get old.
# HOW: A piece lasts 10 frames. The shade stays at 128 and goes to 0 in the last eight frames.
# Entry: nothing; the running task counts the frames. Exit: pieces are free again.
.section .text.RunItoThreads, "ax", @progbits
.globl RunItoThreads
RunItoThreads:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x20
    bne $v0, $zero, .L801B0488
     ori $v0, $zero, 0x28
    subu $v0, $v0, $v1
    j .L801B048C
     sll $v0, $v0, 4
.L801B0488:
    ori $v0, $zero, 0x80
.L801B048C:
    sll $a0, $v0, 16
    jal DrawItoThreads
     sra $a0, $a0, 16
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0560
     addu $a1, $zero, $zero
    lui $a3, %hi(ito_thread_pieces)
    addiu $a3, $a3, %lo(ito_thread_pieces)
    ori $a2, $zero, 0xA
    sll $v0, $a1, 16
.L801B04BC:
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $a0, $v1, 2
    lui $at, %hi(ito_thread_pieces)
    addiu $at, $at, %lo(ito_thread_pieces)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B0524
     addiu $v0, $a1, 0x1
    lui $at, %hi(D_801CD57E)
    addiu $at, $at, %lo(D_801CD57E)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    addu $v1, $a0, $a3
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($v1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $a2, .L801B0524
     addiu $v0, $a1, 0x1
    lui $at, %hi(ito_thread_pieces)
    addiu $at, $at, %lo(ito_thread_pieces)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
.L801B0524:
    addu $a1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC8
    bne $v0, $zero, .L801B04BC
     sll $v0, $a1, 16
    lhu $v0, 0x2($s0)
    ori $v1, $zero, 0x28
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0560
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0560:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_ito 801B0574 PlaceItoThreadEnd
# WHAT IT DOES: Gives the place of a thread's tip.
# HOW: The tip goes round the thread's middle, level with it, at the angle and the distance the task holds.
# Entry: the thread, where to put the place. Exit: the place.
.section .text.PlaceItoThreadEnd, "ax", @progbits
.globl PlaceItoThreadEnd
PlaceItoThreadEnd:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    lh $a0, 0x14($s0)
    jal rcos
     addu $s1, $a1, $zero
    lh $v1, 0x18($s0)
    nop
    mult $v0, $v1
    lhu $v1, 0x4($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x0($s1)
    lhu $v0, 0x6($s0)
    nop
    sh $v0, 0x2($s1)
    lh $a0, 0x14($s0)
    jal rsin
     nop
    lh $v1, 0x18($s0)
    nop
    mult $v0, $v1
    lhu $v1, 0x8($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x4($s1)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_ito 801B0604 MoveItoThread
# WHAT IT DOES: Moves one thread and leaves a piece of it behind.
# HOW: For 10 frames it flies to the target and swings out from its way by a sine. Then it goes round the target, a little higher each frame, and
#      from frame 21 on wider. The piece goes from the tip's place before the move to the one after it.
# Entry: nothing; the running task is the thread. Exit: one more piece is in use, if one was free.
.section .text.MoveItoThread, "ax", @progbits
.globl MoveItoThread
MoveItoThread:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0754
     addu $s0, $v0, $v1
    jal TakeItoPiece
     nop
    addu $s1, $v0, $zero
    beq $s1, $zero, .L801B0654
     addu $a0, $s0, $zero
    jal PlaceItoThreadEnd
     addiu $a1, $s1, 0x4
.L801B0654:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L801B06D0
     nop
    lh $v0, 0x2($s0)
    lhu $v1, 0xC($s0)
    lhu $a1, 0xE($s0)
    lhu $a2, 0x10($s0)
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    addu $a0, $a0, $v0
    lhu $v0, 0x4($s0)
    sll $a0, $a0, 3
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x8($s0)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0x6($s0)
    jal rsin
     sh $v1, 0x8($s0)
    lh $v1, 0x1A($s0)
    nop
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 12
    j .L801B06EC
     sh $v0, 0x18($s0)
.L801B06D0:
    lhu $v0, 0x14($s0)
    lhu $a0, 0x16($s0)
    lhu $v1, 0x6($s0)
    addu $v0, $v0, $a0
    addiu $v1, $v1, -0x5
    sh $v0, 0x14($s0)
    sh $v1, 0x6($s0)
.L801B06EC:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x15
    bne $v0, $zero, .L801B0720
     nop
    lh $v0, 0x18($s0)
    nop
    bgez $v0, .L801B0714
     addu $v1, $v0, $zero
    addiu $v0, $v0, 0x3F
.L801B0714:
    sra $v0, $v0, 6
    addu $v0, $v1, $v0
    sh $v0, 0x18($s0)
.L801B0720:
    beq $s1, $zero, .L801B0730
     addu $a0, $s0, $zero
    jal PlaceItoThreadEnd
     addiu $a1, $s1, 0xC
.L801B0730:
    lhu $v0, 0x2($s0)
    ori $v1, $zero, 0x28
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0754
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0754:
    lw $ra, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_ito 801B076C RunIto
# WHAT IT DOES: Runs the effect on one target.
# HOW: The first frame starts the flash, 400 before the caster, and 20 threads that reach the target after 10 frames, one above the other. Every
#      second one goes round the other way. From frame 17 to 30 tufts of thread fly round the target. In frame 36 the target is hit.
# Entry: nothing; the running task counts the frames and holds the two places. Exit: the parts run as tasks.
.section .text.RunIto, "ax", @progbits
.globl RunIto
RunIto:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x70
    sw $s0, 0x48($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s7, 0x64($sp)
    sw $s6, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0C78
     addu $s3, $v0, $s0
    lh $v0, 0x2($s3)
    nop
    bne $v0, $zero, .L801B0AD0
     nop
    lui $a0, %hi(DrawItoFlash)
    addiu $a0, $a0, %lo(DrawItoFlash)
    jal StartEffectTask
     addu $s4, $zero, $zero
    sll $v0, $v0, 5
    addu $s2, $v0, $s0
    sh $zero, 0xE($s2)
    sh $zero, 0xC($s2)
    lh $v1, 0xC($s3)
    lh $a0, 0x4($s3)
    lh $v0, 0x10($s3)
    lh $a1, 0x8($s3)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    addiu $a0, $s2, 0xC
    addiu $s0, $sp, 0x28
    addu $a1, $s0, $zero
    sh $v0, 0xE($s2)
    ori $v0, $zero, 0x190
    sh $zero, 0x1A($sp)
    sh $zero, 0x18($sp)
    jal RotMatrixYXZ
     sh $v0, 0x1C($sp)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x18
    jal ApplyMatrixSV
     addu $a2, $a1, $zero
    lhu $v0, 0x4($s3)
    lhu $v1, 0x18($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s3)
    sh $v0, 0x4($s2)
    lhu $v0, 0x6($s3)
    lhu $v1, 0x1A($sp)
    lui $s5, 0x6666
    addu $v0, $v0, $v1
    sh $v0, 0x6($s3)
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s3)
    lhu $v1, 0x1C($sp)
    lui $a1, %hi(singleTargetActor)
    lbu $a1, %lo(singleTargetActor)($a1)
    addu $v0, $v0, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sh $v0, 0x8($s3)
    sh $v0, 0x8($s2)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lh $a0, 0x1C($s3)
    lui $at, %hi(D_80151D15)
    addiu $at, $at, %lo(D_80151D15)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $sp, 0x20
    lhu $v0, 0x22($sp)
    ori $s5, $s5, 0x6667
    addiu $v0, $v0, -0xC8
    sll $s6, $v0, 16
    sra $s7, $s6, 31
.L801B08D0:
    lui $a0, %hi(MoveItoThread)
    addiu $a0, $a0, %lo(MoveItoThread)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x4($s3)
    addu $s2, $v0, $v1
    sh $a0, 0x4($s2)
    lhu $v0, 0x6($s3)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s3)
    nop
    sh $v0, 0x8($s2)
    lh $a0, 0xC($s3)
    lh $v0, 0x4($s2)
    nop
    subu $a0, $a0, $v0
    mult $a0, $s5
    mfhi $a1
    sra $v0, $s6, 16
    mult $v0, $s5
    sll $v0, $s4, 16
    sra $v0, $v0, 16
    mfhi $v1
    sra $v1, $v1, 3
    subu $v1, $v1, $s7
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    mult $v1, $v0
    lh $v0, 0x6($s2)
    mflo $v1
    subu $v1, $v1, $v0
    mult $v1, $s5
    sra $a0, $a0, 31
    sra $a1, $a1, 2
    subu $a1, $a1, $a0
    sh $a1, 0xC($s2)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0xE($s2)
    lh $v1, 0x10($s3)
    lh $v0, 0x8($s2)
    nop
    subu $v1, $v1, $v0
    mult $v1, $s5
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0x10($s2)
    andi $v0, $s4, 0x1
    bne $v0, $zero, .L801B09FC
     nop
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B09D0
     nop
    addiu $v0, $v1, 0x1FF
.L801B09D0:
    sra $v0, $v0, 9
    sll $v0, $v0, 9
    subu $v0, $v1, $v0
    lui $v1, %hi(ito_winding_side)
    lh $v1, %lo(ito_winding_side)($v1)
    addiu $v0, $v0, -0x100
    sh $v0, 0x14($s2)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    j .L801B0A40
     sll $v0, $v0, 7
.L801B09FC:
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B0A18
     sra $v0, $v0, 9
    addiu $v0, $v1, 0x1FF
    sra $v0, $v0, 9
.L801B0A18:
    sll $v0, $v0, 9
    subu $v0, $v1, $v0
    lui $v1, %hi(ito_winding_side)
    lh $v1, %lo(ito_winding_side)($v1)
    addiu $v0, $v0, 0x700
    sh $v0, 0x14($s2)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 7
    subu $v0, $zero, $v0
.L801B0A40:
    sh $v0, 0x16($s2)
    sll $s1, $s4, 16
    sra $s1, $s1, 16
    sll $s0, $s1, 1
    addu $s0, $s0, $s1
    sll $a0, $s0, 4
    addu $a0, $s0, $a0
    sll $a0, $a0, 1
    jal rsin
     sh $zero, 0x18($s2)
    sll $s0, $s0, 3
    addu $s0, $s0, $s1
    sll $a0, $s0, 5
    jal rsin
     addu $s0, $v0, $zero
    addiu $a1, $s4, 0x1
    addu $s4, $a1, $zero
    sll $v1, $s0, 2
    addu $v1, $v1, $s0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 3
    sra $a0, $a0, 12
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    sra $v1, $v1, 12
    addiu $v1, $v1, 0x258
    addu $a0, $a0, $v1
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x14
    bne $a1, $zero, .L801B08D0
     sh $a0, 0x1A($s2)
.L801B0AD0:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x24
    bne $v1, $v0, .L801B0AF8
     nop
    lh $a0, 0x1C($s3)
    jal StartHitMark
     ori $a1, $zero, 0x33
    lh $a0, 0x1C($s3)
    jal ShowTargetHit
     nop
.L801B0AF8:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, -0x11
    sltiu $v0, $v0, 0xE
    beq $v0, $zero, .L801B0C54
     nop
    lui $a0, %hi(DrawItoTuft)
    addiu $a0, $a0, %lo(DrawItoTuft)
    jal StartEffectTask
     lui $s0, 0x1062
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s2, $v0, $v1
    addiu $a2, $s2, 0x4
    lui $a1, %hi(singleTargetActor)
    lbu $a1, %lo(singleTargetActor)($a1)
    lh $a0, 0x1C($s3)
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     ori $s0, $s0, 0x4DD3
    jal func_80042BE0
     nop
    mult $v0, $s0
    lhu $a1, 0x4($s2)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s2)
    mult $v0, $s0
    lhu $a1, 0x6($s2)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s2)
    mult $v0, $s0
    lhu $a1, 0x8($s2)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x8($s2)
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    sh $v0, 0x16($s2)
.L801B0C54:
    lhu $v0, 0x2($s3)
    ori $v1, $zero, 0x32
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0C78
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0C78:
    lw $ra, 0x68($sp)
    lw $s7, 0x64($sp)
    lw $s6, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_ito 801B0CA8 StartItoOnTarget
# WHAT IT DOES: Starts the effect on one target.
# HOW: It goes from the part the caster throws from to the target's middle. When that is forward, the threads go round the other way.
# Entry: the target, the caster. Exit: two running tasks.
.section .text.StartItoOnTarget, "ax", @progbits
.globl StartItoOnTarget
StartItoOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunIto)
    addiu $a0, $a0, %lo(RunIto)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    addu $a0, $s0, $zero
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
    addu $s0, $s0, $v0
    lui $at, %hi(D_80151D13)
    addiu $at, $at, %lo(D_80151D13)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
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
    lh $v1, 0x8($s0)
    lh $v0, 0x10($s0)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B0D70
     sh $s1, 0x1C($s0)
    addiu $v0, $zero, -0x1
    lui $at, %hi(ito_winding_side)
    sh $v0, %lo(ito_winding_side)($at)
.L801B0D70:
    lui $a0, %hi(RunItoThreads)
    addiu $a0, $a0, %lo(RunItoThreads)
    jal StartEffectTask
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_ito 801B0D98 StartItoTargets
# WHAT IT DOES: Starts the effect: its packets, its textures, its sound, and one task for each target, four frames apart.
# HOW: All pieces of thread are free at first.
# Entry: the targets, one bit for each actor; the caster. Exit: the running tasks.
.section .text.StartItoTargets, "ax", @progbits
.globl StartItoTargets
StartItoTargets:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(ItoPacketBufferTask)
    addiu $a0, $a0, %lo(ItoPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    lui $a0, %hi(ito_textures_first)
    addiu $a0, $a0, %lo(ito_textures_first)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(ito_textures_second)
    addiu $a0, $a0, %lo(ito_textures_second)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    lui $a3, %hi(StartItoOnTarget)
    addiu $a3, $a3, %lo(StartItoOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x6A
    addu $a1, $s0, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    addu $a0, $zero, $zero
    sll $v1, $a0, 16
.L801B0E1C:
    sra $v1, $v1, 16
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(ito_thread_pieces)
    addiu $at, $at, %lo(ito_thread_pieces)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $v0, $a0, 0x1
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC8
    bne $v0, $zero, .L801B0E1C
     sll $v1, $a0, 16
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
