# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_nanntoka 801B192C DrawPandorasBoxStreaks
# WHAT IT DOES: Draws the streaks and moves them on.
# HOW: Streaks younger than 10 frames only move. The others are taken through the geometry processor at their place and at a second point on the
#      way to a fixed far point, and drawn as a half clear line that gets dark there. One that leaves the screen is switched off. They get longer
#      and faster towards the player with the number of the frame. The battle's counts of faces go up too.
# Entry: the working memory, the number of the frame. Exit: the packet pointer moves on.
.section .text.DrawPandorasBoxStreaks, "ax", @progbits
.globl DrawPandorasBoxStreaks
DrawPandorasBoxStreaks:
    addiu $sp, $sp, -0x30
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s6, 0x28($sp)
    addu $s6, $a1, $zero
    sw $s0, 0x10($sp)
    addiu $s0, $s1, 0x30
    addu $a0, $s0, $zero
    ori $v0, $zero, 0x1000
    sw $ra, 0x2C($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sh $v0, 0x40($s1)
    sh $v0, 0x38($s1)
    sh $v0, 0x30($s1)
    addiu $v0, $zero, -0x44C
    sh $v0, 0x2A($s1)
    ori $v0, $zero, 0x4E20
    sh $zero, 0x3E($s1)
    sh $zero, 0x3C($s1)
    sh $zero, 0x3A($s1)
    sh $zero, 0x36($s1)
    sh $zero, 0x34($s1)
    sh $zero, 0x32($s1)
    sw $zero, 0x4C($s1)
    sw $zero, 0x48($s1)
    sw $zero, 0x44($s1)
    sh $zero, 0x28($s1)
    jal SetRotMatrix
     sh $v0, 0x2C($s1)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $s5, $s1, 0x10
    lui $s3, 0xFF
    ori $s3, $s3, 0xFFFF
    lui $s4, 0xFF00
    lui $v0, %hi(pandoras_box_streaks)
    addiu $v0, $v0, %lo(pandoras_box_streaks)
    addiu $t6, $v0, 0xE
    addiu $t5, $v0, 0xC
    addiu $t3, $v0, 0x4
    addiu $t2, $v0, 0x2
    addiu $t9, $v0, 0xA
    addu $t0, $v0, $zero
    addiu $t8, $t0, 0x8
    addiu $s2, $t0, 0x10
    addiu $t1, $t0, 0x6
    lui $a3, %hi(pandoras_box_packet_pointer)
    lw $a3, %lo(pandoras_box_packet_pointer)($a3)
    addu $s0, $t0, $zero
    addiu $a2, $a3, 0x7
.L801B1A00:
    lh $v0, 0x0($t1)
    nop
    beq $v0, $zero, .L801B1CDC
     nop
    lui $v0, %hi(model_faces_read)
    lhu $v0, %lo(model_faces_read)($v0)
    lh $v1, 0x0($t1)
    addiu $v0, $v0, 0x1
    slti $v1, $v1, 0xA
    lui $at, %hi(model_faces_read)
    sh $v0, %lo(model_faces_read)($at)
    beq $v1, $zero, .L801B1A98
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1CDC
     nop
    lhu $v0, 0x0($t0)
    lhu $v1, 0x0($t8)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($t0)
    lhu $v0, 0x0($t2)
    lhu $v1, 0x0($t9)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($t2)
    lhu $v0, 0x0($t3)
    lhu $v1, 0x0($t5)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($t3)
    lhu $v0, 0x0($t1)
    nop
    addiu $v0, $v0, 0x1
    j .L801B1CDC
     sh $v0, 0x6($s0)
.L801B1A98:
    lwl $v0, 0x3($s0)
    lwr $v0, 0x0($s0)
    lwl $v1, 0x7($s0)
    lwr $v1, 0x4($s0)
    swl $v0, 0x13($s1)
    swr $v0, 0x10($s1)
    swl $v1, 0x17($s1)
    swr $v1, 0x14($s1)
    lh $v0, 0x28($s1)
    lh $v1, 0x10($s1)
    lh $a0, 0x12($s1)
    lh $a1, 0x14($s1)
    subu $v0, $v0, $v1
    sw $v0, 0x240($s1)
    lh $v0, 0x2A($s1)
    lh $v1, 0x2C($s1)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sw $v0, 0x244($s1)
    sw $v1, 0x248($s1)
    lwc2 $0, 0x0($s5)
    lwc2 $1, 0x4($s5)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    lhu $v0, 0x0($t6)
    nop
    sll $t7, $v0, 16
    lw $v0, 0x240($s1)
    sra $a1, $t7, 16
    mult $a1, $v0
    mflo $v1
    lw $v0, 0x244($s1)
    nop
    mult $a1, $v0
    mflo $a0
    lw $v0, 0x248($s1)
    nop
    mult $a1, $v0
    sra $v1, $v1, 12
    lhu $v0, 0x10($s1)
    sra $a0, $a0, 12
    addu $v0, $v0, $v1
    sh $v0, 0x18($s1)
    lhu $v0, 0x12($s1)
    lhu $v1, 0x14($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x1A($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    addiu $v0, $a3, 0x8
    sh $v1, 0x1C($s1)
    swc2 $14, 0x0($v0)
    addiu $v0, $s1, 0xC
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($v0)
    lhu $v0, 0x1($a2)
    nop
    addiu $v0, $v0, 0x28
    andi $v0, $v0, 0xFFFF
    sltiu $v0, $v0, 0x191
    beq $v0, $zero, .L801B1BCC
     nop
    lhu $v0, 0x3($a2)
    nop
    addiu $v0, $v0, 0x28
    andi $v0, $v0, 0xFFFF
    sltiu $v0, $v0, 0xF1
    beq $v0, $zero, .L801B1BCC
     lui $v1, 0x6
    lw $v0, 0xC($s1)
    nop
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B1BD4
     addiu $v0, $s1, 0x18
.L801B1BCC:
    j .L801B1CDC
     sh $zero, 0x0($t1)
.L801B1BD4:
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    lui $v0, 0x1
    lw $v1, 0x0($s2)
    ori $v0, $v0, 0x304
    sw $v0, 0x5($a2)
    sw $v1, -0x3($a2)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1C74
     addiu $v0, $a3, 0x10
    lhu $v0, 0x0($t0)
    lhu $v1, 0x0($t8)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($t0)
    lhu $v0, 0x0($t2)
    lhu $v1, 0x0($t9)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($t2)
    lhu $v0, 0x0($t3)
    lhu $v1, 0x0($t5)
    sra $a0, $s6, 1
    addu $v0, $v0, $v1
    sh $v0, 0x0($t3)
    sra $v0, $t7, 21
    addu $v0, $v0, $a0
    lhu $v1, 0x0($t5)
    addu $a1, $a1, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 18
    addu $v1, $v1, $v0
    subu $v1, $v1, $a0
    sh $v1, 0x0($t5)
    addiu $v0, $a3, 0x10
.L801B1C74:
    sh $a1, 0x0($t6)
    swc2 $14, 0x0($v0)
    ori $v0, $zero, 0x4
    sb $v0, -0x4($a2)
    ori $v0, $zero, 0x52
    sb $v0, 0x0($a2)
    addiu $a2, $a2, 0x14
    lw $a0, 0x0($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(model_faces_drawn)
    lhu $v0, %lo(model_faces_drawn)($v0)
    and $a0, $a0, $s4
    lw $v1, 0x4060($a1)
    addiu $v0, $v0, 0x1
    lui $at, %hi(model_faces_drawn)
    sh $v0, %lo(model_faces_drawn)($at)
    and $v1, $v1, $s3
    or $a0, $a0, $v1
    and $v1, $a3, $s3
    sw $a0, 0x0($a3)
    lw $v0, 0x4060($a1)
    addiu $a3, $a3, 0x14
    and $v0, $v0, $s4
    or $v0, $v0, $v1
    sw $v0, 0x4060($a1)
.L801B1CDC:
    addiu $t6, $t6, 0x14
    addiu $t5, $t5, 0x14
    addiu $t3, $t3, 0x14
    addiu $t2, $t2, 0x14
    addiu $t9, $t9, 0x14
    addiu $t0, $t0, 0x14
    addiu $t8, $t8, 0x14
    addiu $s2, $s2, 0x14
    addiu $t1, $t1, 0x14
    lui $v0, %hi(D_801E2626)
    addiu $v0, $v0, %lo(D_801E2626)
    slt $v0, $t6, $v0
    bne $v0, $zero, .L801B1A00
     addiu $s0, $s0, 0x14
    lui $at, %hi(pandoras_box_packet_pointer)
    sw $a3, %lo(pandoras_box_packet_pointer)($at)
    lw $ra, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_nanntoka 801B1D48 RunPandorasBoxStreaks
# WHAT IT DOES: Runs the streaks and starts new ones.
# HOW: New ones come from frame 30 to 215, first 7 a frame and in the end 18, longer and faster the later. They start at the far point and fly
#      towards the player in a random direction, which gives them their colour too. It ends after 225 frames.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.RunPandorasBoxStreaks, "ax", @progbits
.globl RunPandorasBoxStreaks
RunPandorasBoxStreaks:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $a1, 0x2($s3)
    jal DrawPandorasBoxStreaks
     lui $a0, 0x1F80
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B20C0
     lui $s1, %hi(D_1F800248)
    lhu $v1, 0x2($s3)
    nop
    addiu $v0, $v1, -0x1E
    sltiu $v0, $v0, 0xBA
    beq $v0, $zero, .L801B2098
     sll $v0, $v1, 16
    sra $v1, $v0, 16
    slti $v0, $v1, 0x64
    beq $v0, $zero, .L801B1DD4
     ori $s5, $zero, 0x7
    j .L801B1E08
     addu $s6, $v1, $zero
.L801B1DD4:
    slti $v0, $v1, 0x8C
    beq $v0, $zero, .L801B1DE8
     ori $s5, $zero, 0xA
    j .L801B1E08
     sll $s6, $v1, 2
.L801B1DE8:
    slti $v0, $v1, 0xA0
    beq $v0, $zero, .L801B1DFC
     ori $s5, $zero, 0xE
    j .L801B1E08
     sll $s6, $v1, 3
.L801B1DFC:
    ori $s5, $zero, 0x12
    sll $v0, $v1, 4
    addu $s6, $v0, $v1
.L801B1E08:
    beq $s5, $zero, .L801B2098
     addu $s2, $zero, $zero
    ori $s4, $zero, 0x1554
    addu $a0, $zero, $zero
.L801B1E18:
    addiu $a1, $zero, -0x1
    addu $v1, $zero, $zero
.L801B1E20:
    lui $at, %hi(D_801E0EAE)
    addiu $at, $at, %lo(D_801E0EAE)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L801B1E44
     nop
    j .L801B1E54
     addu $a1, $a0, $zero
.L801B1E44:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x12C
    bne $v0, $zero, .L801B1E20
     addiu $v1, $v1, 0x14
.L801B1E54:
    bltz $a1, .L801B2098
     sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $s0, $v0, 2
    addiu $v0, $zero, -0x44C
    lui $at, %hi(D_801E0EAA)
    addiu $at, $at, %lo(D_801E0EAA)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    ori $v0, $zero, 0x4E20
    lui $at, %hi(D_801E0EAC)
    addiu $at, $at, %lo(D_801E0EAC)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(pandoras_box_streaks)
    addiu $at, $at, %lo(pandoras_box_streaks)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
    lui $at, %hi(D_801E0EAE)
    addiu $at, $at, %lo(D_801E0EAE)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    div $zero, $v0, $s4
    bne $s4, $zero, .L801B1EC8
     nop
    break 7
.L801B1EC8:
    addiu $at, $zero, -0x1
    bne $s4, $at, .L801B1EE0
     lui $at, 0x8000
    bne $v0, $at, .L801B1EE0
     nop
    break 6
.L801B1EE0:
    mfhi $v1
    nop
    addiu $v1, $v1, -0xAAA
    jal func_80042BE0
     sw $v1, %lo(D_1F800240)($s1)
    div $zero, $v0, $s4
    bne $s4, $zero, .L801B1F04
     nop
    break 7
.L801B1F04:
    addiu $at, $zero, -0x1
    bne $s4, $at, .L801B1F1C
     lui $at, 0x8000
    bne $v0, $at, .L801B1F1C
     nop
    break 6
.L801B1F1C:
    mfhi $v1
    nop
    addiu $v1, $v1, -0xAAA
    jal func_80042BE0
     sw $v1, %lo(D_1F800244)($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1F40
     addiu $a0, $s1, %lo(D_1F800240)
    addiu $v0, $v1, 0xFFF
.L801B1F40:
    addu $a1, $a0, $zero
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v0, $v1
    jal func_80039EC4
     sw $v0, %lo(D_1F800248)($s1)
    jal func_80042BE0
     addiu $s2, $s2, 0x1
    lui $v1, 0x6060
    ori $v1, $v1, 0x6061
    mult $v0, $v1
    lhu $v1, 0x2($s3)
    nop
    sll $v1, $v1, 16
    sra $a1, $v1, 16
    sra $v1, $v1, 17
    addu $a1, $a1, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x64
    lw $v1, %lo(D_1F800240)($s1)
    addu $a1, $a1, $v0
    mult $a1, $v1
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801E0EB0)
    addiu $at, $at, %lo(D_801E0EB0)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lw $v0, %lo(D_1F800244)($s1)
    nop
    mult $a1, $v0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801E0EB2)
    addiu $at, $at, %lo(D_801E0EB2)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lw $v0, %lo(D_1F800248)($s1)
    nop
    mult $a1, $v0
    lui $at, %hi(D_801E0EB6)
    addiu $at, $at, %lo(D_801E0EB6)
    addu $at, $at, $s0
    sh $s6, 0x0($at)
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801E0EB4)
    addiu $at, $at, %lo(D_801E0EB4)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lbu $v0, %lo(D_1F800240)($s1)
    nop
    andi $v0, $v0, 0x3F
    addiu $v0, $v0, 0x48
    lui $at, %hi(D_801E0EB8)
    addiu $at, $at, %lo(D_801E0EB8)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lbu $v0, %lo(D_1F800244)($s1)
    nop
    andi $v0, $v0, 0x3F
    addiu $v0, $v0, 0x4A
    lui $at, %hi(D_801E0EB9)
    addiu $at, $at, %lo(D_801E0EB9)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lbu $v0, %lo(D_1F800248)($s1)
    nop
    andi $v0, $v0, 0x3F
    addiu $v0, $v0, 0x44
    lui $at, %hi(D_801E0EBA)
    addiu $at, $at, %lo(D_801E0EBA)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    slt $v0, $s2, $s5
    bne $v0, $zero, .L801B1E18
     addu $a0, $zero, $zero
.L801B2098:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0xE1
    bne $v0, $zero, .L801B20B0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B20B0:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B20C0:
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

# @routine m_nanntoka 801B20EC ClearPandorasBoxStreaks
# WHAT IT DOES: Switches all streaks off.
# HOW: There is room for 100 more than are ever drawn; it clears these too.
# Entry: nothing. Exit: the list of streaks is empty.
.section .text.ClearPandorasBoxStreaks, "ax", @progbits
.globl ClearPandorasBoxStreaks
ClearPandorasBoxStreaks:
    ori $v0, $zero, 0x1F2C
.L801B20F0:
    lui $at, %hi(D_801E0EAE)
    addiu $at, $at, %lo(D_801E0EAE)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $v0, $v0, -0x14
    bgez $v0, .L801B20F0
     nop
    jr $ra
     nop

# @routine m_nanntoka 801B2114 SetUpPandorasBox
# WHAT IT DOES: Sets Pandora's Box up, one frame after its start.
# HOW: Ends its own task and starts those of the show and of the streaks, then cuts the picture into tiles.
# Entry: nothing. Exit: two tasks more, the tiles are ready, the list of streaks is empty.
.section .text.SetUpPandorasBox, "ax", @progbits
.globl SetUpPandorasBox
SetUpPandorasBox:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(RunPandorasBox)
    addiu $a0, $a0, %lo(RunPandorasBox)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x18($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    lui $a0, %hi(RunPandorasBoxStreaks)
    addiu $a0, $a0, %lo(RunPandorasBoxStreaks)
    sll $v0, $v0, 5
    lui $at, %hi(D_80162D90)
    addiu $at, $at, %lo(D_80162D90)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    jal StartEffectTask
     nop
    jal CutPandorasBoxTiles
     nop
    jal ClearPandorasBoxStreaks
     nop
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_nanntoka 801B2190 BeginPandorasBox
# WHAT IT DOES: Starts Pandora's Box.
# HOW: Starts the task that changes the packet buffers, loads the textures and starts the task that sets the rest up. Two sounds play.
# Entry: the targets. Exit: two tasks more; the targets are kept.
.section .text.BeginPandorasBox, "ax", @progbits
.globl BeginPandorasBox
BeginPandorasBox:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(PandorasBoxPacketBufferTask)
    addiu $a0, $a0, %lo(PandorasBoxPacketBufferTask)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    lui $a0, %hi(pandoras_box_textures)
    addiu $a0, $a0, %lo(pandoras_box_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $at, %hi(pandoras_box_packet_task)
    sw $v0, %lo(pandoras_box_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(SetUpPandorasBox)
    addiu $a0, $a0, %lo(SetUpPandorasBox)
    jal StartEffectTask
     nop
    ori $a0, $zero, 0x21
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x127
    ori $v0, $zero, 0x1
    lui $at, %hi(pandoras_box_targets)
    sw $s0, %lo(pandoras_box_targets)($at)
    lui $at, %hi(pandoras_box_tiles_wait)
    sw $v0, %lo(pandoras_box_tiles_wait)($at)
    lui $at, %hi(pandoras_box_started)
    sw $v0, %lo(pandoras_box_started)($at)
    jal PlayEffectSound
     ori $a3, $zero, 0x128
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
