# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_knights 801B85F8 RunKnight7Circle
# WHAT IT DOES: Runs the flash of the seventh knight's magic.
# HOW: It shrinks from three times its size to a sixteenth in ten frames, and to nothing in ten more. It always faces the camera.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.RunKnight7Circle, "ax", @progbits
.globl RunKnight7Circle
RunKnight7Circle:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a0, 0x2($s0)
    nop
    slti $v0, $a0, 0xA
    beq $v0, $zero, .L801B867C
     lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    sll $v0, $a0, 12
    mult $v0, $v1
    ori $a1, $zero, 0x1FF
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 2
    jal EaseKnightsShare
     subu $a0, $a0, $v0
    addu $v1, $v0, $zero
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 8
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    j .L801B86CC
     addiu $v0, $v0, 0x3000
.L801B867C:
    addiu $a0, $a0, -0xA
    slti $v0, $a0, 0xA
    beq $v0, $zero, .L801B86C0
     ori $v1, $v1, 0x6667
    sll $v0, $a0, 12
    mult $v0, $v1
    addu $a1, $zero, $zero
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 2
    jal EaseKnightsShare
     subu $a0, $a0, $v0
    sll $v0, $v0, 8
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    j .L801B86CC
     addiu $v0, $v0, 0x100
.L801B86C0:
    addiu $v0, $zero, -0x1
    j .L801B8730
     sh $v0, 0x0($s0)
.L801B86CC:
    lui $a0, %hi(knight7_flash_place)
    addiu $a0, $a0, %lo(knight7_flash_place)
    sll $a1, $v0, 16
    sra $a1, $a1, 16
    jal SetKnightsSpriteMatrix
     addiu $a2, $zero, -0x3E8
    lui $a0, %hi(knight7_flash_request)
    addiu $a0, $a0, %lo(knight7_flash_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B8730
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B8730:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_knights 801B8744 RunKnight7Ice
# WHAT IT DOES: Runs the model that widens in the seventh knight's magic.
# HOW: Grows to 1.25 times its size within twenty frames. In the last ten it is half clear and fades to black. Its turn is moved on
#      by nothing.
# Entry: nothing; the running task holds the turn. Exit: the packet pointer moves on.
.section .text.RunKnight7Ice, "ax", @progbits
.globl RunKnight7Ice
RunKnight7Ice:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a0, 0x2($s0)
    nop
    slti $v0, $a0, 0xA
    bne $v0, $zero, .L801B87E8
     nop
    addiu $a0, $a0, -0xA
    slti $v0, $a0, 0xA
    beq $v0, $zero, .L801B87DC
     nop
    bne $a0, $zero, .L801B87B0
     lui $v0, 0x6666
    lui $v1, %hi(D_801ECB3C)
    addiu $v1, $v1, %lo(D_801ECB3C)
    lw $v0, 0x0($v1)
    nop
    ori $v0, $v0, 0x8
    sw $v0, 0x0($v1)
    lui $v0, 0x6666
.L801B87B0:
    ori $v0, $v0, 0x6667
    sll $v1, $a0, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    lui $at, %hi(D_801ECB42)
    sh $v0, %lo(D_801ECB42)($at)
    j .L801B87EC
     lui $v1, 0x6666
.L801B87DC:
    addiu $v0, $zero, -0x1
    j .L801B8910
     sh $v0, 0x0($s0)
.L801B87E8:
    lui $v1, 0x6666
.L801B87EC:
    lh $v0, 0x2($s0)
    ori $v1, $v1, 0x6667
    sll $v0, $v0, 12
    mult $v0, $v1
    ori $a1, $zero, 0x2F0
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 3
    jal EaseKnightsShare
     subu $a0, $a0, $v0
    addiu $a0, $s0, 0xC
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 10
    lui $a2, %hi(knight7_light_work)
    lw $a2, %lo(knight7_light_work)($a2)
    sra $v1, $v1, 12
    addiu $a1, $a2, 0x10
    sw $v1, 0x8($a2)
    sw $v1, 0x4($a2)
    jal RotMatrixYXZ
     sw $v1, 0x0($a2)
    lui $a1, %hi(knight7_light_work)
    lw $a1, %lo(knight7_light_work)($a1)
    nop
    addiu $a0, $a1, 0x10
    sw $zero, 0x2C($a1)
    sw $zero, 0x28($a1)
    jal ScaleMatrix
     sw $zero, 0x24($a1)
    lui $a1, %hi(knight7_light_work)
    lw $a1, %lo(knight7_light_work)($a1)
    lui $a0, %hi(knights_view)
    addiu $a0, $a0, %lo(knights_view)
    addiu $a1, $a1, 0x10
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(knight7_light_work)
    lw $a0, %lo(knight7_light_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(knight7_light_work)
    lw $a0, %lo(knight7_light_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(knight7_light_request)
    addiu $a0, $a0, %lo(knight7_light_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B8910
     nop
    lhu $a0, 0xC($s0)
    lhu $a1, 0xE($s0)
    lhu $v0, 0x2($s0)
    lhu $v1, 0x10($s0)
    addiu $v0, $v0, 0x1
    sh $a0, 0xC($s0)
    sh $a1, 0xE($s0)
    sh $v1, 0x10($s0)
    sh $v0, 0x2($s0)
.L801B8910:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_knights 801B8924 RunKnight7Attack
# WHAT IT DOES: Runs the seventh knight's magic.
# HOW: The flash starts at once, the model in frame 10, and the hit is told in frame 20.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.RunKnight7Attack, "ax", @progbits
.globl RunKnight7Attack
RunKnight7Attack:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B89E8
     addu $s0, $v0, $s1
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B8978
     nop
    lui $a0, %hi(RunKnight7Circle)
    addiu $a0, $a0, %lo(RunKnight7Circle)
    jal StartEffectTask
     nop
.L801B8978:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L801B89AC
     nop
    lui $a0, %hi(RunKnight7Ice)
    addiu $a0, $a0, %lo(RunKnight7Ice)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $v0, $v0, $s1
    sh $zero, 0x10($v0)
    sh $zero, 0xE($v0)
    sh $zero, 0xC($v0)
.L801B89AC:
    lh $s1, 0x2($s0)
    ori $v0, $zero, 0x14
    bne $s1, $v0, .L801B89D8
     nop
    jal ShowKnightDamage
     nop
    lh $v0, 0x2($s0)
    nop
    bne $v0, $s1, .L801B89D8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B89D8:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B89E8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801B8A00 RunKnight7
# WHAT IT DOES: Moves the seventh knight: it comes up along a flat circle, casts its magic, and goes away.
# HOW: For 15 frames it grows and gets its colours, for 31 it stands and bends in the second half of them, and for 25 it moves off
#      and fades. The magic starts in frame 30.
# Entry: nothing; the running task holds the knight. Exit: the knight's place, turn, size and bones.
.section .text.RunKnight7, "ax", @progbits
.globl RunKnight7
RunKnight7:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lh $v0, 0x2($s4)
    lw $s1, 0x14($s4)
    beq $v0, $zero, .L801B8A54
     addu $a0, $s1, $zero
    jal DrawKnight
     addu $a0, $s1, $zero
    j .L801B8A78
     nop
.L801B8A54:
    lui $a2, %hi(knight7_trail_a)
    addiu $a2, $a2, %lo(knight7_trail_a)
    jal StartKnightTrail
     ori $a1, $zero, 0x47
    addu $a0, $s1, $zero
    lui $a2, %hi(knight7_trail_b)
    addiu $a2, $a2, %lo(knight7_trail_b)
    jal StartKnightTrail
     ori $a1, $zero, 0x47
.L801B8A78:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B8D58
     nop
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x1E
    bne $v1, $v0, .L801B8AB8
     slti $v0, $v1, 0xF
    lui $a0, %hi(RunKnight7Attack)
    addiu $a0, $a0, %lo(RunKnight7Attack)
    jal StartEffectTask
     nop
    lh $v1, 0x2($s4)
    nop
    slti $v0, $v1, 0xF
.L801B8AB8:
    beq $v0, $zero, .L801B8B68
     nop
    bne $v1, $zero, .L801B8AE0
     addiu $a1, $zero, -0x1FF
    ori $v0, $zero, 0x1
    sh $v0, 0xBA8($s1)
    ori $v0, $zero, 0x3A98
    sh $zero, 0x24($s1)
    sh $zero, 0x26($s1)
    sh $v0, 0x28($s1)
.L801B8AE0:
    lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    ori $s2, $zero, 0x1388
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $s0, $v0, $v1
    jal EaseKnightsShare
     addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 9
    sra $s3, $v1, 12
    addu $a0, $s0, $zero
    addiu $a1, $zero, -0x1FF
    sll $v0, $a0, 10
    sra $v0, $v0, 12
    addiu $v0, $v0, -0x400
    jal EaseKnightsShare
     sh $v0, 0xA6C($s1)
    addu $v1, $v0, $zero
    sll $v0, $v1, 9
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x8
    sh $v0, 0xBA6($s1)
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
    j .L801B8C7C
     sh $v0, 0xBAA($s1)
.L801B8B68:
    addiu $v1, $v1, -0xF
    slti $v0, $v1, 0x1F
    beq $v0, $zero, .L801B8BD8
     nop
    bne $v1, $zero, .L801B8B94
     slti $v0, $v1, 0x10
    ori $v0, $zero, 0x1000
    sh $v0, 0xBA6($s1)
    sh $zero, 0xBAA($s1)
    sh $zero, 0xA6C($s1)
    slti $v0, $v1, 0x10
.L801B8B94:
    bne $v0, $zero, .L801B8BD0
     ori $s3, $zero, 0x600
    addiu $v0, $v1, -0xF
    sll $v0, $v0, 12
    bgez $v0, .L801B8BB4
     sra $s0, $v0, 4
    addiu $v0, $v0, 0xF
    sra $s0, $v0, 4
.L801B8BB4:
    srl $v0, $s0, 1
    sh $v0, 0xA6A($s1)
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    srl $v0, $v0, 4
    sh $v0, 0xA68($s1)
    ori $s3, $zero, 0x600
.L801B8BD0:
    j .L801B8C7C
     ori $s2, $zero, 0x1388
.L801B8BD8:
    addiu $v1, $v1, -0x1F
    slti $v0, $v1, 0x19
    beq $v0, $zero, .L801B8C70
     lui $v0, 0x51EB
    ori $v0, $v0, 0x851F
    sll $v1, $v1, 12
    mult $v1, $v0
    ori $a1, $zero, 0x2FF
    ori $s3, $zero, 0x600
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $s0, $v0, $v1
    jal EaseKnightsShare
     addu $a0, $s0, $zero
    addu $v1, $v0, $zero
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    sra $v0, $v0, 12
    addiu $s2, $v0, 0x1388
    addu $a0, $s0, $zero
    jal EaseKnightsShare
     addiu $a1, $zero, -0x1FF
    addu $v1, $v0, $zero
    sll $v0, $v1, 9
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x1000
    sh $v0, 0xBA6($s1)
    j .L801B8C7C
     sh $v1, 0xBAA($s1)
.L801B8C70:
    addiu $v0, $zero, -0x1
    j .L801B8D58
     sh $v0, 0x0($s4)
.L801B8C7C:
    lui $a1, %hi(knight7_work)
    lw $a1, %lo(knight7_work)($a1)
    lui $a0, %hi(knight7_circle_turn)
    addiu $a0, $a0, %lo(knight7_circle_turn)
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x18
    jal rcos
     addu $a0, $s3, $zero
    mult $v0, $s2
    addu $a0, $s3, $zero
    lui $v1, %hi(knight7_work)
    lw $v1, %lo(knight7_work)($v1)
    mflo $v0
    sra $v0, $v0, 12
    jal rsin
     sh $v0, 0x0($v1)
    mult $v0, $s2
    lui $v1, %hi(knight7_work)
    lw $v1, %lo(knight7_work)($v1)
    ori $v0, $zero, 0x1000
    addiu $a0, $v1, 0x18
    addiu $a1, $v1, 0x8
    sw $v0, 0x10($v1)
    sw $v0, 0x8($v1)
    ori $v0, $zero, 0x800
    sh $zero, 0x4($v1)
    sw $v0, 0xC($v1)
    mflo $v0
    sra $v0, $v0, 12
    jal ScaleMatrix
     sh $v0, 0x2($v1)
    lui $a1, %hi(knight7_work)
    lw $a1, %lo(knight7_work)($a1)
    nop
    addiu $a0, $a1, 0x18
    jal ApplyMatrixSV
     addu $a2, $a1, $zero
    lui $v1, %hi(knight7_work)
    lw $v1, %lo(knight7_work)($v1)
    nop
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x2C($s1)
    lhu $v0, 0x2($v1)
    nop
    sh $v0, 0x2E($s1)
    lhu $v0, 0x4($v1)
    addu $a0, $s1, $zero
    addiu $v0, $v0, 0x3A98
    jal AdvanceKnight
     sh $v0, 0x30($a0)
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B8D58:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
