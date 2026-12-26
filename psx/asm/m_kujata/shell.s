# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kujata 801B521C RunKjataFlash
# WHAT IT DOES: Shows one flash on the picture, behind everything else.
# HOW: Its place is on the screen, not in the battle. It appears for one frame and fades in two.
# Entry: nothing. Exit: the packet pointer moves on; the task ends itself.
.section .text.RunKjataFlash, "ax", @progbits
.globl RunKjataFlash
RunKjataFlash:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    bgtz $v1, .L801B5274
     nop
    lh $v0, 0x14($s1)
    sll $v1, $v1, 12
    mult $v0, $v1
    lui $at, %hi(D_801F01E2)
    sh $zero, %lo(D_801F01E2)($at)
    mflo $v0
    j .L801B52A8
     sra $a0, $v0, 12
.L801B5274:
    addiu $v1, $v1, -0x1
    slti $v0, $v1, 0x2
    beq $v0, $zero, .L801B529C
     sll $v0, $v1, 12
    lh $a0, 0x14($s1)
    sra $v1, $v0, 1
    lui $at, %hi(D_801F01E2)
    sh $v1, %lo(D_801F01E2)($at)
    j .L801B52AC
     addu $v0, $a0, $zero
.L801B529C:
    addiu $v0, $zero, -0x1
    j .L801B5354
     sh $v0, 0x0($s1)
.L801B52A8:
    addu $v0, $a0, $zero
.L801B52AC:
    lui $s0, %hi(screen_flash_matrix)
    addiu $s0, $s0, %lo(screen_flash_matrix)
    lui $at, %hi(D_801F01F8)
    sh $v0, %lo(D_801F01F8)($at)
    lui $at, %hi(D_801F01F0)
    sh $v0, %lo(D_801F01F0)($at)
    sh $v0, 0x0($s0)
    lh $v0, 0x4($s1)
    nop
    lui $at, %hi(D_801F01FC)
    sw $v0, %lo(D_801F01FC)($at)
    lh $v0, 0x6($s1)
    nop
    lui $at, %hi(D_801F0200)
    sw $v0, %lo(D_801F0200)($at)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(screen_flash_request)
    addiu $a0, $a0, %lo(screen_flash_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4084
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B5354
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B5354:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_kujata 801B536C StartKjataFlashes
# WHAT IT DOES: Lets flashes appear all over the picture while the lightning comes down.
# HOW: Waits ten frames, then starts one in every second of 62 frames, at a place and with a size by chance.
# Entry: nothing. Exit: the task ends itself.
.section .text.StartKjataFlashes, "ax", @progbits
.globl StartKjataFlashes
StartKjataFlashes:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B54B0
     addu $s2, $v0, $s1
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B54A0
     addiu $v1, $v1, -0xA
    slti $v0, $v1, 0x3E
    beq $v0, $zero, .L801B5498
     andi $v0, $v1, 0x1
    bne $v0, $zero, .L801B54A0
     nop
    lui $a0, %hi(RunKjataFlash)
    addiu $a0, $a0, %lo(RunKjataFlash)
    jal StartEffectTask
     nop
    sll $s0, $v0, 5
    jal func_80042DA8
     addu $s0, $s0, $s1
    lui $s1, 0x51EB
    ori $s1, $s1, 0x851F
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0xC8
    jal func_80042DA8
     sh $v0, 0x4($s0)
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0xC8
    jal func_80042DA8
     sh $v0, 0x6($s0)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x20
    j .L801B54A0
     sh $v0, 0x14($s0)
.L801B5498:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B54A0:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B54B0:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_kujata 801B54CC MeasureKjataShell
# WHAT IT DOES: Measures the way out for every triangle of the shell.
# HOW: The way is the triangle's normal, 2000 long. The product of two sides is halved until it is small enough to be made
#      a unit.
# Entry: nothing. Exit: the table of ways, written over the textures, which are no longer needed, and its address in
#        shell_normals.
.section .text.MeasureKjataShell, "ax", @progbits
.globl MeasureKjataShell
MeasureKjataShell:
    addiu $sp, $sp, -0x40
    lui $v0, %hi(kjata_textures)
    addiu $v0, $v0, %lo(kjata_textures)
    sw $s1, 0x1C($sp)
    addu $s1, $v0, $zero
    lui $v0, %hi(shell_points_size)
    lw $v0, %lo(shell_points_size)($v0)
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    sw $s2, 0x20($sp)
    addu $s2, $zero, $zero
    sw $s3, 0x24($sp)
    lui $s3, %hi(shell_points)
    addiu $s3, $s3, %lo(shell_points)
    sw $ra, 0x38($sp)
    sw $s7, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s0, 0x18($sp)
    lui $at, %hi(shell_normals)
    sw $s1, %lo(shell_normals)($at)
    addu $s0, $v0, $s3
    lhu $s4, 0x0($s0)
    sll $v1, $v1, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s7, $v1, $v0
    sll $v0, $s4, 16
    blez $v0, .L801B5724
     addiu $s0, $s0, 0x4
    ori $s6, $zero, 0x8000
    ori $s5, $zero, 0x7D0
.L801B5550:
    lh $a2, 0x2($s0)
    lh $a1, 0x4($s0)
    lh $a3, 0x0($s0)
    addu $a2, $s3, $a2
    addu $a1, $s3, $a1
    lh $v0, 0x0($a1)
    lh $v1, 0x0($a2)
    lui $a0, %hi(shell_normal_work)
    lw $a0, %lo(shell_normal_work)($a0)
    subu $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lh $v0, 0x2($a1)
    lh $v1, 0x2($a2)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x4($a0)
    lh $v0, 0x4($a1)
    lh $v1, 0x4($a2)
    addu $a3, $s3, $a3
    subu $v0, $v0, $v1
    sw $v0, 0x8($a0)
    lh $v0, 0x0($a2)
    lh $v1, 0x0($a3)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x10($a0)
    lh $v0, 0x2($a2)
    lh $v1, 0x2($a3)
    addiu $a1, $a0, 0x10
    subu $v0, $v0, $v1
    sw $v0, 0x14($a0)
    lh $v0, 0x4($a2)
    lh $v1, 0x4($a3)
    addiu $a2, $a0, 0x20
    subu $v0, $v0, $v1
    jal OuterProduct0
     sw $v0, 0x18($a0)
    lui $v1, %hi(shell_normal_work)
    lw $v1, %lo(shell_normal_work)($v1)
    nop
    lw $v0, 0x20($v1)
    nop
    addiu $v0, $v0, 0x4000
    sltu $v0, $s6, $v0
    bne $v0, $zero, .L801B5638
     nop
    lw $v0, 0x24($v1)
    nop
    addiu $v0, $v0, 0x4000
    sltu $v0, $s6, $v0
    bne $v0, $zero, .L801B5638
     nop
    lw $v0, 0x28($v1)
    nop
    addiu $v0, $v0, 0x4000
    sltu $v0, $s6, $v0
    beq $v0, $zero, .L801B569C
     nop
.L801B5638:
    lui $a0, %hi(shell_normal_work)
    lw $a0, %lo(shell_normal_work)($a0)
    ori $a1, $zero, 0x8000
    lw $v1, 0x24($a0)
    lw $v0, 0x20($a0)
    sra $v1, $v1, 1
    sw $v1, 0x24($a0)
    lw $v1, 0x28($a0)
    sra $v0, $v0, 1
    sw $v0, 0x20($a0)
    lw $v0, 0x20($a0)
    sra $v1, $v1, 1
    addiu $v0, $v0, 0x4000
    sltu $v0, $a1, $v0
    bne $v0, $zero, .L801B5638
     sw $v1, 0x28($a0)
    lw $v0, 0x24($a0)
    nop
    addiu $v0, $v0, 0x4000
    sltu $v0, $a1, $v0
    bne $v0, $zero, .L801B5638
     addiu $v0, $v1, 0x4000
    sltu $v0, $a1, $v0
    bne $v0, $zero, .L801B5638
     nop
.L801B569C:
    lui $a0, %hi(shell_normal_work)
    lw $a0, %lo(shell_normal_work)($a0)
    nop
    addiu $a0, $a0, 0x20
    jal func_8003A08C
     addu $a1, $a0, $zero
    lui $v1, %hi(shell_normal_work)
    lw $v1, %lo(shell_normal_work)($v1)
    nop
    lw $v0, 0x20($v1)
    nop
    mult $v0, $s5
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x0($s1)
    lw $v0, 0x24($v1)
    nop
    mult $v0, $s5
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x2($s1)
    lw $v0, 0x28($v1)
    nop
    mult $v0, $s5
    addiu $s0, $s0, 0x10
    addiu $s2, $s2, 0x1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x4($s1)
    sll $v0, $s4, 16
    sra $v0, $v0, 16
    slt $v0, $s2, $v0
    bne $v0, $zero, .L801B5550
     addiu $s1, $s1, 0x8
.L801B5724:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s7)
    lw $ra, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_kujata 801B575C RunKjataShell
# WHAT IT DOES: Shows the shell: for 15 frames it comes together and turns the rest of its round, for 20 it stands whole,
#               for 20 it bursts.
# HOW: While it comes together its triangles start far out and move in slowly at first; it makes a last half turn,
#      which is over after three quarters of the time, and the lightning on it fades in the first half. When it
#      bursts the triangles fly out, slower towards the end, while the whole turns once about one axis and twice
#      about the upright one. In the second half of that it fades and shrinks to half its size.
# Entry: nothing. Exit: the packet pointer moves on; the task ends itself.
.section .text.RunKjataShell, "ax", @progbits
.globl RunKjataShell
RunKjataShell:
    addiu $sp, $sp, -0x40
    lui $a0, %hi(summon_view)
    addiu $a0, $a0, %lo(summon_view)
    lui $a1, %hi(shell_place)
    addiu $a1, $a1, %lo(shell_place)
    lui $a2, %hi(shell_work)
    lw $a2, %lo(shell_work)($a2)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    addiu $a2, $a2, 0x18
    sll $v0, $v0, 5
    jal CompMatrix
     addu $s3, $v0, $v1
    lh $v1, 0x2($s3)
    nop
    slti $v0, $v1, 0xF
    beq $v0, $zero, .L801B591C
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    addiu $a1, $zero, -0x2FF
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $s0, $v0, $v1
    jal EaseKjataValue
     addu $a0, $s0, $zero
    ori $v1, $zero, 0x1000
    subu $s2, $v1, $v0
    slti $v0, $s0, 0x800
    beq $v0, $zero, .L801B5808
     ori $v0, $zero, 0x800
    j .L801B580C
     subu $s1, $v0, $s0
.L801B5808:
    addu $s1, $zero, $zero
.L801B580C:
    slti $v0, $s0, 0xC00
    bne $v0, $zero, .L801B5834
     lui $v1, 0x2AAA
    lui $v0, %hi(shell_work)
    lw $v0, %lo(shell_work)($v0)
    nop
    sh $zero, 0x4($v0)
    sh $zero, 0x2($v0)
    j .L801B586C
     sh $zero, 0x0($v0)
.L801B5834:
    ori $v1, $v1, 0xAAAB
    sll $v0, $s0, 12
    mult $v0, $v1
    lui $a0, %hi(shell_work)
    lw $a0, %lo(shell_work)($a0)
    sra $v0, $v0, 31
    sh $zero, 0x0($a0)
    sh $zero, 0x4($a0)
    mfhi $v1
    sra $v1, $v1, 9
    subu $v1, $v1, $v0
    ori $v0, $zero, 0x800
    subu $v0, $v0, $v1
    sh $v0, 0x2($a0)
.L801B586C:
    lui $a0, %hi(shell_work)
    lw $a0, %lo(shell_work)($a0)
    jal RotMatrixYXZ
     addiu $a1, $a0, 0x38
    lui $v1, %hi(shell_work)
    lw $v1, %lo(shell_work)($v1)
    ori $v0, $zero, 0x1000
    addiu $a0, $v1, 0x38
    addiu $a1, $v1, 0x8
    sw $v0, 0x10($v1)
    sw $v0, 0xC($v1)
    jal ScaleMatrix
     sw $v0, 0x8($v1)
    lui $a0, %hi(shell_request)
    addiu $a0, $a0, %lo(shell_request)
    ori $a2, $zero, 0xC
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    sw $v0, 0x18($sp)
    sll $v0, $s1, 16
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sra $v0, $v0, 16
    sw $v0, 0x1C($sp)
    lui $v0, %hi(shell_piece_ways)
    lw $v0, %lo(shell_piece_ways)($v0)
    lui $t0, %hi(lightning_cuts)
    lw $t0, %lo(lightning_cuts)($t0)
    lui $v1, %hi(shell_work)
    lw $v1, %lo(shell_work)($v1)
    addiu $a1, $a1, 0x70
    sw $v0, 0x10($sp)
    addiu $v0, $v1, 0x18
    addiu $v1, $v1, 0x38
    sw $t0, 0x14($sp)
    sw $v0, 0x20($sp)
    jal DrawKjataClosingShell
     sw $v1, 0x24($sp)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    j .L801B5A9C
     nop
.L801B591C:
    addiu $v1, $v1, -0xF
    slti $v0, $v1, 0x14
    beq $v0, $zero, .L801B5980
     addiu $v1, $v1, -0x14
    lui $a0, %hi(shell_work)
    lw $a0, %lo(shell_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(shell_work)
    lw $a0, %lo(shell_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(shell_request)
    addiu $a0, $a0, %lo(shell_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    j .L801B5A9C
     nop
.L801B5980:
    slti $v0, $v1, 0x14
    beq $v0, $zero, .L801B5A90
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    ori $a1, $zero, 0x2FF
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $s0, $v0, $v1
    jal EaseKjataValue
     addu $a0, $s0, $zero
    addu $s2, $v0, $zero
    slti $v0, $s0, 0x800
    bne $v0, $zero, .L801B59CC
     addu $s1, $zero, $zero
    addiu $v0, $s0, -0x800
    sll $s1, $v0, 1
.L801B59CC:
    sll $v0, $s0, 13
    lui $a0, %hi(shell_work)
    lw $a0, %lo(shell_work)($a0)
    sra $v0, $v0, 12
    addiu $a1, $a0, 0x38
    sh $s0, 0x0($a0)
    sh $v0, 0x2($a0)
    jal RotMatrixYXZ
     sh $zero, 0x4($a0)
    sll $v0, $s1, 11
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    lui $v1, %hi(shell_work)
    lw $v1, %lo(shell_work)($v1)
    addiu $v0, $v0, 0x1000
    addiu $a0, $v1, 0x38
    addiu $a1, $v1, 0x8
    sw $v0, 0x10($v1)
    sw $v0, 0xC($v1)
    jal ScaleMatrix
     sw $v0, 0x8($v1)
    lui $a0, %hi(shell_request)
    addiu $a0, $a0, %lo(shell_request)
    ori $a2, $zero, 0xC
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    sw $v0, 0x14($sp)
    sll $v0, $s1, 16
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sra $v0, $v0, 16
    sw $v0, 0x18($sp)
    lui $v0, %hi(shell_normals)
    lw $v0, %lo(shell_normals)($v0)
    lui $v1, %hi(shell_work)
    lw $v1, %lo(shell_work)($v1)
    addiu $a1, $a1, 0x70
    sw $v0, 0x10($sp)
    addiu $v0, $v1, 0x18
    addiu $v1, $v1, 0x38
    sw $v0, 0x1C($sp)
    jal DrawKjataBurstingShell
     sw $v1, 0x20($sp)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    j .L801B5A9C
     nop
.L801B5A90:
    addiu $v0, $zero, -0x1
    j .L801B5AC0
     sh $v0, 0x0($s3)
.L801B5A9C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B5AC0
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B5AC0:
    lw $ra, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_kujata 801B5AE0 RunKjataRay
# WHAT IT DOES: Shows one ray of light that shoots out of the shell as it bursts.
# HOW: Grows in length for three frames, then fades in three.
# Entry: nothing. Exit: the packet pointer moves on; the task ends itself.
.section .text.RunKjataRay, "ax", @progbits
.globl RunKjataRay
RunKjataRay:
    addiu $sp, $sp, -0x18
    ori $a2, $zero, 0x4000
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a1, %hi(shell_ray_work)
    lw $a1, %lo(shell_ray_work)($a1)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    sw $a2, 0x8($a1)
    sw $a2, 0x4($a1)
    lh $a0, 0x2($s0)
    nop
    slti $v0, $a0, 0x3
    beq $v0, $zero, .L801B5B60
     lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    sll $v0, $a0, 12
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    subu $v0, $v1, $v0
    sll $v0, $v0, 14
    sra $v0, $v0, 12
    sw $v0, 0x0($a1)
    lui $at, %hi(D_801F021A)
    sh $zero, %lo(D_801F021A)($at)
    j .L801B5BA8
     nop
.L801B5B60:
    addiu $a0, $a0, -0x3
    slti $v0, $a0, 0x3
    beq $v0, $zero, .L801B5B9C
     lui $v0, 0x5555
    ori $v0, $v0, 0x5556
    sll $v1, $a0, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    sw $a2, 0x0($a1)
    mfhi $v0
    subu $v0, $v0, $v1
    lui $at, %hi(D_801F021A)
    sh $v0, %lo(D_801F021A)($at)
    j .L801B5BA8
     nop
.L801B5B9C:
    addiu $v0, $zero, -0x1
    j .L801B5C84
     sh $v0, 0x0($s0)
.L801B5BA8:
    lui $a1, %hi(shell_ray_work)
    lw $a1, %lo(shell_ray_work)($a1)
    addiu $a0, $s0, 0xC
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x10
    lui $a1, %hi(shell_ray_work)
    lw $a1, %lo(shell_ray_work)($a1)
    lh $v0, 0x4($s0)
    nop
    sw $v0, 0x24($a1)
    lh $v0, 0x6($s0)
    nop
    sw $v0, 0x28($a1)
    lh $v0, 0x8($s0)
    addiu $a0, $a1, 0x10
    jal ScaleMatrix
     sw $v0, 0x2C($a1)
    lui $a1, %hi(shell_ray_work)
    lw $a1, %lo(shell_ray_work)($a1)
    lui $a0, %hi(summon_view)
    addiu $a0, $a0, %lo(summon_view)
    addiu $a1, $a1, 0x10
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(shell_ray_work)
    lw $a0, %lo(shell_ray_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(shell_ray_work)
    lw $a0, %lo(shell_ray_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(shell_ray_request)
    addiu $a0, $a0, %lo(shell_ray_request)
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
    bne $v1, $zero, .L801B5C84
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B5C84:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_kujata 801B5C98 StartKjataRays
# WHAT IT DOES: Starts the rays, three in each of five frames, in directions by chance.
# HOW: Each ray begins 1000 above the middle, turned by any angle about the upright and leaning by 0x100 to 0x4FF, of
#      0x1000 for a round. Nothing happens while the battle is paused.
# Entry: nothing. Exit: the task ends itself.
.section .text.StartKjataRays, "ax", @progbits
.globl StartKjataRays
StartKjataRays:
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
    bne $a0, $zero, .L801B5D6C
     addu $s2, $v0, $v1
    addu $s1, $zero, $zero
.L801B5CD4:
    lui $a0, %hi(RunKjataRay)
    addiu $a0, $a0, %lo(RunKjataRay)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    addiu $v0, $zero, -0x3E8
    sh $zero, 0x4($s0)
    sh $v0, 0x6($s0)
    jal func_80042DA8
     sh $zero, 0x8($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B5D18
     addiu $s1, $s1, 0x1
    addiu $v0, $v1, 0x3FF
.L801B5D18:
    sra $v0, $v0, 10
    sll $v0, $v0, 10
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x100
    jal func_80042DA8
     sh $v0, 0xC($s0)
    andi $v0, $v0, 0xFFF
    sh $v0, 0xE($s0)
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L801B5CD4
     sh $zero, 0x10($s0)
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x5
    bne $v0, $zero, .L801B5D6C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B5D6C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_kujata 801B5D88 RunKjataShellFlash
# WHAT IT DOES: Shows the big flash in the middle of the shell as it bursts.
# HOW: Grows for five frames, then fades in five. It is drawn behind everything else.
# Entry: nothing. Exit: the packet pointer moves on; the task ends itself.
.section .text.RunKjataShellFlash, "ax", @progbits
.globl RunKjataShellFlash
RunKjataShellFlash:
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
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B5E08
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    addu $s2, $zero, $zero
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v1, $v0, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 11
    sra $v0, $v0, 12
    j .L801B5E48
     addiu $s0, $v0, 0x800
.L801B5E08:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B5E3C
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    ori $s0, $zero, 0x6000
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    j .L801B5E48
     subu $s2, $v0, $v1
.L801B5E3C:
    addiu $v0, $zero, -0x1
    j .L801B5EC0
     sh $v0, 0x0($s1)
.L801B5E48:
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    addiu $a0, $s1, 0x4
    sll $a1, $s0, 16
    sra $a1, $a1, 16
    addu $a2, $zero, $zero
    lui $s0, %hi(D_801F022E)
    addiu $s0, $s0, %lo(D_801F022E)
    jal PlaceKjataBillboard
     sh $s2, 0x0($s0)
    addiu $a0, $s0, -0xA
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4084
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B5EC0
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B5EC0:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_kujata 801B5EDC RunKjataGatheringLights
# WHAT IT DOES: Draws the lights of the burst shell in to the middle, over 25 frames.
# HOW: The share of the way that is left goes from all to nothing, slowly at first. The shell itself is not turned,
#      and its own drawing is left to the routine for these lights.
# Entry: nothing. Exit: the packet pointer moves on; the task ends itself.
.section .text.RunKjataGatheringLights, "ax", @progbits
.globl RunKjataGatheringLights
RunKjataGatheringLights:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a0, 0x2($s0)
    nop
    slti $v0, $a0, 0x19
    beq $v0, $zero, .L801B5F48
     lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    sll $v0, $a0, 12
    mult $v0, $v1
    addiu $a1, $zero, -0x180
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 3
    jal EaseKjataValue
     subu $a0, $a0, $v0
    ori $v1, $zero, 0x1000
    j .L801B5F54
     subu $s1, $v1, $v0
.L801B5F48:
    addiu $v0, $zero, -0x1
    j .L801B601C
     sh $v0, 0x0($s0)
.L801B5F54:
    lui $a0, %hi(summon_view)
    addiu $a0, $a0, %lo(summon_view)
    lui $a2, %hi(gathering_light_work)
    lw $a2, %lo(gathering_light_work)($a2)
    lui $a1, %hi(shell_place)
    addiu $a1, $a1, %lo(shell_place)
    jal CompMatrix
     addiu $a2, $a2, 0x8
    lui $a0, %hi(gathering_light_work)
    lw $a0, %lo(gathering_light_work)($a0)
    nop
    addiu $a1, $a0, 0x28
    sh $zero, 0x0($a0)
    sh $zero, 0x2($a0)
    jal RotMatrixYXZ
     sh $zero, 0x4($a0)
    lui $a0, %hi(shell_request)
    addiu $a0, $a0, %lo(shell_request)
    ori $a2, $zero, 0xC
    sll $v0, $s1, 16
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sra $v0, $v0, 16
    sw $v0, 0x14($sp)
    lui $v0, %hi(gathering_light_sprite)
    addiu $v0, $v0, %lo(gathering_light_sprite)
    sw $v0, 0x20($sp)
    lui $v0, %hi(shell_normals)
    lw $v0, %lo(shell_normals)($v0)
    lui $v1, %hi(gathering_light_work)
    lw $v1, %lo(gathering_light_work)($v1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sw $v0, 0x10($sp)
    addiu $v0, $v1, 0x8
    addiu $v1, $v1, 0x28
    sw $v0, 0x18($sp)
    jal DrawKjataGatheringLights
     sw $v1, 0x1C($sp)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B601C
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B601C:
    lw $ra, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
