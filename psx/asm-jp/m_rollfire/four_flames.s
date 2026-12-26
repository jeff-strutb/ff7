# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_rollfire 801B0020 DrawFourFlamesBit
# WHAT IT DOES: Draws one flame and moves it on.
# HOW: A sine tells how much of its way the flame has gone; the height gets a part of its own that rises and falls. A flame that would be under the
#      ground shows at random up to 99 above it. Its ten pictures are spread over the time it lasts.
# Entry: the flame. Exit: the packet pointer moves on; the flame's place is free when its time is over.
.section .text.DrawFourFlamesBit, "ax", @progbits
.globl DrawFourFlamesBit
DrawFourFlamesBit:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    lh $v1, 0x1A($s1)
    lh $v0, 0x2($s1)
    nop
    mult $v1, $v0
    mflo $v0
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 3
    jal rsin
     subu $a0, $a0, $v0
    lh $v1, 0xE($s1)
    addu $s0, $v0, $zero
    mult $v1, $s0
    lhu $v1, 0x6($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lhu $v0, 0x14($s1)
    lui $a0, %hi(four_flames_place_work)
    lw $a0, %lo(four_flames_place_work)($a0)
    addu $v1, $v1, $v0
    sh $v1, 0x2($a0)
    sll $v1, $v1, 16
    blez $v1, .L801B00F0
     nop
    jal func_80042BE0
     nop
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    subu $v0, $zero, $v0
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $a0, %hi(four_flames_place_work)
    lw $a0, %lo(four_flames_place_work)($a0)
    subu $v0, $v0, $v1
    sh $v0, 0x2($a0)
.L801B00F0:
    lh $v0, 0xC($s1)
    nop
    mult $v0, $s0
    lui $a0, %hi(four_flames_place_work)
    lw $a0, %lo(four_flames_place_work)($a0)
    lhu $v0, 0x4($s1)
    mflo $v1
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lh $v0, 0x10($s1)
    nop
    mult $v0, $s0
    lhu $v1, 0x8($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x4($a0)
    lh $v1, 0x2($s1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lh $v1, 0x1E($s1)
    sll $v0, $v0, 1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0160
     nop
    break 7
.L801B0160:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0178
     lui $at, 0x8000
    bne $v0, $at, .L801B0178
     nop
    break 6
.L801B0178:
    mflo $v0
    ori $a1, $zero, 0x1800
    addiu $a2, $zero, -0x180
    lui $s0, %hi(D_801BCE34)
    addiu $s0, $s0, %lo(D_801BCE34)
    jal PlaceScaledBillboard
     sh $v0, 0x0($s0)
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(four_flames_packets)
    lw $a3, %lo(four_flames_packets)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(four_flames_packets)
    sw $v0, %lo(four_flames_packets)($at)
    bne $v1, $zero, .L801B0218
     nop
    lhu $v0, 0x2($s1)
    lh $v1, 0x1E($s1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B01F8
     addiu $v0, $zero, -0x1
    j .L801B0218
     sh $v0, 0x0($s1)
.L801B01F8:
    lhu $v0, 0x14($s1)
    lhu $a0, 0x16($s1)
    lhu $v1, 0x16($s1)
    lhu $a1, 0x18($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x14($s1)
    sh $v1, 0x16($s1)
.L801B0218:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_rollfire 801B0384 EmitFourFlames
# WHAT IT DOES: Starts new flames at the beginning of a stream.
# HOW: Each starts up to 50 beside the place and gets its own time, length of way, height and speed by chance. The length also goes up and down with
#      the frame.
# Entry: the place, the direction, the frame, how many. Exit: the flames.
.section .text.EmitFourFlames, "ax", @progbits
.globl EmitFourFlames
EmitFourFlames:
    addiu $sp, $sp, -0x40
    sw $s4, 0x28($sp)
    addu $s4, $a0, $zero
    sw $s5, 0x2C($sp)
    addu $s5, $a1, $zero
    sw $s7, 0x34($sp)
    addu $s7, $a3, $zero
    sw $s2, 0x20($sp)
    addu $s2, $zero, $zero
    sw $ra, 0x3C($sp)
    sw $fp, 0x38($sp)
    sw $s6, 0x30($sp)
    sw $s3, 0x24($sp)
    sw $s1, 0x1C($sp)
    blez $s7, .L801B05DC
     sw $s0, 0x18($sp)
    lui $s3, 0x51EB
    ori $s3, $s3, 0x851F
    sll $s6, $a2, 12
    sra $fp, $s6, 31
.L801B03D4:
    jal TakeFourFlamesBit
     nop
    jal func_80042BE0
     addu $s1, $v0, $zero
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0xA
    jal func_80042BE0
     sh $v0, 0x1E($s1)
    mult $v0, $s3
    lhu $a1, 0x0($s4)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x32
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s1)
    mult $v0, $s3
    lhu $a1, 0x2($s4)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x32
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s1)
    mult $v0, $s3
    lui $v1, 0x2AAA
    lhu $a1, 0x4($s4)
    mfhi $a0
    ori $v1, $v1, 0xAAAB
    addiu $a1, $a1, -0x32
    mult $s6, $v1
    sra $a0, $a0, 5
    sra $v1, $v0, 31
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    sh $a1, 0x8($s1)
    mfhi $a0
    jal rsin
     subu $a0, $a0, $fp
    jal func_80042BE0
     addu $s0, $v0, $zero
    addu $v1, $v0, $zero
    sll $s0, $s0, 10
    bgez $v0, .L801B050C
     sra $s0, $s0, 12
    addiu $v1, $v0, 0x3FF
.L801B050C:
    sra $v1, $v1, 10
    sll $v1, $v1, 10
    subu $v1, $v0, $v1
    addiu $v1, $v1, 0xE00
    lh $v0, 0x0($s5)
    addu $v1, $s0, $v1
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0xC($s1)
    lh $v0, 0x2($s5)
    nop
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0xE($s1)
    lh $v0, 0x4($s5)
    nop
    mult $v0, $v1
    sh $zero, 0x14($s1)
    ori $v0, $zero, 0x4B
    sh $v0, 0x16($s1)
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042BE0
     sh $v0, 0x10($s1)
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
    addiu $v0, $v0, 0x5
    subu $v0, $zero, $v0
    jal func_80042BE0
     sh $v0, 0x18($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B05BC
     addiu $s2, $s2, 0x1
    addiu $v0, $v1, 0x7F
.L801B05BC:
    sra $v0, $v0, 7
    sll $v0, $v0, 7
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x400
    sh $v0, 0x1A($s1)
    slt $v0, $s2, $s7
    bne $v0, $zero, .L801B03D4
     nop
.L801B05DC:
    lw $ra, 0x3C($sp)
    lw $fp, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_rollfire 801B0610 RunFourFlames
# WHAT IT DOES: Runs the four streams of flames frame by frame.
# HOW: Frame 0 empties the list of flames, starts the task that draws them and gives a sound. For 58 frames each stream gets two new flames; its
#      place and direction come from the attacker's body part. Frame 50 tells the battle of the hits. The sound stops and the task ends at 78.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.RunFourFlames, "ax", @progbits
.globl RunFourFlames
RunFourFlames:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B084C
     addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B0688
     nop
    jal ClearFourFlames
     nop
    lui $a0, %hi(UpdateFourFlames)
    addiu $a0, $a0, %lo(UpdateFourFlames)
    jal StartEffectTask
     nop
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B0688
     ori $a0, $zero, 0x20
    ori $a1, $zero, 0x40
    jal PlayEffectSound
     ori $a2, $zero, 0x88
.L801B0688:
    lhu $v0, 0x2($s1)
    nop
    sltiu $v0, $v0, 0x3A
    beq $v0, $zero, .L801B07D0
     nop
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $v1, %hi(four_flames_attacker)
    lw $v1, %lo(four_flames_attacker)($v1)
    lui $a2, %hi(four_flames_stream_work)
    lw $a2, %lo(four_flames_stream_work)($a2)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a1, $v0, 5
    subu $a1, $a1, $v0
    sll $a1, $a1, 3
    subu $a1, $a1, $v1
    sll $a1, $a1, 2
    lui $v0, %hi(D_80151EBC)
    addiu $v0, $v0, %lo(D_80151EBC)
    addu $a1, $a1, $v0
    jal MakeMatrixRelative
     addiu $a2, $a2, 0x20
    lui $a0, %hi(four_flames_stream_work)
    lw $a0, %lo(four_flames_stream_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x20
    lui $a0, %hi(four_flames_stream_work)
    lw $a0, %lo(four_flames_stream_work)($a0)
    addu $s0, $zero, $zero
    jal SetTransMatrix
     addiu $a0, $a0, 0x20
.L801B0708:
    lui $a0, %hi(four_flames_corners)
    addiu $a0, $a0, %lo(four_flames_corners)
    lui $a2, %hi(four_flames_stream_work)
    lw $a2, %lo(four_flames_stream_work)($a2)
    addu $a0, $s0, $a0
    addiu $a1, $a2, 0x10
    jal RotTrans
     addiu $a2, $a2, 0x40
    lui $v1, %hi(four_flames_stream_work)
    lw $v1, %lo(four_flames_stream_work)($v1)
    nop
    lhu $v0, 0x10($v1)
    lhu $a1, 0x14($v1)
    lhu $a2, 0x18($v1)
    addiu $a0, $v1, 0x8
    sh $v0, 0x0($v1)
    sh $a1, 0x2($v1)
    sh $a2, 0x4($v1)
    lui $at, %hi(four_flames_corners)
    addiu $at, $at, %lo(four_flames_corners)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    addiu $a1, $v1, 0x10
    sll $v0, $v0, 3
    sh $v0, 0x8($v1)
    lui $at, %hi(D_801BCE3E)
    addiu $at, $at, %lo(D_801BCE3E)
    addu $at, $at, $s0
    lhu $a2, 0x0($at)
    ori $v0, $zero, 0x960
    sh $v0, 0xC($v1)
    sll $a2, $a2, 3
    jal ApplyRotMatrix
     sh $a2, 0xA($v1)
    lui $a0, %hi(four_flames_stream_work)
    lw $a0, %lo(four_flames_stream_work)($a0)
    addiu $s0, $s0, 0x8
    lhu $v0, 0x10($a0)
    lhu $v1, 0x14($a0)
    lhu $a2, 0x18($a0)
    ori $a3, $zero, 0x2
    sh $v0, 0x8($a0)
    sh $v1, 0xA($a0)
    sh $a2, 0xC($a0)
    lh $a2, 0x2($s1)
    jal EmitFourFlames
     addiu $a1, $a0, 0x8
    slti $v0, $s0, 0x20
    bne $v0, $zero, .L801B0708
     nop
.L801B07D0:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x32
    bne $v1, $v0, .L801B081C
     ori $v0, $zero, 0x4E
    addu $s0, $zero, $zero
.L801B07E4:
    lui $v0, %hi(four_flames_targets)
    lw $v0, %lo(four_flames_targets)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B0808
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B0808:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B07E4
     ori $v0, $zero, 0x4E
    lh $v1, 0x2($s1)
.L801B081C:
    nop
    bne $v1, $v0, .L801B083C
     ori $a0, $zero, 0x20
    ori $a1, $zero, 0x40
    jal PlayEffectSound
     addu $a2, $zero, $zero
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B083C:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B084C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
