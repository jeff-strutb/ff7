# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wpyu 801B14A4 RunYuffieThroughFlight
# WHAT IT DOES: Runs the throw of a weapon of Yuffie that flies through the target.
# HOW: On the first frame it works out direction and speed and starts the weapon, which covers a sixth of the way in a frame and spins. The hit shows
#      with its sound on frame 7, and the task ends on frame 30. It halts while the battle is paused.
# Entry: nothing; the running task counts the frames. Exit: the direction of the throw.
.section .text.RunYuffieThroughFlight, "ax", @progbits
.globl RunYuffieThroughFlight
RunYuffieThroughFlight:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x38
    sw $s4, 0x30($sp)
    lui $s4, %hi(effect_tasks)
    addiu $s4, $s4, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1678
     addu $s3, $v0, $s4
    lh $v0, 0x2($s3)
    nop
    bne $v0, $zero, .L801B1610
     nop
    lui $s1, %hi(yuffie_throw_direction)
    addiu $s1, $s1, %lo(yuffie_throw_direction)
    addu $a0, $s1, $zero
    lui $s2, %hi(yuffie_throw_start_place)
    addiu $s2, $s2, %lo(yuffie_throw_start_place)
    lui $v0, %hi(yuffie_throw_target_place)
    lh $v0, %lo(yuffie_throw_target_place)($v0)
    lh $v1, 0x0($s2)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x0($s1)
    lui $v0, %hi(D_801D3BCE)
    lh $v0, %lo(D_801D3BCE)($v0)
    lui $a2, %hi(D_801D3BD6)
    lh $a2, %lo(D_801D3BD6)($a2)
    lui $v1, %hi(D_801D3BD0)
    lh $v1, %lo(D_801D3BD0)($v1)
    lui $a3, %hi(D_801D3BD8)
    lh $a3, %lo(D_801D3BD8)($a3)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    lui $at, %hi(D_801D3BF0)
    sw $v0, %lo(D_801D3BF0)($at)
    lui $at, %hi(D_801D3BF4)
    sw $v1, %lo(D_801D3BF4)($at)
    jal func_8003A08C
     addu $a1, $s1, $zero
    jal SquareRoot0
     addu $a0, $v0, $zero
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    lui $a0, %hi(DrawYuffieThroughWeapon)
    addiu $a0, $a0, %lo(DrawYuffieThroughWeapon)
    sra $v0, $v0, 31
    mfhi $s0
    jal StartEffectTask
     subu $s0, $s0, $v0
    sll $v0, $v0, 5
    addu $v0, $v0, $s4
    lwl $v1, 0x3($s2)
    lwr $v1, 0x0($s2)
    lwl $a0, 0x7($s2)
    lwr $a0, 0x4($s2)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    lw $v1, 0x0($s1)
    nop
    mult $s0, $v1
    mflo $v1
    sra $v1, $v1, 12
    sh $v1, 0xC($v0)
    lui $v1, %hi(D_801D3BF0)
    lw $v1, %lo(D_801D3BF0)($v1)
    nop
    mult $s0, $v1
    mflo $v1
    sra $v1, $v1, 12
    sh $v1, 0xE($v0)
    lui $v1, %hi(D_801D3BF4)
    lw $v1, %lo(D_801D3BF4)($v1)
    nop
    mult $s0, $v1
    sh $zero, 0x14($v0)
    ori $v1, $zero, 0x2BC
    sh $v1, 0x16($v0)
    mflo $v1
    sra $v1, $v1, 12
    sh $v1, 0x10($v0)
.L801B1610:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x7
    bne $v1, $v0, .L801B1650
     nop
    lui $a0, %hi(yuffie_throw_target)
    lw $a0, %lo(yuffie_throw_target)($a0)
    jal ShowTargetHit
     nop
    lui $a0, %hi(yuffie_throw_target_place)
    addiu $a0, $a0, %lo(yuffie_throw_target_place)
    jal GetSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x159
.L801B1650:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B1668
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B1668:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B1678:
    lw $ra, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_wpyu 801B169C RunYuffieReturnFlight
# WHAT IT DOES: Runs the throw of a weapon of Yuffie that comes back.
# HOW: On the first frame it works out direction and speed and starts the weapon, which covers a quarter of the way in a frame and spins. The hit
#      shows with its sound on frame 20, when the weapon passes the target on its way back. The task ends on frame 30. It halts while the battle is
#      paused.
# Entry: nothing; the running task counts the frames. Exit: the direction of the throw.
.section .text.RunYuffieReturnFlight, "ax", @progbits
.globl RunYuffieReturnFlight
RunYuffieReturnFlight:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x38
    sw $s4, 0x30($sp)
    lui $s4, %hi(effect_tasks)
    addiu $s4, $s4, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1854
     addu $s2, $v0, $s4
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B17EC
     nop
    lui $s1, %hi(yuffie_throw_direction)
    addiu $s1, $s1, %lo(yuffie_throw_direction)
    addu $a0, $s1, $zero
    lui $s3, %hi(yuffie_throw_start_place)
    addiu $s3, $s3, %lo(yuffie_throw_start_place)
    lui $v0, %hi(yuffie_throw_target_place)
    lh $v0, %lo(yuffie_throw_target_place)($v0)
    lh $v1, 0x0($s3)
    addu $a1, $s1, $zero
    subu $v0, $v0, $v1
    sw $v0, 0x0($s1)
    lui $v0, %hi(D_801D3BCE)
    lh $v0, %lo(D_801D3BCE)($v0)
    lui $a2, %hi(D_801D3BD6)
    lh $a2, %lo(D_801D3BD6)($a2)
    lui $v1, %hi(D_801D3BD0)
    lh $v1, %lo(D_801D3BD0)($v1)
    lui $a3, %hi(D_801D3BD8)
    lh $a3, %lo(D_801D3BD8)($a3)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    sw $v0, 0x4($s1)
    jal func_8003A08C
     sw $v1, 0x8($s1)
    jal SquareRoot0
     addu $a0, $v0, $zero
    bgez $v0, .L801B1760
     nop
    addiu $v0, $v0, 0x3
.L801B1760:
    lui $a0, %hi(DrawYuffieReturnWeapon)
    addiu $a0, $a0, %lo(DrawYuffieReturnWeapon)
    jal StartEffectTask
     sra $s0, $v0, 2
    sll $v0, $v0, 5
    addu $v0, $v0, $s4
    lwl $v1, 0x3($s3)
    lwr $v1, 0x0($s3)
    lwl $a0, 0x7($s3)
    lwr $a0, 0x4($s3)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    lw $v1, 0x0($s1)
    nop
    mult $s0, $v1
    mflo $v1
    sra $v1, $v1, 12
    sh $v1, 0xC($v0)
    lw $v1, 0x4($s1)
    nop
    mult $s0, $v1
    mflo $v1
    sra $v1, $v1, 12
    sh $v1, 0xE($v0)
    lw $v1, 0x8($s1)
    nop
    mult $s0, $v1
    sh $zero, 0x14($v0)
    ori $v1, $zero, 0x2BC
    sh $v1, 0x16($v0)
    mflo $v1
    sra $v1, $v1, 12
    sh $v1, 0x10($v0)
.L801B17EC:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x14
    bne $v1, $v0, .L801B182C
     nop
    lui $a0, %hi(yuffie_throw_target)
    lw $a0, %lo(yuffie_throw_target)($a0)
    jal ShowTargetHit
     nop
    lui $a0, %hi(yuffie_throw_target_place)
    addiu $a0, $a0, %lo(yuffie_throw_target_place)
    jal GetSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x159
.L801B182C:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B1844
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B1844:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B1854:
    lw $ra, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_wpyu 801B1878 RunYuffieSwarmFlight
# WHAT IT DOES: Runs the throw of the Spiral Shuriken and the Magic Shuriken: the weapon vanishes and comes back as seven blades.
# HOW: On the first frame it starts the weapon with a speed of 300. On each of the frames 7 to 13 it starts one blade that ends at a random point of
#      the target's body: the blade begins four steps before that point, with a random speed and spin, and lives so long that all vanish together.
#      The hit shows with its sound on frame 26, and the task ends on frame 30. It halts while the battle is paused.
# Entry: nothing; the running task counts the frames. Exit: the direction of the throw.
.section .text.RunYuffieSwarmFlight, "ax", @progbits
.globl RunYuffieSwarmFlight
RunYuffieSwarmFlight:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x38
    sw $s4, 0x30($sp)
    lui $s4, %hi(effect_tasks)
    addiu $s4, $s4, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1CDC
     addu $s3, $v0, $s4
    lh $v0, 0x2($s3)
    nop
    bne $v0, $zero, .L801B19DC
     nop
    lui $s0, %hi(yuffie_throw_direction)
    addiu $s0, $s0, %lo(yuffie_throw_direction)
    addu $a0, $s0, $zero
    lui $s1, %hi(yuffie_throw_start_place)
    addiu $s1, $s1, %lo(yuffie_throw_start_place)
    lui $v0, %hi(yuffie_throw_target_place)
    lh $v0, %lo(yuffie_throw_target_place)($v0)
    lh $v1, 0x0($s1)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x0($s0)
    lui $v0, %hi(D_801D3BCE)
    lh $v0, %lo(D_801D3BCE)($v0)
    lui $a2, %hi(D_801D3BD6)
    lh $a2, %lo(D_801D3BD6)($a2)
    lui $v1, %hi(D_801D3BD0)
    lh $v1, %lo(D_801D3BD0)($v1)
    lui $a3, %hi(D_801D3BD8)
    lh $a3, %lo(D_801D3BD8)($a3)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    lui $at, %hi(D_801D3BF0)
    sw $v0, %lo(D_801D3BF0)($at)
    lui $at, %hi(D_801D3BF4)
    sw $v1, %lo(D_801D3BF4)($at)
    jal func_8003A08C
     addu $a1, $s0, $zero
    lui $a0, %hi(DrawYuffieSwarmWeapon)
    addiu $a0, $a0, %lo(DrawYuffieSwarmWeapon)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s2, $v0, $s4
    lwl $v0, 0x3($s1)
    lwr $v0, 0x0($s1)
    lwl $v1, 0x7($s1)
    lwr $v1, 0x4($s1)
    swl $v0, 0x7($s2)
    swr $v0, 0x4($s2)
    swl $v1, 0xB($s2)
    swr $v1, 0x8($s2)
    lw $v0, 0x0($s0)
    nop
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    srl $v0, $v0, 10
    sh $v0, 0xC($s2)
    lui $v0, %hi(D_801D3BF0)
    lw $v0, %lo(D_801D3BF0)($v0)
    nop
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    srl $v0, $v0, 10
    sh $v0, 0xE($s2)
    lui $a0, %hi(D_801D3BF4)
    lw $a0, %lo(D_801D3BF4)($a0)
    ori $v0, $zero, 0x2BC
    sh $zero, 0x14($s2)
    sh $v0, 0x16($s2)
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    srl $v0, $v0, 10
    sh $v0, 0x10($s2)
.L801B19DC:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, -0x7
    sltiu $v0, $v0, 0x7
    beq $v0, $zero, .L801B1C74
     nop
    lui $a0, %hi(DrawYuffieSwarmBlade)
    addiu $a0, $a0, %lo(DrawYuffieSwarmBlade)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s2, $v0, $s4
    lui $a1, %hi(yuffie_throw_target_place)
    addiu $a1, $a1, %lo(yuffie_throw_target_place)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x7($s2)
    swr $v0, 0x4($s2)
    swl $v1, 0xB($s2)
    swr $v1, 0x8($s2)
    lui $a0, %hi(yuffie_throw_target)
    lw $a0, %lo(yuffie_throw_target)($a0)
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
    lh $s1, 0x0($at)
    jal func_80042DA8
     sll $s0, $s1, 1
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B1A84
     nop
    break 7
.L801B1A84:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B1A9C
     lui $at, 0x8000
    bne $v0, $at, .L801B1A9C
     nop
    break 6
.L801B1A9C:
    mfhi $v1
    lhu $v0, 0x4($s2)
    subu $v1, $v1, $s1
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x4($s2)
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B1AC4
     nop
    break 7
.L801B1AC4:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B1ADC
     lui $at, 0x8000
    bne $v0, $at, .L801B1ADC
     nop
    break 6
.L801B1ADC:
    mfhi $v1
    lhu $v0, 0x6($s2)
    subu $v1, $v1, $s1
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x6($s2)
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B1B04
     nop
    break 7
.L801B1B04:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B1B1C
     lui $at, 0x8000
    bne $v0, $at, .L801B1B1C
     nop
    break 6
.L801B1B1C:
    mfhi $v1
    lui $s0, 0x1B4E
    ori $s0, $s0, 0x81B5
    lhu $v0, 0x8($s2)
    subu $v1, $v1, $s1
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x8($s2)
    mult $v0, $s0
    sra $a0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    lui $v1, %hi(yuffie_throw_direction)
    lw $v1, %lo(yuffie_throw_direction)($v1)
    addiu $v0, $v0, 0x12C
    mult $v0, $v1
    mflo $v1
    sra $s1, $v1, 12
    lhu $v1, 0x4($s2)
    sll $a0, $s1, 2
    sh $s1, 0xC($s2)
    subu $v1, $v1, $a0
    sh $v1, 0x4($s2)
    lui $v1, %hi(D_801D3BF0)
    lw $v1, %lo(D_801D3BF0)($v1)
    nop
    mult $v0, $v1
    mflo $v1
    sra $s1, $v1, 12
    lhu $v1, 0x6($s2)
    sll $a0, $s1, 2
    sh $s1, 0xE($s2)
    subu $v1, $v1, $a0
    sh $v1, 0x6($s2)
    lui $v1, %hi(D_801D3BF4)
    lw $v1, %lo(D_801D3BF4)($v1)
    nop
    mult $v0, $v1
    mflo $v0
    sra $s1, $v0, 12
    lhu $v0, 0x8($s2)
    sll $v1, $s1, 2
    sh $s1, 0x10($s2)
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x8($s2)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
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
    addiu $v0, $v0, 0x12C
    jal func_80042DA8
     sh $v0, 0x14($s2)
    mult $v0, $s0
    sra $a0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x190
    sh $v0, 0x16($s2)
    lhu $v1, 0x2($s3)
    ori $v0, $zero, 0x1D
    subu $v0, $v0, $v1
    sh $v0, 0x1C($s2)
.L801B1C74:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x1A
    bne $v1, $v0, .L801B1CB4
     nop
    lui $a0, %hi(yuffie_throw_target)
    lw $a0, %lo(yuffie_throw_target)($a0)
    jal ShowTargetHit
     nop
    lui $a0, %hi(yuffie_throw_target_place)
    addiu $a0, $a0, %lo(yuffie_throw_target_place)
    jal GetSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x155
.L801B1CB4:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B1CCC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B1CCC:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B1CDC:
    lw $ra, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_wpyu 801B23C8 BeginYuffieWeaponFlight
# WHAT IT DOES: First step of the throw: takes the places of thrower and target and starts the task for the way the weapon flies.
# HOW: Both places are the body parts that effects are aimed at. The turn of the thrower is kept beside its place and gives the direction it faces.
#      Nothing here uses that direction. Motion 0 goes through the target, 1 comes back, 2 comes again as seven blades, 3 throws coins. It runs once.
# Entry: nothing. Exit: the places, the direction the thrower faces.
.section .text.BeginYuffieWeaponFlight, "ax", @progbits
.globl BeginYuffieWeaponFlight
BeginYuffieWeaponFlight:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(yuffie_throw_target)
    lw $a0, %lo(yuffie_throw_target)($a0)
    addiu $sp, $sp, -0x48
    sw $s2, 0x40($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x44($sp)
    sw $s1, 0x3C($sp)
    sw $s0, 0x38($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $s2
    addiu $v0, $zero, -0x1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, 0x0($s1)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    lui $a2, %hi(yuffie_throw_target_place)
    addiu $a2, $a2, %lo(yuffie_throw_target_place)
    jal GetActorBonePosition
     nop
    lui $a0, %hi(yuffie_throw_thrower)
    lw $a0, %lo(yuffie_throw_thrower)($a0)
    nop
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
    lui $a2, %hi(yuffie_throw_start_place)
    addiu $a2, $a2, %lo(yuffie_throw_start_place)
    jal GetActorBonePosition
     nop
    addiu $a0, $sp, 0x10
    lui $a1, %hi(yuffie_throw_thrower)
    lw $a1, %lo(yuffie_throw_thrower)($a1)
    addiu $s0, $sp, 0x18
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addu $a1, $s0, $zero
    sh $zero, 0x10($sp)
    sh $zero, 0x14($sp)
    lui $at, %hi(D_801D3BDA)
    sh $v0, %lo(D_801D3BDA)($at)
    jal RotMatrix
     sh $v0, 0x12($sp)
    lui $a1, %hi(yuffie_throw_model_axis)
    addiu $a1, $a1, %lo(yuffie_throw_model_axis)
    lui $a2, %hi(yuffie_throw_facing)
    addiu $a2, $a2, %lo(yuffie_throw_facing)
    jal ApplyMatrixLV
     addu $a0, $s0, $zero
    lui $v1, %hi(yuffie_throw_motion)
    lw $v1, %lo(yuffie_throw_motion)($v1)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801B2550
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801B2524
     nop
    beq $v1, $zero, .L801B2540
     nop
    j .L801B258C
     sh $zero, 0x1C($s1)
.L801B2524:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801B2560
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L801B2570
     nop
    j .L801B258C
     sh $zero, 0x1C($s1)
.L801B2540:
    lui $a0, %hi(RunYuffieThroughFlight)
    addiu $a0, $a0, %lo(RunYuffieThroughFlight)
    j .L801B2578
     nop
.L801B2550:
    lui $a0, %hi(RunYuffieReturnFlight)
    addiu $a0, $a0, %lo(RunYuffieReturnFlight)
    j .L801B2578
     nop
.L801B2560:
    lui $a0, %hi(RunYuffieSwarmFlight)
    addiu $a0, $a0, %lo(RunYuffieSwarmFlight)
    j .L801B2578
     nop
.L801B2570:
    lui $a0, %hi(RunCoinThrow)
    addiu $a0, $a0, %lo(RunCoinThrow)
.L801B2578:
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s2
    sh $zero, 0x1C($s1)
.L801B258C:
    lw $ra, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop
