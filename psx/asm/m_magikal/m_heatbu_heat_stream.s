# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_magikal 801B0074 DrawMagicBreathCloud
# WHAT IT DOES: Moves and draws one ball of light.
# HOW: The ball flies sideways for 17 frames. It falls from frame 7 on, and from frame 16 on half as fast with each frame. It grows
#      for 11 frames and gets darker from frame 10 on.
# Entry: nothing; the running task has the place, the step, the size in valueC and its growth in stepC. Exit: nothing.
.section .text.DrawMagicBreathCloud, "ax", @progbits
.globl DrawMagicBreathCloud
DrawMagicBreathCloud:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B00C0
     addiu $v0, $v1, -0xA
    sll $v0, $v0, 4
    addiu $v1, $zero, -0x80
    j .L801B00C4
     subu $v1, $v1, $v0
.L801B00C0:
    ori $v1, $zero, 0x80
.L801B00C4:
    lui $s0, %hi(D_801C09A4)
    addiu $s0, $s0, %lo(D_801C09A4)
    lui $at, %hi(D_801C09A6)
    sb $v1, %lo(D_801C09A6)($at)
    lui $at, %hi(D_801C09A5)
    sb $v1, %lo(D_801C09A5)($at)
    sb $v1, 0x0($s0)
    lhu $a2, 0x14($s1)
    addiu $a0, $s1, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 18
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s0, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(magic_breath_packet_pointer)
    lw $a3, %lo(magic_breath_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(magic_breath_packet_pointer)
    sw $v0, %lo(magic_breath_packet_pointer)($at)
    slti $v1, $v1, 0x12
    bne $v1, $zero, .L801B0138
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0138:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B01FC
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x11
    beq $v0, $zero, .L801B0180
     nop
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x8($s1)
    lhu $a1, 0x10($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x4($s1)
    sh $v1, 0x8($s1)
.L801B0180:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x7
    bne $v0, $zero, .L801B01C4
     nop
    lhu $v0, 0x6($s1)
    lhu $a0, 0xE($s1)
    lh $v1, 0x2($s1)
    addu $v0, $v0, $a0
    slti $v1, $v1, 0x10
    bne $v1, $zero, .L801B01C4
     sh $v0, 0x6($s1)
    lhu $v0, 0xE($s1)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    sh $v0, 0xE($s1)
.L801B01C4:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0xB
    beq $v0, $zero, .L801B01EC
     nop
    lhu $v0, 0x14($s1)
    lhu $v1, 0x16($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($s1)
.L801B01EC:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B01FC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_magikal 801B058C SetUpMagicBreath
# WHAT IT DOES: Finds where the balls come from and go to, and starts the task that throws them.
# HOW: The balls leave from the attacker's body part 8. The box they go to is 0x1000 wide and lies over the middle of the targets.
# Entry: nothing; the targets and the attacker are in the globals. Exit: nothing; the task ends at once.
.section .text.SetUpMagicBreath, "ax", @progbits
.globl SetUpMagicBreath
SetUpMagicBreath:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(magic_breath_attacker)
    lw $a0, %lo(magic_breath_attacker)($a0)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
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
    lui $a2, %hi(magic_breath_mouth)
    addiu $a2, $a2, %lo(magic_breath_mouth)
    jal GetActorBonePosition
     nop
    lui $a0, %hi(RunMagicBreath)
    addiu $a0, $a0, %lo(RunMagicBreath)
    jal StartEffectTask
     nop
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $s0, $v0, 5
    addu $s0, $s0, $v1
    lui $a0, %hi(magic_breath_targets)
    lw $a0, %lo(magic_breath_targets)($a0)
    jal GetTargetsCentre
     addiu $a1, $s0, 0x4
    addiu $v0, $zero, -0x600
    sh $v0, 0x6($s0)
    ori $v0, $zero, 0x800
    sh $v0, 0xC($s0)
    ori $v0, $zero, 0x1000
    sh $v0, 0xE($s0)
    lhu $v0, 0x6($s0)
    ori $v1, $zero, 0xA3D
    sh $v1, 0x14($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    subu $v0, $zero, $v0
    sll $v1, $v0, 1
    sh $v0, 0x10($s0)
    lhu $a0, 0x10($s0)
    addu $v1, $v1, $v0
    sh $v1, 0x12($s0)
    sll $a0, $a0, 1
    sh $a0, 0x10($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
