# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_ifleet 801B24C4 RunIfritScreenWave
# WHAT IT DOES: Makes the finished picture wave like hot air, while it goes to red and back.
# HOW: Each frame copies the picture that is on the screen to a free part of the picture memory, in three pieces, as one page of texture is
#      only 256 dots wide. From the second frame on it is drawn again in strips of eight lines, each moved to the side by a sine. The first
#      frame makes all packets ready for both sides, and writes the two black dots that the face over the whole picture takes its colour from. It
#      takes 10 frames.
# Entry: nothing; the running task counts the frames. Exit: packets behind everything of the picture.
.section .text.RunIfritScreenWave, "ax", @progbits
.globl RunIfritScreenWave
RunIfritScreenWave:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lh $v0, 0x2($s4)
    nop
    bne $v0, $zero, .L801B28EC
     nop
    lui $a0, %hi(ifrit_cover_dots_area)
    addiu $a0, $a0, %lo(ifrit_cover_dots_area)
    lui $a1, %hi(ifrit_cover_dots)
    addiu $a1, $a1, %lo(ifrit_cover_dots)
    jal ImageQueueLoad
     addu $s0, $zero, $zero
    lui $t6, 0x900
    lui $t5, 0x2E80
    ori $t5, $t5, 0x80FF
    ori $s3, $zero, 0x10C
    ori $s2, $zero, 0x41
    ori $t7, $zero, 0xFF
    addu $t2, $zero, $zero
    addu $t1, $zero, $zero
    addu $s5, $zero, $zero
.L801B2548:
    lui $v0, %hi(ifrit_wave_strips)
    lw $v0, %lo(ifrit_wave_strips)($v0)
    addu $a3, $zero, $zero
    addu $v0, $s5, $v0
    lui $at, %hi(ifrit_next_strip)
    sw $v0, %lo(ifrit_next_strip)($at)
    slti $v0, $a3, 0x14
.L801B2564:
    beq $v0, $zero, .L801B2578
     sll $t0, $a3, 3
    addiu $v0, $a3, 0x1
    j .L801B257C
     sll $s1, $v0, 3
.L801B2578:
    ori $s1, $zero, 0xA6
.L801B257C:
    lui $v0, %hi(ifrit_next_strip)
    lw $v0, %lo(ifrit_next_strip)($v0)
    nop
    sw $t5, 0x4($v0)
    sb $zero, 0x1C($v0)
    sb $zero, 0xC($v0)
    lui $v1, %hi(ifrit_next_strip)
    lw $v1, %lo(ifrit_next_strip)($v1)
    addiu $a3, $a3, 0x1
    sw $t6, 0x0($v0)
    sh $s3, 0x16($v0)
    sb $t7, 0x24($v1)
    sb $t7, 0x14($v1)
    lui $v1, %hi(ifrit_next_strip)
    lw $v1, %lo(ifrit_next_strip)($v1)
    addu $v0, $t0, $zero
    sb $v0, 0x15($v1)
    sb $v0, 0xD($v1)
    lui $v1, %hi(ifrit_next_strip)
    lw $v1, %lo(ifrit_next_strip)($v1)
    addu $v0, $s1, $zero
    sb $v0, 0x25($v1)
    sb $v0, 0x1D($v1)
    lui $v1, %hi(ifrit_next_strip)
    lw $v1, %lo(ifrit_next_strip)($v1)
    addu $v0, $t0, $zero
    sh $v0, 0x12($v1)
    sh $v0, 0xA($v1)
    addu $v0, $s1, $zero
    sh $v0, 0x22($v1)
    sh $v0, 0x1A($v1)
    addiu $v1, $v1, 0x28
    slti $v0, $a3, 0x15
    lui $at, %hi(ifrit_next_strip)
    sw $v1, %lo(ifrit_next_strip)($at)
    bne $v0, $zero, .L801B2564
     slti $v0, $a3, 0x14
    addu $a3, $zero, $zero
.L801B2614:
    sll $t0, $a3, 3
    addiu $a1, $a3, 0x1
    lui $v0, %hi(ifrit_next_strip)
    lw $v0, %lo(ifrit_next_strip)($v0)
    sll $s1, $a1, 3
    sw $t5, 0x4($v0)
    sb $zero, 0x1C($v0)
    sb $zero, 0xC($v0)
    lui $v1, %hi(ifrit_next_strip)
    lw $v1, %lo(ifrit_next_strip)($v1)
    addiu $a0, $t0, -0x5A
    sw $t6, 0x0($v0)
    sh $s3, 0x16($v0)
    sb $s2, 0x24($v1)
    sb $s2, 0x14($v1)
    lui $v0, %hi(ifrit_next_strip)
    lw $v0, %lo(ifrit_next_strip)($v0)
    addu $a3, $a1, $zero
    sb $a0, 0x15($v0)
    sb $a0, 0xD($v0)
    lui $v0, %hi(ifrit_next_strip)
    lw $v0, %lo(ifrit_next_strip)($v0)
    addiu $v1, $s1, -0x5A
    sb $v1, 0x25($v0)
    sb $v1, 0x1D($v0)
    lui $v1, %hi(ifrit_next_strip)
    lw $v1, %lo(ifrit_next_strip)($v1)
    addu $v0, $t0, $zero
    sh $v0, 0x12($v1)
    sh $v0, 0xA($v1)
    addu $v0, $s1, $zero
    sh $v0, 0x22($v1)
    sh $v0, 0x1A($v1)
    addiu $v1, $v1, 0x28
    slti $v0, $a3, 0xB
    lui $at, %hi(ifrit_next_strip)
    sw $v1, %lo(ifrit_next_strip)($at)
    bne $v0, $zero, .L801B2614
     ori $t4, $zero, 0x41
    addu $a3, $zero, $zero
    ori $t3, $zero, 0x82
    slti $v0, $a3, 0x9
.L801B26BC:
    beq $v0, $zero, .L801B26D0
     sll $t0, $a3, 3
    addiu $v0, $a3, 0x1
    j .L801B26D4
     sll $s1, $v0, 3
.L801B26D0:
    ori $s1, $zero, 0x4E
.L801B26D4:
    lui $v0, %hi(ifrit_next_strip)
    lw $v0, %lo(ifrit_next_strip)($v0)
    addiu $a2, $t0, -0x5A
    sw $t5, 0x4($v0)
    sb $t4, 0x1C($v0)
    sb $t4, 0xC($v0)
    lui $v1, %hi(ifrit_next_strip)
    lw $v1, %lo(ifrit_next_strip)($v1)
    addiu $a1, $s1, -0x5A
    sw $t6, 0x0($v0)
    sh $s3, 0x16($v0)
    sb $t3, 0x24($v1)
    sb $t3, 0x14($v1)
    lui $v0, %hi(ifrit_next_strip)
    lw $v0, %lo(ifrit_next_strip)($v0)
    addiu $a0, $t0, 0x58
    sb $a2, 0x15($v0)
    sb $a2, 0xD($v0)
    lui $v0, %hi(ifrit_next_strip)
    lw $v0, %lo(ifrit_next_strip)($v0)
    addiu $a3, $a3, 0x1
    sb $a1, 0x25($v0)
    sb $a1, 0x1D($v0)
    lui $v0, %hi(ifrit_next_strip)
    lw $v0, %lo(ifrit_next_strip)($v0)
    addiu $v1, $s1, 0x58
    sh $a0, 0x12($v0)
    sh $a0, 0xA($v0)
    sh $v1, 0x22($v0)
    sh $v1, 0x1A($v0)
    addiu $v0, $v0, 0x28
    lui $at, %hi(ifrit_next_strip)
    sw $v0, %lo(ifrit_next_strip)($at)
    slti $v0, $a3, 0xA
    bne $v0, $zero, .L801B26BC
     slti $v0, $a3, 0x9
    ori $v1, $zero, 0x300
    ori $v0, $zero, 0x100
    ori $a0, $zero, 0xA6
    lui $at, %hi(D_801F0360)
    addu $at, $at, $t1
    sh $v0, %lo(D_801F0360)($at)
    ori $v0, $zero, 0x58
    lui $at, %hi(D_801F037A)
    addu $at, $at, $t1
    sh $v0, %lo(D_801F037A)($at)
    ori $v0, $zero, 0x341
    lui $at, %hi(D_801F038C)
    addu $at, $at, $t1
    sh $v0, %lo(D_801F038C)($at)
    ori $v0, $zero, 0x4E
    lui $at, %hi(D_801F0392)
    addu $at, $at, $t1
    sh $v0, %lo(D_801F0392)($at)
    lui $v0, 0x2E00
    lui $at, %hi(D_801F035C)
    addu $at, $at, $t1
    sh $v1, %lo(D_801F035C)($at)
    lui $at, %hi(D_801F035E)
    addu $at, $at, $t1
    sh $zero, %lo(D_801F035E)($at)
    lui $at, %hi(D_801F0362)
    addu $at, $at, $t1
    sh $a0, %lo(D_801F0362)($at)
    lui $at, %hi(D_801F0374)
    addu $at, $at, $t1
    sh $v1, %lo(D_801F0374)($at)
    lui $at, %hi(D_801F0376)
    addu $at, $at, $t1
    sh $a0, %lo(D_801F0376)($at)
    lui $at, %hi(D_801F0378)
    addu $at, $at, $t1
    sh $s2, %lo(D_801F0378)($at)
    lui $at, %hi(D_801F0370)
    addu $at, $at, $t1
    sh $t7, %lo(D_801F0370)($at)
    lui $at, %hi(D_801F038E)
    addu $at, $at, $t1
    sh $a0, %lo(D_801F038E)($at)
    lui $at, %hi(D_801F0390)
    addu $at, $at, $t1
    sh $s2, %lo(D_801F0390)($at)
    lui $at, %hi(D_801F0388)
    addu $at, $at, $t1
    sh $t7, %lo(D_801F0388)($at)
    lui $at, %hi(D_801F03E4)
    addu $at, $at, $t2
    sw $v0, %lo(D_801F03E4)($at)
    ori $v0, $zero, 0x12C
    lui $v1, %hi(ifrit_screen_covers)
    addiu $v1, $v1, %lo(ifrit_screen_covers)
    addu $v1, $t2, $v1
    lui $at, %hi(D_801F03F6)
    addu $at, $at, $t2
    sh $v0, %lo(D_801F03F6)($at)
    ori $v0, $zero, 0xFF
    lui $at, %hi(ifrit_screen_covers)
    addu $at, $at, $t2
    sw $t6, %lo(ifrit_screen_covers)($at)
    sb $v0, 0x24($v1)
    sb $v0, 0x1C($v1)
    sb $v0, 0x14($v1)
    lui $at, %hi(D_801F03EC)
    addu $at, $at, $t2
    sb $v0, %lo(D_801F03EC)($at)
    sb $v0, 0x25($v1)
    sb $v0, 0x1D($v1)
    sb $v0, 0x15($v1)
    lui $at, %hi(D_801F03ED)
    addu $at, $at, $t2
    sb $v0, %lo(D_801F03ED)($at)
    ori $v0, $zero, 0x140
    sh $zero, 0x18($v1)
    lui $at, %hi(D_801F03E8)
    addu $at, $at, $t2
    sh $zero, %lo(D_801F03E8)($at)
    sh $v0, 0x20($v1)
    lui $at, %hi(D_801F03F0)
    addu $at, $at, $t2
    sh $v0, %lo(D_801F03F0)($at)
    sh $zero, 0x12($v1)
    lui $at, %hi(D_801F03EA)
    addu $at, $at, $t2
    sh $zero, %lo(D_801F03EA)($at)
    sh $a0, 0x22($v1)
    lui $at, %hi(D_801F03FA)
    addu $at, $at, $t2
    sh $a0, %lo(D_801F03FA)($at)
    addiu $t2, $t2, 0x28
    addiu $t1, $t1, 0x48
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x2
    bne $v0, $zero, .L801B2548
     addiu $s5, $s5, 0x690
.L801B28EC:
    lh $a0, 0x2($s4)
    nop
    slti $v0, $a0, 0x5
    beq $v0, $zero, .L801B2928
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $a0, 7
    subu $v1, $v1, $a0
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    j .L801B2968
     addiu $s5, $v0, -0x80
.L801B2928:
    addiu $a0, $a0, -0x5
    slti $v0, $a0, 0x5
    bne $v0, $zero, .L801B2944
     lui $v0, 0x6666
    addiu $v0, $zero, -0x1
    j .L801B2DF4
     sh $v0, 0x0($s4)
.L801B2944:
    ori $v0, $v0, 0x6667
    sll $v1, $a0, 7
    subu $v1, $a0, $v1
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    addiu $s5, $v0, -0x1
.L801B2968:
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    lui $s0, %hi(ifrit_screen_copies)
    addiu $s0, $s0, %lo(ifrit_screen_copies)
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    jal SetPictureMove
     addu $a0, $a0, $s0
    lui $v1, %hi(battle_frame_side)
    lw $v1, %lo(battle_frame_side)($v1)
    lui $a3, %hi(battle_frame_side)
    lw $a3, %lo(battle_frame_side)($a3)
    lui $a2, %hi(battle_frame_side)
    lw $a2, %lo(battle_frame_side)($a2)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    addiu $a0, $a0, 0x4084
    sll $a1, $v0, 3
    addu $a1, $a1, $v0
    sll $a1, $a1, 3
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    sll $v1, $a3, 3
    addu $v1, $v1, $a3
    sll $v1, $v1, 3
    xori $a2, $a2, 0x1
    lui $at, %hi(D_801F0358)
    addu $at, $at, $v0
    sh $zero, %lo(D_801F0358)($at)
    sll $v0, $a2, 4
    subu $v0, $v0, $a2
    sll $v0, $v0, 4
    lui $at, %hi(D_801F035A)
    addu $at, $at, $v1
    sh $v0, %lo(D_801F035A)($at)
    jal AddPrim
     addu $a1, $a1, $s0
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    addiu $s1, $s0, 0x18
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    jal SetPictureMove
     addu $a0, $a0, $s1
    lui $a3, %hi(battle_frame_side)
    lw $a3, %lo(battle_frame_side)($a3)
    lui $a2, %hi(battle_frame_side)
    lw $a2, %lo(battle_frame_side)($a2)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    addiu $a0, $a0, 0x4084
    sll $a1, $v0, 3
    addu $a1, $a1, $v0
    sll $a1, $a1, 3
    sll $v1, $a3, 3
    addu $v1, $v1, $a3
    sll $v1, $v1, 3
    xori $a2, $a2, 0x1
    sll $v0, $a2, 4
    subu $v0, $v0, $a2
    sll $v0, $v0, 4
    lui $at, %hi(D_801F0372)
    addu $at, $at, $v1
    sh $v0, %lo(D_801F0372)($at)
    jal AddPrim
     addu $a1, $a1, $s1
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    addiu $s0, $s0, 0x30
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    jal SetPictureMove
     addu $a0, $a0, $s0
    lui $a3, %hi(battle_frame_side)
    lw $a3, %lo(battle_frame_side)($a3)
    lui $a2, %hi(battle_frame_side)
    lw $a2, %lo(battle_frame_side)($a2)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    addiu $a0, $a0, 0x4084
    sll $a1, $v0, 3
    addu $a1, $a1, $v0
    sll $a1, $a1, 3
    sll $v1, $a3, 3
    addu $v1, $v1, $a3
    sll $v1, $v1, 3
    xori $a2, $a2, 0x1
    sll $v0, $a2, 4
    subu $v0, $v0, $a2
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x58
    lui $at, %hi(D_801F038A)
    addu $at, $at, $v1
    sh $v0, %lo(D_801F038A)($at)
    jal AddPrim
     addu $a1, $a1, $s0
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    addiu $a0, $a0, 0x4084
    sll $a1, $v0, 2
    addu $a1, $a1, $v0
    sll $a1, $a1, 3
    lui $v0, %hi(ifrit_screen_covers)
    addiu $v0, $v0, %lo(ifrit_screen_covers)
    jal AddPrim
     addu $a1, $a1, $v0
    lh $v0, 0x2($s4)
    nop
    beq $v0, $zero, .L801B2DD0
     nop
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    addu $s0, $zero, $zero
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    lui $v1, %hi(ifrit_wave_strips)
    lw $v1, %lo(ifrit_wave_strips)($v1)
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    lui $at, %hi(ifrit_next_strip)
    sw $v0, %lo(ifrit_next_strip)($at)
    slti $v0, $s0, 0x14
.L801B2B88:
    beq $v0, $zero, .L801B2B9C
     sll $t0, $s0, 3
    addiu $v0, $s0, 0x1
    j .L801B2BA0
     sll $s1, $v0, 3
.L801B2B9C:
    ori $s1, $zero, 0xA6
.L801B2BA0:
    lui $v0, %hi(ifrit_next_strip)
    lw $v0, %lo(ifrit_next_strip)($v0)
    nop
    sb $s5, 0x4($v0)
    lh $a0, 0x2($s4)
    nop
    sll $a0, $a0, 3
    addu $a0, $t0, $a0
    jal rsin
     sll $a0, $a0, 6
    addiu $v0, $v0, 0x200
    lui $v1, %hi(ifrit_next_strip)
    lw $v1, %lo(ifrit_next_strip)($v1)
    sra $v0, $v0, 10
    sh $v0, 0x8($v1)
    addiu $v0, $v0, 0xFF
    sh $v0, 0x10($v1)
    lh $a0, 0x2($s4)
    nop
    sll $a0, $a0, 3
    addu $a0, $s1, $a0
    jal rsin
     sll $a0, $a0, 6
    addiu $v0, $v0, 0x200
    sra $v0, $v0, 10
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $a1, %hi(ifrit_next_strip)
    lw $a1, %lo(ifrit_next_strip)($a1)
    addiu $a0, $a0, 0x4084
    sh $v0, 0x18($a1)
    addiu $v0, $v0, 0xFF
    jal AddPrim
     sh $v0, 0x20($a1)
    lui $v0, %hi(ifrit_next_strip)
    lw $v0, %lo(ifrit_next_strip)($v0)
    addiu $s0, $s0, 0x1
    addiu $v0, $v0, 0x28
    lui $at, %hi(ifrit_next_strip)
    sw $v0, %lo(ifrit_next_strip)($at)
    slti $v0, $s0, 0x15
    bne $v0, $zero, .L801B2B88
     slti $v0, $s0, 0x14
    addu $s0, $zero, $zero
.L801B2C50:
    lui $v0, %hi(ifrit_next_strip)
    lw $v0, %lo(ifrit_next_strip)($v0)
    nop
    sb $s5, 0x4($v0)
    lh $a0, 0x2($s4)
    nop
    addu $a0, $a0, $s0
    jal rsin
     sll $a0, $a0, 9
    addiu $v0, $v0, 0x200
    sra $v0, $v0, 10
    addiu $v1, $v0, 0xFF
    addiu $v0, $v0, 0x140
    lui $a0, %hi(ifrit_next_strip)
    lw $a0, %lo(ifrit_next_strip)($a0)
    addiu $s0, $s0, 0x1
    sh $v1, 0x8($a0)
    sh $v0, 0x10($a0)
    lh $a0, 0x2($s4)
    sll $s1, $s0, 3
    sll $a0, $a0, 3
    addu $a0, $s1, $a0
    jal rsin
     sll $a0, $a0, 6
    addiu $v0, $v0, 0x200
    sra $v0, $v0, 10
    addiu $v1, $v0, 0xFF
    addiu $v0, $v0, 0x140
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $a1, %hi(ifrit_next_strip)
    lw $a1, %lo(ifrit_next_strip)($a1)
    addiu $a0, $a0, 0x4084
    sh $v1, 0x18($a1)
    jal AddPrim
     sh $v0, 0x20($a1)
    lui $v0, %hi(ifrit_next_strip)
    lw $v0, %lo(ifrit_next_strip)($v0)
    nop
    addiu $v0, $v0, 0x28
    lui $at, %hi(ifrit_next_strip)
    sw $v0, %lo(ifrit_next_strip)($at)
    slti $v0, $s0, 0xB
    bne $v0, $zero, .L801B2C50
     ori $s3, $zero, 0x8
    addu $s0, $zero, $zero
    ori $s2, $zero, 0x58
.L801B2D0C:
    slti $v0, $s0, 0x9
    beq $v0, $zero, .L801B2D1C
     ori $s1, $zero, 0xA6
    addiu $s1, $s3, 0x58
.L801B2D1C:
    lui $v0, %hi(ifrit_next_strip)
    lw $v0, %lo(ifrit_next_strip)($v0)
    nop
    sb $s5, 0x4($v0)
    lh $a0, 0x2($s4)
    addiu $s3, $s3, 0x8
    sll $a0, $a0, 3
    addu $a0, $s2, $a0
    jal rsin
     sll $a0, $a0, 6
    addiu $v0, $v0, 0x200
    sra $v0, $v0, 10
    addiu $v1, $v0, 0xFF
    lui $a0, %hi(ifrit_next_strip)
    lw $a0, %lo(ifrit_next_strip)($a0)
    addiu $v0, $v0, 0x140
    sh $v1, 0x8($a0)
    sh $v0, 0x10($a0)
    lh $a0, 0x2($s4)
    addiu $s0, $s0, 0x1
    sll $a0, $a0, 3
    addu $a0, $s1, $a0
    jal rsin
     sll $a0, $a0, 6
    addiu $v0, $v0, 0x200
    sra $v0, $v0, 10
    addiu $v1, $v0, 0xFF
    addiu $v0, $v0, 0x140
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $a1, %hi(ifrit_next_strip)
    lw $a1, %lo(ifrit_next_strip)($a1)
    addiu $a0, $a0, 0x4084
    sh $v1, 0x18($a1)
    jal AddPrim
     sh $v0, 0x20($a1)
    lui $v0, %hi(ifrit_next_strip)
    lw $v0, %lo(ifrit_next_strip)($v0)
    nop
    addiu $v0, $v0, 0x28
    lui $at, %hi(ifrit_next_strip)
    sw $v0, %lo(ifrit_next_strip)($at)
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B2D0C
     addiu $s2, $s2, 0x8
.L801B2DD0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2DF4
     nop
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B2DF4:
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
