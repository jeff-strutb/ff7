# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 800144B4 BattleFileSector
# WHAT IT DOES: Tells where on the disc a file of the battle's table begins.
# HOW: Reads the first word of the table's entry.
# Entry: the file's number. Exit: its first sector.
.section .text.BattleFileSector, "ax", @progbits
.globl BattleFileSector
BattleFileSector:
    sll $a0, $a0, 3
    lui $at, %hi(battle_files)
    addu $at, $at, $a0
    lw $v0, %lo(battle_files)($at)
    jr $ra
     nop

# @routine main 800144CC DiscSeekSector
# WHAT IT DOES: Moves the disc's head to a sector.
# HOW: Asks the disc reader for it, with nothing to call when it is there.
# Entry: the sector. Exit: nothing.
.section .text.DiscSeekSector, "ax", @progbits
.globl DiscSeekSector
DiscSeekSector:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal DiscSeek
     addu $a1, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 800144EC BattleFileSeek
# WHAT IT DOES: Moves the disc's head to a file of the battle's table. Nothing is known to reach it.
# HOW: Looks the file's sector up and passes it on.
# Entry: the file's number. Exit: nothing.
.section .text.BattleFileSeek, "ax", @progbits
.globl BattleFileSeek
BattleFileSeek:
    addiu $sp, $sp, -0x18
    sll $a0, $a0, 3
    sw $ra, 0x10($sp)
    lui $at, %hi(battle_files)
    addu $at, $at, $a0
    lw $a0, %lo(battle_files)($at)
    jal DiscSeekSector
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001451C NextProgramLoad
# WHAT IT DOES: Starts to load the program that follows the battle, the field or the world map.
# HOW: Sector, size and place were left in globals before the battle began.
# Entry: nothing. Exit: nothing; the load runs on by itself.
.section .text.NextProgramLoad, "ax", @progbits
.globl NextProgramLoad
NextProgramLoad:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(next_program_sector)
    lw $a0, %lo(next_program_sector)($a0)
    lui $a1, %hi(next_program_size)
    lw $a1, %lo(next_program_size)($a1)
    lui $a2, %hi(next_program_memory)
    lw $a2, %lo(next_program_memory)($a2)
    sw $ra, 0x10($sp)
    jal DiscRead
     addu $a3, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80014554 BattleFileLoad
# WHAT IT DOES: Starts to load a file of the battle's table.
# HOW: Looks sector and size up and hands them to the disc reader.
# Entry: the file's number, where it goes, what to call when it is there. Exit: nothing.
.section .text.BattleFileLoad, "ax", @progbits
.globl BattleFileLoad
BattleFileLoad:
    addiu $sp, $sp, -0x18
    addu $a3, $a2, $zero
    sll $v0, $a0, 3
    addu $a2, $a1, $zero
    sw $ra, 0x10($sp)
    lui $at, %hi(battle_files)
    addu $at, $at, $v0
    lw $a0, %lo(battle_files)($at)
    lui $at, %hi(D_80048BC0)
    addu $at, $at, $v0
    lw $a1, %lo(D_80048BC0)($at)
    jal DiscRead
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80014598 DiscWait
# WHAT IT DOES: Waits until the disc reader has nothing more to do.
# HOW: Steps the reader until it says it is done, and calls a routine each time it is not.
# Entry: the routine to call while waiting, or none. Exit: nothing.
.section .text.DiscWait, "ax", @progbits
.globl DiscWait
DiscWait:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
.L800145A8:
    jal DiscStep
     nop
    beq $v0, $zero, .L800145D0
     nop
    beq $s0, $zero, .L800145A8
     nop
    jalr $s0
     nop
    j .L800145A8
     nop
.L800145D0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 800145E4 BattleNothing
# WHAT IT DOES: Nothing. Nothing is known to reach it.
# HOW: An empty routine.
# Entry: nothing. Exit: nothing.
.section .text.BattleNothing, "ax", @progbits
.globl BattleNothing
BattleNothing:
    jr $ra
     nop

# @routine main 800145EC BattleFileTableLoad
# WHAT IT DOES: Reads the battle's table of files from the disc.
# HOW: Loads one sector to the stack and copies the ten entries over the table in the program.
# Entry: nothing. Exit: battle_files is filled.
.section .text.BattleFileTableLoad, "ax", @progbits
.globl BattleFileTableLoad
BattleFileTableLoad:
    addiu $sp, $sp, -0x818
    sw $ra, 0x810($sp)
    ori $a0, $zero, 0x266
    ori $a1, $zero, 0x800
    addiu $a2, $sp, 0x10
    jal DiscRead
     addu $a3, $zero, $zero
    jal DiscWait
     addu $a0, $zero, $zero
    lui $a0, %hi(battle_files)
    addiu $a0, $a0, %lo(battle_files)
    addiu $a1, $sp, 0x10
    jal CopyWords
     ori $a2, $zero, 0x50
    lw $ra, 0x810($sp)
    addiu $sp, $sp, 0x818
    jr $ra
     nop

# @routine main 80014634 BattleProgramRun
# WHAT IT DOES: Loads a program of the battle and runs it.
# HOW: Reads it packed to the buffer, waits, unpacks it to the place it runs at and calls its start.
# Entry: the file's number, the program's first routine. Exit: nothing, after the program has ended.
.section .text.BattleProgramRun, "ax", @progbits
.globl BattleProgramRun
BattleProgramRun:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    lui $a1, 0x801B
    sw $ra, 0x14($sp)
    jal BattleFileLoad
     addu $a2, $zero, $zero
    jal DiscWait
     addu $a0, $zero, $zero
    lui $a0, 0x801B
    jal UnpackBinWithClearedEnd
     lui $a1, 0x800A
    jalr $s0
     nop
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80014680 BattleRun
# WHAT IT DOES: Runs the battle, and the battle's test menu, until the game is in another mode.
# HOW: Mode 2 starts the swirl and the battle program. Mode 4 starts BROM.X. Every other mode ends
#      the loop.
# Entry: the game's mode in game_mode. Exit: nothing.
.section .text.BattleRun, "ax", @progbits
.globl BattleRun
BattleRun:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addiu $s0, $zero, -0x1
    sw $s2, 0x18($sp)
    ori $s2, $zero, 0x2
    sw $s1, 0x14($sp)
    ori $s1, $zero, 0x4
    sw $ra, 0x1C($sp)
.L800146A0:
    lui $v0, %hi(game_mode)
    lhu $v0, %lo(game_mode)($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $s2, .L800146E4
     nop
    bne $v0, $s1, .L80014704
     nop
    jal DiscWait
     addu $a0, $zero, $zero
    lui $a1, %hi(RunBattleChooser)
    addiu $a1, $a1, %lo(RunBattleChooser)
    jal BattleProgramRun
     ori $a0, $zero, 0x3
    j .L80014708
     nop
.L800146E4:
    jal SwirlStart
     nop
    lui $a1, %hi(BattleMainLoop)
    addiu $a1, $a1, %lo(BattleMainLoop)
    jal BattleProgramRun
     ori $a0, $zero, 0x5
    j .L80014708
     nop
.L80014704:
    addu $s0, $zero, $zero
.L80014708:
    bne $s0, $zero, .L800146A0
     nop
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8001472C KernelUnpack
# WHAT IT DOES: Unpacks KERNEL.BIN once it is in memory: the game's tables and all its texts.
# HOW: Goes through the archive. The first nine kinds have a table of their own each, or none. A text
#      gets the next free piece of the text memory, as long as its number says.
# Entry: the archive at 801B0000. Exit: nothing.
.section .text.KernelUnpack, "ax", @progbits
.globl KernelUnpack
KernelUnpack:
    addiu $sp, $sp, -0x28
    lui $a0, 0x801B
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    jal SetBinArchive
     sw $s0, 0x10($sp)
    ori $s3, $zero, 0xFFFF
    ori $s2, $zero, 0x9
    lui $s1, %hi(kernel_table_places)
    addiu $s1, $s1, %lo(kernel_table_places)
.L8001475C:
    jal GetBinEntryType
     nop
    andi $s0, $v0, 0xFFFF
    beq $s0, $s3, .L800147C0
     nop
    jal GetBinEntrySize
     nop
    bne $s0, $s2, .L80014798
     andi $a0, $v0, 0xFFFF
    jal ReserveKernelText
     nop
    jal UnpackNextBinEntry
     addu $a0, $v0, $zero
    j .L8001475C
     nop
.L80014798:
    sll $v0, $s0, 2
    addu $v0, $v0, $s1
    lw $a0, 0x0($v0)
    nop
    beq $a0, $zero, .L8001475C
     nop
    jal UnpackNextBinEntry
     nop
    j .L8001475C
     nop
.L800147C0:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 800147E0 WindowUnpack
# WHAT IT DOES: Unpacks WINDOW.BIN once it is in memory: the menu's pictures and the letters' widths.
# HOW: Kind 0 is a picture. It is unpacked to a buffer and, when the screen is idle, moved to the
#      picture memory. Kind 1 goes to the table of widths.
# Entry: the archive at 801B0000. Exit: nothing.
.section .text.WindowUnpack, "ax", @progbits
.globl WindowUnpack
WindowUnpack:
    addiu $sp, $sp, -0x20
    lui $a0, 0x801B
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    jal SetBinArchive
     sw $s0, 0x10($sp)
    ori $s1, $zero, 0xFFFF
    ori $s0, $zero, 0x1
.L80014800:
    jal GetBinEntryType
     nop
    andi $v0, $v0, 0xFFFF
    beq $v0, $s1, .L80014864
     nop
    beq $v0, $zero, .L8001482C
     nop
    beq $v0, $s0, .L8001484C
     nop
    j .L80014800
     nop
.L8001482C:
    jal UnpackNextBinEntry
     lui $a0, 0x801C
    jal DrawWait
     nop
    jal PictureLoad
     lui $a0, 0x801C
    j .L80014800
     nop
.L8001484C:
    lui $a0, %hi(letter_width_table)
    addiu $a0, $a0, %lo(letter_width_table)
    jal UnpackNextBinEntry
     nop
    j .L80014800
     nop
.L80014864:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 8001487C BattleSettingsClear
# WHAT IT DOES: Clears what is left of the last battle's settings.
# HOW: Sets two globals to 0.
# Entry: nothing. Exit: multiPartyBattleFlags and battleExitFlags are 0.
.section .text.BattleSettingsClear, "ax", @progbits
.globl BattleSettingsClear
BattleSettingsClear:
    sw $zero, %gp_rel(multiPartyBattleFlags)($gp)
    lui $at, %hi(battleExitFlags)
    sh $zero, %lo(battleExitFlags)($at)
    jr $ra
     nop

# @routine main 80014890 KernelInit
# WHAT IT DOES: Sets up what the battle and the menus share when the game starts.
# HOW: Clears the settings, reads the table of files, empties the text memory, then loads WINDOW.BIN
#      and KERNEL.BIN one after the other. Each is unpacked by the routine called when it is there.
# Entry: nothing. Exit: 1.
.section .text.KernelInit, "ax", @progbits
.globl KernelInit
KernelInit:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal BattleSettingsClear
     nop
    lui $v0, 0x1F80
    sw $v0, %gp_rel(currentAttack)($gp)
    lui $v0, %hi(letter_width_table)
    addiu $v0, $v0, %lo(letter_width_table)
    lui $at, %hi(letter_widths)
    sw $v0, %lo(letter_widths)($at)
    jal BattleFileTableLoad
     nop
    jal TextSectionsClear
     nop
    ori $a0, $zero, 0x1
    lui $a2, %hi(WindowUnpack)
    addiu $a2, $a2, %lo(WindowUnpack)
    jal BattleFileLoad
     lui $a1, 0x801B
    jal DiscWait
     addu $a0, $zero, $zero
    ori $a0, $zero, 0x2
    lui $a2, %hi(KernelUnpack)
    addiu $a2, $a2, %lo(KernelUnpack)
    jal BattleFileLoad
     lui $a1, 0x801B
    jal DiscWait
     addu $a0, $zero, $zero
    lw $ra, 0x10($sp)
    ori $v0, $zero, 0x1
    jr $ra
     addiu $sp, $sp, 0x18

# @routine main 80014910 SavedGameInit
# WHAT IT DOES: Sets the saved game back to the one a new game starts with.
# HOW: Loads KERNEL.BIN again and unpacks its entry of kind 3 over the characters and all after them.
# Entry: nothing. Exit: nothing.
.section .text.SavedGameInit, "ax", @progbits
.globl SavedGameInit
SavedGameInit:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal BattleSettingsClear
     nop
    ori $a0, $zero, 0x2
    lui $a1, 0x801B
    jal BattleFileLoad
     addu $a2, $zero, $zero
    jal DiscWait
     addu $a0, $zero, $zero
    lui $a0, 0x801B
    lui $a1, %hi(character_records)
    addiu $a1, $a1, %lo(character_records)
    jal UnpackBinEntryOfType
     ori $a2, $zero, 0x3
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001495C PictureLoad
# WHAT IT DOES: Moves a picture, with its palette if it has one, to the picture memory.
# HOW: The palette's block comes first and says how long it is. The picture's block follows it and
#      is laid out the same.
# Entry: the picture. Exit: nothing.
.section .text.PictureLoad, "ax", @progbits
.globl PictureLoad
PictureLoad:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lw $v0, 0x4($s0)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L8001499C
     addiu $a0, $s0, 0xC
    jal LoadImage
     addiu $a1, $s0, 0x14
    lw $v0, 0x8($s0)
    nop
    srl $v0, $v0, 2
    sll $v0, $v0, 2
    addu $s0, $s0, $v0
.L8001499C:
    addiu $a0, $s0, 0xC
    jal LoadImage
     addiu $a1, $s0, 0x14
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 800149BC DrawWait
# WHAT IT DOES: Waits until everything that was to be drawn is drawn.
# HOW: Asks Sony's library to wait.
# Entry: nothing. Exit: nothing.
.section .text.DrawWait, "ax", @progbits
.globl DrawWait
DrawWait:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal DrawSync
     addu $a0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
