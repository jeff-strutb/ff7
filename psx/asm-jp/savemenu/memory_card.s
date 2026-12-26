# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine savemenu 801D346C ClearCardEvents
# WHAT IT DOES: Throws away what the card has told before.
# HOW: Asking for an event clears it.
# Entry: nothing. Exit: nothing.
.section .text.ClearCardEvents, "ax", @progbits
.globl ClearCardEvents
ClearCardEvents:
    lui $a0, %hi(card_events)
    lw $a0, %lo(card_events)($a0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal func_80042868
     nop
    lui $a0, %hi(D_8009967C)
    lw $a0, %lo(D_8009967C)($a0)
    jal func_80042868
     nop
    lui $a0, %hi(D_80099680)
    lw $a0, %lo(D_80099680)($a0)
    jal func_80042868
     nop
    lui $a0, %hi(D_80099684)
    lw $a0, %lo(D_80099684)($a0)
    jal func_80042868
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine savemenu 801D34C4 ClearCardDriverEvents
# WHAT IT DOES: Throws away what the card's driver has told before.
# HOW: Asking for an event clears it.
# Entry: nothing. Exit: nothing.
.section .text.ClearCardDriverEvents, "ax", @progbits
.globl ClearCardDriverEvents
ClearCardDriverEvents:
    lui $a0, %hi(D_80099688)
    lw $a0, %lo(D_80099688)($a0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal func_80042868
     nop
    lui $a0, %hi(D_8009968C)
    lw $a0, %lo(D_8009968C)($a0)
    jal func_80042868
     nop
    lui $a0, %hi(D_80099690)
    lw $a0, %lo(D_80099690)($a0)
    jal func_80042868
     nop
    lui $a0, %hi(D_80099694)
    lw $a0, %lo(D_80099694)($a0)
    jal func_80042868
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine savemenu 801D351C WaitForCard
# WHAT IT DOES: Waits until the card answers.
# HOW: It asks for the four events one after the other until one has come.
# Entry: nothing. Exit: CARD_DONE, CARD_FAILED, CARD_MISSING or CARD_NEW.
.section .text.WaitForCard, "ax", @progbits
.globl WaitForCard
WaitForCard:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(card_events)
    addiu $s1, $s1, %lo(card_events)
    sw $s0, 0x10($sp)
    ori $s0, $zero, 0x1
    sw $ra, 0x18($sp)
.L801D3538:
    lw $a0, 0x0($s1)
    jal func_80042868
     nop
    beq $v0, $s0, .L801D3588
     addu $v0, $zero, $zero
    lw $a0, 0x4($s1)
    jal func_80042868
     nop
    beq $v0, $s0, .L801D3588
     ori $v0, $zero, 0x1
    lw $a0, 0x8($s1)
    jal func_80042868
     nop
    beq $v0, $s0, .L801D3588
     ori $v0, $zero, 0x2
    lw $a0, 0xC($s1)
    jal func_80042868
     nop
    bne $v0, $s0, .L801D3538
     ori $v0, $zero, 0x3
.L801D3588:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine savemenu 801D35A0 WaitForCardDriver
# WHAT IT DOES: Waits until the card's driver answers.
# HOW: It asks for the four events one after the other until one has come.
# Entry: nothing. Exit: CARD_DONE, CARD_FAILED, CARD_MISSING or CARD_NEW.
.section .text.WaitForCardDriver, "ax", @progbits
.globl WaitForCardDriver
WaitForCardDriver:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(D_80099688)
    addiu $s1, $s1, %lo(D_80099688)
    sw $s0, 0x10($sp)
    ori $s0, $zero, 0x1
    sw $ra, 0x18($sp)
.L801D35BC:
    lw $a0, 0x0($s1)
    jal func_80042868
     nop
    beq $v0, $s0, .L801D360C
     addu $v0, $zero, $zero
    lw $a0, 0x4($s1)
    jal func_80042868
     nop
    beq $v0, $s0, .L801D360C
     ori $v0, $zero, 0x1
    lw $a0, 0x8($s1)
    jal func_80042868
     nop
    beq $v0, $s0, .L801D360C
     ori $v0, $zero, 0x2
    lw $a0, 0xC($s1)
    jal func_80042868
     nop
    bne $v0, $s0, .L801D35BC
     ori $v0, $zero, 0x3
.L801D360C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine savemenu 801D3624 CheckMemoryCard
# WHAT IT DOES: Finds out whether a card is in the slot and whether it is formatted.
# HOW: It asks for the card. A card that was known before needs nothing more. A new one is cleared, then
#      its first block is read; if that answers "new" the card is not formatted.
# Entry: the slot, 0 or 1. Exit: the slot's record in card_states. It has no result, though it is declared
#        with one.
.section .text.CheckMemoryCard, "ax", @progbits
.globl CheckMemoryCard
CheckMemoryCard:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sltu $v0, $zero, $s0
    sw $s1, 0x14($sp)
    sll $s1, $v0, 4
    sw $ra, 0x18($sp)
    jal _card_info
     addu $a0, $s1, $zero
    jal WaitForCard
     nop
    addu $v1, $v0, $zero
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D37E0
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D3678
     nop
    beq $v1, $zero, .L801D3694
     sll $v0, $s0, 1
    j .L801D37E8
     addu $v0, $v0, $s0
.L801D3678:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D36D0
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L801D3710
     sll $v0, $s0, 1
    j .L801D37E4
     nop
.L801D3694:
    addu $v1, $v0, $s0
    lui $at, %hi(card_states)
    addiu $at, $at, %lo(card_states)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L801D37FC
     nop
    ori $v0, $zero, 0x1
    lui $at, %hi(card_states)
    addiu $at, $at, %lo(card_states)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    j .L801D3728
     nop
.L801D36D0:
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    lui $at, %hi(card_states)
    addiu $at, $at, %lo(card_states)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $at, %hi(D_801E8F9D)
    addiu $at, $at, %lo(D_801E8F9D)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $at, %hi(D_801E8F9E)
    addiu $at, $at, %lo(D_801E8F9E)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    j .L801D37FC
     nop
.L801D3710:
    jal ClearCardDriverEvents
     nop
    jal _card_clear
     addu $a0, $s1, $zero
    jal WaitForCardDriver
     nop
.L801D3728:
    jal ClearCardEvents
     nop
    jal func_800487B0
     addu $a0, $s1, $zero
    jal WaitForCard
     nop
    addu $v1, $v0, $zero
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D37E0
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801D3768
     nop
    beq $v1, $zero, .L801D3784
     sll $v0, $s0, 1
    j .L801D37E8
     addu $v0, $v0, $s0
.L801D3768:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801D37A0
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L801D37C0
     sll $v0, $s0, 1
    j .L801D37E8
     addu $v0, $v0, $s0
.L801D3784:
    addu $v0, $v0, $s0
    lui $at, %hi(D_801E8F9E)
    addiu $at, $at, %lo(D_801E8F9E)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    j .L801D37FC
     nop
.L801D37A0:
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    lui $at, %hi(card_states)
    addiu $at, $at, %lo(card_states)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    j .L801D37FC
     nop
.L801D37C0:
    addu $v0, $v0, $s0
    ori $v1, $zero, 0x1
    lui $at, %hi(D_801E8F9E)
    addiu $at, $at, %lo(D_801E8F9E)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    j .L801D37FC
     nop
.L801D37E0:
    sll $v0, $s0, 1
.L801D37E4:
    addu $v0, $v0, $s0
.L801D37E8:
    ori $v1, $zero, 0x1
    lui $at, %hi(D_801E8F9D)
    addiu $at, $at, %lo(D_801E8F9D)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
.L801D37FC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine savemenu 801D3814 CheckMemoryCards
# WHAT IT DOES: Looks at both cards about once a second.
# HOW: Only in every 64th frame.
# Entry: the frame's number. Exit: nothing.
.section .text.CheckMemoryCards, "ax", @progbits
.globl CheckMemoryCards
CheckMemoryCards:
    addiu $sp, $sp, -0x18
    andi $a0, $a0, 0x3F
    bne $a0, $zero, .L801D3834
     sw $ra, 0x10($sp)
    jal CheckMemoryCard
     addu $a0, $zero, $zero
    jal CheckMemoryCard
     ori $a0, $zero, 0x1
.L801D3834:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine savemenu 801D3844 TryReadSavePreview
# WHAT IT DOES: Reads the preview of one file.
# HOW: Up to twenty tries.
# Entry: the slot and the file's number. Exit: 0 done, 1 it cannot be read.
.section .text.TryReadSavePreview, "ax", @progbits
.globl TryReadSavePreview
TryReadSavePreview:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $ra, 0x1C($sp)
.L801D3864:
    beq $s1, $zero, .L801D3870
     addu $a0, $s2, $zero
    ori $a0, $a0, 0x10
.L801D3870:
    jal ReadSavePreview
     nop
    bne $v0, $zero, .L801D3888
     nop
    j .L801D3898
     addu $v1, $zero, $zero
.L801D3888:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x14
    bne $v0, $zero, .L801D3864
     ori $v1, $zero, 0x1
.L801D3898:
    addu $v0, $v1, $zero
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
