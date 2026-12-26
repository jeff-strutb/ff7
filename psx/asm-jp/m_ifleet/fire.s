# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_ifleet 801B133C RunIfritSpark
# WHAT IT DOES: Draws one spark of the fire he rushes in with, and moves it on.
# HOW: It is a tile of two by two dots with a new green in every picture. Each frame it keeps seven eighths of its speed. It ends when its frames
#      are used up or when it leaves the picture.
# Entry: nothing; the running task is the spark. Exit: the packet pointer moves on.
.section .text.RunIfritSpark, "ax", @progbits
.globl RunIfritSpark
RunIfritSpark:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addu $a0, $s0, $zero
    sw $s2, 0x20($sp)
    lui $s2, %hi(battle_packet_pointer)
    lw $s2, %lo(battle_packet_pointer)($s2)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s1, 0x1C($sp)
    sll $v0, $v0, 5
    jal SetRotMatrix
     addu $s1, $v0, $v1
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    addiu $a1, $s2, 0x8
    addiu $a2, $sp, 0x10
    jal RotTransPers
     addiu $a3, $sp, 0x14
    lhu $v1, 0x8($s2)
    nop
    sltiu $v1, $v1, 0x140
    beq $v1, $zero, .L801B14C4
     addu $s0, $v0, $zero
    lhu $v0, 0xA($s2)
    nop
    sltiu $v0, $v0, 0xA6
    beq $v0, $zero, .L801B14C4
     lui $v1, 0x6
    lw $v0, 0x14($sp)
    nop
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B142C
     nop
    jal SetTile
     addu $a0, $s2, $zero
    ori $v0, $zero, 0xFF
    jal func_80042BE0
     sb $v0, 0x4($s2)
    addu $a1, $s2, $zero
    sb $v0, 0x5($s2)
    ori $v0, $zero, 0x2
    sra $a0, $s0, 2
    sll $a0, $a0, 2
    sb $zero, 0x6($s2)
    sh $v0, 0xC($s2)
    sh $v0, 0xE($s2)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s2, 0x10
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B142C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B14CC
     nop
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0xE($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s1)
    lhu $v0, 0x8($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s1)
    lhu $v1, 0x10($s1)
    lh $a0, 0xC($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s1)
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    lh $v1, 0xE($s1)
    sra $v0, $v0, 3
    sh $v0, 0xC($s1)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    lh $v1, 0x10($s1)
    sra $v0, $v0, 3
    sh $v0, 0xE($s1)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    lhu $v1, 0x2($s1)
    sra $v0, $v0, 3
    sh $v0, 0x10($s1)
    addiu $v1, $v1, -0x1
    sh $v1, 0x2($s1)
    sll $v1, $v1, 16
    bne $v1, $zero, .L801B14CC
     nop
.L801B14C4:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B14CC:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_ifleet 801B14E8 RunIfritOpeningFlame
# WHAT IT DOES: Draws the flame that opens the summon.
# HOW: The model grows for 10 frames and stays for 30 more. Its points go from one shape to the next in four frames each, through nine shapes. A
#      second model without depth is drawn behind everything.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.RunIfritOpeningFlame, "ax", @progbits
.globl RunIfritOpeningFlame
RunIfritOpeningFlame:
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
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B1548
     lui $s0, 0x1F80
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    j .L801B1564
     subu $v0, $v0, $v1
.L801B1548:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0x1E
    bne $v0, $zero, .L801B1564
     ori $v0, $zero, 0x1000
    addiu $v0, $zero, -0x1
    j .L801B1780
     sh $v0, 0x0($s1)
.L801B1564:
    lui $at, %hi(D_801F00F8)
    sh $v0, %lo(D_801F00F8)($at)
    lui $at, %hi(D_801F00F0)
    sh $v0, %lo(D_801F00F0)($at)
    lui $at, %hi(ifrit_opening_flame_size)
    sh $v0, %lo(ifrit_opening_flame_size)($at)
    lui $a0, %hi(ifrit_summon_matrix)
    addiu $a0, $a0, %lo(ifrit_summon_matrix)
    lui $a1, %hi(ifrit_opening_flame_size)
    addiu $a1, $a1, %lo(ifrit_opening_flame_size)
    jal CompMatrix
     addu $a2, $s0, $zero
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(ifrit_opening_flame_request)
    addiu $a0, $a0, %lo(ifrit_opening_flame_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $a0, %hi(ifrit_backdrop_request)
    addiu $a0, $a0, %lo(ifrit_backdrop_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $v0, $zero
    lui $at, %hi(battle_packet_pointer)
    sw $a3, %lo(battle_packet_pointer)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x406C
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    ori $a1, $zero, 0x40
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal ChangeTexturePage
     addiu $a0, $a0, 0x406C
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1780
     nop
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x24
    beq $v0, $zero, .L801B1770
     andi $v0, $v1, 0x3
    bne $v0, $zero, .L801B1710
     addu $v0, $v1, $zero
    bgez $v0, .L801B165C
     addu $t1, $zero, $zero
    addiu $v0, $v0, 0x3
.L801B165C:
    lui $a2, %hi(D_801D4290)
    addiu $a2, $a2, %lo(D_801D4290)
    addiu $a3, $a2, 0x4
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    lui $at, %hi(ifrit_flame_shapes)
    addu $at, $at, $v0
    lw $t0, %lo(ifrit_flame_shapes)($at)
    lui $a0, %hi(ifrit_flame_steps)
    lw $a0, %lo(ifrit_flame_steps)($a0)
    addiu $a1, $t0, 0x4
.L801B1688:
    lh $v1, 0x0($t0)
    lh $v0, 0x0($a2)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B16A4
     nop
    addiu $v0, $v0, 0x3
.L801B16A4:
    sra $v0, $v0, 2
    sh $v0, 0x0($a0)
    lh $v1, -0x2($a1)
    lh $v0, -0x2($a3)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B16C8
     nop
    addiu $v0, $v0, 0x3
.L801B16C8:
    sra $v0, $v0, 2
    sh $v0, 0x2($a0)
    lh $v1, 0x0($a1)
    lh $v0, 0x0($a3)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B16EC
     addiu $a1, $a1, 0x8
    addiu $v0, $v0, 0x3
.L801B16EC:
    sra $v0, $v0, 2
    sh $v0, 0x4($a0)
    addiu $t0, $t0, 0x8
    addiu $a3, $a3, 0x8
    addiu $a2, $a2, 0x8
    addiu $t1, $t1, 0x1
    slti $v0, $t1, 0xCA
    bne $v0, $zero, .L801B1688
     addiu $a0, $a0, 0x8
.L801B1710:
    lui $a2, %hi(D_801D4290)
    addiu $a2, $a2, %lo(D_801D4290)
    addu $t1, $zero, $zero
    lui $a1, %hi(ifrit_flame_steps)
    lw $a1, %lo(ifrit_flame_steps)($a1)
    addiu $a0, $a2, 0x4
.L801B1728:
    lhu $v0, 0x0($a2)
    lhu $v1, 0x0($a1)
    addiu $t1, $t1, 0x1
    addu $v0, $v0, $v1
    sh $v0, 0x0($a2)
    lhu $v0, -0x2($a0)
    lhu $v1, 0x2($a1)
    addiu $a2, $a2, 0x8
    addu $v0, $v0, $v1
    sh $v0, -0x2($a0)
    lhu $v0, 0x0($a0)
    lhu $v1, 0x4($a1)
    addiu $a1, $a1, 0x8
    addu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    slti $v0, $t1, 0xCA
    bne $v0, $zero, .L801B1728
     addiu $a0, $a0, 0x8
.L801B1770:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B1780:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_ifleet 801B1798 RunIfritFireColumn
# WHAT IT DOES: Draws the column of fire Ifrit appears in.
# HOW: It gets wider and rises for 10 frames, then goes to black in five.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.RunIfritFireColumn, "ax", @progbits
.globl RunIfritFireColumn
RunIfritFireColumn:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a2, 0x2($s0)
    nop
    slti $v0, $a2, 0xA
    beq $v0, $zero, .L801B1840
     lui $s1, 0x1F80
    lui $a1, 0x6666
    ori $a1, $a1, 0x6667
    sll $a0, $a2, 11
    mult $a0, $a1
    sll $v1, $a2, 1
    mfhi $v0
    addu $v1, $v1, $a2
    sll $v1, $v1, 12
    mult $v1, $a1
    sra $a0, $a0, 31
    lui $at, %hi(D_801F0136)
    sh $zero, %lo(D_801F0136)($at)
    sra $v0, $v0, 2
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x2000
    sra $v1, $v1, 31
    lui $at, %hi(D_801F014C)
    sh $v0, %lo(D_801F014C)($at)
    lui $at, %hi(ifrit_column_matrix)
    sh $v0, %lo(ifrit_column_matrix)($at)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    lui $at, %hi(D_801F0144)
    sh $v0, %lo(D_801F0144)($at)
    j .L801B18A8
     nop
.L801B1840:
    addiu $a2, $a2, -0xA
    slti $v0, $a2, 0x5
    beq $v0, $zero, .L801B189C
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $a2, 12
    mult $v1, $v0
    ori $v0, $zero, 0x2800
    lui $at, %hi(D_801F014C)
    sh $v0, %lo(D_801F014C)($at)
    lui $at, %hi(ifrit_column_matrix)
    sh $v0, %lo(ifrit_column_matrix)($at)
    ori $v0, $zero, 0x3000
    sra $v1, $v1, 31
    lui $at, %hi(D_801F0144)
    sh $v0, %lo(D_801F0144)($at)
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    lui $at, %hi(D_801F0136)
    sh $v0, %lo(D_801F0136)($at)
    j .L801B18A8
     nop
.L801B189C:
    addiu $v0, $zero, -0x1
    j .L801B1940
     sh $v0, 0x0($s0)
.L801B18A8:
    lui $a0, %hi(ifrit_summon_matrix)
    addiu $a0, $a0, %lo(ifrit_summon_matrix)
    lui $a1, %hi(ifrit_column_matrix)
    addiu $a1, $a1, %lo(ifrit_column_matrix)
    jal CompMatrix
     addu $a2, $s1, $zero
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s1, $zero
    jal CompMatrix
     addu $a2, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(ifrit_column_request)
    addiu $a0, $a0, %lo(ifrit_column_request)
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
    bne $v1, $zero, .L801B1940
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B1940:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_ifleet 801B1958 RunIfritTurningFlames
# WHAT IT DOES: Draws the flames that turn round Ifrit when he has appeared.
# HOW: One model is drawn in two sizes with one turn. It rises for 30 frames, then for 50 it gets larger and goes to black.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.RunIfritTurningFlames, "ax", @progbits
.globl RunIfritTurningFlames
RunIfritTurningFlames:
    addiu $sp, $sp, -0x38
    sw $s1, 0x14($sp)
    lui $s1, 0x1F80
    ori $s1, $s1, 0x20
    sw $s7, 0x2C($sp)
    lui $s7, 0x1F80
    ori $s7, $s7, 0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x30($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s5, $v0, $v1
    lh $a1, 0x2($s5)
    nop
    slti $v0, $a1, 0x1E
    beq $v0, $zero, .L801B1A34
     lui $s4, %hi(D_1F80001C)
    lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 4
    subu $v1, $zero, $v1
    mult $v1, $v0
    ori $v0, $zero, 0x1A00
    lui $at, %hi(D_1F800028)
    sw $v0, %lo(D_1F800028)($at)
    lui $at, %hi(D_1F800024)
    sw $v0, %lo(D_1F800024)($at)
    sw $v0, 0x0($s1)
    ori $v0, $zero, 0x1C00
    lui $at, %hi(D_1F800038)
    sw $v0, %lo(D_1F800038)($at)
    lui $at, %hi(D_1F800034)
    sw $v0, %lo(D_1F800034)($at)
    sw $v0, 0x0($s7)
    lui $at, %hi(D_801F0166)
    sh $zero, %lo(D_801F0166)($at)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    j .L801B1B1C
     addiu $s6, $v0, -0x4B0
.L801B1A34:
    addiu $a1, $a1, -0x1E
    slti $v0, $a1, 0x32
    beq $v0, $zero, .L801B1B10
     lui $a0, 0x51EB
    ori $a0, $a0, 0x851F
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 12
    mult $v0, $a0
    sll $a1, $a1, 12
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 4
    subu $v1, $v1, $v0
    addiu $v1, $v1, 0x1000
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    mult $a1, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 9
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800024)
    sw $v0, %lo(D_1F800024)($at)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 10
    sra $v0, $v0, 12
    sra $a1, $a1, 31
    sw $v0, 0x0($s7)
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $a1
    addiu $v1, $a0, 0x1000
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 9
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800028)
    sw $v0, %lo(D_1F800028)($at)
    sw $v0, 0x0($s1)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 10
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800038)
    sw $v0, %lo(D_1F800038)($at)
    lui $at, %hi(D_1F800034)
    sw $v0, %lo(D_1F800034)($at)
    lui $at, %hi(D_801F0166)
    sh $a0, %lo(D_801F0166)($at)
    j .L801B1B1C
     addiu $s6, $zero, -0xC80
.L801B1B10:
    addiu $v0, $zero, -0x1
    j .L801B1C58
     sh $v0, 0x0($s5)
.L801B1B1C:
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $s0, %hi(D_801F016E)
    addiu $s0, $s0, %lo(D_801F016E)
    addiu $s2, $s0, -0x2
    addu $a0, $s2, $zero
    lh $v0, 0x2($s5)
    addu $a1, $s4, $zero
    sll $v0, $v0, 6
    jal RotMatrixYXZ
     sh $v0, 0x0($s0)
    addu $a0, $s4, $zero
    jal ScaleMatrixL
     addu $a1, $s1, $zero
    lui $s3, %hi(ifrit_summon_view_matrix)
    addiu $s3, $s3, %lo(ifrit_summon_view_matrix)
    addu $a0, $s3, $zero
    addu $a1, $s4, $zero
    addu $a2, $s4, $zero
    sw $zero, %lo(D_1F800014)($s4)
    sw $s6, %lo(D_1F800018)($s4)
    jal CompMatrix
     sw $zero, %lo(D_1F80001C)($s4)
    jal SetRotMatrix
     addu $a0, $s4, $zero
    jal SetTransMatrix
     addu $a0, $s4, $zero
    lui $s1, %hi(ifrit_turning_flames_request)
    addiu $s1, $s1, %lo(ifrit_turning_flames_request)
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s2, $zero
    lh $v1, 0x2($s5)
    addu $a1, $s4, $zero
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    sll $v1, $v1, 6
    jal RotMatrixYXZ
     sh $v1, 0x0($s0)
    addu $a0, $s4, $zero
    jal ScaleMatrixL
     addu $a1, $s7, $zero
    addu $a0, $s3, $zero
    addu $a1, $s4, $zero
    addu $a2, $s4, $zero
    sw $zero, %lo(D_1F800014)($s4)
    sw $s6, %lo(D_1F800018)($s4)
    jal CompMatrix
     sw $zero, %lo(D_1F80001C)($s4)
    jal SetRotMatrix
     addu $a0, $s4, $zero
    jal SetTransMatrix
     addu $a0, $s4, $zero
    addu $a0, $s1, $zero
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
    bne $v1, $zero, .L801B1C58
     nop
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
.L801B1C58:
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

# @routine m_ifleet 801B1C88 RunIfritFirePuff
# WHAT IT DOES: Draws one puff of fire left behind by the rush.
# HOW: It grows to its own width and depth in 10 frames, and goes to black in the last five of them.
# Entry: nothing; the running task is the puff. Exit: the packet pointer moves on.
.section .text.RunIfritFirePuff, "ax", @progbits
.globl RunIfritFirePuff
RunIfritFirePuff:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B1CD4
     lui $s1, 0x1F80
    lui $at, %hi(D_801F017E)
    sh $zero, %lo(D_801F017E)($at)
    j .L801B1D1C
     nop
.L801B1CD4:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B1D10
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    lui $at, %hi(D_801F017E)
    sh $v0, %lo(D_801F017E)($at)
    j .L801B1D1C
     nop
.L801B1D10:
    addiu $v0, $zero, -0x1
    j .L801B1E40
     sh $v0, 0x0($s0)
.L801B1D1C:
    lh $v0, 0xC($s0)
    lh $v1, 0x2($s0)
    addiu $v0, $v0, -0x300
    mult $v0, $v1
    mflo $v1
    lui $a0, 0x6666
    ori $a0, $a0, 0x6667
    mult $v1, $a0
    lui $a1, %hi(ifrit_puff_matrix)
    addiu $a1, $a1, %lo(ifrit_puff_matrix)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x300
    lui $at, %hi(D_801F018C)
    sh $v0, %lo(D_801F018C)($at)
    sh $v0, 0x0($a1)
    lh $v0, 0xE($s0)
    lh $v1, 0x2($s0)
    addiu $v0, $v0, -0x300
    mult $v0, $v1
    mflo $v1
    nop
    nop
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x300
    lui $at, %hi(D_801F0194)
    sh $v0, %lo(D_801F0194)($at)
    lh $v0, 0x4($s0)
    lui $at, %hi(D_801F0198)
    sw $v0, %lo(D_801F0198)($at)
    lh $v0, 0x6($s0)
    lui $at, %hi(D_801F019C)
    sw $v0, %lo(D_801F019C)($at)
    lh $v0, 0x8($s0)
    lui $a0, %hi(ifrit_summon_view_matrix)
    addiu $a0, $a0, %lo(ifrit_summon_view_matrix)
    lui $at, %hi(D_801F01A0)
    sw $v0, %lo(D_801F01A0)($at)
    jal CompMatrix
     addu $a2, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(ifrit_puff_request)
    addiu $a0, $a0, %lo(ifrit_puff_request)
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
    bne $v1, $zero, .L801B1E40
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B1E40:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_ifleet 801B1E58 RunIfritFireRush
# WHAT IT DOES: Draws the fire round Ifrit as he rushes at the enemies.
# HOW: The model goes forward and gets longer for 20 frames. Every other frame leaves a puff of fire behind. Every frame starts 15 sparks at points
#      of the model taken by chance. They fly outward from it.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.RunIfritFireRush, "ax", @progbits
.globl RunIfritFireRush
RunIfritFireRush:
    addiu $sp, $sp, -0x38
    sw $s4, 0x28($sp)
    lui $s4, 0x1F80
    ori $s4, $s4, 0x40
    sw $s2, 0x20($sp)
    lui $s2, 0x1F80
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    ori $s2, $s2, 0x48
    sw $s0, 0x18($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s3, 0x24($sp)
    sw $s1, 0x1C($sp)
    sll $v0, $v0, 5
    addu $s5, $v0, $s0
    lh $t0, 0x2($s5)
    nop
    slti $v0, $t0, 0x14
    bne $v0, $zero, .L801B1EC0
     lui $s3, 0x1F80
    addiu $v0, $zero, -0x1
    j .L801B21CC
     sh $v0, 0x0($s5)
.L801B1EC0:
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    lui $a0, %hi(ifrit_summon_matrix)
    addiu $a0, $a0, %lo(ifrit_summon_matrix)
    sll $v1, $t0, 2
    addu $v1, $v1, $t0
    sll $v1, $v1, 2
    addu $v1, $v1, $t0
    sll $v1, $v1, 8
    lui $a3, %hi(D_801F01C4)
    addiu $a3, $a3, %lo(D_801F01C4)
    addiu $a1, $a3, -0x10
    mult $v1, $v0
    lui $a2, 0x1F80
    sll $v0, $t0, 1
    addu $v0, $v0, $t0
    sll $v0, $v0, 4
    subu $v0, $v0, $t0
    sll $v0, $v0, 3
    subu $v0, $v0, $t0
    sll $v0, $v0, 2
    addiu $v0, $v0, -0x1388
    sra $v1, $v1, 31
    lui $at, %hi(D_801F01D0)
    sw $v0, %lo(D_801F01D0)($at)
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x300
    subu $v0, $zero, $v0
    jal CompMatrix
     sh $v0, 0x0($a3)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a1, 0x1F80
    lui $a2, 0x1F80
    jal CompMatrix
     ori $a2, $a2, 0x20
    lui $a0, 0x1F80
    jal SetRotMatrix
     ori $a0, $a0, 0x20
    lui $a0, 0x1F80
    jal SetTransMatrix
     ori $a0, $a0, 0x20
    lui $a0, %hi(ifrit_rush_request)
    addiu $a0, $a0, %lo(ifrit_rush_request)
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
    bne $v1, $zero, .L801B21CC
     nop
    lhu $v0, 0x2($s5)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B2058
     nop
    lui $a0, %hi(RunIfritFirePuff)
    addiu $a0, $a0, %lo(RunIfritFirePuff)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(D_801F01C8)
    lhu $v1, %lo(D_801F01C8)($v1)
    addu $s1, $v0, $s0
    sh $v1, 0x4($s1)
    lui $v0, %hi(D_801F01CC)
    lhu $v0, %lo(D_801F01CC)($v0)
    nop
    sh $v0, 0x6($s1)
    lui $v0, %hi(D_801F01D0)
    lhu $v0, %lo(D_801F01D0)($v0)
    nop
    addiu $v0, $v0, -0x3E8
    jal func_80042BE0
     sh $v0, 0x8($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B2020
     sra $v0, $v0, 8
    addiu $v0, $v1, 0xFF
    sra $v0, $v0, 8
.L801B2020:
    sll $v0, $v0, 8
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x300
    jal func_80042BE0
     sh $v0, 0xC($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B2048
     sra $v0, $v0, 9
    addiu $v0, $v1, 0x1FF
    sra $v0, $v0, 9
.L801B2048:
    sll $v0, $v0, 9
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x400
    sh $v0, 0xE($s1)
.L801B2058:
    jal SetRotMatrix
     addu $a0, $s3, $zero
    jal SetTransMatrix
     addu $a0, $s3, $zero
    addu $s3, $zero, $zero
.L801B206C:
    lui $a0, %hi(RunIfritSpark)
    addiu $a0, $a0, %lo(RunIfritSpark)
    jal StartEffectTask
     addiu $s3, $s3, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s1, $v0, $v1
    lui $v1, 0x779
    ori $v1, $v1, 0x75B9
    mult $v0, $v1
    lui $s0, %hi(D_801D9860)
    addiu $s0, $s0, %lo(D_801D9860)
    addu $a1, $s2, $zero
    addiu $a2, $sp, 0x10
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 2
    subu $a0, $a0, $v1
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $s0, $v0, $s0
    jal RotTrans
     addu $a0, $s0, $zero
    lhu $v0, 0x0($s2)
    nop
    sh $v0, 0x4($s1)
    lhu $v0, 0x4($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($s1)
    lhu $v0, 0x0($s0)
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    sh $v1, 0x0($s4)
    lhu $v0, 0x2($s0)
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    jal func_80042BE0
     sh $v1, 0x2($s4)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    addu $a0, $s4, $zero
    addu $a1, $s2, $zero
    sra $v1, $v0, 31
    mfhi $a2
    sra $a2, $a2, 4
    subu $a2, $a2, $v1
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sll $v1, $v1, 3
    addu $v1, $v1, $a2
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    jal ApplyRotMatrix
     sh $v0, 0x4($s4)
    lhu $v0, 0x0($s2)
    nop
    sh $v0, 0xC($s1)
    lhu $v0, 0x4($s2)
    nop
    sh $v0, 0xE($s1)
    lhu $v1, 0x8($s2)
    ori $v0, $zero, 0xF
    sh $v0, 0x2($s1)
    slti $v0, $s3, 0xF
    bne $v0, $zero, .L801B206C
     sh $v1, 0x10($s1)
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
.L801B21CC:
    lw $ra, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_ifleet 801B21F4 RunIfritFirePillar
# WHAT IT DOES: Draws one pillar of fire on the enemies' ground.
# HOW: Nine pictures, one in each frame, on a sprite that stands upright in the summon's own space. The task holds its width and height.
# Entry: nothing; the running task is the pillar. Exit: the packet pointer moves on.
.section .text.RunIfritFirePillar, "ax", @progbits
.globl RunIfritFirePillar
RunIfritFirePillar:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x4($s0)
    lui $a1, %hi(D_801F0218)
    addiu $a1, $a1, %lo(D_801F0218)
    lui $at, %hi(D_801F021C)
    sw $zero, %lo(D_801F021C)($at)
    sw $v0, 0x0($a1)
    lh $v0, 0x8($s0)
    lui $a0, %hi(ifrit_summon_view_matrix)
    addiu $a0, $a0, %lo(ifrit_summon_view_matrix)
    lui $at, %hi(D_801F0220)
    sw $v0, %lo(D_801F0220)($at)
    lhu $v0, 0xC($s0)
    lui $a2, 0x1F80
    lui $at, %hi(D_801F0210)
    sh $v0, %lo(D_801F0210)($at)
    lhu $v0, 0xE($s0)
    lui $at, %hi(D_801F020C)
    sh $v0, %lo(D_801F020C)($at)
    jal CompMatrix
     addiu $a1, $a1, -0x14
    jal SetRotMatrix
     lui $a0, 0x1F80
    jal SetTransMatrix
     lui $a0, 0x1F80
    lui $v1, 0x38E3
    lhu $v0, 0x2($s0)
    ori $v1, $v1, 0x8E39
    sll $v0, $v0, 16
    sra $a1, $v0, 16
    mult $a1, $v1
    lui $a0, %hi(ifrit_pillar_request)
    addiu $a0, $a0, %lo(ifrit_pillar_request)
    ori $a2, $zero, 0xC
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    subu $a1, $a1, $v0
    sll $a1, $a1, 16
    sra $a1, $a1, 14
    lui $at, %hi(ifrit_pillar_pictures)
    addu $at, $at, $a1
    lw $v0, %lo(ifrit_pillar_pictures)($at)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, 0x0($a0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B2328
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x9
    bne $v0, $zero, .L801B2328
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B2328:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_ifleet 801B233C RunIfritFirePillars
# WHAT IT DOES: Starts the pillars of fire.
# HOW: Three in each of six frames, at places and with sizes taken by chance.
# Entry: nothing; the running task counts the frames. Exit: the pillars run as tasks.
.section .text.RunIfritFirePillars, "ax", @progbits
.globl RunIfritFirePillars
RunIfritFirePillars:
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
    bne $a0, $zero, .L801B24A8
     addu $s2, $v0, $v1
    addu $s1, $zero, $zero
.L801B2378:
    lui $a0, %hi(RunIfritFirePillar)
    addiu $a0, $a0, %lo(RunIfritFirePillar)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s0, $v0, $v1
    lui $v1, 0x576
    ori $v1, $v1, 0x19F1
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0xBB8
    jal func_80042BE0
     sh $v0, 0x4($s0)
    lui $v1, 0x68DB
    ori $v1, $v1, 0x8BAD
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 12
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x8($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B243C
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B243C:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x1800
    jal func_80042BE0
     sh $v0, 0xC($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B2460
     addiu $s1, $s1, 0x1
    addiu $v0, $v1, 0xFFF
.L801B2460:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x1800
    sh $v0, 0xE($s0)
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L801B2378
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L801B24A8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B24A8:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
