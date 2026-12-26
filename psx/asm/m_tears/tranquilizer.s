# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tears 801B0020 MoveTranquilizerFlake
# WHAT IT DOES: Draws one flake and lets it fall.
# HOW: It gets bright in the first five frames. Eight pictures that lie side by side in the texture follow one another; state says with which it
#      began. Zero is added to the speed, so it stays the same. The flake ends on the ground.
# Entry: nothing; the running task holds the place, the speed in step and the size in valueC. Exit: the packet pointer moves on.
.section .text.MoveTranquilizerFlake, "ax", @progbits
.globl MoveTranquilizerFlake
MoveTranquilizerFlake:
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
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B0094
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    lui $at, %hi(D_801B045A)
    sb $v0, %lo(D_801B045A)($at)
    lui $at, %hi(D_801B0459)
    sb $v0, %lo(D_801B0459)($at)
    lui $at, %hi(D_801B0458)
    sb $v0, %lo(D_801B0458)($at)
    j .L801B00A8
     addiu $a0, $s0, 0x4
.L801B0094:
    lui $v0, 0x2E80
    ori $v0, $v0, 0x8080
    lui $at, %hi(D_801B0458)
    sw $v0, %lo(D_801B0458)($at)
    addiu $a0, $s0, 0x4
.L801B00A8:
    lh $a1, 0x14($s0)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $t0, %hi(D_801B0454)
    addiu $t0, $t0, %lo(D_801B0454)
    addiu $a0, $t0, -0x4
    ori $a2, $zero, 0xC
    lh $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v1, 0x0($s0)
    lui $a3, %hi(tranquilizer_packet_pointer)
    lw $a3, %lo(tranquilizer_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    addu $v0, $v0, $v1
    andi $v0, $v0, 0x7
    sll $v0, $v0, 5
    jal DrawEffectSprite
     sb $v0, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(tranquilizer_packet_pointer)
    sw $v0, %lo(tranquilizer_packet_pointer)($at)
    bne $v1, $zero, .L801B0144
     nop
    lhu $v0, 0x6($s0)
    lhu $v1, 0xE($s0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s0)
    lhu $v0, 0x2($s0)
    lhu $v1, 0xE($s0)
    lh $a0, 0x6($s0)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    blez $a0, .L801B0144
     sh $v1, 0xE($s0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0144:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_tears 801B0158 DropTranquilizerFlakes
# WHAT IT DOES: Lets the flakes start over one target.
# HOW: Three in each of 30 frames, 2000 to 2100 over the ground and up to 1000 from the target's middle in a random direction. Then it tells the
#      battle of the hit and ends.
# Entry: nothing; the running task holds the target's number in state and its place. Exit: the tasks it starts.
.section .text.DropTranquilizerFlakes, "ax", @progbits
.globl DropTranquilizerFlakes
DropTranquilizerFlakes:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B02E0
     addu $s3, $v0, $v1
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x1E
    beq $v0, $zero, .L801B02BC
     addu $s4, $zero, $zero
.L801B01AC:
    lui $a0, %hi(MoveTranquilizerFlake)
    addiu $a0, $a0, %lo(MoveTranquilizerFlake)
    jal StartEffectTask
     addiu $s4, $s4, 0x1
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $s0, $v0
    jal func_80042DA8
     andi $s1, $v0, 0xFFF
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    addu $a0, $s1, $zero
    sra $a1, $v0, 31
    mfhi $v1
    sra $v1, $v1, 6
    subu $s2, $v1, $a1
    sll $v1, $s2, 5
    subu $v1, $v1, $s2
    sll $v1, $v1, 2
    addu $v1, $v1, $s2
    sll $v1, $v1, 3
    jal rsin
     subu $s2, $v0, $v1
    mult $v0, $s2
    lhu $v1, 0x4($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0x4($s0)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    addu $a0, $s1, $zero
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 5
    subu $a1, $a1, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    addu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x834
    jal rcos
     sh $v0, 0x6($s0)
    mult $v0, $s2
    lhu $v1, 0x8($s3)
    ori $v0, $zero, 0x64
    sh $v0, 0xE($s0)
    ori $v0, $zero, 0x1000
    sh $v0, 0x14($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0x8($s0)
    andi $v0, $v0, 0x7
    sh $v0, 0x0($s0)
    slti $v0, $s4, 0x3
    beq $v0, $zero, .L801B02D0
     nop
    j .L801B01AC
     nop
.L801B02BC:
    lh $a0, 0x0($s3)
    jal ShowTargetHit
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B02D0:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B02E0:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_tears 801B03E4 StartTranquilizerTargets
# WHAT IT DOES: Starts the effect of the Tranquilizer.
# HOW: Starts the task that changes the packet buffers, has the battle start the flakes over all targets in the same frame, and plays the sound from
#      their direction. The pictures are always in the texture memory.
# Entry: the targets as bits, the number of the one that acts. Exit: nothing.
.section .text.StartTranquilizerTargets, "ax", @progbits
.globl StartTranquilizerTargets
StartTranquilizerTargets:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(TranquilizerPacketBufferTask)
    addiu $a0, $a0, %lo(TranquilizerPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    lui $a3, %hi(StartTranquilizerAtTarget)
    addiu $a3, $a3, %lo(StartTranquilizerAtTarget)
    jal ForEachTarget
     addu $a2, $zero, $zero
    jal GetTargetsSoundPan
     addu $a0, $s1, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x11E
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
