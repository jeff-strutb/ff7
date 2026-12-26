# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_nanntoka 801B14B8 RunPandorasBox
# WHAT IT DOES: Runs Pandora's Box frame by frame.
# HOW: The light of the box comes first. In frame 23 the stage and all actors vanish and in 24 two layers of stars start; meteors come in 34, 35
#      and 37, the question mark in 90. Frame 225 shows the stage and the actors again, 250 tells the battle of the hit on each target, and the
#      task ends at 255.
# Entry: nothing. Exit: the flags of the stage and of the actors.
.section .text.RunPandorasBox, "ax", @progbits
.globl RunPandorasBox
RunPandorasBox:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B1910
     addu $s2, $v0, $v1
    lh $v1, 0x1C($s2)
    nop
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L801B18A0
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0000)
    addiu $at, $at, %lo(D_801B0000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B1520:
    lui $a0, %hi(DrawPandorasBoxLight)
    addiu $a0, $a0, %lo(DrawPandorasBoxLight)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v1, $v0, $v1
    ori $v0, $zero, 0xA3
    sh $zero, 0x14($v1)
    j .L801B1890
     sh $v0, 0x16($v1)
.L801B1550:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x17
    bne $v1, $v0, .L801B15A4
     ori $v0, $zero, 0x18
    addu $s0, $zero, $zero
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    lui $v1, %hi(D_80151909)
    addiu $v1, $v1, %lo(D_80151909)
    ori $v0, $v0, 0x7
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
.L801B1580:
    lbu $v0, 0x0($v1)
    addiu $s0, $s0, 0x1
    ori $v0, $v0, 0x2
    sb $v0, 0x0($v1)
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B1580
     addiu $v1, $v1, 0xB9C
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x18
.L801B15A4:
    bne $v1, $v0, .L801B18A0
     nop
    lui $s0, %hi(DrawPandorasBoxStars)
    addiu $s0, $s0, %lo(DrawPandorasBoxStars)
    jal StartEffectTask
     addu $a0, $s0, $zero
    sll $v0, $v0, 5
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    addu $v1, $v0, $s1
    addu $a0, $s0, $zero
    addiu $v0, $zero, -0x474
    sh $v0, 0x6($v1)
    ori $v0, $zero, 0x4BC8
    sh $v0, 0x8($v1)
    ori $v0, $zero, 0x100
    ori $s0, $zero, 0x4
    sh $v0, 0xC($v1)
    ori $v0, $zero, 0x6
    sh $v0, 0x12($v1)
    ori $v0, $zero, 0xE66
    sh $zero, 0x4($v1)
    sh $s0, 0xE($v1)
    sh $zero, 0x10($v1)
    jal StartEffectTask
     sh $v0, 0x14($v1)
    sll $v0, $v0, 5
    addu $v1, $v0, $s1
    addiu $v0, $zero, -0x460
    sh $v0, 0x6($v1)
    ori $v0, $zero, 0x4A9C
    sh $v0, 0x8($v1)
    ori $v0, $zero, 0x3
    sh $v0, 0xE($v1)
    ori $v0, $zero, 0xD99
    sh $zero, 0x4($v1)
    sh $zero, 0xC($v1)
    sh $zero, 0x10($v1)
    sh $s0, 0x12($v1)
    j .L801B1890
     sh $v0, 0x14($v1)
.L801B1648:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x22
    bne $v1, $v0, .L801B16D4
     ori $v0, $zero, 0x23
    lui $a0, %hi(DrawPandorasBoxMeteor)
    addiu $a0, $a0, %lo(DrawPandorasBoxMeteor)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v1, $v0, $v1
    addiu $v0, $zero, -0x514
    sh $v0, 0x4($v1)
    ori $v0, $zero, 0x64
    sh $v0, 0x6($v1)
    ori $v0, $zero, 0x7D0
    sh $v0, 0x8($v1)
    ori $v0, $zero, 0x3F
    sh $v0, 0xC($v1)
    addiu $v0, $zero, -0xB
    sh $v0, 0xE($v1)
    addiu $v0, $zero, -0x22
    sh $v0, 0x10($v1)
    ori $v0, $zero, 0x20
    sh $v0, 0x16($v1)
    ori $v0, $zero, 0x18
    sh $v0, 0x1A($v1)
    ori $v0, $zero, 0x200
    sh $zero, 0x14($v1)
    sh $zero, 0x18($v1)
    sh $v0, 0x1C($v1)
    sh $zero, 0x1E($v1)
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x23
.L801B16D4:
    bne $v1, $v0, .L801B1754
     nop
    lui $a0, %hi(DrawPandorasBoxMeteor)
    addiu $a0, $a0, %lo(DrawPandorasBoxMeteor)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v1, $v0, $v1
    addiu $v0, $zero, -0x514
    sh $v0, 0x4($v1)
    addiu $v0, $zero, -0x64
    sh $v0, 0x6($v1)
    ori $v0, $zero, 0x898
    sh $v0, 0x8($v1)
    ori $v0, $zero, 0x34
    sh $v0, 0xC($v1)
    ori $v0, $zero, 0x3
    sh $v0, 0xE($v1)
    addiu $v0, $zero, -0x40
    sh $v0, 0x10($v1)
    ori $v0, $zero, 0x14
    sh $v0, 0x16($v1)
    ori $v0, $zero, 0x26
    sh $v0, 0x1A($v1)
    ori $v0, $zero, 0x1F4
    sh $v0, 0x1C($v1)
    ori $v0, $zero, 0x1
    sh $zero, 0x14($v1)
    sh $zero, 0x18($v1)
    sh $v0, 0x1E($v1)
.L801B1754:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x25
    bne $v1, $v0, .L801B18A8
     ori $v0, $zero, 0xFA
    lui $a0, %hi(DrawPandorasBoxMeteor)
    addiu $a0, $a0, %lo(DrawPandorasBoxMeteor)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v1, $v0, $v1
    ori $v0, $zero, 0x514
    sh $v0, 0x4($v1)
    ori $v0, $zero, 0x50
    sh $v0, 0x6($v1)
    ori $v0, $zero, 0x708
    sh $v0, 0x8($v1)
    addiu $v0, $zero, -0x27
    sh $v0, 0xC($v1)
    addiu $v0, $zero, -0x4
    sh $v0, 0xE($v1)
    addiu $v0, $zero, -0x16
    sh $v0, 0x10($v1)
    ori $v0, $zero, 0x1C
    sh $v0, 0x16($v1)
    ori $v0, $zero, 0x24
    sh $v0, 0x1A($v1)
    ori $v0, $zero, 0x199
    sh $v0, 0x1C($v1)
    ori $v0, $zero, 0x2
    sh $zero, 0x14($v1)
    sh $zero, 0x18($v1)
    j .L801B1890
     sh $v0, 0x1E($v1)
.L801B17E0:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x5A
    bne $v1, $v0, .L801B18A8
     ori $v0, $zero, 0xFA
    lui $a0, %hi(DrawPandorasBoxQuestionMark)
    addiu $a0, $a0, %lo(DrawPandorasBoxQuestionMark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v1, $v0, $v1
    addiu $v0, $zero, -0xC8
    sh $v0, 0x4($v1)
    addiu $v0, $zero, -0x28
    sh $v0, 0x6($v1)
    ori $v0, $zero, 0x200
    sh $v0, 0x8($v1)
    addiu $v0, $zero, -0x400
    sh $v0, 0x14($v1)
    ori $v0, $zero, 0x11
    sh $v0, 0x16($v1)
    ori $v0, $zero, 0xB60
    j .L801B1890
     sh $v0, 0x1C($v1)
.L801B1844:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0xE1
    bne $v1, $v0, .L801B18A8
     ori $v0, $zero, 0xFA
    addu $s0, $zero, $zero
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    lui $v1, %hi(D_80151909)
    addiu $v1, $v1, %lo(D_80151909)
    andi $v0, $v0, 0xF8
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
.L801B1874:
    lbu $v0, 0x0($v1)
    addiu $s0, $s0, 0x1
    andi $v0, $v0, 0xFD
    sb $v0, 0x0($v1)
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B1874
     addiu $v1, $v1, 0xB9C
.L801B1890:
    lhu $v0, 0x1C($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x1C($s2)
.L801B18A0:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0xFA
.L801B18A8:
    bne $v1, $v0, .L801B18E8
     nop
    addu $s0, $zero, $zero
    ori $s1, $zero, 0x1
.L801B18B8:
    lui $v1, %hi(pandoras_box_targets)
    lw $v1, %lo(pandoras_box_targets)($v1)
    sllv $v0, $s1, $s0
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B18D8
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B18D8:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B18B8
     nop
.L801B18E8:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0xFF
    bne $v0, $zero, .L801B1900
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B1900:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B1910:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @table m_nanntoka 801B0000 D_801B0000
.section .rodata.D_801B0000, "a", @progbits
.globl D_801B0000
D_801B0000:
    .word .L801B1520
    .word .L801B1550
    .word .L801B1648
    .word .L801B17E0
    .word .L801B1844
    .word .L801B18A0
