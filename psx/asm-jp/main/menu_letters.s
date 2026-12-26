# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 8002696C PacketPlaceSet
# WHAT IT DOES: Says where the next packets are to be made.
# HOW: Keeps the address.
# Entry: the address. Exit: nothing.
.section .text.PacketPlaceSet, "ax", @progbits
.globl PacketPlaceSet
PacketPlaceSet:
    lui $at, %hi(next_packet)
    sw $a0, %lo(next_packet)($at)
    jr $ra
     nop

# @routine main 8002697C PacketPlaceKeep
# WHAT IT DOES: Remembers where the next packet is to be made.
# HOW: Copies the address.
# Entry: nothing. Exit: nothing.
.section .text.PacketPlaceKeep, "ax", @progbits
.globl PacketPlaceKeep
PacketPlaceKeep:
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sw $v0, %gp_rel(kept_packet_place)($gp)
    jr $ra
     nop

# @routine main 80026994 PacketPlaceRestore
# WHAT IT DOES: Goes back to the place PacketPlaceKeep remembered.
# HOW: Copies the address back.
# Entry: nothing. Exit: nothing.
.section .text.PacketPlaceRestore, "ax", @progbits
.globl PacketPlaceRestore
PacketPlaceRestore:
    lw $v0, %gp_rel(kept_packet_place)($gp)
    nop
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jr $ra
     nop

# @routine main 800269AC DrawListSet
# WHAT IT DOES: Says into which drawing list the next packets are hung.
# HOW: Keeps the address.
# Entry: the list. Exit: nothing.
.section .text.DrawListSet, "ax", @progbits
.globl DrawListSet
DrawListSet:
    sw $a0, %gp_rel(menu_draw_list)($gp)
    jr $ra
     nop

# @routine main 800269B8 DrawListKeep
# WHAT IT DOES: Remembers the drawing list. Nothing is known to reach it.
# HOW: Copies the address.
# Entry: nothing. Exit: nothing.
.section .text.DrawListKeep, "ax", @progbits
.globl DrawListKeep
DrawListKeep:
    lw $v0, %gp_rel(menu_draw_list)($gp)
    nop
    sw $v0, %gp_rel(kept_draw_list)($gp)
    jr $ra
     nop

# @routine main 800269CC DrawListRestore
# WHAT IT DOES: Goes back to the list DrawListKeep remembered. Nothing is known to reach it.
# HOW: Copies the address back.
# Entry: nothing. Exit: nothing.
.section .text.DrawListRestore, "ax", @progbits
.globl DrawListRestore
DrawListRestore:
    lw $v0, %gp_rel(kept_draw_list)($gp)
    nop
    sw $v0, %gp_rel(menu_draw_list)($gp)
    jr $ra
     nop

# @routine main 800269E0 DrawModeAdd
# WHAT IT DOES: Says how the packets that were hung in before are drawn.
# HOW: Hangs a drawing mode into the list. The list is drawn from its end, so it comes before them.
# Entry: whether the shown picture may be drawn on, whether colours are dithered, the page, the part of the
# page that repeats. Exit: one packet.
.section .text.DrawModeAdd, "ax", @progbits
.globl DrawModeAdd
DrawModeAdd:
    addiu $sp, $sp, -0x20
    addu $v0, $a0, $zero
    addu $v1, $a1, $zero
    addu $t0, $a2, $zero
    addu $a1, $v0, $zero
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    addu $a2, $v1, $zero
    sw $a3, 0x10($sp)
    sw $ra, 0x18($sp)
    jal SetDrawMode
     addu $a3, $t0, $zero
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lw $a0, %gp_rel(menu_draw_list)($gp)
    addiu $v0, $a1, 0xC
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     nop
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80026A40 DrawAreaAdd
# WHAT IT DOES: Lets the packets that were hung in before draw only in a part of the picture.
# HOW: Hangs a drawing record into the list: that of the picture, with the part as its area.
# Entry: the picture's record, the part. Exit: one packet.
.section .text.DrawAreaAdd, "ax", @progbits
.globl DrawAreaAdd
DrawAreaAdd:
    addiu $sp, $sp, -0x80
    addu $v0, $a0, $zero
    sw $s0, 0x78($sp)
    addu $s0, $a1, $zero
    sw $ra, 0x7C($sp)
    lh $a1, 0x8($v0)
    lh $a2, 0xA($v0)
    lh $a3, 0x4($v0)
    lh $v0, 0x6($v0)
    addiu $a0, $sp, 0x18
    jal SetDefDrawEnv
     sw $v0, 0x10($sp)
    ori $v0, $zero, 0x1
    sb $v0, 0x2F($sp)
    lhu $v0, 0x18($sp)
    sb $zero, 0x30($sp)
    lhu $v1, 0x0($s0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x18($sp)
    lhu $v0, 0x1A($sp)
    lhu $v1, 0x2($s0)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    addu $v0, $v0, $v1
    sh $v0, 0x1A($sp)
    lhu $v0, 0x4($s0)
    addiu $a1, $sp, 0x18
    sh $v0, 0x1C($sp)
    lhu $v1, 0x6($s0)
    ori $v0, $zero, 0x3F
    sh $v0, 0x2C($sp)
    jal SetDrawEnv
     sh $v1, 0x1E($sp)
    lw $a0, %gp_rel(menu_draw_list)($gp)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    jal AddPrim
     nop
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    addiu $v0, $v0, 0x40
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    lw $ra, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @routine main 80026B08 MarkMenuPart
# WHAT IT DOES: Does nothing with the number it is given. The menus call it between their parts.
# HOW: Returns at once.
# Entry: a number. Exit: nothing.
.section .text.MarkMenuPart, "ax", @progbits
.globl MarkMenuPart
MarkMenuPart:
    jr $ra
     nop

# @routine main 80026B10 SetMenuTextLimit
# WHAT IT DOES: Sets how many letters of a text are drawn and measured at most.
# HOW: Keeps the number.
# Entry: the number. Exit: nothing.
.section .text.SetMenuTextLimit, "ax", @progbits
.globl SetMenuTextLimit
SetMenuTextLimit:
    sb $a0, %gp_rel(most_letters)($gp)
    jr $ra
     nop

# @routine main 80026B1C GetTextWidthLow
# WHAT IT DOES: Measures how wide a text is.
# HOW: Adds space and width of each letter. A code of 250 to 254 says that the next byte is a letter of
# another part of the font.
# Entry: the text, or nothing. Exit: the width.
.section .text.GetTextWidthLow, "ax", @progbits
.globl GetTextWidthLow
GetTextWidthLow:
    addiu $sp, $sp, -0x8
    addu $a2, $zero, $zero
    lbu $v0, %gp_rel(most_letters)($gp)
    nop
    blez $v0, .L80026BF8
     addu $a1, $zero, $zero
    ori $t2, $zero, 0xFF
    lui $t1, %hi(D_80010360)
    addiu $t1, $t1, %lo(D_80010360)
    lui $t0, %hi(letter_widths)
    lw $t0, %lo(letter_widths)($t0)
    addu $a3, $v0, $zero
.L80026B4C:
    beq $a0, $zero, .L80026BFC
     addu $v0, $a1, $zero
    lbu $v0, 0x0($a0)
    nop
    beq $v0, $t2, .L80026BF8
     nop
    addiu $v1, $v0, -0xFA
    sltiu $v0, $v1, 0x5
    beq $v0, $zero, .L80026BC4
     sll $v0, $v1, 2
    addu $v0, $v0, $t1
    lw $v0, 0x0($v0)
    nop
    jr $v0
     nop
.L80026B88:
    addiu $a0, $a0, 0x1
    j .L80026BC8
     ori $v1, $zero, 0xE7
.L80026B94:
    addiu $a0, $a0, 0x1
    j .L80026BC8
     ori $v1, $zero, 0x1B9
.L80026BA0:
    addiu $a0, $a0, 0x1
    j .L80026BC8
     ori $v1, $zero, 0x2A0
.L80026BAC:
    addiu $a0, $a0, 0x1
    j .L80026BC8
     ori $v1, $zero, 0x372
.L80026BB8:
    addiu $a0, $a0, 0x1
    j .L80026BC8
     ori $v1, $zero, 0x444
.L80026BC4:
    addu $v1, $zero, $zero
.L80026BC8:
    lbu $v0, 0x0($a0)
    addiu $a0, $a0, 0x1
    addu $v0, $v0, $v1
    addu $v0, $t0, $v0
    lbu $v1, 0x0($v0)
    addiu $a2, $a2, 0x1
    srl $v0, $v1, 5
    addu $a1, $a1, $v0
    andi $v1, $v1, 0x1F
    slt $v0, $a2, $a3
    bne $v0, $zero, .L80026B4C
     addu $a1, $a1, $v1
.L80026BF8:
    addu $v0, $a1, $zero
.L80026BFC:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @table main 80010360 D_80010360
.section .rodata.D_80010360, "a", @progbits
.globl D_80010360
D_80010360:
    .word .L80026B88
    .word .L80026B94
    .word .L80026BA0
    .word .L80026BAC
    .word .L80026BB8

# @routine main 80026C08 DrawMenuLetterLow
# WHAT IT DOES: Draws one letter.
# HOW: The low byte is the letter, or a code of 250 to 254 with the letter in the high byte. The code says
# the part of the font: another place in the page, another palette or another page. Code 248 draws nothing.
# Entry: the place, the colour, the letter. Exit: where the next letter begins.
.section .text.DrawMenuLetterLow, "ax", @progbits
.globl DrawMenuLetterLow
DrawMenuLetterLow:
    addiu $sp, $sp, -0x50
    sw $s3, 0x34($sp)
    addu $s3, $a0, $zero
    sw $s6, 0x40($sp)
    addu $s6, $a1, $zero
    sw $s7, 0x44($sp)
    addu $s7, $a2, $zero
    sw $s4, 0x38($sp)
    addu $s4, $zero, $zero
    sw $s5, 0x3C($sp)
    addu $s5, $zero, $zero
    sh $a3, 0x20($sp)
    lbu $v0, 0x20($sp)
    addiu $v1, $sp, 0x20
    sw $ra, 0x48($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    addiu $a0, $v0, -0xF8
    sltiu $v0, $a0, 0x7
    beq $v0, $zero, .L80026CE0
     sw $s0, 0x28($sp)
    sll $v0, $a0, 2
    lui $at, %hi(D_80010378)
    addiu $at, $at, %lo(D_80010378)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L80026C7C:
    addiu $v1, $v1, 0x1
    ori $s2, $zero, 0x84
    j .L80026CE8
     ori $s1, $zero, 0xE7
.L80026C8C:
    addiu $v1, $v1, 0x1
    addu $s2, $zero, $zero
    ori $s4, $zero, 0x10
    j .L80026CE8
     ori $s1, $zero, 0x1B9
.L80026CA0:
    addiu $v1, $v1, 0x1
    ori $s2, $zero, 0x84
    ori $s4, $zero, 0x10
    j .L80026CE8
     ori $s1, $zero, 0x2A0
.L80026CB4:
    addiu $v1, $v1, 0x1
    ori $s2, $zero, 0x84
    ori $s1, $zero, 0x372
    j .L80026CE8
     addiu $s5, $zero, -0x40
.L80026CC8:
    addiu $v1, $v1, 0x1
    ori $s2, $zero, 0x84
    ori $s4, $zero, 0x10
    ori $s1, $zero, 0x444
    j .L80026CE8
     addiu $s5, $zero, -0x40
.L80026CE0:
    addu $s1, $zero, $zero
    addu $s2, $zero, $zero
.L80026CE8:
    ori $a1, $zero, 0x1
    lui $a2, 0x8618
    ori $a2, $a2, 0x6187
    lbu $a3, 0x0($v1)
    lui $v0, %hi(letter_widths)
    lw $v0, %lo(letter_widths)($v0)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    sh $a3, 0x20($sp)
    andi $a3, $a3, 0xFFFF
    multu $a3, $a2
    addu $v1, $a3, $s1
    addu $v0, $v0, $v1
    lbu $v1, 0x0($v0)
    ori $v0, $zero, 0x4
    sb $v0, 0x3($a0)
    srl $v1, $v1, 5
    addu $s3, $s3, $v1
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x64
    sb $v0, 0x7($v1)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    mfhi $a2
    subu $v0, $a3, $a2
    srl $v0, $v0, 1
    addu $a2, $a2, $v0
    srl $a2, $a2, 4
    sll $v0, $a2, 2
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    subu $a3, $a3, $v0
    andi $a3, $a3, 0xFFFF
    sll $s0, $a3, 1
    addu $s0, $s0, $a3
    sll $s0, $s0, 2
    andi $a2, $a2, 0xFFFF
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $v0, $v0, 2
    jal SetShadeTex
     addu $s2, $s2, $v0
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s3, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    sll $a0, $s4, 16
    sh $s6, 0xA($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    sra $a0, $a0, 16
    sb $s0, 0xC($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a0, $a0, 0x100
    sb $s2, 0xD($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $v1, $zero, 0xC
    sh $v1, 0x10($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addiu $a1, $s7, 0x1F0
    jal GetClut
     sh $v1, 0x12($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    nop
    sh $v0, 0xE($v1)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lw $a0, %gp_rel(menu_draw_list)($gp)
    addiu $v0, $a1, 0x14
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     nop
    lhu $v0, 0x20($sp)
    lui $v1, %hi(letter_widths)
    lw $v1, %lo(letter_widths)($v1)
    addu $v0, $v0, $s1
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    lbu $v1, %gp_rel(menu_draw_flag)($gp)
    andi $v0, $v0, 0x1F
    bne $v1, $zero, .L80026EBC
     addu $s3, $s3, $v0
    addu $a1, $zero, $zero
    ori $v0, $zero, 0xFF
    sh $v0, 0x1C($sp)
    sh $v0, 0x1E($sp)
    addiu $v0, $sp, 0x18
    sll $a3, $s5, 16
    sra $a3, $a3, 16
    addiu $a3, $a3, 0x380
    andi $a3, $a3, 0x3FF
    sra $a3, $a3, 6
    ori $a2, $zero, 0x1
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    ori $a3, $a3, 0x30
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    jal SetDrawMode
     sw $v0, 0x10($sp)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lw $a0, %gp_rel(menu_draw_list)($gp)
    addiu $v0, $a1, 0xC
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     nop
.L80026EBC:
    addu $v0, $s3, $zero
    lw $ra, 0x48($sp)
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

# @table main 80010378 D_80010378
.section .rodata.D_80010378, "a", @progbits
.globl D_80010378
D_80010378:
    .word .L80026EBC
    .word .L80026CE0
    .word .L80026C7C
    .word .L80026C8C
    .word .L80026CA0
    .word .L80026CB4
    .word .L80026CC8

# @routine main 80026EF0 DrawMenuTextLow
# WHAT IT DOES: Draws a text in one colour.
# HOW: Letter by letter until the code 255 or the most letters that are allowed. Codes take two bytes. The
# page is set once at the end when the letters do not do it.
# Entry: the place, the text or nothing, the colour. Exit: nothing.
.section .text.DrawMenuTextLow, "ax", @progbits
.globl DrawMenuTextLow
DrawMenuTextLow:
    addiu $sp, $sp, -0x38
    sw $s0, 0x20($sp)
    addu $s0, $a2, $zero
    sw $s3, 0x2C($sp)
    addu $s3, $a3, $zero
    sw $ra, 0x30($sp)
    sw $s2, 0x28($sp)
    beq $s0, $zero, .L80027018
     sw $s1, 0x24($sp)
    lbu $v0, %gp_rel(most_letters)($gp)
    nop
    beq $v0, $zero, .L80026FB8
     addu $s2, $zero, $zero
    sll $s1, $a1, 16
.L80026F28:
    lbu $v1, 0x0($s0)
    ori $v0, $zero, 0xFF
    andi $t0, $v1, 0xFF
    beq $t0, $v0, .L80026FB8
     addiu $v0, $v1, 0x6
    andi $v0, $v0, 0xFF
    sltiu $v0, $v0, 0x5
    bne $v0, $zero, .L80026F54
     ori $v0, $zero, 0xF8
    bne $t0, $v0, .L80026F78
     sra $a1, $s1, 16
.L80026F54:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sra $a1, $s1, 16
    andi $a2, $s3, 0xFF
    lbu $a3, 0x1($s0)
    addiu $s0, $s0, 0x2
    sll $a3, $a3, 8
    j .L80026F8C
     or $a3, $t0, $a3
.L80026F78:
    addiu $s0, $s0, 0x1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    andi $a2, $s3, 0xFF
    addu $a3, $t0, $zero
.L80026F8C:
    jal DrawMenuLetterLow
     nop
    addu $a0, $v0, $zero
    addiu $v0, $s2, 0x1
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    lbu $v1, %gp_rel(most_letters)($gp)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L80026F28
     nop
.L80026FB8:
    lbu $v0, %gp_rel(menu_draw_flag)($gp)
    nop
    beq $v0, $zero, .L80027018
     addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x3E
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    ori $v0, $zero, 0xFF
    sh $v0, 0x1C($sp)
    sh $v0, 0x1E($sp)
    addiu $v0, $sp, 0x18
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    jal SetDrawMode
     sw $v0, 0x10($sp)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lw $a0, %gp_rel(menu_draw_list)($gp)
    addiu $v0, $a1, 0xC
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     nop
.L80027018:
    lw $ra, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine main 80027038 DrawMenuSignLow
# WHAT IT DOES: Draws one of the small signs.
# HOW: The first 41 and the ten after them are made of two: a sign of the font and a mark above it.
# Entry: the place, the sign, the colour. Exit: one or two packets.
.section .text.DrawMenuSignLow, "ax", @progbits
.globl DrawMenuSignLow
DrawMenuSignLow:
    addiu $sp, $sp, -0x30
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $a0, $zero
    sw $s5, 0x24($sp)
    addu $s5, $s0, $zero
    sw $s4, 0x20($sp)
    addu $s4, $a3, $zero
    sw $s2, 0x18($sp)
    andi $s2, $a2, 0xFF
    sltiu $v0, $s2, 0x29
    sw $ra, 0x28($sp)
    beq $v0, $zero, .L80027128
     sw $s1, 0x14($sp)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x3
    sb $v0, 0x3($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x74
    sb $v0, 0x7($v1)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    ori $a0, $zero, 0x100
    andi $a1, $s4, 0xFF
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addiu $a1, $a1, 0x1E0
    sh $s3, 0x8($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $s0, -0x8
    sh $v0, 0xA($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x88
    sb $v0, 0xC($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x98
    jal GetClut
     sb $v0, 0xD($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    nop
    sh $v0, 0xE($v1)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lw $a0, %gp_rel(menu_draw_list)($gp)
    addiu $v0, $a1, 0x10
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     nop
    j .L80027200
     addiu $v1, $s2, 0x40
.L80027128:
    addiu $v0, $a2, 0x4C
    andi $v0, $v0, 0xFF
    sltiu $v0, $v0, 0x1A
    bne $v0, $zero, .L80027220
     andi $v0, $a2, 0xF
    addiu $v0, $a2, -0x29
    andi $v0, $v0, 0xFF
    sltiu $v0, $v0, 0xA
    beq $v0, $zero, .L8002721C
     ori $v0, $zero, 0x3
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    nop
    sb $v0, 0x3($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x74
    sb $v0, 0x7($v1)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    ori $a0, $zero, 0x100
    andi $a1, $s4, 0xFF
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addiu $a1, $a1, 0x1E0
    sh $s3, 0x8($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    addiu $v0, $s0, -0x8
    sh $v0, 0xA($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x90
    sb $v0, 0xC($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x98
    jal GetClut
     sb $v0, 0xD($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    nop
    sh $v0, 0xE($v1)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lw $a0, %gp_rel(menu_draw_list)($gp)
    addiu $v0, $a1, 0x10
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     nop
    addiu $v1, $s2, 0x17
.L80027200:
    andi $v0, $v1, 0xF
    sll $v0, $v0, 3
    ori $s1, $v0, 0x80
    sra $v1, $v1, 4
    sll $v1, $v1, 3
    j .L80027234
     addiu $s0, $v1, 0x80
.L8002721C:
    andi $v0, $a2, 0xF
.L80027220:
    sll $v0, $v0, 3
    ori $s1, $v0, 0x80
    srl $v0, $s2, 4
    sll $v0, $v0, 3
    ori $s0, $v0, 0x80
.L80027234:
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x3
    sb $v0, 0x3($v1)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    ori $v0, $zero, 0x74
    sb $v0, 0x7($v1)
    lui $a0, %hi(next_packet)
    lw $a0, %lo(next_packet)($a0)
    jal SetShadeTex
     ori $a1, $zero, 0x1
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    nop
    sh $s3, 0x8($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    ori $a0, $zero, 0x100
    sh $s5, 0xA($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    andi $a1, $s4, 0xFF
    sb $s1, 0xC($v0)
    lui $v0, %hi(next_packet)
    lw $v0, %lo(next_packet)($v0)
    addiu $a1, $a1, 0x1E0
    jal GetClut
     sb $s0, 0xD($v0)
    lui $v1, %hi(next_packet)
    lw $v1, %lo(next_packet)($v1)
    nop
    sh $v0, 0xE($v1)
    lui $a1, %hi(next_packet)
    lw $a1, %lo(next_packet)($a1)
    lw $a0, %gp_rel(menu_draw_list)($gp)
    addiu $v0, $a1, 0x10
    lui $at, %hi(next_packet)
    sw $v0, %lo(next_packet)($at)
    jal AddPrim
     nop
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
