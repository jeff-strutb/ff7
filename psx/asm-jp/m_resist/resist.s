# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_resist 801B0010 DrawResistSpark
# WHAT IT DOES: Draws one spark and moves it on.
# HOW: A round light that fades in frames 13 to 16 and then ends. It flies where its turn points; it loses three sixteenths of its speed each frame,
#      and its turn comes as much nearer to straight up.
# Entry: nothing; the running task holds place, turn, speed, size and spin. Exit: the battle's packet pointer moves on.
.section .text.DrawResistSpark, "ax", @progbits
.globl DrawResistSpark
DrawResistSpark:
    addiu $sp, $sp, -0x40
    sw $ra, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    lui $a1, %hi(D_801B0000)
    addiu $a1, $a1, %lo(D_801B0000)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    lwl $a0, 0xB($a1)
    lwr $a0, 0x8($a1)
    swl $v0, 0x13($sp)
    swr $v0, 0x10($sp)
    swl $v1, 0x17($sp)
    swr $v1, 0x14($sp)
    swl $a0, 0x1B($sp)
    swr $a0, 0x18($sp)
    lwl $v0, 0xF($a1)
    lwr $v0, 0xC($a1)
    nop
    swl $v0, 0x1F($sp)
    swr $v0, 0x1C($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x8
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0xD
    beq $v0, $zero, .L801B00AC
     lui $s1, %hi(D_1F800004)
    j .L801B00D4
     ori $v0, $zero, 0x80
.L801B00AC:
    addiu $v1, $v1, -0xD
    slti $v0, $v1, 0x4
    beq $v0, $zero, .L801B00E4
     sll $v0, $v1, 7
    subu $v0, $zero, $v0
    bgez $v0, .L801B00CC
     nop
    addiu $v0, $v0, 0x3
.L801B00CC:
    sra $v0, $v0, 2
    addiu $v0, $v0, -0x80
.L801B00D4:
    sb $v0, 0x1A($sp)
    sb $v0, 0x19($sp)
    j .L801B00F0
     sb $v0, 0x18($sp)
.L801B00E4:
    addiu $v0, $zero, -0x1
    j .L801B01FC
     sh $v0, 0x0($s0)
.L801B00F0:
    addiu $a0, $s0, 0x8
    lh $a1, 0x1A($s0)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    addiu $a0, $sp, 0x10
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B01FC
     addiu $a0, $s0, 0x10
    addu $a1, $s2, $zero
    lhu $v0, 0x2($s0)
    lhu $v1, 0x18($s0)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sh $v1, %lo(D_1F800000)($s1)
    sh $zero, %lo(D_1F800002)($s1)
    jal RotMatrixYXZ
     sh $zero, %lo(D_1F800004)($s1)
    addu $a0, $s2, $zero
    addu $a1, $s1, $zero
    jal ApplyMatrixSV
     addu $a2, $s1, $zero
    lhu $v0, %lo(D_1F800000)($s1)
    lhu $v1, 0x8($s0)
    lh $a0, 0x18($s0)
    lhu $a2, 0x1C($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    addu $v1, $v1, $v0
    sh $v1, 0x8($s0)
    lhu $v1, %lo(D_1F800002)($s1)
    lhu $v0, 0xA($s0)
    sll $v1, $v1, 16
    sra $v1, $v1, 20
    addu $v0, $v0, $v1
    sh $v0, 0xA($s0)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sra $v0, $v0, 4
    lhu $a1, %lo(D_1F800004)($s1)
    subu $a0, $a0, $v0
    sh $a0, 0x18($s0)
    lh $a0, 0x14($s0)
    addiu $v0, $zero, -0x400
    subu $v0, $v0, $a0
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sra $v1, $v1, 4
    addu $a0, $a0, $v1
    lhu $v0, 0x10($s0)
    sll $a1, $a1, 16
    addu $v0, $v0, $a2
    sh $v0, 0x10($s0)
    lhu $v0, 0xC($s0)
    sra $a1, $a1, 20
    sh $a0, 0x14($s0)
    addu $v0, $v0, $a1
    sh $v0, 0xC($s0)
.L801B01FC:
    lw $ra, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_resist 801B0218 RunResist
# WHAT IT DOES: Runs Resist at one target.
# HOW: In the first 10 frames a few sparks start in every frame, spread evenly round the target from a random angle on, each with a size, a speed and
#      a spin of its own. In frame 10 the target is treated as hit and the task ends.
# Entry: nothing; the running task holds the place and the target. Exit: the turn of the next spark in a global.
.section .text.RunResist, "ax", @progbits
.globl RunResist
RunResist:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0428
     addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L801B0404
     nop
    jal func_80042BE0
     addu $s1, $zero, $zero
    lui $a0, %hi(D_801C075E)
    addiu $a0, $a0, %lo(D_801C075E)
    lui $v1, %hi(resist_sparks_a_frame)
    lw $v1, %lo(resist_sparks_a_frame)($v1)
    andi $v0, $v0, 0xFFF
    blez $v1, .L801B0418
     sh $v0, 0x0($a0)
    addiu $s4, $a0, -0x2
    lui $s3, 0x51EB
    ori $s3, $s3, 0x851F
.L801B029C:
    lui $a0, %hi(DrawResistSpark)
    addiu $a0, $a0, %lo(DrawResistSpark)
    jal StartEffectTask
     addiu $s1, $s1, 0x1
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lwl $v0, 0xB($s2)
    lwr $v0, 0x8($s2)
    lwl $v1, 0xF($s2)
    lwr $v1, 0xC($s2)
    swl $v0, 0xB($s0)
    swr $v0, 0x8($s0)
    swl $v1, 0xF($s0)
    swr $v1, 0xC($s0)
    jal func_80042BE0
     nop
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x100
    sh $v0, 0x1A($s0)
    lwl $v0, 0x3($s4)
    lwr $v0, 0x0($s4)
    lwl $v1, 0x7($s4)
    lwr $v1, 0x4($s4)
    swl $v0, 0x13($s0)
    swr $v0, 0x10($s0)
    swl $v1, 0x17($s0)
    swr $v1, 0x14($s0)
    jal func_80042BE0
     nop
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x64
    sll $v0, $v0, 4
    jal func_80042BE0
     sh $v0, 0x18($s0)
    mult $v0, $s3
    mfhi $a0
    lui $a2, %hi(resist_sparks_a_frame)
    lw $a2, %lo(resist_sparks_a_frame)($a2)
    ori $a1, $zero, 0x1000
    div $zero, $a1, $a2
    bne $a2, $zero, .L801B03A0
     nop
    break 7
.L801B03A0:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L801B03B8
     lui $at, 0x8000
    bne $a1, $at, .L801B03B8
     nop
    break 6
.L801B03B8:
    mflo $a1
    sra $a0, $a0, 5
    sra $v1, $v0, 31
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x32
    sh $v0, 0x1C($s0)
    lhu $v0, 0x2($s4)
    slt $a2, $s1, $a2
    addu $v0, $v0, $a1
    bne $a2, $zero, .L801B029C
     sh $v0, 0x2($s4)
    j .L801B0418
     nop
.L801B0404:
    lh $a0, 0x4($s2)
    jal ShowTargetHit
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0418:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B0428:
    lw $ra, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_resist 801B044C StartResistOnTarget
# WHAT IT DOES: Starts Resist at one target.
# HOW: Starts the task that runs it, on the ground under the target's middle. With 4 targets or more each plays the sound for itself.
# Entry: target. Exit: nothing.
.section .text.StartResistOnTarget, "ax", @progbits
.globl StartResistOnTarget
StartResistOnTarget:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(RunResist)
    addiu $a0, $a0, %lo(RunResist)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     sw $s1, 0x14($sp)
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
    addiu $s1, $s0, 0x8
    sh $a0, 0x4($s0)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s1, $zero
    lui $v0, %hi(resist_target_count)
    lw $v0, %lo(resist_target_count)($v0)
    nop
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L801B04EC
     sh $zero, 0xA($s0)
    jal GetSoundPan
     addu $a0, $s1, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x80
.L801B04EC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_resist 801B0564 StartResistEffect
# WHAT IT DOES: Starts Resist at all targets.
# HOW: Loads the textures and starts the task that changes the packet buffer. One target gets 6 sparks a frame, more get 3 each. Up to 3 targets are
#      treated at once and share one sound; with more there is a pause of 10 frames between two.
# Entry: targets, caster. Exit: the number of targets and of sparks in globals.
.section .text.StartResistEffect, "ax", @progbits
.globl StartResistEffect
StartResistEffect:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(resist_textures)
    addiu $a0, $a0, %lo(resist_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(ResistPacketBufferTask)
    addiu $a0, $a0, %lo(ResistPacketBufferTask)
    jal StartEffectTask
     nop
    jal CountTargets
     addu $a0, $s0, $zero
    addu $a2, $v0, $zero
    ori $v0, $zero, 0x1
    lui $at, %hi(resist_target_count)
    sw $a2, %lo(resist_target_count)($at)
    bne $a2, $v0, .L801B05C8
     ori $v1, $zero, 0x3
    ori $v1, $zero, 0x6
.L801B05C8:
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    slti $a2, $a2, 0x4
    xori $a2, $a2, 0x1
    subu $a2, $zero, $a2
    lui $a3, %hi(StartResistOnTarget)
    addiu $a3, $a3, %lo(StartResistOnTarget)
    lui $at, %hi(resist_sparks_a_frame)
    sw $v1, %lo(resist_sparks_a_frame)($at)
    jal ForEachTarget
     andi $a2, $a2, 0xA
    lui $v0, %hi(resist_target_count)
    lw $v0, %lo(resist_target_count)($v0)
    nop
    slti $v0, $v0, 0x4
    beq $v0, $zero, .L801B0624
     nop
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x80
.L801B0624:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
