# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hanmmer 801B0074 DrawMagicHammer
# WHAT IT DOES: Draws the hammer above a target, swings it down and shows the hit.
# HOW: The hammer stands at the side of the target, a quarter turn from the way the target looks. It grows for 8 frames, swings by a quarter
#      turn in frames 10 to 13, shows the hit at 16 and ends at 26. The request for its model is made in the fast RAM.
# Entry: nothing; the running task holds the hammer. Exit: the packet pointer moves on.
.section .text.DrawMagicHammer, "ax", @progbits
.globl DrawMagicHammer
DrawMagicHammer:
    addiu $sp, $sp, -0x88
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s1, 0x7C($sp)
    addiu $s1, $sp, 0x28
    sw $ra, 0x84($sp)
    sw $s2, 0x80($sp)
    sw $s0, 0x78($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sll $v1, $v1, 5
    addu $s2, $v1, $v0
    lhu $v0, 0xC($s2)
    addu $a1, $s1, $zero
    jal RotMatrix
     sh $v0, 0x14($sp)
    addiu $a0, $sp, 0x18
    lhu $v0, 0x16($s2)
    addiu $s0, $sp, 0x48
    sh $zero, 0x22($sp)
    sh $zero, 0x24($sp)
    sh $zero, 0x18($sp)
    sh $v0, 0x20($sp)
    lhu $v0, 0x10($s2)
    addu $a1, $s0, $zero
    sh $zero, 0x1C($sp)
    addiu $v0, $v0, 0x400
    jal RotMatrix
     sh $v0, 0x1A($sp)
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    jal MulMatrix0
     addu $a2, $s1, $zero
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x20
    jal ApplyMatrix
     addiu $a2, $sp, 0x3C
    lh $v0, 0x4($s2)
    lw $v1, 0x3C($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x3C($sp)
    lh $v0, 0x6($s2)
    lh $v1, 0x18($s2)
    lw $a0, 0x40($sp)
    subu $v0, $v0, $v1
    addu $v0, $v0, $a0
    sw $v0, 0x40($sp)
    lh $v0, 0x8($s2)
    lw $v1, 0x44($sp)
    addiu $a1, $sp, 0x68
    addu $v0, $v0, $v1
    sw $v0, 0x44($sp)
    lh $v0, 0x12($s2)
    addu $a0, $s1, $zero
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
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(magic_hammer_packet_pointer)
    lw $a3, %lo(magic_hammer_packet_pointer)($a3)
    lui $v0, %hi(magic_hammer_model)
    addiu $v0, $v0, %lo(magic_hammer_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x80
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
    lh $v1, 0x2($s2)
    lui $at, %hi(magic_hammer_packet_pointer)
    sw $v0, %lo(magic_hammer_packet_pointer)($at)
    slti $v1, $v1, 0x1A
    bne $v1, $zero, .L801B0208
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0208:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B029C
     ori $v0, $zero, 0x10
    lh $v1, 0x2($s2)
    nop
    bne $v1, $v0, .L801B0238
     nop
    lh $a0, 0x1A($s2)
    jal ShowTargetHit
     nop
.L801B0238:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0xA
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L801B0264
     nop
    lhu $v0, 0xC($s2)
    lhu $v1, 0xE($s2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0xC($s2)
.L801B0264:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L801B028C
     nop
    lhu $v0, 0x12($s2)
    lhu $v1, 0x14($s2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x12($s2)
.L801B028C:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B029C:
    lw $ra, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine m_hanmmer 801B02B8 DrawMagicHammerDust
# WHAT IT DOES: Draws one cloud of dust of Magic Hammer and moves it.
# HOW: Goes through eight pictures that stand side by side in the texture, one a frame.
# Entry: nothing; the running task holds the cloud. Exit: the packet pointer moves on.
.section .text.DrawMagicHammerDust, "ax", @progbits
.globl DrawMagicHammerDust
DrawMagicHammerDust:
    addiu $sp, $sp, -0x20
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    lui $s0, %hi(D_801B1BE4)
    addiu $s0, $s0, %lo(D_801B1BE4)
    sll $v0, $v0, 5
    sb $v0, 0x0($s0)
    lh $a1, 0x12($s1)
    jal PlaceScaledBillboard
     addiu $a0, $s1, 0x4
    addiu $a0, $s0, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(magic_hammer_packet_pointer)
    lw $a3, %lo(magic_hammer_packet_pointer)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(magic_hammer_packet_pointer)
    sw $v0, %lo(magic_hammer_packet_pointer)($at)
    slti $v1, $v1, 0x7
    bne $v1, $zero, .L801B0340
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0340:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0380
     nop
    lhu $a0, 0x2($s1)
    lhu $v0, 0x4($s1)
    lhu $a1, 0x16($s1)
    lhu $v1, 0x8($s1)
    lhu $a2, 0x18($s1)
    addiu $a0, $a0, 0x1
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0x4($s1)
    sh $v1, 0x8($s1)
    sh $a0, 0x2($s1)
.L801B0380:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_hanmmer 801B0398 StartMagicHammerDust
# WHAT IT DOES: Throws up dust around a target when the hammer hits.
# HOW: Frames 14 to 17 each start nine clouds in random level directions, on a ring around the target, that drift outwards. The task ends at
#      frame 26.
# Entry: nothing; the running task holds the ring, the size and the speed. Exit: nothing.
.section .text.StartMagicHammerDust, "ax", @progbits
.globl StartMagicHammerDust
StartMagicHammerDust:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B05C0
     addu $s0, $v0, $v1
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, -0xE
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L801B0598
     nop
    addu $s2, $zero, $zero
    lui $s3, 0x1B4E
    ori $s3, $s3, 0x81B5
.L801B03F8:
    lui $a0, %hi(DrawMagicHammerDust)
    addiu $a0, $a0, %lo(DrawMagicHammerDust)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s1, $v0, $v1
    mult $v0, $s3
    sra $a0, $v0, 31
    sw $zero, 0x14($sp)
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x258
    jal func_80042BE0
     sw $v0, 0x10($sp)
    mult $v0, $s3
    addiu $a0, $sp, 0x10
    sra $a1, $v0, 31
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $a1
    sll $a1, $v1, 2
    addu $a1, $a1, $v1
    sll $v1, $a1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x258
    addu $a1, $a0, $zero
    jal func_80039EC4
     sw $v0, 0x18($sp)
    jal func_80042BE0
     nop
    lh $a1, 0xE($s0)
    nop
    sll $v1, $a1, 1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B04BC
     nop
    break 7
.L801B04BC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B04D4
     lui $at, 0x8000
    bne $v0, $at, .L801B04D4
     nop
    break 6
.L801B04D4:
    mfhi $v1
    lh $a0, 0xC($s0)
    nop
    subu $a0, $a0, $a1
    lw $v0, 0x10($sp)
    addu $a0, $a0, $v1
    mult $a0, $v0
    lhu $v1, 0x4($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s0)
    nop
    sh $v0, 0x6($s1)
    lw $v0, 0x18($sp)
    nop
    mult $a0, $v0
    lhu $v1, 0x8($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x8($s1)
    lhu $v0, 0x12($s0)
    jal func_80042BE0
     sh $v0, 0x12($s1)
    lh $a0, 0x14($s0)
    bgez $v0, .L801B054C
     addu $v1, $v0, $zero
    addiu $v1, $v0, 0x1F
.L801B054C:
    sra $v1, $v1, 5
    sll $v1, $v1, 5
    subu $v1, $v0, $v1
    lw $v0, 0x10($sp)
    addu $v1, $a0, $v1
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x16($s1)
    lw $v0, 0x18($sp)
    nop
    mult $v1, $v0
    addiu $s2, $s2, 0x1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x18($s1)
    slti $v0, $s2, 0x9
    bne $v0, $zero, .L801B03F8
     nop
.L801B0598:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x1A
    bne $v0, $zero, .L801B05B0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B05B0:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B05C0:
    lw $ra, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_hanmmer 801B05E0 StartMagicHammerOnTarget
# WHAT IT DOES: Starts the hammer and the dust for one target of Magic Hammer and plays the sound.
# HOW: The size, the distance to the side and the height come from the radius of the target, at most 1900 for the hammer and 1266 for the dust.
# Entry: the target. Exit: nothing.
.section .text.StartMagicHammerOnTarget, "ax", @progbits
.globl StartMagicHammerOnTarget
StartMagicHammerOnTarget:
    addiu $sp, $sp, -0x30
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    lui $a0, %hi(DrawMagicHammer)
    addiu $a0, $a0, %lo(DrawMagicHammer)
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s1, 0x14($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    addu $a0, $s2, $zero
    sll $a1, $s2, 1
    addu $a1, $a1, $s2
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $s2
    sll $s3, $v1, 2
    sll $v0, $v0, 5
    lui $s5, %hi(effect_tasks)
    addiu $s5, $s5, %lo(effect_tasks)
    addu $s1, $v0, $s5
    addiu $s4, $s1, 0x4
    lui $at, %hi(D_80151D15)
    addiu $at, $at, %lo(D_80151D15)
    addu $at, $at, $s3
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s4, $zero
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $s3
    lh $v0, 0x0($at)
    nop
    addiu $s0, $v0, 0x120
    slti $v0, $s0, 0x76D
    bne $v0, $zero, .L801B0684
     lui $t0, 0x91A2
    ori $s0, $zero, 0x76C
.L801B0684:
    lui $v0, 0x576
    ori $v0, $v0, 0x19F1
    sll $a3, $s0, 12
    mult $a3, $v0
    lui $v0, 0x64D3
    ori $v0, $v0, 0x19FF
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $v1, $v1, 4
    subu $v1, $v1, $s0
    sll $v1, $v1, 3
    mfhi $a2
    subu $v1, $v1, $s0
    sll $v1, $v1, 1
    mult $v1, $v0
    ori $t0, $t0, 0xB3C5
    lui $a0, %hi(StartMagicHammerDust)
    addiu $a0, $a0, %lo(StartMagicHammerDust)
    sra $a3, $a3, 31
    sh $zero, 0xC($s1)
    mfhi $a1
    addiu $v0, $zero, -0x100
    sra $a2, $a2, 7
    mult $v1, $t0
    sh $v0, 0xE($s1)
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $s3
    lhu $v0, 0x0($at)
    subu $a2, $a2, $a3
    sh $a2, 0x14($s1)
    sra $a2, $v1, 31
    sh $zero, 0x12($s1)
    sh $s2, 0x1A($s1)
    sh $v0, 0x10($s1)
    sra $a1, $a1, 8
    subu $a1, $a1, $a2
    sh $a1, 0x16($s1)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 9
    subu $v0, $v0, $a2
    jal StartEffectTask
     sh $v0, 0x18($s1)
    sll $v0, $v0, 5
    addu $t0, $v0, $s5
    slti $v0, $s0, 0x4F3
    bne $v0, $zero, .L801B074C
     lui $v0, 0x5D9F
    ori $s0, $zero, 0x4F2
.L801B074C:
    ori $v0, $v0, 0x7391
    sll $a2, $s0, 12
    mult $a2, $v0
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($t0)
    swr $v0, 0x4($t0)
    swl $v1, 0xB($t0)
    swr $v1, 0x8($t0)
    lui $v0, 0x2AAA
    ori $v0, $v0, 0xAAAB
    addu $a0, $s4, $zero
    mfhi $a1
    sra $a3, $s0, 31
    sra $a2, $a2, 31
    mult $s0, $v0
    subu $v0, $s0, $a3
    sra $v0, $v0, 1
    sh $v0, 0xC($t0)
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    sra $a1, $a1, 7
    subu $a1, $a1, $a2
    sh $v1, 0xE($t0)
    sh $a1, 0x12($t0)
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $a3
    jal GetSoundPan
     sh $v0, 0x14($t0)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0xA4
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_hanmmer 801B0810 BeginMagicHammer
# WHAT IT DOES: Starts a hammer for each target of Magic Hammer.
# HOW: The first task changes the packet buffer each frame. The targets follow each other by five frames.
# Entry: the mask of the targets, the attacker. Exit: the task of the packet buffer.
.section .text.BeginMagicHammer, "ax", @progbits
.globl BeginMagicHammer
BeginMagicHammer:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(MagicHammerPacketBufferTask)
    addiu $a0, $a0, %lo(MagicHammerPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartMagicHammerOnTarget)
    addiu $a3, $a3, %lo(StartMagicHammerOnTarget)
    lui $at, %hi(magic_hammer_packet_task)
    sw $v0, %lo(magic_hammer_packet_task)($at)
    jal ForEachTarget
     ori $a2, $zero, 0x5
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
