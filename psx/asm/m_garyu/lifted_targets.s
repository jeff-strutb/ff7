# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_garyu 801B1C9C LiftFinishingTouchTarget
# WHAT IT DOES: Lifts one target in the wind and lets it fall.
# HOW: It waits its number of frames, then the shadow and the cursor go away. The target rises and turns faster and faster until frame 35. If it will
#      not die, it falls head down in ten frames, stands as before, and dust flies up with a sound. The actors that stand at its place do as it does.
#      It stands still while the battle is paused or the limit break waits for its second part.
# Entry: nothing; the running drawing task holds the target and how it moves. Exit: nothing.
.section .text.LiftFinishingTouchTarget, "ax", @progbits
.globl LiftFinishingTouchTarget
LiftFinishingTouchTarget:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x48
    sw $ra, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    bne $v0, $zero, .L801B2638
     sw $s0, 0x38($sp)
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x1C($s1)
    lh $v1, 0x16($s1)
    lh $s0, 0x14($s1)
    addu $a0, $v0, $zero
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B1E20
     addiu $v0, $a0, 0x1
    sh $v0, 0x1C($s1)
    sll $v0, $v0, 16
    lh $v1, 0x16($s1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B2638
     sll $a1, $s0, 1
    addu $v1, $a1, $s0
    sll $v0, $v1, 2
    subu $v0, $v0, $s0
    sll $a0, $v0, 2
    lui $at, %hi(finishing_touch_lifted)
    addiu $at, $at, %lo(finishing_touch_lifted)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    blez $v0, .L801B2638
     sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    ori $v1, $v1, 0x11
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $at, %hi(D_801D9DDA)
    addiu $at, $at, %lo(D_801D9DDA)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    blez $v0, .L801B2638
     addu $t3, $zero, $zero
    lui $a2, %hi(D_801D9DDC)
    addiu $a2, $a2, %lo(D_801D9DDC)
    addu $a0, $a1, $s0
.L801B1D94:
    sll $a0, $a0, 2
    subu $a0, $a0, $s0
    sll $a0, $a0, 2
    sll $v0, $t3, 2
    addu $v1, $a0, $a2
    addu $v0, $v0, $v1
    lw $a3, 0x0($v0)
    nop
    sll $v1, $a3, 1
    addu $v1, $v1, $a3
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    ori $v1, $v1, 0x11
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $at, %hi(D_801D9DDA)
    addiu $at, $at, %lo(D_801D9DDA)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    addiu $t3, $t3, 0x1
    slt $v0, $t3, $v0
    bne $v0, $zero, .L801B1D94
     addu $a0, $a1, $s0
    j .L801B2638
     nop
.L801B1E20:
    lui $v1, %hi(finishing_touch_state)
    lw $v1, %lo(finishing_touch_state)($v1)
    lui $v0, 0x2000
    and $v0, $v1, $v0
    beq $v0, $zero, .L801B1E40
     addiu $v0, $zero, -0x1
    j .L801B2638
     sh $v0, 0x0($s1)
.L801B1E40:
    lui $v0, 0x4000
    and $v0, $v1, $v0
    bne $v0, $zero, .L801B2638
     sll $v0, $s0, 1
    addu $a2, $v0, $s0
    sll $v0, $a2, 2
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(finishing_touch_lifted)
    addiu $at, $at, %lo(finishing_touch_lifted)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    blez $v0, .L801B2168
     nop
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x23
    beq $v0, $zero, .L801B1F58
     sll $v0, $a2, 5
    subu $v0, $v0, $a2
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $a2, $v0, 2
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $a2
    lh $v0, 0x0($at)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, -0x270F
    bne $v0, $zero, .L801B2064
     sll $t4, $s0, 1
    lhu $v0, 0x6($s1)
    lui $a1, 0x2AAA
    addu $v0, $v1, $v0
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    lhu $a0, 0x6($s1)
    ori $a1, $a1, 0xAAAB
    sll $v0, $a0, 16
    sra $v1, $v0, 16
    mult $v1, $a1
    sra $v0, $v0, 31
    lhu $v1, 0xC($s1)
    mfhi $t8
    subu $v0, $t8, $v0
    addu $a0, $a0, $v0
    sh $a0, 0x6($s1)
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    lhu $v0, 0xC($s1)
    lhu $a0, 0xE($s1)
    lhu $v1, 0xE($s1)
    addu $v0, $v0, $a0
    sh $v0, 0xC($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    j .L801B205C
     addu $v1, $v1, $v0
.L801B1F58:
    lh $v0, 0x1A($s1)
    nop
    bne $v0, $zero, .L801B2064
     sll $t4, $s0, 1
    ori $v0, $zero, 0x23
    bne $v1, $v0, .L801B1FC0
     lui $a1, 0x6666
    sll $v0, $a2, 5
    subu $v0, $v0, $a2
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    ori $a1, $a1, 0x6667
    sll $v1, $a0, 16
    sra $v0, $v1, 16
    mult $v0, $a1
    sra $v1, $v1, 31
    sh $a0, 0x6($s1)
    mfhi $t8
    sra $v0, $t8, 2
    subu $v0, $v0, $v1
    sh $v0, 0xA($s1)
.L801B1FC0:
    lhu $v1, 0x6($s1)
    lhu $v0, 0xA($s1)
    lhu $a0, 0x18($s1)
    subu $v1, $v1, $v0
    sll $v0, $a2, 5
    subu $v0, $v0, $a2
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    sh $v1, 0x6($s1)
    addu $v1, $v1, $a0
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v1, $zero, 0x800
    lui $at, %hi(D_80151A48)
    addiu $at, $at, %lo(D_80151A48)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lhu $a0, 0xC($s1)
    nop
    addu $v1, $v1, $a0
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lhu $v0, 0xC($s1)
    lhu $a0, 0xE($s1)
    lhu $v1, 0xE($s1)
    addu $v0, $v0, $a0
    sh $v0, 0xC($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 19
    subu $v1, $v1, $v0
.L801B205C:
    sh $v1, 0xE($s1)
    sll $t4, $s0, 1
.L801B2064:
    addu $v0, $t4, $s0
    sll $v0, $v0, 2
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(D_801D9DDA)
    addiu $at, $at, %lo(D_801D9DDA)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    blez $v0, .L801B2168
     addu $t3, $zero, $zero
    lui $t7, %hi(D_801D9DDC)
    addiu $t7, $t7, %lo(D_801D9DDC)
    lui $t5, %hi(D_80151A4C)
    addiu $t5, $t5, %lo(D_80151A4C)
    addiu $t6, $t5, -0x8
    addu $a1, $t4, $s0
.L801B20A8:
    sll $a2, $a1, 2
    subu $a2, $a2, $s0
    sll $a2, $a2, 2
    sll $v0, $t3, 2
    addu $v1, $a2, $t7
    addu $v0, $v0, $v1
    lw $a3, 0x0($v0)
    nop
    sll $v0, $a3, 1
    addu $v0, $v0, $a3
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $a3
    sll $a0, $a0, 2
    sll $v0, $a1, 5
    subu $v0, $v0, $a1
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $a1, $a0, $t5
    addu $v1, $v0, $t5
    lwl $a3, 0x3($v1)
    lwr $a3, 0x0($v1)
    lwl $t0, 0x7($v1)
    lwr $t0, 0x4($v1)
    swl $a3, 0x3($a1)
    swr $a3, 0x0($a1)
    swl $t0, 0x7($a1)
    swr $t0, 0x4($a1)
    addu $a0, $a0, $t6
    addu $v0, $v0, $t6
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a1, 0x7($v0)
    lwr $a1, 0x4($v0)
    swl $v1, 0x3($a0)
    swr $v1, 0x0($a0)
    swl $a1, 0x7($a0)
    swr $a1, 0x4($a0)
    lui $at, %hi(D_801D9DDA)
    addiu $at, $at, %lo(D_801D9DDA)
    addu $at, $at, $a2
    lh $v0, 0x0($at)
    addiu $t3, $t3, 0x1
    slt $v0, $t3, $v0
    bne $v0, $zero, .L801B20A8
     addu $a1, $t4, $s0
.L801B2168:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x2D
    bne $v0, $zero, .L801B2628
     sll $v0, $s0, 1
    addu $s2, $v0, $s0
    sll $v0, $s2, 2
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(finishing_touch_lifted)
    addiu $at, $at, %lo(finishing_touch_lifted)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    blez $v0, .L801B2624
     addiu $v0, $zero, -0x1
    lh $v0, 0x1A($s1)
    nop
    bne $v0, $zero, .L801B2324
     sll $v0, $s0, 1
    lui $a0, %hi(UpdateFinishingTouchLanding)
    addiu $a0, $a0, %lo(UpdateFinishingTouchLanding)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $a2, $v0, $v1
    sll $a3, $s0, 3
    lui $at, %hi(D_801D6307)
    addiu $at, $at, %lo(D_801D6307)
    addu $at, $at, $a3
    lwl $v0, 0x0($at)
    lui $at, %hi(finishing_touch_home_places)
    addiu $at, $at, %lo(finishing_touch_home_places)
    addu $at, $at, $a3
    lwr $v0, 0x0($at)
    lui $at, %hi(D_801D630B)
    addiu $at, $at, %lo(D_801D630B)
    addu $at, $at, $a3
    lwl $v1, 0x0($at)
    lui $at, %hi(D_801D6308)
    addiu $at, $at, %lo(D_801D6308)
    addu $at, $at, $a3
    lwr $v1, 0x0($at)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lui $a0, 0x5555
    ori $v0, $zero, 0x5A
    sh $v0, 0xC($a2)
    ori $v0, $zero, 0x46
    sh $v0, 0xE($a2)
    sll $v0, $s2, 5
    subu $v0, $v0, $s2
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    sh $zero, 0x6($a2)
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    ori $a0, $a0, 0x5556
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $a0
    ori $v0, $zero, 0x2
    sh $v0, 0x18($a2)
    ori $v0, $zero, 0xA
    sra $v1, $v1, 31
    sh $v0, 0x1A($a2)
    mfhi $t8
    subu $v1, $t8, $v1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    sll $v1, $v1, 17
    sh $v0, 0x14($a2)
    lhu $v0, 0x14($a2)
    sra $v1, $v1, 19
    sh $v1, 0x16($a2)
    addiu $v0, $v0, 0xE0
    sh $v0, 0x10($a2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x4F3
    bne $v0, $zero, .L801B22D8
     nop
    ori $v0, $zero, 0x4F2
    sh $v0, 0x10($a2)
.L801B22D8:
    sh $s0, 0x1C($a2)
    ori $t3, $zero, 0x2F
    addu $v0, $a3, $s0
    sll $v0, $v0, 7
    addiu $v0, $v0, 0x468
.L801B22EC:
    lui $at, %hi(finishing_touch_landing_puffs)
    addiu $at, $at, %lo(finishing_touch_landing_puffs)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $t3, $t3, -0x1
    bgez $t3, .L801B22EC
     addiu $v0, $v0, -0x18
    jal GetSoundPan
     addiu $a0, $a2, 0x4
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0xA6
    sll $v0, $s0, 1
.L801B2324:
    addu $t0, $v0, $s0
    sll $v0, $t0, 5
    subu $v0, $v0, $t0
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $a0, $s0, 3
    lui $at, %hi(D_801D6306)
    addiu $at, $at, %lo(D_801D6306)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    sll $a3, $v0, 2
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $a3
    sh $v1, 0x0($at)
    lui $at, %hi(D_801D6357)
    addiu $at, $at, %lo(D_801D6357)
    addu $at, $at, $a0
    lwl $v0, 0x0($at)
    lui $at, %hi(finishing_touch_home_turns)
    addiu $at, $at, %lo(finishing_touch_home_turns)
    addu $at, $at, $a0
    lwr $v0, 0x0($at)
    lui $at, %hi(D_801D635B)
    addiu $at, $at, %lo(D_801D635B)
    addu $at, $at, $a0
    lwl $v1, 0x0($at)
    lui $at, %hi(D_801D6358)
    addiu $at, $at, %lo(D_801D6358)
    addu $at, $at, $a0
    lwr $v1, 0x0($at)
    lui $at, %hi(D_80151A47)
    addiu $at, $at, %lo(D_80151A47)
    addu $at, $at, $a3
    swl $v0, 0x0($at)
    lui $at, %hi(actor_stands)
    addiu $at, $at, %lo(actor_stands)
    addu $at, $at, $a3
    swr $v0, 0x0($at)
    lui $at, %hi(D_80151A4B)
    addiu $at, $at, %lo(D_80151A4B)
    addu $at, $at, $a3
    swl $v1, 0x0($at)
    lui $at, %hi(D_80151A48)
    addiu $at, $at, %lo(D_80151A48)
    addu $at, $at, $a3
    swr $v1, 0x0($at)
    lui $at, %hi(finishing_touch_home_flags)
    addiu $at, $at, %lo(finishing_touch_home_flags)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x10
    bne $v0, $zero, .L801B2428
     nop
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a3
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0xEF
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a3
    sb $v0, 0x0($at)
.L801B2428:
    lui $at, %hi(finishing_touch_home_flags)
    addiu $at, $at, %lo(finishing_touch_home_flags)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B2474
     sll $v0, $t0, 2
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a3
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0xFE
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a3
    sb $v0, 0x0($at)
    sll $v0, $t0, 2
.L801B2474:
    subu $v0, $v0, $s0
    sll $v1, $v0, 2
    lui $at, %hi(D_801D9DDA)
    addiu $at, $at, %lo(D_801D9DDA)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    blez $v0, .L801B2620
     addu $t3, $zero, $zero
    addu $t2, $v1, $zero
    lui $v0, %hi(D_801D9DDC)
    addiu $v0, $v0, %lo(D_801D9DDC)
    addu $t1, $t2, $v0
.L801B24A8:
    lw $a3, 0x0($t1)
    nop
    sll $v1, $a3, 1
    addu $v1, $v1, $a3
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a3
    sll $a0, $a3, 3
    lui $at, %hi(D_801D6306)
    addiu $at, $at, %lo(D_801D6306)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    sll $t0, $v0, 2
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $t0
    sh $v1, 0x0($at)
    lui $at, %hi(D_801D6357)
    addiu $at, $at, %lo(D_801D6357)
    addu $at, $at, $a0
    lwl $v0, 0x0($at)
    lui $at, %hi(finishing_touch_home_turns)
    addiu $at, $at, %lo(finishing_touch_home_turns)
    addu $at, $at, $a0
    lwr $v0, 0x0($at)
    lui $at, %hi(D_801D635B)
    addiu $at, $at, %lo(D_801D635B)
    addu $at, $at, $a0
    lwl $v1, 0x0($at)
    lui $at, %hi(D_801D6358)
    addiu $at, $at, %lo(D_801D6358)
    addu $at, $at, $a0
    lwr $v1, 0x0($at)
    lui $at, %hi(D_80151A47)
    addiu $at, $at, %lo(D_80151A47)
    addu $at, $at, $t0
    swl $v0, 0x0($at)
    lui $at, %hi(actor_stands)
    addiu $at, $at, %lo(actor_stands)
    addu $at, $at, $t0
    swr $v0, 0x0($at)
    lui $at, %hi(D_80151A4B)
    addiu $at, $at, %lo(D_80151A4B)
    addu $at, $at, $t0
    swl $v1, 0x0($at)
    lui $at, %hi(D_80151A48)
    addiu $at, $at, %lo(D_80151A48)
    addu $at, $at, $t0
    swr $v1, 0x0($at)
    lui $at, %hi(finishing_touch_home_flags)
    addiu $at, $at, %lo(finishing_touch_home_flags)
    addu $at, $at, $a3
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x10
    bne $v0, $zero, .L801B25B8
     nop
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $t0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0xEF
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $t0
    sb $v0, 0x0($at)
.L801B25B8:
    lui $at, %hi(finishing_touch_home_flags)
    addiu $at, $at, %lo(finishing_touch_home_flags)
    addu $at, $at, $a3
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B2600
     nop
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $t0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0xFE
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $t0
    sb $v0, 0x0($at)
.L801B2600:
    lui $at, %hi(D_801D9DDA)
    addiu $at, $at, %lo(D_801D9DDA)
    addu $at, $at, $t2
    lh $v0, 0x0($at)
    addiu $t3, $t3, 0x1
    slt $v0, $t3, $v0
    bne $v0, $zero, .L801B24A8
     addiu $t1, $t1, 0x4
.L801B2620:
    addiu $v0, $zero, -0x1
.L801B2624:
    sh $v0, 0x0($s1)
.L801B2628:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B2638:
    lw $ra, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop
