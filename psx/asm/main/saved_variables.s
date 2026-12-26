# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 80033A90 ResetSavedVars
# WHAT IT DOES: Clears everything that a saved game keeps, for a new game.
# HOW: Sets the 1280 bytes to 0, empties the party's three places, and gives the few values that are not 0.
#      Then the first member is Cloud, whose number is 0.
# Entry: nothing. Exit: the saved variables and some marks of the kernel.
.section .text.ResetSavedVars, "ax", @progbits
.globl ResetSavedVars
ResetSavedVars:
    ori $v1, $zero, 0x4FF
    lui $v0, %hi(saved_bytes_end)
    addiu $v0, $v0, %lo(saved_bytes_end)
.L80033A9C:
    sb $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L80033A9C
     addiu $v0, $v0, -0x1
    addu $v1, $zero, $zero
    ori $a0, $zero, 0xFF
.L80033AB4:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v1
    sb $a0, 0x0($at)
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $v1
    sb $a0, 0x0($at)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L80033AB4
     ori $v0, $zero, 0x1
    lui $at, %hi(available_characters)
    sh $v0, %lo(available_characters)($at)
    ori $v0, $zero, 0xFF
    lui $at, %hi(musicLocked)
    sb $zero, %lo(musicLocked)($at)
    lui $at, %hi(moviesLocked)
    sb $zero, %lo(moviesLocked)($at)
    lui $at, %hi(battles_are_off)
    sb $zero, %lo(battles_are_off)($at)
    lui $at, %hi(party_members)
    sb $zero, %lo(party_members)($at)
    lui $at, %hi(fieldParty)
    sb $zero, %lo(fieldParty)($at)
    lui $at, %hi(mapName)
    sb $v0, %lo(mapName)($at)
    lui $at, %hi(visible_menu_items_low)
    sb $v0, %lo(visible_menu_items_low)($at)
    lui $at, %hi(visible_menu_items_high)
    sb $v0, %lo(visible_menu_items_high)($at)
    lui $at, %hi(play_seconds)
    sw $zero, %lo(play_seconds)($at)
    lui $at, %hi(countdownTime)
    sw $zero, %lo(countdownTime)($at)
    lui $at, %hi(field_fade_from_red)
    sh $zero, %lo(field_fade_from_red)($at)
    lui $at, %hi(field_fade_from_green)
    sh $zero, %lo(field_fade_from_green)($at)
    lui $at, %hi(field_fade_from_blue)
    sh $zero, %lo(field_fade_from_blue)($at)
    lui $at, %hi(field_movie_camera_off)
    sb $zero, %lo(field_movie_camera_off)($at)
    lui $at, %hi(party_has_changed)
    sb $zero, %lo(party_has_changed)($at)
    jr $ra
     nop
