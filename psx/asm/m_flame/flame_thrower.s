# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_flame 801B0000 StartPlainFlameThrower
# WHAT IT DOES: Starts a plain stream of fire from the attacker, with its sound.
# HOW: Sets the kind of the flames and starts the common part.
# Entry: the targets as bits, the attacker. Exit: the kind of the flames.
.section .text.StartPlainFlameThrower, "ax", @progbits
.globl StartPlainFlameThrower
StartPlainFlameThrower:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    sw $ra, 0x14($sp)
    lui $at, %hi(flame_thrower_kind)
    sw $zero, %lo(flame_thrower_kind)($at)
    jal StartFlameStreams
     addu $s0, $a0, $zero
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1DE
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_flame 801B0048 StartSecondFlameThrower
# WHAT IT DOES: Starts a stream of fire in the second colours, with its sound.
# HOW: As the plain one, but the targets are those of the battle's running action and not the ones given.
# Entry: the targets as bits, which are not used; the attacker. Exit: the kind of the flames.
.section .text.StartSecondFlameThrower, "ax", @progbits
.globl StartSecondFlameThrower
StartSecondFlameThrower:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    ori $v0, $zero, 0x1
    sw $ra, 0x10($sp)
    lui $at, %hi(flame_thrower_kind)
    sw $v0, %lo(flame_thrower_kind)($at)
    jal StartFlameStreams
     nop
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1FA
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_flame 801B009C StartSecondFlameThrowerOtherPart
# WHAT IT DOES: Starts a stream of fire in the second colours from another body part, with its sound.
# HOW: The targets are those of the battle's running action and not the ones given.
# Entry: the targets as bits, which are not used; the attacker. Exit: the kind of the flames.
.section .text.StartSecondFlameThrowerOtherPart, "ax", @progbits
.globl StartSecondFlameThrowerOtherPart
StartSecondFlameThrowerOtherPart:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    ori $v0, $zero, 0x1
    sw $ra, 0x10($sp)
    lui $at, %hi(flame_thrower_kind)
    sw $v0, %lo(flame_thrower_kind)($at)
    jal StartFlameStreamsOtherPart
     nop
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1FA
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_flame 801B00F0 StartPlainTwinFlames
# WHAT IT DOES: Starts two plain streams of fire from two body parts, with their sound.
# HOW: Sets the kind of the flames and starts the common part.
# Entry: the targets as bits, the attacker. Exit: the kind of the flames.
.section .text.StartPlainTwinFlames, "ax", @progbits
.globl StartPlainTwinFlames
StartPlainTwinFlames:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    sw $ra, 0x14($sp)
    lui $at, %hi(flame_thrower_kind)
    sw $zero, %lo(flame_thrower_kind)($at)
    jal StartTwinFlames
     addu $s0, $a0, $zero
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1DE
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_flame 801B0164 StartMixedTwinFlames
# WHAT IT DOES: Starts two streams of fire in both colours from two body parts, with the sounds of both.
# HOW: Sets the kind of the flames and starts the common part.
# Entry: the targets as bits, the attacker. Exit: the kind of the flames.
.section .text.StartMixedTwinFlames, "ax", @progbits
.globl StartMixedTwinFlames
StartMixedTwinFlames:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    ori $v0, $zero, 0x2
    sw $ra, 0x14($sp)
    lui $at, %hi(flame_thrower_kind)
    sw $v0, %lo(flame_thrower_kind)($at)
    jal StartTwinFlames
     addu $s0, $a0, $zero
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x21
    addu $a1, $v0, $zero
    ori $a2, $zero, 0x1DE
    jal PlayEffectSound
     ori $a3, $zero, 0x1FA
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_flame 801B01B4 StartPlainBoneFlames
# WHAT IT DOES: Starts two plain streams of fire from two points of one body part, with their sound.
# HOW: Sets the kind of the flames and starts the common part.
# Entry: the targets as bits, the attacker. Exit: the kind of the flames.
.section .text.StartPlainBoneFlames, "ax", @progbits
.globl StartPlainBoneFlames
StartPlainBoneFlames:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    sw $ra, 0x14($sp)
    lui $at, %hi(flame_thrower_kind)
    sw $zero, %lo(flame_thrower_kind)($at)
    jal StartBoneFlames
     addu $s0, $a0, $zero
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1DE
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_flame 801B01FC DrawFlameThrowerBit
# WHAT IT DOES: Draws one bit of fire and moves it on.
# HOW: It goes along its way by a sine, so it slows down and turns back a little. Its height gets a part of its own that grows and shrinks. The ten
#      pictures of the sprite are spread over its life.
# Entry: the bit. Exit: the bit is free when its life is over; the packet pointer moves on.
.section .text.DrawFlameThrowerBit, "ax", @progbits
.globl DrawFlameThrowerBit
DrawFlameThrowerBit:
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
    lh $v1, 0xC($s1)
    nop
    mult $v1, $v0
    lui $a0, %hi(flame_bit_place)
    lw $a0, %lo(flame_bit_place)($a0)
    lhu $v1, 0x4($s1)
    mflo $a1
    sra $a1, $a1, 12
    addu $v1, $v1, $a1
    sh $v1, 0x0($a0)
    lh $v1, 0xE($s1)
    nop
    mult $v1, $v0
    lhu $a2, 0x14($s1)
    lhu $v1, 0x6($s1)
    mflo $a1
    sra $a1, $a1, 12
    addu $v1, $v1, $a1
    addu $v1, $v1, $a2
    sh $v1, 0x2($a0)
    lh $v1, 0x10($s1)
    nop
    mult $v1, $v0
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
    bne $v1, $zero, .L801B02DC
     nop
    break 7
.L801B02DC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B02F4
     lui $at, 0x8000
    bne $v0, $at, .L801B02F4
     nop
    break 6
.L801B02F4:
    mflo $v0
    lui $s0, %hi(D_801BD844)
    addiu $s0, $s0, %lo(D_801BD844)
    ori $a1, $zero, 0x1800
    ori $v0, $v0, 0x8000
    sh $v0, 0x0($s0)
    lhu $v0, 0x1C($s1)
    nop
    lui $at, %hi(D_801BD846)
    sh $v0, %lo(D_801BD846)($at)
    jal PlaceScaledBillboard
     addiu $a2, $zero, -0x180
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(flame_thrower_packet_pointer)
    lw $a3, %lo(flame_thrower_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(flame_thrower_packet_pointer)
    sw $v0, %lo(flame_thrower_packet_pointer)($at)
    bne $v1, $zero, .L801B03A8
     nop
    lhu $v0, 0x2($s1)
    lh $v1, 0x1E($s1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0388
     addiu $v0, $zero, -0x1
    j .L801B03A8
     sh $v0, 0x0($s1)
.L801B0388:
    lhu $v0, 0x14($s1)
    lhu $a0, 0x16($s1)
    lhu $v1, 0x16($s1)
    lhu $a1, 0x18($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x14($s1)
    sh $v1, 0x16($s1)
.L801B03A8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_flame 801B03C0 UpdateFlameThrower
# WHAT IT DOES: Draws all the bits of fire in each frame.
# HOW: Goes through the list. The task ends when no bit is left and fewer than three effects' tasks are.
# Entry: nothing. Exit: nothing.
.section .text.UpdateFlameThrower, "ax", @progbits
.globl UpdateFlameThrower
UpdateFlameThrower:
    addiu $sp, $sp, -0x28
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s4, 0x20($sp)
    addiu $s4, $zero, -0x1
    sw $s1, 0x14($sp)
    lui $s1, %hi(flame_thrower_bits)
    addiu $s1, $s1, %lo(flame_thrower_bits)
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s3, 0x1C($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
.L801B0408:
    lui $at, %hi(flame_thrower_bits)
    addiu $at, $at, %lo(flame_thrower_bits)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    beq $v0, $s4, .L801B0430
     addiu $s0, $s0, 0x20
    jal DrawFlameThrowerBit
     addu $a0, $s1, $zero
    addiu $s2, $s2, 0x1
.L801B0430:
    slti $v0, $s0, 0x1900
    bne $v0, $zero, .L801B0408
     addiu $s1, $s1, 0x20
    bne $s2, $zero, .L801B0460
     nop
    lui $v0, %hi(effect_task_count)
    lh $v0, %lo(effect_task_count)($v0)
    nop
    slti $v0, $v0, 0x3
    beq $v0, $zero, .L801B0460
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0460:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_flame 801B0484 ClearFlameThrower
# WHAT IT DOES: Makes all bits of fire free.
# HOW: Sets the state of each to -1.
# Entry: nothing. Exit: the list is empty.
.section .text.ClearFlameThrower, "ax", @progbits
.globl ClearFlameThrower
ClearFlameThrower:
    addiu $v1, $zero, -0x1
    ori $v0, $zero, 0x18E0
.L801B048C:
    lui $at, %hi(flame_thrower_bits)
    addiu $at, $at, %lo(flame_thrower_bits)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    addiu $v0, $v0, -0x20
    bgez $v0, .L801B048C
     nop
    jr $ra
     nop

# @routine m_flame 801B04B0 TakeFlameThrowerBit
# WHAT IT DOES: Takes a free bit of fire.
# HOW: The first one in the list whose state is -1.
# Entry: nothing. Exit: the bit, or 0 when all are in use.
.section .text.TakeFlameThrowerBit, "ax", @progbits
.globl TakeFlameThrowerBit
TakeFlameThrowerBit:
    addiu $a3, $zero, -0x1
    lui $a0, %hi(flame_thrower_bits)
    addiu $a0, $a0, %lo(flame_thrower_bits)
    addu $v1, $a0, $zero
    addu $a1, $zero, $zero
    addiu $a2, $v1, 0x1900
.L801B04C8:
    lh $v0, 0x0($v1)
    nop
    bne $v0, $a3, .L801B04F4
     addu $v0, $a0, $zero
    sh $zero, 0x0($v1)
    lui $at, %hi(D_801DD876)
    addiu $at, $at, %lo(D_801DD876)
    addu $at, $at, $a1
    sh $zero, 0x0($at)
    j .L801B050C
     nop
.L801B04F4:
    addiu $a0, $a0, 0x20
    addiu $v1, $v1, 0x20
    slt $v0, $v1, $a2
    bne $v0, $zero, .L801B04C8
     addiu $a1, $a1, 0x20
    addu $v0, $zero, $zero
.L801B050C:
    jr $ra
     nop

# @routine m_flame 801B0514 EmitFlameThrower
# WHAT IT DOES: Adds bits of fire to a stream.
# HOW: Each begins up to 100 to a side of the place. How far it flies along the way is random and swings with the frame. Its life is 10 to 24 frames,
#      and it goes down first and then up. Mixed flames change their colours with every call. It does not ask whether a free bit was found.
# Entry: the place, the way, the frame of the stream, how many bits. Exit: the bits are in the list.
.section .text.EmitFlameThrower, "ax", @progbits
.globl EmitFlameThrower
EmitFlameThrower:
    addiu $sp, $sp, -0x50
    sw $s4, 0x38($sp)
    addu $s4, $a0, $zero
    sw $s5, 0x3C($sp)
    addu $s5, $a1, $zero
    sw $s2, 0x30($sp)
    addu $s2, $zero, $zero
    sw $ra, 0x4C($sp)
    sw $fp, 0x48($sp)
    sw $s7, 0x44($sp)
    sw $s6, 0x40($sp)
    sw $s3, 0x34($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    blez $a3, .L801B07E0
     sw $a3, 0x10($sp)
    lui $s7, 0x8888
    ori $s7, $s7, 0x8889
    lui $s3, 0x51EB
    ori $s3, $s3, 0x851F
    lui $s6, 0x2AAA
    ori $s6, $s6, 0xAAAB
    sll $fp, $a2, 12
    sra $t0, $fp, 31
    sw $t0, 0x18($sp)
.L801B0578:
    jal TakeFlameThrowerBit
     nop
    jal func_80042DA8
     addu $s1, $v0, $zero
    mult $v0, $s7
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0xA
    jal func_80042DA8
     sh $v0, 0x1E($s1)
    mult $v0, $s3
    lhu $a1, 0x0($s4)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x64
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x4($s1)
    mult $v0, $s3
    lhu $a1, 0x2($s4)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x64
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x6($s1)
    mult $v0, $s3
    lhu $a1, 0x4($s4)
    mfhi $a0
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x64
    mult $fp, $s6
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    sh $a1, 0x8($s1)
    lw $t0, 0x18($sp)
    mfhi $a0
    jal rsin
     subu $a0, $a0, $t0
    jal func_80042DA8
     addu $s0, $v0, $zero
    addu $v1, $v0, $zero
    sll $s0, $s0, 10
    bgez $v0, .L801B06A4
     sra $s0, $s0, 12
    addiu $v1, $v0, 0x3FF
.L801B06A4:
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
    jal func_80042DA8
     sh $v0, 0x10($s1)
    mult $v0, $s7
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x5
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0x18($s1)
    mult $v0, $s6
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 7
    subu $v0, $v0, $v1
    lui $v1, %hi(flame_thrower_kind)
    lw $v1, %lo(flame_thrower_kind)($v1)
    addiu $v0, $v0, 0x440
    sh $v0, 0x1A($s1)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801B07B4
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801B0798
     nop
    beq $v1, $zero, .L801B07AC
     nop
    j .L801B07CC
     nop
.L801B0798:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801B07BC
     nop
    j .L801B07CC
     nop
.L801B07AC:
    j .L801B07CC
     sh $zero, 0x1C($s1)
.L801B07B4:
    j .L801B07C4
     ori $v0, $zero, 0x40
.L801B07BC:
    lui $v0, %hi(mixed_flame_palette)
    lhu $v0, %lo(mixed_flame_palette)($v0)
.L801B07C4:
    nop
    sh $v0, 0x1C($s1)
.L801B07CC:
    lw $t0, 0x10($sp)
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $t0
    bne $v0, $zero, .L801B0578
     nop
.L801B07E0:
    lui $v0, %hi(mixed_flame_palette)
    lw $v0, %lo(mixed_flame_palette)($v0)
    nop
    xori $v0, $v0, 0x40
    lui $at, %hi(mixed_flame_palette)
    sw $v0, %lo(mixed_flame_palette)($at)
    lw $ra, 0x4C($sp)
    lw $fp, 0x48($sp)
    lw $s7, 0x44($sp)
    lw $s6, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_flame 801B082C RunFlameThrower
# WHAT IT DOES: Runs one stream of fire on one target.
# HOW: Empties the list in the first frame, adds four bits in each of 18 frames, and tells the battle of the hit in frame 30.
# Entry: nothing; the running task has the target, the place and the way. Exit: nothing.
.section .text.RunFlameThrower, "ax", @progbits
.globl RunFlameThrower
RunFlameThrower:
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
    bne $a0, $zero, .L801B08F0
     addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B0888
     nop
    jal ClearFlameThrower
     nop
    lui $a0, %hi(UpdateFlameThrower)
    addiu $a0, $a0, %lo(UpdateFlameThrower)
    jal StartEffectTask
     nop
.L801B0888:
    lhu $a2, 0x2($s0)
    nop
    sltiu $v0, $a2, 0x12
    beq $v0, $zero, .L801B08B0
     addiu $a0, $s0, 0x4
    sll $a2, $a2, 16
    addiu $a1, $s0, 0xC
    sra $a2, $a2, 16
    jal EmitFlameThrower
     ori $a3, $zero, 0x4
.L801B08B0:
    lh $s1, 0x2($s0)
    ori $v0, $zero, 0x1E
    bne $s1, $v0, .L801B08E0
     nop
    lh $a0, 0x0($s0)
    jal ShowTargetHit
     nop
    lh $v0, 0x2($s0)
    nop
    bne $v0, $s1, .L801B08E0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B08E0:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B08F0:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_flame 801B0908 RunTwinFlames
# WHAT IT DOES: Runs two streams of fire from two body parts of the attacker.
# HOW: The way is turned to one side for the first stream and as far to the other for the second. The angle changes in each frame, so that they
#      cross. Each adds four bits in each of 18 frames; all targets are told of the hit in frame 30.
# Entry: nothing; the running task has the attacker, the way, the angle and its step. Exit: nothing.
.section .text.RunTwinFlames, "ax", @progbits
.globl RunTwinFlames
RunTwinFlames:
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
    bne $a0, $zero, .L801B0B20
     addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B0964
     nop
    jal ClearFlameThrower
     nop
    lui $a0, %hi(UpdateFlameThrower)
    addiu $a0, $a0, %lo(UpdateFlameThrower)
    jal StartEffectTask
     nop
.L801B0964:
    lhu $v0, 0x2($s1)
    nop
    sltiu $v0, $v0, 0x12
    beq $v0, $zero, .L801B0AB4
     nop
    lui $a0, %hi(twin_flames_work)
    lw $a0, %lo(twin_flames_work)($a0)
    nop
    sh $zero, 0x0($a0)
    lhu $v0, 0x14($s1)
    addiu $a1, $a0, 0x10
    sh $zero, 0x4($a0)
    jal RotMatrixYXZ
     sh $v0, 0x2($a0)
    addiu $s0, $s1, 0xC
    lui $a2, %hi(twin_flames_work)
    lw $a2, %lo(twin_flames_work)($a2)
    addu $a1, $s0, $zero
    jal ApplyMatrixSV
     addiu $a0, $a2, 0x10
    lh $a0, 0x0($s1)
    lui $a2, %hi(twin_flames_work)
    lw $a2, %lo(twin_flames_work)($a2)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151917)
    addiu $at, $at, %lo(D_80151917)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $a2, 0x8
    ori $a3, $zero, 0x4
    lui $a1, %hi(twin_flames_work)
    lw $a1, %lo(twin_flames_work)($a1)
    lh $a2, 0x2($s1)
    jal EmitFlameThrower
     addiu $a0, $a1, 0x8
    lui $a0, %hi(twin_flames_work)
    lw $a0, %lo(twin_flames_work)($a0)
    nop
    sh $zero, 0x0($a0)
    lhu $v0, 0x14($s1)
    addiu $a1, $a0, 0x10
    sh $zero, 0x4($a0)
    subu $v0, $zero, $v0
    jal RotMatrixYXZ
     sh $v0, 0x2($a0)
    lui $a2, %hi(twin_flames_work)
    lw $a2, %lo(twin_flames_work)($a2)
    addu $a1, $s0, $zero
    jal ApplyMatrixSV
     addiu $a0, $a2, 0x10
    lh $a0, 0x0($s1)
    lui $a2, %hi(twin_flames_work)
    lw $a2, %lo(twin_flames_work)($a2)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151918)
    addiu $at, $at, %lo(D_80151918)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $a2, 0x8
    ori $a3, $zero, 0x4
    lui $a1, %hi(twin_flames_work)
    lw $a1, %lo(twin_flames_work)($a1)
    lh $a2, 0x2($s1)
    jal EmitFlameThrower
     addiu $a0, $a1, 0x8
    lhu $v0, 0x14($s1)
    lhu $v1, 0x16($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($s1)
.L801B0AB4:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x1E
    bne $v1, $v0, .L801B0B10
     nop
    addu $s0, $zero, $zero
.L801B0AC8:
    lui $v0, %hi(flame_thrower_targets)
    lw $v0, %lo(flame_thrower_targets)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B0AEC
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B0AEC:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B0AC8
     ori $v0, $zero, 0x1E
    lh $v1, 0x2($s1)
    nop
    bne $v1, $v0, .L801B0B10
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0B10:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0B20:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_flame 801B0B38 RunBoneFlames
# WHAT IT DOES: Runs two streams of fire from two points of one body part of the attacker.
# HOW: As the streams from two parts; the places are two fixed points put through the matrix of the attacker's part 2.
# Entry: nothing; the running task has the attacker, the way, the angle and its step. Exit: nothing.
.section .text.RunBoneFlames, "ax", @progbits
.globl RunBoneFlames
RunBoneFlames:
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
    bne $a0, $zero, .L801B0DA4
     addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B0B94
     nop
    jal ClearFlameThrower
     nop
    lui $a0, %hi(UpdateFlameThrower)
    addiu $a0, $a0, %lo(UpdateFlameThrower)
    jal StartEffectTask
     nop
.L801B0B94:
    lhu $v0, 0x2($s1)
    nop
    sltiu $v0, $v0, 0x12
    beq $v0, $zero, .L801B0D38
     nop
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v1, 0x0($s1)
    lui $a2, %hi(bone_flames_work)
    lw $a2, %lo(bone_flames_work)($a2)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a1, $v0, 5
    subu $a1, $a1, $v0
    sll $a1, $a1, 3
    subu $a1, $a1, $v1
    sll $a1, $a1, 2
    lui $v0, %hi(D_80151AC0)
    addiu $v0, $v0, %lo(D_80151AC0)
    addu $a1, $a1, $v0
    jal MakeMatrixRelative
     addiu $a2, $a2, 0x30
    lui $a0, %hi(bone_flames_work)
    lw $a0, %lo(bone_flames_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x30
    lui $a0, %hi(bone_flames_work)
    lw $a0, %lo(bone_flames_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x30
    lui $a2, %hi(bone_flames_work)
    lw $a2, %lo(bone_flames_work)($a2)
    lui $a0, %hi(bone_flames_first_point)
    addiu $a0, $a0, %lo(bone_flames_first_point)
    addiu $a1, $a2, 0x10
    jal RotTrans
     addiu $a2, $a2, 0x70
    lui $a2, %hi(bone_flames_work)
    lw $a2, %lo(bone_flames_work)($a2)
    lui $a0, %hi(bone_flames_second_point)
    addiu $a0, $a0, %lo(bone_flames_second_point)
    addiu $a1, $a2, 0x20
    jal RotTrans
     addiu $a2, $a2, 0x70
    lui $a0, %hi(bone_flames_work)
    lw $a0, %lo(bone_flames_work)($a0)
    nop
    sh $zero, 0x0($a0)
    lhu $v0, 0x14($s1)
    addiu $a1, $a0, 0x30
    sh $zero, 0x4($a0)
    jal RotMatrixYXZ
     sh $v0, 0x2($a0)
    addiu $s0, $s1, 0xC
    lui $a2, %hi(bone_flames_work)
    lw $a2, %lo(bone_flames_work)($a2)
    addu $a1, $s0, $zero
    jal ApplyMatrixSV
     addiu $a0, $a2, 0x30
    lui $a1, %hi(bone_flames_work)
    lw $a1, %lo(bone_flames_work)($a1)
    nop
    lhu $v0, 0x10($a1)
    lhu $v1, 0x14($a1)
    lhu $a2, 0x18($a1)
    ori $a3, $zero, 0x4
    sh $v0, 0x8($a1)
    sh $v1, 0xA($a1)
    sh $a2, 0xC($a1)
    lh $a2, 0x2($s1)
    jal EmitFlameThrower
     addiu $a0, $a1, 0x8
    lui $a0, %hi(bone_flames_work)
    lw $a0, %lo(bone_flames_work)($a0)
    nop
    sh $zero, 0x0($a0)
    lhu $v0, 0x14($s1)
    addiu $a1, $a0, 0x30
    sh $zero, 0x4($a0)
    subu $v0, $zero, $v0
    jal RotMatrixYXZ
     sh $v0, 0x2($a0)
    lui $a2, %hi(bone_flames_work)
    lw $a2, %lo(bone_flames_work)($a2)
    addu $a1, $s0, $zero
    jal ApplyMatrixSV
     addiu $a0, $a2, 0x30
    lui $a1, %hi(bone_flames_work)
    lw $a1, %lo(bone_flames_work)($a1)
    nop
    lhu $v0, 0x20($a1)
    lhu $v1, 0x24($a1)
    lhu $a2, 0x28($a1)
    ori $a3, $zero, 0x4
    sh $v0, 0x8($a1)
    sh $v1, 0xA($a1)
    sh $a2, 0xC($a1)
    lh $a2, 0x2($s1)
    jal EmitFlameThrower
     addiu $a0, $a1, 0x8
    lhu $v0, 0x14($s1)
    lhu $v1, 0x16($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($s1)
.L801B0D38:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x1E
    bne $v1, $v0, .L801B0D94
     nop
    addu $s0, $zero, $zero
.L801B0D4C:
    lui $v0, %hi(flame_thrower_targets)
    lw $v0, %lo(flame_thrower_targets)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B0D70
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B0D70:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B0D4C
     ori $v0, $zero, 0x1E
    lh $v1, 0x2($s1)
    nop
    bne $v1, $v0, .L801B0D94
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0D94:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0DA4:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_flame 801B0DBC StartFlameStream
# WHAT IT DOES: Starts a stream of fire from the attacker to one target.
# HOW: It goes from one body part of the attacker, whose number is in its record, to the target's middle part.
# Entry: the target, the attacker. Exit: nothing.
.section .text.StartFlameStream, "ax", @progbits
.globl StartFlameStream
StartFlameStream:
    addiu $sp, $sp, -0x30
    sw $s0, 0x20($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x24($sp)
    lui $a0, %hi(RunFlameThrower)
    addiu $a0, $a0, %lo(RunFlameThrower)
    sw $ra, 0x28($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    addu $a0, $s0, $zero
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    sh $a0, 0x0($s0)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $sp, 0x10
    addu $a0, $s1, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151917)
    addiu $at, $at, %lo(D_80151917)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    lhu $v0, 0x10($sp)
    lhu $v1, 0x4($s0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    lhu $v0, 0x12($sp)
    lhu $v1, 0x6($s0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xE($s0)
    lhu $v0, 0x14($sp)
    lhu $v1, 0x8($s0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x10($s0)
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_flame 801B0EB8 StartFlameStreamOtherPart
# WHAT IT DOES: Starts a stream of fire from another body part of the attacker to one target.
# HOW: The same, with the number that follows in the attacker's record.
# Entry: the target, the attacker. Exit: nothing.
.section .text.StartFlameStreamOtherPart, "ax", @progbits
.globl StartFlameStreamOtherPart
StartFlameStreamOtherPart:
    addiu $sp, $sp, -0x30
    sw $s0, 0x20($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x24($sp)
    lui $a0, %hi(RunFlameThrower)
    addiu $a0, $a0, %lo(RunFlameThrower)
    sw $ra, 0x28($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    addu $a0, $s0, $zero
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    sh $a0, 0x0($s0)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $sp, 0x10
    addu $a0, $s1, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151918)
    addiu $at, $at, %lo(D_80151918)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    lhu $v0, 0x10($sp)
    lhu $v1, 0x4($s0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    lhu $v0, 0x12($sp)
    lhu $v1, 0x6($s0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xE($s0)
    lhu $v0, 0x14($sp)
    lhu $v1, 0x8($s0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x10($s0)
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_flame 801B10F4 StartTwinFlames
# WHAT IT DOES: Starts two streams of fire from two body parts of the attacker to the middle of all targets.
# HOW: Loads the textures and starts the task that changes the packet buffers. The way goes from the attacker's middle part to 500 above the ground
#      between the targets. The streams begin 45 degrees to each side.
# Entry: the targets as bits, the attacker. Exit: the targets are kept for the hit.
.section .text.StartTwinFlames, "ax", @progbits
.globl StartTwinFlames
StartTwinFlames:
    addiu $sp, $sp, -0x30
    sw $s1, 0x24($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x20($sp)
    addu $s0, $a1, $zero
    lui $a0, %hi(flame_thrower_textures)
    addiu $a0, $a0, %lo(flame_thrower_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x28($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(FlameThrowerPacketBufferTask)
    addiu $a0, $a0, %lo(FlameThrowerPacketBufferTask)
    jal StartEffectTask
     nop
    addu $a0, $s1, $zero
    lui $at, %hi(flame_thrower_targets)
    sw $a0, %lo(flame_thrower_targets)($at)
    jal GetTargetsCentre
     addiu $a1, $sp, 0x10
    addu $a0, $s0, $zero
    addiu $v0, $zero, -0x1F4
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sh $v0, 0x12($sp)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $sp, 0x18
    lui $a0, %hi(RunTwinFlames)
    addiu $a0, $a0, %lo(RunTwinFlames)
    lhu $v0, 0x10($sp)
    lhu $v1, 0x18($sp)
    lhu $a1, 0x1A($sp)
    lhu $a2, 0x1C($sp)
    subu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lhu $v0, 0x12($sp)
    lhu $v1, 0x14($sp)
    subu $v0, $v0, $a1
    subu $v1, $v1, $a2
    sh $v0, 0x12($sp)
    jal StartEffectTask
     sh $v1, 0x14($sp)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    sh $s0, 0x0($v0)
    lwl $v1, 0x13($sp)
    lwr $v1, 0x10($sp)
    lwl $a0, 0x17($sp)
    lwr $a0, 0x14($sp)
    swl $v1, 0xF($v0)
    swr $v1, 0xC($v0)
    swl $a0, 0x13($v0)
    swr $a0, 0x10($v0)
    ori $v1, $zero, 0x200
    sh $v1, 0x14($v0)
    addiu $v1, $zero, -0x38
    sh $v1, 0x16($v0)
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_flame 801B1220 StartBoneFlames
# WHAT IT DOES: Starts two streams of fire from two points of one body part of the attacker to the middle of all targets.
# HOW: The same steps with the other task.
# Entry: the targets as bits, the attacker. Exit: the targets are kept for the hit.
.section .text.StartBoneFlames, "ax", @progbits
.globl StartBoneFlames
StartBoneFlames:
    addiu $sp, $sp, -0x30
    sw $s1, 0x24($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x20($sp)
    addu $s0, $a1, $zero
    lui $a0, %hi(flame_thrower_textures)
    addiu $a0, $a0, %lo(flame_thrower_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x28($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(FlameThrowerPacketBufferTask)
    addiu $a0, $a0, %lo(FlameThrowerPacketBufferTask)
    jal StartEffectTask
     nop
    addu $a0, $s1, $zero
    lui $at, %hi(flame_thrower_targets)
    sw $a0, %lo(flame_thrower_targets)($at)
    jal GetTargetsCentre
     addiu $a1, $sp, 0x10
    addu $a0, $s0, $zero
    addiu $v0, $zero, -0x1F4
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sh $v0, 0x12($sp)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $sp, 0x18
    lui $a0, %hi(RunBoneFlames)
    addiu $a0, $a0, %lo(RunBoneFlames)
    lhu $v0, 0x10($sp)
    lhu $v1, 0x18($sp)
    lhu $a1, 0x1A($sp)
    lhu $a2, 0x1C($sp)
    subu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lhu $v0, 0x12($sp)
    lhu $v1, 0x14($sp)
    subu $v0, $v0, $a1
    subu $v1, $v1, $a2
    sh $v0, 0x12($sp)
    jal StartEffectTask
     sh $v1, 0x14($sp)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    sh $s0, 0x0($v0)
    lwl $v1, 0x13($sp)
    lwr $v1, 0x10($sp)
    lwl $a0, 0x17($sp)
    lwr $a0, 0x14($sp)
    swl $v1, 0xF($v0)
    swr $v1, 0xC($v0)
    swl $a0, 0x13($v0)
    swr $a0, 0x10($v0)
    ori $v1, $zero, 0x200
    sh $v1, 0x14($v0)
    addiu $v1, $zero, -0x38
    sh $v1, 0x16($v0)
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
