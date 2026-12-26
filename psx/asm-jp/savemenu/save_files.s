# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine savemenu 801D19A8 ComputeSaveChecksum
# WHAT IT DOES: Works out the checksum of a saved game.
# HOW: A 16 bit CRC with the polynomial 0x1021, bit by bit. At the end all bits are turned over.
# Entry: the count of bytes and where they begin. Exit: the checksum.
.section .text.ComputeSaveChecksum, "ax", @progbits
.globl ComputeSaveChecksum
ComputeSaveChecksum:
    ori $v1, $zero, 0xFFFF
    andi $a0, $a0, 0xFFFF
    beq $a0, $zero, .L801D1A10
     addu $a3, $zero, $zero
.L801D19B8:
    andi $v0, $a3, 0xFFFF
    addu $v0, $a1, $v0
    lbu $v0, 0x0($v0)
    addu $a2, $zero, $zero
    sll $v0, $v0, 8
    xor $v1, $v1, $v0
    andi $v0, $v1, 0x8000
.L801D19D4:
    beq $v0, $zero, .L801D19E4
     sll $v0, $v1, 1
    j .L801D19E8
     xori $v1, $v0, 0x1021
.L801D19E4:
    sll $v1, $v1, 1
.L801D19E8:
    addiu $a2, $a2, 0x1
    andi $v0, $a2, 0xFFFF
    sltiu $v0, $v0, 0x8
    bne $v0, $zero, .L801D19D4
     andi $v0, $v1, 0x8000
    addiu $a3, $a3, 0x1
    andi $v0, $a3, 0xFFFF
    sltu $v0, $v0, $a0
    bne $v0, $zero, .L801D19B8
     nop
.L801D1A10:
    nor $v0, $zero, $v1
    jr $ra
     andi $v0, $v0, 0xFFFF

# @routine savemenu 801D1A1C PrepareMemoryCards
# WHAT IT DOES: Makes the memory cards ready.
# HOW: The first time it opens eight events, four of the card and four of its driver, and starts the
#      card's program of the console. Each time it forgets what it knew of the two cards.
# Entry: nothing. Exit: card_events the events, card_events_open set once they are open.
.section .text.PrepareMemoryCards, "ax", @progbits
.globl PrepareMemoryCards
PrepareMemoryCards:
    lui $v0, %hi(card_events_open)
    lw $v0, %lo(card_events_open)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801D1B9C
     sw $s0, 0x10($sp)
    jal EnterCriticalSection
     addu $s1, $zero, $zero
    lui $a0, 0xF400
    ori $a0, $a0, 0x1
    ori $a1, $zero, 0x4
    ori $a2, $zero, 0x2000
    jal OpenEvent
     addu $a3, $zero, $zero
    lui $a0, 0xF400
    ori $a0, $a0, 0x1
    ori $a1, $zero, 0x8000
    ori $a2, $zero, 0x2000
    addu $a3, $zero, $zero
    lui $s0, %hi(card_events)
    addiu $s0, $s0, %lo(card_events)
    jal OpenEvent
     sw $v0, 0x0($s0)
    lui $a0, 0xF400
    ori $a0, $a0, 0x1
    ori $a1, $zero, 0x100
    ori $a2, $zero, 0x2000
    lui $at, %hi(D_8009967C)
    sw $v0, %lo(D_8009967C)($at)
    jal OpenEvent
     addu $a3, $zero, $zero
    lui $a0, 0xF400
    ori $a0, $a0, 0x1
    ori $a1, $zero, 0x2000
    ori $a2, $zero, 0x2000
    lui $at, %hi(D_80099680)
    sw $v0, %lo(D_80099680)($at)
    jal OpenEvent
     addu $a3, $zero, $zero
    lui $a0, 0xF000
    ori $a0, $a0, 0x11
    ori $a1, $zero, 0x4
    ori $a2, $zero, 0x2000
    lui $at, %hi(D_80099684)
    sw $v0, %lo(D_80099684)($at)
    jal OpenEvent
     addu $a3, $zero, $zero
    lui $a0, 0xF000
    ori $a0, $a0, 0x11
    ori $a1, $zero, 0x8000
    ori $a2, $zero, 0x2000
    lui $at, %hi(D_80099688)
    sw $v0, %lo(D_80099688)($at)
    jal OpenEvent
     addu $a3, $zero, $zero
    lui $a0, 0xF000
    ori $a0, $a0, 0x11
    ori $a1, $zero, 0x100
    ori $a2, $zero, 0x2000
    lui $at, %hi(D_8009968C)
    sw $v0, %lo(D_8009968C)($at)
    jal OpenEvent
     addu $a3, $zero, $zero
    lui $a0, 0xF000
    ori $a0, $a0, 0x11
    ori $a1, $zero, 0x2000
    ori $a2, $zero, 0x2000
    lui $at, %hi(D_80099690)
    sw $v0, %lo(D_80099690)($at)
    jal OpenEvent
     addu $a3, $zero, $zero
    lui $at, %hi(D_80099694)
    sw $v0, %lo(D_80099694)($at)
    jal InitCARD
     ori $a0, $zero, 0x1
    jal StartCARD
     nop
    jal ChangeClearPAD
     addu $a0, $zero, $zero
    jal func_800427E8
     nop
    jal func_800487C0
     addu $a0, $zero, $zero
.L801D1B6C:
    lw $a0, 0x0($s0)
    addiu $s0, $s0, 0x4
    jal EnableEvent
     addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x8
    bne $v0, $zero, .L801D1B6C
     nop
    jal ExitCriticalSection
     nop
    ori $v0, $zero, 0x1
    lui $at, %hi(card_events_open)
    sw $v0, %lo(card_events_open)($at)
.L801D1B9C:
    addu $s1, $zero, $zero
    addu $v1, $zero, $zero
.L801D1BA4:
    lui $at, %hi(card_states)
    addiu $at, $at, %lo(card_states)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_801E8F9D)
    addiu $at, $at, %lo(D_801E8F9D)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_801E8F9E)
    addiu $at, $at, %lo(D_801E8F9E)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x2
    bne $v0, $zero, .L801D1BA4
     addiu $v1, $v1, 0x3
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine savemenu 801D1BFC CloseMemoryCards
# WHAT IT DOES: Nothing. It is called when the screen closes.
# HOW: It is empty. The events stay open for the next time.
# Entry: nothing. Exit: nothing.
.section .text.CloseMemoryCards, "ax", @progbits
.globl CloseMemoryCards
CloseMemoryCards:
    jr $ra
     nop

# @routine savemenu 801D1C04 TestCardEvent
# WHAT IT DOES: Asks if one of the card's events has come.
# HOW: It asks Sony's library. Nothing calls it.
# Entry: a number that is not used, and the event's. Exit: 1 if it has come.
.section .text.TestCardEvent, "ax", @progbits
.globl TestCardEvent
TestCardEvent:
    addiu $sp, $sp, -0x18
    sll $a1, $a1, 2
    sw $ra, 0x10($sp)
    lui $at, %hi(card_events)
    addiu $at, $at, %lo(card_events)
    addu $at, $at, $a1
    lw $a0, 0x0($at)
    jal func_80042868
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine savemenu 801D1C38 AreFileNamesEqual
# WHAT IT DOES: Tells whether two names of files are the same.
# HOW: It compares letter by letter until both have ended.
# Entry: the two names, ended with 0. Exit: 1 if they are the same, else 0.
.section .text.AreFileNamesEqual, "ax", @progbits
.globl AreFileNamesEqual
AreFileNamesEqual:
.L801D1C38:
    lbu $v1, 0x0($a1)
    addiu $a1, $a1, 0x1
    lbu $v0, 0x0($a0)
    nop
    bne $v0, $v1, .L801D1C78
     addiu $a0, $a0, 0x1
    lbu $v0, 0x0($a0)
    nop
    bne $v0, $zero, .L801D1C38
     nop
    lbu $v0, 0x0($a1)
    nop
    bne $v0, $zero, .L801D1C38
     ori $v0, $zero, 0x1
    j .L801D1C7C
     nop
.L801D1C78:
    addu $v0, $zero, $zero
.L801D1C7C:
    jr $ra
     nop

# @routine savemenu 801D1C84 FindSaveFiles
# WHAT IT DOES: Finds which of the fifteen files lie on a card.
# HOW: It asks for the first file up to a hundred times. Then it goes through all files of the card and
#      compares each name with the fifteen. The Japanese release also knows the fifteen names of the
#      first one.
# Entry: the slot, 0 or 1. Exit: one bit for each file that is there; in the Japanese release two, as
#        used_save_files has them.
.section .text.FindSaveFiles, "ax", @progbits
.globl FindSaveFiles
FindSaveFiles:
    addiu $sp, $sp, -0x58
    sw $s0, 0x38($sp)
    addu $s0, $a0, $zero
    sw $s5, 0x4C($sp)
    addu $s5, $zero, $zero
    sw $s2, 0x40($sp)
    addu $s2, $zero, $zero
    sw $ra, 0x54($sp)
    sw $s6, 0x50($sp)
    sw $s4, 0x48($sp)
    sw $s3, 0x44($sp)
    sw $s1, 0x3C($sp)
.L801D1CB4:
    lui $a0, %hi(D_801D02B0)
    addiu $a0, $a0, %lo(D_801D02B0)
    beq $s0, $zero, .L801D1CCC
     nop
    lui $a0, %hi(D_801D02A8)
    addiu $a0, $a0, %lo(D_801D02A8)
.L801D1CCC:
    jal func_800429A8
     addiu $a1, $sp, 0x10
    addu $s1, $v0, $zero
    bne $s1, $zero, .L801D1CF4
     addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x64
    bne $v0, $zero, .L801D1CB4
     nop
    j .L801D1D78
     addu $s5, $zero, $zero
.L801D1CF4:
    lui $s6, %hi(first_release_file_names)
    addiu $s6, $s6, %lo(first_release_file_names)
    addu $s2, $zero, $zero
.L801D1D00:
    addu $s3, $zero, $zero
    addu $s4, $s6, $zero
.L801D1D08:
    addu $a0, $s1, $zero
    lw $a1, 0x0($s4)
    jal AreFileNamesEqual
     sll $s0, $s2, 2
    bne $v0, $zero, .L801D1D40
     ori $v0, $zero, 0x1
    lui $at, %hi(save_file_names)
    addiu $at, $at, %lo(save_file_names)
    addu $at, $at, $s0
    lw $a1, 0x0($at)
    jal AreFileNamesEqual
     addu $a0, $s1, $zero
    beq $v0, $zero, .L801D1D48
     ori $v0, $zero, 0x2
.L801D1D40:
    sllv $v0, $v0, $s3
    or $s5, $s5, $v0
.L801D1D48:
    addiu $s3, $s3, 0x2
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0xF
    bne $v0, $zero, .L801D1D08
     addiu $s4, $s4, 0x4
    jal func_800429B8
     addu $a0, $s1, $zero
    addu $s1, $v0, $zero
    bne $s1, $zero, .L801D1D00
     addu $s2, $zero, $zero
    j .L801D1D7C
     addu $v0, $s5, $zero
.L801D1D78:
    addu $v0, $s5, $zero
.L801D1D7C:
    lw $ra, 0x54($sp)
    lw $s6, 0x50($sp)
    lw $s5, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine savemenu 801D1DA8 GetSavePreview
# WHAT IT DOES: Gives the preview of one file of the list.
# HOW: The previews lie one after the other.
# Entry: the file's number, 0 to 14. Exit: where its preview is.
.section .text.GetSavePreview, "ax", @progbits
.globl GetSavePreview
GetSavePreview:
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(save_previews)
    addiu $v1, $v1, %lo(save_previews)
    jr $ra
     addu $v0, $v0, $v1

# @routine savemenu 801D1DCC ReadSavePreview
# WHAT IT DOES: Reads the preview of one file.
# HOW: It reads the beginning of the file, with up to thirty tries. A read that stops early makes the
#      next one shorter; the next one still begins at the same place of the buffer. In the Japanese
#      release used_save_files tells which of the two names the file has.
# Entry: the file's number, with FILE_IN_SLOT_2 for the second card.
# Exit: 0 done, 1 the file cannot be opened, 2 it cannot be read.
.section .text.ReadSavePreview, "ax", @progbits
.globl ReadSavePreview
ReadSavePreview:
    addiu $sp, $sp, -0x70
    sw $s2, 0x60($sp)
    addu $s2, $a0, $zero
    ori $v0, $zero, 0x280
    andi $a1, $s2, 0xF
    lui $at, %hi(save_bytes_left)
    sw $v0, %lo(save_bytes_left)($at)
    lui $v0, %hi(used_save_files)
    lw $v0, %lo(used_save_files)($v0)
    sll $v1, $a1, 1
    sw $ra, 0x68($sp)
    sw $s3, 0x64($sp)
    sw $s1, 0x5C($sp)
    srlv $v0, $v0, $v1
    andi $v1, $v0, 0x3
    andi $v0, $s2, 0x10
    beq $v0, $zero, .L801D1E64
     sw $s0, 0x58($sp)
    andi $v1, $v1, 0xFF
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801D1E44
     sll $v0, $a1, 2
    lui $at, %hi(first_release_file_names)
    addiu $at, $at, %lo(first_release_file_names)
    addu $at, $at, $v0
    lw $a2, 0x0($at)
    lui $a1, %hi(D_801D02B8)
    addiu $a1, $a1, %lo(D_801D02B8)
    j .L801D1EAC
     addiu $a0, $sp, 0x38
.L801D1E44:
    lui $at, %hi(save_file_names)
    addiu $at, $at, %lo(save_file_names)
    addu $at, $at, $v0
    lw $a2, 0x0($at)
    lui $a1, %hi(D_801D02B8)
    addiu $a1, $a1, %lo(D_801D02B8)
    j .L801D1EAC
     addiu $a0, $sp, 0x38
.L801D1E64:
    andi $v1, $v1, 0xFF
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801D1E90
     addiu $a0, $sp, 0x38
    sll $v0, $a1, 2
    lui $at, %hi(first_release_file_names)
    addiu $at, $at, %lo(first_release_file_names)
    addu $at, $at, $v0
    lw $a2, 0x0($at)
    j .L801D1EA4
     nop
.L801D1E90:
    sll $v0, $a1, 2
    lui $at, %hi(save_file_names)
    addiu $at, $at, %lo(save_file_names)
    addu $at, $at, $v0
    lw $a2, 0x0($at)
.L801D1EA4:
    lui $a1, %hi(D_801D02C0)
    addiu $a1, $a1, %lo(D_801D02C0)
.L801D1EAC:
    jal sprintf
     nop
    addiu $a0, $sp, 0x38
    jal func_80042958
     ori $a1, $zero, 0x1
    addu $s1, $v0, $zero
    addiu $v0, $zero, -0x1
    bne $s1, $v0, .L801D1ED8
     ori $s0, $zero, 0x1E
    j .L801D2010
     ori $v0, $zero, 0x1
.L801D1ED8:
    addiu $s3, $zero, -0x1
.L801D1EDC:
    lui $a2, %hi(save_bytes_left)
    lw $a2, %lo(save_bytes_left)($a2)
    lui $a1, %hi(save_buffer)
    addiu $a1, $a1, %lo(save_buffer)
    jal func_80042968
     addu $a0, $s1, $zero
    lui $v1, %hi(save_bytes_left)
    lw $v1, %lo(save_bytes_left)($v1)
    nop
    beq $v0, $v1, .L801D1F34
     nop
    beq $v0, $s3, .L801D1F1C
     addiu $s0, $s0, -0x1
    subu $v0, $v1, $v0
    lui $at, %hi(save_bytes_left)
    sw $v0, %lo(save_bytes_left)($at)
.L801D1F1C:
    bne $s0, $zero, .L801D1EDC
     nop
    jal func_80042988
     addu $a0, $s1, $zero
    j .L801D2010
     ori $v0, $zero, 0x2
.L801D1F34:
    jal func_80042988
     addu $a0, $s1, $zero
    andi $v1, $s2, 0xF
    lui $a0, %hi(save_previews)
    addiu $a0, $a0, %lo(save_previews)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a3, $v0, $a0
    lui $a2, %hi(D_801E719C)
    addiu $a2, $a2, %lo(D_801E719C)
    or $v0, $a3, $a2
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L801D1FCC
     addiu $t0, $a2, 0x50
.L801D1F78:
    lwl $v0, 0x3($a2)
    lwr $v0, 0x0($a2)
    lwl $v1, 0x7($a2)
    lwr $v1, 0x4($a2)
    lwl $a0, 0xB($a2)
    lwr $a0, 0x8($a2)
    lwl $a1, 0xF($a2)
    lwr $a1, 0xC($a2)
    swl $v0, 0x3($a3)
    swr $v0, 0x0($a3)
    swl $v1, 0x7($a3)
    swr $v1, 0x4($a3)
    swl $a0, 0xB($a3)
    swr $a0, 0x8($a3)
    swl $a1, 0xF($a3)
    swr $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L801D1F78
     addiu $a3, $a3, 0x10
    j .L801D1FF8
     nop
.L801D1FCC:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L801D1FCC
     addiu $a3, $a3, 0x10
.L801D1FF8:
    lwl $v0, 0x3($a2)
    lwr $v0, 0x0($a2)
    nop
    swl $v0, 0x3($a3)
    swr $v0, 0x0($a3)
    addu $v0, $zero, $zero
.L801D2010:
    lw $ra, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine savemenu 801D2030 ReadSaveFile
# WHAT IT DOES: Loads a saved game.
# HOW: It reads the whole file and copies the game out of it. The windows take the colours of that game.
#      The tries are counted up from thirty instead of down, so it goes on until the read succeeds. The
#      Japanese release also loads the files of the first one, as ReadSavePreview does.
# Entry: the file's number, with FILE_IN_SLOT_2 for the second card.
# Exit: 0 done, 1 the file cannot be opened, 2 it cannot be read.
.section .text.ReadSaveFile, "ax", @progbits
.globl ReadSaveFile
ReadSaveFile:
    addiu $sp, $sp, -0x68
    ori $v0, $zero, 0x2000
    andi $a1, $a0, 0xF
    sll $v1, $a1, 1
    lui $at, %hi(save_bytes_left)
    sw $v0, %lo(save_bytes_left)($at)
    lui $v0, %hi(used_save_files)
    lw $v0, %lo(used_save_files)($v0)
    andi $a0, $a0, 0x10
    sw $ra, 0x64($sp)
    sw $s2, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    srlv $v0, $v0, $v1
    beq $a0, $zero, .L801D20C0
     andi $v0, $v0, 0x3
    andi $v1, $v0, 0xFF
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801D20A0
     sll $v0, $a1, 2
    lui $at, %hi(first_release_file_names)
    addiu $at, $at, %lo(first_release_file_names)
    addu $at, $at, $v0
    lw $a2, 0x0($at)
    lui $a1, %hi(D_801D02B8)
    addiu $a1, $a1, %lo(D_801D02B8)
    j .L801D2108
     addiu $a0, $sp, 0x38
.L801D20A0:
    lui $at, %hi(save_file_names)
    addiu $at, $at, %lo(save_file_names)
    addu $at, $at, $v0
    lw $a2, 0x0($at)
    lui $a1, %hi(D_801D02B8)
    addiu $a1, $a1, %lo(D_801D02B8)
    j .L801D2108
     addiu $a0, $sp, 0x38
.L801D20C0:
    andi $v1, $v0, 0xFF
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801D20EC
     addiu $a0, $sp, 0x38
    sll $v0, $a1, 2
    lui $at, %hi(first_release_file_names)
    addiu $at, $at, %lo(first_release_file_names)
    addu $at, $at, $v0
    lw $a2, 0x0($at)
    j .L801D2100
     nop
.L801D20EC:
    sll $v0, $a1, 2
    lui $at, %hi(save_file_names)
    addiu $at, $at, %lo(save_file_names)
    addu $at, $at, $v0
    lw $a2, 0x0($at)
.L801D2100:
    lui $a1, %hi(D_801D02C0)
    addiu $a1, $a1, %lo(D_801D02C0)
.L801D2108:
    jal sprintf
     nop
    addiu $a0, $sp, 0x38
    jal func_80042958
     ori $a1, $zero, 0x1
    addu $s0, $v0, $zero
    addiu $v0, $zero, -0x1
    bne $s0, $v0, .L801D2134
     ori $s1, $zero, 0x1E
    j .L801D2284
     ori $v0, $zero, 0x1
.L801D2134:
    addiu $s2, $zero, -0x1
.L801D2138:
    lui $a2, %hi(save_bytes_left)
    lw $a2, %lo(save_bytes_left)($a2)
    lui $a1, %hi(save_buffer)
    addiu $a1, $a1, %lo(save_buffer)
    jal func_80042968
     addu $a0, $s0, $zero
    lui $a0, %hi(save_bytes_left)
    lw $a0, %lo(save_bytes_left)($a0)
    addu $v1, $v0, $zero
    beq $v1, $a0, .L801D2190
     nop
    beq $v1, $s2, .L801D2178
     addiu $s1, $s1, 0x1
    subu $v0, $a0, $v1
    lui $at, %hi(save_bytes_left)
    sw $v0, %lo(save_bytes_left)($at)
.L801D2178:
    bne $s1, $zero, .L801D2138
     nop
    jal func_80042988
     addu $a0, $s0, $zero
    j .L801D2284
     ori $v0, $zero, 0x2
.L801D2190:
    jal func_80042988
     addu $a0, $s0, $zero
    lui $a3, %hi(savedGame)
    addiu $a3, $a3, %lo(savedGame)
    lui $a2, %hi(D_801E719C)
    addiu $a2, $a2, %lo(D_801E719C)
    or $v0, $a2, $a3
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L801D220C
     addiu $t0, $a2, 0x10F0
.L801D21B8:
    lwl $v0, 0x3($a2)
    lwr $v0, 0x0($a2)
    lwl $v1, 0x7($a2)
    lwr $v1, 0x4($a2)
    lwl $a0, 0xB($a2)
    lwr $a0, 0x8($a2)
    lwl $a1, 0xF($a2)
    lwr $a1, 0xC($a2)
    swl $v0, 0x3($a3)
    swr $v0, 0x0($a3)
    swl $v1, 0x7($a3)
    swr $v1, 0x4($a3)
    swl $a0, 0xB($a3)
    swr $a0, 0x8($a3)
    swl $a1, 0xF($a3)
    swr $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L801D21B8
     addiu $a3, $a3, 0x10
    j .L801D2238
     nop
.L801D220C:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L801D220C
     addiu $a3, $a3, 0x10
.L801D2238:
    lwl $v0, 0x3($a2)
    lwr $v0, 0x0($a2)
    nop
    swl $v0, 0x3($a3)
    swr $v0, 0x0($a3)
    addu $v1, $zero, $zero
.L801D2250:
    lui $at, %hi(D_8009BD7C)
    addiu $at, $at, %lo(D_8009BD7C)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(window_colours)
    addiu $at, $at, %lo(window_colours)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xC
    bne $v0, $zero, .L801D2250
     addu $v0, $zero, $zero
.L801D2284:
    lw $ra, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine savemenu 801D22A0 IsRareShiftJisByte
# WHAT IT DOES: Tells whether a byte begins one of the rarer letters of Shift-JIS.
# HOW: It looks for 0x99 to 0x9F and 0xE1 to 0xFC. Nothing calls it.
# Entry: the byte. Exit: 1 if it does, else 0.
.section .text.IsRareShiftJisByte, "ax", @progbits
.globl IsRareShiftJisByte
IsRareShiftJisByte:
    addiu $v0, $a0, 0x67
    andi $v0, $v0, 0xFF
    sltiu $v0, $v0, 0x7
    bne $v0, $zero, .L801D22CC
     ori $v0, $zero, 0x1
    addiu $v0, $a0, 0x1F
    andi $v0, $v0, 0xFF
    sltiu $v0, $v0, 0x1C
    bne $v0, $zero, .L801D22CC
     ori $v0, $zero, 0x1
    addu $v0, $zero, $zero
.L801D22CC:
    jr $ra
     nop

# @routine savemenu 801D22D4 IsShiftJisLeadByte
# WHAT IT DOES: Tells whether a byte begins a letter of two bytes in Shift-JIS.
# HOW: It looks for 0x81 to 0x9F and 0xE0 to 0xFC. Nothing calls it.
# Entry: the byte. Exit: 1 if it does, else 0.
.section .text.IsShiftJisLeadByte, "ax", @progbits
.globl IsShiftJisLeadByte
IsShiftJisLeadByte:
    addiu $v0, $a0, 0x7F
    andi $v0, $v0, 0xFF
    sltiu $v0, $v0, 0x1F
    bne $v0, $zero, .L801D2300
     ori $v0, $zero, 0x1
    addiu $v0, $a0, 0x20
    andi $v0, $v0, 0xFF
    sltiu $v0, $v0, 0x1D
    bne $v0, $zero, .L801D2300
     ori $v0, $zero, 0x1
    addu $v0, $zero, $zero
.L801D2300:
    jr $ra
     nop

# @routine savemenu 801D2308 CopySaveTitle
# WHAT IT DOES: Copies the title of a file.
# HOW: All 64 bytes, one by one. The Japanese release copies letter by letter, one or two bytes each, and
#      ends after the closing 0.
# Entry: where it goes and the title. Exit: nothing.
.section .text.CopySaveTitle, "ax", @progbits
.globl CopySaveTitle
CopySaveTitle:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    sw $ra, 0x18($sp)
.L801D2320:
    lbu $a0, 0x0($s0)
    jal IsShiftJisLeadByte
     nop
    beq $v0, $zero, .L801D234C
     nop
    lbu $v0, 0x0($s0)
    addiu $s0, $s0, 0x1
    sb $v0, 0x0($s1)
    lbu $v0, 0x0($s0)
    j .L801D2350
     addiu $s1, $s1, 0x1
.L801D234C:
    lbu $v0, 0x0($s0)
.L801D2350:
    nop
    sb $v0, 0x0($s1)
    lbu $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L801D2370
     addiu $s1, $s1, 0x1
    j .L801D2320
     addiu $s0, $s0, 0x1
.L801D2370:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine savemenu 801D2388 SetSavedTextLimit
# WHAT IT DOES: Sets how many letters the next names may have.
# HOW: CopySavedText looks at the number.
# Entry: the count. Exit: save_text_length.
.section .text.SetSavedTextLimit, "ax", @progbits
.globl SetSavedTextLimit
SetSavedTextLimit:
    lui $at, %hi(save_text_length)
    sw $a0, %lo(save_text_length)($at)
    jr $ra
     nop

# @routine savemenu 801D2398 CopySavedText
# WHAT IT DOES: Copies a name.
# HOW: It ends after the closing 255 or after as many letters as SetSavedTextLimit has set.
# Entry: where it goes and the name. Exit: nothing.
.section .text.CopySavedText, "ax", @progbits
.globl CopySavedText
CopySavedText:
    addiu $sp, $sp, -0x8
    lui $v0, %hi(save_text_length)
    lw $v0, %lo(save_text_length)($v0)
    nop
    blez $v0, .L801D23E8
     addu $v1, $zero, $zero
    ori $a2, $zero, 0xFF
.L801D23B4:
    lbu $v0, 0x0($a1)
    nop
    sb $v0, 0x0($a0)
    lbu $v0, 0x0($a1)
    nop
    beq $v0, $a2, .L801D23E8
     addiu $a0, $a0, 0x1
    lui $v0, %hi(save_text_length)
    lw $v0, %lo(save_text_length)($v0)
    addiu $v1, $v1, 0x1
    slt $v0, $v1, $v0
    bne $v0, $zero, .L801D23B4
     addiu $a1, $a1, 0x1
.L801D23E8:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine savemenu 801D23F4 FillSavePreview
# WHAT IT DOES: Writes the preview at the head of the saved game.
# HOW: Name, level, HP and MP are those of the first member of the party that is there. The rest is the
#      party, the colours of the windows, the gil, the time and the name of the place.
# Entry: nothing. Exit: the first 0x54 bytes of savedGame.
.section .text.FillSavePreview, "ax", @progbits
.globl FillSavePreview
FillSavePreview:
    addiu $sp, $sp, -0x20
    addu $v1, $zero, $zero
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
.L801D2408:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009BD39)
    addiu $at, $at, %lo(D_8009BD39)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L801D2408
     nop
    jal SetSavedTextLimit
     ori $a0, $zero, 0x10
    addu $v1, $zero, $zero
    lui $a0, %hi(D_8009BD3C)
    addiu $a0, $a0, %lo(D_8009BD3C)
    addu $s1, $zero, $zero
.L801D2454:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L801D2518
     sll $s0, $a1, 5
    addu $s0, $s0, $a1
    sll $s0, $s0, 2
    addiu $a1, $a0, 0x5C
    jal CopySavedText
     addu $a1, $s0, $a1
    lui $at, %hi(D_8009BD89)
    addiu $at, $at, %lo(D_8009BD89)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009BD38)
    sb $v0, %lo(D_8009BD38)($at)
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009BD4C)
    sh $v0, %lo(D_8009BD4C)($at)
    lui $at, %hi(D_8009CEAE)
    addiu $at, $at, %lo(D_8009CEAE)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009BD4E)
    sh $v0, %lo(D_8009BD4E)($at)
    lui $at, %hi(D_8009CEB0)
    addiu $at, $at, %lo(D_8009CEB0)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009BD50)
    sh $v0, %lo(D_8009BD50)($at)
    lui $at, %hi(D_8009CEB2)
    addiu $at, $at, %lo(D_8009CEB2)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009BD52)
    sh $v0, %lo(D_8009BD52)($at)
    j .L801D252C
     addu $v1, $zero, $zero
.L801D2518:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L801D2454
     addiu $s1, $s1, 0x440
    addu $v1, $zero, $zero
.L801D252C:
    lui $at, %hi(window_colours)
    addiu $at, $at, %lo(window_colours)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009BD7C)
    addiu $at, $at, %lo(D_8009BD7C)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xC
    bne $v0, $zero, .L801D252C
     nop
    lui $v0, %hi(party_gil)
    lw $v0, %lo(party_gil)($v0)
    lui $v1, %hi(play_seconds)
    lw $v1, %lo(play_seconds)($v1)
    lui $s0, %hi(D_8009BD54)
    addiu $s0, $s0, %lo(D_8009BD54)
    sw $v0, 0x0($s0)
    lui $at, %hi(D_8009BD58)
    sw $v1, %lo(D_8009BD58)($at)
    jal SetSavedTextLimit
     ori $a0, $zero, 0x18
    addiu $a0, $s0, 0x8
    jal CopySavedText
     addiu $a1, $s0, 0xEEC
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine savemenu 801D25B0 WriteSaveFile
# WHAT IT DOES: Writes the saved game to a file of a memory card.
# HOW: It makes the file's head: the title with the hours and minutes played, and the file's picture.
#      Behind it goes the game with its checksum. The old file is erased, a new one is made, and the
#      whole block is written with up to thirty tries.
# Entry: the file's path and its title. The Japanese release is also given the path that the file has in the
#        first release, and does not use it. Exit: 0 done, 1 no file can be made, 2 it cannot be opened, 3 it
#        cannot be written.
.section .text.WriteSaveFile, "ax", @progbits
.globl WriteSaveFile
WriteSaveFile:
    addiu $sp, $sp, -0x228
    sw $s3, 0x21C($sp)
    addu $s3, $a1, $zero
    sw $s0, 0x210($sp)
    addu $s0, $a2, $zero
    sw $ra, 0x220($sp)
    sw $s2, 0x218($sp)
    jal FillSavePreview
     sw $s1, 0x214($sp)
    lui $s1, %hi(save_header)
    addiu $s1, $s1, %lo(save_header)
    addiu $a0, $s1, 0x4
    ori $v0, $zero, 0x2000
    lui $at, %hi(save_bytes_left)
    sw $v0, %lo(save_bytes_left)($at)
    ori $v0, $zero, 0x53
    sb $v0, 0x0($s1)
    ori $v0, $zero, 0x43
    lui $at, %hi(D_801E6D9D)
    sb $v0, %lo(D_801E6D9D)($at)
    ori $v0, $zero, 0x11
    lui $at, %hi(D_801E6D9E)
    sb $v0, %lo(D_801E6D9E)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_801E6D9F)
    sb $v0, %lo(D_801E6D9F)($at)
    jal CopySaveTitle
     addu $a1, $s0, $zero
    lui $s0, %hi(D_8009BD58)
    addiu $s0, $s0, %lo(D_8009BD58)
    lw $a0, 0x0($s0)
    jal GetHours
     addiu $s1, $s1, 0x80
    andi $v0, $v0, 0xFF
    lui $s2, 0xCCCC
    ori $s2, $s2, 0xCCCD
    multu $v0, $s2
    lw $a0, 0x0($s0)
    mfhi $t2
    srl $a1, $t2, 3
    andi $v1, $a1, 0xFF
    sll $v1, $v1, 1
    addiu $a2, $v1, 0x66
    andi $a2, $a2, 0xFF
    lui $at, %hi(shift_jis_letters)
    addiu $at, $at, %lo(shift_jis_letters)
    addu $at, $at, $a2
    lbu $v1, 0x0($at)
    nop
    lui $at, %hi(D_801E6DB6)
    sb $v1, %lo(D_801E6DB6)($at)
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    andi $v0, $v0, 0xFF
    sll $v0, $v0, 1
    lui $at, %hi(D_801DF09D)
    addiu $at, $at, %lo(D_801DF09D)
    addu $at, $at, $a2
    lbu $v1, 0x0($at)
    addiu $a2, $v0, 0x66
    lui $at, %hi(D_801E6DB7)
    sb $v1, %lo(D_801E6DB7)($at)
    andi $v1, $a2, 0xFF
    lui $at, %hi(shift_jis_letters)
    addiu $at, $at, %lo(shift_jis_letters)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(D_801E6DB8)
    sb $v0, %lo(D_801E6DB8)($at)
    lui $at, %hi(D_801DF09D)
    addiu $at, $at, %lo(D_801DF09D)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(D_801E6DB9)
    sb $v0, %lo(D_801E6DB9)($at)
    jal GetMinutes
     nop
    andi $v0, $v0, 0xFF
    multu $v0, $s2
    lui $t0, %hi(save_icons)
    addiu $t0, $t0, %lo(save_icons)
    lui $a0, %hi(save_file_number)
    lw $a0, %lo(save_file_number)($a0)
    mfhi $t2
    srl $a1, $t2, 3
    andi $v1, $a1, 0xFF
    sll $v1, $v1, 1
    addiu $a2, $v1, 0x66
    andi $a3, $a2, 0xFF
    addiu $a2, $t0, 0x2C
    sll $v1, $a0, 7
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    addu $t1, $v1, $a2
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    andi $v0, $v0, 0xFF
    lui $at, %hi(shift_jis_letters)
    addiu $at, $at, %lo(shift_jis_letters)
    addu $at, $at, $a3
    lbu $a0, 0x0($at)
    sll $v0, $v0, 1
    lui $at, %hi(D_801E6DBC)
    sb $a0, %lo(D_801E6DBC)($at)
    lui $at, %hi(D_801DF09D)
    addiu $at, $at, %lo(D_801DF09D)
    addu $at, $at, $a3
    lbu $v1, 0x0($at)
    addiu $a2, $v0, 0x66
    lui $at, %hi(D_801E6DBD)
    sb $v1, %lo(D_801E6DBD)($at)
    andi $v1, $a2, 0xFF
    lui $at, %hi(shift_jis_letters)
    addiu $at, $at, %lo(shift_jis_letters)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    or $a0, $t1, $s1
    lui $at, %hi(D_801E6DBE)
    sb $v0, %lo(D_801E6DBE)($at)
    lui $at, %hi(D_801DF09D)
    addiu $at, $at, %lo(D_801DF09D)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $v1, %hi(save_file_number)
    lw $v1, %lo(save_file_number)($v1)
    andi $a0, $a0, 0x3
    lui $at, %hi(D_801E6DBF)
    sb $v0, %lo(D_801E6DBF)($at)
    sll $v0, $v1, 7
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v0, $v0, $t0
    lui $a3, %hi(D_801E6DFC)
    addiu $a3, $a3, %lo(D_801E6DFC)
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a1, 0x7($v0)
    lwr $a1, 0x4($v0)
    lwl $a2, 0xB($v0)
    lwr $a2, 0x8($v0)
    swl $v1, 0x3($a3)
    swr $v1, 0x0($a3)
    swl $a1, 0x7($a3)
    swr $a1, 0x4($a3)
    swl $a2, 0xB($a3)
    swr $a2, 0x8($a3)
    lwl $v1, 0xF($v0)
    lwr $v1, 0xC($v0)
    lwl $a1, 0x13($v0)
    lwr $a1, 0x10($v0)
    lwl $a2, 0x17($v0)
    lwr $a2, 0x14($v0)
    swl $v1, 0xF($a3)
    swr $v1, 0xC($a3)
    swl $a1, 0x13($a3)
    swr $a1, 0x10($a3)
    swl $a2, 0x17($a3)
    swr $a2, 0x14($a3)
    lwl $v1, 0x1B($v0)
    lwr $v1, 0x18($v0)
    lwl $a1, 0x1F($v0)
    lwr $a1, 0x1C($v0)
    swl $v1, 0x1B($a3)
    swr $v1, 0x18($a3)
    swl $a1, 0x1F($a3)
    swr $a1, 0x1C($a3)
    beq $a0, $zero, .L801D28CC
     addiu $a2, $t1, 0x80
.L801D2878:
    lwl $v0, 0x3($t1)
    lwr $v0, 0x0($t1)
    lwl $v1, 0x7($t1)
    lwr $v1, 0x4($t1)
    lwl $a0, 0xB($t1)
    lwr $a0, 0x8($t1)
    lwl $a1, 0xF($t1)
    lwr $a1, 0xC($t1)
    swl $v0, 0x3($s1)
    swr $v0, 0x0($s1)
    swl $v1, 0x7($s1)
    swr $v1, 0x4($s1)
    swl $a0, 0xB($s1)
    swr $a0, 0x8($s1)
    swl $a1, 0xF($s1)
    swr $a1, 0xC($s1)
    addiu $t1, $t1, 0x10
    bne $t1, $a2, .L801D2878
     addiu $s1, $s1, 0x10
    j .L801D28F8
     nop
.L801D28CC:
    lw $v0, 0x0($t1)
    lw $v1, 0x4($t1)
    lw $a0, 0x8($t1)
    lw $a1, 0xC($t1)
    sw $v0, 0x0($s1)
    sw $v1, 0x4($s1)
    sw $a0, 0x8($s1)
    sw $a1, 0xC($s1)
    addiu $t1, $t1, 0x10
    bne $t1, $a2, .L801D28CC
     addiu $s1, $s1, 0x10
.L801D28F8:
    lui $a3, %hi(save_buffer)
    addiu $a3, $a3, %lo(save_buffer)
    lui $a2, %hi(save_header)
    addiu $a2, $a2, %lo(save_header)
    or $v0, $a2, $a3
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L801D296C
     addiu $t0, $a2, 0x200
.L801D2918:
    lwl $v0, 0x3($a2)
    lwr $v0, 0x0($a2)
    lwl $v1, 0x7($a2)
    lwr $v1, 0x4($a2)
    lwl $a0, 0xB($a2)
    lwr $a0, 0x8($a2)
    lwl $a1, 0xF($a2)
    lwr $a1, 0xC($a2)
    swl $v0, 0x3($a3)
    swr $v0, 0x0($a3)
    swl $v1, 0x7($a3)
    swr $v1, 0x4($a3)
    swl $a0, 0xB($a3)
    swr $a0, 0x8($a3)
    swl $a1, 0xF($a3)
    swr $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L801D2918
     addiu $a3, $a3, 0x10
    j .L801D299C
     ori $a0, $zero, 0x10F0
.L801D296C:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L801D296C
     addiu $a3, $a3, 0x10
    ori $a0, $zero, 0x10F0
.L801D299C:
    lui $s0, %hi(D_8009BD38)
    addiu $s0, $s0, %lo(D_8009BD38)
    addu $a1, $s0, $zero
    ori $v0, $zero, 0x1
    lui $at, %hi(isBattlePaused)
    sb $v0, %lo(isBattlePaused)($at)
    jal ComputeSaveChecksum
     nop
    lui $a3, %hi(D_801E719C)
    addiu $a3, $a3, %lo(D_801E719C)
    addiu $a2, $s0, -0x4
    or $v1, $a2, $a3
    andi $v1, $v1, 0x3
    andi $v0, $v0, 0xFFFF
    beq $v1, $zero, .L801D2A4C
     sw $v0, -0x4($s0)
    addiu $t0, $s0, 0x10EC
.L801D29E0:
    lwl $v0, 0x3($a2)
    lwr $v0, 0x0($a2)
    lwl $v1, 0x7($a2)
    lwr $v1, 0x4($a2)
    lwl $a0, 0xB($a2)
    lwr $a0, 0x8($a2)
    lwl $a1, 0xF($a2)
    lwr $a1, 0xC($a2)
    swl $v0, 0x3($a3)
    swr $v0, 0x0($a3)
    swl $v1, 0x7($a3)
    swr $v1, 0x4($a3)
    swl $a0, 0xB($a3)
    swr $a0, 0x8($a3)
    swl $a1, 0xF($a3)
    swr $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L801D29E0
     addiu $a3, $a3, 0x10
    j .L801D2A7C
     nop
.L801D2A34:
    jal func_800429C8
     addu $a0, $s3, $zero
    jal func_80042988
     addu $a0, $s0, $zero
    j .L801D2AC8
     ori $s1, $zero, 0x1E
.L801D2A4C:
    addiu $t0, $s0, 0x10EC
.L801D2A50:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L801D2A50
     addiu $a3, $a3, 0x10
.L801D2A7C:
    lwl $v0, 0x3($a2)
    lwr $v0, 0x0($a2)
    nop
    swl $v0, 0x3($a3)
    swr $v0, 0x0($a3)
    lui $at, %hi(isBattlePaused)
    sb $zero, %lo(isBattlePaused)($at)
    addu $s1, $zero, $zero
    addiu $s2, $zero, -0x1
    addu $a0, $s3, $zero
.L801D2AA4:
    jal func_80042958
     ori $a1, $zero, 0x1
    addu $s0, $v0, $zero
    bne $s0, $s2, .L801D2A34
     addiu $s1, $s1, 0x1
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L801D2AA4
     addu $a0, $s3, $zero
    ori $s1, $zero, 0x1E
.L801D2AC8:
    addiu $s2, $zero, -0x1
.L801D2ACC:
    lui $a1, %hi(D_801E6D9F)
    lbu $a1, %lo(D_801E6D9F)($a1)
    addu $a0, $s3, $zero
    sll $a1, $a1, 16
    jal func_80042958
     ori $a1, $a1, 0x200
    addu $s0, $v0, $zero
    bne $s0, $s2, .L801D2B00
     addiu $s1, $s1, -0x1
    bne $s1, $zero, .L801D2ACC
     ori $v0, $zero, 0x1
    j .L801D2BA4
     nop
.L801D2B00:
    jal func_80042988
     addu $a0, $s0, $zero
    ori $s1, $zero, 0x1E
    addiu $s2, $zero, -0x1
    addu $a0, $s3, $zero
.L801D2B14:
    jal func_80042958
     ori $a1, $zero, 0x2
    addu $s0, $v0, $zero
    bne $s0, $s2, .L801D2B38
     addiu $s1, $s1, -0x1
    bne $s1, $zero, .L801D2B14
     addu $a0, $s3, $zero
    j .L801D2BA4
     ori $v0, $zero, 0x2
.L801D2B38:
    ori $s1, $zero, 0x1E
    addiu $s2, $zero, -0x1
.L801D2B40:
    lui $a2, %hi(save_bytes_left)
    lw $a2, %lo(save_bytes_left)($a2)
    lui $a1, %hi(save_buffer)
    addiu $a1, $a1, %lo(save_buffer)
    jal func_80042978
     addu $a0, $s0, $zero
    lui $v1, %hi(save_bytes_left)
    lw $v1, %lo(save_bytes_left)($v1)
    nop
    beq $v0, $v1, .L801D2B98
     nop
    beq $v0, $s2, .L801D2B80
     addiu $s1, $s1, -0x1
    subu $v0, $v1, $v0
    lui $at, %hi(save_bytes_left)
    sw $v0, %lo(save_bytes_left)($at)
.L801D2B80:
    bne $s1, $zero, .L801D2B40
     nop
    jal func_80042988
     addu $a0, $s0, $zero
    j .L801D2BA4
     ori $v0, $zero, 0x3
.L801D2B98:
    jal func_80042988
     addu $a0, $s0, $zero
    addu $v0, $zero, $zero
.L801D2BA4:
    lw $ra, 0x220($sp)
    lw $s3, 0x21C($sp)
    lw $s2, 0x218($sp)
    lw $s1, 0x214($sp)
    lw $s0, 0x210($sp)
    addiu $sp, $sp, 0x228
    jr $ra
     nop

# @routine savemenu 801D2BC4 SaveGameToFile
# WHAT IT DOES: Saves the game to one of the fifteen files.
# HOW: It makes the path and hands it on with the file's title. If the file is written the list gets the
#      new preview.
# Entry: the file's number, with FILE_IN_SLOT_2 for the second card. Exit: what WriteSaveFile gives.
.section .text.SaveGameToFile, "ax", @progbits
.globl SaveGameToFile
SaveGameToFile:
    addiu $sp, $sp, -0xA0
    sw $s2, 0x98($sp)
    addu $s2, $a0, $zero
    andi $v0, $s2, 0x10
    sw $ra, 0x9C($sp)
    sw $s1, 0x94($sp)
    beq $v0, $zero, .L801D2BFC
     sw $s0, 0x90($sp)
    addiu $a0, $sp, 0x10
    andi $s0, $s2, 0xF
    lui $s1, %hi(D_801D02B8)
    addiu $s1, $s1, %lo(D_801D02B8)
    j .L801D2C10
     sll $s0, $s0, 2
.L801D2BFC:
    addiu $a0, $sp, 0x10
    andi $s0, $s2, 0xF
    sll $s0, $s0, 2
    lui $s1, %hi(D_801D02C0)
    addiu $s1, $s1, %lo(D_801D02C0)
.L801D2C10:
    lui $at, %hi(first_release_file_names)
    addiu $at, $at, %lo(first_release_file_names)
    addu $at, $at, $s0
    lw $a2, 0x0($at)
    jal sprintf
     addu $a1, $s1, $zero
    addiu $a0, $sp, 0x50
    lui $at, %hi(save_file_names)
    addiu $at, $at, %lo(save_file_names)
    addu $at, $at, $s0
    lw $a2, 0x0($at)
    jal sprintf
     addu $a1, $s1, $zero
    addiu $a0, $sp, 0x10
    andi $s0, $s2, 0xF
    sll $s1, $s0, 2
    lui $at, %hi(save_file_titles)
    addiu $at, $at, %lo(save_file_titles)
    addu $at, $at, $s1
    lw $a2, 0x0($at)
    lui $at, %hi(save_file_number)
    sw $s0, %lo(save_file_number)($at)
    jal WriteSaveFile
     addiu $a1, $sp, 0x50
    addu $t1, $v0, $zero
    sll $v0, $t1, 16
    bne $v0, $zero, .L801D2CE8
     sra $v0, $v0, 16
    lui $v1, %hi(save_previews)
    addiu $v1, $v1, %lo(save_previews)
    addu $v0, $s1, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $a3, $v0, $v1
    lui $a2, %hi(savedGame)
    addiu $a2, $a2, %lo(savedGame)
    addiu $t0, $a2, 0x50
.L801D2CA8:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L801D2CA8
     addiu $a3, $a3, 0x10
    lw $v0, 0x0($a2)
    nop
    sw $v0, 0x0($a3)
    sll $v0, $t1, 16
    sra $v0, $v0, 16
.L801D2CE8:
    lw $ra, 0x9C($sp)
    lw $s2, 0x98($sp)
    lw $s1, 0x94($sp)
    lw $s0, 0x90($sp)
    addiu $sp, $sp, 0xA0
    jr $ra
     nop
