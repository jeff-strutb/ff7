# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_odin1 801B2A60 DrawOdinLanceRainDrop
# WHAT IT DOES: Draws one drop of the rain and lets it fall on.
# HOW: A line from where the drop is to where it will be next, black at its end and grey at its beginning. It ends at the ground.
# Entry: the drop. Exit: the packet pointer moves on.
.section .text.DrawOdinLanceRainDrop, "ax", @progbits
.globl DrawOdinLanceRainDrop
DrawOdinLanceRainDrop:
    addiu $sp, $sp, -0x30
    sw $s1, 0x24($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x28($sp)
    sw $s0, 0x20($sp)
    lhu $v0, 0x4($s1)
    lhu $v1, 0xC($s1)
    lui $a0, %hi(odin_lance_rain_work)
    lw $a0, %lo(odin_lance_rain_work)($a0)
    addu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    lhu $v0, 0x6($s1)
    lhu $v1, 0xE($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x2($a0)
    lhu $v0, 0x8($s1)
    lhu $v1, 0x10($s1)
    lh $a1, 0x2($a0)
    addu $v0, $v0, $v1
    blez $a1, .L801B2AC4
     sh $v0, 0x4($a0)
    addiu $v0, $zero, -0x1
    j .L801B2BC8
     sh $v0, 0x0($s1)
.L801B2AC4:
    lui $s0, %hi(odin_lance_view_matrix)
    addiu $s0, $s0, %lo(odin_lance_view_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    lui $s0, %hi(battle_packet_pointer)
    lw $s0, %lo(battle_packet_pointer)($s0)
    lui $a1, %hi(odin_lance_rain_work)
    lw $a1, %lo(odin_lance_rain_work)($a1)
    addiu $v0, $s0, 0x10
    sw $v0, 0x10($sp)
    sw $v0, 0x14($sp)
    addiu $v0, $a1, 0x2C
    sw $v0, 0x18($sp)
    addiu $v0, $a1, 0x30
    addu $a2, $a1, $zero
    addiu $a3, $s0, 0x8
    jal RotTransPers3
     sw $v0, 0x1C($sp)
    lui $a0, %hi(odin_lance_rain_work)
    lw $a0, %lo(odin_lance_rain_work)($a0)
    nop
    sw $v0, 0x28($a0)
    lw $v0, 0x30($a0)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B2B84
     lui $v1, 0x80
    ori $v1, $v1, 0x8080
    lui $v0, 0x400
    sw $v0, 0x0($s0)
    lui $v0, 0x5200
    addu $a1, $s0, $zero
    sw $v0, 0x4($s0)
    sw $v1, 0xC($s0)
    lw $a0, 0x28($a0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s0, 0x14
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B2B84:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2BC8
     nop
    lui $v1, %hi(odin_lance_rain_work)
    lw $v1, %lo(odin_lance_rain_work)($v1)
    nop
    lhu $v0, 0x2($v1)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x4($s1)
    lhu $v0, 0x4($v1)
    nop
    sh $v0, 0x8($s1)
.L801B2BC8:
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_odin1 801B2BE0 RunOdinLanceRain
# WHAT IT DOES: A task that lets it rain for 245 frames.
# HOW: How many drops begin in a frame is counted in parts of 256: half a drop for 110 frames, more and more over the next 15, then fifteen.
#      The part that is not a whole drop is added up by the frame. A new drop takes the place of the oldest one.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.RunOdinLanceRain, "ax", @progbits
.globl RunOdinLanceRain
RunOdinLanceRain:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B2E58
     addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B2C4C
     ori $v0, $zero, 0x1C0C
    addiu $v1, $zero, -0x1
.L801B2C30:
    lui $at, %hi(odin_lance_rain_drops)
    addiu $at, $at, %lo(odin_lance_rain_drops)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    addiu $v0, $v0, -0x14
    bgez $v0, .L801B2C30
     nop
.L801B2C4C:
    lh $a0, 0x2($s2)
    nop
    slti $v0, $a0, 0x6E
    bne $v0, $zero, .L801B2CCC
     ori $s1, $zero, 0x80
    addiu $a0, $a0, -0x6E
    slti $v0, $a0, 0xF
    beq $v0, $zero, .L801B2CB0
     lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    sll $v0, $a0, 12
    mult $v0, $v1
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 3
    sra $v0, $v0, 31
    subu $v1, $v1, $v0
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 7
    sra $v0, $v0, 12
    j .L801B2CCC
     addiu $s1, $v0, 0x80
.L801B2CB0:
    addiu $a0, $a0, -0xF
    slti $v0, $a0, 0x78
    bne $v0, $zero, .L801B2CCC
     ori $s1, $zero, 0xF00
    addiu $v0, $zero, -0x1
    j .L801B2EA0
     sh $v0, 0x0($s2)
.L801B2CCC:
    lh $v0, 0x2($s2)
    nop
    mult $s1, $v0
    mflo $v0
    andi $v0, $v0, 0xFF
    addu $s1, $s1, $v0
    slti $v0, $s1, 0x100
    bne $v0, $zero, .L801B2E48
     lui $v1, 0xB60B
.L801B2CF0:
    lui $v0, %hi(odin_lance_next_drop)
    lw $v0, %lo(odin_lance_next_drop)($v0)
    ori $v1, $v1, 0x60B7
    addiu $a0, $v0, 0x1
    mult $a0, $v1
    sll $s0, $v0, 2
    addu $s0, $s0, $v0
    sll $s0, $s0, 2
    lui $v0, %hi(odin_lance_rain_drops)
    addiu $v0, $v0, %lo(odin_lance_rain_drops)
    addu $s0, $s0, $v0
    sra $v1, $a0, 31
    sh $zero, 0x0($s0)
    sh $zero, 0x2($s0)
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 8
    subu $v0, $v0, $v1
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $a0, $a0, $v0
    lui $at, %hi(odin_lance_next_drop)
    sw $a0, %lo(odin_lance_next_drop)($at)
    jal func_80042DA8
     addiu $s1, $s1, -0x100
    lui $v1, 0x7482
    ori $v1, $v1, 0x296B
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 12
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x1194
    jal func_80042DA8
     sh $v0, 0x4($s0)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x1388
    jal func_80042DA8
     sh $v0, 0x6($s0)
    lui $v1, 0x68DB
    ori $v1, $v1, 0x8BAD
    mult $v0, $v1
    ori $v1, $zero, 0x1F4
    sh $v1, 0xE($s0)
    addiu $v1, $zero, -0x32
    sh $v1, 0x10($s0)
    sra $v1, $v0, 31
    sh $zero, 0xC($s0)
    mfhi $a0
    sra $a0, $a0, 11
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    slti $v0, $s1, 0x100
    beq $v0, $zero, .L801B2CF0
     lui $v1, 0xB60B
.L801B2E48:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B2E58:
    addu $s2, $zero, $zero
    addiu $s3, $zero, -0x1
    lui $s1, %hi(odin_lance_rain_drops)
    addiu $s1, $s1, %lo(odin_lance_rain_drops)
    addu $s0, $zero, $zero
.L801B2E6C:
    lui $at, %hi(odin_lance_rain_drops)
    addiu $at, $at, %lo(odin_lance_rain_drops)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    beq $v0, $s3, .L801B2E90
     addiu $s0, $s0, 0x14
    jal DrawOdinLanceRainDrop
     addu $a0, $s1, $zero
.L801B2E90:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x168
    bne $v0, $zero, .L801B2E6C
     addiu $s1, $s1, 0x14
.L801B2EA0:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
