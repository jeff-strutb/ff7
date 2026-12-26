# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_night 801B1B54 RunNightmare
# WHAT IT DOES: Runs Nightmare frame by frame.
# HOW: The stage goes dark in the first 6 frames and gets light again from 77 on. The screen goes white at 13 and comes back from 15 on. The whirl
#      starts at 21, two sparks in each frame from 36 to 56, a streak in every other one from 50 to 64, and the four ghosts at 60. Sounds play at 50,
#      60 and 85. The battle is told of the hit at 65, and the task ends at 85.
# Entry: nothing; the running task holds the target's place and its size in valueD. Exit: the stage's colour and how far it goes there.
.section .text.RunNightmare, "ax", @progbits
.globl RunNightmare
RunNightmare:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x38
    sw $ra, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    bne $v0, $zero, .L801B23F4
     sw $s0, 0x18($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lhu $v1, 0x2($s4)
    nop
    addiu $v0, $v1, -0xD
    sltiu $v0, $v0, 0x8
    beq $v0, $zero, .L801B1BE4
     sll $v0, $v1, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0xD
    bne $v0, $v1, .L801B1BCC
     nop
    jal FadeScreenToWhite
     ori $a0, $zero, 0x1
.L801B1BCC:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0xF
    bne $v1, $v0, .L801B1BEC
     ori $v0, $zero, 0x15
    jal FadeScreenFromWhite
     ori $a0, $zero, 0x2
.L801B1BE4:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x15
.L801B1BEC:
    bne $v1, $v0, .L801B1CDC
     nop
    lui $a0, %hi(UpdateNightmareWhirl)
    addiu $a0, $a0, %lo(UpdateNightmareWhirl)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s4)
    lwr $v0, 0x4($s4)
    lwl $v1, 0xB($s4)
    lwr $v1, 0x8($s4)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    lui $v1, 0x640E
    ori $v0, $zero, 0x120
    sh $zero, 0x6($s0)
    sh $zero, 0xC($s0)
    sh $v0, 0xE($s0)
    lh $v0, 0x18($s4)
    ori $v1, $v1, 0x11FB
    sll $v0, $v0, 12
    mult $v0, $v1
    lui $a3, 0x2E8B
    ori $a3, $a3, 0xA2E9
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 8
    subu $v1, $v1, $v0
    sll $a1, $v1, 16
    sra $a1, $a1, 17
    mult $a1, $a3
    lui $a2, 0x5555
    ori $a2, $a2, 0x5556
    sh $v1, 0x10($s0)
    lhu $v0, 0x10($s0)
    mfhi $a0
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    mult $v1, $a2
    sra $v0, $v0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $a3
    sh $zero, 0x14($s0)
    sra $a1, $a1, 31
    sra $a0, $a0, 2
    subu $a0, $a0, $a1
    sh $a0, 0x12($s0)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    sh $v0, 0x16($s0)
.L801B1CDC:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, -0x24
    sltiu $v0, $v0, 0x15
    beq $v0, $zero, .L801B1EC0
     lui $a0, 0x5555
    lhu $v1, 0x18($s4)
    ori $a0, $a0, 0x5556
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $a0
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    sll $s5, $v1, 1
    slti $v0, $s5, 0x4F3
    bne $v0, $zero, .L801B1D30
     addu $s3, $s5, $zero
    ori $s3, $zero, 0x4F2
.L801B1D30:
    sll $s3, $s3, 4
    addu $s2, $zero, $zero
    sll $s1, $v1, 2
.L801B1D3C:
    lui $a0, %hi(UpdateNightmareSpark)
    addiu $a0, $a0, %lo(UpdateNightmareSpark)
    jal StartEffectTask
     addiu $s2, $s2, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s4)
    lwr $v0, 0x4($s4)
    lwl $v1, 0xB($s4)
    lwr $v1, 0x8($s4)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042DA8
     nop
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B1D94
     nop
    break 7
.L801B1D94:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B1DAC
     lui $at, 0x8000
    bne $v0, $at, .L801B1DAC
     nop
    break 6
.L801B1DAC:
    mfhi $v1
    lhu $v0, 0x4($s0)
    subu $v1, $v1, $s5
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x4($s0)
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B1DD4
     nop
    break 7
.L801B1DD4:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B1DEC
     lui $at, 0x8000
    bne $v0, $at, .L801B1DEC
     nop
    break 6
.L801B1DEC:
    mfhi $v1
    lhu $v0, 0x6($s0)
    subu $v1, $v1, $s5
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x6($s0)
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B1E14
     nop
    break 7
.L801B1E14:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B1E2C
     lui $at, 0x8000
    bne $v0, $at, .L801B1E2C
     nop
    break 6
.L801B1E2C:
    mfhi $v1
    lhu $v0, 0x8($s0)
    subu $v1, $v1, $s5
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x8($s0)
    lui $v1, 0x38E3
    ori $v1, $v1, 0x8E39
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x600
    mult $s3, $v0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x18($s0)
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    sll $v0, $v0, 6
    sh $v0, 0x1A($s0)
    slti $v0, $s2, 0x2
    bne $v0, $zero, .L801B1D3C
     nop
.L801B1EC0:
    lhu $v1, 0x2($s4)
    nop
    addiu $v0, $v1, -0x32
    sltiu $v0, $v0, 0xF
    beq $v0, $zero, .L801B20D4
     andi $v0, $v1, 0x1
    beq $v0, $zero, .L801B20D4
     nop
    lui $a0, %hi(UpdateNightmareStreak)
    addiu $a0, $a0, %lo(UpdateNightmareStreak)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s4)
    lwr $v0, 0x4($s4)
    lwl $v1, 0xB($s4)
    lwr $v1, 0x8($s4)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B1F3C
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B1F3C:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0xC($s0)
    lui $v1, 0x6060
    ori $v1, $v1, 0x6061
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    lhu $v1, 0xC($s0)
    addiu $v0, $v0, 0x80
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B1F9C
     sh $v0, 0xE($s0)
    subu $v0, $zero, $v0
    sh $v0, 0xE($s0)
.L801B1F9C:
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B1FB8
     sra $v0, $v0, 10
    addiu $v0, $v1, 0x3FF
    sra $v0, $v0, 10
.L801B1FB8:
    sll $v0, $v0, 10
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x200
    jal func_80042DA8
     sh $v0, 0x10($s0)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    lh $v1, 0x2($s4)
    lui $a2, 0xC22E
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 2
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    andi $a0, $a0, 0xFFF
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 5
    subu $a1, $a1, $v1
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    sh $a0, 0x14($s0)
    lh $v0, 0x18($s4)
    ori $a2, $a2, 0x4507
    sll $v0, $v0, 12
    mult $v0, $a2
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 10
    sra $v0, $v0, 31
    jal func_80042DA8
     subu $s3, $v1, $v0
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xB00
    mult $s3, $v0
    sra $v0, $s3, 4
    sh $v0, 0x1A($s0)
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x18($s0)
    lui $v1, 0x38E3
    ori $v1, $v1, 0x8E39
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 1
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x11
    sh $v0, 0x1C($s0)
.L801B20D4:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x3C
    bne $v1, $v0, .L801B22D4
     ori $v0, $zero, 0x32
    addu $s2, $zero, $zero
    lui $s6, 0x51EB
    ori $s6, $s6, 0x851F
    lhu $v0, 0x18($s4)
    addu $s1, $zero, $zero
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    sra $v0, $v0, 17
    addu $s5, $v1, $v0
.L801B2108:
    lui $a0, %hi(UpdateNightmareGhost)
    addiu $a0, $a0, %lo(UpdateNightmareGhost)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s4)
    lwr $v0, 0x4($s4)
    lwl $v1, 0xB($s4)
    lwr $v1, 0x8($s4)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    addiu $v0, $zero, -0x6C
    jal func_80042DA8
     sh $v0, 0x6($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B2164
     addu $s3, $s2, $zero
    addiu $v0, $v1, 0x7
.L801B2164:
    sra $v0, $v0, 3
    sll $v0, $v0, 3
    subu $v0, $v1, $v0
    addu $v0, $v0, $s2
    jal func_80042DA8
     sh $v0, 0xA($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B2190
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B2190:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0xC($s0)
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $v0, $v0, $a0
    lhu $v1, 0xC($s0)
    addiu $v0, $v0, 0x46
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B21EC
     sh $v0, 0xE($s0)
    subu $v0, $zero, $v0
    sh $v0, 0xE($s0)
.L801B21EC:
    jal func_80042DA8
     addiu $s2, $s2, 0x1
    mult $v0, $s6
    ori $v1, $zero, 0x1851
    sh $v1, 0x18($s0)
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
    addu $v0, $s5, $v0
    jal func_80042DA8
     sh $v0, 0x10($s0)
    mult $v0, $s6
    sra $v1, $v0, 31
    sh $s3, 0x1C($s0)
    sh $zero, 0x1E($s0)
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1C
    subu $v0, $zero, $v0
    sh $v0, 0x1A($s0)
    lui $v0, %hi(nightmare_ghost_trails)
    addiu $v0, $v0, %lo(nightmare_ghost_trails)
    addu $v0, $s1, $v0
    sw $zero, 0x8($v0)
    sw $zero, 0x4($v0)
    ori $v0, $zero, 0x8
    lui $at, %hi(D_801DBF00)
    addiu $at, $at, %lo(D_801DBF00)
    addu $at, $at, $s1
    sw $v0, 0x0($at)
    addiu $v0, $zero, -0x1
    lui $at, %hi(nightmare_ghost_trails)
    addiu $at, $at, %lo(nightmare_ghost_trails)
    addu $at, $at, $s1
    sw $zero, 0x0($at)
    lui $at, %hi(D_801DBF04)
    addiu $at, $at, %lo(D_801DBF04)
    addu $at, $at, $s1
    sw $v0, 0x0($at)
    slti $v0, $s2, 0x4
    bne $v0, $zero, .L801B2108
     addiu $s1, $s1, 0x68
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x32
.L801B22D4:
    bne $v1, $v0, .L801B22F4
     ori $v0, $zero, 0x3C
    jal GetSoundPan
     addiu $a0, $s4, 0x4
    ori $a0, $zero, 0x28
    addu $a1, $v0, $zero
    j .L801B2330
     ori $a2, $zero, 0x16A
.L801B22F4:
    bne $v1, $v0, .L801B2314
     ori $v0, $zero, 0x55
    jal GetSoundPan
     addiu $a0, $s4, 0x4
    ori $a0, $zero, 0x29
    addu $a1, $v0, $zero
    j .L801B2330
     ori $a2, $zero, 0x17B
.L801B2314:
    bne $v1, $v0, .L801B2338
     nop
    jal GetSoundPan
     addiu $a0, $s4, 0x4
    ori $a0, $zero, 0x29
    addu $a1, $v0, $zero
    addu $a2, $zero, $zero
.L801B2330:
    jal PlayEffectSound
     nop
.L801B2338:
    lh $v1, 0x2($s4)
    nop
    slti $v0, $v1, 0x6
    beq $v0, $zero, .L801B2388
     slti $v0, $v1, 0x4D
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lh $v0, 0x2($s4)
    nop
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $a0, $v1, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    j .L801B23A0
     addu $s0, $v1, $v0
.L801B2388:
    bne $v0, $zero, .L801B23A0
     ori $s0, $zero, 0x800
    addiu $v0, $v1, -0x4D
    sll $v0, $v0, 8
    ori $v1, $zero, 0x800
    subu $s0, $v1, $v0
.L801B23A0:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x41
    bne $v1, $v0, .L801B23C0
     nop
    lui $a0, %hi(nightmare_target)
    lw $a0, %lo(nightmare_target)($a0)
    jal ShowTargetHit
     nop
.L801B23C0:
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x55
    bne $v0, $zero, .L801B23DC
     addiu $v0, $zero, -0x1
    addu $s0, $zero, $zero
    sh $v0, 0x0($s4)
.L801B23DC:
    lui $at, %hi(stage_fade_level)
    sh $s0, %lo(stage_fade_level)($at)
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B23F4:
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

# @routine m_night 801B2420 SetUpNightmare
# WHAT IT DOES: Sets Nightmare up, one frame after its start.
# HOW: Ends its own task and starts the one that runs the effect, at the middle of the target. The size follows the target's body, up to a limit.
#      Then the texture is laid round the whirl.
# Entry: nothing. Exit: one task more; the whirl's model has its texture places.
.section .text.SetUpNightmare, "ax", @progbits
.globl SetUpNightmare
SetUpNightmare:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(RunNightmare)
    addiu $a0, $a0, %lo(RunNightmare)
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
    jal StartEffectTask
     nop
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    lui $a0, %hi(nightmare_target)
    lw $a0, %lo(nightmare_target)($a0)
    addu $s0, $v0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    lui $a0, %hi(nightmare_target)
    lw $a0, %lo(nightmare_target)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    addiu $v1, $v0, 0x1B0
    slti $v0, $v1, 0x76D
    bne $v0, $zero, .L801B24F8
     nop
    ori $v1, $zero, 0x76C
.L801B24F8:
    lui $v0, %hi(nightmare_whirl_model)
    addiu $v0, $v0, %lo(nightmare_whirl_model)
    sh $v1, 0x18($s0)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    jal PrepareNightmareWind
     lui $a0, 0x1F80
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
