# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_death 801B1F14 DrawDeathSmokeSpreading
# WHAT IT DOES: Draws four puffs that spread out from the reaper.
# HOW: In each frame a puff goes away from the reaper's place by the 32nd part of its distance. It shows eleven pictures.
# Entry: nothing; the running task holds the frame and the first puff. Exit: the packet pointer moves on.
.section .text.DrawDeathSmokeSpreading, "ax", @progbits
.globl DrawDeathSmokeSpreading
DrawDeathSmokeSpreading:
    addiu $sp, $sp, -0x50
    sw $s5, 0x3C($sp)
    addu $s5, $zero, $zero
    sw $s7, 0x44($sp)
    lui $s7, %hi(death_reaper_place)
    addiu $s7, $s7, %lo(death_reaper_place)
    sw $s4, 0x38($sp)
    lui $s4, 0xFF
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x4C($sp)
    sw $fp, 0x48($sp)
    sw $s6, 0x40($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sll $v0, $v0, 5
    addu $s6, $v0, $v1
    lhu $v0, 0x2($s6)
    ori $s4, $s4, 0xFFFF
    lui $at, %hi(D_801BE63C)
    sh $v0, %lo(D_801BE63C)($at)
    lh $s3, 0x18($s6)
    lui $fp, 0xFF00
    sll $s1, $s3, 3
.L801B1F84:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B20AC
     addiu $a0, $sp, 0x18
    lui $at, %hi(death_puffs)
    addiu $at, $at, %lo(death_puffs)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    lh $v1, 0x0($s7)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x18($sp)
    lui $at, %hi(D_801D6882)
    addiu $at, $at, %lo(D_801D6882)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    lh $v1, 0x2($s7)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x1C($sp)
    lui $at, %hi(D_801D6884)
    addiu $at, $at, %lo(D_801D6884)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    lh $v1, 0x4($s7)
    addu $a1, $a0, $zero
    subu $v0, $v0, $v1
    jal func_80039EC4
     sw $v0, 0x20($sp)
    jal SquareRoot0
     addu $a0, $v0, $zero
    lw $v1, 0x18($sp)
    sra $v0, $v0, 5
    mult $v0, $v1
    lui $at, %hi(death_puffs)
    addiu $at, $at, %lo(death_puffs)
    addu $at, $at, $s1
    lhu $a0, 0x0($at)
    mflo $v1
    sra $v1, $v1, 12
    addu $a0, $a0, $v1
    lui $at, %hi(death_puffs)
    addiu $at, $at, %lo(death_puffs)
    addu $at, $at, $s1
    sh $a0, 0x0($at)
    lw $v1, 0x1C($sp)
    nop
    mult $v0, $v1
    lui $at, %hi(D_801D6882)
    addiu $at, $at, %lo(D_801D6882)
    addu $at, $at, $s1
    lhu $a0, 0x0($at)
    mflo $v1
    sra $v1, $v1, 12
    addu $a0, $a0, $v1
    lui $at, %hi(D_801D6882)
    addiu $at, $at, %lo(D_801D6882)
    addu $at, $at, $s1
    sh $a0, 0x0($at)
    lw $v1, 0x20($sp)
    nop
    mult $v0, $v1
    lui $at, %hi(D_801D6884)
    addiu $at, $at, %lo(D_801D6884)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801D6884)
    addiu $at, $at, %lo(D_801D6884)
    addu $at, $at, $s1
    sh $v1, 0x0($at)
.L801B20AC:
    lui $a0, %hi(death_puffs)
    addiu $a0, $a0, %lo(death_puffs)
    addu $a0, $s1, $a0
    lui $at, %hi(D_801D6886)
    addiu $at, $at, %lo(D_801D6886)
    addu $at, $at, $s1
    lh $a1, 0x0($at)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    addu $s2, $v0, $zero
    lw $v0, 0x1C($s2)
    nop
    blez $v0, .L801B2168
     addiu $s1, $s1, 0x8
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    lui $s0, %hi(death_packet_pointer)
    lw $s0, %lo(death_packet_pointer)($s0)
    ori $a3, $zero, 0x20
    sw $zero, 0x10($sp)
    jal SetDrawMode
     addu $a0, $s0, $zero
    lw $v0, 0x1C($s2)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lw $v1, 0x0($s0)
    sra $v0, $v0, 4
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    lw $v0, 0x70($v0)
    and $v1, $v1, $fp
    and $v0, $v0, $s4
    or $v1, $v1, $v0
    sw $v1, 0x0($s0)
    lw $v0, 0x1C($s2)
    nop
    sra $v0, $v0, 4
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    and $a0, $s0, $s4
    lw $v1, 0x70($v0)
    addiu $s0, $s0, 0xC
    lui $at, %hi(death_packet_pointer)
    sw $s0, %lo(death_packet_pointer)($at)
    and $v1, $v1, $fp
    or $v1, $v1, $a0
    sw $v1, 0x70($v0)
.L801B2168:
    lui $a0, %hi(death_spreading_request)
    addiu $a0, $a0, %lo(death_spreading_request)
    ori $a2, $zero, 0xC
    addiu $s3, $s3, 0x1
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(death_packet_pointer)
    lw $a3, %lo(death_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(death_packet_pointer)
    sw $v0, %lo(death_packet_pointer)($at)
    slti $v0, $s3, 0x90
    bne $v0, $zero, .L801B21AC
     addiu $s5, $s5, 0x1
    addu $s1, $zero, $zero
    addu $s3, $zero, $zero
.L801B21AC:
    slti $v0, $s5, 0x4
    bne $v0, $zero, .L801B1F84
     nop
    lh $v0, 0x2($s6)
    nop
    slti $v0, $v0, 0xB
    bne $v0, $zero, .L801B21D0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s6)
.L801B21D0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B21F4
     nop
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s6)
.L801B21F4:
    lw $ra, 0x4C($sp)
    lw $fp, 0x48($sp)
    lw $s7, 0x44($sp)
    lw $s6, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_death 801B2228 DrawDeathSmokeSinking
# WHAT IT DOES: Draws one puff that circles down round the reaper and grows dark.
# HOW: Its place is on a circle round the task's place. In each frame it sinks, goes round, moves outwards and grows a little; its colour goes from
#      48 down by 4. It shows eleven pictures.
# Entry: nothing; the running task holds place, angle, size and distance with their steps. Exit: the packet pointer moves on.
.section .text.DrawDeathSmokeSinking, "ax", @progbits
.globl DrawDeathSmokeSinking
DrawDeathSmokeSinking:
    addiu $sp, $sp, -0x60
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s3, 0x54($sp)
    lui $s3, %hi(D_801BE648)
    addiu $s3, $s3, %lo(D_801BE648)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $a0, $sp, 0x18
    sw $ra, 0x58($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x2($s1)
    addiu $s0, $sp, 0x28
    sh $v0, 0x0($s3)
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x30
    sh $zero, 0x18($sp)
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    lui $at, %hi(D_801BE646)
    sb $v0, %lo(D_801BE646)($at)
    lui $at, %hi(D_801BE645)
    sb $v0, %lo(D_801BE645)($at)
    lui $at, %hi(D_801BE644)
    sb $v0, %lo(D_801BE644)($at)
    lhu $v0, 0xC($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x1C($sp)
    jal RotMatrix
     sh $v0, 0x1A($sp)
    addu $a0, $s0, $zero
    addiu $s0, $sp, 0x20
    addu $a1, $s0, $zero
    lhu $v0, 0x12($s1)
    addu $a2, $s0, $zero
    sh $zero, 0x22($sp)
    sh $zero, 0x24($sp)
    jal ApplyMatrixSV
     sh $v0, 0x20($sp)
    lhu $v0, 0x20($sp)
    lhu $v1, 0x4($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x20($sp)
    lhu $v0, 0x22($sp)
    lhu $v1, 0x6($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x22($sp)
    lhu $v0, 0x24($sp)
    lhu $v1, 0x8($s1)
    addu $a0, $s0, $zero
    addu $v0, $v0, $v1
    sh $v0, 0x24($sp)
    lh $a1, 0x10($s1)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    addu $s2, $v0, $zero
    lw $v0, 0x1C($s2)
    nop
    blez $v0, .L801B23B8
     ori $a2, $zero, 0x1
    addu $a1, $zero, $zero
    lui $s0, %hi(death_packet_pointer)
    lw $s0, %lo(death_packet_pointer)($s0)
    ori $a3, $zero, 0x20
    sw $zero, 0x10($sp)
    jal SetDrawMode
     addu $a0, $s0, $zero
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    lui $a2, 0xFF00
    lw $v0, 0x1C($s2)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lw $v1, 0x0($s0)
    sra $v0, $v0, 4
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lw $v0, 0x70($v0)
    and $v1, $v1, $a2
    and $v0, $v0, $a0
    or $v1, $v1, $v0
    sw $v1, 0x0($s0)
    lw $v0, 0x1C($s2)
    and $a0, $s0, $a0
    sra $v0, $v0, 4
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lw $v1, 0x70($v0)
    addiu $s0, $s0, 0xC
    lui $at, %hi(death_packet_pointer)
    sw $s0, %lo(death_packet_pointer)($at)
    and $v1, $v1, $a2
    or $v1, $v1, $a0
    sw $v1, 0x70($v0)
.L801B23B8:
    addiu $a0, $s3, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(death_packet_pointer)
    lw $a3, %lo(death_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(death_packet_pointer)
    sw $v0, %lo(death_packet_pointer)($at)
    slti $v1, $v1, 0xB
    bne $v1, $zero, .L801B23F4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B23F4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2458
     nop
    lhu $v0, 0x6($s1)
    lhu $a2, 0x2($s1)
    lhu $v1, 0x14($s1)
    lhu $a0, 0x10($s1)
    lhu $a1, 0x16($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x6($s1)
    lhu $v0, 0xC($s1)
    lhu $v1, 0xE($s1)
    addiu $a2, $a2, 0x1
    sh $a2, 0x2($s1)
    subu $v0, $v0, $v1
    sh $v0, 0xC($s1)
    sll $v0, $a0, 16
    sra $v0, $v0, 24
    lhu $v1, 0x12($s1)
    addu $a0, $a0, $v0
    sh $a0, 0x10($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x12($s1)
.L801B2458:
    lw $ra, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_death 801B2478 DrawDeathSmokeGathering
# WHAT IT DOES: Draws four puffs that gather at the reaper's place.
# HOW: As DrawDeathSmokeSpreading, but towards the place, by the 64th part of the distance in each frame.
# Entry: nothing; the running task holds the frame and the first puff. Exit: the packet pointer moves on.
.section .text.DrawDeathSmokeGathering, "ax", @progbits
.globl DrawDeathSmokeGathering
DrawDeathSmokeGathering:
    addiu $sp, $sp, -0x50
    sw $s5, 0x3C($sp)
    addu $s5, $zero, $zero
    sw $s7, 0x44($sp)
    lui $s7, %hi(death_reaper_place)
    addiu $s7, $s7, %lo(death_reaper_place)
    sw $s4, 0x38($sp)
    lui $s4, 0xFF
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x4C($sp)
    sw $fp, 0x48($sp)
    sw $s6, 0x40($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sll $v0, $v0, 5
    addu $s6, $v0, $v1
    lhu $v0, 0x2($s6)
    ori $s4, $s4, 0xFFFF
    lui $at, %hi(D_801BE654)
    sh $v0, %lo(D_801BE654)($at)
    lh $s3, 0x18($s6)
    lui $fp, 0xFF00
    sll $s1, $s3, 3
.L801B24E8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2610
     addiu $a0, $sp, 0x18
    lh $v0, 0x0($s7)
    lui $at, %hi(death_puffs)
    addiu $at, $at, %lo(death_puffs)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x18($sp)
    lh $v0, 0x2($s7)
    lui $at, %hi(D_801D6882)
    addiu $at, $at, %lo(D_801D6882)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x1C($sp)
    lh $v0, 0x4($s7)
    lui $at, %hi(D_801D6884)
    addiu $at, $at, %lo(D_801D6884)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    addu $a1, $a0, $zero
    subu $v0, $v0, $v1
    jal func_80039EC4
     sw $v0, 0x20($sp)
    jal SquareRoot0
     addu $a0, $v0, $zero
    lw $v1, 0x18($sp)
    sra $v0, $v0, 6
    mult $v0, $v1
    lui $at, %hi(death_puffs)
    addiu $at, $at, %lo(death_puffs)
    addu $at, $at, $s1
    lhu $a0, 0x0($at)
    mflo $v1
    sra $v1, $v1, 12
    addu $a0, $a0, $v1
    lui $at, %hi(death_puffs)
    addiu $at, $at, %lo(death_puffs)
    addu $at, $at, $s1
    sh $a0, 0x0($at)
    lw $v1, 0x1C($sp)
    nop
    mult $v0, $v1
    lui $at, %hi(D_801D6882)
    addiu $at, $at, %lo(D_801D6882)
    addu $at, $at, $s1
    lhu $a0, 0x0($at)
    mflo $v1
    sra $v1, $v1, 12
    addu $a0, $a0, $v1
    lui $at, %hi(D_801D6882)
    addiu $at, $at, %lo(D_801D6882)
    addu $at, $at, $s1
    sh $a0, 0x0($at)
    lw $v1, 0x20($sp)
    nop
    mult $v0, $v1
    lui $at, %hi(D_801D6884)
    addiu $at, $at, %lo(D_801D6884)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801D6884)
    addiu $at, $at, %lo(D_801D6884)
    addu $at, $at, $s1
    sh $v1, 0x0($at)
.L801B2610:
    lui $a0, %hi(death_puffs)
    addiu $a0, $a0, %lo(death_puffs)
    addu $a0, $s1, $a0
    lui $at, %hi(D_801D6886)
    addiu $at, $at, %lo(D_801D6886)
    addu $at, $at, $s1
    lh $a1, 0x0($at)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    addu $s2, $v0, $zero
    lw $v0, 0x1C($s2)
    nop
    blez $v0, .L801B26CC
     addiu $s1, $s1, 0x8
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    lui $s0, %hi(death_packet_pointer)
    lw $s0, %lo(death_packet_pointer)($s0)
    ori $a3, $zero, 0x20
    sw $zero, 0x10($sp)
    jal SetDrawMode
     addu $a0, $s0, $zero
    lw $v0, 0x1C($s2)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lw $v1, 0x0($s0)
    sra $v0, $v0, 4
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    lw $v0, 0x70($v0)
    and $v1, $v1, $fp
    and $v0, $v0, $s4
    or $v1, $v1, $v0
    sw $v1, 0x0($s0)
    lw $v0, 0x1C($s2)
    nop
    sra $v0, $v0, 4
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    and $a0, $s0, $s4
    lw $v1, 0x70($v0)
    addiu $s0, $s0, 0xC
    lui $at, %hi(death_packet_pointer)
    sw $s0, %lo(death_packet_pointer)($at)
    and $v1, $v1, $fp
    or $v1, $v1, $a0
    sw $v1, 0x70($v0)
.L801B26CC:
    lui $a0, %hi(death_gathering_request)
    addiu $a0, $a0, %lo(death_gathering_request)
    ori $a2, $zero, 0xC
    addiu $s3, $s3, 0x1
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(death_packet_pointer)
    lw $a3, %lo(death_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(death_packet_pointer)
    sw $v0, %lo(death_packet_pointer)($at)
    slti $v0, $s3, 0x90
    bne $v0, $zero, .L801B2710
     addiu $s5, $s5, 0x1
    addu $s1, $zero, $zero
    addu $s3, $zero, $zero
.L801B2710:
    slti $v0, $s5, 0x4
    bne $v0, $zero, .L801B24E8
     nop
    lh $v0, 0x2($s6)
    nop
    slti $v0, $v0, 0xB
    bne $v0, $zero, .L801B2734
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s6)
.L801B2734:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2758
     nop
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s6)
.L801B2758:
    lw $ra, 0x4C($sp)
    lw $fp, 0x48($sp)
    lw $s7, 0x44($sp)
    lw $s6, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_death 801B278C RunDeathSmoke
# WHAT IT DOES: Runs the smoke and the dark of the magic, and lets the reaper come in frame 30.
# HOW: Frames 1 to 16 start puffs high up that gather, frames 6 to 26 puffs that circle down, and frames 21 to 95 puffs at the reaper's place that
#      spread out, one more in each frame up to five. The stage goes half dark in ten frames and comes back from frame 95 on. It ends in
#      frame 103.
# Entry: nothing; the running task holds the reaper's place, its angle, and 1 in valueD against several targets. Exit: nothing.
.section .text.RunDeathSmoke, "ax", @progbits
.globl RunDeathSmoke
RunDeathSmoke:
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
    bne $v0, $zero, .L801B2DE8
     sw $s0, 0x18($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s2, $v0, $s0
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x1E
    bne $v1, $v0, .L801B283C
     nop
    lh $v0, 0x18($s2)
    lui $a0, %hi(RunDeathReaperOnOne)
    addiu $a0, $a0, %lo(RunDeathReaperOnOne)
    beq $v0, $zero, .L801B2800
     nop
    lui $a0, %hi(RunDeathReaperOnAll)
    addiu $a0, $a0, %lo(RunDeathReaperOnAll)
.L801B2800:
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s0
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    lhu $v0, 0xC($s2)
    nop
    sh $v0, 0xC($s0)
.L801B283C:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0x10
    beq $v0, $zero, .L801B29C0
     nop
    lui $a0, %hi(DrawDeathSmokeGathering)
    addiu $a0, $a0, %lo(DrawDeathSmokeGathering)
    lui $s1, %hi(death_next_puff)
    lw $s1, %lo(death_next_puff)($s1)
    jal StartEffectTask
     ori $s6, $zero, 0x12AA
    addu $s4, $zero, $zero
    lui $s5, 0x91A2
    ori $s5, $s5, 0xB3C5
    sll $v0, $v0, 5
    sll $s0, $s1, 3
    lui $at, %hi(D_80162D8C)
    addiu $at, $at, %lo(D_80162D8C)
    addu $at, $at, $v0
    sh $s1, 0x0($at)
.L801B2890:
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B28AC
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B28AC:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042BE0
     addiu $s3, $v0, 0x800
    mult $v0, $s5
    sra $v1, $v0, 31
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 5
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lhu $a0, 0x4($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x384
    lui $at, %hi(death_puffs)
    addiu $at, $at, %lo(death_puffs)
    addu $at, $at, $s0
    sh $a0, 0x0($at)
    lhu $v0, 0x6($s2)
    nop
    addiu $v0, $v0, -0xA5A
    lui $at, %hi(D_801D6882)
    addiu $at, $at, %lo(D_801D6882)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal func_80042BE0
     addiu $s1, $s1, 0x1
    mult $v0, $s5
    sra $v1, $v0, 31
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 10
    mult $s6, $s3
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 5
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lhu $a0, 0x8($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x384
    lui $at, %hi(D_801D6884)
    addiu $at, $at, %lo(D_801D6884)
    addu $at, $at, $s0
    sh $a0, 0x0($at)
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801D6886)
    addiu $at, $at, %lo(D_801D6886)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    slti $v0, $s1, 0x90
    bne $v0, $zero, .L801B29A8
     addiu $s0, $s0, 0x8
    addu $s0, $zero, $zero
    addu $s1, $zero, $zero
.L801B29A8:
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x4
    bne $v0, $zero, .L801B2890
     nop
    lui $at, %hi(death_next_puff)
    sw $s1, %lo(death_next_puff)($at)
.L801B29C0:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x6
    sltiu $v0, $v0, 0x15
    beq $v0, $zero, .L801B2B64
     nop
    ori $s6, $zero, 0x12AA
    addu $s4, $zero, $zero
    lui $s1, 0x8888
    ori $s1, $s1, 0x8889
.L801B29E8:
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B2A04
     sra $v0, $v0, 11
    addiu $v0, $v1, 0x7FF
    sra $v0, $v0, 11
.L801B2A04:
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    lui $a0, %hi(DrawDeathSmokeSinking)
    addiu $a0, $a0, %lo(DrawDeathSmokeSinking)
    jal StartEffectTask
     addiu $s3, $v0, 0x700
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    lhu $v1, 0x6($s0)
    lui $v0, %hi(death_next_puff)
    lw $v0, %lo(death_next_puff)($v0)
    addiu $v1, $v1, -0x9F6
    addu $v0, $s4, $v0
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 6
    sh $v1, 0x6($s0)
    jal func_80042BE0
     sh $v0, 0xC($s0)
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    mfhi $a0
    mult $s6, $s3
    sra $v1, $v0, 31
    addu $a0, $a0, $v0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x20
    sh $v0, 0xE($s0)
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042BE0
     sh $v0, 0x10($s0)
    mult $v0, $s1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 1
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x1C
    jal func_80042BE0
     sh $v0, 0x12($s0)
    mult $v0, $s1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0xDC
    jal func_80042BE0
     sh $v0, 0x14($s0)
    mult $v0, $s1
    addiu $s4, $s4, 0x1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x14
    sh $v0, 0x16($s0)
    slti $v0, $s4, 0x5
    bne $v0, $zero, .L801B29E8
     nop
.L801B2B64:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x15
    sltiu $v0, $v0, 0x4B
    beq $v0, $zero, .L801B2D38
     nop
    lui $a0, %hi(DrawDeathSmokeSpreading)
    addiu $a0, $a0, %lo(DrawDeathSmokeSpreading)
    lui $s1, %hi(death_next_puff)
    lw $s1, %lo(death_next_puff)($s1)
    jal StartEffectTask
     ori $s6, $zero, 0x12AA
    sll $v0, $v0, 5
    lui $at, %hi(D_80162D8C)
    addiu $at, $at, %lo(D_80162D8C)
    addu $at, $at, $v0
    sh $s1, 0x0($at)
    lhu $v0, 0x12($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x12($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x5
    bne $v0, $zero, .L801B2BD4
     addu $s4, $zero, $zero
    ori $v0, $zero, 0x5
    sh $v0, 0x12($s2)
.L801B2BD4:
    lh $v0, 0x12($s2)
    nop
    blez $v0, .L801B2D30
     nop
    lui $s5, 0x7728
    ori $s5, $s5, 0x773
    sll $s0, $s1, 3
.L801B2BF0:
    jal func_80042BE0
     addiu $s1, $s1, 0x1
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
    jal func_80042BE0
     addiu $s3, $v0, 0x700
    mult $v0, $s5
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lhu $a0, 0x4($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x226
    lui $at, %hi(death_puffs)
    addiu $at, $at, %lo(death_puffs)
    addu $at, $at, $s0
    sh $a0, 0x0($at)
    lhu $v0, 0x6($s2)
    nop
    lui $at, %hi(D_801D6882)
    addiu $at, $at, %lo(D_801D6882)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    mult $v0, $s5
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 4
    mult $s6, $s3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lhu $a0, 0x8($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x226
    lui $at, %hi(D_801D6884)
    addiu $at, $at, %lo(D_801D6884)
    addu $at, $at, $s0
    sh $a0, 0x0($at)
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801D6886)
    addiu $at, $at, %lo(D_801D6886)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    slti $v0, $s1, 0x90
    bne $v0, $zero, .L801B2D1C
     addiu $s0, $s0, 0x8
    addu $s0, $zero, $zero
    addu $s1, $zero, $zero
.L801B2D1C:
    lh $v0, 0x12($s2)
    addiu $s4, $s4, 0x1
    slt $v0, $s4, $v0
    bne $v0, $zero, .L801B2BF0
     nop
.L801B2D30:
    lui $at, %hi(death_next_puff)
    sw $s1, %lo(death_next_puff)($at)
.L801B2D38:
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B2D84
     slti $v0, $v1, 0x5F
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lh $v0, 0x2($s2)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    addu $v1, $v1, $v0
    j .L801B2DB4
     sll $v1, $v1, 2
.L801B2D84:
    bne $v0, $zero, .L801B2DB0
     addiu $v1, $v1, -0x5F
    sll $v1, $v1, 8
    ori $v0, $zero, 0x800
    subu $v0, $v0, $v1
    addu $v1, $v0, $zero
    sll $v0, $v0, 16
    bgez $v0, .L801B2DB4
     nop
    j .L801B2DB4
     addu $v1, $zero, $zero
.L801B2DB0:
    ori $v1, $zero, 0x800
.L801B2DB4:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x67
    bne $v0, $zero, .L801B2DD0
     addiu $v0, $zero, -0x1
    addu $v1, $zero, $zero
    sh $v0, 0x0($s2)
.L801B2DD0:
    lui $at, %hi(stage_fade_level)
    sh $v1, %lo(stage_fade_level)($at)
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B2DE8:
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
