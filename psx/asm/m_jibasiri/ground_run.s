# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_jibasiri 801B09B0 RunJibasiri
# WHAT IT DOES: Runs the attack against one target.
# HOW: Red light comes over the picture until frame 15 and goes again. Frame 0 starts the piece that runs over the ground; it is there in ten
#      frames. Frame 10 throws eight pieces up and starts a whirl. In the frames 7 to 13 bursts at random places come up at the target and the
#      camera shakes. The hit comes in frame 12, and frame 30 is the end.
# Entry: nothing; the running task holds the target's middle in step. Exit: the packet pointer moves on.
.section .text.RunJibasiri, "ax", @progbits
.globl RunJibasiri
RunJibasiri:
    addiu $sp, $sp, -0x60
    sw $s0, 0x40($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    addu $a1, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(jibasiri_red_light)
    lh $a0, %lo(jibasiri_red_light)($a0)
    addu $a2, $zero, $zero
    sw $ra, 0x58($sp)
    sw $s5, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sll $v0, $v0, 5
    jal AddScreenColour
     addu $s4, $v0, $s0
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0FA8
     nop
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L801B0A40
     nop
    lui $v0, %hi(jibasiri_red_light)
    lhu $v0, %lo(jibasiri_red_light)($v0)
    nop
    addiu $v0, $v0, 0x4
    lui $at, %hi(jibasiri_red_light)
    sh $v0, %lo(jibasiri_red_light)($at)
.L801B0A40:
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0xF
    bne $v0, $zero, .L801B0A6C
     nop
    lui $v0, %hi(jibasiri_red_light)
    lhu $v0, %lo(jibasiri_red_light)($v0)
    nop
    addiu $v0, $v0, -0x4
    lui $at, %hi(jibasiri_red_light)
    sh $v0, %lo(jibasiri_red_light)($at)
.L801B0A6C:
    lh $v0, 0x2($s4)
    nop
    bne $v0, $zero, .L801B0B3C
     nop
    lui $a0, %hi(MoveJibasiriShock)
    addiu $a0, $a0, %lo(MoveJibasiriShock)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $a0, %hi(jibasiri_attacker_place)
    addiu $a0, $a0, %lo(jibasiri_attacker_place)
    lhu $v1, 0x0($a0)
    addu $s3, $v0, $s0
    sh $zero, 0x6($s3)
    sh $v1, 0x4($s3)
    lui $v0, %hi(D_801D98F8)
    lhu $v0, %lo(D_801D98F8)($v0)
    lui $a1, 0x6666
    sh $v0, 0x8($s3)
    lh $v1, 0xC($s4)
    lh $v0, 0x0($a0)
    ori $a1, $a1, 0x6667
    subu $v1, $v1, $v0
    mult $v1, $a1
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0xC($s3)
    lh $v1, 0x10($s4)
    lui $v0, %hi(D_801D98F8)
    lh $v0, %lo(D_801D98F8)($v0)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a1
    sh $zero, 0xE($s3)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0x10($s3)
    ori $v0, $zero, 0x28
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x173
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
.L801B0B3C:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L801B0D44
     nop
    addu $s2, $zero, $zero
    lui $s1, 0x51EB
    ori $s1, $s1, 0x851F
.L801B0B58:
    lui $a0, %hi(DrawJibasiriStone)
    addiu $a0, $a0, %lo(DrawJibasiriStone)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $s5, %hi(effect_tasks)
    addiu $s5, $s5, %lo(effect_tasks)
    jal func_80042DA8
     addu $s3, $v0, $s5
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    lhu $a0, 0xC($s4)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0xC8
    jal func_80042DA8
     sh $a0, 0x4($s3)
    mult $v0, $s1
    lhu $a1, 0x10($s4)
    sra $v1, $v0, 31
    sh $zero, 0x6($s3)
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0xC8
    jal func_80042DA8
     sh $a1, 0x8($s3)
    bgez $v0, .L801B0C0C
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0C0C:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal rsin
     sh $v1, 0xC($s3)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal func_80042DA8
     sh $v1, 0x10($s3)
    subu $v0, $zero, $v0
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x64
    jal func_80042DA8
     sh $v0, 0xE($s3)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    addiu $a1, $s2, 0x1
    addu $s2, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x8
    mfhi $a0
    sra $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    bne $a1, $zero, .L801B0B58
     sh $v0, 0x16($s3)
    lui $a0, %hi(DrawJibasiriWhirl)
    addiu $a0, $a0, %lo(DrawJibasiriWhirl)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0xC($s4)
    addu $s3, $v0, $s5
    sh $zero, 0x6($s3)
    sh $v1, 0x4($s3)
    lhu $v0, 0x10($s4)
    nop
    sh $v0, 0x8($s3)
    ori $v0, $zero, 0x29
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0xFA
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
.L801B0D44:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, -0x7
    sltiu $v0, $v0, 0x7
    beq $v0, $zero, .L801B0F68
     nop
    lui $s1, %hi(DrawJibasiriExplosion)
    addiu $s1, $s1, %lo(DrawJibasiriExplosion)
    jal StartDrawTask
     addu $a0, $s1, $zero
    sll $v0, $v0, 5
    lui $s2, %hi(drawTasks)
    addiu $s2, $s2, %lo(drawTasks)
    jal func_80042DA8
     addu $s3, $v0, $s2
    lui $s0, 0x1B4E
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
    lhu $v1, 0xC($s4)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042DA8
     sh $v1, 0x4($s3)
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
    lhu $v1, 0xE($s4)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042DA8
     sh $v1, 0x6($s3)
    mult $v0, $s0
    lui $s0, 0x51EB
    ori $s0, $s0, 0x851F
    addu $a0, $s1, $zero
    lhu $a2, 0x10($s4)
    sra $a1, $v0, 31
    sh $zero, 0x16($s3)
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $a1
    sll $a1, $v1, 2
    addu $a1, $a1, $v1
    sll $v1, $a1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a2, $a2, $v0
    addiu $a2, $a2, -0x258
    jal StartDrawTask
     sh $a2, 0x8($s3)
    sll $v0, $v0, 5
    jal func_80042DA8
     addu $s3, $v0, $s2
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
    lhu $a0, 0xC($s4)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x320
    jal func_80042DA8
     sh $a0, 0x4($s3)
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
    lhu $a0, 0xE($s4)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x320
    jal func_80042DA8
     sh $a0, 0x6($s3)
    mult $v0, $s0
    lhu $a1, 0x10($s4)
    ori $v1, $zero, 0x1
    sh $v1, 0x16($s3)
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0x320
    sh $a1, 0x8($s3)
    lui $a1, %hi(D_801031EA)
    addiu $a1, $a1, %lo(D_801031EA)
    lhu $a0, 0x0($a1)
    lhu $v0, 0x2($s4)
    addiu $a0, $a0, 0x20
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    sll $v1, $v1, 16
    sra $v1, $v1, 10
    subu $a0, $a0, $v1
    sh $a0, 0x0($a1)
.L801B0F68:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0xC
    bne $v1, $v0, .L801B0F84
     nop
    lh $a0, 0x1C($s4)
    jal ShowTargetHit
     nop
.L801B0F84:
    lhu $v0, 0x2($s4)
    ori $v1, $zero, 0x1E
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0FA8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B0FA8:
    lw $ra, 0x58($sp)
    lw $s5, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop
