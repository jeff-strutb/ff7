# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_spark 801B1098 StartLivewireSparks
# WHAT IT DOES: Makes sparks and glows around the attacker's body.
# HOW: Any place inside a box as wide as the body for the sparks; for the glows the box is 144 larger to each side. Sizes are random and go with
#      the body's own. Of the glows there are half as many as of the sparks.
# Entry: the timetable's task, which is not used, and how many sparks. Exit: the attacker's middle and radius are set, new tasks.
.section .text.StartLivewireSparks, "ax", @progbits
.globl StartLivewireSparks
StartLivewireSparks:
    lui $a0, %hi(livewire_attacker)
    lw $a0, %lo(livewire_attacker)($a0)
    addiu $sp, $sp, -0x40
    sw $s4, 0x30($sp)
    addu $s4, $a1, $zero
    sw $ra, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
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
    lui $a2, %hi(livewire_source)
    addiu $a2, $a2, %lo(livewire_source)
    jal GetActorBonePosition
     addu $s3, $zero, $zero
    lui $a0, %hi(livewire_attacker)
    lw $a0, %lo(livewire_attacker)($a0)
    lui $a2, 0x4C34
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $v0
    lhu $a1, 0x0($at)
    ori $a2, $a2, 0x6405
    sll $v0, $a1, 16
    sra $s2, $v0, 16
    sll $v1, $s2, 12
    mult $v1, $a2
    mfhi $a0
    lui $v0, 0x5D9F
    ori $v0, $v0, 0x7391
    mult $v1, $v0
    sll $s1, $s2, 1
    lui $at, %hi(D_801E39CA)
    sh $a1, %lo(D_801E39CA)($at)
    sra $a0, $a0, 7
    sra $v1, $v1, 31
    subu $s5, $a0, $v1
    mfhi $v0
    sra $v0, $v0, 7
    blez $s4, .L801B1330
     subu $s6, $v0, $v1
.L801B1188:
    lui $a0, %hi(DrawLivewireSparkTask)
    addiu $a0, $a0, %lo(DrawLivewireSparkTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lui $a1, %hi(livewire_source)
    addiu $a1, $a1, %lo(livewire_source)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042BE0
     nop
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B11E8
     nop
    break 7
.L801B11E8:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B1200
     lui $at, 0x8000
    bne $v0, $at, .L801B1200
     nop
    break 6
.L801B1200:
    mfhi $v1
    lhu $v0, 0x4($s0)
    subu $v1, $v1, $s2
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x4($s0)
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B1228
     nop
    break 7
.L801B1228:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B1240
     lui $at, 0x8000
    bne $v0, $at, .L801B1240
     nop
    break 6
.L801B1240:
    mfhi $v1
    lhu $v0, 0x6($s0)
    subu $v1, $v1, $s2
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x6($s0)
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B1268
     nop
    break 7
.L801B1268:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B1280
     lui $at, 0x8000
    bne $v0, $at, .L801B1280
     nop
    break 6
.L801B1280:
    mfhi $v1
    lhu $v0, 0x8($s0)
    subu $v1, $v1, $s2
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x8($s0)
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    sll $v0, $v0, 11
    jal func_80042BE0
     sh $v0, 0xC($s0)
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 11
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 9
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x500
    mult $s5, $v0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042BE0
     sh $v0, 0x18($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1310
     addiu $s3, $s3, 0x1
    addiu $v0, $v1, 0x3F
.L801B1310:
    sra $v0, $v0, 6
    sll $v0, $v0, 6
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x50
    sh $v0, 0x1A($s0)
    slt $v0, $s3, $s4
    bne $v0, $zero, .L801B1188
     nop
.L801B1330:
    addiu $s2, $s2, 0x90
    sll $s1, $s2, 1
    sra $v0, $s4, 1
    blez $v0, .L801B14DC
     addu $s3, $zero, $zero
.L801B1344:
    lui $a0, %hi(DrawLivewireGlowTask)
    addiu $a0, $a0, %lo(DrawLivewireGlowTask)
    jal StartEffectTask
     addiu $s3, $s3, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lui $a1, %hi(livewire_source)
    addiu $a1, $a1, %lo(livewire_source)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042BE0
     nop
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B13A4
     nop
    break 7
.L801B13A4:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B13BC
     lui $at, 0x8000
    bne $v0, $at, .L801B13BC
     nop
    break 6
.L801B13BC:
    mfhi $v1
    lhu $v0, 0x4($s0)
    subu $v1, $v1, $s2
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x4($s0)
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B13E4
     nop
    break 7
.L801B13E4:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B13FC
     lui $at, 0x8000
    bne $v0, $at, .L801B13FC
     nop
    break 6
.L801B13FC:
    mfhi $v1
    lhu $v0, 0x6($s0)
    subu $v1, $v1, $s2
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x6($s0)
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B1424
     nop
    break 7
.L801B1424:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B143C
     lui $at, 0x8000
    bne $v0, $at, .L801B143C
     nop
    break 6
.L801B143C:
    mfhi $v1
    lhu $v0, 0x8($s0)
    subu $v1, $v1, $s2
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x8($s0)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 10
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x500
    mult $s6, $v0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042BE0
     sh $v0, 0x18($s0)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x40
    sh $v0, 0x1A($s0)
    sra $v0, $s4, 1
    slt $v0, $s3, $v0
    bne $v0, $zero, .L801B1344
     nop
.L801B14DC:
    lw $ra, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_spark 801B1508 DirectLivewireTask
# WHAT IT DOES: Runs Livewire: starts everything that is seen of it, each in its frame, shakes the targets and darkens the stage.
# HOW: Sparks around the attacker all the time, at first in one frame of three, later in every frame and most in frames 38 to 62. Every fourth frame
#      from 39 to 55 a wave from the attacker. In frames 40 to 55 a bolt and a streak each, which end anywhere in a box around the targets; the
#      streak begins a third of the way beyond, as measured from the attacker, and flies across that line. In frames 42 to 60 two flashes each, and
#      the targets jump by 32 to one side and the other. The stage gets dark in the first 8 frames and light again in the last 8. In frame 75 the
#      targets are hit; in frame 80 they stand where they stood before, and the task ends.
# Entry: nothing; the running task has the middle and the size of the box. Exit: new tasks, the targets' places, the stage's fade.
.section .text.DirectLivewireTask, "ax", @progbits
.globl DirectLivewireTask
DirectLivewireTask:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x78
    sw $ra, 0x74($sp)
    sw $fp, 0x70($sp)
    sw $s7, 0x6C($sp)
    sw $s6, 0x68($sp)
    sw $s5, 0x64($sp)
    sw $s4, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    bne $v0, $zero, .L801B1FE0
     sw $s0, 0x50($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s5, $v0, $v1
    lhu $v1, 0x2($s5)
    nop
    sll $a1, $v1, 16
    sra $a0, $a1, 16
    slti $v0, $a0, 0x10
    bne $v0, $zero, .L801B15D4
     lui $v0, 0x5555
    slti $v0, $a0, 0x19
    beq $v0, $zero, .L801B1590
     andi $v0, $v1, 0x1
    beq $v0, $zero, .L801B1618
     addu $a0, $s5, $zero
    j .L801B160C
     nop
.L801B1590:
    slti $v0, $a0, 0x26
    bne $v0, $zero, .L801B1608
     slti $v0, $a0, 0x3F
    beq $v0, $zero, .L801B15B0
     slti $v0, $a0, 0x41
    addu $a0, $s5, $zero
    j .L801B1610
     ori $a1, $zero, 0x2
.L801B15B0:
    bne $v0, $zero, .L801B1608
     slti $v0, $a0, 0x50
    beq $v0, $zero, .L801B15D0
     andi $v0, $v1, 0x1
    beq $v0, $zero, .L801B1618
     addu $a0, $s5, $zero
    j .L801B160C
     nop
.L801B15D0:
    lui $v0, 0x5555
.L801B15D4:
    ori $v0, $v0, 0x5556
    mult $a0, $v0
    sra $v0, $a1, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $v0, $a0, $v0
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x1
    bne $v0, $v1, .L801B1618
     nop
.L801B1608:
    addu $a0, $s5, $zero
.L801B160C:
    ori $a1, $zero, 0x1
.L801B1610:
    jal StartLivewireSparks
     nop
.L801B1618:
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0x6
    bne $v1, $v0, .L801B1648
     ori $v0, $zero, 0x26
    lui $a0, %hi(livewire_source)
    addiu $a0, $a0, %lo(livewire_source)
    jal GetSoundPan
     nop
    ori $a0, $zero, 0x28
    addu $a1, $v0, $zero
    j .L801B1684
     ori $a2, $zero, 0x183
.L801B1648:
    bne $v1, $v0, .L801B1660
     ori $v0, $zero, 0x41
    ori $a0, $zero, 0x29
    ori $a1, $zero, 0x40
    j .L801B1684
     ori $a2, $zero, 0x176
.L801B1660:
    bne $v1, $v0, .L801B168C
     nop
    lui $a0, %hi(livewire_source)
    addiu $a0, $a0, %lo(livewire_source)
    jal GetSoundPan
     nop
    ori $a0, $zero, 0x28
    addu $a1, $v0, $zero
    addu $a2, $zero, $zero
.L801B1684:
    jal PlayEffectSound
     nop
.L801B168C:
    lhu $v1, 0x2($s5)
    nop
    addiu $v0, $v1, -0x25
    sltiu $v0, $v0, 0x14
    beq $v0, $zero, .L801B1744
     sll $v0, $v1, 16
    sra $a0, $v0, 16
    addiu $v1, $a0, 0x1
    bgez $v1, .L801B16B8
     addu $v0, $v1, $zero
    addiu $v0, $a0, 0x4
.L801B16B8:
    sra $s0, $v0, 2
    sll $v0, $s0, 2
    bne $v1, $v0, .L801B1744
     nop
    lui $a0, %hi(DrawLivewireWaveTask)
    addiu $a0, $a0, %lo(DrawLivewireWaveTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s2, $v0, $v1
    lui $a1, %hi(livewire_source)
    addiu $a1, $a1, %lo(livewire_source)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x7($s2)
    swr $v0, 0x4($s2)
    swl $v1, 0xB($s2)
    swr $v1, 0x8($s2)
    lui $v0, 0x91A2
    sh $zero, 0x18($s2)
    lui $v1, %hi(D_801E39CA)
    lh $v1, %lo(D_801E39CA)($v1)
    ori $v0, $v0, 0xB3C5
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 9
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0x1A($s2)
.L801B1744:
    lhu $v0, 0x2($s5)
    ori $fp, $zero, 0xFFD8
    addu $v0, $v0, $fp
    andi $v0, $v0, 0xFFFF
    sltiu $v0, $v0, 0x10
    beq $v0, $zero, .L801B1C58
     nop
    lui $a0, %hi(DrawLivewireBoltTask)
    addiu $a0, $a0, %lo(DrawLivewireBoltTask)
    lhu $s0, 0x18($s5)
    lh $s4, 0x1A($s5)
    sll $s0, $s0, 16
    sra $s3, $s0, 16
    jal StartEffectTask
     sll $s1, $s3, 1
    sll $v0, $v0, 5
    lui $s7, %hi(effect_tasks)
    addiu $s7, $s7, %lo(effect_tasks)
    addu $s2, $v0, $s7
    lwl $v0, 0x7($s5)
    lwr $v0, 0x4($s5)
    lwl $v1, 0xB($s5)
    lwr $v1, 0x8($s5)
    swl $v0, 0x7($s2)
    swr $v0, 0x4($s2)
    swl $v1, 0xB($s2)
    swr $v1, 0x8($s2)
    jal func_80042BE0
     lui $s6, 0x5555
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B17C8
     nop
    break 7
.L801B17C8:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B17E0
     lui $at, 0x8000
    bne $v0, $at, .L801B17E0
     nop
    break 6
.L801B17E0:
    mfhi $v1
    lhu $v0, 0x4($s2)
    subu $v1, $v1, $s3
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x4($s2)
    sll $v1, $s4, 1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B180C
     nop
    break 7
.L801B180C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1824
     lui $at, 0x8000
    bne $v0, $at, .L801B1824
     nop
    break 6
.L801B1824:
    mfhi $v1
    ori $s6, $s6, 0x5556
    mult $s3, $s6
    sra $s0, $s0, 31
    mfhi $v0
    subu $v0, $v0, $s0
    sll $s3, $v0, 1
    sll $s1, $v0, 2
    lhu $v0, 0x6($s2)
    subu $v1, $v1, $s4
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x6($s2)
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B1868
     nop
    break 7
.L801B1868:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B1880
     lui $at, 0x8000
    bne $v0, $at, .L801B1880
     nop
    break 6
.L801B1880:
    mfhi $v1
    lhu $v0, 0x8($s2)
    subu $v1, $v1, $s3
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x8($s2)
    lui $v1, 0x38E3
    ori $v1, $v1, 0x8E39
    mult $v0, $v1
    ori $s3, $zero, 0x1800
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    addiu $s1, $v0, 0xE00
    mult $s1, $s3
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x18($s2)
    lhu $v0, 0x2($s5)
    nop
    addu $v0, $v0, $fp
    andi $v0, $v0, 0xFFFF
    sltiu $v0, $v0, 0x10
    beq $v0, $zero, .L801B1C58
     nop
    lui $a0, %hi(DrawLivewireStreakTask)
    addiu $a0, $a0, %lo(DrawLivewireStreakTask)
    lhu $s0, 0x18($s5)
    lh $s4, 0x1A($s5)
    sll $s0, $s0, 16
    sra $s3, $s0, 16
    jal StartEffectTask
     sll $s1, $s3, 1
    sll $v0, $v0, 5
    addu $s2, $v0, $s7
    lwl $v0, 0x7($s5)
    lwr $v0, 0x4($s5)
    lwl $v1, 0xB($s5)
    lwr $v1, 0x8($s5)
    swl $v0, 0x7($s2)
    swr $v0, 0x4($s2)
    swl $v1, 0xB($s2)
    swr $v1, 0x8($s2)
    jal func_80042BE0
     sra $s0, $s0, 31
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B1958
     nop
    break 7
.L801B1958:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B1970
     lui $at, 0x8000
    bne $v0, $at, .L801B1970
     nop
    break 6
.L801B1970:
    mfhi $v1
    lhu $v0, 0x4($s2)
    subu $v1, $v1, $s3
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x4($s2)
    sll $v1, $s4, 1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B199C
     nop
    break 7
.L801B199C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B19B4
     lui $at, 0x8000
    bne $v0, $at, .L801B19B4
     nop
    break 6
.L801B19B4:
    mfhi $v1
    mult $s3, $s6
    mfhi $v0
    subu $v0, $v0, $s0
    sll $s3, $v0, 1
    sll $s1, $v0, 2
    lhu $v0, 0x6($s2)
    subu $v1, $v1, $s4
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x6($s2)
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B19F0
     nop
    break 7
.L801B19F0:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B1A08
     lui $at, 0x8000
    bne $v0, $at, .L801B1A08
     nop
    break 6
.L801B1A08:
    mfhi $v1
    lhu $v0, 0x8($s2)
    subu $v1, $v1, $s3
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x8($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1A30
     addiu $a0, $sp, 0x10
    addiu $v0, $v1, 0x1F
.L801B1A30:
    sra $v0, $v0, 5
    sll $v0, $v0, 5
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x10
    sh $v0, 0xA($s2)
    lh $v0, 0x4($s2)
    lui $v1, %hi(livewire_source)
    lh $v1, %lo(livewire_source)($v1)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x10($sp)
    lh $v0, 0x6($s2)
    lui $v1, %hi(D_801E39C6)
    lh $v1, %lo(D_801E39C6)($v1)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x14($sp)
    lh $v0, 0x8($s2)
    lui $v1, %hi(D_801E39C8)
    lh $v1, %lo(D_801E39C8)($v1)
    addu $a1, $a0, $zero
    subu $v0, $v0, $v1
    jal func_80039EC4
     sw $v0, 0x18($sp)
    jal SquareRoot0
     addu $a0, $v0, $zero
    mult $v0, $s6
    sra $v0, $v0, 31
    mfhi $v1
    lw $a0, 0x10($sp)
    subu $s3, $v1, $v0
    mult $s3, $a0
    lhu $v1, 0x4($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x4($s2)
    lw $v0, 0x14($sp)
    nop
    mult $s3, $v0
    lhu $v1, 0x6($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x6($s2)
    lw $v0, 0x18($sp)
    nop
    mult $s3, $v0
    lhu $v1, 0x8($s2)
    ori $v0, $zero, 0x8
    sh $v0, 0x18($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal func_80042BE0
     sh $v1, 0x8($s2)
    lui $v1, 0x9C09
    ori $v1, $v1, 0xC09D
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 8
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xF0
    sll $v0, $v0, 1
    sh $v0, 0x1A($s2)
    lh $v0, 0x6($s2)
    lh $v1, 0x8($s2)
    subu $v0, $zero, $v0
    subu $v0, $v0, $v1
    sw $v0, 0x10($sp)
    lh $v0, 0x4($s2)
    lh $v1, 0x8($s2)
    addiu $a0, $sp, 0x10
    subu $v0, $v0, $v1
    sw $v0, 0x14($sp)
    lh $v0, 0x4($s2)
    lh $v1, 0x6($s2)
    addu $a1, $a0, $zero
    addu $v0, $v0, $v1
    jal func_80039EC4
     sw $v0, 0x18($sp)
    jal func_80042BE0
     nop
    bgez $v0, .L801B1BA8
     addu $v1, $v0, $zero
    addiu $v1, $v0, 0xFFF
.L801B1BA8:
    sra $s3, $v1, 12
    sll $a0, $s3, 12
    subu $a0, $v0, $a0
    addiu $s0, $sp, 0x30
    addu $a1, $s0, $zero
    jal BuildAxisAngleMatrix
     addiu $a2, $sp, 0x20
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    jal ApplyMatrixLV
     addu $a2, $a1, $zero
    lhu $v0, 0x10($sp)
    nop
    sh $v0, 0xC($s2)
    lhu $v0, 0x14($sp)
    nop
    sh $v0, 0xE($s2)
    lhu $v0, 0x18($sp)
    jal func_80042BE0
     sh $v0, 0x10($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1C0C
     sra $v0, $v0, 3
    addiu $v0, $v1, 0x7
    sra $v0, $v0, 3
.L801B1C0C:
    sll $v0, $v0, 3
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0xA
    sll $v1, $v0, 16
    lh $a0, 0x1A($s2)
    sra $v1, $v1, 16
    div $zero, $a0, $v1
    bne $v1, $zero, .L801B1C34
     nop
    break 7
.L801B1C34:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1C4C
     lui $at, 0x8000
    bne $a0, $at, .L801B1C4C
     nop
    break 6
.L801B1C4C:
    mflo $a0
    sh $v0, 0x1C($s2)
    sh $a0, 0x1A($s2)
.L801B1C58:
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, -0x2A
    sltiu $v0, $v0, 0x13
    beq $v0, $zero, .L801B1E9C
     ori $s6, $zero, 0x1CCC
    addu $s0, $zero, $zero
    lh $s3, 0x18($s5)
    lh $s4, 0x1A($s5)
    sll $s1, $s3, 1
.L801B1C80:
    lui $a0, %hi(DrawLivewireFlashTask)
    addiu $a0, $a0, %lo(DrawLivewireFlashTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s2, $v0, $v1
    lwl $v0, 0x7($s5)
    lwr $v0, 0x4($s5)
    lwl $v1, 0xB($s5)
    lwr $v1, 0x8($s5)
    swl $v0, 0x7($s2)
    swr $v0, 0x4($s2)
    swl $v1, 0xB($s2)
    swr $v1, 0x8($s2)
    jal func_80042BE0
     nop
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B1CD8
     nop
    break 7
.L801B1CD8:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B1CF0
     lui $at, 0x8000
    bne $v0, $at, .L801B1CF0
     nop
    break 6
.L801B1CF0:
    mfhi $v1
    lhu $v0, 0x4($s2)
    subu $v1, $v1, $s3
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x4($s2)
    sll $v1, $s4, 1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B1D1C
     nop
    break 7
.L801B1D1C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1D34
     lui $at, 0x8000
    bne $v0, $at, .L801B1D34
     nop
    break 6
.L801B1D34:
    mfhi $v1
    lhu $v0, 0x6($s2)
    subu $v1, $v1, $s4
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x6($s2)
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B1D5C
     nop
    break 7
.L801B1D5C:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B1D74
     lui $at, 0x8000
    bne $v0, $at, .L801B1D74
     nop
    break 6
.L801B1D74:
    mfhi $v1
    lhu $v0, 0x8($s2)
    subu $v1, $v1, $s3
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x8($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1D9C
     addiu $s0, $s0, 0x1
    addiu $v0, $v1, 0xFFF
.L801B1D9C:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x200
    mult $s6, $v0
    sh $zero, 0x1C($s2)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x18($s2)
    slti $v0, $s0, 0x2
    bne $v0, $zero, .L801B1C80
     ori $t0, $zero, 0x1
    ori $s3, $zero, 0x20
    addu $s0, $zero, $zero
    lui $a2, %hi(livewire_targets)
    lw $a2, %lo(livewire_targets)($a2)
    lui $a3, %hi(livewire_shakes)
    addiu $a3, $a3, %lo(livewire_shakes)
    addu $a1, $zero, $zero
    addu $a0, $zero, $zero
.L801B1DEC:
    sllv $v0, $t0, $s0
    and $v0, $v0, $a2
    beq $v0, $zero, .L801B1E88
     nop
    lui $at, %hi(D_801E3A22)
    addiu $at, $at, %lo(D_801E3A22)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B1E20
     addu $s1, $s3, $zero
    subu $s1, $zero, $s3
.L801B1E20:
    lui $at, %hi(livewire_shakes)
    addiu $at, $at, %lo(livewire_shakes)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B1E44
     addu $v1, $a0, $a3
    subu $s1, $zero, $s1
.L801B1E44:
    lui $at, %hi(livewire_home_places)
    addiu $at, $at, %lo(livewire_home_places)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    addu $v0, $v0, $s1
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801E3A22)
    addiu $at, $at, %lo(D_801E3A22)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x6($v1)
.L801B1E88:
    addiu $a1, $a1, 0xB9C
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B1DEC
     addiu $a0, $a0, 0x8
.L801B1E9C:
    lh $v1, 0x2($s5)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B1EE0
     slti $v0, $v1, 0x48
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lh $v1, 0x2($s5)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    j .L801B1F04
     sll $s1, $v0, 6
.L801B1EE0:
    bne $v0, $zero, .L801B1F00
     ori $s1, $zero, 0xA00
    addiu $v0, $v1, -0x48
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    ori $v0, $zero, 0xA00
    subu $s1, $v0, $v1
.L801B1F00:
    lh $v1, 0x2($s5)
.L801B1F04:
    ori $v0, $zero, 0x4B
    bne $v1, $v0, .L801B1F48
     nop
    addu $s0, $zero, $zero
    ori $s2, $zero, 0x1
.L801B1F18:
    lui $v1, %hi(livewire_targets)
    lw $v1, %lo(livewire_targets)($v1)
    sllv $v0, $s2, $s0
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B1F38
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B1F38:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B1F18
     nop
.L801B1F48:
    lh $v0, 0x2($s5)
    nop
    slti $v0, $v0, 0x50
    bne $v0, $zero, .L801B1FC8
     nop
    addu $s0, $zero, $zero
    ori $t0, $zero, 0x1
    lui $a3, %hi(D_80151E48)
    addiu $a3, $a3, %lo(D_80151E48)
    lui $a2, %hi(livewire_home_places)
    addiu $a2, $a2, %lo(livewire_home_places)
.L801B1F74:
    lui $v1, %hi(livewire_targets)
    lw $v1, %lo(livewire_targets)($v1)
    sllv $v0, $t0, $s0
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B1FAC
     addiu $s0, $s0, 0x1
    lwl $v0, 0x3($a2)
    lwr $v0, 0x0($a2)
    lwl $v1, 0x7($a2)
    lwr $v1, 0x4($a2)
    swl $v0, 0x3($a3)
    swr $v0, 0x0($a3)
    swl $v1, 0x7($a3)
    swr $v1, 0x4($a3)
.L801B1FAC:
    addiu $a3, $a3, 0xB9C
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B1F74
     addiu $a2, $a2, 0x8
    addu $s1, $zero, $zero
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B1FC8:
    lui $at, %hi(stage_fade_level)
    sh $s1, %lo(stage_fade_level)($at)
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
.L801B1FE0:
    lw $ra, 0x74($sp)
    lw $fp, 0x70($sp)
    lw $s7, 0x6C($sp)
    lw $s6, 0x68($sp)
    lw $s5, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_spark 801B2014 SetUpLivewireTask
# WHAT IT DOES: Gets Livewire ready and starts it.
# HOW: Runs as a task for one frame. Notes the attacker's middle and radius, sets the box around the targets where the bolts strike, 3456 to each
#      side and 1440 up and down, and keeps the place of every target together with a random number for the way it is shaken.
# Entry: nothing; the targets and the attacker are in the globals. Exit: this task ends, the timetable runs.
.section .text.SetUpLivewireTask, "ax", @progbits
.globl SetUpLivewireTask
SetUpLivewireTask:
    addiu $sp, $sp, -0x30
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s5, 0x24($sp)
    ori $s5, $zero, 0x1
    sw $s4, 0x20($sp)
    lui $s4, %hi(livewire_home_places)
    addiu $s4, $s4, %lo(livewire_home_places)
    sw $s3, 0x1C($sp)
    lui $a0, %hi(livewire_attacker)
    lw $a0, %lo(livewire_attacker)($a0)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x28($sp)
    sw $s1, 0x14($sp)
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
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    lui $a2, %hi(livewire_source)
    addiu $a2, $a2, %lo(livewire_source)
    jal GetActorBonePosition
     addu $s3, $zero, $zero
    lui $a0, %hi(livewire_attacker)
    lw $a0, %lo(livewire_attacker)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    lui $a0, %hi(DirectLivewireTask)
    addiu $a0, $a0, %lo(DirectLivewireTask)
    lui $at, %hi(D_801E39CA)
    sh $v0, %lo(D_801E39CA)($at)
    jal StartEffectTask
     addu $s1, $zero, $zero
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $s0, $v0, 5
    addu $s0, $s0, $v1
    lui $a0, %hi(livewire_targets)
    lw $a0, %lo(livewire_targets)($a0)
    jal GetTargetsCentre
     addiu $a1, $s0, 0x4
    addiu $v0, $zero, -0x360
    sh $v0, 0x6($s0)
    ori $v0, $zero, 0xD80
    sh $v0, 0x18($s0)
    ori $v0, $zero, 0x5A0
    sh $v0, 0x1A($s0)
    sh $zero, 0x1C($s0)
.L801B2134:
    lui $v1, %hi(livewire_targets)
    lw $v1, %lo(livewire_targets)($v1)
    sllv $v0, $s5, $s2
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B21C4
     addiu $s2, $s2, 0x1
    lui $at, %hi(D_80151E4B)
    addiu $at, $at, %lo(D_80151E4B)
    addu $at, $at, $s3
    lwl $v0, 0x0($at)
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
    addu $at, $at, $s3
    lwr $v0, 0x0($at)
    lui $at, %hi(D_80151E4F)
    addiu $at, $at, %lo(D_80151E4F)
    addu $at, $at, $s3
    lwl $v1, 0x0($at)
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $s3
    lwr $v1, 0x0($at)
    swl $v0, 0x3($s4)
    swr $v0, 0x0($s4)
    swl $v1, 0x7($s4)
    swr $v1, 0x4($s4)
    jal func_80042BE0
     nop
    lui $at, %hi(livewire_shakes)
    addiu $at, $at, %lo(livewire_shakes)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801E3A22)
    addiu $at, $at, %lo(D_801E3A22)
    addu $at, $at, $s1
    sh $zero, 0x0($at)
.L801B21C4:
    addiu $s4, $s4, 0x8
    addiu $s3, $s3, 0xB9C
    slti $v0, $s2, 0xA
    bne $v0, $zero, .L801B2134
     addiu $s1, $s1, 0x8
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
