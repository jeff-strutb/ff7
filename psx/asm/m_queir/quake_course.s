# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_queir 801B2144 DrawQuake2GroundFlash
# WHAT IT DOES: Lights up a square of the ground.
# HOW: One half clear textured face that lies flat, 5120 wide. It has its full size for two frames, half of it in the next, and none in the last.
# Entry: nothing; the running task holds the middle. Exit: the packet pointer moves on.
.section .text.DrawQuake2GroundFlash, "ax", @progbits
.globl DrawQuake2GroundFlash
DrawQuake2GroundFlash:
    addiu $sp, $sp, -0x98
    addiu $a0, $sp, 0x28
    sw $s0, 0x88($sp)
    addiu $s0, $sp, 0x30
    addu $a1, $s0, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x90($sp)
    sw $s1, 0x8C($sp)
    sh $zero, 0x28($sp)
    sh $zero, 0x2A($sp)
    sh $zero, 0x2C($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s1, $v1, $v0
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x44($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x48($sp)
    lh $v0, 0x8($s1)
    nop
    sw $v0, 0x4C($sp)
    lh $v0, 0x2($s1)
    nop
    blez $v0, .L801B21C8
     ori $v1, $zero, 0x1000
    addiu $v0, $v0, -0x1
    sll $v0, $v0, 11
    subu $v1, $v1, $v0
.L801B21C8:
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x50
    sw $v1, 0x50($sp)
    sw $v1, 0x54($sp)
    jal ScaleMatrix
     sw $v1, 0x58($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $sp, 0x60
    addiu $a1, $sp, 0x68
    addiu $a2, $sp, 0x70
    addiu $v1, $zero, -0xA00
    ori $v0, $zero, 0xA00
    sh $v0, 0x64($sp)
    sh $v0, 0x68($sp)
    sh $v0, 0x6C($sp)
    sh $v0, 0x78($sp)
    addiu $v0, $sp, 0x80
    sh $v1, 0x60($sp)
    sh $zero, 0x62($sp)
    sh $zero, 0x6A($sp)
    sh $v1, 0x70($sp)
    sh $zero, 0x72($sp)
    sh $v1, 0x74($sp)
    sh $zero, 0x7A($sp)
    sh $v1, 0x7C($sp)
    sw $v0, 0x20($sp)
    addiu $v0, $sp, 0x84
    lui $s0, %hi(quake2_packet)
    lw $s0, %lo(quake2_packet)($s0)
    addiu $a3, $sp, 0x78
    sw $v0, 0x24($sp)
    addiu $v0, $s0, 0x8
    sw $v0, 0x10($sp)
    addiu $v0, $s0, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s0, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s0, 0x20
    jal RotAverage4
     sw $v0, 0x1C($sp)
    lui $a0, 0x2E80
    ori $a0, $a0, 0x8080
    lui $a2, 0xFF
    ori $a2, $a2, 0xFFFF
    ori $v1, $zero, 0x9
    sb $v1, 0x3($s0)
    ori $v1, $zero, 0x2C
    sb $v1, 0x7($s0)
    ori $v1, $zero, 0x2D
    sh $v1, 0x16($s0)
    ori $v1, $zero, 0x7888
    sh $v1, 0xE($s0)
    ori $v1, $zero, 0x8000
    sh $v1, 0xC($s0)
    ori $v1, $zero, 0x8080
    sh $v1, 0x14($s0)
    ori $v1, $zero, 0xFF00
    sh $v1, 0x1C($s0)
    ori $v1, $zero, 0xFF80
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    lui $a1, 0xFF00
    sw $a0, 0x4($s0)
    sh $v1, 0x24($s0)
    lui $v1, %hi(battle_frame)
    lw $v1, %lo(battle_frame)($v1)
    lw $a0, 0x0($s0)
    addu $v0, $v0, $v1
    lw $v1, 0x70($v0)
    and $a0, $a0, $a1
    and $v1, $v1, $a2
    or $a0, $a0, $v1
    sw $a0, 0x0($s0)
    lw $v1, 0x70($v0)
    and $a2, $s0, $a2
    and $v1, $v1, $a1
    or $v1, $v1, $a2
    sw $v1, 0x70($v0)
    lh $v0, 0x2($s1)
    addiu $s0, $s0, 0x28
    lui $at, %hi(quake2_packet)
    sw $s0, %lo(quake2_packet)($at)
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L801B2340
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B2340:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2364
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B2364:
    lw $ra, 0x90($sp)
    lw $s1, 0x8C($sp)
    lw $s0, 0x88($sp)
    addiu $sp, $sp, 0x98
    jr $ra
     nop

# @routine m_queir 801B237C DrawQuake2LightRing
# WHAT IT DOES: Draws one ring of light that grows out of the ground and turns.
# HOW: A half clear model whose height grows up to its full size. From fadeFrame on it gets darker, and eight frames later it ends. It turns by 32
#      a frame.
# Entry: nothing; the running task holds place, turns, radius, height, growth and fadeFrame. Exit: the packet pointer moves on.
.section .text.DrawQuake2LightRing, "ax", @progbits
.globl DrawQuake2LightRing
DrawQuake2LightRing:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0xE($s1)
    lhu $v1, 0x10($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    addu $v0, $v0, $v1
    jal RotMatrix
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    lui $a0, 0x68DB
    sw $v0, 0x34($sp)
    lh $v1, 0x12($s1)
    ori $a0, $a0, 0x8BAD
    sll $v1, $v1, 12
    mult $v1, $a0
    addiu $a1, $sp, 0x38
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 10
    subu $v1, $v0, $v1
    sw $v1, 0x38($sp)
    lh $v0, 0x16($s1)
    addu $a0, $s0, $zero
    sw $v1, 0x40($sp)
    jal ScaleMatrix
     sw $v0, 0x3C($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v1, %hi(quake2_first_ring_model)
    addiu $v1, $v1, %lo(quake2_first_ring_model)
    lh $v0, 0x14($s1)
    nop
    beq $v0, $zero, .L801B2470
     lui $a0, %hi(D_1F800000)
    lui $v1, %hi(quake2_second_ring_model)
    addiu $v1, $v1, %lo(quake2_second_ring_model)
.L801B2470:
    ori $v0, $zero, 0x8
    ori $a2, $zero, 0x80
    sw $v1, %lo(D_1F800000)($a0)
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $a2, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $a1, 0x2($s1)
    lh $v1, 0xC($s1)
    nop
    slt $v0, $v1, $a1
    beq $v0, $zero, .L801B24E0
     subu $v0, $a1, $v1
    sll $v1, $v0, 4
    slti $v0, $v1, 0x81
    bne $v0, $zero, .L801B24D8
     subu $v0, $a2, $v1
    ori $v1, $zero, 0x80
    subu $v0, $a2, $v1
.L801B24D8:
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B24E0:
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(quake2_packet)
    lw $a3, %lo(quake2_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $at, %hi(quake2_packet)
    sw $v0, %lo(quake2_packet)($at)
    lh $v0, 0xC($s1)
    lh $v1, 0x2($s1)
    addiu $v0, $v0, 0x8
    slt $v1, $v1, $v0
    bne $v1, $zero, .L801B2520
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B2520:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2578
     nop
    lhu $v0, 0xE($s1)
    lhu $v1, 0x16($s1)
    lhu $a0, 0x18($s1)
    addiu $v0, $v0, -0x20
    addu $v1, $v1, $a0
    sh $v1, 0x16($s1)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x1001
    bne $v1, $zero, .L801B2568
     sh $v0, 0xE($s1)
    ori $v0, $zero, 0x1000
    sh $v0, 0x16($s1)
.L801B2568:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B2578:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_queir 801B2590 RunQuake2OnMany
# WHAT IT DOES: Starts the parts of the spell on several targets, each at its frame.
# HOW: Two wide rings of light and two narrower ones inside them, three flashes of the ground beside the middle, and then the ground that breaks.
#      The task ends when that has started.
# Entry: nothing; the running task holds the middle of the targets and the radius. Exit: nothing.
.section .text.RunQuake2OnMany, "ax", @progbits
.globl RunQuake2OnMany
RunQuake2OnMany:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    bne $v0, $zero, .L801B29F0
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0xC($s0)
    nop
    sltiu $v0, $v1, 0x8
    beq $v0, $zero, .L801B29D8
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0000)
    addiu $at, $at, %lo(D_801B0000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B25F0:
    lh $v0, 0x2($s0)
    nop
    blez $v0, .L801B29E0
     nop
    lhu $v0, 0xC($s0)
    lui $a0, %hi(DrawQuake2LightRing)
    addiu $a0, $a0, %lo(DrawQuake2LightRing)
    addiu $v0, $v0, 0x1
    jal StartEffectTask
     sh $v0, 0xC($s0)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $a2, $v0, $v1
    ori $v0, $zero, 0x17
    sh $v0, 0xC($a2)
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    ori $v0, $zero, 0x100
    sh $zero, 0xE($a2)
    sh $v0, 0x10($a2)
    lh $v1, 0x12($s0)
    j .L801B26E0
     ori $v0, $zero, 0xBA
.L801B2668:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x5
    bne $v0, $zero, .L801B29E0
     nop
    lhu $v0, 0xC($s0)
    lui $a0, %hi(DrawQuake2LightRing)
    addiu $a0, $a0, %lo(DrawQuake2LightRing)
    addiu $v0, $v0, 0x1
    jal StartEffectTask
     sh $v0, 0xC($s0)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $a2, $v0, $v1
    ori $v0, $zero, 0x19
    sh $v0, 0xC($a2)
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    ori $v0, $zero, 0x900
    sh $zero, 0xE($a2)
    sh $v0, 0x10($a2)
    lh $v1, 0x12($s0)
    ori $v0, $zero, 0xC3
.L801B26E0:
    sh $v0, 0x18($a2)
    ori $v0, $zero, 0x1
    sh $zero, 0x14($a2)
    sh $zero, 0x16($a2)
    sh $v0, 0x1A($a2)
    sll $v1, $v1, 1
    j .L801B29E0
     sh $v1, 0x12($a2)
.L801B2700:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B29E0
     nop
    lhu $v0, 0xC($s0)
    lui $a0, %hi(DrawQuake2LightRing)
    addiu $a0, $a0, %lo(DrawQuake2LightRing)
    addiu $v0, $v0, 0x1
    jal StartEffectTask
     sh $v0, 0xC($s0)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $a2, $v0, $v1
    ori $v0, $zero, 0x1A
    sh $v0, 0xC($a2)
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    ori $v0, $zero, 0x100
    sh $zero, 0xE($a2)
    sh $v0, 0x10($a2)
    lhu $v1, 0x12($s0)
    j .L801B27F4
     ori $v0, $zero, 0x111
.L801B277C:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0xE
    bne $v0, $zero, .L801B29E0
     nop
    lhu $v0, 0xC($s0)
    lui $a0, %hi(DrawQuake2LightRing)
    addiu $a0, $a0, %lo(DrawQuake2LightRing)
    addiu $v0, $v0, 0x1
    jal StartEffectTask
     sh $v0, 0xC($s0)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $a2, $v0, $v1
    ori $v0, $zero, 0x1B
    sh $v0, 0xC($a2)
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    ori $v0, $zero, 0x900
    sh $zero, 0xE($a2)
    sh $v0, 0x10($a2)
    lhu $v1, 0x12($s0)
    ori $v0, $zero, 0x13B
.L801B27F4:
    sh $v0, 0x18($a2)
    ori $v0, $zero, 0x1
    sh $zero, 0x14($a2)
    sh $zero, 0x16($a2)
    sh $v0, 0x1A($a2)
    j .L801B29E0
     sh $v1, 0x12($a2)
.L801B2810:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x14
    bne $v0, $zero, .L801B29E0
     nop
    lhu $v0, 0xC($s0)
    lui $a0, %hi(DrawQuake2GroundFlash)
    addiu $a0, $a0, %lo(DrawQuake2GroundFlash)
    addiu $v0, $v0, 0x1
    jal StartEffectTask
     sh $v0, 0xC($s0)
    sll $v0, $v0, 5
    lui $a0, %hi(effect_tasks)
    addiu $a0, $a0, %lo(effect_tasks)
    lhu $v1, 0x4($s0)
    lhu $a1, 0x12($s0)
    addu $a2, $v0, $a0
    sh $zero, 0x6($a2)
    addu $v1, $v1, $a1
    sh $v1, 0x4($a2)
    lhu $v1, 0x8($s0)
    lhu $v0, 0x12($s0)
    nop
    addu $v1, $v1, $v0
    sll $v0, $v0, 16
    j .L801B2958
     sra $v0, $v0, 18
.L801B287C:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x1A
    bne $v0, $zero, .L801B29E0
     nop
    lhu $v0, 0xC($s0)
    lui $a0, %hi(DrawQuake2GroundFlash)
    addiu $a0, $a0, %lo(DrawQuake2GroundFlash)
    addiu $v0, $v0, 0x1
    jal StartEffectTask
     sh $v0, 0xC($s0)
    sll $v0, $v0, 5
    lui $a1, %hi(effect_tasks)
    addiu $a1, $a1, %lo(effect_tasks)
    lhu $a0, 0x4($s0)
    lhu $v1, 0x12($s0)
    addu $a2, $v0, $a1
    sh $zero, 0x6($a2)
    subu $a0, $a0, $v1
    sll $v1, $v1, 16
    sra $v1, $v1, 18
    subu $a0, $a0, $v1
    sh $a0, 0x4($a2)
    lhu $v1, 0x8($s0)
    lhu $v0, 0x12($s0)
    j .L801B2950
     addu $v1, $v1, $v0
.L801B28E8:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B29E0
     nop
    lhu $v0, 0xC($s0)
    lui $a0, %hi(DrawQuake2GroundFlash)
    addiu $a0, $a0, %lo(DrawQuake2GroundFlash)
    addiu $v0, $v0, 0x1
    jal StartEffectTask
     sh $v0, 0xC($s0)
    sll $v0, $v0, 5
    lui $a1, %hi(effect_tasks)
    addiu $a1, $a1, %lo(effect_tasks)
    lhu $v1, 0x12($s0)
    lhu $a0, 0x4($s0)
    addu $a2, $v0, $a1
    sh $zero, 0x6($a2)
    sll $v1, $v1, 16
    sra $v1, $v1, 17
    addu $a0, $a0, $v1
    sh $a0, 0x4($a2)
    lhu $v1, 0x8($s0)
    lhu $v0, 0x12($s0)
    nop
    subu $v1, $v1, $v0
.L801B2950:
    sll $v0, $v0, 16
    sra $v0, $v0, 19
.L801B2958:
    subu $v1, $v1, $v0
    j .L801B29E0
     sh $v1, 0x8($a2)
.L801B2964:
    lhu $v0, 0xC($s0)
    lui $a0, %hi(DrawQuake2BreakingGround)
    addiu $a0, $a0, %lo(DrawQuake2BreakingGround)
    addiu $v0, $v0, 0x1
    jal StartEffectTask
     sh $v0, 0xC($s0)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $a2, $v0, $v1
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lui $v0, 0x2AAA
    sh $zero, 0x12($a2)
    lh $v1, 0x12($s0)
    ori $v0, $v0, 0xAAAB
    addiu $v1, $v1, 0x380
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0x14($a2)
.L801B29D8:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B29E0:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B29F0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table m_queir 801B0000 D_801B0000
.section .rodata.D_801B0000, "a", @progbits
.globl D_801B0000
D_801B0000:
    .word .L801B25F0
    .word .L801B2668
    .word .L801B2700
    .word .L801B277C
    .word .L801B2810
    .word .L801B287C
    .word .L801B28E8
    .word .L801B2964

# @routine m_queir 801B2A04 RunQuake2OnOne
# WHAT IT DOES: Starts the parts of the spell on a single target, each at its frame.
# HOW: Two rings of light, then the ground that rises and sinks. There are no flashes.
# Entry: nothing; the running task holds the target's place and the radius. Exit: nothing.
.section .text.RunQuake2OnOne, "ax", @progbits
.globl RunQuake2OnOne
RunQuake2OnOne:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    bne $v0, $zero, .L801B2BF0
     sw $s0, 0x18($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $s1
    lh $v1, 0xC($s0)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801B2AE0
     addu $a0, $v1, $zero
    slti $v0, $v1, 0x2
    beq $v0, $zero, .L801B2A64
     nop
    beq $v1, $zero, .L801B2A78
     addiu $v0, $zero, -0x1
    j .L801B2BDC
     nop
.L801B2A64:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801B2B60
     addiu $v0, $zero, -0x1
    j .L801B2BDC
     nop
.L801B2A78:
    lh $v0, 0x2($s0)
    nop
    blez $v0, .L801B2BE0
     addiu $v0, $a0, 0x1
    lui $a0, %hi(DrawQuake2LightRing)
    addiu $a0, $a0, %lo(DrawQuake2LightRing)
    jal StartEffectTask
     sh $v0, 0xC($s0)
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    ori $v0, $zero, 0x17
    sh $v0, 0xC($a2)
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    ori $v0, $zero, 0x100
    sh $zero, 0xE($a2)
    sh $v0, 0x10($a2)
    lhu $v1, 0x12($s0)
    j .L801B2B48
     ori $v0, $zero, 0xBA
.L801B2AE0:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x5
    bne $v0, $zero, .L801B2BE0
     addiu $v0, $a0, 0x1
    lui $a0, %hi(DrawQuake2LightRing)
    addiu $a0, $a0, %lo(DrawQuake2LightRing)
    jal StartEffectTask
     sh $v0, 0xC($s0)
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    ori $v0, $zero, 0x1A
    sh $v0, 0xC($a2)
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    ori $v0, $zero, 0x900
    sh $zero, 0xE($a2)
    sh $v0, 0x10($a2)
    lhu $v1, 0x12($s0)
    ori $v0, $zero, 0xC3
.L801B2B48:
    sh $zero, 0x14($a2)
    sh $zero, 0x16($a2)
    sh $v0, 0x18($a2)
    sh $zero, 0x1A($a2)
    j .L801B2BE0
     sh $v1, 0x12($a2)
.L801B2B60:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x12
    bne $v0, $zero, .L801B2BE0
     addiu $v0, $a0, 0x1
    lui $a0, %hi(DrawQuake2RisingGround)
    addiu $a0, $a0, %lo(DrawQuake2RisingGround)
    jal StartEffectTask
     sh $v0, 0xC($s0)
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lui $a0, 0x2AAA
    sh $zero, 0x12($a2)
    lhu $v1, 0x12($s0)
    ori $a0, $a0, 0xAAAB
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $a0
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    j .L801B2BE0
     sh $v0, 0x14($a2)
.L801B2BDC:
    sh $v0, 0x0($s0)
.L801B2BE0:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B2BF0:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_queir 801B2C08 SetUpQuake2
# WHAT IT DOES: Sets the spell up for its targets.
# HOW: Counts them. A single one gets the ground that only rises, at its feet, with a radius from the size of its body, at most 1900. Several get
#      the ground that breaks, in their middle; its pieces are made here. It runs once.
# Entry: nothing; the targets are in the spell's global. Exit: nothing.
.section .text.SetUpQuake2, "ax", @progbits
.globl SetUpQuake2
SetUpQuake2:
    addiu $sp, $sp, -0x20
    addu $v1, $zero, $zero
    addu $a0, $zero, $zero
    lui $a2, %hi(quake2_targets)
    lw $a2, %lo(quake2_targets)($a2)
    ori $a1, $zero, 0x1
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sllv $v0, $a1, $v1
.L801B2C34:
    and $v0, $v0, $a2
    beq $v0, $zero, .L801B2C50
     nop
    addiu $a0, $a0, 0x1
    bne $a0, $a1, .L801B2C50
     nop
    addu $s2, $v1, $zero
.L801B2C50:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B2C34
     sllv $v0, $a1, $v1
    addiu $v1, $zero, -0x1
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v0, $zero, 0x1
    bne $a0, $v0, .L801B2D40
     nop
    lui $a0, %hi(RunQuake2OnOne)
    addiu $a0, $a0, %lo(RunQuake2OnOne)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    addu $a0, $s2, $zero
    sll $v0, $s2, 1
    addu $v0, $v0, $a0
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $a0
    sll $s0, $s0, 2
    sh $zero, 0xC($s1)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    sh $zero, 0x6($s1)
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0xE0
    sh $v0, 0x12($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x76D
    bne $v0, $zero, .L801B2D20
     ori $v0, $zero, 0x76C
    sh $v0, 0x12($s1)
.L801B2D20:
    lui $a0, %hi(quake2_targets)
    lw $a0, %lo(quake2_targets)($a0)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    j .L801B2DA8
     ori $a2, $zero, 0x40
.L801B2D40:
    lui $a0, %hi(RunQuake2OnMany)
    addiu $a0, $a0, %lo(RunQuake2OnMany)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    lui $a0, %hi(quake2_targets)
    lw $a0, %lo(quake2_targets)($a0)
    addiu $a1, $s1, 0x4
    jal GetTargetsCentre
     sh $zero, 0xC($s1)
    ori $v0, $zero, 0x460
    sh $v0, 0x12($s1)
    lui $v0, %hi(quake2_ground_model)
    addiu $v0, $v0, %lo(quake2_ground_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    jal PrepareQuake2Pieces
     lui $a0, 0x1F80
    lui $a0, %hi(quake2_targets)
    lw $a0, %lo(quake2_targets)($a0)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    ori $a2, $zero, 0xD4
.L801B2DA8:
    jal PlayEffectSound
     nop
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
