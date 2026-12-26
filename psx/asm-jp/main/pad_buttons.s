# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 8001C410 PadStart
# WHAT IT DOES: Starts the reading of the pads and stops the script.
# HOW: Sony's library is only started once.
# Entry: nothing. Exit: the library writes to the two buffers.
.section .text.PadStart, "ax", @progbits
.globl PadStart
PadStart:
    lbu $v0, %gp_rel(pads_started)($gp)
    addiu $sp, $sp, -0x18
    bne $v0, $zero, .L8001C448
     sw $ra, 0x10($sp)
    ori $v0, $zero, 0x1
    sb $v0, %gp_rel(pads_started)($gp)
    jal StartPAD
     nop
    lui $a0, %hi(pad_buffers)
    addiu $a0, $a0, %lo(pad_buffers)
    ori $a1, $zero, 0x4
    addiu $a2, $a0, 0x22
    jal InitPAD
     ori $a3, $zero, 0x4
.L8001C448:
    lui $at, %hi(button_script_running)
    sw $zero, %lo(button_script_running)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001C460 StartMenuTutorial
# WHAT IT DOES: Sets the script that presses the buttons.
# HOW: It begins after 20 frames.
# Entry: the script. Exit: its place and the wait.
.section .text.StartMenuTutorial, "ax", @progbits
.globl StartMenuTutorial
StartMenuTutorial:
    ori $v0, $zero, 0x14
    sw $a0, %gp_rel(button_script)($gp)
    sw $v0, %gp_rel(button_script_wait)($gp)
    jr $ra
     nop

# @routine main 8001C474 PadReadFirst
# WHAT IT DOES: Tells the buttons that are down on the first pad.
# HOW: Only a plain pad counts. Its two bytes are turned over.
# Entry: nothing. Exit: one bit for each button.
.section .text.PadReadFirst, "ax", @progbits
.globl PadReadFirst
PadReadFirst:
    lui $v1, %hi(pad_buffers)
    lbu $v1, %lo(pad_buffers)($v1)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L8001C4BC
     addu $v0, $zero, $zero
    lui $v1, %hi(D_80069541)
    lbu $v1, %lo(D_80069541)($v1)
    ori $v0, $zero, 0x41
    bne $v1, $v0, .L8001C4B8
     nop
    lui $v0, %hi(D_80069542)
    lbu $v0, %lo(D_80069542)($v0)
    lui $v1, %hi(D_80069543)
    lbu $v1, %lo(D_80069543)($v1)
    sll $v0, $v0, 8
    j .L8001C4BC
     nor $v0, $v1, $v0
.L8001C4B8:
    addu $v0, $zero, $zero
.L8001C4BC:
    jr $ra
     andi $v0, $v0, 0xFFFF

# @routine main 8001C4C4 ShowTutorialText
# WHAT IT DOES: Shows a text of the script as a short message.
# HOW: The text stands in the script itself. Its end is looked for; the codes 250 to 254 have a second
#      byte. The script waits until the message is gone.
# Entry: the text. Exit: the script behind it.
.section .text.ShowTutorialText, "ax", @progbits
.globl ShowTutorialText
ShowTutorialText:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lh $a1, %gp_rel(button_script_text_x)($gp)
    lh $a2, %gp_rel(button_script_text_y)($gp)
    ori $v0, $zero, 0x1
    sw $ra, 0x14($sp)
    sb $v0, %gp_rel(button_script_text_open)($gp)
    jal SetMenuMessagePlace
     ori $a0, $zero, 0x1
    addu $a0, $s0, $zero
    jal OpenMenuMessage
     ori $a1, $zero, 0x7
    addu $a0, $zero, $zero
    ori $a1, $zero, 0xFF
.L8001C500:
    lbu $v1, 0x0($s0)
    nop
    slti $v0, $v1, 0xFF
    beq $v0, $zero, .L8001C524
     slti $v0, $v1, 0xFA
    bne $v0, $zero, .L8001C524
     nop
    j .L8001C528
     addiu $s0, $s0, 0x2
.L8001C524:
    addiu $s0, $s0, 0x1
.L8001C528:
    lbu $v0, 0x0($s0)
    nop
    bne $v0, $a1, .L8001C540
     nop
    j .L8001C550
     addiu $s0, $s0, 0x1
.L8001C540:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x100
    bne $v0, $zero, .L8001C500
     nop
.L8001C550:
    addu $v0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001C568 CheckTutorialText
# WHAT IT DOES: Lets the script go on when its message is gone.
# HOW: Asks whether a message is on the screen.
# Entry: nothing. Exit: button_script_text_open.
.section .text.CheckTutorialText, "ax", @progbits
.globl CheckTutorialText
CheckTutorialText:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal IsMenuMessageOpen
     nop
    andi $v0, $v0, 0xFF
    bne $v0, $zero, .L8001C588
     nop
    sb $zero, %gp_rel(button_script_text_open)($gp)
.L8001C588:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001C598 StepMenuTutorial
# WHAT IT DOES: Carries out one order of the script that presses the buttons.
# HOW: 0 waits, 2 to 13 press a button, 16 shows a text, 18 says where, 17 ends the script.
# Entry: nothing. Exit: the button; the wait until the next order.
.section .text.StepMenuTutorial, "ax", @progbits
.globl StepMenuTutorial
StepMenuTutorial:
    lbu $v0, %gp_rel(button_script_text_open)($gp)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    beq $v0, $zero, .L8001C5C0
     sw $ra, 0x14($sp)
    jal CheckTutorialText
     nop
    j .L8001C750
     addu $v0, $s0, $zero
.L8001C5C0:
    lw $v0, %gp_rel(button_script)($gp)
    nop
    addiu $v1, $v0, 0x1
    sw $v1, %gp_rel(button_script)($gp)
    lbu $v1, 0x0($v0)
    nop
    sltiu $v0, $v1, 0x13
    beq $v0, $zero, .L8001C74C
     sll $v0, $v1, 2
    lui $at, %hi(D_800102B4)
    addiu $at, $at, %lo(D_800102B4)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L8001C600:
    lw $v0, %gp_rel(button_script)($gp)
    nop
    addiu $v1, $v0, 0x1
    sw $v1, %gp_rel(button_script)($gp)
    lbu $a0, 0x0($v0)
    nop
    sw $a0, %gp_rel(button_script_wait)($gp)
    lbu $v1, 0x1($v0)
    addiu $v0, $v0, 0x2
    sw $v0, %gp_rel(button_script)($gp)
    sll $v1, $v1, 8
    addu $a0, $a0, $v1
    sw $a0, %gp_rel(button_script_wait)($gp)
    j .L8001C750
     addu $v0, $s0, $zero
.L8001C63C:
    j .L8001C698
     ori $s0, $zero, 0x1000
.L8001C644:
    j .L8001C698
     ori $s0, $zero, 0x4000
.L8001C64C:
    j .L8001C698
     ori $s0, $zero, 0x8000
.L8001C654:
    j .L8001C698
     ori $s0, $zero, 0x2000
.L8001C65C:
    j .L8001C698
     ori $s0, $zero, 0x80
.L8001C664:
    j .L8001C698
     ori $s0, $zero, 0x20
.L8001C66C:
    j .L8001C698
     ori $s0, $zero, 0x10
.L8001C674:
    j .L8001C698
     ori $s0, $zero, 0x40
.L8001C67C:
    j .L8001C698
     ori $s0, $zero, 0x8
.L8001C684:
    j .L8001C698
     ori $s0, $zero, 0x2
.L8001C68C:
    j .L8001C698
     ori $s0, $zero, 0x4
.L8001C694:
    ori $s0, $zero, 0x1
.L8001C698:
    ori $v0, $zero, 0x14
    sw $v0, %gp_rel(button_script_wait)($gp)
    j .L8001C750
     addu $v0, $s0, $zero
.L8001C6A8:
    lw $a0, %gp_rel(button_script)($gp)
    jal ShowTutorialText
     nop
    sw $v0, %gp_rel(button_script)($gp)
    ori $v0, $zero, 0x50
    sw $v0, %gp_rel(button_script_wait)($gp)
    j .L8001C750
     addu $v0, $s0, $zero
.L8001C6C8:
    lw $v0, %gp_rel(button_script)($gp)
    nop
    addiu $v1, $v0, 0x1
    sw $v1, %gp_rel(button_script)($gp)
    lbu $a1, 0x0($v0)
    nop
    sh $a1, %gp_rel(button_script_text_x)($gp)
    lbu $v1, 0x1($v0)
    addiu $a0, $v0, 0x3
    sw $a0, %gp_rel(button_script)($gp)
    sll $v1, $v1, 8
    addu $a1, $a1, $v1
    sh $a1, %gp_rel(button_script_text_x)($gp)
    lbu $a0, 0x2($v0)
    nop
    sh $a0, %gp_rel(button_script_text_y)($gp)
    lbu $v1, 0x3($v0)
    addiu $v0, $v0, 0x4
    sw $v0, %gp_rel(button_script)($gp)
    ori $v0, $zero, 0x3C
    sw $v0, %gp_rel(button_script_wait)($gp)
    sll $v1, $v1, 8
    addu $a0, $a0, $v1
    sh $a0, %gp_rel(button_script_text_y)($gp)
    j .L8001C750
     addu $v0, $s0, $zero
.L8001C730:
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetMenuMessagePlace
     addu $a2, $zero, $zero
    lui $at, %hi(button_script_running)
    sw $zero, %lo(button_script_running)($at)
    sw $zero, %gp_rel(button_script_wait)($gp)
.L8001C74C:
    addu $v0, $s0, $zero
.L8001C750:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table main 800102B4 D_800102B4
.section .rodata.D_800102B4, "a", @progbits
.globl D_800102B4
D_800102B4:
    .word .L8001C600
    .word .L8001C74C
    .word .L8001C63C
    .word .L8001C644
    .word .L8001C64C
    .word .L8001C654
    .word .L8001C66C
    .word .L8001C674
    .word .L8001C65C
    .word .L8001C664
    .word .L8001C67C
    .word .L8001C684
    .word .L8001C68C
    .word .L8001C694
    .word .L8001C74C
    .word .L8001C74C
    .word .L8001C6A8
    .word .L8001C730
    .word .L8001C6C8

# @routine main 8001C764 ReadTutorialButtons
# WHAT IT DOES: Tells the buttons that the script holds down.
# HOW: Counts its wait down. The next order waits until the menu is still and the disc is not busy.
# Entry: nothing. Exit: the button, 0 while it waits.
.section .text.ReadTutorialButtons, "ax", @progbits
.globl ReadTutorialButtons
ReadTutorialButtons:
    lw $v0, %gp_rel(button_script_wait)($gp)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    beq $v0, $zero, .L8001C78C
     sw $ra, 0x14($sp)
    addiu $v0, $v0, -0x1
    sw $v0, %gp_rel(button_script_wait)($gp)
    j .L8001C7D0
     andi $v0, $s0, 0xFFFF
.L8001C78C:
    jal GetMenuTransition
     nop
    beq $v0, $zero, .L8001C7B0
     nop
    jal GetMenuTransition
     nop
    ori $v1, $zero, 0x1
    bne $v0, $v1, .L8001C7D0
     andi $v0, $s0, 0xFFFF
.L8001C7B0:
    jal DiscStep
     nop
    bne $v0, $zero, .L8001C7D0
     andi $v0, $s0, 0xFFFF
    jal StepMenuTutorial
     nop
    addu $s0, $v0, $zero
    andi $v0, $s0, 0xFFFF
.L8001C7D0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001C7E4 PadReadBoth
# WHAT IT DOES: Tells the buttons that are down on both pads.
# HOW: While the script runs it stands for the first pad.
# Entry: nothing. Exit: the first pad in the lower half, the second in the upper.
.section .text.PadReadBoth, "ax", @progbits
.globl PadReadBoth
PadReadBoth:
    lui $v0, %hi(button_script_running)
    lw $v0, %lo(button_script_running)($v0)
    addiu $sp, $sp, -0x18
    bne $v0, $zero, .L8001C844
     sw $ra, 0x10($sp)
    lui $v1, %hi(pad_buffers)
    lbu $v1, %lo(pad_buffers)($v1)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L8001C83C
     ori $v0, $zero, 0x41
    lui $v1, %hi(D_80069541)
    lbu $v1, %lo(D_80069541)($v1)
    nop
    bne $v1, $v0, .L8001C850
     addu $a0, $zero, $zero
    lui $v0, %hi(D_80069542)
    lbu $v0, %lo(D_80069542)($v0)
    lui $v1, %hi(D_80069543)
    lbu $v1, %lo(D_80069543)($v1)
    sll $v0, $v0, 8
    j .L8001C850
     nor $a0, $v1, $v0
.L8001C83C:
    j .L8001C850
     addu $a0, $zero, $zero
.L8001C844:
    jal ReadTutorialButtons
     nop
    addu $a0, $v0, $zero
.L8001C850:
    lui $v1, %hi(D_80069562)
    lbu $v1, %lo(D_80069562)($v1)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L8001C898
     addu $v0, $zero, $zero
    lui $v1, %hi(D_80069563)
    lbu $v1, %lo(D_80069563)($v1)
    ori $v0, $zero, 0x41
    bne $v1, $v0, .L8001C894
     nop
    lui $v0, %hi(D_80069564)
    lbu $v0, %lo(D_80069564)($v0)
    lui $v1, %hi(D_80069565)
    lbu $v1, %lo(D_80069565)($v1)
    sll $v0, $v0, 8
    j .L8001C898
     nor $v0, $v1, $v0
.L8001C894:
    addu $v0, $zero, $zero
.L8001C898:
    andi $v1, $a0, 0xFFFF
    sll $v0, $v0, 16
    lw $ra, 0x10($sp)
    or $v0, $v1, $v0
    jr $ra
     addiu $sp, $sp, 0x18

# @routine main 8001C8B0 PadReadInOwnOrder
# WHAT IT DOES: Tells the buttons that are down, in the order the player chose.
# HOW: A table names the new button of each. The second pad and the script are left as they are.
# Entry: nothing. Exit: the first pad in the lower half, the second in the upper.
.section .text.PadReadInOwnOrder, "ax", @progbits
.globl PadReadInOwnOrder
PadReadInOwnOrder:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal PadReadBoth
     nop
    addu $a2, $v0, $zero
    lui $v1, 0xFFFF
    lui $v0, %hi(menu_settings)
    lhu $v0, %lo(menu_settings)($v0)
    nop
    srl $v0, $v0, 2
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L8001C948
     and $a3, $a2, $v1
    lui $v0, %hi(button_script_running)
    lw $v0, %lo(button_script_running)($v0)
    nop
    bne $v0, $zero, .L8001C94C
     andi $a0, $a2, 0xFFFF
    addu $a0, $zero, $zero
    addu $v1, $zero, $zero
    ori $a1, $zero, 0x1
    sllv $v0, $a1, $v1
.L8001C908:
    and $v0, $a2, $v0
    beq $v0, $zero, .L8001C930
     nop
    lui $at, %hi(own_button_order)
    addiu $at, $at, %lo(own_button_order)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    sllv $v0, $a1, $v0
    or $a0, $a0, $v0
.L8001C930:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x10
    beq $v0, $zero, .L8001C94C
     nop
    j .L8001C908
     sllv $v0, $a1, $v1
.L8001C948:
    andi $a0, $a2, 0xFFFF
.L8001C94C:
    lw $ra, 0x10($sp)
    or $v0, $a0, $a3
    jr $ra
     addiu $sp, $sp, 0x18

# @routine main 8001C95C PadUpdateBattle
# WHAT IT DOES: Tells the battle's menus which buttons went down, and repeats those that stay down.
# HOW: Works on a copy of the buttons read last. The first repeat comes after eight calls, the next ones
#      every second call.
# Entry: nothing. Exit: battle_pad_held for both pads.
.section .text.PadUpdateBattle, "ax", @progbits
.globl PadUpdateBattle
PadUpdateBattle:
    lui $v0, %hi(menu_pad2_held)
    lhu $v0, %lo(menu_pad2_held)($v0)
    lui $a0, %hi(heldButtons)
    lhu $a0, %lo(heldButtons)($a0)
    lui $v1, %hi(battle_pad_before)
    lhu $v1, %lo(battle_pad_before)($v1)
    lui $at, %hi(battle_pad2_held)
    sh $v0, %lo(battle_pad2_held)($at)
    xor $v0, $a0, $v1
    and $v0, $v0, $a0
    lui $at, %hi(battle_pad_held)
    sh $a0, %lo(battle_pad_held)($at)
    lui $at, %hi(battle_pad_pressed)
    sh $v0, %lo(battle_pad_pressed)($at)
    beq $a0, $v1, .L8001C9AC
     addiu $sp, $sp, -0x20
    sh $zero, %gp_rel(battle_pad_repeating)($gp)
    sh $zero, %gp_rel(battle_pad_wait)($gp)
    j .L8001CA1C
     nop
.L8001C9AC:
    lh $v0, %gp_rel(battle_pad_repeating)($gp)
    nop
    beq $v0, $zero, .L8001C9E8
     ori $v0, $zero, 0x1
    lh $v1, %gp_rel(battle_pad_wait)($gp)
    nop
    bne $v1, $v0, .L8001C9E0
     addu $a1, $v1, $zero
    lui $at, %hi(battle_pad_repeated)
    sh $a0, %lo(battle_pad_repeated)($at)
    sh $zero, %gp_rel(battle_pad_wait)($gp)
    j .L8001CA1C
     nop
.L8001C9E0:
    j .L8001CA10
     addiu $v0, $a1, 0x1
.L8001C9E8:
    lh $v1, %gp_rel(battle_pad_wait)($gp)
    ori $v0, $zero, 0x7
    bne $v1, $v0, .L8001CA0C
     addu $a0, $v1, $zero
    ori $v0, $zero, 0x1
    sh $v0, %gp_rel(battle_pad_repeating)($gp)
    sh $zero, %gp_rel(battle_pad_wait)($gp)
    j .L8001CA14
     nop
.L8001CA0C:
    addiu $v0, $a0, 0x1
.L8001CA10:
    sh $v0, %gp_rel(battle_pad_wait)($gp)
.L8001CA14:
    lui $at, %hi(battle_pad_repeated)
    sh $zero, %lo(battle_pad_repeated)($at)
.L8001CA1C:
    lui $a1, %hi(battle_pad2_held)
    lhu $a1, %lo(battle_pad2_held)($a1)
    lui $v1, %hi(battle_pad2_before)
    lhu $v1, %lo(battle_pad2_before)($v1)
    nop
    xor $v0, $a1, $v1
    and $v0, $v0, $a1
    lui $at, %hi(battle_pad2_pressed)
    sh $v0, %lo(battle_pad2_pressed)($at)
    beq $a1, $v1, .L8001CA58
     nop
    sh $zero, %gp_rel(battle_pad2_repeating)($gp)
    sh $zero, %gp_rel(battle_pad2_wait)($gp)
    j .L8001CAC0
     nop
.L8001CA58:
    lh $v0, %gp_rel(battle_pad2_repeating)($gp)
    nop
    beq $v0, $zero, .L8001CA8C
     ori $v0, $zero, 0x1
    lh $v1, %gp_rel(battle_pad2_wait)($gp)
    nop
    bne $v1, $v0, .L8001CAB0
     addu $a0, $v1, $zero
    lui $at, %hi(battle_pad2_repeated)
    sh $a1, %lo(battle_pad2_repeated)($at)
    sh $zero, %gp_rel(battle_pad2_wait)($gp)
    j .L8001CAC0
     nop
.L8001CA8C:
    lh $v1, %gp_rel(battle_pad2_wait)($gp)
    ori $v0, $zero, 0x7
    bne $v1, $v0, .L8001CAB0
     addu $a0, $v1, $zero
    ori $v0, $zero, 0x1
    sh $v0, %gp_rel(battle_pad2_repeating)($gp)
    sh $zero, %gp_rel(battle_pad2_wait)($gp)
    j .L8001CAB8
     nop
.L8001CAB0:
    addiu $v0, $a0, 0x1
    sh $v0, %gp_rel(battle_pad2_wait)($gp)
.L8001CAB8:
    lui $at, %hi(battle_pad2_repeated)
    sh $zero, %lo(battle_pad2_repeated)($at)
.L8001CAC0:
    lui $v0, %hi(battle_pad_repeated)
    lhu $v0, %lo(battle_pad_repeated)($v0)
    lui $v1, %hi(battle_pad_pressed)
    lhu $v1, %lo(battle_pad_pressed)($v1)
    lui $a0, %hi(battle_pad_held)
    lhu $a0, %lo(battle_pad_held)($a0)
    lui $a1, %hi(battle_pad2_held)
    lhu $a1, %lo(battle_pad2_held)($a1)
    or $v0, $v0, $v1
    lui $at, %hi(battle_pad_repeated)
    sh $v0, %lo(battle_pad_repeated)($at)
    lui $v0, %hi(battle_pad2_repeated)
    lhu $v0, %lo(battle_pad2_repeated)($v0)
    lui $v1, %hi(battle_pad2_pressed)
    lhu $v1, %lo(battle_pad2_pressed)($v1)
    lui $at, %hi(battle_pad_before)
    sh $a0, %lo(battle_pad_before)($at)
    lui $at, %hi(battle_pad2_before)
    sh $a1, %lo(battle_pad2_before)($at)
    or $v0, $v0, $v1
    lui $at, %hi(battle_pad2_repeated)
    sh $v0, %lo(battle_pad2_repeated)($at)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8001CB24 PadUpdateMenus
# WHAT IT DOES: Reads the pads for the menus: what is down, what went down, and repeats.
# HOW: The first pad has the order the player chose, unless the script presses the buttons. The first
#      repeat comes after sixteen calls, the next ones every fourth call.
# Entry: nothing. Exit: heldButtons for both pads.
.section .text.PadUpdateMenus, "ax", @progbits
.globl PadUpdateMenus
PadUpdateMenus:
    addiu $sp, $sp, -0x38
    sw $ra, 0x30($sp)
    jal PadReadBoth
     nop
    addu $a1, $v0, $zero
    lui $v0, %hi(menu_settings)
    lhu $v0, %lo(menu_settings)($v0)
    srl $v1, $a1, 16
    lui $at, %hi(menu_pad2_held)
    sh $v1, %lo(menu_pad2_held)($at)
    srl $v0, $v0, 2
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L8001CBCC
     nop
    lui $v0, %hi(button_script_running)
    lw $v0, %lo(button_script_running)($v0)
    nop
    bne $v0, $zero, .L8001CBCC
     addu $a0, $zero, $zero
    lui $at, %hi(heldButtons)
    sh $zero, %lo(heldButtons)($at)
    ori $a2, $zero, 0x1
    sllv $v0, $a2, $a0
.L8001CB80:
    and $v0, $a1, $v0
    beq $v0, $zero, .L8001CBB4
     nop
    lui $at, %hi(own_button_order)
    addiu $at, $at, %lo(own_button_order)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    lui $v1, %hi(heldButtons)
    lhu $v1, %lo(heldButtons)($v1)
    sllv $v0, $a2, $v0
    or $v1, $v1, $v0
    lui $at, %hi(heldButtons)
    sh $v1, %lo(heldButtons)($at)
.L8001CBB4:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x10
    bne $v0, $zero, .L8001CB80
     sllv $v0, $a2, $a0
    j .L8001CBD4
     nop
.L8001CBCC:
    lui $at, %hi(heldButtons)
    sh $a1, %lo(heldButtons)($at)
.L8001CBD4:
    lui $a1, %hi(heldButtons)
    lhu $a1, %lo(heldButtons)($a1)
    lui $v1, %hi(menu_pad_before)
    lhu $v1, %lo(menu_pad_before)($v1)
    lui $at, %hi(menu_pad_repeated)
    sh $zero, %lo(menu_pad_repeated)($at)
    xor $v0, $a1, $v1
    and $v0, $v0, $a1
    lui $at, %hi(menu_pad_pressed)
    sh $v0, %lo(menu_pad_pressed)($at)
    beq $a1, $v1, .L8001CC14
     nop
    sh $zero, %gp_rel(menu_pad_wait)($gp)
    sh $zero, %gp_rel(menu_pad_repeating)($gp)
    j .L8001CC74
     nop
.L8001CC14:
    lh $v0, %gp_rel(menu_pad_repeating)($gp)
    nop
    beq $v0, $zero, .L8001CC48
     ori $v0, $zero, 0x3
    lh $v1, %gp_rel(menu_pad_wait)($gp)
    nop
    bne $v1, $v0, .L8001CC6C
     addu $a0, $v1, $zero
    lui $at, %hi(menu_pad_repeated)
    sh $a1, %lo(menu_pad_repeated)($at)
    sh $zero, %gp_rel(menu_pad_wait)($gp)
    j .L8001CC74
     nop
.L8001CC48:
    lh $v1, %gp_rel(menu_pad_wait)($gp)
    ori $v0, $zero, 0xF
    bne $v1, $v0, .L8001CC6C
     addu $a0, $v1, $zero
    ori $v0, $zero, 0x1
    sh $v0, %gp_rel(menu_pad_repeating)($gp)
    sh $zero, %gp_rel(menu_pad_wait)($gp)
    j .L8001CC74
     nop
.L8001CC6C:
    addiu $v0, $a0, 0x1
    sh $v0, %gp_rel(menu_pad_wait)($gp)
.L8001CC74:
    lui $a1, %hi(menu_pad2_held)
    lhu $a1, %lo(menu_pad2_held)($a1)
    lui $v1, %hi(menu_pad2_before)
    lhu $v1, %lo(menu_pad2_before)($v1)
    nop
    xor $v0, $a1, $v1
    and $v0, $v0, $a1
    lui $at, %hi(menu_pad2_pressed)
    sh $v0, %lo(menu_pad2_pressed)($at)
    beq $a1, $v1, .L8001CCB0
     nop
    sh $zero, %gp_rel(menu_pad2_repeating)($gp)
    sh $zero, %gp_rel(menu_pad2_wait)($gp)
    j .L8001CD18
     nop
.L8001CCB0:
    lh $v0, %gp_rel(menu_pad2_repeating)($gp)
    nop
    beq $v0, $zero, .L8001CCE4
     ori $v0, $zero, 0x3
    lh $v1, %gp_rel(menu_pad2_wait)($gp)
    nop
    bne $v1, $v0, .L8001CD08
     addu $a0, $v1, $zero
    lui $at, %hi(menu_pad2_repeated)
    sh $a1, %lo(menu_pad2_repeated)($at)
    sh $zero, %gp_rel(menu_pad2_wait)($gp)
    j .L8001CD18
     nop
.L8001CCE4:
    lh $v1, %gp_rel(menu_pad2_wait)($gp)
    ori $v0, $zero, 0xF
    bne $v1, $v0, .L8001CD08
     addu $a0, $v1, $zero
    ori $v0, $zero, 0x1
    sh $v0, %gp_rel(menu_pad2_repeating)($gp)
    sh $zero, %gp_rel(menu_pad2_wait)($gp)
    j .L8001CD10
     nop
.L8001CD08:
    addiu $v0, $a0, 0x1
    sh $v0, %gp_rel(menu_pad2_wait)($gp)
.L8001CD10:
    lui $at, %hi(menu_pad2_repeated)
    sh $zero, %lo(menu_pad2_repeated)($at)
.L8001CD18:
    lui $v0, %hi(menu_pad_repeated)
    lhu $v0, %lo(menu_pad_repeated)($v0)
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    lui $a0, %hi(heldButtons)
    lhu $a0, %lo(heldButtons)($a0)
    lui $a1, %hi(menu_pad2_held)
    lhu $a1, %lo(menu_pad2_held)($a1)
    or $v0, $v0, $v1
    lui $at, %hi(menu_pad_repeated)
    sh $v0, %lo(menu_pad_repeated)($at)
    lui $v0, %hi(menu_pad2_repeated)
    lhu $v0, %lo(menu_pad2_repeated)($v0)
    lui $v1, %hi(menu_pad2_pressed)
    lhu $v1, %lo(menu_pad2_pressed)($v1)
    lui $at, %hi(menu_pad_before)
    sh $a0, %lo(menu_pad_before)($at)
    lui $at, %hi(menu_pad2_before)
    sh $a1, %lo(menu_pad2_before)($at)
    or $v0, $v0, $v1
    lui $at, %hi(menu_pad2_repeated)
    sh $v0, %lo(menu_pad2_repeated)($at)
    lw $ra, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
