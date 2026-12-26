# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine savemenu 801D1950 ComputeSaveChecksum
# WHAT IT DOES: Works out the checksum of a saved game.
# HOW: A 16 bit CRC with the polynomial 0x1021, bit by bit. At the end all bits are turned over.
# Entry: the count of bytes and where they begin. Exit: the checksum.
.section .text.ComputeSaveChecksum, "ax", @progbits
.globl ComputeSaveChecksum
ComputeSaveChecksum:
    ori $v1, $zero, 0xFFFF
    andi $a0, $a0, 0xFFFF
    beq $a0, $zero, .L801D19B8
     addu $a3, $zero, $zero
.L801D1960:
    andi $v0, $a3, 0xFFFF
    addu $v0, $a1, $v0
    lbu $v0, 0x0($v0)
    addu $a2, $zero, $zero
    sll $v0, $v0, 8
    xor $v1, $v1, $v0
    andi $v0, $v1, 0x8000
.L801D197C:
    beq $v0, $zero, .L801D198C
     sll $v0, $v1, 1
    j .L801D1990
     xori $v1, $v0, 0x1021
.L801D198C:
    sll $v1, $v1, 1
.L801D1990:
    addiu $a2, $a2, 0x1
    andi $v0, $a2, 0xFFFF
    sltiu $v0, $v0, 0x8
    bne $v0, $zero, .L801D197C
     andi $v0, $v1, 0x8000
    addiu $a3, $a3, 0x1
    andi $v0, $a3, 0xFFFF
    sltu $v0, $v0, $a0
    bne $v0, $zero, .L801D1960
     nop
.L801D19B8:
    nor $v0, $zero, $v1
    jr $ra
     andi $v0, $v0, 0xFFFF

# @routine savemenu 801D19C4 PrepareMemoryCards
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
    bne $v0, $zero, .L801D1B44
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
    lui $at, %hi(D_8009A028)
    sw $v0, %lo(D_8009A028)($at)
    jal OpenEvent
     addu $a3, $zero, $zero
    lui $a0, 0xF400
    ori $a0, $a0, 0x1
    ori $a1, $zero, 0x2000
    ori $a2, $zero, 0x2000
    lui $at, %hi(D_8009A02C)
    sw $v0, %lo(D_8009A02C)($at)
    jal OpenEvent
     addu $a3, $zero, $zero
    lui $a0, 0xF000
    ori $a0, $a0, 0x11
    ori $a1, $zero, 0x4
    ori $a2, $zero, 0x2000
    lui $at, %hi(D_8009A030)
    sw $v0, %lo(D_8009A030)($at)
    jal OpenEvent
     addu $a3, $zero, $zero
    lui $a0, 0xF000
    ori $a0, $a0, 0x11
    ori $a1, $zero, 0x8000
    ori $a2, $zero, 0x2000
    lui $at, %hi(D_8009A034)
    sw $v0, %lo(D_8009A034)($at)
    jal OpenEvent
     addu $a3, $zero, $zero
    lui $a0, 0xF000
    ori $a0, $a0, 0x11
    ori $a1, $zero, 0x100
    ori $a2, $zero, 0x2000
    lui $at, %hi(D_8009A038)
    sw $v0, %lo(D_8009A038)($at)
    jal OpenEvent
     addu $a3, $zero, $zero
    lui $a0, 0xF000
    ori $a0, $a0, 0x11
    ori $a1, $zero, 0x2000
    ori $a2, $zero, 0x2000
    lui $at, %hi(D_8009A03C)
    sw $v0, %lo(D_8009A03C)($at)
    jal OpenEvent
     addu $a3, $zero, $zero
    lui $at, %hi(D_8009A040)
    sw $v0, %lo(D_8009A040)($at)
    jal InitCARD
     ori $a0, $zero, 0x1
    jal StartCARD
     nop
    jal ChangeClearPAD
     addu $a0, $zero, $zero
    jal func_800429B0
     nop
    jal func_80048988
     addu $a0, $zero, $zero
.L801D1B14:
    lw $a0, 0x0($s0)
    addiu $s0, $s0, 0x4
    jal EnableEvent
     addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x8
    bne $v0, $zero, .L801D1B14
     nop
    jal ExitCriticalSection
     nop
    ori $v0, $zero, 0x1
    lui $at, %hi(card_events_open)
    sw $v0, %lo(card_events_open)($at)
.L801D1B44:
    addu $s1, $zero, $zero
    addu $v1, $zero, $zero
.L801D1B4C:
    lui $at, %hi(card_states)
    addiu $at, $at, %lo(card_states)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_801E8F39)
    addiu $at, $at, %lo(D_801E8F39)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_801E8F3A)
    addiu $at, $at, %lo(D_801E8F3A)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x2
    bne $v0, $zero, .L801D1B4C
     addiu $v1, $v1, 0x3
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine savemenu 801D1BA4 CloseMemoryCards
# WHAT IT DOES: Nothing. It is called when the screen closes.
# HOW: It is empty. The events stay open for the next time.
# Entry: nothing. Exit: nothing.
.section .text.CloseMemoryCards, "ax", @progbits
.globl CloseMemoryCards
CloseMemoryCards:
    jr $ra
     nop

# @routine savemenu 801D1BAC TestCardEvent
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
    jal func_80042A30
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine savemenu 801D1BE0 AreFileNamesEqual
# WHAT IT DOES: Tells whether two names of files are the same.
# HOW: It compares letter by letter until both have ended.
# Entry: the two names, ended with 0. Exit: 1 if they are the same, else 0.
.section .text.AreFileNamesEqual, "ax", @progbits
.globl AreFileNamesEqual
AreFileNamesEqual:
.L801D1BE0:
    lbu $v1, 0x0($a1)
    addiu $a1, $a1, 0x1
    lbu $v0, 0x0($a0)
    nop
    bne $v0, $v1, .L801D1C20
     addiu $a0, $a0, 0x1
    lbu $v0, 0x0($a0)
    nop
    bne $v0, $zero, .L801D1BE0
     nop
    lbu $v0, 0x0($a1)
    nop
    bne $v0, $zero, .L801D1BE0
     ori $v0, $zero, 0x1
    j .L801D1C24
     nop
.L801D1C20:
    addu $v0, $zero, $zero
.L801D1C24:
    jr $ra
     nop

# @routine savemenu 801D1C2C FindSaveFiles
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
    sw $s1, 0x3C($sp)
    addu $s1, $a0, $zero
    sw $s3, 0x44($sp)
    addu $s3, $zero, $zero
    sw $s0, 0x38($sp)
    addu $s0, $zero, $zero
    sw $ra, 0x50($sp)
    sw $s5, 0x4C($sp)
    sw $s4, 0x48($sp)
    sw $s2, 0x40($sp)
.L801D1C58:
    lui $a0, %hi(D_801D0184)
    addiu $a0, $a0, %lo(D_801D0184)
    beq $s1, $zero, .L801D1C70
     nop
    lui $a0, %hi(D_801D017C)
    addiu $a0, $a0, %lo(D_801D017C)
.L801D1C70:
    jal func_80042B70
     addiu $a1, $sp, 0x10
    addu $s2, $v0, $zero
    bne $s2, $zero, .L801D1C98
     addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x64
    bne $v0, $zero, .L801D1C58
     nop
    j .L801D1CF0
     addu $s3, $zero, $zero
.L801D1C98:
    lui $s5, %hi(save_file_names)
    addiu $s5, $s5, %lo(save_file_names)
    ori $s4, $zero, 0x1
    addu $s0, $zero, $zero
.L801D1CA8:
    addu $s1, $s5, $zero
.L801D1CAC:
    lw $a1, 0x0($s1)
    jal AreFileNamesEqual
     addu $a0, $s2, $zero
    beq $v0, $zero, .L801D1CC4
     sllv $v0, $s4, $s0
    or $s3, $s3, $v0
.L801D1CC4:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xF
    bne $v0, $zero, .L801D1CAC
     addiu $s1, $s1, 0x4
    jal func_80042B80
     addu $a0, $s2, $zero
    addu $s2, $v0, $zero
    bne $s2, $zero, .L801D1CA8
     addu $s0, $zero, $zero
    j .L801D1CF4
     andi $v0, $s3, 0xFFFF
.L801D1CF0:
    andi $v0, $s3, 0xFFFF
.L801D1CF4:
    lw $ra, 0x50($sp)
    lw $s5, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine savemenu 801D1D1C GetSavePreview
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

# @routine savemenu 801D1D40 ReadSavePreview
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
    lui $at, %hi(save_bytes_left)
    sw $v0, %lo(save_bytes_left)($at)
    andi $v0, $s2, 0x10
    sw $ra, 0x68($sp)
    sw $s3, 0x64($sp)
    sw $s1, 0x5C($sp)
    beq $v0, $zero, .L801D1D98
     sw $s0, 0x58($sp)
    andi $v0, $s2, 0xF
    sll $v0, $v0, 2
    lui $at, %hi(save_file_names)
    addiu $at, $at, %lo(save_file_names)
    addu $at, $at, $v0
    lw $a2, 0x0($at)
    lui $a1, %hi(D_801D018C)
    addiu $a1, $a1, %lo(D_801D018C)
    j .L801D1DBC
     addiu $a0, $sp, 0x38
.L801D1D98:
    addiu $a0, $sp, 0x38
    andi $v0, $s2, 0xF
    sll $v0, $v0, 2
    lui $at, %hi(save_file_names)
    addiu $at, $at, %lo(save_file_names)
    addu $at, $at, $v0
    lw $a2, 0x0($at)
    lui $a1, %hi(D_801D0194)
    addiu $a1, $a1, %lo(D_801D0194)
.L801D1DBC:
    jal sprintf
     nop
    addiu $a0, $sp, 0x38
    jal func_80042B20
     ori $a1, $zero, 0x1
    addu $s1, $v0, $zero
    addiu $v0, $zero, -0x1
    bne $s1, $v0, .L801D1DE8
     ori $s0, $zero, 0x1E
    j .L801D1F20
     ori $v0, $zero, 0x1
.L801D1DE8:
    addiu $s3, $zero, -0x1
.L801D1DEC:
    lui $a2, %hi(save_bytes_left)
    lw $a2, %lo(save_bytes_left)($a2)
    lui $a1, %hi(save_buffer)
    addiu $a1, $a1, %lo(save_buffer)
    jal func_80042B30
     addu $a0, $s1, $zero
    lui $v1, %hi(save_bytes_left)
    lw $v1, %lo(save_bytes_left)($v1)
    nop
    beq $v0, $v1, .L801D1E44
     nop
    beq $v0, $s3, .L801D1E2C
     addiu $s0, $s0, -0x1
    subu $v0, $v1, $v0
    lui $at, %hi(save_bytes_left)
    sw $v0, %lo(save_bytes_left)($at)
.L801D1E2C:
    bne $s0, $zero, .L801D1DEC
     nop
    jal func_80042B50
     addu $a0, $s1, $zero
    j .L801D1F20
     ori $v0, $zero, 0x2
.L801D1E44:
    jal func_80042B50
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
    lui $a2, %hi(D_801E7138)
    addiu $a2, $a2, %lo(D_801E7138)
    or $v0, $a3, $a2
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L801D1EDC
     addiu $t0, $a2, 0x50
.L801D1E88:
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
    bne $a2, $t0, .L801D1E88
     addiu $a3, $a3, 0x10
    j .L801D1F08
     nop
.L801D1EDC:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L801D1EDC
     addiu $a3, $a3, 0x10
.L801D1F08:
    lwl $v0, 0x3($a2)
    lwr $v0, 0x0($a2)
    nop
    swl $v0, 0x3($a3)
    swr $v0, 0x0($a3)
    addu $v0, $zero, $zero
.L801D1F20:
    lw $ra, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine savemenu 801D1F40 ReadSaveFile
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
    addu $v1, $a0, $zero
    ori $v0, $zero, 0x2000
    lui $at, %hi(save_bytes_left)
    sw $v0, %lo(save_bytes_left)($at)
    andi $v0, $v1, 0x10
    sw $ra, 0x64($sp)
    sw $s2, 0x60($sp)
    sw $s1, 0x5C($sp)
    beq $v0, $zero, .L801D1F94
     sw $s0, 0x58($sp)
    andi $v0, $v1, 0xF
    sll $v0, $v0, 2
    lui $at, %hi(save_file_names)
    addiu $at, $at, %lo(save_file_names)
    addu $at, $at, $v0
    lw $a2, 0x0($at)
    lui $a1, %hi(D_801D018C)
    addiu $a1, $a1, %lo(D_801D018C)
    j .L801D1FB8
     addiu $a0, $sp, 0x38
.L801D1F94:
    addiu $a0, $sp, 0x38
    andi $v0, $v1, 0xF
    sll $v0, $v0, 2
    lui $at, %hi(save_file_names)
    addiu $at, $at, %lo(save_file_names)
    addu $at, $at, $v0
    lw $a2, 0x0($at)
    lui $a1, %hi(D_801D0194)
    addiu $a1, $a1, %lo(D_801D0194)
.L801D1FB8:
    jal sprintf
     nop
    addiu $a0, $sp, 0x38
    jal func_80042B20
     ori $a1, $zero, 0x1
    addu $s0, $v0, $zero
    addiu $v0, $zero, -0x1
    bne $s0, $v0, .L801D1FE4
     ori $s1, $zero, 0x1E
    j .L801D2134
     ori $v0, $zero, 0x1
.L801D1FE4:
    addiu $s2, $zero, -0x1
.L801D1FE8:
    lui $a2, %hi(save_bytes_left)
    lw $a2, %lo(save_bytes_left)($a2)
    lui $a1, %hi(save_buffer)
    addiu $a1, $a1, %lo(save_buffer)
    jal func_80042B30
     addu $a0, $s0, $zero
    lui $a0, %hi(save_bytes_left)
    lw $a0, %lo(save_bytes_left)($a0)
    addu $v1, $v0, $zero
    beq $v1, $a0, .L801D2040
     nop
    beq $v1, $s2, .L801D2028
     addiu $s1, $s1, 0x1
    subu $v0, $a0, $v1
    lui $at, %hi(save_bytes_left)
    sw $v0, %lo(save_bytes_left)($at)
.L801D2028:
    bne $s1, $zero, .L801D1FE8
     nop
    jal func_80042B50
     addu $a0, $s0, $zero
    j .L801D2134
     ori $v0, $zero, 0x2
.L801D2040:
    jal func_80042B50
     addu $a0, $s0, $zero
    lui $a3, %hi(savedGame)
    addiu $a3, $a3, %lo(savedGame)
    lui $a2, %hi(D_801E7138)
    addiu $a2, $a2, %lo(D_801E7138)
    or $v0, $a2, $a3
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L801D20BC
     addiu $t0, $a2, 0x10F0
.L801D2068:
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
    bne $a2, $t0, .L801D2068
     addiu $a3, $a3, 0x10
    j .L801D20E8
     nop
.L801D20BC:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L801D20BC
     addiu $a3, $a3, 0x10
.L801D20E8:
    lwl $v0, 0x3($a2)
    lwr $v0, 0x0($a2)
    nop
    swl $v0, 0x3($a3)
    swr $v0, 0x0($a3)
    addu $v1, $zero, $zero
.L801D2100:
    lui $at, %hi(D_8009C72C)
    addiu $at, $at, %lo(D_8009C72C)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(window_colours)
    addiu $at, $at, %lo(window_colours)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xC
    bne $v0, $zero, .L801D2100
     addu $v0, $zero, $zero
.L801D2134:
    lw $ra, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine savemenu 801D2150 IsRareShiftJisByte
# WHAT IT DOES: Tells whether a byte begins one of the rarer letters of Shift-JIS.
# HOW: It looks for 0x99 to 0x9F and 0xE1 to 0xFC. Nothing calls it.
# Entry: the byte. Exit: 1 if it does, else 0.
.section .text.IsRareShiftJisByte, "ax", @progbits
.globl IsRareShiftJisByte
IsRareShiftJisByte:
    addiu $v0, $a0, 0x67
    andi $v0, $v0, 0xFF
    sltiu $v0, $v0, 0x7
    bne $v0, $zero, .L801D217C
     ori $v0, $zero, 0x1
    addiu $v0, $a0, 0x1F
    andi $v0, $v0, 0xFF
    sltiu $v0, $v0, 0x1C
    bne $v0, $zero, .L801D217C
     ori $v0, $zero, 0x1
    addu $v0, $zero, $zero
.L801D217C:
    jr $ra
     nop

# @routine savemenu 801D2184 IsShiftJisLeadByte
# WHAT IT DOES: Tells whether a byte begins a letter of two bytes in Shift-JIS.
# HOW: It looks for 0x81 to 0x9F and 0xE0 to 0xFC. Nothing calls it.
# Entry: the byte. Exit: 1 if it does, else 0.
.section .text.IsShiftJisLeadByte, "ax", @progbits
.globl IsShiftJisLeadByte
IsShiftJisLeadByte:
    addiu $v0, $a0, 0x7F
    andi $v0, $v0, 0xFF
    sltiu $v0, $v0, 0x1F
    bne $v0, $zero, .L801D21B0
     ori $v0, $zero, 0x1
    addiu $v0, $a0, 0x20
    andi $v0, $v0, 0xFF
    sltiu $v0, $v0, 0x1D
    bne $v0, $zero, .L801D21B0
     ori $v0, $zero, 0x1
    addu $v0, $zero, $zero
.L801D21B0:
    jr $ra
     nop

# @routine savemenu 801D21B8 CopySaveTitle
# WHAT IT DOES: Copies the title of a file.
# HOW: All 64 bytes, one by one. The Japanese release copies letter by letter, one or two bytes each, and
#      ends after the closing 0.
# Entry: where it goes and the title. Exit: nothing.
.section .text.CopySaveTitle, "ax", @progbits
.globl CopySaveTitle
CopySaveTitle:
    addu $v1, $zero, $zero
.L801D21BC:
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    addiu $v1, $v1, 0x1
    sb $v0, 0x0($a0)
    slti $v0, $v1, 0x40
    bne $v0, $zero, .L801D21BC
     addiu $a0, $a0, 0x1
    jr $ra
     nop

# @routine savemenu 801D21E0 SetSavedTextLimit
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

# @routine savemenu 801D21F0 CopySavedText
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
    blez $v0, .L801D2240
     addu $v1, $zero, $zero
    ori $a2, $zero, 0xFF
.L801D220C:
    lbu $v0, 0x0($a1)
    nop
    sb $v0, 0x0($a0)
    lbu $v0, 0x0($a1)
    nop
    beq $v0, $a2, .L801D2240
     addiu $a0, $a0, 0x1
    lui $v0, %hi(save_text_length)
    lw $v0, %lo(save_text_length)($v0)
    addiu $v1, $v1, 0x1
    slt $v0, $v1, $v0
    bne $v0, $zero, .L801D220C
     addiu $a1, $a1, 0x1
.L801D2240:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine savemenu 801D224C FillSavePreview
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
.L801D2260:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009C6E9)
    addiu $at, $at, %lo(D_8009C6E9)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L801D2260
     nop
    jal SetSavedTextLimit
     ori $a0, $zero, 0x10
    addu $v1, $zero, $zero
    lui $a0, %hi(D_8009C6EC)
    addiu $a0, $a0, %lo(D_8009C6EC)
    addu $s1, $zero, $zero
.L801D22AC:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L801D2370
     sll $s0, $a1, 5
    addu $s0, $s0, $a1
    sll $s0, $s0, 2
    addiu $a1, $a0, 0x5C
    jal CopySavedText
     addu $a1, $s0, $a1
    lui $at, %hi(D_8009C739)
    addiu $at, $at, %lo(D_8009C739)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009C6E8)
    sb $v0, %lo(D_8009C6E8)($at)
    lui $at, %hi(D_8009D85C)
    addiu $at, $at, %lo(D_8009D85C)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009C6FC)
    sh $v0, %lo(D_8009C6FC)($at)
    lui $at, %hi(D_8009D85E)
    addiu $at, $at, %lo(D_8009D85E)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009C6FE)
    sh $v0, %lo(D_8009C6FE)($at)
    lui $at, %hi(D_8009D860)
    addiu $at, $at, %lo(D_8009D860)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009C700)
    sh $v0, %lo(D_8009C700)($at)
    lui $at, %hi(D_8009D862)
    addiu $at, $at, %lo(D_8009D862)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009C702)
    sh $v0, %lo(D_8009C702)($at)
    j .L801D2384
     addu $v1, $zero, $zero
.L801D2370:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L801D22AC
     addiu $s1, $s1, 0x440
    addu $v1, $zero, $zero
.L801D2384:
    lui $at, %hi(window_colours)
    addiu $at, $at, %lo(window_colours)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009C72C)
    addiu $at, $at, %lo(D_8009C72C)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xC
    bne $v0, $zero, .L801D2384
     nop
    lui $v0, %hi(party_gil)
    lw $v0, %lo(party_gil)($v0)
    lui $v1, %hi(play_seconds)
    lw $v1, %lo(play_seconds)($v1)
    lui $s0, %hi(D_8009C704)
    addiu $s0, $s0, %lo(D_8009C704)
    sw $v0, 0x0($s0)
    lui $at, %hi(D_8009C708)
    sw $v1, %lo(D_8009C708)($at)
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

# @routine savemenu 801D2408 WriteSaveFile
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
    addu $s3, $a0, $zero
    sw $s1, 0x214($sp)
    addu $s1, $a1, $zero
    sw $ra, 0x220($sp)
    sw $s2, 0x218($sp)
    jal FillSavePreview
     sw $s0, 0x210($sp)
    lui $s0, %hi(save_header)
    addiu $s0, $s0, %lo(save_header)
    addiu $a0, $s0, 0x4
    ori $v0, $zero, 0x2000
    lui $at, %hi(save_bytes_left)
    sw $v0, %lo(save_bytes_left)($at)
    ori $v0, $zero, 0x53
    sb $v0, 0x0($s0)
    ori $v0, $zero, 0x43
    lui $at, %hi(D_801E6D39)
    sb $v0, %lo(D_801E6D39)($at)
    ori $v0, $zero, 0x11
    lui $at, %hi(D_801E6D3A)
    sb $v0, %lo(D_801E6D3A)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_801E6D3B)
    sb $v0, %lo(D_801E6D3B)($at)
    jal CopySaveTitle
     addu $a1, $s1, $zero
    ori $v0, $zero, 0x1B
    addiu $s0, $s0, 0x5F
.L801D2480:
    sb $zero, 0x0($s0)
    addiu $v0, $v0, -0x1
    bgez $v0, .L801D2480
     addiu $s0, $s0, -0x1
    lui $s0, %hi(D_8009C708)
    addiu $s0, $s0, %lo(D_8009C708)
    lw $a0, 0x0($s0)
    jal GetHours
     nop
    andi $v0, $v0, 0xFF
    lui $s1, 0xCCCC
    ori $s1, $s1, 0xCCCD
    multu $v0, $s1
    lw $a0, 0x0($s0)
    mfhi $t2
    srl $a1, $t2, 3
    andi $v1, $a1, 0xFF
    sll $v1, $v1, 1
    addiu $a2, $v1, 0x20
    andi $a2, $a2, 0xFF
    lui $at, %hi(shift_jis_letters)
    addiu $at, $at, %lo(shift_jis_letters)
    addu $at, $at, $a2
    lbu $v1, 0x0($at)
    lui $s0, %hi(D_801E6D52)
    addiu $s0, $s0, %lo(D_801E6D52)
    sb $v1, 0x0($s0)
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    andi $v0, $v0, 0xFF
    sll $v0, $v0, 1
    lui $at, %hi(D_801DEF09)
    addiu $at, $at, %lo(D_801DEF09)
    addu $at, $at, $a2
    lbu $v1, 0x0($at)
    addiu $a2, $v0, 0x20
    lui $at, %hi(D_801E6D53)
    sb $v1, %lo(D_801E6D53)($at)
    andi $v1, $a2, 0xFF
    lui $at, %hi(shift_jis_letters)
    addiu $at, $at, %lo(shift_jis_letters)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(D_801E6D54)
    sb $v0, %lo(D_801E6D54)($at)
    lui $at, %hi(D_801DEF09)
    addiu $at, $at, %lo(D_801DEF09)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(D_801E6D55)
    sb $v0, %lo(D_801E6D55)($at)
    jal GetMinutes
     addiu $s0, $s0, 0x66
    andi $v0, $v0, 0xFF
    multu $v0, $s1
    lui $t0, %hi(save_icons)
    addiu $t0, $t0, %lo(save_icons)
    lui $a0, %hi(save_file_number)
    lw $a0, %lo(save_file_number)($a0)
    mfhi $t2
    srl $a1, $t2, 3
    andi $v1, $a1, 0xFF
    sll $v1, $v1, 1
    addiu $a2, $v1, 0x20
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
    lui $at, %hi(D_801E6D58)
    sb $a0, %lo(D_801E6D58)($at)
    lui $at, %hi(D_801DEF09)
    addiu $at, $at, %lo(D_801DEF09)
    addu $at, $at, $a3
    lbu $v1, 0x0($at)
    addiu $a2, $v0, 0x20
    lui $at, %hi(D_801E6D59)
    sb $v1, %lo(D_801E6D59)($at)
    andi $v1, $a2, 0xFF
    lui $at, %hi(shift_jis_letters)
    addiu $at, $at, %lo(shift_jis_letters)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    or $a0, $t1, $s0
    lui $at, %hi(D_801E6D5A)
    sb $v0, %lo(D_801E6D5A)($at)
    lui $at, %hi(D_801DEF09)
    addiu $at, $at, %lo(D_801DEF09)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $v1, %hi(save_file_number)
    lw $v1, %lo(save_file_number)($v1)
    andi $a0, $a0, 0x3
    lui $at, %hi(D_801E6D5B)
    sb $v0, %lo(D_801E6D5B)($at)
    sll $v0, $v1, 7
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v0, $v0, $t0
    lui $a3, %hi(D_801E6D98)
    addiu $a3, $a3, %lo(D_801E6D98)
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
    beq $a0, $zero, .L801D273C
     addiu $a2, $t1, 0x80
.L801D26E8:
    lwl $v0, 0x3($t1)
    lwr $v0, 0x0($t1)
    lwl $v1, 0x7($t1)
    lwr $v1, 0x4($t1)
    lwl $a0, 0xB($t1)
    lwr $a0, 0x8($t1)
    lwl $a1, 0xF($t1)
    lwr $a1, 0xC($t1)
    swl $v0, 0x3($s0)
    swr $v0, 0x0($s0)
    swl $v1, 0x7($s0)
    swr $v1, 0x4($s0)
    swl $a0, 0xB($s0)
    swr $a0, 0x8($s0)
    swl $a1, 0xF($s0)
    swr $a1, 0xC($s0)
    addiu $t1, $t1, 0x10
    bne $t1, $a2, .L801D26E8
     addiu $s0, $s0, 0x10
    j .L801D2768
     nop
.L801D273C:
    lw $v0, 0x0($t1)
    lw $v1, 0x4($t1)
    lw $a0, 0x8($t1)
    lw $a1, 0xC($t1)
    sw $v0, 0x0($s0)
    sw $v1, 0x4($s0)
    sw $a0, 0x8($s0)
    sw $a1, 0xC($s0)
    addiu $t1, $t1, 0x10
    bne $t1, $a2, .L801D273C
     addiu $s0, $s0, 0x10
.L801D2768:
    lui $a3, %hi(save_buffer)
    addiu $a3, $a3, %lo(save_buffer)
    lui $a2, %hi(save_header)
    addiu $a2, $a2, %lo(save_header)
    or $v0, $a2, $a3
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L801D27DC
     addiu $t0, $a2, 0x200
.L801D2788:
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
    bne $a2, $t0, .L801D2788
     addiu $a3, $a3, 0x10
    j .L801D280C
     ori $a0, $zero, 0x10F0
.L801D27DC:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L801D27DC
     addiu $a3, $a3, 0x10
    ori $a0, $zero, 0x10F0
.L801D280C:
    lui $s0, %hi(D_8009C6E8)
    addiu $s0, $s0, %lo(D_8009C6E8)
    addu $a1, $s0, $zero
    ori $v0, $zero, 0x1
    lui $at, %hi(isBattlePaused)
    sb $v0, %lo(isBattlePaused)($at)
    jal ComputeSaveChecksum
     nop
    lui $a3, %hi(D_801E7138)
    addiu $a3, $a3, %lo(D_801E7138)
    addiu $a2, $s0, -0x4
    or $v1, $a2, $a3
    andi $v1, $v1, 0x3
    andi $v0, $v0, 0xFFFF
    beq $v1, $zero, .L801D28BC
     sw $v0, -0x4($s0)
    addiu $t0, $s0, 0x10EC
.L801D2850:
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
    bne $a2, $t0, .L801D2850
     addiu $a3, $a3, 0x10
    j .L801D28EC
     nop
.L801D28A4:
    jal func_80042B90
     addu $a0, $s3, $zero
    jal func_80042B50
     addu $a0, $s0, $zero
    j .L801D2938
     ori $s1, $zero, 0x1E
.L801D28BC:
    addiu $t0, $s0, 0x10EC
.L801D28C0:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L801D28C0
     addiu $a3, $a3, 0x10
.L801D28EC:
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
.L801D2914:
    jal func_80042B20
     ori $a1, $zero, 0x1
    addu $s0, $v0, $zero
    bne $s0, $s2, .L801D28A4
     addiu $s1, $s1, 0x1
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L801D2914
     addu $a0, $s3, $zero
    ori $s1, $zero, 0x1E
.L801D2938:
    addiu $s2, $zero, -0x1
.L801D293C:
    lui $a1, %hi(D_801E6D3B)
    lbu $a1, %lo(D_801E6D3B)($a1)
    addu $a0, $s3, $zero
    sll $a1, $a1, 16
    jal func_80042B20
     ori $a1, $a1, 0x200
    addu $s0, $v0, $zero
    bne $s0, $s2, .L801D2970
     addiu $s1, $s1, -0x1
    bne $s1, $zero, .L801D293C
     ori $v0, $zero, 0x1
    j .L801D2A14
     nop
.L801D2970:
    jal func_80042B50
     addu $a0, $s0, $zero
    ori $s1, $zero, 0x1E
    addiu $s2, $zero, -0x1
    addu $a0, $s3, $zero
.L801D2984:
    jal func_80042B20
     ori $a1, $zero, 0x2
    addu $s0, $v0, $zero
    bne $s0, $s2, .L801D29A8
     addiu $s1, $s1, -0x1
    bne $s1, $zero, .L801D2984
     addu $a0, $s3, $zero
    j .L801D2A14
     ori $v0, $zero, 0x2
.L801D29A8:
    ori $s1, $zero, 0x1E
    addiu $s2, $zero, -0x1
.L801D29B0:
    lui $a2, %hi(save_bytes_left)
    lw $a2, %lo(save_bytes_left)($a2)
    lui $a1, %hi(save_buffer)
    addiu $a1, $a1, %lo(save_buffer)
    jal func_80042B40
     addu $a0, $s0, $zero
    lui $v1, %hi(save_bytes_left)
    lw $v1, %lo(save_bytes_left)($v1)
    nop
    beq $v0, $v1, .L801D2A08
     nop
    beq $v0, $s2, .L801D29F0
     addiu $s1, $s1, -0x1
    subu $v0, $v1, $v0
    lui $at, %hi(save_bytes_left)
    sw $v0, %lo(save_bytes_left)($at)
.L801D29F0:
    bne $s1, $zero, .L801D29B0
     nop
    jal func_80042B50
     addu $a0, $s0, $zero
    j .L801D2A14
     ori $v0, $zero, 0x3
.L801D2A08:
    jal func_80042B50
     addu $a0, $s0, $zero
    addu $v0, $zero, $zero
.L801D2A14:
    lw $ra, 0x220($sp)
    lw $s3, 0x21C($sp)
    lw $s2, 0x218($sp)
    lw $s1, 0x214($sp)
    lw $s0, 0x210($sp)
    addiu $sp, $sp, 0x228
    jr $ra
     nop

# @routine savemenu 801D2A34 SaveGameToFile
# WHAT IT DOES: Saves the game to one of the fifteen files.
# HOW: It makes the path and hands it on with the file's title. If the file is written the list gets the
#      new preview.
# Entry: the file's number, with FILE_IN_SLOT_2 for the second card. Exit: what WriteSaveFile gives.
.section .text.SaveGameToFile, "ax", @progbits
.globl SaveGameToFile
SaveGameToFile:
    addiu $sp, $sp, -0x60
    sw $s0, 0x50($sp)
    addu $s0, $a0, $zero
    andi $v0, $s0, 0x10
    sw $ra, 0x58($sp)
    beq $v0, $zero, .L801D2A78
     sw $s1, 0x54($sp)
    andi $v0, $s0, 0xF
    sll $v0, $v0, 2
    lui $at, %hi(save_file_names)
    addiu $at, $at, %lo(save_file_names)
    addu $at, $at, $v0
    lw $a2, 0x0($at)
    lui $a1, %hi(D_801D018C)
    addiu $a1, $a1, %lo(D_801D018C)
    j .L801D2A9C
     addiu $a0, $sp, 0x10
.L801D2A78:
    addiu $a0, $sp, 0x10
    andi $v0, $s0, 0xF
    sll $v0, $v0, 2
    lui $at, %hi(save_file_names)
    addiu $at, $at, %lo(save_file_names)
    addu $at, $at, $v0
    lw $a2, 0x0($at)
    lui $a1, %hi(D_801D0194)
    addiu $a1, $a1, %lo(D_801D0194)
.L801D2A9C:
    jal sprintf
     andi $s0, $s0, 0xF
    sll $s1, $s0, 2
    lui $at, %hi(save_file_titles)
    addiu $at, $at, %lo(save_file_titles)
    addu $at, $at, $s1
    lw $a1, 0x0($at)
    lui $at, %hi(save_file_number)
    sw $s0, %lo(save_file_number)($at)
    jal WriteSaveFile
     addiu $a0, $sp, 0x10
    addu $t1, $v0, $zero
    sll $v0, $t1, 16
    bne $v0, $zero, .L801D2B40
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
.L801D2B00:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L801D2B00
     addiu $a3, $a3, 0x10
    lw $v0, 0x0($a2)
    nop
    sw $v0, 0x0($a3)
    sll $v0, $t1, 16
    sra $v0, $v0, 16
.L801D2B40:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop
