# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 8001CDA4 DrawUnusedMenuPicture
# WHAT IT DOES: Draws a picture of 64 by 64 at a fixed place. Nothing is known to call it.
# HOW: One textured rectangle from the page at 832, 0.
# Entry: nothing. Exit: one packet.
.section .text.DrawUnusedMenuPicture, "ax", @progbits
.globl DrawUnusedMenuPicture
DrawUnusedMenuPicture:
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal SetPolyFT4
     nop
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $zero, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $v1, $zero, 0x5
    sh $v1, 0xA($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a0, $zero, 0x40
    sh $a0, 0x10($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $v1, 0x12($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $zero, 0x18($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $v1, $zero, 0x45
    sh $v1, 0x1A($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $a0, 0x20($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $v1, 0x22($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0xC($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0xD($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $v1, $zero, 0x80
    sb $v1, 0x14($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0x15($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0x1C($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x1D($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a1, $zero, 0x1FE
    sb $v1, 0x24($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $a0, $zero, $zero
    jal GetClut
     sb $v1, 0x25($v0)
    ori $a0, $zero, 0x1
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x340
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addu $a3, $zero, $zero
    jal GetTPage
     sh $v0, 0xE($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    sh $v0, 0x16($v1)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    jal AddPrim
     nop
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    addiu $v0, $v0, 0x28
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001CF3C DrawPartyPortraitLow
# WHAT IT DOES: Draws the portrait of a member of the party.
# HOW: The three portraits share a page; each has a palette of its own.
# Entry: the place and size on the screen, the place and size in the page, the member, whether it is
#      see-through. Exit: one packet.
.section .text.DrawPartyPortraitLow, "ax", @progbits
.globl DrawPartyPortraitLow
DrawPartyPortraitLow:
    addiu $sp, $sp, -0x50
    sw $s4, 0x38($sp)
    addu $s4, $a0, $zero
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    lw $t0, 0x70($sp)
    sw $s0, 0x28($sp)
    lw $s0, 0x74($sp)
    sw $s7, 0x44($sp)
    lhu $s7, 0x60($sp)
    sw $s2, 0x30($sp)
    lhu $s2, 0x64($sp)
    sw $s5, 0x3C($sp)
    addu $s5, $a1, $zero
    sw $s6, 0x40($sp)
    sw $t0, 0x20($sp)
    lhu $t0, 0x68($sp)
    addu $s6, $a2, $zero
    sw $fp, 0x48($sp)
    sh $t0, 0x10($sp)
    lhu $t0, 0x6C($sp)
    addu $fp, $a3, $zero
    sw $ra, 0x4C($sp)
    sw $s3, 0x34($sp)
    sw $s1, 0x2C($sp)
    jal SetPolyFT4
     sh $t0, 0x18($sp)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    addu $s3, $s4, $zero
    sll $s0, $s0, 16
    beq $s0, $zero, .L8001CFD8
     addu $s1, $s5, $zero
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetSemiTrans
     ori $a1, $zero, 0x1
.L8001CFD8:
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s3, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s1, 0xA($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $a0, $s4, $s6
    sh $a0, 0x10($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s1, 0x12($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s3, 0x18($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $v1, $s5, $fp
    sh $v1, 0x1A($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $a0, 0x20($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $v1, 0x22($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s7, 0xC($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $v1, $s7, $zero
    sb $s2, 0xD($v0)
    lhu $t0, 0x10($sp)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $a1, $t0, $v1
    sb $a1, 0x14($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s2, 0x15($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x1C($v0)
    lhu $t0, 0x18($sp)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $v1, $s2, $t0
    sb $v1, 0x1D($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a0, $zero, 0x100
    sb $a1, 0x24($v0)
    lw $t0, 0x20($sp)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    sll $a1, $t0, 16
    sra $a1, $a1, 16
    addiu $a1, $a1, 0x1E0
    jal GetClut
     sb $v1, 0x25($v0)
    ori $a0, $zero, 0x1
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x3C0
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $a3, $zero, 0x100
    jal GetTPage
     sh $v0, 0xE($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    sh $v0, 0x16($v1)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    jal AddPrim
     nop
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    addiu $v0, $v0, 0x28
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    lw $ra, 0x4C($sp)
    lw $fp, 0x48($sp)
    lw $s7, 0x44($sp)
    lw $s6, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine main 8001D180 DrawCharacterPortraitLow
# WHAT IT DOES: Draws the portrait of any character.
# HOW: As for a member of the party, from the page with all portraits.
# Entry: the place and size on the screen, the place and size in the page, the character, whether it is
#      see-through. Exit: one packet.
.section .text.DrawCharacterPortraitLow, "ax", @progbits
.globl DrawCharacterPortraitLow
DrawCharacterPortraitLow:
    addiu $sp, $sp, -0x50
    sw $s4, 0x38($sp)
    addu $s4, $a0, $zero
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    lw $t0, 0x70($sp)
    sw $s0, 0x28($sp)
    lw $s0, 0x74($sp)
    sw $s7, 0x44($sp)
    lhu $s7, 0x60($sp)
    sw $s2, 0x30($sp)
    lhu $s2, 0x64($sp)
    sw $s5, 0x3C($sp)
    addu $s5, $a1, $zero
    sw $s6, 0x40($sp)
    sw $t0, 0x20($sp)
    lhu $t0, 0x68($sp)
    addu $s6, $a2, $zero
    sw $fp, 0x48($sp)
    sh $t0, 0x10($sp)
    lhu $t0, 0x6C($sp)
    addu $fp, $a3, $zero
    sw $ra, 0x4C($sp)
    sw $s3, 0x34($sp)
    sw $s1, 0x2C($sp)
    jal SetPolyFT4
     sh $t0, 0x18($sp)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    addu $s3, $s4, $zero
    sll $s0, $s0, 16
    beq $s0, $zero, .L8001D21C
     addu $s1, $s5, $zero
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetSemiTrans
     ori $a1, $zero, 0x1
.L8001D21C:
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s3, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s1, 0xA($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $a0, $s4, $s6
    sh $a0, 0x10($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s1, 0x12($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s3, 0x18($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $v1, $s5, $fp
    sh $v1, 0x1A($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $a0, 0x20($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $v1, 0x22($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s7, 0xC($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $v1, $s7, $zero
    sb $s2, 0xD($v0)
    lhu $t0, 0x10($sp)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $a1, $t0, $v1
    sb $a1, 0x14($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s2, 0x15($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x1C($v0)
    lhu $t0, 0x18($sp)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $v1, $s2, $t0
    sb $v1, 0x1D($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a0, $zero, 0x180
    sb $a1, 0x24($v0)
    lw $t0, 0x20($sp)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    sll $a1, $t0, 16
    sra $a1, $a1, 16
    jal GetClut
     sb $v1, 0x25($v0)
    ori $a0, $zero, 0x1
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x340
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $a3, $zero, 0x100
    jal GetTPage
     sh $v0, 0xE($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    sh $v0, 0x16($v1)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    jal AddPrim
     nop
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    addiu $v0, $v0, 0x28
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    lw $ra, 0x4C($sp)
    lw $fp, 0x48($sp)
    lw $s7, 0x44($sp)
    lw $s6, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine main 8001D3C0 DrawYellowDot
# WHAT IT DOES: Draws a yellow dot. Nothing is known to call it.
# HOW: One tile of a single pixel.
# Entry: the place. Exit: one packet.
.section .text.DrawYellowDot, "ax", @progbits
.globl DrawYellowDot
DrawYellowDot:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    sw $s1, 0x14($sp)
    sw $ra, 0x18($sp)
    jal SetTile1
     addu $s1, $a1, $zero
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s0, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s1, 0xA($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $v1, $zero, 0xFF
    sb $v1, 0x4($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x5($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $zero, 0x6($v0)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    jal AddPrim
     nop
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    addiu $v0, $v0, 0xC
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8001D47C DrawLevelLine
# WHAT IT DOES: Draws a level line.
# HOW: The colour is one number, red in the upper byte.
# Entry: the two ends, the height, the colour. Exit: one packet.
.section .text.DrawLevelLine, "ax", @progbits
.globl DrawLevelLine
DrawLevelLine:
    addiu $sp, $sp, -0x28
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    sw $s0, 0x10($sp)
    addu $s0, $a3, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $a1, $zero
    sw $s1, 0x14($sp)
    sw $ra, 0x20($sp)
    jal SetLineF2
     addu $s1, $a2, $zero
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    sra $v0, $s0, 16
    sb $v0, 0x4($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    sra $v0, $s0, 8
    sb $v0, 0x5($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s0, 0x6($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    sh $s2, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s1, 0xA($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s3, 0xC($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s1, 0xE($v0)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    jal AddPrim
     nop
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    addiu $v0, $v0, 0x10
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 8001D56C DrawLine
# WHAT IT DOES: Draws a line, yellow or grey. Nothing is known to call it.
# HOW: One line packet.
# Entry: the two ends, whether it is yellow. Exit: one packet.
.section .text.DrawLine, "ax", @progbits
.globl DrawLine
DrawLine:
    addiu $sp, $sp, -0x28
    lh $v0, 0x38($sp)
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a2, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $a3, $zero
    beq $v0, $zero, .L8001D5DC
     sw $ra, 0x20($sp)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetLineF2
     nop
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $v1, $zero, 0xFF
    sb $v1, 0x4($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x5($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    j .L8001D61C
     sb $zero, 0x6($v0)
.L8001D5DC:
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetLineF2
     nop
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $v1, $zero, 0x80
    sb $v1, 0x4($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x5($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $v1, 0x6($v0)
.L8001D61C:
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    sh $s0, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s1, 0xA($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s2, 0xC($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s3, 0xE($v0)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    jal AddPrim
     nop
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    addiu $v0, $v0, 0x10
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 8001D6A8 DrawFieldWindowTextLow
# WHAT IT DOES: Draws the text of a window, letter by letter.
# HOW: 231 is a new line; 232, 233 and 255 end the text; 246 to 249 are pictures of the pad's buttons;
#      250 to 254 take the next letter from another part of the font. Behind a 254 the codes from 210
#      on are orders: a colour, or a switch for blinking, running colours or letters of equal width. A
#      letter that does not fit starts a new line. The width table has the space before a letter in the
#      upper three bits. In the Japanese release the characters behind 253 and 254 lie on a second page,
#      so the page is named again after each letter.
# Entry: the place, the right edge, the text; window_letters_left letters are shown. Exit: the height of the last
#      line; window_letters_read counts the codes, window_text_lines the lines.
.section .text.DrawFieldWindowTextLow, "ax", @progbits
.globl DrawFieldWindowTextLow
DrawFieldWindowTextLow:
    addiu $sp, $sp, -0x58
    sw $s0, 0x30($sp)
    addu $s0, $a3, $zero
    sw $s2, 0x38($sp)
    addu $s2, $a0, $zero
    sw $fp, 0x50($sp)
    addu $fp, $a1, $zero
    sw $ra, 0x54($sp)
    sw $s7, 0x4C($sp)
    sw $s6, 0x48($sp)
    sw $s5, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s1, 0x34($sp)
    sh $a2, 0x18($sp)
    sh $zero, 0x28($sp)
    sh $zero, 0x20($sp)
.L8001D6EC:
    lh $v0, %gp_rel(window_letters_left)($gp)
    lbu $a0, 0x0($s0)
    beq $v0, $zero, .L8001DD94
     andi $v1, $a0, 0xFF
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L8001DD94
     addiu $v0, $a0, 0x18
    andi $v0, $v0, 0xFF
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L8001DD94
     ori $v0, $zero, 0xE7
    bne $v1, $v0, .L8001D744
     addiu $v1, $v1, -0xFA
    ori $s2, $zero, 0x8
    addiu $fp, $fp, 0x10
    addiu $s0, $s0, 0x1
    lw $v0, %gp_rel(window_text_lines)($gp)
    lw $v1, %gp_rel(window_letters_read)($gp)
    addiu $v0, $v0, 0x1
    sw $v0, %gp_rel(window_text_lines)($gp)
    j .L8001DD64
     addiu $v1, $v1, 0x1
.L8001D744:
    sltiu $v0, $v1, 0x5
    beq $v0, $zero, .L8001D894
     addu $s3, $zero, $zero
    sll $v0, $v1, 2
    lui $at, %hi(D_80010300)
    addiu $at, $at, %lo(D_80010300)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L8001D770:
    addiu $s0, $s0, 0x1
    ori $s4, $zero, 0x84
    lw $v0, %gp_rel(window_letters_read)($gp)
    j .L8001D7C4
     ori $s7, $zero, 0xE7
.L8001D784:
    addiu $s0, $s0, 0x1
    addu $s4, $zero, $zero
    ori $s3, $zero, 0x10
    lw $v0, %gp_rel(window_letters_read)($gp)
    j .L8001D7C4
     ori $s7, $zero, 0x1B9
.L8001D79C:
    addiu $s0, $s0, 0x1
    ori $s4, $zero, 0x84
    ori $s3, $zero, 0x10
    lw $v0, %gp_rel(window_letters_read)($gp)
    j .L8001D7C4
     ori $s7, $zero, 0x2A0
.L8001D7B4:
    addiu $s0, $s0, 0x1
    ori $s4, $zero, 0x84
    lw $v0, %gp_rel(window_letters_read)($gp)
    ori $s7, $zero, 0x372
.L8001D7C4:
    addiu $v0, $v0, 0x1
    sw $v0, %gp_rel(window_letters_read)($gp)
    j .L8001DAB0
     nop
.L8001D7D4:
    lw $v1, %gp_rel(window_letters_read)($gp)
    addiu $s0, $s0, 0x1
    addiu $v0, $v1, 0x1
    sw $v0, %gp_rel(window_letters_read)($gp)
    lbu $v0, 0x0($s0)
    nop
    sltiu $v0, $v0, 0xD2
    beq $v0, $zero, .L8001D808
     addiu $v0, $v1, 0x2
    ori $s4, $zero, 0x84
    ori $s3, $zero, 0x10
    j .L8001DAB0
     ori $s7, $zero, 0x444
.L8001D808:
    sw $v0, %gp_rel(window_letters_read)($gp)
    lbu $a0, 0x0($s0)
    nop
    andi $v1, $a0, 0xFF
    sltiu $v0, $v1, 0xDA
    beq $v0, $zero, .L8001D830
     addiu $v0, $a0, -0xD2
    sh $v0, %gp_rel(window_text_colour)($gp)
    j .L8001DD68
     addiu $s0, $s0, 0x1
.L8001D830:
    ori $v0, $zero, 0xDA
    bne $v1, $v0, .L8001D854
     ori $v0, $zero, 0xDB
    lhu $v0, %gp_rel(window_text_blinks)($gp)
    nop
    xori $v0, $v0, 0x1
    sh $v0, %gp_rel(window_text_blinks)($gp)
    j .L8001DD68
     addiu $s0, $s0, 0x1
.L8001D854:
    bne $v1, $v0, .L8001D874
     ori $v0, $zero, 0xE9
    lhu $v0, %gp_rel(window_text_rainbow)($gp)
    nop
    xori $v0, $v0, 0x1
    sh $v0, %gp_rel(window_text_rainbow)($gp)
    j .L8001DD68
     addiu $s0, $s0, 0x1
.L8001D874:
    bne $v1, $v0, .L8001DAB0
     nop
    lw $v0, %gp_rel(window_text_equal_width)($gp)
    nop
    xori $v0, $v0, 0x1
    sw $v0, %gp_rel(window_text_equal_width)($gp)
    j .L8001DD68
     addiu $s0, $s0, 0x1
.L8001D894:
    addiu $v0, $a0, 0xA
    andi $v0, $v0, 0xFF
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L8001DAA8
     addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x380
    ori $a3, $zero, 0x100
    ori $v0, $zero, 0x100
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $v0, 0x14($sp)
    jal GetTPage
     sh $v0, 0x16($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    andi $a2, $v0, 0xFFFF
    jal DrawModeAdd
     addiu $a3, $sp, 0x10
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x4
    sb $v0, 0x3($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x64
    sb $v0, 0x7($v1)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    lw $v0, %gp_rel(window_text_see_through)($gp)
    nop
    beq $v0, $zero, .L8001D930
     nop
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetSemiTrans
     ori $a1, $zero, 0x1
.L8001D930:
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s2, 0x8($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $fp, -0x2
    sh $v0, 0xA($v1)
    lbu $v0, 0x0($s0)
    nop
    addiu $v1, $v0, -0xF6
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L8001D9AC
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L8001D980
     nop
    beq $v1, $zero, .L8001D99C
     ori $a0, $zero, 0x100
    j .L8001D9F0
     nop
.L8001D980:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L8001D9BC
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L8001D9CC
     ori $v1, $zero, 0x70
    j .L8001D9F0
     ori $a0, $zero, 0x100
.L8001D99C:
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    j .L8001D9D4
     ori $v1, $zero, 0x60
.L8001D9AC:
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    j .L8001D9D4
     ori $v1, $zero, 0x90
.L8001D9BC:
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    j .L8001D9D4
     ori $v1, $zero, 0x80
.L8001D9CC:
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
.L8001D9D4:
    nop
    sb $v1, 0xC($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $t0, $zero, 0x40
    sb $t0, 0xD($v0)
    ori $a0, $zero, 0x100
.L8001D9F0:
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $v1, $zero, 0x10
    sh $v1, 0x10($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a1, $zero, 0x1EA
    jal GetClut
     sh $v1, 0x12($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    nop
    sh $v0, 0xE($v1)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    addiu $v0, $a1, 0x14
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     addiu $s0, $s0, 0x1
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3C0
    lhu $v1, %gp_rel(window_letters_left)($gp)
    ori $v0, $zero, 0x100
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $v0, 0x14($sp)
    sh $v0, 0x16($sp)
    addiu $v1, $v1, -0x1
    sh $v1, %gp_rel(window_letters_left)($gp)
    jal GetTPage
     ori $a3, $zero, 0x100
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    andi $a2, $v0, 0xFFFF
    jal DrawModeAdd
     addiu $a3, $sp, 0x10
    lw $v0, %gp_rel(window_letters_read)($gp)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, %gp_rel(window_letters_read)($gp)
    j .L8001DD68
     addiu $s2, $s2, 0x10
.L8001DAA8:
    addu $s7, $zero, $zero
    addu $s4, $zero, $zero
.L8001DAB0:
    lh $v0, %gp_rel(window_text_blinks)($gp)
    nop
    bne $v0, $zero, .L8001DAD8
     nop
    lh $v0, %gp_rel(window_text_rainbow)($gp)
    nop
    beq $v0, $zero, .L8001DB20
     nop
    j .L8001DAE8
     nop
.L8001DAD8:
    lh $v0, %gp_rel(window_text_rainbow)($gp)
    nop
    beq $v0, $zero, .L8001DB08
     nop
.L8001DAE8:
    lhu $v0, %gp_rel(window_frame_count)($gp)
    lhu $t0, 0x28($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 18
    subu $v0, $v0, $t0
    andi $v0, $v0, 0x7
    j .L8001DB44
     ori $s1, $v0, 0x1F0
.L8001DB08:
    lhu $v0, %gp_rel(window_frame_count)($gp)
    nop
    srl $v0, $v0, 2
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L8001DB2C
     nop
.L8001DB20:
    lhu $v0, %gp_rel(window_text_colour)($gp)
    j .L8001DB44
     addiu $s1, $v0, 0x1F0
.L8001DB2C:
    lh $v0, %gp_rel(window_text_colour)($gp)
    nop
    bne $v0, $zero, .L8001DB44
     ori $s1, $zero, 0x1F0
    j .L8001DD68
     addu $s2, $s2, $s3
.L8001DB44:
    lui $v1, 0x30C3
    lbu $v0, 0x0($s0)
    ori $v1, $v1, 0xC31
    sll $v0, $v0, 16
    sra $a1, $v0, 16
    mult $a1, $v1
    sra $v0, $v0, 31
    mfhi $t0
    sra $a0, $t0, 2
    subu $a0, $a0, $v0
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    subu $v0, $a1, $v0
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $s6, $v1, 2
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $s4, $s4, $v0
    sll $a0, $s2, 16
    sll $v0, $s7, 16
    sra $v0, $v0, 16
    addu $s5, $a1, $v0
    lui $v1, %hi(letter_widths)
    lw $v1, %lo(letter_widths)($v1)
    sra $a0, $a0, 16
    addu $a1, $v1, $s5
    lbu $v1, 0x0($a1)
    lhu $t0, 0x18($sp)
    srl $v0, $v1, 5
    andi $v1, $v1, 0x1F
    addu $v0, $v0, $v1
    addu $a0, $a0, $v0
    sll $v0, $t0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $a0
    beq $v0, $zero, .L8001DC0C
     nop
    ori $s2, $zero, 0x8
    lw $v0, %gp_rel(window_text_lines)($gp)
    addiu $fp, $fp, 0x10
    addiu $v0, $v0, 0x1
    sw $v0, %gp_rel(window_text_lines)($gp)
.L8001DC0C:
    lw $v0, %gp_rel(window_text_equal_width)($gp)
    nop
    bne $v0, $zero, .L8001DC2C
     nop
    lbu $v0, 0x0($a1)
    nop
    srl $v0, $v0, 5
    addu $s2, $s2, $v0
.L8001DC2C:
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x4
    sb $v0, 0x3($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x64
    sb $v0, 0x7($v1)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    lw $v0, %gp_rel(window_text_see_through)($gp)
    nop
    beq $v0, $zero, .L8001DC7C
     nop
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetSemiTrans
     ori $a1, $zero, 0x1
.L8001DC7C:
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    sll $a0, $s3, 16
    sh $s2, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    sra $a0, $a0, 16
    sh $fp, 0xA($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a0, $a0, 0x100
    sb $s6, 0xC($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $v1, $zero, 0xC
    sb $s4, 0xD($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    sll $a1, $s1, 16
    sh $v1, 0x10($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    sra $a1, $a1, 16
    jal GetClut
     sh $v1, 0x12($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    nop
    sh $v0, 0xE($v1)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    addiu $v0, $a1, 0x14
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     nop
    lw $v0, %gp_rel(window_text_equal_width)($gp)
    nop
    bne $v0, $zero, .L8001DD48
     nop
    lui $v0, %hi(letter_widths)
    lw $v0, %lo(letter_widths)($v0)
    nop
    addu $v0, $v0, $s5
    lbu $v0, 0x0($v0)
    nop
    andi $v0, $v0, 0x1F
    j .L8001DD4C
     addu $s2, $s2, $v0
.L8001DD48:
    addiu $s2, $s2, 0xD
.L8001DD4C:
    addiu $s0, $s0, 0x1
    lhu $v0, %gp_rel(window_letters_left)($gp)
    lw $v1, %gp_rel(window_letters_read)($gp)
    addiu $v0, $v0, -0x1
    addiu $v1, $v1, 0x1
    sh $v0, %gp_rel(window_letters_left)($gp)
.L8001DD64:
    sw $v1, %gp_rel(window_letters_read)($gp)
.L8001DD68:
    lhu $t0, 0x20($sp)
    nop
    addiu $v0, $t0, 0x1
    sh $v0, 0x20($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lhu $t0, 0x28($sp)
    slti $v0, $v0, 0x400
    addiu $t0, $t0, 0x1
    bne $v0, $zero, .L8001D6EC
     sh $t0, 0x28($sp)
.L8001DD94:
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x380
    ori $a3, $zero, 0x100
    ori $v0, $zero, 0x100
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $v0, 0x14($sp)
    jal GetTPage
     sh $v0, 0x16($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    andi $a2, $v0, 0xFFFF
    jal DrawModeAdd
     addiu $a3, $sp, 0x10
    sll $v0, $fp, 16
    sra $v0, $v0, 16
    lw $ra, 0x54($sp)
    lw $fp, 0x50($sp)
    lw $s7, 0x4C($sp)
    lw $s6, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @table main 80010300 D_80010300
.section .rodata.D_80010300, "a", @progbits
.globl D_80010300
D_80010300:
    .word .L8001D770
    .word .L8001D784
    .word .L8001D79C
    .word .L8001D7B4
    .word .L8001D7D4

# @routine main 8001DE0C SetMenuRect
# WHAT IT DOES: Fills a rectangle.
# HOW: Four stores.
# Entry: the rectangle, its place and size. Exit: the rectangle.
.section .text.SetMenuRect, "ax", @progbits
.globl SetMenuRect
SetMenuRect:
    lw $v0, 0x10($sp)
    sh $a1, 0x0($a0)
    sh $a2, 0x2($a0)
    sh $a3, 0x4($a0)
    jr $ra
     sh $v0, 0x6($a0)

# @routine main 8001DE24 MoveMenuRect
# WHAT IT DOES: Moves a rectangle.
# HOW: Two sums.
# Entry: the rectangle, the distance. Exit: the rectangle.
.section .text.MoveMenuRect, "ax", @progbits
.globl MoveMenuRect
MoveMenuRect:
    lhu $v0, 0x0($a0)
    lhu $v1, 0x2($a0)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0x0($a0)
    jr $ra
     sh $v1, 0x2($a0)

# @routine main 8001DE40 CopyMenuRect
# WHAT IT DOES: Copies a rectangle.
# HOW: Field by field.
# Entry: where to, where from. Exit: the copy.
.section .text.CopyMenuRect, "ax", @progbits
.globl CopyMenuRect
CopyMenuRect:
    lhu $v0, 0x0($a1)
    nop
    sh $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sh $v0, 0x2($a0)
    lhu $v0, 0x4($a1)
    nop
    sh $v0, 0x4($a0)
    lhu $v0, 0x6($a1)
    jr $ra
     sh $v0, 0x6($a0)

# @routine main 8001DE70 SaveWindowColours
# WHAT IT DOES: Keeps the colours of the windows aside.
# HOW: Three bytes for each of the four corners.
# Entry: nothing. Exit: the copy.
.section .text.SaveWindowColours, "ax", @progbits
.globl SaveWindowColours
SaveWindowColours:
    addu $v1, $zero, $zero
.L8001DE74:
    lui $at, %hi(window_colours)
    addiu $at, $at, %lo(window_colours)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(kept_window_colours)
    addiu $at, $at, %lo(kept_window_colours)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xC
    bne $v0, $zero, .L8001DE74
     nop
    jr $ra
     nop

# @routine main 8001DEB0 RestoreWindowColours
# WHAT IT DOES: Gives the windows back the colours that were kept aside.
# HOW: The same copy the other way.
# Entry: nothing. Exit: the colours.
.section .text.RestoreWindowColours, "ax", @progbits
.globl RestoreWindowColours
RestoreWindowColours:
    addu $v1, $zero, $zero
.L8001DEB4:
    lui $at, %hi(kept_window_colours)
    addiu $at, $at, %lo(kept_window_colours)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(window_colours)
    addiu $at, $at, %lo(window_colours)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xC
    bne $v0, $zero, .L8001DEB4
     nop
    jr $ra
     nop

# @routine main 8001DEF0 UseWindowColours
# WHAT IT DOES: Gives the windows other colours.
# HOW: Copies the twelve bytes.
# Entry: the colours. Exit: the windows' colours.
.section .text.UseWindowColours, "ax", @progbits
.globl UseWindowColours
UseWindowColours:
    addu $v1, $zero, $zero
.L8001DEF4:
    lbu $v0, 0x0($a0)
    nop
    lui $at, %hi(window_colours)
    addiu $at, $at, %lo(window_colours)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xC
    bne $v0, $zero, .L8001DEF4
     addiu $a0, $a0, 0x1
    jr $ra
     nop

# @routine main 8001DF24 DrawColourRect
# WHAT IT DOES: Draws a rectangle of one colour.
# HOW: One tile.
# Entry: the rectangle, the colour. Exit: one packet.
.section .text.DrawColourRect, "ax", @progbits
.globl DrawColourRect
DrawColourRect:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $a1, $zero
    ori $a1, $zero, 0x1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x3
    sw $s1, 0x14($sp)
    addu $s1, $a2, $zero
    sw $ra, 0x20($sp)
    sw $s2, 0x18($sp)
    sb $v0, 0x3($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x60
    sb $v0, 0x7($v1)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetShadeTex
     addu $s2, $a3, $zero
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x0($s0)
    nop
    sh $v0, 0x8($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x2($s0)
    nop
    sh $v0, 0xA($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x4($s0)
    nop
    sh $v0, 0xC($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x6($s0)
    nop
    sh $v0, 0xE($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s3, 0x4($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s1, 0x5($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s2, 0x6($v0)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    addiu $v0, $a1, 0x10
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     nop
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 8001E040 DrawMenuWindowLow
# WHAT IT DOES: Draws a window: the frame and the shaded ground.
# HOW: The four edges are strips that repeat a small part of the page, left out when the window is too
#      small for them. Then come the corners, and last the ground with a colour at each corner, so it
#      lies under them. It is see-through while window_ground_see_through is set.
# Entry: the window. Exit: the packets.
.section .text.DrawMenuWindowLow, "ax", @progbits
.globl DrawMenuWindowLow
DrawMenuWindowLow:
    addiu $sp, $sp, -0x38
    sw $s5, 0x2C($sp)
    addu $s5, $a0, $zero
    sw $ra, 0x30($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    lh $v0, 0x4($s5)
    nop
    slti $v0, $v0, 0x9
    bne $v0, $zero, .L8001E2A4
     ori $s2, $zero, 0x4
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s2, 0x3($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $s1, $zero, 0x64
    sb $s1, 0x7($v0)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    lhu $v0, 0x0($s5)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, 0x4
    sh $v0, 0x8($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x2($s5)
    nop
    sh $v0, 0xA($v1)
    lhu $v0, 0x4($s5)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, -0x8
    sh $v0, 0x10($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $s3, $zero, 0x4
    sh $s3, 0x12($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a0, $zero, 0x100
    sb $zero, 0xC($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a1, $zero, 0x1E0
    jal GetClut
     sb $zero, 0xD($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    nop
    sh $v0, 0xE($v1)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    addiu $v0, $a1, 0x14
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     ori $s0, $zero, 0x10
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3C0
    ori $a3, $zero, 0x100
    ori $v0, $zero, 0xE0
    sh $zero, 0x10($sp)
    sh $v0, 0x12($sp)
    sh $s0, 0x14($sp)
    jal GetTPage
     sh $s0, 0x16($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    andi $a2, $v0, 0xFFFF
    jal DrawModeAdd
     addiu $a3, $sp, 0x10
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s2, 0x3($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s1, 0x7($v0)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    lhu $v0, 0x0($s5)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, 0x4
    sh $v0, 0x8($v1)
    lhu $v0, 0x2($s5)
    lhu $v1, 0x6($s5)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, -0x4
    sh $v0, 0xA($v1)
    lhu $v0, 0x4($s5)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, -0x8
    sh $v0, 0x10($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a0, $zero, 0x100
    sh $s3, 0x12($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a1, $zero, 0x1E0
    sb $zero, 0xC($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0xC
    jal GetClut
     sb $v0, 0xD($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    nop
    sh $v0, 0xE($v1)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    addiu $v0, $a1, 0x14
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     nop
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3C0
    ori $a3, $zero, 0x100
    ori $v0, $zero, 0xE8
    sh $s0, 0x10($sp)
    sh $v0, 0x12($sp)
    sh $s0, 0x14($sp)
    jal GetTPage
     sh $s0, 0x16($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    andi $a2, $v0, 0xFFFF
    jal DrawModeAdd
     addiu $a3, $sp, 0x10
.L8001E2A4:
    lh $v0, 0x6($s5)
    nop
    slti $v0, $v0, 0x9
    bne $v0, $zero, .L8001E4E0
     ori $s4, $zero, 0x4
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s4, 0x3($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $s3, $zero, 0x64
    sb $s3, 0x7($v0)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    lhu $v0, 0x0($s5)
    lhu $v1, 0x4($s5)
    ori $a0, $zero, 0x100
    addu $v0, $v0, $v1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, -0x4
    sh $v0, 0x8($v1)
    lhu $v0, 0x2($s5)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, 0x4
    sh $v0, 0xA($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $s2, $zero, 0x4
    sh $s2, 0x10($v0)
    lhu $v0, 0x6($s5)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, -0x8
    sh $v0, 0x12($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0xC
    sb $v0, 0xC($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a1, $zero, 0x1E0
    jal GetClut
     sb $zero, 0xD($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    nop
    sh $v0, 0xE($v1)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    addiu $v0, $a1, 0x14
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     ori $s0, $zero, 0x10
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3C0
    ori $a3, $zero, 0x100
    ori $s1, $zero, 0xF0
    sh $s0, 0x10($sp)
    sh $s1, 0x12($sp)
    sh $s0, 0x14($sp)
    jal GetTPage
     sh $s0, 0x16($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    andi $a2, $v0, 0xFFFF
    jal DrawModeAdd
     addiu $a3, $sp, 0x10
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s4, 0x3($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s3, 0x7($v0)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x0($s5)
    nop
    sh $v0, 0x8($v1)
    lhu $v0, 0x2($s5)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, 0x4
    sh $v0, 0xA($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s2, 0x10($v0)
    lhu $v0, 0x6($s5)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, -0x8
    sh $v0, 0x12($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a0, $zero, 0x100
    sb $zero, 0xC($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a1, $zero, 0x1E0
    jal GetClut
     sb $zero, 0xD($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    nop
    sh $v0, 0xE($v1)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    addiu $v0, $a1, 0x14
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     nop
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3C0
    ori $a3, $zero, 0x100
    sh $zero, 0x10($sp)
    sh $s1, 0x12($sp)
    sh $s0, 0x14($sp)
    jal GetTPage
     sh $s0, 0x16($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    andi $a2, $v0, 0xFFFF
    jal DrawModeAdd
     addiu $a3, $sp, 0x10
.L8001E4E0:
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $s2, $zero, 0x4
    sb $s2, 0x3($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $s1, $zero, 0x64
    sb $s1, 0x7($v0)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x0($s5)
    nop
    sh $v0, 0x8($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x2($s5)
    nop
    sh $v0, 0xA($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a0, $zero, 0x100
    sb $zero, 0xC($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $s3, $zero, 0xE8
    sb $s3, 0xD($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $s0, $zero, 0x4
    sh $s0, 0x10($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a1, $zero, 0x1E0
    jal GetClut
     sh $s0, 0x12($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    sh $v0, 0xE($v1)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    jal AddPrim
     nop
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    nop
    addiu $v0, $v1, 0x14
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    sb $s2, 0x17($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s1, 0x7($v0)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    lhu $v0, 0x0($s5)
    lhu $v1, 0x4($s5)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, -0x4
    sh $v0, 0x8($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x2($s5)
    nop
    sh $v0, 0xA($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0xC
    sb $v0, 0xC($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s3, 0xD($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a0, $zero, 0x100
    sh $s0, 0x10($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a1, $zero, 0x1E0
    jal GetClut
     sh $s0, 0x12($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    sh $v0, 0xE($v1)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    jal AddPrim
     ori $s3, $zero, 0xE4
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    nop
    addiu $v0, $v1, 0x14
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    sb $s2, 0x17($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s1, 0x7($v0)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lhu $v0, 0x0($s5)
    nop
    sh $v0, 0x8($v1)
    lhu $v0, 0x2($s5)
    lhu $v1, 0x6($s5)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, -0x4
    sh $v0, 0xA($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x10
    sb $v0, 0xC($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s3, 0xD($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a0, $zero, 0x100
    sh $s0, 0x10($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a1, $zero, 0x1E0
    jal GetClut
     sh $s0, 0x12($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    sh $v0, 0xE($v1)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    jal AddPrim
     nop
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    nop
    addiu $v0, $v1, 0x14
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    sb $s2, 0x17($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s1, 0x7($v0)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    lhu $v0, 0x0($s5)
    lhu $v1, 0x4($s5)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, -0x4
    sh $v0, 0x8($v1)
    lhu $v0, 0x2($s5)
    lhu $v1, 0x6($s5)
    nop
    addu $v0, $v0, $v1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $v0, -0x4
    sh $v0, 0xA($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x1C
    sb $v0, 0xC($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sb $s3, 0xD($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a0, $zero, 0x100
    sh $s0, 0x10($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a1, $zero, 0x1E0
    jal GetClut
     sh $s0, 0x12($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    sh $v0, 0xE($v1)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    jal AddPrim
     nop
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3C0
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $v1, $zero, 0x100
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $v1, 0x14($sp)
    sh $v1, 0x16($sp)
    addiu $v0, $v0, 0x14
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal GetTPage
     ori $a3, $zero, 0x100
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    andi $a2, $v0, 0xFFFF
    jal DrawModeAdd
     addiu $a3, $sp, 0x10
    lh $a3, 0x4($s5)
    nop
    slti $v0, $a3, 0x7
    bne $v0, $zero, .L8001EB04
     nop
    lh $a2, 0x6($s5)
    nop
    slti $v0, $a2, 0x7
    bne $v0, $zero, .L8001EB04
     ori $v0, $zero, 0x8
    addiu $s2, $a3, -0x6
    lh $a0, 0x0($s5)
    lh $a1, 0x2($s5)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $s3, $a2, -0x6
    sb $v0, 0x3($v1)
    ori $v0, $zero, 0x38
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $s0, $a0, 0x3
    sb $v0, 0x7($v1)
    lw $v0, %gp_rel(window_ground_see_through)($gp)
    nop
    beq $v0, $zero, .L8001E8FC
     addiu $s1, $a1, 0x3
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetSemiTrans
     ori $a1, $zero, 0x1
.L8001E8FC:
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s0, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s1, 0xA($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $a0, $s0, $s2
    sh $a0, 0x10($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s1, 0x12($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s0, 0x18($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addu $v1, $s1, $s3
    sh $v1, 0x1A($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $a0, 0x20($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $v1, 0x22($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $v0, %hi(window_colours)
    lbu $v0, %lo(window_colours)($v0)
    nop
    sb $v0, 0x4($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $v0, %hi(chosenWindowGreen)
    lbu $v0, %lo(chosenWindowGreen)($v0)
    nop
    sb $v0, 0x5($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $v0, %hi(chosenWindowBlue)
    lbu $v0, %lo(chosenWindowBlue)($v0)
    nop
    sb $v0, 0x6($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $v0, %hi(D_8004920B)
    lbu $v0, %lo(D_8004920B)($v0)
    nop
    sb $v0, 0xC($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $v0, %hi(D_8004920C)
    lbu $v0, %lo(D_8004920C)($v0)
    nop
    sb $v0, 0xD($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $v0, %hi(D_8004920D)
    lbu $v0, %lo(D_8004920D)($v0)
    nop
    sb $v0, 0xE($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $v0, %hi(D_8004920E)
    lbu $v0, %lo(D_8004920E)($v0)
    nop
    sb $v0, 0x14($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $v0, %hi(D_8004920F)
    lbu $v0, %lo(D_8004920F)($v0)
    nop
    sb $v0, 0x15($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $v0, %hi(D_80049210)
    lbu $v0, %lo(D_80049210)($v0)
    nop
    sb $v0, 0x16($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $v0, %hi(D_80049211)
    lbu $v0, %lo(D_80049211)($v0)
    nop
    sb $v0, 0x1C($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $v0, %hi(D_80049212)
    lbu $v0, %lo(D_80049212)($v0)
    nop
    sb $v0, 0x1D($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    lui $v0, %hi(D_80049213)
    lbu $v0, %lo(D_80049213)($v0)
    nop
    sb $v0, 0x1E($v1)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    addiu $v0, $a1, 0x24
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     nop
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x3C0
    ori $a3, $zero, 0x100
    ori $v0, $zero, 0x60
    sh $v0, 0x10($sp)
    ori $v0, $zero, 0xE0
    sh $v0, 0x12($sp)
    ori $v0, $zero, 0x20
    sh $v0, 0x14($sp)
    jal GetTPage
     sh $v0, 0x16($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    andi $a2, $v0, 0xFFFF
    jal DrawModeAdd
     addiu $a3, $sp, 0x10
.L8001EB04:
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

# @routine main 8001EB2C DrawWindowHand
# WHAT IT DOES: Draws the hand that points at a choice.
# HOW: One see-through sprite whose palette takes away light.
# Entry: the place. Exit: the packets.
.section .text.DrawWindowHand, "ax", @progbits
.globl DrawWindowHand
DrawWindowHand:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x4
    sw $ra, 0x20($sp)
    sb $v0, 0x3($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x64
    sb $v0, 0x7($v1)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a0, $zero, 0x100
    sh $s0, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a1, $zero, 0x1E1
    sh $s1, 0xA($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0xE0
    sb $v0, 0xC($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x8
    sb $v0, 0xD($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x18
    sh $v0, 0x10($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x10
    jal GetClut
     sh $v0, 0x12($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    nop
    sh $v0, 0xE($v1)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    addiu $v0, $a1, 0x14
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     nop
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x2
    ori $a2, $zero, 0x3C0
    ori $a3, $zero, 0x100
    ori $v0, $zero, 0xFF
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $v0, 0x14($sp)
    jal GetTPage
     sh $v0, 0x16($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    andi $a2, $v0, 0xFFFF
    jal DrawModeAdd
     addiu $a3, $sp, 0x10
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 8001EC70 DrawWindowClock
# WHAT IT DOES: Draws a clock with minutes and seconds.
# HOW: The dots change with every second. The time stops at 99:59. The four digits come from a table of
#      600, 60, 10 and 1 seconds.
# Entry: the place, the seconds. Exit: the packets.
.section .text.DrawWindowClock, "ax", @progbits
.globl DrawWindowClock
DrawWindowClock:
    addiu $sp, $sp, -0x38
    sw $s4, 0x28($sp)
    addu $s4, $a0, $zero
    sw $s5, 0x2C($sp)
    addu $s5, $a1, $zero
    sw $s3, 0x24($sp)
    addu $s3, $a2, $zero
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x4
    sw $ra, 0x30($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sb $v0, 0x3($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x64
    sb $v0, 0x7($v1)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $s4, 0x20
    sh $v0, 0x8($v1)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s5, 0xA($v0)
    andi $v0, $s3, 0x1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    bne $v0, $zero, .L8001ED04
     ori $v0, $zero, 0xA8
    ori $v0, $zero, 0xA0
.L8001ED04:
    sb $v0, 0xC($v1)
    ori $a0, $zero, 0x100
    ori $a1, $zero, 0x1EC
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x50
    sb $v0, 0xD($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x8
    sh $v0, 0x10($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x15
    jal GetClut
     sh $v0, 0x12($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    nop
    sh $v0, 0xE($v1)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    addiu $v0, $a1, 0x14
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     nop
    slti $v0, $s3, 0x1770
    bne $v0, $zero, .L8001ED88
     addu $s2, $zero, $zero
    ori $s3, $zero, 0x176F
.L8001ED88:
    lui $s1, %hi(clock_digits)
    addiu $s1, $s1, %lo(clock_digits)
.L8001ED90:
    lw $s0, 0x0($s1)
    nop
    div $zero, $s3, $s0
    bne $s0, $zero, .L8001EDA8
     nop
    break 7
.L8001EDA8:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L8001EDC0
     lui $at, 0x8000
    bne $s3, $at, .L8001EDC0
     nop
    break 6
.L8001EDC0:
    mflo $s0
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x4
    sb $v0, 0x3($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x64
    sb $v0, 0x7($v1)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $s0, $v0
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s4, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s5, 0xA($v0)
    sra $v0, $s0, 31
    mfhi $t0
    sra $v1, $t0, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    subu $v0, $s0, $v0
    sll $v0, $v0, 4
    addiu $v0, $v0, -0x50
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    slti $s0, $s0, 0x5
    sb $v0, 0xC($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    bne $s0, $zero, .L8001EE68
     ori $v0, $zero, 0x50
    ori $v0, $zero, 0x68
.L8001EE68:
    sb $v0, 0xD($v1)
    ori $a0, $zero, 0x100
    ori $a1, $zero, 0x1EC
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x10
    sh $v0, 0x10($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x15
    jal GetClut
     sh $v0, 0x12($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    nop
    sh $v0, 0xE($v1)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    addiu $v0, $a1, 0x14
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     nop
    ori $v0, $zero, 0x1
    bne $s2, $v0, .L8001EEDC
     nop
    addiu $s4, $s4, 0x8
.L8001EEDC:
    addiu $s4, $s4, 0x10
    lw $v0, 0x0($s1)
    addiu $s2, $s2, 0x1
    div $zero, $s3, $v0
    bne $v0, $zero, .L8001EEF8
     nop
    break 7
.L8001EEF8:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L8001EF10
     lui $at, 0x8000
    bne $s3, $at, .L8001EF10
     nop
    break 6
.L8001EF10:
    mfhi $s3
    slti $v0, $s2, 0x4
    bne $v0, $zero, .L8001ED90
     addiu $s1, $s1, 0x4
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3C0
    ori $a3, $zero, 0x100
    ori $v0, $zero, 0xFF
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $v0, 0x14($sp)
    jal GetTPage
     sh $v0, 0x16($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    andi $a2, $v0, 0xFFFF
    jal DrawModeAdd
     addiu $a3, $sp, 0x10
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

# @routine main 8001EF84 DrawWindowNumber
# WHAT IT DOES: Draws a number with the large digits.
# HOW: Works out eight digits and shows the last ones, zeros too.
# Entry: the place, the number, how many digits, a value nothing uses. Exit: the packets.
.section .text.DrawWindowNumber, "ax", @progbits
.globl DrawWindowNumber
DrawWindowNumber:
    addiu $sp, $sp, -0x38
    sw $s4, 0x28($sp)
    addu $s4, $a0, $zero
    sw $s5, 0x2C($sp)
    addu $s5, $a1, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a2, $zero
    sw $s6, 0x30($sp)
    addu $s6, $a3, $zero
    sw $s3, 0x24($sp)
    addu $s3, $zero, $zero
    sw $s2, 0x20($sp)
    lui $s2, %hi(powers_of_ten)
    addiu $s2, $s2, %lo(powers_of_ten)
    sw $ra, 0x34($sp)
    sw $s0, 0x18($sp)
.L8001EFC4:
    lw $s0, 0x0($s2)
    nop
    div $zero, $s1, $s0
    bne $s0, $zero, .L8001EFDC
     nop
    break 7
.L8001EFDC:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L8001EFF4
     lui $at, 0x8000
    bne $s1, $at, .L8001EFF4
     nop
    break 6
.L8001EFF4:
    mflo $s0
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x4
    sb $v0, 0x3($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x64
    sb $v0, 0x7($v1)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $s0, $v0
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s4, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s5, 0xA($v0)
    sra $v0, $s0, 31
    mfhi $t0
    sra $v1, $t0, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    subu $v0, $s0, $v0
    sll $v0, $v0, 4
    addiu $v0, $v0, -0x50
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    slti $s0, $s0, 0x5
    sb $v0, 0xC($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    bne $s0, $zero, .L8001F09C
     ori $v0, $zero, 0x50
    ori $v0, $zero, 0x68
.L8001F09C:
    sb $v0, 0xD($v1)
    ori $a0, $zero, 0x100
    ori $a1, $zero, 0x1EC
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x10
    sh $v0, 0x10($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x15
    jal GetClut
     sh $v0, 0x12($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    nop
    sh $v0, 0xE($v1)
    ori $v0, $zero, 0x8
    subu $v0, $v0, $s3
    slt $v0, $s6, $v0
    bne $v0, $zero, .L8001F114
     nop
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lui $a0, %hi(menu_draw_list)
    lw $a0, %lo(menu_draw_list)($a0)
    addiu $v0, $a1, 0x14
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     addiu $s4, $s4, 0x10
.L8001F114:
    lw $v0, 0x0($s2)
    addiu $s3, $s3, 0x1
    div $zero, $s1, $v0
    bne $v0, $zero, .L8001F12C
     nop
    break 7
.L8001F12C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L8001F144
     lui $at, 0x8000
    bne $s1, $at, .L8001F144
     nop
    break 6
.L8001F144:
    mfhi $s1
    slti $v0, $s3, 0x8
    bne $v0, $zero, .L8001EFC4
     addiu $s2, $s2, 0x4
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x3C0
    ori $a3, $zero, 0x100
    ori $v0, $zero, 0xFF
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $v0, 0x14($sp)
    jal GetTPage
     sh $v0, 0x16($sp)
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    andi $a2, $v0, 0xFFFF
    jal DrawModeAdd
     addiu $a3, $sp, 0x10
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

# @routine main 8001F1BC DrawFieldWindows
# WHAT IT DOES: Draws the message windows of the field and the world map with text, clock and hand.
# HOW: For each window that is open, its contents are drawn, then the order to clip to the window as far
#      as it is open, then the frame, then the order that places the drawing. The list is walked from
#      its end, so they take effect the other way round. It is declared with a result but gives none.
# Entry: the windows, how many, the list, which of the two pictures is made. Exit: the packets; the
#      length and lines of each text, and whether it filled its window.
.section .text.DrawFieldWindows, "ax", @progbits
.globl DrawFieldWindows
DrawFieldWindows:
    addiu $sp, $sp, -0xA8
    sw $s3, 0x8C($sp)
    addu $s3, $a0, $zero
    sw $s1, 0x84($sp)
    addu $s1, $a1, $zero
    sw $s6, 0x98($sp)
    addu $s6, $a2, $zero
    sw $s0, 0x80($sp)
    addu $s0, $a3, $zero
    addu $a0, $s6, $zero
    sw $s2, 0x88($sp)
    lhu $v0, %gp_rel(window_frame_count)($gp)
    ori $v1, $zero, 0x1
    sw $ra, 0xA0($sp)
    sw $s7, 0x9C($sp)
    sw $s5, 0x94($sp)
    sw $s4, 0x90($sp)
    lui $at, %hi(menu_draw_flag)
    sb $v1, %lo(menu_draw_flag)($at)
    addiu $v0, $v0, 0x1
    sh $v0, %gp_rel(window_frame_count)($gp)
    jal DrawListSet
     addu $s2, $zero, $zero
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    sll $a0, $s0, 1
    addu $a0, $a0, $s0
    sll $a0, $a0, 2
    addu $a0, $a0, $s0
    sll $a0, $a0, 10
    lui $v0, %hi(window_packet_buffers)
    addiu $v0, $v0, %lo(window_packet_buffers)
    jal PacketPlaceSet
     addu $a0, $a0, $v0
    addu $s7, $s1, $zero
    sll $s1, $s1, 16
    blez $s1, .L8001F67C
     ori $s4, $zero, 0x1
    addu $s5, $s0, $zero
    addiu $s1, $sp, 0x78
.L8001F25C:
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    addu $s0, $v1, $s3
    lh $v0, 0x2C($s0)
    nop
    beq $v0, $zero, .L8001F658
     nop
    sw $zero, %gp_rel(window_text_equal_width)($gp)
    sw $zero, %gp_rel(window_text_lines)($gp)
    sw $zero, %gp_rel(window_letters_read)($gp)
    lbu $v0, 0x1A($s0)
    nop
    beq $v0, $zero, .L8001F2B0
     nop
    lh $a0, 0x24($s0)
    lh $a1, 0x26($s0)
    jal DrawWindowHand
     nop
.L8001F2B0:
    lbu $v1, 0x1B($s0)
    nop
    beq $v1, $s4, .L8001F2D0
     ori $v0, $zero, 0x2
    beq $v1, $v0, .L8001F2F4
     sll $v1, $s2, 16
    j .L8001F318
     nop
.L8001F2D0:
    lui $v0, %hi(countdownTime)
    addiu $v0, $v0, %lo(countdownTime)
    lh $a0, 0x28($s0)
    lh $a1, 0x2A($s0)
    lw $a2, 0x0($v0)
    jal DrawWindowClock
     nop
    j .L8001F318
     sll $v1, $s2, 16
.L8001F2F4:
    lbu $v0, 0x1C($s0)
    lh $a0, 0x28($s0)
    lh $a1, 0x2A($s0)
    lbu $a3, 0x1D($s0)
    sw $v0, 0x10($sp)
    lw $a2, 0x20($s0)
    jal DrawWindowNumber
     nop
    sll $v1, $s2, 16
.L8001F318:
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $s0, $v0, $s3
    lw $a3, 0x0($s0)
    lbu $v1, 0x19($s0)
    lh $a1, 0x10($s0)
    lh $a2, 0x8($s0)
    ori $v0, $zero, 0x7
    sh $v0, %gp_rel(window_text_colour)($gp)
    lhu $v0, 0x12($s0)
    ori $a0, $zero, 0x8
    sh $zero, %gp_rel(window_text_rainbow)($gp)
    sh $zero, %gp_rel(window_text_blinks)($gp)
    addiu $a1, $a1, 0x6
    srl $v1, $v1, 2
    andi $v1, $v1, 0x1
    sw $v1, %gp_rel(window_text_see_through)($gp)
    sh $v0, %gp_rel(window_letters_left)($gp)
    jal DrawFieldWindowTextLow
     addiu $a2, $a2, -0x3
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lh $v1, 0xA($s0)
    addiu $v0, $v0, 0x10
    addiu $v1, $v1, -0x3
    slt $v1, $v1, $v0
    beq $v1, $zero, .L8001F398
     nop
    j .L8001F39C
     sb $s4, 0x18($s0)
.L8001F398:
    sb $zero, 0x18($s0)
.L8001F39C:
    sll $v1, $s2, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $s3
    lh $a1, 0x4($v0)
    lh $a2, 0x6($v0)
    beq $s5, $zero, .L8001F3CC
     nop
    j .L8001F3D0
     addiu $a2, $a2, 0x8
.L8001F3CC:
    addiu $a2, $a2, 0xF0
.L8001F3D0:
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    sll $s0, $v0, 1
    addu $s0, $s0, $v0
    sll $s0, $s0, 4
    addu $s0, $s0, $s3
    lh $a3, 0x8($s0)
    lh $v0, 0xA($s0)
    addiu $a0, $sp, 0x18
    jal SetDefDrawEnv
     sw $v0, 0x10($sp)
    sb $zero, 0x30($sp)
    sb $s4, 0x2F($sp)
    lhu $v0, 0x8($s0)
    lhu $a0, 0x4($s0)
    lhu $v1, 0xC($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    addiu $v0, $v0, 0x3
    addu $a0, $a0, $v0
    sll $v1, $v1, 16
    sra $v1, $v1, 17
    subu $a0, $a0, $v1
    sh $a0, 0x18($sp)
    lhu $v0, 0xA($s0)
    lhu $v1, 0xE($s0)
    lh $a0, 0x6($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    sll $v1, $v1, 16
    beq $s5, $zero, .L8001F458
     sra $v1, $v1, 17
    j .L8001F45C
     addiu $v0, $v0, 0xB
.L8001F458:
    addiu $v0, $v0, 0xF3
.L8001F45C:
    addu $v0, $a0, $v0
    subu $v0, $v0, $v1
    sh $v0, 0x1A($sp)
    addiu $a1, $sp, 0x18
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    sll $s0, $v0, 1
    addu $s0, $s0, $v0
    sll $s0, $s0, 4
    addu $s0, $s0, $s3
    lhu $v0, 0xC($s0)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    addiu $v0, $v0, -0x6
    sh $v0, 0x1C($sp)
    lhu $v1, 0xE($s0)
    ori $v0, $zero, 0x5F
    sh $v0, 0x2C($sp)
    addiu $v1, $v1, -0x6
    jal SetDrawEnv
     sh $v1, 0x1E($sp)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    jal AddPrim
     addu $a0, $s6, $zero
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    addiu $v0, $v0, 0x40
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    lbu $v0, 0x19($s0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L8001F4F8
     sll $v0, $s2, 16
    sw $s4, %gp_rel(window_ground_see_through)($gp)
    j .L8001F4FC
     nop
.L8001F4F8:
    sw $zero, %gp_rel(window_ground_see_through)($gp)
.L8001F4FC:
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    addu $t0, $v1, $s3
    lbu $v0, 0x19($t0)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L8001F5A4
     sll $v1, $s2, 16
    lw $v1, 0x8($t0)
    lw $v0, 0xC($t0)
    nop
    beq $v1, $v0, .L8001F580
     addu $a1, $zero, $zero
    addu $a0, $s1, $zero
    lhu $a1, 0x8($t0)
    lhu $a3, 0xC($t0)
    lhu $v1, 0xA($t0)
    sll $a1, $a1, 16
    sra $a1, $a1, 17
    sll $a3, $a3, 16
    sra $v0, $a3, 17
    subu $a1, $a1, $v0
    sll $v1, $v1, 16
    sra $v1, $v1, 17
    lhu $v0, 0xE($t0)
    sra $a3, $a3, 16
    sll $v0, $v0, 16
    sra $a2, $v0, 17
    subu $a2, $v1, $a2
    j .L8001F590
     sra $v0, $v0, 16
.L8001F580:
    addu $a0, $s1, $zero
    lh $a3, 0x8($t0)
    lh $v0, 0xA($t0)
    addu $a2, $zero, $zero
.L8001F590:
    jal SetMenuRect
     sw $v0, 0x10($sp)
    jal DrawMenuWindowLow
     addu $a0, $s1, $zero
    sll $v1, $s2, 16
.L8001F5A4:
    sra $v1, $v1, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $s3
    lh $a1, 0x4($v0)
    lh $a2, 0x6($v0)
    beq $s5, $zero, .L8001F5D0
     nop
    j .L8001F5D4
     addiu $a2, $a2, 0x8
.L8001F5D0:
    addiu $a2, $a2, 0xF0
.L8001F5D4:
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    sll $s0, $v0, 1
    addu $s0, $s0, $v0
    sll $s0, $s0, 4
    addu $s0, $s0, $s3
    lh $a3, 0x8($s0)
    lh $v0, 0xA($s0)
    addiu $a0, $sp, 0x18
    jal SetDefDrawEnv
     sw $v0, 0x10($sp)
    addiu $a1, $sp, 0x18
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    ori $v0, $zero, 0x5F
    sb $zero, 0x30($sp)
    sb $s4, 0x2F($sp)
    jal SetDrawEnv
     sh $v0, 0x2C($sp)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    jal AddPrim
     addu $a0, $s6, $zero
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    lw $v1, %gp_rel(window_letters_read)($gp)
    lw $a0, %gp_rel(window_text_lines)($gp)
    sw $zero, %gp_rel(window_ground_see_through)($gp)
    addiu $v0, $v0, 0x40
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    sh $v1, 0x14($s0)
    sh $a0, 0x16($s0)
.L8001F658:
    addiu $v1, $s2, 0x1
    addu $s2, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $s7, 16
    sra $v0, $v0, 16
    slt $v1, $v1, $v0
    bne $v1, $zero, .L8001F25C
     nop
.L8001F67C:
    lw $ra, 0xA0($sp)
    lw $s7, 0x9C($sp)
    lw $s6, 0x98($sp)
    lw $s5, 0x94($sp)
    lw $s4, 0x90($sp)
    lw $s3, 0x8C($sp)
    lw $s2, 0x88($sp)
    lw $s1, 0x84($sp)
    lw $s0, 0x80($sp)
    addiu $sp, $sp, 0xA8
    jr $ra
     nop
