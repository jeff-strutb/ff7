# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_lv4jibak 801B096C DrawLevel4SuicideSparks
# WHAT IT DOES: Draws the sparks where the fuse burns.
# HOW: Forty thin triangles in every frame. Each goes from the burning section into a random direction upwards; its foot is an eighth of its length
#      wide. The far end has a random dark colour.
# Entry: the working memory, the fuse. Exit: the packet pointer moves on.
.section .text.DrawLevel4SuicideSparks, "ax", @progbits
.globl DrawLevel4SuicideSparks
DrawLevel4SuicideSparks:
    addiu $sp, $sp, -0x48
    sw $s1, 0x24($sp)
    addu $s1, $a0, $zero
    sw $s5, 0x34($sp)
    addu $s5, $a1, $zero
    sw $s0, 0x20($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    sw $ra, 0x40($sp)
    sw $s7, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    jal SetRotMatrix
     sw $s2, 0x28($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $s4, $zero, $zero
    lui $s3, 0xFF
    ori $s3, $s3, 0xFFFF
    lui $s7, 0xFF00
    lui $s0, %hi(level4_suicide_packet_pointer)
    lw $s0, %lo(level4_suicide_packet_pointer)($s0)
    lw $s6, 0x8($s5)
    addiu $s2, $s0, 0x7
.L801B09D4:
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B09F0
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B09F0:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    jal func_80042DA8
     sw $v0, 0xC0($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0A18
     sra $v0, $v0, 11
    addiu $v0, $v1, 0x7FF
    sra $v0, $v0, 11
.L801B0A18:
    sll $v0, $v0, 11
    subu $v0, $v0, $v1
    jal func_80042DA8
     sw $v0, 0xC4($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0A38
     addiu $a0, $s1, 0xC0
    addiu $v0, $v1, 0xFFF
.L801B0A38:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    lw $v1, 0xC4($s1)
    addiu $v0, $v0, -0x800
    sw $v0, 0xC8($s1)
    lw $a2, 0xC8($s1)
    lw $a3, 0xC4($s1)
    subu $v1, $zero, $v1
    subu $v1, $v1, $v0
    lw $v0, 0xC0($s1)
    addu $a1, $a0, $zero
    sw $v1, 0xD0($s1)
    lw $v1, 0xC0($s1)
    subu $v0, $v0, $a2
    addu $v1, $v1, $a3
    sw $v0, 0xD4($s1)
    jal func_8003A08C
     sw $v1, 0xD8($s1)
    addiu $a0, $s1, 0xD0
    jal func_8003A08C
     addu $a1, $a0, $zero
    jal func_80042DA8
     addiu $s4, $s4, 0x1
    lui $v1, 0xB60B
    ori $v1, $v1, 0x60B7
    mult $v0, $v1
    sll $a2, $s6, 3
    subu $a2, $a2, $s6
    sll $a2, $a2, 2
    addu $a3, $s5, $a2
    lwl $v1, 0x3F($a3)
    lwr $v1, 0x3C($a3)
    lwl $a0, 0x43($a3)
    lwr $a0, 0x40($a3)
    swl $v1, 0x13($s1)
    swr $v1, 0x10($s1)
    swl $a0, 0x17($s1)
    swr $a0, 0x14($s1)
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    lw $v1, 0xC0($s1)
    addiu $v0, $v0, 0x190
    mult $v0, $v1
    mflo $a0
    lw $v1, 0xC4($s1)
    nop
    mult $v0, $v1
    mflo $a1
    lw $v1, 0xC8($s1)
    nop
    mult $v0, $v1
    sra $a0, $a0, 12
    lhu $v1, 0x10($s1)
    sra $a1, $a1, 12
    addu $v1, $v1, $a0
    sh $v1, 0x10($s1)
    lhu $v1, 0x12($s1)
    lhu $a0, 0x14($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x12($s1)
    mflo $v1
    sra $v1, $v1, 12
    addu $a0, $a0, $v1
    sh $a0, 0x14($s1)
    lwl $v1, 0x3F($a3)
    lwr $v1, 0x3C($a3)
    lwl $a0, 0x43($a3)
    lwr $a0, 0x40($a3)
    swl $v1, 0x1B($s1)
    swr $v1, 0x18($s1)
    swl $a0, 0x1F($s1)
    swr $a0, 0x1C($s1)
    lw $v1, 0xD0($s1)
    sra $v0, $v0, 3
    mult $v0, $v1
    mflo $a3
    lw $v1, 0xD4($s1)
    nop
    mult $v0, $v1
    addiu $a2, $a2, 0x3C
    addu $a2, $s5, $a2
    mflo $t0
    lw $v1, 0xD8($s1)
    addiu $a0, $s1, 0x10
    mult $v0, $v1
    addiu $a1, $s1, 0x18
    sra $a3, $a3, 12
    sra $t0, $t0, 12
    lhu $v0, 0x18($s1)
    lhu $v1, 0x1C($s1)
    addu $v0, $v0, $a3
    sh $v0, 0x18($s1)
    lhu $v0, 0x1A($s1)
    addiu $a3, $s0, 0x8
    addu $v0, $v0, $t0
    sh $v0, 0x1A($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    addiu $v0, $s0, 0x10
    sh $v1, 0x1C($s1)
    sw $v0, 0x10($sp)
    addiu $v0, $s0, 0x18
    sw $v0, 0x14($sp)
    addiu $v0, $s1, 0x4
    sw $v0, 0x18($sp)
    addiu $v0, $s1, 0xC
    jal RotTransPers3
     sw $v0, 0x1C($sp)
    lui $v1, 0x2
    ori $v1, $v1, 0x30A
    lui $a1, 0x1F
    ori $a1, $a1, 0x1F3F
    lui $a0, 0xE
    ori $a0, $a0, 0xE24
    sw $v0, 0x8($s1)
    sw $v1, -0x3($s2)
    lw $v1, 0xC0($s1)
    ori $v0, $zero, 0x6
    sb $v0, -0x4($s2)
    ori $v0, $zero, 0x32
    sw $a0, 0xD($s2)
    sb $v0, 0x0($s2)
    and $v1, $v1, $a1
    sw $v1, 0x5($s2)
    lw $v0, 0x8($s1)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lw $v1, 0x0($s0)
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    lw $v0, 0x70($v0)
    and $v1, $v1, $s7
    and $v0, $v0, $s3
    or $v1, $v1, $v0
    sw $v1, 0x0($s0)
    lw $v1, 0x8($s1)
    addiu $s2, $s2, 0x1C
    sra $v1, $v1, 2
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    and $a0, $s0, $s3
    lw $v0, 0x70($v1)
    nop
    and $v0, $v0, $s7
    or $v0, $v0, $a0
    sw $v0, 0x70($v1)
    slti $v0, $s4, 0x28
    bne $v0, $zero, .L801B09D4
     addiu $s0, $s0, 0x1C
    lui $at, %hi(level4_suicide_packet_pointer)
    sw $s0, %lo(level4_suicide_packet_pointer)($at)
    lw $ra, 0x40($sp)
    lw $s7, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine m_lv4jibak 801B0CF4 DrawLevel4SuicideFuse
# WHAT IT DOES: Draws what is left of a fuse.
# HOW: Begins at the burning section and goes on to the last one. The corners of each section serve for the next piece too.
# Entry: the working memory, the fuse, its colour. Exit: the packet pointer moves on.
.section .text.DrawLevel4SuicideFuse, "ax", @progbits
.globl DrawLevel4SuicideFuse
DrawLevel4SuicideFuse:
    addiu $sp, $sp, -0x30
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $a1, $zero
    sw $s5, 0x24($sp)
    addu $s5, $a2, $zero
    sw $ra, 0x28($sp)
    sw $s4, 0x20($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $v0, 0x8($s3)
    ori $a2, $zero, 0x1A
    sll $a1, $v0, 3
    subu $a1, $a1, $v0
    sll $a1, $a1, 2
    addiu $a1, $a1, 0x3C
    jal PlaceLevel4SuicideFuseSection
     addu $a1, $s3, $a1
    lw $s1, 0x8($s3)
    lw $v0, 0x4($s3)
    nop
    slt $v0, $s1, $v0
    beq $v0, $zero, .L801B0DC8
     sll $v0, $s1, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    addiu $s4, $v0, 0x58
    addu $a0, $zero, $zero
.L801B0D68:
    addu $v1, $s2, $zero
.L801B0D6C:
    lw $v0, 0x40($v1)
    addiu $a0, $a0, 0x1
    sw $v0, 0x50($v1)
    slti $v0, $a0, 0x4
    bne $v0, $zero, .L801B0D6C
     addiu $v1, $v1, 0x4
    addu $a0, $s2, $zero
    addu $s0, $s3, $s4
    addu $a1, $s0, $zero
    ori $a2, $zero, 0x1A
    lw $v0, 0x8($s2)
    addiu $s4, $s4, 0x1C
    jal PlaceLevel4SuicideFuseSection
     sw $v0, 0x60($s2)
    addu $a0, $s2, $zero
    addu $a1, $s0, $zero
    jal DrawLevel4SuicideFusePiece
     addu $a2, $s5, $zero
    lw $v0, 0x4($s3)
    addiu $s1, $s1, 0x1
    slt $v0, $s1, $v0
    bne $v0, $zero, .L801B0D68
     addu $a0, $zero, $zero
.L801B0DC8:
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_lv4jibak 801B0DF0 DrawLevel4SuicideFusePiece
# WHAT IT DOES: Draws the four sides of the fuse between the last section and this one.
# HOW: Each side is a half clear flat quad at the depth between the two sections. Commands before and after them change how half clear faces are
#      mixed: the later one in memory is drawn first. Nothing is drawn behind the camera.
# Entry: the working memory, the section, which is not used, the colour. Exit: the packet pointer moves on.
.section .text.DrawLevel4SuicideFusePiece, "ax", @progbits
.globl DrawLevel4SuicideFusePiece
DrawLevel4SuicideFusePiece:
    addiu $sp, $sp, -0x30
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s0, 0x18($sp)
    lw $v0, 0x60($s1)
    lw $v1, 0x8($s1)
    nop
    addu $v0, $v0, $v1
    sra $s2, $v0, 3
    bltz $s2, .L801B0FC4
     addu $s3, $a2, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    lui $s0, %hi(level4_suicide_packet_pointer)
    lw $s0, %lo(level4_suicide_packet_pointer)($s0)
    ori $a3, $zero, 0x20
    sw $zero, 0x10($sp)
    jal SetDrawMode
     addu $a0, $s0, $zero
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    addu $t1, $zero, $zero
    ori $t6, $zero, 0x5
    ori $t5, $zero, 0x2A
    sll $v0, $s2, 2
    addu $t3, $v0, $zero
    lui $t2, 0xFF
    ori $t2, $t2, 0xFFFF
    lui $t4, 0xFF00
    lui $a2, 0xFF00
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lw $v1, 0x0($s0)
    addu $a0, $t3, $a0
    lw $v0, 0x70($a0)
    and $v1, $v1, $a2
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    and $a1, $s0, $a1
    sw $v1, 0x0($s0)
    addiu $s0, $s0, 0xC
    addu $t0, $s0, $zero
    lw $v0, 0x70($a0)
    addiu $a3, $t0, 0x7
    and $v0, $v0, $a2
    or $v0, $v0, $a1
    sw $v0, 0x70($a0)
.L801B0EB8:
    sll $a0, $t1, 2
    addu $a0, $a0, $s1
    addiu $a1, $t1, 0x1
    andi $v1, $a1, 0x3
    sll $v1, $v1, 2
    lw $v0, 0x40($a0)
    addu $v1, $v1, $s1
    sw $v0, 0x1($a3)
    lw $v0, 0x40($v1)
    nop
    sw $v0, 0x5($a3)
    lw $v0, 0x50($a0)
    nop
    sw $v0, 0x9($a3)
    lw $v0, 0x50($v1)
    addu $t1, $a1, $zero
    sw $s3, -0x3($a3)
    sb $t6, -0x4($a3)
    sb $t5, 0x0($a3)
    sw $v0, 0xD($a3)
    addiu $a3, $a3, 0x18
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lw $v1, 0x0($t0)
    addu $a0, $t3, $a0
    lw $v0, 0x70($a0)
    and $v1, $v1, $t4
    and $v0, $v0, $t2
    or $v1, $v1, $v0
    sw $v1, 0x0($t0)
    and $v1, $t0, $t2
    lw $v0, 0x70($a0)
    nop
    and $v0, $v0, $t4
    or $v0, $v0, $v1
    sw $v0, 0x70($a0)
    slti $v0, $t1, 0x4
    bne $v0, $zero, .L801B0EB8
     addiu $t0, $t0, 0x18
    addu $s0, $t0, $zero
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x40
    jal SetDrawMode
     sw $zero, 0x10($sp)
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    sll $a0, $s2, 2
    lui $a2, 0xFF00
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lw $v1, 0x0($s0)
    addu $a0, $a0, $v0
    lw $v0, 0x70($a0)
    and $v1, $v1, $a2
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    and $a1, $s0, $a1
    sw $v1, 0x0($s0)
    lw $v0, 0x70($a0)
    addiu $s0, $s0, 0xC
    lui $at, %hi(level4_suicide_packet_pointer)
    sw $s0, %lo(level4_suicide_packet_pointer)($at)
    and $v0, $v0, $a2
    or $v0, $v0, $a1
    sw $v0, 0x70($a0)
.L801B0FC4:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_lv4jibak 801B0FE4 PlaceLevel4SuicideFuseSection
# WHAT IT DOES: Finds where the corners of a section of the fuse lie on the screen.
# HOW: The section is turned around its axis and set at its place. The four corners go through the geometry processor.
# Entry: the working memory, the section, half the fuse's width. Exit: the corners on the screen and the depth in the working memory.
.section .text.PlaceLevel4SuicideFuseSection, "ax", @progbits
.globl PlaceLevel4SuicideFuseSection
PlaceLevel4SuicideFuseSection:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a2, $zero
    sw $s3, 0x1C($sp)
    addiu $s3, $s0, 0x80
    addu $a1, $s3, $zero
    sw $ra, 0x20($sp)
    lw $a0, 0x18($s1)
    jal BuildAxisAngleMatrix
     addiu $a2, $s1, 0x8
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s3, $zero
    lh $v0, 0x0($s1)
    addiu $s3, $s0, 0xA0
    sw $v0, 0x94($s0)
    lh $v0, 0x2($s1)
    addu $a2, $s3, $zero
    sw $v0, 0x98($s0)
    subu $v0, $zero, $s2
    lh $v1, 0x4($s1)
    sh $zero, 0x10($s0)
    sh $v0, 0x12($s0)
    sh $zero, 0x14($s0)
    sh $s2, 0x18($s0)
    sh $zero, 0x1A($s0)
    sh $zero, 0x1C($s0)
    sh $zero, 0x20($s0)
    sh $s2, 0x22($s0)
    sh $zero, 0x24($s0)
    sh $v0, 0x28($s0)
    sh $zero, 0x2A($s0)
    sh $zero, 0x2C($s0)
    jal CompMatrix
     sw $v1, 0x9C($s0)
    lw $t4, 0x0($s3)
    lw $t5, 0x4($s3)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($s3)
    lw $t5, 0xC($s3)
    lw $t6, 0x10($s3)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($s3)
    lw $t5, 0x18($s3)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($s3)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    addiu $a0, $s0, 0x10
    addiu $v1, $s0, 0x18
    addiu $v0, $s0, 0x20
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x0($v1)
    lwc2 $3, 0x4($v1)
    lwc2 $4, 0x0($v0)
    lwc2 $5, 0x4($v0)
    nop
    nop
    .word 0x4A280030         # cop2 0x0280030
    addiu $a0, $s0, 0x40
    addiu $v1, $s0, 0x44
    addiu $v0, $s0, 0x48
    swc2 $12, 0x0($a0)
    swc2 $13, 0x0($v1)
    swc2 $14, 0x0($v0)
    addiu $v0, $s0, 0x28
    lwc2 $0, 0x0($v0)
    lwc2 $1, 0x4($v0)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $s0, 0x4C
    swc2 $14, 0x0($v0)
    nop
    nop
    .word 0x4B68002E         # cop2 0x168002E
    addiu $s0, $s0, 0x8
    swc2 $7, 0x0($s0)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
