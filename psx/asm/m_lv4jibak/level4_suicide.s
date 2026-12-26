# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_lv4jibak 801B04A8 DrawLevel4SuicideBlast
# WHAT IT DOES: Draws one blast at the end of the fuse.
# HOW: One picture for each frame. It ends after frame 11. While the battle is paused it is drawn but does not go on.
# Entry: nothing; the running task holds the place and the size in step.vx. Exit: the packet pointer moves on.
.section .text.DrawLevel4SuicideBlast, "ax", @progbits
.globl DrawLevel4SuicideBlast
DrawLevel4SuicideBlast:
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
    lhu $v0, 0x2($s1)
    lui $s0, %hi(D_801B7D28)
    addiu $s0, $s0, %lo(D_801B7D28)
    sh $v0, 0x0($s0)
    lhu $a2, 0xC($s1)
    addiu $a0, $s1, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(level4_suicide_packet_pointer)
    lw $a3, %lo(level4_suicide_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(level4_suicide_packet_pointer)
    sw $v0, %lo(level4_suicide_packet_pointer)($at)
    slti $v1, $v1, 0xB
    bne $v1, $zero, .L801B0538
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0538:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B055C
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B055C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_lv4jibak 801B0574 RunLevel4SuicideFuse
# WHAT IT DOES: Runs one fuse, from its appearing to the blast.
# HOW: It goes through states. The fuse gets brighter for 7 frames, waits to frame 11 and then burns by one section in every frame, with sparks. At
#      the end the sound plays and two blasts start in every frame, at random places in the target and of random size. Then the target is hit, and 8
#      frames later the task ends.
# Entry: nothing; the running task holds the target's place, its size in step.vx, the blasts' size in step.vy, the fuse's number in step.vz, the
#        target in stepC and in step.pad the frame up to which a state lasts. Exit: the packet pointer moves on.
.section .text.RunLevel4SuicideFuse, "ax", @progbits
.globl RunLevel4SuicideFuse
RunLevel4SuicideFuse:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x30($sp)
    sw $s7, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x10($s1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(level4_suicide_fuses)
    addiu $v1, $v1, %lo(level4_suicide_fuses)
    addu $s5, $v0, $v1
    lh $v1, 0x14($s1)
    nop
    sltiu $v0, $v1, 0x7
    beq $v0, $zero, .L801B08DC
     lui $s7, 0x1F80
    sll $v0, $v1, 2
    lui $at, %hi(D_801B0000)
    addiu $at, $at, %lo(D_801B0000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B0618:
    sw $zero, 0x8($s5)
    lh $v0, 0x2($s1)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $a0, $v1, 8
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $v1, $v0
    slti $v0, $v0, 0x7
    bne $v0, $zero, .L801B08DC
     sll $s6, $v1, 1
    ori $v0, $zero, 0x1
    j .L801B08DC
     sh $v0, 0x14($s1)
.L801B065C:
    lui $s6, 0x30
    sw $zero, 0x8($s5)
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0xB
    bne $v0, $zero, .L801B08DC
     ori $s6, $s6, 0x3030
    ori $v0, $zero, 0x2
    j .L801B08DC
     sh $v0, 0x14($s1)
.L801B0684:
    lui $s6, 0x30
    ori $s6, $s6, 0x3030
    lh $v0, 0x2($s1)
    lw $v1, 0x4($s5)
    addiu $v0, $v0, -0xB
    bne $v1, $v0, .L801B08F0
     sw $v0, 0x8($s5)
    addiu $a0, $s1, 0x4
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x3
    sh $v1, 0x14($s1)
    addiu $v0, $v0, 0x4
    jal GetSoundPan
     sh $v0, 0x12($s1)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0xFA
    j .L801B08DC
     nop
.L801B06D4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B083C
     nop
    lh $s3, 0xC($s1)
    addu $s4, $zero, $zero
    sll $s2, $s3, 1
.L801B06F4:
    lui $a0, %hi(DrawLevel4SuicideBlast)
    addiu $a0, $a0, %lo(DrawLevel4SuicideBlast)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042DA8
     nop
    div $zero, $v0, $s2
    bne $s2, $zero, .L801B074C
     nop
    break 7
.L801B074C:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B0764
     lui $at, 0x8000
    bne $v0, $at, .L801B0764
     nop
    break 6
.L801B0764:
    mfhi $v1
    lhu $v0, 0x4($s0)
    subu $v1, $v1, $s3
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x4($s0)
    div $zero, $v0, $s2
    bne $s2, $zero, .L801B078C
     nop
    break 7
.L801B078C:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B07A4
     lui $at, 0x8000
    bne $v0, $at, .L801B07A4
     nop
    break 6
.L801B07A4:
    mfhi $v1
    lhu $v0, 0x6($s0)
    subu $v1, $v1, $s3
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x6($s0)
    div $zero, $v0, $s2
    bne $s2, $zero, .L801B07CC
     nop
    break 7
.L801B07CC:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B07E4
     lui $at, 0x8000
    bne $v0, $at, .L801B07E4
     nop
    break 6
.L801B07E4:
    mfhi $v1
    lhu $v0, 0x8($s0)
    subu $v1, $v1, $s3
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x8($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B080C
     addiu $s4, $s4, 0x1
    addiu $v0, $v1, 0xFFF
.L801B080C:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    lh $v1, 0xE($s1)
    addiu $v0, $v0, 0x800
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0xC($s0)
    slti $v0, $s4, 0x2
    bne $v0, $zero, .L801B06F4
     nop
.L801B083C:
    lh $v0, 0x2($s1)
    lh $v1, 0x12($s1)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B08DC
     ori $v1, $zero, 0x4
    lhu $v0, 0x12($s1)
    sh $v1, 0x14($s1)
    addiu $v0, $v0, 0x5
    j .L801B08DC
     sh $v0, 0x12($s1)
.L801B0868:
    lh $v0, 0x2($s1)
    lh $v1, 0x12($s1)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B08DC
     ori $v0, $zero, 0x5
    j .L801B08DC
     sh $v0, 0x14($s1)
.L801B0888:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B08DC
     nop
    lh $a0, 0x16($s1)
    jal ShowTargetHit
     nop
    lhu $v0, 0x12($s1)
    ori $v1, $zero, 0x6
    sh $v1, 0x14($s1)
    addiu $v0, $v0, 0x8
    j .L801B08DC
     sh $v0, 0x12($s1)
.L801B08C0:
    lh $v0, 0x2($s1)
    lh $v1, 0x12($s1)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B08DC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B08DC:
    lw $v1, 0x4($s5)
    lw $v0, 0x8($s5)
    nop
    beq $v1, $v0, .L801B0918
     nop
.L801B08F0:
    addu $a0, $s7, $zero
    addu $a1, $s5, $zero
    jal DrawLevel4SuicideFuse
     addu $a2, $s6, $zero
    lh $v1, 0x14($s1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B0918
     addu $a0, $s7, $zero
    jal DrawLevel4SuicideSparks
     addu $a1, $s5, $zero
.L801B0918:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B093C
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B093C:
    lw $ra, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @table m_lv4jibak 801B0000 D_801B0000
.section .rodata.D_801B0000, "a", @progbits
.globl D_801B0000
D_801B0000:
    .word .L801B0618
    .word .L801B065C
    .word .L801B0684
    .word .L801B06D4
    .word .L801B0868
    .word .L801B0888
    .word .L801B08C0

# @routine m_lv4jibak 801B128C LayLevel4SuicideFuse
# WHAT IT DOES: Lays the fuse to one target and starts its task.
# HOW: The first target sets the start under the attacker. The fuse goes to the target in steps of random length and winds to both sides of the
#      straight way along a sine of random width; a random number decides to which side first. Every section is turned towards the way from the last
#      place to this one. The first section takes the turn of the second. The target's size has a limit.
# Entry: the target, the attacker. Exit: the fuse and the count of fuses.
.section .text.LayLevel4SuicideFuse, "ax", @progbits
.globl LayLevel4SuicideFuse
LayLevel4SuicideFuse:
    addiu $sp, $sp, -0x38
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $a1, $zero
    lui $a0, %hi(RunLevel4SuicideFuse)
    addiu $a0, $a0, %lo(RunLevel4SuicideFuse)
    sw $ra, 0x30($sp)
    sw $s7, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s1, 0x14($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    addu $a0, $s2, $zero
    sll $v1, $s2, 1
    addu $v1, $v1, $s2
    sll $s0, $v1, 5
    subu $s0, $s0, $v1
    sll $s0, $s0, 3
    subu $s0, $s0, $s2
    sll $s0, $s0, 2
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s5, $v0, $v1
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s5, 0x4
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    addiu $s4, $v0, 0xE0
    slti $v0, $s4, 0x4F3
    bne $v0, $zero, .L801B1338
     lui $s1, %hi(D_1F800068)
    ori $s4, $zero, 0x4F2
.L801B1338:
    lui $v0, 0x1B4E
    ori $v0, $v0, 0x81B5
    sll $v1, $s4, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    lui $v0, %hi(level4_suicide_fuse_count)
    lhu $v0, %lo(level4_suicide_fuse_count)($v0)
    lui $a0, %hi(level4_suicide_fuse_count)
    lw $a0, %lo(level4_suicide_fuse_count)($a0)
    lui $s0, %hi(D_801CFD3A)
    addiu $s0, $s0, %lo(D_801CFD3A)
    sh $s4, 0xC($s5)
    sh $zero, 0x12($s5)
    sh $zero, 0x14($s5)
    sh $s2, 0x16($s5)
    sh $v0, 0x10($s5)
    addiu $v0, $a0, 0x1
    lui $at, %hi(level4_suicide_fuse_count)
    sw $v0, %lo(level4_suicide_fuse_count)($at)
    mfhi $v0
    sra $v0, $v0, 5
    subu $v0, $v0, $v1
    sh $v0, 0xE($s5)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 5
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(level4_suicide_fuses)
    addiu $a0, $a0, %lo(level4_suicide_fuses)
    lh $v1, 0x0($s0)
    nop
    bne $v1, $zero, .L801B1410
     addu $s2, $v0, $a0
    addu $a0, $s3, $zero
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, -0x6
    ori $v0, $zero, 0x1
    lui $at, %hi(D_801CFD36)
    sh $zero, %lo(D_801CFD36)($at)
    sh $v0, 0x0($s0)
.L801B1410:
    jal func_80042DA8
     nop
    lh $v1, 0x4($s5)
    lui $a0, %hi(level4_suicide_origin)
    lh $a0, %lo(level4_suicide_origin)($a0)
    addu $s3, $v0, $zero
    sw $zero, 0x18($s2)
    subu $v1, $v1, $a0
    sw $v1, 0x14($s2)
    lh $a0, 0x8($s5)
    lui $v1, %hi(D_801CFD38)
    lh $v1, %lo(D_801CFD38)($v1)
    andi $v0, $s3, 0x1
    subu $a0, $a0, $v1
    beq $v0, $zero, .L801B1464
     sw $a0, 0x1C($s2)
    lw $v1, 0x14($s2)
    subu $v0, $zero, $a0
    sw $v0, 0x24($s2)
    j .L801B1474
     sw $v1, 0x2C($s2)
.L801B1464:
    lw $v0, 0x14($s2)
    sw $a0, 0x24($s2)
    subu $v0, $zero, $v0
    sw $v0, 0x2C($s2)
.L801B1474:
    addiu $a0, $s2, 0x14
    addu $a1, $a0, $zero
    jal func_8003A08C
     sw $zero, 0x28($s2)
    addu $s0, $v0, $zero
    addiu $a0, $s2, 0x24
    jal func_8003A08C
     addu $a1, $a0, $zero
    jal SquareRoot0
     addu $a0, $s0, $zero
    lui $v1, 0xEA0E
    ori $v1, $v1, 0xA0EB
    mult $s3, $v1
    mfhi $a1
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $s4, $v1
    mfhi $a0
    sra $v1, $s4, 31
    subu $s4, $a0, $v1
    div $zero, $s3, $s4
    bne $s4, $zero, .L801B14D4
     nop
    break 7
.L801B14D4:
    addiu $at, $zero, -0x1
    bne $s4, $at, .L801B14EC
     lui $at, 0x8000
    bne $s3, $at, .L801B14EC
     nop
    break 6
.L801B14EC:
    mfhi $a2
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $s3, $v1
    sra $a3, $s3, 31
    mfhi $a0
    sra $a0, $a0, 1
    subu $a0, $a0, $a3
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $s3, $v1
    addiu $v1, $v1, 0x10
    ori $a0, $zero, 0x1000
    div $zero, $a0, $v1
    bne $v1, $zero, .L801B1534
     nop
    break 7
.L801B1534:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B154C
     lui $at, 0x8000
    bne $a0, $at, .L801B154C
     nop
    break 6
.L801B154C:
    mflo $a0
    addu $a1, $a1, $s3
    sra $a1, $a1, 7
    subu $a1, $a1, $a3
    sll $v1, $a1, 3
    addu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v1, $s3, $v1
    addiu $v1, $v1, 0xC8
    sw $v1, %lo(D_1F800060)($s1)
    lui $v1, %hi(level4_suicide_origin)
    addiu $v1, $v1, %lo(level4_suicide_origin)
    addu $a2, $s4, $a2
    sw $a2, %lo(D_1F800064)($s1)
    sw $a0, %lo(D_1F800078)($s1)
    sw $a0, %lo(D_1F800068)($s1)
    lwl $a0, 0x3($v1)
    lwr $a0, 0x0($v1)
    lwl $a1, 0x7($v1)
    lwr $a1, 0x4($v1)
    swl $a0, %lo(D_1F800013)($s1)
    swr $a0, %lo(D_1F800010)($s1)
    swl $a1, %lo(D_1F800017)($s1)
    swr $a1, %lo(D_1F800014)($s1)
    lwl $v1, 0x7($s5)
    lwr $v1, 0x4($s5)
    lwl $a0, 0xB($s5)
    lwr $a0, 0x8($s5)
    swl $v1, %lo(D_1F80001B)($s1)
    swr $v1, %lo(D_1F800018)($s1)
    swl $a0, %lo(D_1F80001F)($s1)
    swr $a0, %lo(D_1F80001C)($s1)
    lw $a0, 0x14($s2)
    lw $v1, %lo(D_1F800060)($s1)
    nop
    mult $a0, $v1
    sw $zero, %lo(D_1F8000D4)($s1)
    mflo $v1
    sra $v1, $v1, 12
    sw $v1, %lo(D_1F8000D0)($s1)
    lw $a0, 0x1C($s2)
    lw $v1, %lo(D_1F800060)($s1)
    nop
    mult $a0, $v1
    mflo $v1
    sra $v1, $v1, 12
    sw $v1, %lo(D_1F8000D8)($s1)
    lw $v1, 0x24($s2)
    lw $a0, 0x28($s2)
    lw $a1, 0x2C($s2)
    lw $a2, 0x30($s2)
    sw $v1, %lo(D_1F8000E0)($s1)
    sw $a0, %lo(D_1F8000E4)($s1)
    sw $a1, %lo(D_1F8000E8)($s1)
    sw $a2, %lo(D_1F8000EC)($s1)
    lw $v1, %lo(D_1F800060)($s1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B1648
     nop
    break 7
.L801B1648:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1660
     lui $at, 0x8000
    bne $v0, $at, .L801B1660
     nop
    break 6
.L801B1660:
    mflo $v0
    nop
    addiu $s5, $v0, 0x1
    slti $v0, $s5, 0x21
    bne $v0, $zero, .L801B167C
     ori $s4, $zero, 0x1
    ori $s5, $zero, 0x20
.L801B167C:
    sw $s5, 0x4($s2)
    addiu $s5, $s5, 0x1
    lwl $v0, %lo(D_1F800013)($s1)
    lwr $v0, %lo(D_1F800010)($s1)
    lwl $v1, %lo(D_1F800017)($s1)
    lwr $v1, %lo(D_1F800014)($s1)
    swl $v0, 0x3F($s2)
    swr $v0, 0x3C($s2)
    swl $v1, 0x43($s2)
    swr $v1, 0x40($s2)
    slt $v0, $s4, $s5
    beq $v0, $zero, .L801B17FC
     nop
    addiu $s7, $s1, %lo(D_1F8000C0)
    addu $s6, $zero, $zero
    addiu $s3, $s2, 0x1C
.L801B16BC:
    lw $a0, %lo(D_1F800068)($s1)
    lhu $v0, %lo(D_1F800010)($s1)
    lhu $a1, %lo(D_1F8000D0)($s1)
    lhu $v1, %lo(D_1F800014)($s1)
    lhu $a2, %lo(D_1F8000D8)($s1)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, %lo(D_1F800010)($s1)
    jal rsin
     sh $v1, %lo(D_1F800014)($s1)
    lw $v1, %lo(D_1F800064)($s1)
    nop
    mult $v0, $v1
    mflo $v0
    lw $v1, %lo(D_1F8000E0)($s1)
    sra $s0, $v0, 12
    mult $s0, $v1
    mflo $v1
    lw $v0, %lo(D_1F8000E8)($s1)
    nop
    mult $s0, $v0
    addiu $s4, $s4, 0x1
    addu $a0, $s7, $zero
    lhu $v0, %lo(D_1F800010)($s1)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    lhu $v1, %lo(D_1F800014)($s1)
    addu $a1, $s7, $zero
    sh $zero, %lo(D_1F800022)($s1)
    sh $v0, %lo(D_1F800020)($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, %lo(D_1F800024)($s1)
    lwl $v0, %lo(D_1F800023)($s1)
    lwr $v0, %lo(D_1F800020)($s1)
    lwl $v1, %lo(D_1F800027)($s1)
    lwr $v1, %lo(D_1F800024)($s1)
    swl $v0, 0x3F($s3)
    swr $v0, 0x3C($s3)
    swl $v1, 0x43($s3)
    swr $v1, 0x40($s3)
    addu $a3, $s2, $s6
    lhu $v1, %lo(D_1F800020)($s1)
    lh $a2, 0x3C($a3)
    lhu $v0, %lo(D_1F800024)($s1)
    addiu $s6, $s6, 0x1C
    sw $zero, %lo(D_1F8000C4)($s1)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    subu $v1, $v1, $a2
    sll $v0, $v0, 16
    sw $v1, %lo(D_1F8000C0)($s1)
    lh $v1, 0x40($a3)
    sra $v0, $v0, 16
    subu $v0, $v0, $v1
    jal func_8003A08C
     sw $v0, %lo(D_1F8000C8)($s1)
    lui $a0, %hi(level4_suicide_section_way)
    addiu $a0, $a0, %lo(level4_suicide_section_way)
    addu $a1, $s7, $zero
    jal AngleBetweenVectors
     addiu $a2, $s1, %lo(D_1F8000F0)
    sw $v0, 0x54($s3)
    lw $v0, %lo(D_1F8000F0)($s1)
    lw $v1, %lo(D_1F8000F4)($s1)
    lw $a0, %lo(D_1F8000F8)($s1)
    lw $a1, %lo(D_1F8000FC)($s1)
    sw $v0, 0x44($s3)
    sw $v1, 0x48($s3)
    sw $a0, 0x4C($s3)
    sw $a1, 0x50($s3)
    lw $v0, %lo(D_1F800068)($s1)
    lw $v1, %lo(D_1F800078)($s1)
    nop
    addu $v0, $v0, $v1
    sw $v0, %lo(D_1F800068)($s1)
    slt $v0, $s4, $s5
    bne $v0, $zero, .L801B16BC
     addiu $s3, $s3, 0x1C
.L801B17FC:
    lw $v0, 0x60($s2)
    lw $v1, 0x64($s2)
    lw $a0, 0x68($s2)
    lw $a1, 0x6C($s2)
    sw $v0, 0x44($s2)
    sw $v1, 0x48($s2)
    sw $a0, 0x4C($s2)
    sw $a1, 0x50($s2)
    lw $v0, 0x70($s2)
    nop
    sw $v0, 0x54($s2)
    lw $ra, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_lv4jibak 801B1858 BeginLevel4Suicide
# WHAT IT DOES: Begins the enemy skill Level 4 Suicide.
# HOW: Starts the task that changes the packet buffer, loads the textures, has a fuse laid to every target, one frame apart, and plays the sound.
# Entry: the targets as bits, the attacker. Exit: the start of the fuses is not set yet, and there are none.
.section .text.BeginLevel4Suicide, "ax", @progbits
.globl BeginLevel4Suicide
BeginLevel4Suicide:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(Level4SuicidePacketBufferTask)
    addiu $a0, $a0, %lo(Level4SuicidePacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(level4_suicide_textures)
    addiu $a0, $a0, %lo(level4_suicide_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $at, %hi(level4_suicide_packet_task)
    sw $v0, %lo(level4_suicide_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(LayLevel4SuicideFuse)
    addiu $a3, $a3, %lo(LayLevel4SuicideFuse)
    jal ForEachTarget
     ori $a2, $zero, 0x1
    lui $at, %hi(D_801CFD3A)
    sh $zero, %lo(D_801CFD3A)($at)
    lui $at, %hi(level4_suicide_fuse_count)
    sw $zero, %lo(level4_suicide_fuse_count)($at)
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x116
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
