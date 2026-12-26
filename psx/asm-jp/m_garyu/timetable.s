# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_garyu 801B0000 FinishingTouchPacketsUnused
# WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame. Nothing is known to start it.
# HOW: Follows the battle's own change of pictures. It ends its task when fewer than two effect tasks are left.
# Entry: nothing. Exit: the packet pointer.
.section .text.FinishingTouchPacketsUnused, "ax", @progbits
.globl FinishingTouchPacketsUnused
FinishingTouchPacketsUnused:
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    nop
    beq $v0, $zero, .L801B0024
     ori $v0, $zero, 0xE000
    lui $v1, %hi(finishing_touch_packet_buffers)
    lw $v1, %lo(finishing_touch_packet_buffers)($v1)
    j .L801B002C
     addu $v1, $v1, $v0
.L801B0024:
    lui $v1, %hi(finishing_touch_packet_buffers)
    lw $v1, %lo(finishing_touch_packet_buffers)($v1)
.L801B002C:
    lui $v0, %hi(effect_task_count)
    lh $v0, %lo(effect_task_count)($v0)
    lui $at, %hi(finishing_touch_packets)
    sw $v1, %lo(finishing_touch_packets)($at)
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L801B0058
     addiu $v0, $zero, -0x1
    lui $v1, %hi(finishing_touch_packet_task)
    lw $v1, %lo(finishing_touch_packet_task)($v1)
    nop
    sw $v0, 0x0($v1)
.L801B0058:
    jr $ra
     nop

# @routine m_garyu 801B2D34 RunFinishingTouch
# WHAT IT DOES: Runs Finishing Touch.
# HOW: Frame 24 starts the glint at the sword, frame 30 the flash, frame 37 the wind and its dust. Frame 60 starts a task for each target that lifts
#      it; targets that stand at one place go up together. In frame 95 the targets are hit for the first time and the effect waits until the battle
#      calls it again; in frame 110 they are hit once more. It ends in frame 120, or at once when the attacker is its own only target.
# Entry: nothing; the running drawing task holds the middle of the targets. Exit: nothing.
.section .text.RunFinishingTouch, "ax", @progbits
.globl RunFinishingTouch
RunFinishingTouch:
    addiu $sp, $sp, -0x78
    lui $v0, %hi(finishing_touch_state)
    lw $v0, %lo(finishing_touch_state)($v0)
    lui $v1, 0x4000
    sw $ra, 0x74($sp)
    sw $s6, 0x70($sp)
    sw $s5, 0x6C($sp)
    sw $s4, 0x68($sp)
    sw $s3, 0x64($sp)
    sw $s2, 0x60($sp)
    sw $s1, 0x5C($sp)
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B3408
     sw $s0, 0x58($sp)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3408
     nop
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $s2, %hi(drawTasks)
    addiu $s2, $s2, %lo(drawTasks)
    sll $v0, $v0, 5
    addu $s4, $v0, $s2
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x18
    bne $v1, $v0, .L801B2E30
     ori $v0, $zero, 0x1E
    lui $a0, %hi(UpdateFinishingTouchGlint)
    addiu $a0, $a0, %lo(UpdateFinishingTouchGlint)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lui $a1, %hi(finishing_touch_sword_place)
    addiu $a1, $a1, %lo(finishing_touch_sword_place)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    addiu $a0, $s4, 0x4
    ori $v0, $zero, 0x12C
    sh $v0, 0xE($s0)
    ori $v0, $zero, 0x3D7
    sh $v0, 0x16($s0)
    sh $v0, 0x14($s0)
    ori $v0, $zero, 0x333
    sh $zero, 0xC($s0)
    jal GetSoundPan
     sh $v0, 0x1A($s0)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x130
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x1E
.L801B2E30:
    bne $v1, $v0, .L801B2E94
     nop
    lui $a0, %hi(UpdateFinishingTouchFlash)
    addiu $a0, $a0, %lo(UpdateFinishingTouchFlash)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    addiu $a1, $sp, 0x10
    addiu $a2, $s0, 0x4
    addiu $v0, $zero, -0x22B
    lui $v1, %hi(finishing_touch_attacker)
    lw $v1, %lo(finishing_touch_attacker)($v1)
    lui $a0, %hi(actorWeapons)
    addiu $a0, $a0, %lo(actorWeapons)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $v0, 0x14($sp)
    sll $v1, $v1, 6
    jal GetPointOnBone
     addu $a0, $v1, $a0
    ori $v0, $zero, 0x1CCC
    sh $v0, 0x14($s0)
.L801B2E94:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x25
    bne $v1, $v0, .L801B2F7C
     ori $v0, $zero, 0x35
    lui $a0, %hi(UpdateFinishingTouchWind)
    addiu $a0, $a0, %lo(UpdateFinishingTouchWind)
    jal StartDrawTask
     nop
    addiu $a1, $sp, 0x10
    lui $s0, %hi(finishing_touch_sword_place)
    addiu $s0, $s0, %lo(finishing_touch_sword_place)
    addu $a2, $s0, $zero
    lui $a0, %hi(actorWeapons)
    addiu $a0, $a0, %lo(actorWeapons)
    sll $s1, $v0, 5
    lui $v1, %hi(finishing_touch_attacker)
    lw $v1, %lo(finishing_touch_attacker)($v1)
    addu $s1, $s1, $s2
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    sll $v1, $v1, 6
    jal GetPointOnBone
     addu $a0, $v1, $a0
    lwl $v0, 0x3($s0)
    lwr $v0, 0x0($s0)
    lwl $v1, 0x7($s0)
    lwr $v1, 0x4($s0)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    lui $a0, 0x6666
    lh $v1, 0x4($s4)
    lh $v0, 0x0($s0)
    ori $a0, $a0, 0x6667
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $t0
    sra $v0, $t0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    sh $v0, 0xC($s1)
    lh $v1, 0x8($s4)
    lui $v0, %hi(D_801D6300)
    lh $v0, %lo(D_801D6300)($v0)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $t0
    sra $v0, $t0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    sh $v0, 0x10($s1)
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x35
.L801B2F7C:
    bne $v1, $v0, .L801B2F94
     ori $v0, $zero, 0x69
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x40
    j .L801B2FC0
     ori $a2, $zero, 0x182
.L801B2F94:
    beq $v1, $v0, .L801B2FB4
     lui $v1, 0x2000
    lui $v0, %hi(finishing_touch_state)
    lw $v0, %lo(finishing_touch_state)($v0)
    nop
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B2FC8
     nop
.L801B2FB4:
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x40
    addu $a2, $zero, $zero
.L801B2FC0:
    jal PlayEffectSound
     nop
.L801B2FC8:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x25
    bne $v1, $v0, .L801B302C
     ori $v0, $zero, 0x3C
    lui $a0, %hi(UpdateFinishingTouchDust)
    addiu $a0, $a0, %lo(UpdateFinishingTouchDust)
    jal StartDrawTask
     nop
    lui $a1, %hi(finishing_touch_sword_place)
    addiu $a1, $a1, %lo(finishing_touch_sword_place)
    lui $a0, %hi(finishing_touch_wind_place)
    addiu $a0, $a0, %lo(finishing_touch_wind_place)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x3($a0)
    swr $v0, 0x0($a0)
    swl $v1, 0x7($a0)
    swr $v1, 0x4($a0)
    ori $v0, $zero, 0x258
    lui $at, %hi(D_801D9DD6)
    sh $v0, %lo(D_801D9DD6)($at)
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x3C
.L801B302C:
    bne $v1, $v0, .L801B32F4
     nop
    addu $s1, $zero, $zero
    addiu $s6, $sp, 0x10
    addu $s3, $zero, $zero
    addu $s5, $zero, $zero
.L801B3044:
    ori $v0, $zero, 0x1
    lui $v1, %hi(finishing_touch_targets)
    lw $v1, %lo(finishing_touch_targets)($v1)
    sllv $v0, $v0, $s1
    and $v1, $v1, $v0
    beq $v1, $zero, .L801B32E0
     addu $a3, $s5, $zero
    addu $s2, $zero, $zero
    addu $a1, $zero, $zero
    addu $a0, $zero, $zero
    addu $a2, $s6, $zero
.L801B3070:
    beq $s1, $a1, .L801B30DC
     nop
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
    addu $at, $at, $a3
    lh $v1, 0x0($at)
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    bne $v1, $v0, .L801B30DC
     nop
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $a3
    lh $v1, 0x0($at)
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    bne $v1, $v0, .L801B30DC
     nop
    sw $a1, 0x8($a2)
    addiu $a2, $a2, 0x4
    addiu $s2, $s2, 0x1
.L801B30DC:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0xA
    bne $v0, $zero, .L801B3070
     addiu $a0, $a0, 0xB9C
    lui $a0, %hi(LiftFinishingTouchTarget)
    addiu $a0, $a0, %lo(LiftFinishingTouchTarget)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    addu $s0, $v0, $v1
    addu $a1, $zero, $zero
    ori $v0, $zero, 0x1
    lui $v1, %hi(deathTargets)
    lhu $v1, %lo(deathTargets)($v1)
    sllv $v0, $v0, $s1
    sh $s1, 0x14($s0)
    and $v1, $v1, $v0
    blez $s2, .L801B3190
     sh $v1, 0x1A($s0)
    addu $a2, $s6, $zero
.L801B3134:
    lw $a0, 0x8($a2)
    nop
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(finishing_touch_lifted)
    addiu $at, $at, %lo(finishing_touch_lifted)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    bltz $v0, .L801B3174
     addu $v1, $v0, $zero
    j .L801B3184
     sh $v1, 0x16($s0)
.L801B3174:
    addiu $a1, $a1, 0x1
    slt $v0, $a1, $s2
    bne $v0, $zero, .L801B3134
     addiu $a2, $a2, 0x4
.L801B3184:
    slt $v0, $a1, $s2
    bne $v0, $zero, .L801B32E0
     nop
.L801B3190:
    jal func_80042BE0
     nop
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    sra $v1, $v0, 31
    sh $zero, 0xC($s0)
    mfhi $t0
    addu $a0, $t0, $v0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x28
    subu $v0, $zero, $v0
    jal func_80042BE0
     sh $v0, 0x6($s0)
    lui $v1, 0x7878
    ori $v1, $v1, 0x7879
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $t0
    sra $a0, $t0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    lhu $v1, 0x6($s0)
    addiu $v0, $v0, 0x1C
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B3224
     sh $v0, 0xE($s0)
    subu $v0, $zero, $v0
    sh $v0, 0xE($s0)
.L801B3224:
    jal func_80042BE0
     nop
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    addu $a0, $s1, $zero
    sra $v1, $v0, 31
    sh $zero, 0x1C($s0)
    mfhi $t0
    addu $a1, $t0, $v0
    sra $a1, $a1, 2
    subu $a1, $a1, $v1
    sll $v1, $a1, 3
    subu $v1, $v1, $a1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1
    sh $v0, 0x16($s0)
    lui $at, %hi(D_80151D15)
    addiu $at, $at, %lo(D_80151D15)
    addu $at, $at, $s5
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $sp, 0x10
    lhu $v0, 0x12($sp)
    lhu $v1, 0x16($s0)
    sh $v0, 0x18($s0)
    lui $at, %hi(finishing_touch_lifted)
    addiu $at, $at, %lo(finishing_touch_lifted)
    addu $at, $at, $s3
    sh $v1, 0x0($at)
    lui $at, %hi(D_801D9DDA)
    addiu $at, $at, %lo(D_801D9DDA)
    addu $at, $at, $s3
    sh $s2, 0x0($at)
    blez $s2, .L801B32E0
     addu $a0, $zero, $zero
    lui $v0, %hi(D_801D9DDC)
    addiu $v0, $v0, %lo(D_801D9DDC)
    addu $a1, $s3, $v0
    addu $v1, $s6, $zero
.L801B32C4:
    lw $v0, 0x8($v1)
    addiu $v1, $v1, 0x4
    addiu $a0, $a0, 0x1
    sw $v0, 0x0($a1)
    slt $v0, $a0, $s2
    bne $v0, $zero, .L801B32C4
     addiu $a1, $a1, 0x4
.L801B32E0:
    addiu $s3, $s3, 0x2C
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L801B3044
     addiu $s5, $s5, 0xB9C
.L801B32F4:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x5F
    bne $v1, $v0, .L801B3350
     ori $v0, $zero, 0x6E
    addu $s1, $zero, $zero
    ori $s0, $zero, 0x1
.L801B330C:
    lui $v0, %hi(finishing_touch_targets)
    lw $v0, %lo(finishing_touch_targets)($v0)
    sllv $v1, $s0, $s1
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B332C
     nop
    jal ShowTargetHit
     addu $a0, $s1, $zero
.L801B332C:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L801B330C
     lui $v0, 0x4000
    ori $v0, $v0, 0x40
    lui $at, %hi(finishing_touch_state)
    sw $v0, %lo(finishing_touch_state)($at)
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x6E
.L801B3350:
    bne $v1, $v0, .L801B33A8
     lui $v1, 0x2000
    lui $v0, %hi(finishing_touch_state)
    lw $v0, %lo(finishing_touch_state)($v0)
    nop
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B33A8
     nop
    addu $s1, $zero, $zero
    ori $s0, $zero, 0x1
.L801B3378:
    lui $v0, %hi(finishing_touch_targets)
    lw $v0, %lo(finishing_touch_targets)($v0)
    sllv $v1, $s0, $s1
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B3398
     nop
    jal ShowTargetHit
     addu $a0, $s1, $zero
.L801B3398:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L801B3378
     nop
.L801B33A8:
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x78
    beq $v0, $zero, .L801B33D4
     lui $v1, 0x2000
    lui $v0, %hi(finishing_touch_state)
    lw $v0, %lo(finishing_touch_state)($v0)
    nop
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B33F8
     nop
.L801B33D4:
    lui $v0, 0x8000
    ori $v0, $v0, 0xC0
    lui $v1, %hi(finishing_touch_state)
    lw $v1, %lo(finishing_touch_state)($v1)
    addiu $a0, $zero, -0x1
    sh $a0, 0x0($s4)
    or $v1, $v1, $v0
    lui $at, %hi(finishing_touch_state)
    sw $v1, %lo(finishing_touch_state)($at)
.L801B33F8:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B3408:
    lw $ra, 0x74($sp)
    lw $s6, 0x70($sp)
    lw $s5, 0x6C($sp)
    lw $s4, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_garyu 801B3434 SetUpFinishingTouch
# WHAT IT DOES: Sets up Finishing Touch and ends its own task.
# HOW: Keeps the attacker's middle and size, starts the task that runs the limit break with the middle of the targets, and keeps each actor's place,
#      turn and display flags. No target is lifted yet.
# Entry: nothing; attacker and targets are in globals. Exit: what is kept, in globals.
.section .text.SetUpFinishingTouch, "ax", @progbits
.globl SetUpFinishingTouch
SetUpFinishingTouch:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(finishing_touch_attacker)
    lw $a0, %lo(finishing_touch_attacker)($a0)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x10($sp)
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
    lui $a2, %hi(finishing_touch_sword_place)
    addiu $a2, $a2, %lo(finishing_touch_sword_place)
    jal GetActorBonePosition
     nop
    lui $a0, %hi(finishing_touch_attacker)
    lw $a0, %lo(finishing_touch_attacker)($a0)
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
    lui $a0, %hi(RunFinishingTouch)
    addiu $a0, $a0, %lo(RunFinishingTouch)
    lui $at, %hi(D_801D6302)
    sh $v0, %lo(D_801D6302)($at)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $a1, %hi(D_801625F0)
    addiu $a1, $a1, %lo(D_801625F0)
    lui $a0, %hi(finishing_touch_targets)
    lw $a0, %lo(finishing_touch_targets)($a0)
    jal GetTargetsCentre
     addu $a1, $v0, $a1
    addu $a3, $zero, $zero
    addiu $t5, $zero, -0x1
    addu $a2, $zero, $zero
    lui $t4, %hi(finishing_touch_home_turns)
    addiu $t4, $t4, %lo(finishing_touch_home_turns)
    lui $v0, %hi(D_80151E48)
    addiu $v0, $v0, %lo(D_80151E48)
    addiu $t3, $v0, -0x8
    lui $t2, %hi(finishing_touch_home_places)
    addiu $t2, $t2, %lo(finishing_touch_home_places)
    addu $t1, $v0, $zero
    addu $t0, $zero, $zero
.L801B353C:
    lwl $v0, 0x3($t1)
    lwr $v0, 0x0($t1)
    lwl $v1, 0x7($t1)
    lwr $v1, 0x4($t1)
    swl $v0, 0x3($t2)
    swr $v0, 0x0($t2)
    swl $v1, 0x7($t2)
    swr $v1, 0x4($t2)
    lwl $v0, 0x3($t3)
    lwr $v0, 0x0($t3)
    lwl $v1, 0x7($t3)
    lwr $v1, 0x4($t3)
    swl $v0, 0x3($t4)
    swr $v0, 0x0($t4)
    swl $v1, 0x7($t4)
    swr $v1, 0x4($t4)
    addiu $t4, $t4, 0x8
    addiu $t3, $t3, 0xB9C
    addiu $t2, $t2, 0x8
    addiu $t1, $t1, 0xB9C
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $t0
    lbu $v0, 0x0($at)
    addiu $t0, $t0, 0xB9C
    lui $at, %hi(finishing_touch_lifted)
    addiu $at, $at, %lo(finishing_touch_lifted)
    addu $at, $at, $a2
    sh $t5, 0x0($at)
    lui $at, %hi(finishing_touch_home_flags)
    addiu $at, $at, %lo(finishing_touch_home_flags)
    addu $at, $at, $a3
    sb $v0, 0x0($at)
    lui $at, %hi(D_801D9DDA)
    addiu $at, $at, %lo(D_801D9DDA)
    addu $at, $at, $a2
    sh $zero, 0x0($at)
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0xA
    bne $v0, $zero, .L801B353C
     addiu $a2, $a2, 0x2C
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_garyu 801B35F0 WaitForFinishingTouch
# WHAT IT DOES: Keeps the battle waiting for one part of the limit break.
# HOW: An effect task that ends five frames after its part's bit is set in the state.
# Entry: nothing; the running task holds the bit in target. Exit: nothing.
.section .text.WaitForFinishingTouch, "ax", @progbits
.globl WaitForFinishingTouch
WaitForFinishingTouch:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $a0, $v0, $v1
    lh $v1, 0x1C($a0)
    lui $v0, %hi(finishing_touch_state)
    lw $v0, %lo(finishing_touch_state)($v0)
    nop
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B364C
     nop
    lhu $v0, 0x2($a0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L801B364C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($a0)
.L801B364C:
    jr $ra
     nop

# @routine m_garyu 801B3654 ChooseFinishingTouchPackets
# WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
# HOW: Follows the battle's own change of pictures. It ends its task when the limit break is over.
# Entry: nothing. Exit: the packet pointer.
.section .text.ChooseFinishingTouchPackets, "ax", @progbits
.globl ChooseFinishingTouchPackets
ChooseFinishingTouchPackets:
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    nop
    beq $v0, $zero, .L801B3678
     ori $v0, $zero, 0xE000
    lui $v1, %hi(finishing_touch_packet_buffers)
    lw $v1, %lo(finishing_touch_packet_buffers)($v1)
    j .L801B3680
     addu $v1, $v1, $v0
.L801B3678:
    lui $v1, %hi(finishing_touch_packet_buffers)
    lw $v1, %lo(finishing_touch_packet_buffers)($v1)
.L801B3680:
    lui $v0, %hi(finishing_touch_state)
    lw $v0, %lo(finishing_touch_state)($v0)
    lui $at, %hi(finishing_touch_packets)
    sw $v1, %lo(finishing_touch_packets)($at)
    bgez $v0, .L801B36A8
     addiu $v0, $zero, -0x1
    lui $v1, %hi(finishing_touch_packet_task)
    lw $v1, %lo(finishing_touch_packet_task)($v1)
    nop
    sw $v0, 0x0($v1)
.L801B36A8:
    jr $ra
     nop

# @routine m_garyu 801B36B0 StartFinishingTouchTasks
# WHAT IT DOES: Starts the first part of Finishing Touch.
# HOW: Starts the task that chooses the packet buffer, sends the textures to video RAM and uses their place as the buffer from then on, and starts
#      the tasks that wait for the first part and that set the limit break up.
# Entry: targets as bits, attacker. Exit: both are kept in globals; the state is empty.
.section .text.StartFinishingTouchTasks, "ax", @progbits
.globl StartFinishingTouchTasks
StartFinishingTouchTasks:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    lui $a0, %hi(ChooseFinishingTouchPackets)
    addiu $a0, $a0, %lo(ChooseFinishingTouchPackets)
    sw $s0, 0x10($sp)
    lui $s0, %hi(finishing_touch_textures)
    addiu $s0, $s0, %lo(finishing_touch_textures)
    sw $ra, 0x1C($sp)
    lui $at, %hi(finishing_touch_packet_buffers)
    sw $s0, %lo(finishing_touch_packet_buffers)($at)
    jal StartDrawTask
     addu $s2, $a1, $zero
    addu $a0, $s0, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    addu $v0, $v0, $v1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(finishing_touch_packet_task)
    sw $v0, %lo(finishing_touch_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(WaitForFinishingTouch)
    addiu $a0, $a0, %lo(WaitForFinishingTouch)
    jal StartEffectTask
     nop
    lui $a0, %hi(SetUpFinishingTouch)
    addiu $a0, $a0, %lo(SetUpFinishingTouch)
    sll $v0, $v0, 5
    ori $v1, $zero, 0x40
    lui $at, %hi(D_80162D90)
    addiu $at, $at, %lo(D_80162D90)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    lui $at, %hi(finishing_touch_targets)
    sw $s1, %lo(finishing_touch_targets)($at)
    lui $at, %hi(finishing_touch_attacker)
    sw $s2, %lo(finishing_touch_attacker)($at)
    lui $at, %hi(finishing_touch_state)
    sw $zero, %lo(finishing_touch_state)($at)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_garyu 801B3780 ResumeFinishingTouch
# WHAT IT DOES: Lets the second part of Finishing Touch run.
# HOW: Starts the task that waits for it and takes the bit away that holds the effect. If the attacker is the only target, the effect is told to end
#      at once.
# Entry: targets as bits, attacker. Exit: both are kept in globals.
.section .text.ResumeFinishingTouch, "ax", @progbits
.globl ResumeFinishingTouch
ResumeFinishingTouch:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(WaitForFinishingTouch)
    addiu $a0, $a0, %lo(WaitForFinishingTouch)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a1, 0xBFFF
    ori $a1, $a1, 0xFFFF
    sll $v0, $v0, 5
    ori $v1, $zero, 0x80
    lui $at, %hi(D_80162D90)
    addiu $at, $at, %lo(D_80162D90)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v0, $zero, 0x1
    lui $a0, %hi(finishing_touch_state)
    lw $a0, %lo(finishing_touch_state)($a0)
    sllv $v0, $v0, $s1
    and $a0, $a0, $a1
    lui $at, %hi(finishing_touch_state)
    sw $a0, %lo(finishing_touch_state)($at)
    bne $s0, $v0, .L801B37F4
     lui $v0, 0x2000
    or $v0, $a0, $v0
    lui $at, %hi(finishing_touch_state)
    sw $v0, %lo(finishing_touch_state)($at)
.L801B37F4:
    lui $at, %hi(finishing_touch_targets)
    sw $s0, %lo(finishing_touch_targets)($at)
    lui $at, %hi(finishing_touch_attacker)
    sw $s1, %lo(finishing_touch_attacker)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
