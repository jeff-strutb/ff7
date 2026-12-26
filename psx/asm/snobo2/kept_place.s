# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800A24F8 RestoreRiderPlace
# WHAT IT DOES: Puts the rider back to the place he was kept at, when he has run into something.
# HOW: Copies the place and the three numbers that belong to it back. His movement stays; what he ran into changes
#      that.
# Entry: saucer_kept_rider_place. Exit: his place, his piece and his triangle.
.section .text.RestoreRiderPlace, "ax", @progbits
.globl RestoreRiderPlace
RestoreRiderPlace:
    lui $v0, %hi(piece_in_part)
    lhu $v0, %lo(piece_in_part)($v0)
    lui $v1, %hi(piece_in_course)
    lhu $v1, %lo(piece_in_course)($v1)
    lui $a0, %hi(face_number)
    lhu $a0, %lo(face_number)($a0)
    lui $t0, %hi(saucer_kept_rider_place)
    addiu $t0, $t0, %lo(saucer_kept_rider_place)
    lui $a3, %hi(kept_rider_place)
    addiu $a3, $a3, %lo(kept_rider_place)
    lw $a1, 0x0($t0)
    lw $a2, 0x4($t0)
    sw $a1, 0x0($a3)
    sw $a2, 0x4($a3)
    lw $a1, 0x8($t0)
    lw $a2, 0xC($t0)
    sw $a1, 0x8($a3)
    sw $a2, 0xC($a3)
    lui $at, %hi(saucer_piece_in_part)
    sh $v0, %lo(saucer_piece_in_part)($at)
    lui $at, %hi(saucer_piece_in_course)
    sh $v1, %lo(saucer_piece_in_course)($at)
    lui $at, %hi(saucer_face_number)
    sh $a0, %lo(saucer_face_number)($at)
    jr $ra
     nop
