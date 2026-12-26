# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_dia2 801B0F9C DrawDiamondSilenceSign
# WHAT IT DOES: Draws the sign and moves it on.
# HOW: It stands in front of the target, on the side the target looks to. It grows for 8 frames with an eighth of a turn in each, and from frame
#      12 on goes back to the target and to the far colour. The target is hit in 20; the task ends in 28.
# Entry: nothing; the running task holds the place, roll (stepX), side (stepY), distance (stepZ), size (valueC) and target (valueD). Exit: the
#        packet pointer moves on.
.section .text.DrawDiamondSilenceSign, "ax", @progbits
.globl DrawDiamondSilenceSign
DrawDiamondSilenceSign:
    addiu $sp, $sp, -0x88
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $a0, $sp, 0x10
    sw $ra, 0x84($sp)
    sw $s2, 0x80($sp)
    sw $s1, 0x7C($sp)
    sw $s0, 0x78($sp)
    sh $zero, 0x10($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lhu $v0, 0xE($s2)
    addiu $s1, $sp, 0x28
    sh $v0, 0x12($sp)
    lhu $v0, 0xC($s2)
    addu $a1, $s1, $zero
    jal RotMatrix
     sh $v0, 0x14($sp)
    addiu $a0, $sp, 0x18
    addiu $s0, $sp, 0x48
    sh $zero, 0x18($sp)
    lhu $v0, 0xE($s2)
    addu $a1, $s0, $zero
    sh $zero, 0x1C($sp)
    jal RotMatrix
     sh $v0, 0x1A($sp)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x20
    sh $zero, 0x20($sp)
    sh $zero, 0x22($sp)
    lhu $v0, 0x10($s2)
    addiu $a2, $sp, 0x3C
    subu $v0, $zero, $v0
    jal ApplyMatrix
     sh $v0, 0x24($sp)
    lh $v0, 0x4($s2)
    lw $v1, 0x3C($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x3C($sp)
    lh $v0, 0x6($s2)
    lw $v1, 0x40($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x40($sp)
    lh $v0, 0x8($s2)
    lw $v1, 0x44($sp)
    addu $a0, $s1, $zero
    addu $v0, $v0, $v1
    sw $v0, 0x44($sp)
    lh $v0, 0x14($s2)
    addiu $a1, $sp, 0x68
    sw $v0, 0x70($sp)
    sw $v0, 0x6C($sp)
    jal ScaleMatrix
     sw $v0, 0x68($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s1, $zero
    jal CompMatrix
     addu $a2, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $v0, %hi(diamond_silence_model)
    addiu $v0, $v0, %lo(diamond_silence_model)
    ori $v1, $zero, 0x80
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800004)
    sw $zero, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $v1, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0xC
    bne $v0, $zero, .L801B1124
     lui $a0, 0x1F80
    ori $v0, $zero, 0x8
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lh $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0xC
    sll $v0, $v0, 3
    subu $v0, $v1, $v0
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B1124:
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(diamond_silence_packet_pointer)
    lw $a3, %lo(diamond_silence_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s2)
    lui $at, %hi(diamond_silence_packet_pointer)
    sw $v0, %lo(diamond_silence_packet_pointer)($at)
    slti $v1, $v1, 0x1C
    bne $v1, $zero, .L801B115C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B115C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B11EC
     ori $v0, $zero, 0x14
    lh $v1, 0x2($s2)
    nop
    bne $v1, $v0, .L801B1198
     slti $v0, $v1, 0x8
    lh $a0, 0x18($s2)
    jal ShowTargetHit
     nop
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0x8
.L801B1198:
    beq $v0, $zero, .L801B11C0
     slti $v0, $v1, 0xC
    lhu $v0, 0xC($s2)
    lhu $v1, 0x14($s2)
    lhu $a0, 0x16($s2)
    addiu $v0, $v0, 0x200
    addu $v1, $v1, $a0
    sh $v0, 0xC($s2)
    j .L801B11DC
     sh $v1, 0x14($s2)
.L801B11C0:
    bne $v0, $zero, .L801B11DC
     nop
    lhu $v0, 0x10($s2)
    lhu $v1, 0x12($s2)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x10($s2)
.L801B11DC:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B11EC:
    lw $ra, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine m_dia2 801B1208 StartDiamondSilenceSign
# WHAT IT DOES: Starts the sign in front of one target.
# HOW: Its distance is 224 more than the target's body reaches, 1900 at most; it comes back a sixteenth of that a frame. Its size grows with the
#      distance, up to 1266.
# Entry: the target, the attacker (not used). Exit: the task runs.
.section .text.StartDiamondSilenceSign, "ax", @progbits
.globl StartDiamondSilenceSign
StartDiamondSilenceSign:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    lui $a0, %hi(DrawDiamondSilenceSign)
    addiu $a0, $a0, %lo(DrawDiamondSilenceSign)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    addu $a0, $s2, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    sll $v0, $s2, 1
    addu $v0, $v0, $s2
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $s2
    sll $s0, $s0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    sh $zero, 0xC($s1)
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0xE($s1)
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    addiu $v1, $v0, 0xE0
    slti $v0, $v1, 0x76D
    bne $v0, $zero, .L801B12B8
     nop
    ori $v1, $zero, 0x76C
.L801B12B8:
    sh $v1, 0x10($s1)
    bgez $v1, .L801B12C8
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0xF
.L801B12C8:
    sra $v0, $v0, 4
    sh $v0, 0x12($s1)
    slti $v0, $v1, 0x4F3
    bne $v0, $zero, .L801B12E0
     sh $zero, 0x14($s1)
    ori $v1, $zero, 0x4F2
.L801B12E0:
    lui $v0, 0x1062
    ori $v0, $v0, 0x4DD3
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    sh $s2, 0x18($s1)
    mfhi $v0
    sra $v0, $v0, 7
    subu $v0, $v0, $v1
    sh $v0, 0x16($s1)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_dia2 801B1324 PlayDiamondSilenceSign
# WHAT IT DOES: Starts the sign and its sound.
# HOW: The sound comes from the middle of all targets.
# Entry: the target, the attacker. Exit: the task runs.
.section .text.PlayDiamondSilenceSign, "ax", @progbits
.globl PlayDiamondSilenceSign
PlayDiamondSilenceSign:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartDiamondSilenceSign
     nop
    lui $a0, %hi(diamond_silence_targets)
    lw $a0, %lo(diamond_silence_targets)($a0)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x54
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
