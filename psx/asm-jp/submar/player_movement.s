# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine submar 800A8124 GetPlayerSubAxes
# WHAT IT DOES: Works out the three axes of the player's submarine from its angles.
# HOW: The turn about z goes column by column through the turn about x, and the result through the turn about y. It
#      stays in the geometry processor and in three registers from the first step to the last.
# Entry: the angles, 4096 to a full turn. Exit: the axes, 4096 long.
.section .text.GetPlayerSubAxes, "ax", @progbits
.globl GetPlayerSubAxes
GetPlayerSubAxes:
    lh $v0, 0x0($a0)
    addiu $sp, $sp, -0x8
    addiu $v0, $v0, 0x1000
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    lui $at, %hi(sin_cos_rows)
    addiu $at, $at, %lo(sin_cos_rows)
    addu $at, $at, $v0
    lw $t4, 0x0($at)
    lui $v1, %hi(sin_cos_rows)
    addiu $v1, $v1, %lo(sin_cos_rows)
    srl $t5, $t4, 16
    andi $t6, $t4, 0xFFFF
    ori $t4, $zero, 0x1000
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48C00800         # ctc2 $zero, $1
    subu $t4, $zero, $t6
    sll $t4, $t4, 16
    or $t4, $t4, $t5
    .word 0x48CC1000         # ctc2 $t4, $2
    sll $t4, $t6, 16
    .word 0x48CC1800         # ctc2 $t4, $3
    .word 0x48CD2000         # ctc2 $t5, $4
    lh $v0, 0x4($a0)
    nop
    addiu $v0, $v0, 0x1000
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $t4, 0x0($v0)
    nop
    srl $t5, $t4, 16
    andi $t6, $t4, 0xFFFF
    sll $t4, $t6, 16
    or $t4, $t5, $t4
    mtc2 $t4, $0
    mtc2 $zero, $1
    nop
    nop
    .word 0x4A486012         # cop2 0x0486012
    subu $t6, $zero, $t6
    sll $t5, $t5, 16
    andi $t4, $t6, 0xFFFF
    or $t4, $t5, $t4
    mtc2 $t4, $2
    mtc2 $zero, $3
    ori $t4, $zero, 0x1000
    mtc2 $zero, $4
    mtc2 $t4, $5
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    nop
    nop
    .word 0x4A48E012         # cop2 0x048E012
    andi $t4, $t4, 0xFFFF
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    andi $t6, $t6, 0xFFFF
    mtc2 $t4, $0
    mtc2 $t6, $1
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    nop
    nop
    .word 0x4A496012         # cop2 0x0496012
    andi $t4, $t4, 0xFFFF
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    andi $t6, $t6, 0xFFFF
    mtc2 $t4, $2
    mtc2 $t6, $3
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    andi $t4, $t4, 0xFFFF
    sll $t5, $t5, 16
    or $t4, $t4, $t5
    andi $t6, $t6, 0xFFFF
    mtc2 $t4, $4
    mtc2 $t6, $5
    lh $v0, 0x2($a0)
    nop
    addiu $v0, $v0, 0x1000
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $t4, 0x0($v0)
    nop
    srl $t5, $t4, 16
    andi $t6, $t4, 0xFFFF
    .word 0x48CD0000         # ctc2 $t5, $0
    .word 0x48CE0800         # ctc2 $t6, $1
    ori $t4, $zero, 0x1000
    .word 0x48CC1000         # ctc2 $t4, $2
    subu $t6, $zero, $t6
    andi $t6, $t6, 0xFFFF
    .word 0x48CE1800         # ctc2 $t6, $3
    .word 0x48CD2000         # ctc2 $t5, $4
    nop
    nop
    .word 0x4A486012         # cop2 0x0486012
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    nop
    nop
    .word 0x4A48E012         # cop2 0x048E012
    sh $t4, 0x0($a1)
    sh $t5, 0x2($a1)
    sh $t6, 0x4($a1)
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    nop
    nop
    .word 0x4A496012         # cop2 0x0496012
    sh $t4, 0x8($a1)
    sh $t5, 0xA($a1)
    sh $t6, 0xC($a1)
    mfc2 $t4, $9
    mfc2 $t5, $10
    mfc2 $t6, $11
    sh $t4, 0x10($a1)
    sh $t5, 0x12($a1)
    sh $t6, 0x14($a1)
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine submar 800A832C MovePlayerSub
# WHAT IT DOES: Moves the player's submarine on by a frame, and lets it hit mines and its tubes load.
# HOW: Its axes follow from its angles, and it goes along its direction. It stays where it is at the end of the sea
#      and on the ground, where it lifts its bow; at the least depth it lowers it. The light goes with it. The
#      ground is drawn around the point where the course meets the depth of 1040, or around the submarine when that
#      is too far. A mine less than 64 below it blows up, costs 2048 of the hull and shakes the picture.
# Entry: the player's submarine. Exit: the same; the light; the cell of the mine.
.section .text.MovePlayerSub, "ax", @progbits
.globl MovePlayerSub
MovePlayerSub:
    addiu $sp, $sp, -0x30
    sw $s0, 0x28($sp)
    lui $s0, %hi(D_800AE8E4)
    addiu $s0, $s0, %lo(D_800AE8E4)
    addu $a0, $s0, $zero
    sw $ra, 0x2C($sp)
    jal GetPlayerSubAxes
     addiu $a1, $s0, 0x8
    lui $v0, %hi(D_800AE92C)
    lh $v0, %lo(D_800AE92C)($v0)
    nop
    addiu $v0, $v0, 0x1000
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    lui $at, %hi(sin_cos_rows)
    addiu $at, $at, %lo(sin_cos_rows)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    lui $v0, %hi(D_800AE92E)
    lh $v0, %lo(D_800AE92E)($v0)
    andi $v1, $a1, 0xFFFF
    srl $a0, $a1, 16
    addiu $v0, $v0, 0x1000
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    sll $a0, $a0, 16
    lui $at, %hi(sin_cos_rows)
    addiu $at, $at, %lo(sin_cos_rows)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    sra $a0, $a0, 16
    sll $v0, $a1, 16
    sra $v0, $v0, 16
    mult $a0, $v0
    lui $t0, %hi(D_800AE8FC)
    lh $t0, %lo(D_800AE8FC)($t0)
    mflo $t1
    lui $v0, %hi(D_800AE97C)
    lw $v0, %lo(D_800AE97C)($v0)
    nop
    mult $t0, $v0
    mflo $t0
    lui $a2, %hi(D_800AE8FE)
    lh $a2, %lo(D_800AE8FE)($a2)
    nop
    mult $a2, $v0
    mflo $a2
    lui $a3, %hi(D_800AE900)
    lh $a3, %lo(D_800AE900)($a3)
    nop
    mult $a3, $v0
    subu $v1, $zero, $v1
    lui $at, %hi(D_800AE936)
    sh $v1, %lo(D_800AE936)($at)
    lui $at, %hi(D_800AE96C)
    sw $zero, %lo(D_800AE96C)($at)
    lw $v1, -0x14($s0)
    sra $v0, $t0, 12
    mflo $a3
    addu $t0, $v0, $v1
    sra $v0, $a1, 16
    mult $a0, $v0
    lui $v1, %hi(D_800AE8D4)
    lw $v1, %lo(D_800AE8D4)($v1)
    sra $v0, $a2, 12
    addu $a2, $v0, $v1
    lui $v1, %hi(D_800AE8D8)
    lw $v1, %lo(D_800AE8D8)($v1)
    sra $v0, $a3, 12
    addu $a3, $v0, $v1
    sra $v1, $a3, 12
    ori $v0, $zero, 0x800
    subu $a0, $v0, $v1
    sra $v0, $t1, 12
    lui $at, %hi(D_800AE934)
    sh $v0, %lo(D_800AE934)($at)
    mflo $t3
    sra $v0, $t3, 12
    lui $at, %hi(D_800AE938)
    sh $v0, %lo(D_800AE938)($at)
    bgez $a0, .L800A8478
     sra $a1, $t0, 12
    addiu $a0, $a0, 0x3F
.L800A8478:
    addiu $v1, $a1, 0x800
    sra $v0, $a0, 6
    bgez $v1, .L800A848C
     sll $a0, $v0, 6
    addiu $v1, $a1, 0x83F
.L800A848C:
    sra $v0, $v1, 6
    addu $v0, $a0, $v0
    sll $v0, $v0, 4
    lui $a0, 0x80
    lui $v1, 0x100
    lui $at, %hi(D_800B5F5A)
    addiu $at, $at, %lo(D_800B5F5A)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    lui $t1, %hi(D_800B1E64)
    lw $t1, %lo(D_800B1E64)($t1)
    sll $a1, $v0, 12
    addu $v0, $t0, $a0
    sltu $v0, $v1, $v0
    bne $v0, $zero, .L800A84DC
     nop
    addu $v0, $a3, $a0
    sltu $v0, $v1, $v0
    beq $v0, $zero, .L800A84E8
     nop
.L800A84DC:
    lw $v0, 0x88($s0)
    j .L800A854C
     ori $v0, $v0, 0x200
.L800A84E8:
    slt $v0, $a2, $a1
    bne $v0, $zero, .L800A855C
     slt $v0, $a2, $t1
    lh $v0, 0x0($s0)
    nop
    bgez $v0, .L800A853C
     addu $v1, $v0, $zero
    slti $v0, $v0, -0xF
    beq $v0, $zero, .L800A8530
     addiu $v1, $v1, 0x10
    lui $v0, %hi(D_800AE91C)
    lhu $v0, %lo(D_800AE91C)($v0)
    sh $v1, 0x0($s0)
    addiu $v0, $v0, 0x10
    lui $at, %hi(D_800AE91C)
    sh $v0, %lo(D_800AE91C)($at)
    j .L800A853C
     nop
.L800A8530:
    sh $zero, 0x0($s0)
    lui $at, %hi(D_800AE91C)
    sh $zero, %lo(D_800AE91C)($at)
.L800A853C:
    lui $v0, %hi(D_800AE96C)
    lw $v0, %lo(D_800AE96C)($v0)
    nop
    ori $v0, $v0, 0x200
.L800A854C:
    lui $at, %hi(D_800AE96C)
    sw $v0, %lo(D_800AE96C)($at)
    j .L800A85D8
     nop
.L800A855C:
    beq $v0, $zero, .L800A85C4
     nop
    lh $v0, 0x0($s0)
    nop
    blez $v0, .L800A85AC
     addu $v1, $v0, $zero
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L800A85A0
     addiu $v1, $v1, -0x10
    lui $v0, %hi(D_800AE91C)
    lhu $v0, %lo(D_800AE91C)($v0)
    sh $v1, 0x0($s0)
    addiu $v0, $v0, -0x10
    lui $at, %hi(D_800AE91C)
    sh $v0, %lo(D_800AE91C)($at)
    j .L800A85AC
     nop
.L800A85A0:
    sh $zero, 0x0($s0)
    lui $at, %hi(D_800AE91C)
    sh $zero, %lo(D_800AE91C)($at)
.L800A85AC:
    lui $at, %hi(player_sub)
    sw $t0, %lo(player_sub)($at)
    lui $at, %hi(D_800AE8D4)
    sw $t1, %lo(D_800AE8D4)($at)
    j .L800A85D0
     nop
.L800A85C4:
    sw $t0, -0x14($s0)
    lui $at, %hi(D_800AE8D4)
    sw $a2, %lo(D_800AE8D4)($at)
.L800A85D0:
    lui $at, %hi(D_800AE8D8)
    sw $a3, %lo(D_800AE8D8)($at)
.L800A85D8:
    lui $v0, %hi(player_sub)
    lw $v0, %lo(player_sub)($v0)
    lui $v1, %hi(D_800AE8D8)
    lw $v1, %lo(D_800AE8D8)($v1)
    lui $a2, %hi(D_800AE8D4)
    lw $a2, %lo(D_800AE8D4)($a2)
    lui $a0, %hi(D_800AE936)
    lhu $a0, %lo(D_800AE936)($a0)
    lui $a1, %hi(D_800AE938)
    lhu $a1, %lo(D_800AE938)($a1)
    sra $v1, $v1, 12
    lui $at, %hi(D_800AD474)
    sh $v1, %lo(D_800AD474)($at)
    lui $v1, %hi(D_800AE934)
    lhu $v1, %lo(D_800AE934)($v1)
    sra $v0, $v0, 12
    lui $at, %hi(sub_light)
    sh $v0, %lo(sub_light)($at)
    sra $v0, $a2, 12
    lui $at, %hi(D_800AD472)
    sh $v0, %lo(D_800AD472)($at)
    lui $at, %hi(D_800AD47A)
    sh $a0, %lo(D_800AD47A)($at)
    lui $at, %hi(D_800AD47C)
    sh $a1, %lo(D_800AD47C)($at)
    lui $at, %hi(D_800AD478)
    sh $v1, %lo(D_800AD478)($at)
    sll $v1, $v1, 16
    sra $t0, $v1, 16
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    mtc2 $t0, $9
    mtc2 $a0, $10
    mtc2 $a1, $11
    addu $a1, $zero, $zero
    addu $t0, $zero, $zero
    lui $v0, 0x41
    subu $v1, $v0, $a2
    lui $v0, %hi(D_800AE92C)
    lh $v0, %lo(D_800AE92C)($v0)
    sra $a0, $v1, 12
    subu $a3, $zero, $v0
    bgez $a3, .L800A8694
     addu $v0, $a3, $zero
    addiu $v0, $a3, 0xFFF
.L800A8694:
    sra $a2, $v0, 12
    sll $v0, $a2, 12
    subu $a2, $a3, $v0
    addiu $v0, $a2, -0x1
    sltiu $v0, $v0, 0x3FF
    beq $v0, $zero, .L800A8748
     addiu $v0, $a2, 0x1000
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    lui $at, %hi(sin_cos_rows)
    addiu $at, $at, %lo(sin_cos_rows)
    addu $at, $at, $v0
    lh $a2, 0x0($at)
    nop
    beq $a2, $zero, .L800A8748
     nop
    div $zero, $v1, $a2
    bne $a2, $zero, .L800A86E4
     nop
    break 7
.L800A86E4:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L800A86FC
     lui $at, 0x8000
    bne $v1, $at, .L800A86FC
     nop
    break 6
.L800A86FC:
    mflo $v0
    nop
    addu $a2, $v0, $zero
    slti $v0, $a2, 0x7FFF
    beq $v0, $zero, .L800A8748
     nop
    mtc2 $a2, $8
    nop
    nop
    .word 0x4B98003D         # cop2 0x198003D
    nop
    .word 0x4846F800         # cfc2 $a2, $31
    nop
    addu $v0, $zero, $zero
    bne $v0, $zero, .L800A8748
     nop
    mfc2 $t0, $25
    mfc2 $a0, $26
    mfc2 $a1, $27
.L800A8748:
    lui $v0, %hi(player_sub)
    lw $v0, %lo(player_sub)($v0)
    lui $v1, %hi(D_800AE8D4)
    lw $v1, %lo(D_800AE8D4)($v1)
    sra $v0, $v0, 12
    addu $t0, $t0, $v0
    sra $a3, $v1, 12
    addu $a0, $a0, $a3
    addu $a2, $v0, $zero
    lui $v1, %hi(D_800AE8D8)
    lw $v1, %lo(D_800AE8D8)($v1)
    addiu $v0, $a2, 0x800
    lui $at, %hi(D_800AE958)
    sh $t0, %lo(D_800AE958)($at)
    lui $at, %hi(D_800AE95A)
    sh $a0, %lo(D_800AE95A)($at)
    sra $v1, $v1, 12
    addu $a1, $a1, $v1
    lui $at, %hi(D_800AE95C)
    sh $a1, %lo(D_800AE95C)($at)
    bgez $v0, .L800A87A4
     nop
    addiu $v0, $a2, 0x83F
.L800A87A4:
    sra $a2, $v0, 6
    bgez $a2, .L800A87B8
     slti $v0, $a2, 0x40
    addu $a2, $zero, $zero
    slti $v0, $a2, 0x40
.L800A87B8:
    bne $v0, $zero, .L800A87C4
     ori $v0, $zero, 0x800
    ori $a2, $zero, 0x3F
.L800A87C4:
    subu $v0, $v0, $v1
    bgez $v0, .L800A87D8
     sra $v1, $v0, 6
    addiu $v0, $v0, 0x3F
    sra $v1, $v0, 6
.L800A87D8:
    bgez $v1, .L800A87E8
     slti $v0, $v1, 0x40
    addu $v1, $zero, $zero
    slti $v0, $v1, 0x40
.L800A87E8:
    bne $v0, $zero, .L800A87F8
     sll $v0, $v1, 6
    ori $v1, $zero, 0x3F
    sll $v0, $v1, 6
.L800A87F8:
    addu $v0, $v0, $a2
    lui $at, %hi(D_800AE960)
    sw $v0, %lo(D_800AE960)($at)
    sll $v0, $v0, 4
    lui $v1, %hi(sea_cells)
    addiu $v1, $v1, %lo(sea_cells)
    addu $a0, $v0, $v1
    lhu $v1, 0xA($a0)
    nop
    andi $v0, $v1, 0x2000
    beq $v0, $zero, .L800A88B8
     andi $v0, $v1, 0x8000
    bne $v0, $zero, .L800A88B8
     nop
    lhu $v0, 0xC($a0)
    nop
    subu $v0, $a3, $v0
    addiu $v0, $v0, 0x3F
    sltiu $v0, $v0, 0x3F
    beq $v0, $zero, .L800A88B8
     ori $v0, $v1, 0x8080
    sh $v0, 0xA($a0)
    ori $v0, $zero, 0x2B
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x229
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    lui $v0, %hi(D_800AE8E0)
    lw $v0, %lo(D_800AE8E0)($v0)
    lui $v1, %hi(sub_shake_step)
    lw $v1, %lo(sub_shake_step)($v1)
    addiu $v0, $v0, -0x800
    lui $at, %hi(D_800AE8E0)
    sw $v0, %lo(D_800AE8E0)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $v1, %hi(sub_shake)
    lw $v1, %lo(sub_shake)($v1)
    sll $v0, $v0, 1
    addu $v1, $v1, $v0
    lui $at, %hi(sub_shake)
    sw $v1, %lo(sub_shake)($at)
    jal RunSoundCommand
     nop
.L800A88B8:
    lui $a2, 0x1
    lui $t0, %hi(tube_load_time)
    addiu $t0, $t0, %lo(tube_load_time)
    lui $a1, %hi(D_800AE984)
    addiu $a1, $a1, %lo(D_800AE984)
    addiu $a3, $a1, 0x10
.L800A88D0:
    lw $v1, 0x0($a1)
    nop
    srl $v0, $v1, 16
    sll $a0, $v0, 16
    beq $a0, $zero, .L800A88F8
     nop
    beq $a0, $a2, .L800A8904
     andi $v0, $v1, 0xFFFF
    j .L800A8920
     sw $v1, 0x0($a1)
.L800A88F8:
    lw $v0, 0x0($t0)
    j .L800A891C
     or $v1, $v0, $a2
.L800A8904:
    addiu $v0, $v0, -0x1
    bgtz $v0, .L800A8918
     andi $v0, $v0, 0xFFFF
    j .L800A891C
     lui $v1, 0x2
.L800A8918:
    or $v1, $v0, $a0
.L800A891C:
    sw $v1, 0x0($a1)
.L800A8920:
    addiu $a1, $a1, 0x4
    slt $v0, $a1, $a3
    bne $v0, $zero, .L800A88D0
     nop
    lw $ra, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine submar 800A8944 PlayerSubTouch
# WHAT IT DOES: Finds what the player's submarine touches and what lies ahead of it, for the warnings.
# HOW: Twelve points lie around the submarine, 64 to 128 away; each looks for a mine less than 64 below it and for
#      the ground. Six lie ahead, three of them 32 away and three as far as one frame's way: in the middle, to the
#      right and to the left. They warn of the ground and of the sea's end. When the submarine goes backwards they
#      lie behind it.
# Entry: the player's submarine. Exit: its warnings.
.section .text.PlayerSubTouch, "ax", @progbits
.globl PlayerSubTouch
PlayerSubTouch:
    addiu $sp, $sp, -0x20
    lui $a2, 0x1F80
    ori $a2, $a2, 0x10
    lui $t2, 0x1F80
    ori $t2, $t2, 0x14
    lui $a3, %hi(player_sub)
    lw $a3, %lo(player_sub)($a3)
    lui $a1, %hi(D_800AE8D4)
    lw $a1, %lo(D_800AE8D4)($a1)
    lui $t4, %hi(D_1F80002C)
    sw $s6, 0x18($sp)
    sw $s5, 0x14($sp)
    sw $s4, 0x10($sp)
    sw $s3, 0xC($sp)
    sw $s2, 0x8($sp)
    sw $s1, 0x4($sp)
    sw $s0, 0x0($sp)
    sw $a3, %lo(D_1F800000)($t4)
    lui $a3, %hi(D_800AE8D8)
    lw $a3, %lo(D_800AE8D8)($a3)
    lui $v1, 0x1F80
    lui $at, %hi(D_1F800004)
    sw $a1, %lo(D_1F800004)($at)
    lui $a1, %hi(D_800AE8F0)
    lw $a1, %lo(D_800AE8F0)($a1)
    ori $v1, $v1, 0x18
    lui $at, %hi(D_1F800008)
    sw $a3, %lo(D_1F800008)($at)
    lui $a3, %hi(D_800AE8EC)
    lw $a3, %lo(D_800AE8EC)($a3)
    lui $v0, 0x1F80
    sw $a1, 0x0($t2)
    lui $a1, %hi(D_800AE8F8)
    lw $a1, %lo(D_800AE8F8)($a1)
    ori $v0, $v0, 0x1C
    sw $a3, 0x0($a2)
    lui $a3, %hi(D_800AE8F4)
    lw $a3, %lo(D_800AE8F4)($a3)
    lui $a0, 0x1F80
    sw $a1, 0x0($v0)
    lui $a1, %hi(D_800AE900)
    lw $a1, %lo(D_800AE900)($a1)
    lh $s0, 0x0($v0)
    lui $v0, 0x1F80
    sw $a3, 0x0($v1)
    lui $a3, %hi(D_800AE8FC)
    lw $a3, %lo(D_800AE8FC)($a3)
    lh $t7, 0x0($v1)
    lui $t9, %hi(D_1F80001A)
    lh $t9, %lo(D_1F80001A)($t9)
    ori $v0, $v0, 0x24
    sw $a1, 0x0($v0)
    lui $t3, %hi(D_800AE97C)
    lw $t3, %lo(D_800AE97C)($t3)
    lh $t8, 0x0($v0)
    ori $a0, $a0, 0x20
    lui $at, %hi(D_1F80002C)
    sw $zero, %lo(D_1F80002C)($at)
    addu $v0, $t8, $s0
    lui $at, %hi(D_1F800028)
    sw $t3, %lo(D_1F800028)($at)
    sw $a3, 0x0($a0)
    lui $at, %hi(D_1F800038)
    sw $v0, %lo(D_1F800038)($at)
    subu $v0, $t8, $s0
    subu $v1, $zero, $t8
    lui $at, %hi(D_1F800058)
    sw $v0, %lo(D_1F800058)($at)
    lh $t5, 0x0($a0)
    lui $t6, %hi(D_1F800022)
    lh $t6, %lo(D_1F800022)($t6)
    addu $v0, $t5, $t7
    lui $at, %hi(D_1F800030)
    sw $v0, %lo(D_1F800030)($at)
    addu $v0, $t6, $t9
    lui $at, %hi(D_1F800034)
    sw $v0, %lo(D_1F800034)($at)
    subu $v0, $t5, $t7
    lui $at, %hi(D_1F800050)
    sw $v0, %lo(D_1F800050)($at)
    subu $v0, $t6, $t9
    subu $a1, $zero, $t5
    lui $at, %hi(D_1F800054)
    sw $v0, %lo(D_1F800054)($at)
    subu $v0, $a1, $t7
    addu $t1, $a1, $t7
    subu $a0, $zero, $t6
    subu $a3, $a0, $t9
    addu $t0, $a0, $t9
    lui $at, %hi(D_1F800070)
    sw $v0, %lo(D_1F800070)($at)
    subu $v0, $v1, $s0
    lh $t7, 0x0($a2)
    addu $a2, $v1, $s0
    lui $t9, %hi(D_1F800012)
    lh $t9, %lo(D_1F800012)($t9)
    lh $s0, 0x0($t2)
    lui $at, %hi(D_1F800078)
    sw $v0, %lo(D_1F800078)($at)
    sll $v0, $t5, 1
    lui $at, %hi(D_1F8000D0)
    sw $v0, %lo(D_1F8000D0)($at)
    sll $v0, $t6, 1
    lui $at, %hi(D_1F8000D4)
    sw $v0, %lo(D_1F8000D4)($at)
    sll $v0, $t8, 1
    lui $at, %hi(D_1F8000D8)
    sw $v0, %lo(D_1F8000D8)($at)
    sll $v0, $a1, 1
    lui $at, %hi(D_1F800110)
    sw $v0, %lo(D_1F800110)($at)
    sll $v0, $a0, 1
    lui $at, %hi(D_1F800114)
    sw $v0, %lo(D_1F800114)($at)
    sll $v0, $v1, 1
    lui $at, %hi(D_1F800074)
    sw $a3, %lo(D_1F800074)($at)
    lui $at, %hi(D_1F800090)
    sw $t1, %lo(D_1F800090)($at)
    lui $at, %hi(D_1F800094)
    sw $t0, %lo(D_1F800094)($at)
    lui $at, %hi(D_1F800098)
    sw $a2, %lo(D_1F800098)($at)
    lui $at, %hi(D_1F8000B0)
    sw $t5, %lo(D_1F8000B0)($at)
    lui $at, %hi(D_1F8000B4)
    sw $t6, %lo(D_1F8000B4)($at)
    lui $at, %hi(D_1F8000B8)
    sw $t8, %lo(D_1F8000B8)($at)
    lui $at, %hi(D_1F8000F0)
    sw $a1, %lo(D_1F8000F0)($at)
    lui $at, %hi(D_1F8000F4)
    sw $a0, %lo(D_1F8000F4)($at)
    lui $at, %hi(D_1F8000F8)
    sw $v1, %lo(D_1F8000F8)($at)
    lui $at, %hi(D_1F800118)
    sw $v0, %lo(D_1F800118)($at)
    addu $a2, $t5, $t7
    addu $a3, $t6, $t9
    addu $t0, $t8, $s0
    subu $t1, $t5, $t7
    subu $t2, $t6, $t9
    subu $s1, $t8, $s0
    addu $v0, $a1, $t7
    lui $at, %hi(D_1F800130)
    sw $a2, %lo(D_1F800130)($at)
    lui $at, %hi(D_1F800134)
    sw $a3, %lo(D_1F800134)($at)
    lui $at, %hi(D_1F800138)
    sw $t0, %lo(D_1F800138)($at)
    lui $at, %hi(D_1F800150)
    sw $t1, %lo(D_1F800150)($at)
    lui $at, %hi(D_1F800154)
    sw $t2, %lo(D_1F800154)($at)
    lui $at, %hi(D_1F800158)
    sw $s1, %lo(D_1F800158)($at)
    lui $at, %hi(D_1F800170)
    sw $v0, %lo(D_1F800170)($at)
    addu $v0, $a0, $t9
    lui $at, %hi(D_1F800174)
    sw $v0, %lo(D_1F800174)($at)
    addu $v0, $v1, $s0
    subu $a1, $a1, $t7
    subu $a0, $a0, $t9
    subu $v1, $v1, $s0
    lui $at, %hi(D_1F800178)
    sw $v0, %lo(D_1F800178)($at)
    lui $at, %hi(D_1F800190)
    sw $a1, %lo(D_1F800190)($at)
    lui $at, %hi(D_1F800194)
    sw $a0, %lo(D_1F800194)($at)
    lui $at, %hi(D_1F800198)
    sw $v1, %lo(D_1F800198)($at)
    bltz $t3, .L800A8C64
     sll $v0, $t5, 5
    lui $at, %hi(D_1F8001B0)
    sw $v0, %lo(D_1F8001B0)($at)
    sll $v0, $t6, 5
    lui $at, %hi(D_1F8001B4)
    sw $v0, %lo(D_1F8001B4)($at)
    sll $v0, $t8, 5
    lui $at, %hi(D_1F8001B8)
    sw $v0, %lo(D_1F8001B8)($at)
    sll $v0, $a2, 5
    lui $at, %hi(D_1F8001D0)
    sw $v0, %lo(D_1F8001D0)($at)
    sll $v0, $a3, 5
    lui $at, %hi(D_1F8001D4)
    sw $v0, %lo(D_1F8001D4)($at)
    sll $v0, $t0, 5
    lui $at, %hi(D_1F8001D8)
    sw $v0, %lo(D_1F8001D8)($at)
    sll $v0, $t1, 5
    lui $at, %hi(D_1F8001F0)
    sw $v0, %lo(D_1F8001F0)($at)
    sll $v0, $t2, 5
    lui $at, %hi(D_1F8001F4)
    sw $v0, %lo(D_1F8001F4)($at)
    j .L800A8CE8
     sll $v0, $s1, 5
.L800A8C64:
    subu $v0, $zero, $v0
    lui $at, %hi(D_1F8001B0)
    sw $v0, %lo(D_1F8001B0)($at)
    sll $v0, $t6, 5
    subu $v0, $zero, $v0
    lui $at, %hi(D_1F8001B4)
    sw $v0, %lo(D_1F8001B4)($at)
    sll $v0, $t8, 5
    subu $v0, $zero, $v0
    lui $at, %hi(D_1F8001B8)
    sw $v0, %lo(D_1F8001B8)($at)
    sll $v0, $a2, 5
    subu $v0, $zero, $v0
    lui $at, %hi(D_1F8001D0)
    sw $v0, %lo(D_1F8001D0)($at)
    sll $v0, $a3, 5
    subu $v0, $zero, $v0
    lui $at, %hi(D_1F8001D4)
    sw $v0, %lo(D_1F8001D4)($at)
    sll $v0, $t0, 5
    subu $v0, $zero, $v0
    lui $at, %hi(D_1F8001D8)
    sw $v0, %lo(D_1F8001D8)($at)
    sll $v0, $t1, 5
    subu $v0, $zero, $v0
    lui $at, %hi(D_1F8001F0)
    sw $v0, %lo(D_1F8001F0)($at)
    sll $v0, $t2, 5
    subu $v0, $zero, $v0
    lui $at, %hi(D_1F8001F4)
    sw $v0, %lo(D_1F8001F4)($at)
    sll $v0, $s1, 5
    subu $v0, $zero, $v0
.L800A8CE8:
    lui $at, %hi(D_1F8001F8)
    sw $v0, %lo(D_1F8001F8)($at)
    lui $a0, %hi(D_800AE97C)
    lw $a0, %lo(D_800AE97C)($a0)
    nop
    mult $t5, $a0
    mflo $s6
    mult $t6, $a0
    mflo $t1
    mult $t8, $a0
    mflo $t2
    addu $v0, $t5, $t7
    mult $v0, $a0
    mflo $s1
    addu $v0, $t6, $t9
    mult $v0, $a0
    mflo $s2
    addu $v0, $t8, $s0
    mult $v0, $a0
    addiu $a3, $t4, %lo(D_1F800030)
    ori $s4, $zero, 0x800
    addiu $s3, $t4, %lo(D_1F800190)
    subu $v1, $t5, $t7
    ori $v0, $zero, 0x400
    sw $v0, %lo(D_1F8000A8)($t4)
    sw $v0, %lo(D_1F800088)($t4)
    mflo $t3
    sw $v0, %lo(D_1F800068)($t4)
    sw $v0, %lo(D_1F800048)($t4)
    mult $v1, $a0
    ori $v0, $zero, 0x500
    sw $v0, %lo(D_1F8001A8)($t4)
    sw $v0, %lo(D_1F800188)($t4)
    sw $v0, %lo(D_1F800168)($t4)
    sw $v0, %lo(D_1F800148)($t4)
    sw $v0, %lo(D_1F800128)($t4)
    sw $v0, %lo(D_1F800108)($t4)
    sw $v0, %lo(D_1F8000E8)($t4)
    sw $v0, %lo(D_1F8000C8)($t4)
    ori $v0, $zero, 0x1
    sw $v0, %lo(D_1F8001C8)($t4)
    mflo $t0
    sw $v0, %lo(D_1F800228)($t4)
    subu $v0, $t6, $t9
    mult $v0, $a0
    addiu $a2, $t4, %lo(D_1F800040)
    ori $v1, $zero, 0x8
    sw $v1, %lo(D_1F8001E8)($t4)
    sw $v1, %lo(D_1F800248)($t4)
    sra $v1, $t2, 12
    ori $v0, $zero, 0x4
    sw $v0, %lo(D_1F800208)($t4)
    sw $v0, %lo(D_1F800268)($t4)
    sra $v0, $s6, 12
    sw $v0, %lo(D_1F800210)($t4)
    sra $v0, $t1, 12
    mflo $a1
    sw $v0, %lo(D_1F800214)($t4)
    subu $v0, $t8, $s0
    mult $v0, $a0
    sw $v1, %lo(D_1F800218)($t4)
    sra $v0, $s1, 12
    sw $v0, %lo(D_1F800230)($t4)
    sra $v0, $s2, 12
    sw $v0, %lo(D_1F800234)($t4)
    sra $v0, $t3, 12
    sw $v0, %lo(D_1F800238)($t4)
    sra $v0, $t0, 12
    sw $v0, %lo(D_1F800250)($t4)
    sra $v0, $a1, 12
    sw $v0, %lo(D_1F800254)($t4)
    mflo $a0
    sra $v0, $a0, 12
    sw $v0, %lo(D_1F800258)($t4)
.L800A8E10:
    lw $v0, 0x0($a3)
    lw $v1, %lo(D_1F800000)($t4)
    sll $v0, $v0, 6
    addu $v0, $v0, $v1
    sra $a0, $v0, 12
    lw $v0, -0x8($a2)
    lw $v1, %lo(D_1F800008)($t4)
    sll $v0, $v0, 6
    addu $v0, $v0, $v1
    sra $v1, $v0, 12
    addiu $v0, $a0, 0x800
    bgez $v0, .L800A8E48
     nop
    addiu $v0, $a0, 0x83F
.L800A8E48:
    sra $a0, $v0, 6
    bgez $a0, .L800A8E58
     addu $v0, $a0, $zero
    addu $v0, $zero, $zero
.L800A8E58:
    addu $a0, $v0, $zero
    slti $v0, $a0, 0x40
    beq $v0, $zero, .L800A8E6C
     ori $a1, $zero, 0x3F
    addu $a1, $a0, $zero
.L800A8E6C:
    subu $v0, $s4, $v1
    bgez $v0, .L800A8E7C
     addu $a0, $a1, $zero
    addiu $v0, $v0, 0x3F
.L800A8E7C:
    sra $v1, $v0, 6
    bgez $v1, .L800A8E8C
     addu $v0, $v1, $zero
    addu $v0, $zero, $zero
.L800A8E8C:
    addu $v1, $v0, $zero
    slti $v0, $v1, 0x40
    beq $v0, $zero, .L800A8EA0
     ori $a1, $zero, 0x3F
    addu $a1, $v1, $zero
.L800A8EA0:
    addiu $a3, $a3, 0x20
    sll $v0, $a1, 6
    addu $v0, $v0, $a0
    sw $v0, 0x4($a2)
    lw $v0, -0xC($a2)
    lw $v1, %lo(D_1F800004)($t4)
    sll $v0, $v0, 6
    addu $v0, $v0, $v1
    sra $v0, $v0, 12
    sw $v0, 0x0($a2)
    sltu $v0, $s3, $a3
    beq $v0, $zero, .L800A8E10
     addiu $a2, $a2, 0x20
    lui $a2, %hi(sea_cells)
    addiu $a2, $a2, %lo(sea_cells)
    addiu $a0, $t4, %lo(D_1F800048)
    addiu $a3, $t4, %lo(D_1F8001A8)
.L800A8EE4:
    lw $v0, -0x4($a0)
    nop
    sll $v0, $v0, 4
    addu $a1, $v0, $a2
    lhu $v1, 0xA($a1)
    nop
    andi $v0, $v1, 0x2000
    beq $v0, $zero, .L800A8F4C
     andi $v0, $v1, 0x1000
    beq $v0, $zero, .L800A8F4C
     andi $v0, $v1, 0x8000
    bne $v0, $zero, .L800A8F4C
     nop
    lhu $v1, 0xC($a1)
    lw $v0, -0x8($a0)
    nop
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x3F
    sltiu $v0, $v0, 0x3F
    beq $v0, $zero, .L800A8F4C
     nop
    lw $v0, 0x0($a0)
    lw $v1, %lo(D_1F80002C)($t4)
    andi $v0, $v0, 0x400
    or $v1, $v1, $v0
    sw $v1, %lo(D_1F80002C)($t4)
.L800A8F4C:
    lw $v0, -0x4($a0)
    lw $v1, -0x8($a0)
    sll $v0, $v0, 4
    addu $v0, $v0, $a2
    lhu $v0, 0xE($v0)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A8F84
     nop
    lw $v0, 0x0($a0)
    lw $v1, %lo(D_1F80002C)($t4)
    andi $v0, $v0, 0x100
    or $v1, $v1, $v0
    sw $v1, %lo(D_1F80002C)($t4)
.L800A8F84:
    addiu $a0, $a0, 0x20
    sltu $v0, $a3, $a0
    beq $v0, $zero, .L800A8EE4
     nop
    addiu $a3, $t4, %lo(D_1F8001B0)
    addiu $a2, $t4, %lo(D_1F8001C8)
.L800A8F9C:
    lw $v1, 0x0($a3)
    lw $v0, %lo(D_1F800000)($t4)
    lw $a0, %lo(D_1F800008)($t4)
    addu $v1, $v1, $v0
    lw $v0, -0x10($a2)
    sra $a1, $v1, 12
    addu $v0, $v0, $a0
    sra $a0, $v0, 12
    addiu $v0, $a1, 0x800
    bgez $v0, .L800A8FCC
     nop
    addiu $v0, $a1, 0x83F
.L800A8FCC:
    sra $a1, $v0, 6
    bgez $a1, .L800A8FF0
     slti $v0, $a1, 0x40
    lw $v0, %lo(D_1F80002C)($t4)
    lw $v1, 0x0($a2)
    addu $a1, $zero, $zero
    or $v0, $v0, $v1
    sw $v0, %lo(D_1F80002C)($t4)
    slti $v0, $a1, 0x40
.L800A8FF0:
    bne $v0, $zero, .L800A9010
     ori $v0, $zero, 0x800
    lw $v0, %lo(D_1F80002C)($t4)
    lw $v1, 0x0($a2)
    ori $a1, $zero, 0x3F
    or $v0, $v0, $v1
    sw $v0, %lo(D_1F80002C)($t4)
    ori $v0, $zero, 0x800
.L800A9010:
    subu $v0, $v0, $a0
    bgez $v0, .L800A9024
     sra $a0, $v0, 6
    addiu $v0, $v0, 0x3F
    sra $a0, $v0, 6
.L800A9024:
    bgez $a0, .L800A9044
     slti $v0, $a0, 0x40
    lw $v0, %lo(D_1F80002C)($t4)
    lw $v1, 0x0($a2)
    addu $a0, $zero, $zero
    or $v0, $v0, $v1
    sw $v0, %lo(D_1F80002C)($t4)
    slti $v0, $a0, 0x40
.L800A9044:
    bne $v0, $zero, .L800A9064
     sll $v0, $a0, 6
    lw $v0, %lo(D_1F80002C)($t4)
    lw $v1, 0x0($a2)
    ori $a0, $zero, 0x3F
    or $v0, $v0, $v1
    sw $v0, %lo(D_1F80002C)($t4)
    sll $v0, $a0, 6
.L800A9064:
    addu $v0, $v0, $a1
    sw $v0, -0x4($a2)
    lw $v0, -0x14($a2)
    lw $v1, %lo(D_1F800004)($t4)
    nop
    addu $v0, $v0, $v1
    lw $v1, -0x4($a2)
    sra $v0, $v0, 12
    sw $v0, -0x8($a2)
    sll $v1, $v1, 4
    lui $at, %hi(D_800B5F5A)
    addiu $at, $at, %lo(D_800B5F5A)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    nop
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800A90D8
     nop
    lw $v0, %lo(D_1F800004)($t4)
    nop
    sra $v0, $v0, 12
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800A90D8
     nop
    lw $v0, %lo(D_1F80002C)($t4)
    lw $v1, 0x0($a2)
    nop
    or $v0, $v0, $v1
    sw $v0, %lo(D_1F80002C)($t4)
.L800A90D8:
    addiu $a3, $a3, 0x20
    addiu $v0, $t4, %lo(D_1F800250)
    sltu $v0, $v0, $a3
    beq $v0, $zero, .L800A8F9C
     addiu $a2, $a2, 0x20
    lui $v0, %hi(D_800AE96C)
    lw $v0, %lo(D_800AE96C)($v0)
    lw $v1, %lo(D_1F80002C)($t4)
    nop
    or $v0, $v0, $v1
    lui $at, %hi(D_800AE96C)
    sw $v0, %lo(D_800AE96C)($at)
    lw $s6, 0x18($sp)
    lw $s5, 0x14($sp)
    lw $s4, 0x10($sp)
    lw $s3, 0xC($sp)
    lw $s2, 0x8($sp)
    lw $s1, 0x4($sp)
    lw $s0, 0x0($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
