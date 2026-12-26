# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wep3 801B16EC RunEmeraldBeam
# WHAT IT DOES: The timetable of the attack.
# HOW: Smoke rises around the eye in frames 6 to 40, three balls of light come in frame 14, the lines of light in frame 20 and the flash in frame 60.
#      In every second frame from 64 to 94 a shot goes to a place around the middle of the targets. The camera shakes in frames 66 to 110. The stage
#      goes dark from frame 20 on and comes back from frame 122 on. The hits are shown in frame 120 and the attack ends in frame 130. Nothing
#      happens while the battle is paused.
# Entry: nothing; the running task is the timetable: target is the number of the next shot's tail. Exit: tasks of the parts, the stage's colour and
#        the shake of the camera.
.section .text.RunEmeraldBeam, "ax", @progbits
.globl RunEmeraldBeam
RunEmeraldBeam:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x48
    sw $ra, 0x44($sp)
    sw $fp, 0x40($sp)
    sw $s7, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    bne $v0, $zero, .L801B21C4
     sw $s0, 0x20($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x40
    beq $v0, $zero, .L801B1834
     nop
    lui $a0, %hi(emerald_beam_user)
    lw $a0, %lo(emerald_beam_user)($a0)
    lui $s0, %hi(emerald_beam_eye)
    addiu $s0, $s0, %lo(emerald_beam_eye)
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
     addu $a2, $s0, $zero
    lui $a0, %hi(emerald_beam_direction)
    addiu $a0, $a0, %lo(emerald_beam_direction)
    lui $a2, %hi(emerald_beam_user)
    lw $a2, %lo(emerald_beam_user)($a2)
    nop
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    lui $v1, %hi(emerald_beam_target_center)
    lh $v1, %lo(emerald_beam_target_center)($v1)
    lh $a2, 0x0($s0)
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $v0
    lhu $a3, 0x0($at)
    subu $v1, $v1, $a2
    sw $v1, 0x0($a0)
    lui $v0, %hi(D_801EB6C2)
    lh $v0, %lo(D_801EB6C2)($v0)
    lui $a2, %hi(D_801EB6CA)
    lh $a2, %lo(D_801EB6CA)($a2)
    lui $v1, %hi(D_801EB6C4)
    lh $v1, %lo(D_801EB6C4)($v1)
    lui $t0, %hi(D_801EB6CC)
    lh $t0, %lo(D_801EB6CC)($t0)
    addiu $a3, $a3, 0x100
    lui $at, %hi(D_801EB6CE)
    sh $a3, %lo(D_801EB6CE)($at)
    subu $v0, $v0, $a2
    subu $v1, $v1, $t0
    lui $at, %hi(D_801EB6DC)
    sw $v0, %lo(D_801EB6DC)($at)
    lui $at, %hi(D_801EB6E0)
    sw $v1, %lo(D_801EB6E0)($at)
    jal func_8003A08C
     addu $a1, $a0, $zero
.L801B1834:
    lhu $v1, 0x2($s4)
    nop
    addiu $v0, $v1, -0x6
    sltiu $v0, $v0, 0x23
    beq $v0, $zero, .L801B1AAC
     sll $v0, $v1, 16
    sra $v1, $v0, 16
    slti $v0, $v1, 0x14
    beq $v0, $zero, .L801B1864
     slti $v0, $v1, 0x1E
    j .L801B1870
     ori $s6, $zero, 0x3
.L801B1864:
    beq $v0, $zero, .L801B1870
     ori $s6, $zero, 0x1
    ori $s6, $zero, 0x2
.L801B1870:
    ori $fp, $zero, 0x4CC
    beq $s6, $zero, .L801B1AAC
     addu $s3, $zero, $zero
    lui $s5, %hi(D_801EB6CE)
    addiu $s5, $s5, %lo(D_801EB6CE)
    lui $s7, 0x51EB
    ori $s7, $s7, 0x851F
.L801B188C:
    lui $a0, %hi(DrawEmeraldBeamBubble)
    addiu $a0, $a0, %lo(DrawEmeraldBeamBubble)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s1, $v0, $v1
    addu $v1, $v0, $zero
    bgez $v1, .L801B18C0
     nop
    addiu $v0, $v1, 0xFFF
.L801B18C0:
    sra $s2, $v0, 12
    sll $v0, $s2, 12
    jal func_80042DA8
     subu $s2, $v1, $v0
    lui $a0, 0x5555
    lhu $a2, 0x0($s5)
    ori $a0, $a0, 0x5556
    sll $a2, $a2, 16
    sra $v1, $a2, 16
    mult $v1, $a0
    mfhi $a3
    mult $v0, $s7
    addu $a0, $s2, $zero
    sra $a2, $a2, 31
    subu $a2, $a3, $a2
    sll $a2, $a2, 16
    sra $a2, $a2, 15
    mfhi $v1
    sra $a1, $v1, 5
    sra $v1, $v0, 31
    subu $a1, $a1, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    addu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    jal rcos
     addu $s0, $a2, $v0
    mult $v0, $s0
    lhu $v0, -0x6($s5)
    mflo $t1
    sra $v1, $t1, 12
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x4($s1)
    mult $v0, $s7
    lhu $a2, -0x4($s5)
    addu $a0, $s2, $zero
    addiu $a2, $a2, 0xC8
    mfhi $v1
    sra $a1, $v1, 7
    sra $v1, $v0, 31
    subu $a1, $a1, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    addu $v1, $v1, $a1
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    subu $a2, $a2, $v0
    jal rsin
     sh $a2, 0x6($s1)
    mult $v0, $s0
    lhu $v0, -0x2($s5)
    mflo $t1
    sra $v1, $t1, 12
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x8($s1)
    lui $v1, 0xB60B
    ori $v1, $v1, 0x60B7
    mult $v0, $v1
    addu $a0, $s2, $zero
    sra $a1, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 6
    subu $v1, $v1, $a1
    sll $a1, $v1, 1
    addu $a1, $a1, $v1
    sll $v1, $a1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    jal rcos
     addiu $s0, $v0, 0x5A
    mult $v0, $s0
    mflo $t1
    sra $v0, $t1, 12
    jal func_80042DA8
     sh $v0, 0xC($s1)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    addu $a0, $s2, $zero
    mfhi $v1
    sra $a1, $v1, 3
    sra $v1, $v0, 31
    subu $a1, $a1, $v1
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1A
    subu $v0, $zero, $v0
    jal rsin
     sh $v0, 0xE($s1)
    mult $v0, $s0
    mflo $t1
    sra $v0, $t1, 12
    jal func_80042DA8
     sh $v0, 0x10($s1)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    mfhi $v1
    sra $a0, $v1, 8
    sra $v1, $v0, 31
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    addiu $s2, $v0, 0xD00
    mult $fp, $s2
    addiu $s3, $s3, 0x1
    mflo $t1
    sra $v0, $t1, 12
    sh $v0, 0x14($s1)
    slt $v0, $s3, $s6
    bne $v0, $zero, .L801B188C
     nop
.L801B1AAC:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0xE
    bne $v1, $v0, .L801B1E00
     ori $v0, $zero, 0x14
    ori $fp, $zero, 0x14CC
    addu $s3, $zero, $zero
    lui $v0, %hi(emerald_ball_center)
    addiu $v0, $v0, %lo(emerald_ball_center)
    addu $s6, $v0, $zero
    lui $s7, 0x2AAA
    ori $s7, $s7, 0xAAAB
    addu $s5, $zero, $zero
    lui $v1, %hi(emerald_beam_direction)
    lw $v1, %lo(emerald_beam_direction)($v1)
    lui $a0, %hi(D_801EB6DC)
    lw $a0, %lo(D_801EB6DC)($a0)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    lui $v1, %hi(emerald_beam_eye)
    lhu $v1, %lo(emerald_beam_eye)($v1)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sll $v0, $a0, 4
    subu $v0, $v0, $a0
    sll $v0, $v0, 4
    sra $v0, $v0, 12
    sh $v1, 0x0($s6)
    lui $v1, %hi(D_801EB6CA)
    lhu $v1, %lo(D_801EB6CA)($v1)
    lui $a0, %hi(D_801EB6E0)
    lw $a0, %lo(D_801EB6E0)($a0)
    addu $v1, $v1, $v0
    sll $v0, $a0, 4
    subu $v0, $v0, $a0
    sll $v0, $v0, 4
    lui $at, %hi(D_801EB6D2)
    sh $v1, %lo(D_801EB6D2)($at)
    lui $v1, %hi(D_801EB6CC)
    lhu $v1, %lo(D_801EB6CC)($v1)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801EB6D4)
    sh $v1, %lo(D_801EB6D4)($at)
.L801B1B5C:
    lui $a0, %hi(DrawEmeraldBeamBall)
    addiu $a0, $a0, %lo(DrawEmeraldBeamBall)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s1, $v0, $v1
    addu $v1, $v0, $zero
    bgez $v1, .L801B1B94
     sra $v0, $v0, 10
    addiu $v0, $v1, 0x3FF
    sra $v0, $v0, 10
.L801B1B94:
    sll $v0, $v0, 10
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x200
    mult $v0, $s3
    mflo $s2
    jal func_80042DA8
     nop
    lui $v1, 0xEA0E
    ori $v1, $v1, 0xA0EB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $t1
    addu $a0, $t1, $v0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    ori $v1, $zero, 0x118
    subu $s0, $v1, $v0
    addu $s0, $s0, $s5
    jal rcos
     addu $a0, $s2, $zero
    mult $v0, $s0
    lhu $v0, 0x0($s6)
    mflo $v1
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x4($s1)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    addu $a0, $s2, $zero
    lhu $a2, 0x2($s6)
    sra $v1, $v0, 31
    addiu $a2, $a2, -0x50
    mfhi $t1
    sra $a1, $t1, 6
    subu $a1, $a1, $v1
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    subu $a2, $a2, $v0
    jal rsin
     sh $a2, 0x6($s1)
    mult $v0, $s0
    lhu $v0, 0x4($s6)
    mflo $v1
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x8($s1)
    lui $v1, 0x38E3
    ori $v1, $v1, 0x8E39
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $t1
    sra $a0, $t1, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    jal func_80042DA8
     addiu $s2, $v0, 0xB00
    addu $v1, $v0, $zero
    bgez $v1, .L801B1CC0
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B1CC0:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0xC($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1CE4
     sra $v0, $v0, 7
    addiu $v0, $v1, 0x7F
    sra $v0, $v0, 7
.L801B1CE4:
    sll $v0, $v0, 7
    subu $v0, $v1, $v0
    lhu $v1, 0xC($s1)
    addiu $v0, $v0, 0x40
    sh $v0, 0xE($s1)
    sll $v1, $v1, 16
    sra $v1, $v1, 17
    jal func_80042DA8
     sh $v1, 0x10($s1)
    mult $v0, $s7
    mfhi $v1
    mult $fp, $s2
    sh $zero, 0x14($s1)
    sra $a0, $v1, 4
    sra $v1, $v0, 31
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x20
    sh $v0, 0x12($s1)
    mflo $t1
    sra $v0, $t1, 12
    jal func_80042DA8
     sh $v0, 0x16($s1)
    mult $v0, $s7
    sra $a0, $v0, 31
    mfhi $v1
    subu $a0, $v1, $a0
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x1C($s1)
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    mfhi $v1
    addu $a0, $v1, $v0
    sra $a0, $a0, 3
    sra $v1, $v0, 31
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1C
    sll $v1, $v0, 16
    lh $a0, 0x16($s1)
    sra $v1, $v1, 16
    div $zero, $a0, $v1
    bne $v1, $zero, .L801B1DC4
     nop
    break 7
.L801B1DC4:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1DDC
     lui $at, 0x8000
    bne $a0, $at, .L801B1DDC
     nop
    break 6
.L801B1DDC:
    mflo $a0
    addiu $s5, $s5, 0x46
    addiu $s3, $s3, 0x1
    sh $v0, 0x1E($s1)
    slti $v0, $s3, 0x3
    bne $v0, $zero, .L801B1B5C
     sh $a0, 0x16($s1)
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x14
.L801B1E00:
    bne $v1, $v0, .L801B1E2C
     nop
    lui $a0, %hi(StartEmeraldBeamLines)
    addiu $a0, $a0, %lo(StartEmeraldBeamLines)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $at, %hi(D_80162994)
    addiu $at, $at, %lo(D_80162994)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
.L801B1E2C:
    lhu $v1, 0x2($s4)
    nop
    addiu $v0, $v1, -0x40
    sltiu $v0, $v0, 0x1F
    beq $v0, $zero, .L801B1FA8
     andi $v0, $v1, 0x1
    bne $v0, $zero, .L801B1FA8
     nop
    lui $a0, %hi(RunEmeraldBeamShot)
    addiu $a0, $a0, %lo(RunEmeraldBeamShot)
    jal StartEffectTask
     lui $s0, 0x7728
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    lui $a1, %hi(emerald_beam_target_center)
    addiu $a1, $a1, %lo(emerald_beam_target_center)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    jal func_80042DA8
     ori $s0, $s0, 0x773
    mult $v0, $s0
    lhu $a1, 0x4($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, 0x898
    mfhi $t1
    sra $a0, $t1, 11
    subu $a0, $a0, $v1
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    subu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x4($s1)
    lui $v1, 0x5D9F
    ori $v1, $v1, 0x7391
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $t1
    sra $a0, $t1, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x96
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0x6($s1)
    mult $v0, $s0
    lhu $a1, 0x8($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, 0x44C
    mfhi $t1
    sra $a0, $t1, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    subu $a1, $a1, $v0
    sh $a1, 0x8($s1)
    lhu $v0, 0x1C($s4)
    nop
    sh $v0, 0x1C($s1)
    lhu $v0, 0x1C($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x1C($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L801B1FA8
     nop
    sh $zero, 0x1C($s4)
.L801B1FA8:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x3C
    bne $v1, $v0, .L801B200C
     nop
    lui $a0, %hi(DrawEmeraldBeamFlash)
    addiu $a0, $a0, %lo(DrawEmeraldBeamFlash)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    lui $a1, %hi(emerald_beam_eye)
    addiu $a1, $a1, %lo(emerald_beam_eye)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    ori $v0, $zero, 0xAAA
    sh $v0, 0x16($s1)
    sh $v0, 0x14($s1)
.L801B200C:
    lhu $v1, 0x2($s4)
    nop
    addiu $v0, $v1, -0x42
    sltiu $v0, $v0, 0x2D
    beq $v0, $zero, .L801B2038
     andi $v1, $v1, 0x1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lui $at, %hi(cameraShakeY)
    sh $v0, %lo(cameraShakeY)($at)
.L801B2038:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x6
    bne $v1, $v0, .L801B2070
     ori $v0, $zero, 0x2C
    lui $a0, %hi(emerald_beam_eye)
    addiu $a0, $a0, %lo(emerald_beam_eye)
    jal GetSoundPan
     nop
    ori $a0, $zero, 0x28
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1CF
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x2C
.L801B2070:
    bne $v1, $v0, .L801B2098
     nop
    lui $a0, %hi(emerald_beam_eye)
    addiu $a0, $a0, %lo(emerald_beam_eye)
    jal GetSoundPan
     nop
    ori $a0, $zero, 0x28
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x78
.L801B2098:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x14
    bne $v1, $v0, .L801B20D4
     slti $v0, $v1, 0x14
    lui $a0, %hi(emerald_beam_eye)
    addiu $a0, $a0, %lo(emerald_beam_eye)
    jal GetSoundPan
     nop
    ori $a0, $zero, 0x29
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x217
    lh $v1, 0x2($s4)
    nop
    slti $v0, $v1, 0x14
.L801B20D4:
    beq $v0, $zero, .L801B20FC
     addu $a0, $v1, $zero
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    j .L801B2140
     addu $s0, $zero, $zero
.L801B20FC:
    addiu $v0, $a0, -0x14
    andi $v0, $v0, 0xFFFF
    sltiu $v0, $v0, 0x28
    beq $v0, $zero, .L801B2124
     addiu $v0, $v1, -0x14
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    j .L801B2140
     addu $s0, $v1, $v0
.L801B2124:
    slti $v0, $v1, 0x7A
    bne $v0, $zero, .L801B2140
     ori $s0, $zero, 0x800
    addiu $v0, $v1, -0x7A
    sll $v0, $v0, 8
    ori $v1, $zero, 0x800
    subu $s0, $v1, $v0
.L801B2140:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x78
    bne $v1, $v0, .L801B2188
     nop
    addu $s3, $zero, $zero
    ori $s1, $zero, 0x1
.L801B2158:
    lui $v0, %hi(emerald_beam_targets)
    lw $v0, %lo(emerald_beam_targets)($v0)
    sllv $v1, $s1, $s3
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B2178
     nop
    jal ShowTargetHit
     addu $a0, $s3, $zero
.L801B2178:
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0xA
    bne $v0, $zero, .L801B2158
     nop
.L801B2188:
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x82
    bne $v0, $zero, .L801B21AC
     addiu $v0, $zero, -0x1
    addu $s0, $zero, $zero
    lui $at, %hi(cameraShakeY)
    sh $zero, %lo(cameraShakeY)($at)
    sh $v0, 0x0($s4)
.L801B21AC:
    lui $at, %hi(stage_fade_level)
    sh $s0, %lo(stage_fade_level)($at)
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B21C4:
    lw $ra, 0x44($sp)
    lw $fp, 0x40($sp)
    lw $s7, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine m_wep3 801B21F8 PrepareEmeraldBeam
# WHAT IT DOES: Starts the timetable of the attack.
# HOW: Runs for one frame. It also finds the middle of the targets.
# Entry: nothing; the targets are in the attack's globals. Exit: the timetable's task runs.
.section .text.PrepareEmeraldBeam, "ax", @progbits
.globl PrepareEmeraldBeam
PrepareEmeraldBeam:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(RunEmeraldBeam)
    addiu $a0, $a0, %lo(RunEmeraldBeam)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x18($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $a0, %hi(emerald_beam_targets)
    lw $a0, %lo(emerald_beam_targets)($a0)
    lui $a1, %hi(emerald_beam_target_center)
    addiu $a1, $a1, %lo(emerald_beam_target_center)
    lui $at, %hi(D_80162994)
    addiu $at, $at, %lo(D_80162994)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    jal GetTargetsCentre
     nop
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
