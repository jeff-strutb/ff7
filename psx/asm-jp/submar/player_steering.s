# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine submar 800A76C8 SteerPlayerSub
# WHAT IT DOES: Reads the buttons for the player's submarine: speed, height, direction, torpedoes and views.
# HOW: The throttle has 17 steps that stay and one more at each end for as long as the button is held. When the way
#      ahead is blocked the submarine turns by itself, away from the side that is blocked too, or as it turned last.
#      The submarine, the camera and the course each keep angles of their own. The wheel moves by one a frame, goes
#      back to the middle by itself and leans the submarine through four tables. Two buttons change the view.
# Entry: the buttons. Exit: the player's submarine; the view is on its way while it changes.
.section .text.SteerPlayerSub, "ax", @progbits
.globl SteerPlayerSub
SteerPlayerSub:
    lui $a3, %hi(sub_buttons_repeated)
    lhu $a3, %lo(sub_buttons_repeated)($a3)
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_800AE978)
    addiu $s0, $s0, %lo(D_800AE978)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    lw $v1, 0x0($s0)
    andi $v0, $a3, 0x10
    beq $v0, $zero, .L800A76FC
     andi $v0, $a3, 0x40
    addiu $v1, $v1, 0x1
.L800A76FC:
    beq $v0, $zero, .L800A770C
     slti $v0, $v1, 0x12
    addiu $v1, $v1, -0x1
    slti $v0, $v1, 0x12
.L800A770C:
    bne $v0, $zero, .L800A7718
     nop
    ori $v1, $zero, 0x11
.L800A7718:
    bgtz $v1, .L800A7728
     sll $v0, $v1, 2
    ori $v1, $zero, 0x1
    sll $v0, $v1, 2
.L800A7728:
    sw $v1, 0x0($s0)
    lui $at, %hi(player_sub_speeds)
    addiu $at, $at, %lo(player_sub_speeds)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    lui $at, %hi(D_800AE97C)
    sw $v0, %lo(D_800AE97C)($at)
    andi $v0, $a3, 0x80
    beq $v0, $zero, .L800A775C
     nop
    jal FirePlayerTorpedo
     nop
.L800A775C:
    lui $a3, %hi(sub_buttons)
    lhu $a3, %lo(sub_buttons)($a3)
    lw $v1, 0x0($s0)
    andi $v0, $a3, 0x10
    beq $v0, $zero, .L800A7780
     ori $v0, $zero, 0x11
    bne $v1, $v0, .L800A7784
     andi $v0, $a3, 0x40
    ori $v1, $zero, 0x12
.L800A7780:
    andi $v0, $a3, 0x40
.L800A7784:
    beq $v0, $zero, .L800A7798
     ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A779C
     sll $v0, $v1, 2
    addu $v1, $zero, $zero
.L800A7798:
    sll $v0, $v1, 2
.L800A779C:
    lui $at, %hi(D_800AE978)
    sw $v1, %lo(D_800AE978)($at)
    lui $at, %hi(player_sub_speeds)
    addiu $at, $at, %lo(player_sub_speeds)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    lui $at, %hi(D_800AE97C)
    sw $v0, %lo(D_800AE97C)($at)
    andi $v0, $a3, 0x2000
    beq $v0, $zero, .L800A77DC
     ori $v0, $zero, 0x1
    lui $at, %hi(D_800AE974)
    sw $v0, %lo(D_800AE974)($at)
    j .L800A78AC
     nop
.L800A77DC:
    andi $v0, $a3, 0x8000
    bne $v0, $zero, .L800A784C
     ori $v0, $zero, 0x2
    lui $v1, %hi(D_800AE96C)
    lw $v1, %lo(D_800AE96C)($v1)
    nop
    andi $v0, $v1, 0x1
    beq $v0, $zero, .L800A78A4
     nop
    lui $v0, %hi(D_800AE970)
    lw $v0, %lo(D_800AE970)($v0)
    nop
    bne $v0, $zero, .L800A7878
     ori $v0, $zero, 0x1
    ori $a0, $zero, 0x1
    lui $at, %hi(D_800AE970)
    sw $a0, %lo(D_800AE970)($at)
    andi $v1, $v1, 0xC
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L800A7840
     ori $v0, $zero, 0x8
    lui $at, %hi(D_800AE974)
    sw $a0, %lo(D_800AE974)($at)
    j .L800A78AC
     ori $a3, $a3, 0x2000
.L800A7840:
    bne $v1, $v0, .L800A785C
     ori $v0, $zero, 0x2
    ori $a3, $a3, 0x8000
.L800A784C:
    lui $at, %hi(D_800AE974)
    sw $v0, %lo(D_800AE974)($at)
    j .L800A78AC
     nop
.L800A785C:
    lui $v1, %hi(D_800AE974)
    lw $v1, %lo(D_800AE974)($v1)
    nop
    beq $v1, $a0, .L800A788C
     nop
    j .L800A7894
     nop
.L800A7878:
    lui $v1, %hi(D_800AE974)
    lw $v1, %lo(D_800AE974)($v1)
    nop
    bne $v1, $v0, .L800A7894
     ori $v0, $zero, 0x2
.L800A788C:
    j .L800A78AC
     ori $a3, $a3, 0x2000
.L800A7894:
    bne $v1, $v0, .L800A78AC
     nop
    j .L800A78AC
     ori $a3, $a3, 0x8000
.L800A78A4:
    lui $at, %hi(D_800AE970)
    sw $zero, %lo(D_800AE970)($at)
.L800A78AC:
    lui $t0, %hi(D_800AE8D4)
    addiu $t0, $t0, %lo(D_800AE8D4)
    lw $v1, 0x0($t0)
    andi $v0, $a3, 0x4
    beq $v0, $zero, .L800A78C8
     andi $v0, $a3, 0x1
    addiu $v1, $v1, -0x1000
.L800A78C8:
    beq $v0, $zero, .L800A78D4
     nop
    addiu $v1, $v1, 0x1000
.L800A78D4:
    lui $a0, %hi(D_800B1E64)
    lw $a0, %lo(D_800B1E64)($a0)
    nop
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800A78F0
     lui $v0, 0x40
    addu $v1, $a0, $zero
.L800A78F0:
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A7900
     nop
    lui $v1, 0x40
.L800A7900:
    lw $v0, 0x8C($t0)
    nop
    sll $v0, $v0, 4
    lui $at, %hi(D_800B5F5A)
    addiu $at, $at, %lo(D_800B5F5A)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sll $v0, $v0, 12
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800A7934
     addiu $t5, $t0, 0x8C
    sw $v1, 0x0($t0)
.L800A7934:
    andi $t4, $a3, 0x1000
    lui $a2, %hi(D_800AE8E4)
    lhu $a2, %lo(D_800AE8E4)($a2)
    lui $v1, %hi(D_800AE8E6)
    lhu $v1, %lo(D_800AE8E6)($v1)
    beq $t4, $zero, .L800A7954
     andi $t3, $a3, 0x4000
    addiu $a2, $a2, -0x10
.L800A7954:
    beq $t3, $zero, .L800A7960
     andi $t2, $a3, 0x2000
    addiu $a2, $a2, 0x10
.L800A7960:
    beq $t2, $zero, .L800A796C
     andi $t1, $a3, 0x8000
    addiu $v1, $v1, 0x20
.L800A796C:
    beq $t1, $zero, .L800A7978
     sll $v0, $a2, 16
    addiu $v1, $v1, -0x20
.L800A7978:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x201
    bne $v0, $zero, .L800A7990
     sll $v0, $a2, 16
    ori $a2, $zero, 0x200
    sll $v0, $a2, 16
.L800A7990:
    sra $v0, $v0, 16
    slti $v0, $v0, -0x200
    beq $v0, $zero, .L800A79A4
     sll $v0, $v1, 16
    addiu $a2, $zero, -0x200
.L800A79A4:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x801
    bne $v0, $zero, .L800A79BC
     sll $v0, $v1, 16
    addiu $v1, $v1, -0x1000
    sll $v0, $v1, 16
.L800A79BC:
    sra $v0, $v0, 16
    slti $v0, $v0, -0x800
    beq $v0, $zero, .L800A79D0
     nop
    addiu $v1, $v1, 0x1000
.L800A79D0:
    lhu $a1, 0x48($t0)
    lhu $a0, 0x4A($t0)
    sh $a2, 0x10($t0)
    sh $v1, 0x12($t0)
    beq $t4, $zero, .L800A79EC
     addiu $t0, $t0, -0x4
    addiu $a1, $a1, -0x10
.L800A79EC:
    beq $t3, $zero, .L800A79F8
     nop
    addiu $a1, $a1, 0x10
.L800A79F8:
    beq $t2, $zero, .L800A7A04
     nop
    addiu $a0, $a0, 0x20
.L800A7A04:
    beq $t1, $zero, .L800A7A10
     sll $v0, $a1, 16
    addiu $a0, $a0, -0x20
.L800A7A10:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x201
    bne $v0, $zero, .L800A7A28
     sll $v0, $a1, 16
    ori $a1, $zero, 0x200
    sll $v0, $a1, 16
.L800A7A28:
    sra $v0, $v0, 16
    slti $v0, $v0, -0x200
    beq $v0, $zero, .L800A7A3C
     sll $v0, $a0, 16
    addiu $a1, $zero, -0x200
.L800A7A3C:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x801
    bne $v0, $zero, .L800A7A54
     sll $v0, $a0, 16
    addiu $a0, $a0, -0x1000
    sll $v0, $a0, 16
.L800A7A54:
    sra $v0, $v0, 16
    slti $v0, $v0, -0x800
    beq $v0, $zero, .L800A7A68
     nop
    addiu $a0, $a0, 0x1000
.L800A7A68:
    lhu $v1, -0x32($t5)
    andi $v0, $a3, 0x2000
    sh $a1, -0x44($t5)
    beq $v0, $zero, .L800A7A80
     sh $a0, -0x42($t5)
    addiu $v1, $v1, 0x20
.L800A7A80:
    andi $v0, $a3, 0x8000
    beq $v0, $zero, .L800A7A94
     sll $v0, $v1, 16
    addiu $v1, $v1, -0x20
    sll $v0, $v1, 16
.L800A7A94:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x801
    bne $v0, $zero, .L800A7AAC
     sll $v0, $v1, 16
    addiu $v1, $v1, -0x1000
    sll $v0, $v1, 16
.L800A7AAC:
    sra $v0, $v0, 16
    slti $v0, $v0, -0x800
    beq $v0, $zero, .L800A7AC0
     nop
    addiu $v1, $v1, 0x1000
.L800A7AC0:
    lhu $a0, 0x34($t0)
    lhu $a1, 0x36($t0)
    lhu $a2, 0x38($t0)
    lw $v0, 0x94($t0)
    nop
    beq $v0, $zero, .L800A7AEC
     sh $v1, -0x32($t5)
    lw $v1, 0xA8($t0)
    ori $v0, $zero, 0x9
    bne $v1, $v0, .L800A7AF4
     andi $v0, $a3, 0x1000
.L800A7AEC:
    andi $a3, $a3, 0xFFF
    andi $v0, $a3, 0x1000
.L800A7AF4:
    bne $v0, $zero, .L800A7B24
     andi $v0, $a3, 0x4000
    beq $v0, $zero, .L800A7B0C
     sll $v0, $a0, 16
    j .L800A7B28
     addiu $a0, $a0, -0x1
.L800A7B0C:
    blez $v0, .L800A7B1C
     sll $v0, $a0, 16
    addiu $a0, $a0, -0x1
    sll $v0, $a0, 16
.L800A7B1C:
    bgez $v0, .L800A7B2C
     andi $v0, $a3, 0x2000
.L800A7B24:
    addiu $a0, $a0, 0x1
.L800A7B28:
    andi $v0, $a3, 0x2000
.L800A7B2C:
    beq $v0, $zero, .L800A7B3C
     andi $v0, $a3, 0x8000
    j .L800A7B84
     addiu $a1, $a1, -0x1
.L800A7B3C:
    beq $v0, $zero, .L800A7B50
     sll $v0, $a1, 16
    addiu $a1, $a1, 0x1
    j .L800A7B88
     addiu $a2, $a2, -0x1
.L800A7B50:
    blez $v0, .L800A7B60
     sll $v0, $a1, 16
    addiu $a1, $a1, -0x1
    sll $v0, $a1, 16
.L800A7B60:
    bgez $v0, .L800A7B6C
     sll $v0, $a2, 16
    addiu $a1, $a1, 0x1
.L800A7B6C:
    blez $v0, .L800A7B7C
     sll $v0, $a2, 16
    addiu $a2, $a2, -0x1
    sll $v0, $a2, 16
.L800A7B7C:
    bgez $v0, .L800A7B8C
     sll $v0, $a0, 16
.L800A7B84:
    addiu $a2, $a2, 0x1
.L800A7B88:
    sll $v0, $a0, 16
.L800A7B8C:
    sra $v0, $v0, 16
    slti $v0, $v0, -0x10
    beq $v0, $zero, .L800A7BA0
     sll $v0, $a1, 16
    addiu $a0, $zero, -0x10
.L800A7BA0:
    sra $v0, $v0, 16
    slti $v0, $v0, -0x10
    beq $v0, $zero, .L800A7BB4
     sll $v0, $a2, 16
    addiu $a1, $zero, -0x10
.L800A7BB4:
    sra $v0, $v0, 16
    slti $v0, $v0, -0x10
    beq $v0, $zero, .L800A7BC8
     sll $v0, $a0, 16
    addiu $a2, $zero, -0x10
.L800A7BC8:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x11
    bne $v0, $zero, .L800A7BDC
     sll $v0, $a1, 16
    ori $a0, $zero, 0x10
.L800A7BDC:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x11
    bne $v0, $zero, .L800A7BF0
     sll $v0, $a2, 16
    ori $a1, $zero, 0x10
.L800A7BF0:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x11
    bne $v0, $zero, .L800A7C04
     nop
    ori $a2, $zero, 0x10
.L800A7C04:
    lui $s1, %hi(player_sub)
    addiu $s1, $s1, %lo(player_sub)
    sll $v0, $a0, 16
    lw $s0, 0x6C($s1)
    sra $v0, $v0, 15
    lui $at, %hi(D_800AE904)
    sh $a0, %lo(D_800AE904)($at)
    lui $at, %hi(D_800AE906)
    sh $a1, %lo(D_800AE906)($at)
    lui $at, %hi(D_800AE908)
    sh $a2, %lo(D_800AE908)($at)
    lui $at, %hi(player_sub_pitch_rates)
    addiu $at, $at, %lo(player_sub_pitch_rates)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    lui $a3, %hi(sub_buttons_pressed)
    lhu $a3, %lo(sub_buttons_pressed)($a3)
    lui $at, %hi(D_800AE90C)
    sh $v0, %lo(D_800AE90C)($at)
    sll $v0, $a1, 16
    sra $v0, $v0, 15
    lui $at, %hi(player_sub_turn_rates)
    addiu $at, $at, %lo(player_sub_turn_rates)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_800AE90E)
    sh $v0, %lo(D_800AE90E)($at)
    sll $v0, $a2, 16
    sra $v0, $v0, 15
    lui $at, %hi(player_sub_roll_rates)
    addiu $at, $at, %lo(player_sub_roll_rates)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(D_800AE910)
    sh $v1, %lo(D_800AE910)($at)
    lui $at, %hi(player_sub_roll_angles)
    addiu $at, $at, %lo(player_sub_roll_angles)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_800AE8E8)
    sh $v0, %lo(D_800AE8E8)($at)
    andi $v0, $a3, 0x2
    beq $v0, $zero, .L800A7CF0
     andi $v0, $a3, 0x8
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x4
    bne $v0, $zero, .L800A7CD4
     nop
    addu $s0, $zero, $zero
.L800A7CD4:
    jal StartSubViewChange
     addu $a0, $s0, $zero
    ori $v0, $zero, 0x1
    lui $at, %hi(D_801BA344)
    sw $v0, %lo(D_801BA344)($at)
    j .L800A7D2C
     sw $s0, 0x6C($s1)
.L800A7CF0:
    beq $v0, $zero, .L800A7D2C
     ori $s1, $zero, 0x1
    lui $v0, %hi(D_800AE940)
    lw $v0, %lo(D_800AE940)($v0)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(D_800AE940)
    sw $v0, %lo(D_800AE940)($at)
    bne $v0, $s1, .L800A7D1C
     nop
    ori $s0, $zero, 0x4
.L800A7D1C:
    jal StartSubViewChange
     addu $a0, $s0, $zero
    lui $at, %hi(D_801BA344)
    sw $s1, %lo(D_801BA344)($at)
.L800A7D2C:
    lui $v0, %hi(D_801BA344)
    lw $v0, %lo(D_801BA344)($v0)
    nop
    beq $v0, $zero, .L800A7D48
     nop
    jal MoveSubView
     nop
.L800A7D48:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine submar 800A7D60 StartSubViewChange
# WHAT IT DOES: Starts the change to another view.
# HOW: For the angles, the camera's distance and the length of the view the start, the end and the way between are
#      kept. The tilt of the camera goes into the start when one of the two views follows it and the other does not.
#      What else belongs to the view is taken over at once: where torpedoes start and what the sonar does.
# Entry: the view, 0 to 4. Exit: sub_view_change.
.section .text.StartSubViewChange, "ax", @progbits
.globl StartSubViewChange
StartSubViewChange:
    lui $v0, %hi(D_800AE968)
    lw $v0, %lo(D_800AE968)($v0)
    lui $a1, %hi(D_800AE914)
    lh $a1, %lo(D_800AE914)($a1)
    bne $v0, $zero, .L800A7DAC
     sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    lui $at, %hi(D_800AE7F4)
    addiu $at, $at, %lo(D_800AE7F4)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800A7DE4
     sll $v0, $a0, 1
    lui $v0, %hi(D_800AE91C)
    lh $v0, %lo(D_800AE91C)($v0)
    j .L800A7DE0
     addu $a1, $a1, $v0
.L800A7DAC:
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    lui $at, %hi(D_800AE7F4)
    addiu $at, $at, %lo(D_800AE7F4)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800A7DE4
     sll $v0, $a0, 1
    lui $v0, %hi(D_800AE91C)
    lh $v0, %lo(D_800AE91C)($v0)
    nop
    subu $a1, $a1, $v0
.L800A7DE0:
    sll $v0, $a0, 1
.L800A7DE4:
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    lui $v1, %hi(sub_views)
    addiu $v1, $v1, %lo(sub_views)
    addu $a2, $v0, $v1
    addiu $v0, $a1, 0x1000
    lui $at, %hi(sub_view_change)
    sh $a1, %lo(sub_view_change)($at)
    lh $a0, 0x0($a2)
    andi $v0, $v0, 0xFFF
    addiu $v1, $a0, 0x1000
    andi $v1, $v1, 0xFFF
    subu $v1, $v1, $v0
    slti $v0, $v1, 0x801
    lui $at, %hi(D_801BA314)
    sh $a0, %lo(D_801BA314)($at)
    bne $v0, $zero, .L800A7E34
     slti $v0, $v1, -0x800
    addiu $v1, $v1, -0x1000
    slti $v0, $v1, -0x800
.L800A7E34:
    beq $v0, $zero, .L800A7E40
     nop
    addiu $v1, $v1, 0x1000
.L800A7E40:
    lui $a1, %hi(D_800AE916)
    lh $a1, %lo(D_800AE916)($a1)
    lui $at, %hi(D_801BA31C)
    sh $v1, %lo(D_801BA31C)($at)
    addiu $v1, $a1, 0x1000
    lui $at, %hi(D_801BA30E)
    sh $a1, %lo(D_801BA30E)($at)
    lh $a0, 0x2($a2)
    andi $v1, $v1, 0xFFF
    addiu $v0, $a0, 0x1000
    andi $v0, $v0, 0xFFF
    subu $v1, $v0, $v1
    slti $v0, $v1, 0x801
    lui $at, %hi(D_801BA316)
    sh $a0, %lo(D_801BA316)($at)
    bne $v0, $zero, .L800A7E8C
     slti $v0, $v1, -0x800
    addiu $v1, $v1, -0x1000
    slti $v0, $v1, -0x800
.L800A7E8C:
    beq $v0, $zero, .L800A7E98
     nop
    addiu $v1, $v1, 0x1000
.L800A7E98:
    lui $a1, %hi(D_800AE918)
    lh $a1, %lo(D_800AE918)($a1)
    lui $at, %hi(D_801BA31E)
    sh $v1, %lo(D_801BA31E)($at)
    addiu $v1, $a1, 0x1000
    lui $at, %hi(D_801BA310)
    sh $a1, %lo(D_801BA310)($at)
    lh $a0, 0x4($a2)
    andi $v1, $v1, 0xFFF
    addiu $v0, $a0, 0x1000
    andi $v0, $v0, 0xFFF
    subu $v1, $v0, $v1
    slti $v0, $v1, 0x801
    lui $at, %hi(D_801BA318)
    sh $a0, %lo(D_801BA318)($at)
    bne $v0, $zero, .L800A7EE4
     slti $v0, $v1, -0x800
    addiu $v1, $v1, -0x1000
    slti $v0, $v1, -0x800
.L800A7EE4:
    beq $v0, $zero, .L800A7EF0
     nop
    addiu $v1, $v1, 0x1000
.L800A7EF0:
    lui $a1, %hi(D_800AE944)
    lw $a1, %lo(D_800AE944)($a1)
    lui $at, %hi(D_801BA320)
    sh $v1, %lo(D_801BA320)($at)
    lui $at, %hi(D_801BA324)
    sw $a1, %lo(D_801BA324)($at)
    lw $a0, 0x8($a2)
    nop
    subu $v0, $a0, $a1
    lui $a1, %hi(sub_view_length)
    lw $a1, %lo(sub_view_length)($a1)
    lui $at, %hi(D_801BA328)
    sw $a0, %lo(D_801BA328)($at)
    lui $at, %hi(D_801BA32C)
    sw $v0, %lo(D_801BA32C)($at)
    lui $at, %hi(D_801BA330)
    sw $a1, %lo(D_801BA330)($at)
    lw $a0, 0xC($a2)
    ori $v0, $zero, 0x100
    lui $at, %hi(D_801BA33C)
    sw $zero, %lo(D_801BA33C)($at)
    lui $at, %hi(D_801BA340)
    sw $v0, %lo(D_801BA340)($at)
    subu $v0, $a0, $a1
    lui $at, %hi(D_801BA334)
    sw $a0, %lo(D_801BA334)($at)
    lui $at, %hi(D_801BA338)
    sw $v0, %lo(D_801BA338)($at)
    lw $v0, 0x10($a2)
    nop
    lui $at, %hi(D_800AE964)
    sw $v0, %lo(D_800AE964)($at)
    lw $v0, 0x14($a2)
    nop
    lui $at, %hi(D_800AE968)
    sw $v0, %lo(D_800AE968)($at)
    lw $v0, 0x18($a2)
    lw $v1, 0x1C($a2)
    lw $a0, 0x20($a2)
    lw $a1, 0x24($a2)
    lw $a2, 0x28($a2)
    lui $at, %hi(torpedo_start_side)
    sw $v0, %lo(torpedo_start_side)($at)
    lui $at, %hi(torpedo_start_up)
    sw $v1, %lo(torpedo_start_up)($at)
    lui $at, %hi(sonar_range)
    sw $a0, %lo(sonar_range)($at)
    lui $at, %hi(sonar_ring_width)
    sw $a1, %lo(sonar_ring_width)($at)
    lui $at, %hi(sonar_ring_step)
    sw $a2, %lo(sonar_ring_step)($at)
    jr $ra
     nop

# @routine submar 800A7FC4 MoveSubView
# WHAT IT DOES: Moves the view on while it changes from one kind to another.
# HOW: The progress runs up to 4096. The geometry processor multiplies it with the way of each value.
# Entry: sub_view_change. Exit: the view's angles, the camera's distance and the length of the view.
.section .text.MoveSubView, "ax", @progbits
.globl MoveSubView
MoveSubView:
    lui $a3, %hi(D_801BA33C)
    addiu $a3, $a3, %lo(D_801BA33C)
    lw $a2, 0x0($a3)
    nop
    slti $v0, $a2, 0x1000
    beq $v0, $zero, .L800A80C0
     nop
    mtc2 $a2, $8
    lui $t0, %hi(D_801BA31C)
    addiu $t0, $t0, %lo(D_801BA31C)
    lhu $t4, 0x0($t0)
    lhu $t5, 0x2($t0)
    lhu $t6, 0x4($t0)
    mtc2 $t4, $9
    mtc2 $t5, $10
    mtc2 $t6, $11
    nop
    nop
    .word 0x4B98003D         # cop2 0x198003D
    mfc2 $v1, $9
    mfc2 $a1, $10
    mfc2 $a0, $11
    lw $t0, -0x10($a3)
    nop
    mtc2 $t0, $9
    lw $t0, -0x4($a3)
    nop
    mtc2 $t0, $10
    nop
    nop
    .word 0x4B98003D         # cop2 0x198003D
    lhu $v0, -0x30($a3)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_800AE914)
    sh $v0, %lo(D_800AE914)($at)
    lui $v0, %hi(D_801BA30E)
    lhu $v0, %lo(D_801BA30E)($v0)
    lui $v1, %hi(D_801BA310)
    lhu $v1, %lo(D_801BA310)($v1)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a0
    lui $at, %hi(D_800AE916)
    sh $v0, %lo(D_800AE916)($at)
    lui $at, %hi(D_800AE918)
    sh $v1, %lo(D_800AE918)($at)
    mfc2 $v1, $9
    mfc2 $a1, $10
    lui $v0, %hi(D_801BA324)
    lw $v0, %lo(D_801BA324)($v0)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_800AE944)
    sw $v0, %lo(D_800AE944)($at)
    lui $v0, %hi(D_801BA330)
    lw $v0, %lo(D_801BA330)($v0)
    lw $v1, 0x4($a3)
    addu $v0, $v0, $a1
    addu $v1, $a2, $v1
    lui $at, %hi(sub_view_length)
    sw $v0, %lo(sub_view_length)($at)
    j .L800A811C
     sw $v1, 0x0($a3)
.L800A80C0:
    lui $v0, %hi(D_801BA314)
    lhu $v0, %lo(D_801BA314)($v0)
    lui $v1, %hi(D_801BA316)
    lhu $v1, %lo(D_801BA316)($v1)
    lui $a0, %hi(D_801BA318)
    lhu $a0, %lo(D_801BA318)($a0)
    lui $a1, %hi(D_801BA328)
    lw $a1, %lo(D_801BA328)($a1)
    lui $a2, %hi(D_801BA334)
    lw $a2, %lo(D_801BA334)($a2)
    sw $zero, 0x0($a3)
    lui $at, %hi(D_801BA344)
    sw $zero, %lo(D_801BA344)($at)
    lui $at, %hi(D_800AE914)
    sh $v0, %lo(D_800AE914)($at)
    lui $at, %hi(D_800AE916)
    sh $v1, %lo(D_800AE916)($at)
    lui $at, %hi(D_800AE918)
    sh $a0, %lo(D_800AE918)($at)
    lui $at, %hi(D_800AE944)
    sw $a1, %lo(D_800AE944)($at)
    lui $at, %hi(sub_view_length)
    sw $a2, %lo(sub_view_length)($at)
.L800A811C:
    jr $ra
     nop
