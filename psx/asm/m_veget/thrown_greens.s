# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_veget 801B0000 StartGysahlGreensEffect
# WHAT IT DOES: Starts the throw of Gysahl Greens.
# HOW: Sets their model and starts the throw to every target.
# Entry: the targets, one bit each, and the actor who throws. Exit: the greens' tasks run.
.section .text.StartGysahlGreensEffect, "ax", @progbits
.globl StartGysahlGreensEffect
StartGysahlGreensEffect:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(gysahl_greens_model)
    addiu $v0, $v0, %lo(gysahl_greens_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(greens_model)
    sw $v0, %lo(greens_model)($at)
    jal StartThrownGreens
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_veget 801B0030 StartKrakkaGreensEffect
# WHAT IT DOES: Starts the throw of Krakka Greens.
# HOW: Sets their model and starts the throw to every target.
# Entry: the targets, one bit each, and the actor who throws. Exit: the greens' tasks run.
.section .text.StartKrakkaGreensEffect, "ax", @progbits
.globl StartKrakkaGreensEffect
StartKrakkaGreensEffect:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(krakka_greens_model)
    addiu $v0, $v0, %lo(krakka_greens_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(greens_model)
    sw $v0, %lo(greens_model)($at)
    jal StartThrownGreens
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_veget 801B0060 StartTantalGreensEffect
# WHAT IT DOES: Starts the throw of Tantal Greens.
# HOW: Sets their model and starts the throw to every target.
# Entry: the targets, one bit each, and the actor who throws. Exit: the greens' tasks run.
.section .text.StartTantalGreensEffect, "ax", @progbits
.globl StartTantalGreensEffect
StartTantalGreensEffect:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(tantal_greens_model)
    addiu $v0, $v0, %lo(tantal_greens_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(greens_model)
    sw $v0, %lo(greens_model)($at)
    jal StartThrownGreens
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_veget 801B0090 StartPahsanaGreensEffect
# WHAT IT DOES: Starts the throw of Pahsana Greens.
# HOW: Sets their model and starts the throw to every target.
# Entry: the targets, one bit each, and the actor who throws. Exit: the greens' tasks run.
.section .text.StartPahsanaGreensEffect, "ax", @progbits
.globl StartPahsanaGreensEffect
StartPahsanaGreensEffect:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(pahsana_greens_model)
    addiu $v0, $v0, %lo(pahsana_greens_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(greens_model)
    sw $v0, %lo(greens_model)($at)
    jal StartThrownGreens
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_veget 801B00C0 StartCurielGreensEffect
# WHAT IT DOES: Starts the throw of Curiel Greens.
# HOW: Sets their model and starts the throw to every target.
# Entry: the targets, one bit each, and the actor who throws. Exit: the greens' tasks run.
.section .text.StartCurielGreensEffect, "ax", @progbits
.globl StartCurielGreensEffect
StartCurielGreensEffect:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(curiel_greens_model)
    addiu $v0, $v0, %lo(curiel_greens_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(greens_model)
    sw $v0, %lo(greens_model)($at)
    jal StartThrownGreens
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_veget 801B00F0 StartMimettGreensEffect
# WHAT IT DOES: Starts the throw of Mimett Greens.
# HOW: Sets their model and starts the throw to every target.
# Entry: the targets, one bit each, and the actor who throws. Exit: the greens' tasks run.
.section .text.StartMimettGreensEffect, "ax", @progbits
.globl StartMimettGreensEffect
StartMimettGreensEffect:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(mimett_greens_model)
    addiu $v0, $v0, %lo(mimett_greens_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(greens_model)
    sw $v0, %lo(greens_model)($at)
    jal StartThrownGreens
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_veget 801B0120 StartReaganGreensEffect
# WHAT IT DOES: Starts the throw of Reagan Greens.
# HOW: Sets their model and starts the throw to every target.
# Entry: the targets, one bit each, and the actor who throws. Exit: the greens' tasks run.
.section .text.StartReaganGreensEffect, "ax", @progbits
.globl StartReaganGreensEffect
StartReaganGreensEffect:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(reagan_greens_model)
    addiu $v0, $v0, %lo(reagan_greens_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(greens_model)
    sw $v0, %lo(greens_model)($at)
    jal StartThrownGreens
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_veget 801B0150 StartSylkisGreensEffect
# WHAT IT DOES: Starts the throw of Sylkis Greens.
# HOW: Sets their model and starts the throw to every target.
# Entry: the targets, one bit each, and the actor who throws. Exit: the greens' tasks run.
.section .text.StartSylkisGreensEffect, "ax", @progbits
.globl StartSylkisGreensEffect
StartSylkisGreensEffect:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(sylkis_greens_model)
    addiu $v0, $v0, %lo(sylkis_greens_model)
    sw $ra, 0x10($sp)
    lui $at, %hi(greens_model)
    sw $v0, %lo(greens_model)($at)
    jal StartThrownGreens
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_veget 801B0180 RunThrownGreens
# WHAT IT DOES: Moves and draws the greens that fly to one target.
# HOW: The model is drawn at its place, and a second time as its shadow at height 0, under all else on the ground. The greens fly for 15 frames,
#      then bounce for 4 with a quarter of their speed, lie for 10 and fade for 10. Each time they touch the ground five puffs of dust go up around
#      them. At the end the hit is shown. While the battle is paused they are drawn but do not move.
# Entry: nothing; the running task is the greens: state is the actor they fly to, target what is added to the fall in a frame, and valueC to valueD
#        their turn. Exit: the packet pointer moves on.
.section .text.RunThrownGreens, "ax", @progbits
.globl RunThrownGreens
RunThrownGreens:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B01E8
     addiu $a0, $s2, 0x14
    lui $v1, %hi(greens_model)
    lw $v1, %lo(greens_model)($v1)
    ori $v0, $zero, 0x180
    lui $at, %hi(D_801C45D4)
    sw $v0, %lo(D_801C45D4)($at)
    lui $at, %hi(D_801C45DA)
    sh $zero, %lo(D_801C45DA)($at)
    lui $at, %hi(D_801C45EA)
    sh $zero, %lo(D_801C45EA)($at)
    lui $at, %hi(greens_request)
    sw $v1, %lo(greens_request)($at)
.L801B01E8:
    lui $a1, %hi(greens_work)
    lw $a1, %lo(greens_work)($a1)
    jal RotMatrix
     addiu $a1, $a1, 0x8
    lui $s1, %hi(battle_camera_matrix)
    addiu $s1, $s1, %lo(battle_camera_matrix)
    addu $a0, $s1, $zero
    lui $v1, %hi(greens_work)
    lw $v1, %lo(greens_work)($v1)
    lh $v0, 0x4($s2)
    lui $s0, %hi(D_801C4604)
    addiu $s0, $s0, %lo(D_801C4604)
    sw $v0, 0x0($s0)
    sw $v0, 0x1C($v1)
    lh $v0, 0x6($s2)
    addiu $a1, $v1, 0x8
    sw $v0, 0x20($v1)
    lh $v0, 0x8($s2)
    addu $a2, $a1, $zero
    lui $at, %hi(D_801C460C)
    sw $v0, %lo(D_801C460C)($at)
    jal CompMatrix
     sw $v0, 0x24($v1)
    lui $a0, %hi(greens_work)
    lw $a0, %lo(greens_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x8
    lui $a0, %hi(greens_work)
    lw $a0, %lo(greens_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x8
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(greens_request)
    addiu $a0, $a0, %lo(greens_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(greens_packets)
    lw $a3, %lo(greens_packets)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s1, $zero
    lui $a2, %hi(greens_work)
    lw $a2, %lo(greens_work)($a2)
    addiu $a1, $s0, -0x14
    lui $at, %hi(greens_packets)
    sw $v0, %lo(greens_packets)($at)
    lui $at, %hi(D_801C4608)
    sw $zero, %lo(D_801C4608)($at)
    jal CompMatrix
     addiu $a2, $a2, 0x8
    lui $a0, %hi(greens_work)
    lw $a0, %lo(greens_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x8
    lui $a0, %hi(greens_work)
    lw $a0, %lo(greens_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x8
    lui $a0, %hi(greens_shadow_request)
    addiu $a0, $a0, %lo(greens_shadow_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(greens_packets)
    lw $a3, %lo(greens_packets)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4078
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(greens_packets)
    sw $v0, %lo(greens_packets)($at)
    bne $v1, $zero, .L801B06A8
     nop
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0xF
    beq $v0, $zero, .L801B036C
     nop
    lhu $v0, 0x4($s2)
    lhu $a0, 0xC($s2)
    lhu $v1, 0x6($s2)
    lhu $a1, 0xE($s2)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s2)
    lhu $v0, 0x8($s2)
    lhu $a0, 0x10($s2)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s2)
    lhu $v1, 0xE($s2)
    lhu $a1, 0x1C($s2)
    addu $v0, $v0, $a0
    j .L801B04FC
     addu $v1, $v1, $a1
.L801B036C:
    addiu $v1, $v1, -0xF
    slti $v0, $v1, 0x4
    beq $v0, $zero, .L801B0508
     nop
    bne $v1, $zero, .L801B04C8
     nop
    lh $v0, 0xC($s2)
    nop
    bgez $v0, .L801B0398
     nop
    addiu $v0, $v0, 0x3
.L801B0398:
    lh $v1, 0x10($s2)
    sra $v0, $v0, 2
    sh $v0, 0xC($s2)
    addiu $v0, $zero, -0x3C
    bgez $v1, .L801B03B4
     sh $v0, 0xE($s2)
    addiu $v1, $v1, 0x3
.L801B03B4:
    sra $v0, $v1, 2
    sh $v0, 0x10($s2)
    addu $s1, $zero, $zero
.L801B03C0:
    jal func_80042DA8
     nop
    lui $a0, 0x6666
    ori $a0, $a0, 0x6667
    sll $v1, $s1, 12
    mult $v1, $a0
    mfhi $a1
    lui $a0, 0xA00A
    ori $a0, $a0, 0xA1
    mult $v0, $a0
    addiu $s1, $s1, 0x1
    sra $v1, $v1, 31
    sra $a1, $a1, 1
    subu $a1, $a1, $v1
    sra $v1, $v0, 31
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 6
    subu $a0, $a0, $v1
    subu $v0, $v0, $a0
    addu $s0, $a1, $v0
    jal rsin
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    sra $v1, $v1, 12
    lhu $v0, 0x4($s2)
    lui $a1, %hi(greens_work)
    lw $a1, %lo(greens_work)($a1)
    addu $v0, $v0, $v1
    sh $v0, 0x0($a1)
    jal rcos
     sh $zero, 0x2($a1)
    ori $a1, $zero, 0x1000
    ori $a2, $zero, 0x1000
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    sra $v1, $v1, 12
    lhu $v0, 0x8($s2)
    lui $a0, %hi(greens_work)
    lw $a0, %lo(greens_work)($a0)
    addu $v0, $v0, $v1
    jal StartDustPuff
     sh $v0, 0x4($a0)
    slti $v0, $s1, 0x5
    bne $v0, $zero, .L801B03C0
     nop
    jal GetSoundPan
     addiu $a0, $s2, 0x4
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0xCC
.L801B04C8:
    lhu $v0, 0x4($s2)
    lhu $a0, 0xC($s2)
    lhu $v1, 0x6($s2)
    lhu $a1, 0xE($s2)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s2)
    lhu $v0, 0x8($s2)
    lhu $a0, 0x10($s2)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s2)
    lhu $v1, 0xE($s2)
    addu $v0, $v0, $a0
    addiu $v1, $v1, 0x1E
.L801B04FC:
    sh $v0, 0x8($s2)
    j .L801B0698
     sh $v1, 0xE($s2)
.L801B0508:
    addiu $v1, $v1, -0x4
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B0618
     nop
    bne $v1, $zero, .L801B0698
     addu $s1, $zero, $zero
.L801B0520:
    jal func_80042DA8
     nop
    lui $a0, 0x6666
    ori $a0, $a0, 0x6667
    sll $v1, $s1, 12
    mult $v1, $a0
    mfhi $a1
    lui $a0, 0xA00A
    ori $a0, $a0, 0xA1
    mult $v0, $a0
    addiu $s1, $s1, 0x1
    sra $v1, $v1, 31
    sra $a1, $a1, 1
    subu $a1, $a1, $v1
    sra $v1, $v0, 31
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 6
    subu $a0, $a0, $v1
    subu $v0, $v0, $a0
    addu $s0, $a1, $v0
    jal rsin
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    sra $v1, $v1, 12
    lhu $v0, 0x4($s2)
    lui $a1, %hi(greens_work)
    lw $a1, %lo(greens_work)($a1)
    addu $v0, $v0, $v1
    sh $v0, 0x0($a1)
    jal rcos
     sh $zero, 0x2($a1)
    ori $a1, $zero, 0x1000
    ori $a2, $zero, 0x1000
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    sra $v1, $v1, 12
    lhu $v0, 0x8($s2)
    lui $a0, %hi(greens_work)
    lw $a0, %lo(greens_work)($a0)
    addu $v0, $v0, $v1
    jal StartDustPuff
     sh $v0, 0x4($a0)
    slti $v0, $s1, 0x5
    bne $v0, $zero, .L801B0520
     nop
    j .L801B0698
     sh $zero, 0x6($s2)
.L801B0618:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B0680
     nop
    bne $v1, $zero, .L801B064C
     lui $v0, 0x6666
    lui $v0, %hi(D_801C45D4)
    lw $v0, %lo(D_801C45D4)($v0)
    nop
    ori $v0, $v0, 0x8
    lui $at, %hi(D_801C45D4)
    sw $v0, %lo(D_801C45D4)($at)
    lui $v0, 0x6666
.L801B064C:
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    lui $at, %hi(D_801C45EA)
    sh $v0, %lo(D_801C45EA)($at)
    lui $at, %hi(D_801C45DA)
    sh $v0, %lo(D_801C45DA)($at)
    j .L801B0698
     nop
.L801B0680:
    lh $a0, 0x0($s2)
    jal ShowTargetHit
     nop
    addiu $v0, $zero, -0x1
    j .L801B06A8
     sh $v0, 0x0($s2)
.L801B0698:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B06A8:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_veget 801B06C4 ThrowGreensToTarget
# WHAT IT DOES: Starts the greens on their way to one target.
# HOW: They start at the middle of the actor who throws and come down on the ground 300 units in front of the target's body. They rise by 200 in the
#      first frame, and the fall is chosen so that they reach the ground in time.
# Entry: the target and the actor who throws. Exit: the greens' task runs.
.section .text.ThrowGreensToTarget, "ax", @progbits
.globl ThrowGreensToTarget
ThrowGreensToTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    lui $a0, %hi(RunThrownGreens)
    addiu $a0, $a0, %lo(RunThrownGreens)
    sw $ra, 0x1C($sp)
    jal StartEffectTask
     sw $s2, 0x18($sp)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s2, $v0, $v1
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    sh $s1, 0x0($s2)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    lui $a2, %hi(greens_way)
    lw $a2, %lo(greens_way)($a2)
    jal GetActorBonePosition
     addu $a0, $s0, $zero
    lui $v0, %hi(greens_way)
    lw $v0, %lo(greens_way)($v0)
    nop
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a0, 0x7($v0)
    lwr $a0, 0x4($v0)
    swl $v1, 0x7($s2)
    swr $v1, 0x4($s2)
    swl $a0, 0xB($s2)
    swr $a0, 0x8($s2)
    sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $s1
    sll $s0, $s0, 2
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $s0
    lh $a0, 0x0($at)
    jal rsin
     nop
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $s0
    lh $v1, 0x0($at)
    nop
    addiu $v1, $v1, 0x12C
    mult $v0, $v1
    lui $a0, %hi(greens_way)
    lw $a0, %lo(greens_way)($a0)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    sh $zero, 0xA($a0)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sh $v1, 0x8($a0)
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $s0
    lh $a0, 0x0($at)
    jal rcos
     nop
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $s0
    lh $v1, 0x0($at)
    nop
    addiu $v1, $v1, 0x12C
    mult $v0, $v1
    lui $a1, %hi(greens_way)
    lw $a1, %lo(greens_way)($a1)
    nop
    lh $v1, 0x8($a1)
    lh $v0, 0x0($a1)
    nop
    subu $a0, $v1, $v0
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    bgez $a0, .L801B085C
     sh $v1, 0xC($a1)
    addiu $a0, $a0, 0xF
.L801B085C:
    sra $v0, $a0, 4
    sh $v0, 0xC($s2)
    addiu $v0, $zero, -0xC8
    sh $v0, 0xE($s2)
    lh $v1, 0xC($a1)
    lh $v0, 0x4($a1)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0888
     lui $a0, 0x5397
    addiu $v0, $v0, 0xF
.L801B0888:
    ori $a0, $a0, 0x829D
    sra $v0, $v0, 4
    sh $v0, 0x10($s2)
    lh $v0, 0x2($a1)
    ori $v1, $zero, 0xAF0
    subu $v1, $v1, $v0
    mult $v1, $a0
    sh $zero, 0x18($s2)
    sh $zero, 0x16($s2)
    sh $zero, 0x14($s2)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 5
    subu $v0, $v0, $v1
    sh $v0, 0x1C($s2)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
