# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 8001F6AC MenuNothing
# WHAT IT DOES: Nothing. The equipment menu calls it.
# HOW: It is empty.
# Entry: nothing. Exit: nothing.
.section .text.MenuNothing, "ax", @progbits
.globl MenuNothing
MenuNothing:
    jr $ra
     nop

# @routine main 8001F6B4 IsMenuMessageOpen
# WHAT IT DOES: Tells whether a short message is on the screen.
# HOW: Its state is 0 when there is none.
# Entry: nothing. Exit: the state.
.section .text.IsMenuMessageOpen, "ax", @progbits
.globl IsMenuMessageOpen
IsMenuMessageOpen:
    lbu $v0, %gp_rel(menu_message_state)($gp)
    jr $ra
     nop

# @routine main 8001F6C0 OpenMenuMessage
# WHAT IT DOES: Opens a short message.
# HOW: Sets the time, the text and the first step.
# Entry: the text, its colour. Exit: the message's state.
.section .text.OpenMenuMessage, "ax", @progbits
.globl OpenMenuMessage
OpenMenuMessage:
    ori $v1, $zero, 0x1
    ori $v0, $zero, 0x28
    sb $v1, %gp_rel(menu_message_state)($gp)
    sb $a1, %gp_rel(menu_message_text_colour)($gp)
    sw $v0, %gp_rel(menu_message_time)($gp)
    sw $a0, %gp_rel(menu_message_text)($gp)
    sb $v1, %gp_rel(menu_message_step)($gp)
    jr $ra
     nop

# @routine main 8001F6E4 SetMenuMessagePlace
# WHAT IT DOES: Gives the short messages a place of their own, or takes it away.
# HOW: Without a place they are in the middle, and one that is open is closed at once.
# Entry: whether there is a place, the place. Exit: the three globals.
.section .text.SetMenuMessagePlace, "ax", @progbits
.globl SetMenuMessagePlace
SetMenuMessagePlace:
    sb $a0, %gp_rel(menu_message_has_place)($gp)
    sll $a0, $a0, 16
    beq $a0, $zero, .L8001F704
     nop
    sh $a1, %gp_rel(menu_message_x)($gp)
    sh $a2, %gp_rel(menu_message_y)($gp)
    j .L8001F708
     nop
.L8001F704:
    sb $zero, %gp_rel(menu_message_state)($gp)
.L8001F708:
    jr $ra
     nop

# @routine main 8001F710 DrawMenuMessageLow
# WHAT IT DOES: Opens, shows and closes the short message, one frame at a time.
# HOW: The window grows in steps of a third, stays for its time, and shrinks again. A message in the
#      middle goes by itself or with a button, one with a place only with a button. Its window has
#      colours of its own, so the player's are kept aside meanwhile.
# Entry: nothing. Exit: the picture; the message's state.
.section .text.DrawMenuMessageLow, "ax", @progbits
.globl DrawMenuMessageLow
DrawMenuMessageLow:
    lbu $v0, %gp_rel(menu_message_state)($gp)
    addiu $sp, $sp, -0x30
    sw $ra, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    beq $v0, $zero, .L8001FA0C
     sw $s0, 0x20($sp)
    lw $a0, %gp_rel(menu_message_text)($gp)
    jal GetTextWidthLow
     nop
    addu $s2, $v0, $zero
    lbu $v1, %gp_rel(menu_message_state)($gp)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L8001F83C
     slti $v0, $v1, 0x3
    beq $v0, $zero, .L8001F764
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L8001F778
     lui $v0, 0x5555
    j .L8001F9E4
     nop
.L8001F764:
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L8001F92C
     lui $v0, 0x5555
    j .L8001F9E4
     nop
.L8001F778:
    ori $v0, $v0, 0x5556
    mult $s2, $v0
    sra $v0, $s2, 31
    mfhi $t0
    lbu $a0, %gp_rel(menu_message_step)($gp)
    subu $v0, $t0, $v0
    mult $v0, $a0
    lbu $v1, %gp_rel(menu_message_has_place)($gp)
    mflo $a3
    bne $v1, $zero, .L8001F7CC
     sll $a2, $a0, 3
    ori $s1, $zero, 0xB4
    ori $s0, $zero, 0x68
    sw $a2, 0x10($sp)
    addiu $a0, $sp, 0x18
    srl $a1, $a3, 31
    addu $a1, $a3, $a1
    sra $a1, $a1, 1
    subu $a1, $s1, $a1
    j .L8001F808
     srl $a2, $a2, 1
.L8001F7CC:
    addiu $a0, $sp, 0x18
    addiu $a1, $s2, 0x10
    srl $v0, $a1, 31
    addu $a1, $a1, $v0
    sra $a1, $a1, 1
    srl $v0, $a3, 31
    addu $v0, $a3, $v0
    sra $v0, $v0, 1
    sw $a2, 0x10($sp)
    srl $a2, $a2, 1
    addiu $a2, $a2, -0xC
    lh $s1, %gp_rel(menu_message_x)($gp)
    lh $s0, %gp_rel(menu_message_y)($gp)
    addu $a1, $s1, $a1
    subu $a1, $a1, $v0
.L8001F808:
    jal SetMenuRect
     subu $a2, $s0, $a2
    lbu $v0, %gp_rel(menu_message_step)($gp)
    ori $v1, $zero, 0x3
    addiu $v0, $v0, 0x1
    sb $v0, %gp_rel(menu_message_step)($gp)
    andi $v0, $v0, 0xFF
    bne $v0, $v1, .L8001F9E4
     ori $v0, $zero, 0x2
    sb $v0, %gp_rel(menu_message_step)($gp)
    sb $v0, %gp_rel(menu_message_state)($gp)
    j .L8001F9E4
     nop
.L8001F83C:
    lbu $v0, %gp_rel(menu_message_has_place)($gp)
    nop
    bne $v0, $zero, .L8001F880
     ori $s1, $zero, 0xB4
    srl $s0, $s2, 31
    addu $s0, $s2, $s0
    sra $s0, $s0, 1
    subu $s0, $s1, $s0
    addu $a0, $s0, $zero
    lw $a2, %gp_rel(menu_message_text)($gp)
    lbu $a3, %gp_rel(menu_message_text_colour)($gp)
    jal DrawMenuTextLow
     ori $a1, $zero, 0x62
    addiu $a0, $sp, 0x18
    addiu $a1, $s0, -0x8
    j .L8001F8A8
     ori $a2, $zero, 0x5C
.L8001F880:
    lh $s1, %gp_rel(menu_message_x)($gp)
    lh $s0, %gp_rel(menu_message_y)($gp)
    lw $a2, %gp_rel(menu_message_text)($gp)
    lbu $a3, %gp_rel(menu_message_text_colour)($gp)
    addiu $a0, $s1, 0x8
    jal DrawMenuTextLow
     addiu $a1, $s0, 0x6
    addiu $a0, $sp, 0x18
    addu $a1, $s1, $zero
    addu $a2, $s0, $zero
.L8001F8A8:
    addiu $a3, $s2, 0x10
    ori $v0, $zero, 0x18
    jal SetMenuRect
     sw $v0, 0x10($sp)
    lw $v0, %gp_rel(menu_message_time)($gp)
    nop
    beq $v0, $zero, .L8001F8CC
     addiu $v0, $v0, -0x1
    sw $v0, %gp_rel(menu_message_time)($gp)
.L8001F8CC:
    lw $v0, %gp_rel(menu_message_time)($gp)
    nop
    slti $v0, $v0, 0x14
    beq $v0, $zero, .L8001F9E4
     nop
    jal DiscStep
     nop
    bne $v0, $zero, .L8001F9E4
     nop
    lbu $v0, %gp_rel(menu_message_has_place)($gp)
    nop
    bne $v0, $zero, .L8001F910
     nop
    lw $v0, %gp_rel(menu_message_time)($gp)
    nop
    beq $v0, $zero, .L8001F920
     ori $v0, $zero, 0x3
.L8001F910:
    jal PadReadFirst
     nop
    beq $v0, $zero, .L8001F9E4
     ori $v0, $zero, 0x3
.L8001F920:
    sb $v0, %gp_rel(menu_message_state)($gp)
    j .L8001F9E4
     nop
.L8001F92C:
    ori $v0, $v0, 0x5556
    mult $s2, $v0
    sra $v0, $s2, 31
    mfhi $t0
    lbu $a0, %gp_rel(menu_message_step)($gp)
    subu $v0, $t0, $v0
    mult $v0, $a0
    lbu $v1, %gp_rel(menu_message_has_place)($gp)
    mflo $a3
    bne $v1, $zero, .L8001F980
     sll $a2, $a0, 3
    ori $s1, $zero, 0xB4
    ori $s0, $zero, 0x68
    sw $a2, 0x10($sp)
    addiu $a0, $sp, 0x18
    srl $a1, $a3, 31
    addu $a1, $a3, $a1
    sra $a1, $a1, 1
    subu $a1, $s1, $a1
    j .L8001F9BC
     srl $a2, $a2, 1
.L8001F980:
    addiu $a0, $sp, 0x18
    addiu $a1, $s2, 0x10
    srl $v0, $a1, 31
    addu $a1, $a1, $v0
    sra $a1, $a1, 1
    srl $v0, $a3, 31
    addu $v0, $a3, $v0
    sra $v0, $v0, 1
    sw $a2, 0x10($sp)
    srl $a2, $a2, 1
    addiu $a2, $a2, -0xC
    lh $s1, %gp_rel(menu_message_x)($gp)
    lh $s0, %gp_rel(menu_message_y)($gp)
    addu $a1, $s1, $a1
    subu $a1, $a1, $v0
.L8001F9BC:
    jal SetMenuRect
     subu $a2, $s0, $a2
    lbu $v0, %gp_rel(menu_message_step)($gp)
    nop
    addiu $v0, $v0, -0x1
    sb $v0, %gp_rel(menu_message_step)($gp)
    andi $v0, $v0, 0xFF
    bne $v0, $zero, .L8001F9E4
     nop
    sb $zero, %gp_rel(menu_message_state)($gp)
.L8001F9E4:
    jal SaveWindowColours
     nop
    lui $a0, %hi(menu_message_colours)
    addiu $a0, $a0, %lo(menu_message_colours)
    jal UseWindowColours
     nop
    jal DrawMenuWindowLow
     addiu $a0, $sp, 0x18
    jal RestoreWindowColours
     nop
.L8001FA0C:
    lw $ra, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
