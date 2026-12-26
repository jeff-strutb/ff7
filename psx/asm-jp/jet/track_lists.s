# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine jet 800A334C SetUpCoasterScenery
# WHAT IT DOES: Empties the lists of triangles and track pieces and goes back to the start of the ride.
# HOW: The four pointers go to the beginnings of the loaded runs, and every link is cleared.
# Entry: nothing. Exit: coaster_is_first_frame is 1, so that the first frame takes one step more.
.section .text.SetUpCoasterScenery, "ax", @progbits
.globl SetUpCoasterScenery
SetUpCoasterScenery:
    addu $t0, $zero, $zero
    ori $t1, $zero, 0xFFFF
    lui $a3, %hi(coaster_triangle_links)
    addiu $a3, $a3, %lo(coaster_triangle_links)
    lui $v1, %hi(coaster_triangle_in_runs)
    lw $v1, %lo(coaster_triangle_in_runs)($v1)
    lui $a0, %hi(coaster_triangle_out_runs)
    lw $a0, %lo(coaster_triangle_out_runs)($a0)
    lui $a1, %hi(coaster_piece_in_runs)
    lw $a1, %lo(coaster_piece_in_runs)($a1)
    lui $a2, %hi(coaster_piece_out_runs)
    lw $a2, %lo(coaster_piece_out_runs)($a2)
    ori $v0, $zero, 0xFFFE
    lui $at, %hi(coaster_position)
    sw $v0, %lo(coaster_position)($at)
    lui $at, %hi(coaster_old_position)
    sw $zero, %lo(coaster_old_position)($at)
    lui $at, %hi(coaster_triangles_in)
    sw $v1, %lo(coaster_triangles_in)($at)
    lui $at, %hi(coaster_triangles_out)
    sw $a0, %lo(coaster_triangles_out)($at)
    lui $at, %hi(coaster_pieces_in)
    sw $a1, %lo(coaster_pieces_in)($at)
    lui $at, %hi(coaster_pieces_out)
    sw $a2, %lo(coaster_pieces_out)($at)
.L800A33B0:
    sh $t1, 0x0($a3)
    sh $t1, 0x2($a3)
    addiu $t0, $t0, 0x1
    slti $v0, $t0, 0x2EE0
    bne $v0, $zero, .L800A33B0
     addiu $a3, $a3, 0x4
    lui $at, %hi(coaster_listed_triangles)
    sh $zero, %lo(coaster_listed_triangles)($at)
    addu $t0, $zero, $zero
    ori $a0, $zero, 0xFFFF
    lui $v1, %hi(coaster_piece_links)
    addiu $v1, $v1, %lo(coaster_piece_links)
.L800A33E0:
    sh $a0, 0x0($v1)
    sh $a0, 0x2($v1)
    addiu $t0, $t0, 0x1
    slti $v0, $t0, 0x2328
    bne $v0, $zero, .L800A33E0
     addiu $v1, $v1, 0x4
    ori $v0, $zero, 0x1
    lui $at, %hi(coaster_piece_count)
    sh $zero, %lo(coaster_piece_count)($at)
    lui $at, %hi(coaster_is_first_frame)
    sb $v0, %lo(coaster_is_first_frame)($at)
    jr $ra
     nop

# @routine jet 800A3414 MoveCoasterScenery
# WHAT IT DOES: Moves the view on along the track and brings both lists up to date. Nothing calls it: AddCoasterScenery and
#      RemoveCoasterScenery share its work, the one before the drawing and the other behind it.
# HOW: The place has 18 bits below the step. For each step passed, a run of numbers is added to each list and a run is
#      taken out.
# Entry: how far the car moves. Exit: coaster_position and the step coaster_step are the new ones.
.section .text.MoveCoasterScenery, "ax", @progbits
.globl MoveCoasterScenery
MoveCoasterScenery:
    addiu $sp, $sp, -0x38
    lui $v1, %hi(coaster_position)
    addiu $v1, $v1, %lo(coaster_position)
    sw $ra, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    lw $v0, 0x0($v1)
    addu $s0, $zero, $zero
    addu $a0, $v0, $a0
    lui $at, %hi(coaster_old_position)
    sw $v0, %lo(coaster_old_position)($at)
    srl $v0, $v0, 18
    sw $a0, 0x0($v1)
    srl $a0, $a0, 18
    subu $s1, $a0, $v0
    lui $a0, %hi(coaster_step)
    addiu $a0, $a0, %lo(coaster_step)
    lw $v0, 0x0($a0)
    lui $v1, %hi(coaster_is_first_frame)
    lbu $v1, %lo(coaster_is_first_frame)($v1)
    addu $v0, $v0, $s1
    addu $v1, $s1, $v1
    beq $v1, $zero, .L800A3510
     sw $v0, 0x0($a0)
    lui $s4, %hi(coaster_triangles_in)
    addiu $s4, $s4, %lo(coaster_triangles_in)
    ori $s3, $zero, 0xFFFF
    lui $s2, %hi(coaster_triangles_out)
    addiu $s2, $s2, %lo(coaster_triangles_out)
.L800A3494:
    lw $v1, 0x0($s4)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0x0($s4)
    lhu $a0, 0x0($v1)
    nop
    beq $a0, $s3, .L800A34C4
     nop
    jal ShowSceneryTriangle
     nop
    j .L800A3494
     nop
.L800A34C4:
    lw $v1, 0x0($s2)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0x0($s2)
    lhu $a0, 0x0($v1)
    nop
    beq $a0, $s3, .L800A34F4
     nop
    jal HideSceneryTriangle
     nop
    j .L800A34C4
     nop
.L800A34F4:
    lui $v0, %hi(coaster_is_first_frame)
    lbu $v0, %lo(coaster_is_first_frame)($v0)
    addiu $s0, $s0, 0x1
    addu $v0, $s1, $v0
    sltu $v0, $s0, $v0
    bne $v0, $zero, .L800A3494
     nop
.L800A3510:
    beq $s1, $zero, .L800A359C
     addu $s0, $zero, $zero
    lui $s4, %hi(coaster_pieces_in)
    addiu $s4, $s4, %lo(coaster_pieces_in)
    ori $s3, $zero, 0xFFFF
    lui $s2, %hi(coaster_pieces_out)
    addiu $s2, $s2, %lo(coaster_pieces_out)
.L800A352C:
    lw $v1, 0x0($s4)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0x0($s4)
    lhu $a0, 0x0($v1)
    nop
    beq $a0, $s3, .L800A355C
     nop
    jal ShowTrackPiece
     nop
    j .L800A352C
     nop
.L800A355C:
    lw $v1, 0x0($s2)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0x0($s2)
    lhu $a0, 0x0($v1)
    nop
    beq $a0, $s3, .L800A358C
     nop
    jal HideTrackPiece
     nop
    j .L800A355C
     nop
.L800A358C:
    addiu $s0, $s0, 0x1
    sltu $v0, $s0, $s1
    bne $v0, $zero, .L800A352C
     nop
.L800A359C:
    lui $a0, %hi(coaster_is_first_frame)
    addiu $a0, $a0, %lo(coaster_is_first_frame)
    lbu $v1, 0x0($a0)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A35B8
     nop
    sb $zero, 0x0($a0)
.L800A35B8:
    lw $ra, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine jet 800A35DC AddCoasterScenery
# WHAT IT DOES: Moves the view on along the track and adds what comes into view.
# HOW: The place has 18 bits below the step. For each step passed, the next run of triangles and the next run of track
#      pieces are added.
# Entry: how far the car moves. Exit: coaster_position, the step coaster_step, and coaster_frame_steps, the steps of this frame.
.section .text.AddCoasterScenery, "ax", @progbits
.globl AddCoasterScenery
AddCoasterScenery:
    addiu $sp, $sp, -0x30
    lui $v1, %hi(coaster_position)
    addiu $v1, $v1, %lo(coaster_position)
    sw $ra, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    lw $v0, 0x0($v1)
    addu $s0, $zero, $zero
    addu $a0, $v0, $a0
    lui $at, %hi(coaster_old_position)
    sw $v0, %lo(coaster_old_position)($at)
    srl $v0, $v0, 18
    sw $a0, 0x0($v1)
    srl $a0, $a0, 18
    subu $a0, $a0, $v0
    lui $v1, %hi(coaster_step)
    addiu $v1, $v1, %lo(coaster_step)
    lui $at, %hi(coaster_frame_steps)
    sw $a0, %lo(coaster_frame_steps)($at)
    lw $v0, 0x0($v1)
    lui $a1, %hi(coaster_is_first_frame)
    lbu $a1, %lo(coaster_is_first_frame)($a1)
    addu $v0, $v0, $a0
    addu $a0, $a0, $a1
    beq $a0, $zero, .L800A36A8
     sw $v0, 0x0($v1)
    lui $s1, %hi(coaster_triangles_in)
    addiu $s1, $s1, %lo(coaster_triangles_in)
    ori $s2, $zero, 0xFFFF
.L800A3654:
    lw $v1, 0x0($s1)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0x0($s1)
    lhu $a0, 0x0($v1)
    nop
    beq $a0, $s2, .L800A3684
     nop
    jal ShowSceneryTriangle
     nop
    j .L800A3654
     nop
.L800A3684:
    lui $v1, %hi(coaster_is_first_frame)
    lbu $v1, %lo(coaster_is_first_frame)($v1)
    lui $v0, %hi(coaster_frame_steps)
    lw $v0, %lo(coaster_frame_steps)($v0)
    addiu $s0, $s0, 0x1
    addu $v0, $v0, $v1
    sltu $v0, $s0, $v0
    bne $v0, $zero, .L800A3654
     nop
.L800A36A8:
    lui $v0, %hi(coaster_frame_steps)
    lw $v0, %lo(coaster_frame_steps)($v0)
    nop
    beq $v0, $zero, .L800A3710
     addu $s0, $zero, $zero
    lui $s1, %hi(coaster_pieces_in)
    addiu $s1, $s1, %lo(coaster_pieces_in)
    ori $s2, $zero, 0xFFFF
.L800A36C8:
    lw $v1, 0x0($s1)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0x0($s1)
    lhu $a0, 0x0($v1)
    nop
    beq $a0, $s2, .L800A36F8
     nop
    jal ShowTrackPiece
     nop
    j .L800A36C8
     nop
.L800A36F8:
    lui $v0, %hi(coaster_frame_steps)
    lw $v0, %lo(coaster_frame_steps)($v0)
    addiu $s0, $s0, 0x1
    sltu $v0, $s0, $v0
    bne $v0, $zero, .L800A36C8
     nop
.L800A3710:
    lw $ra, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine jet 800A372C RemoveCoasterScenery
# WHAT IT DOES: Takes out of the lists what went out of view in this frame.
# HOW: As AddCoasterScenery, with the runs of what goes, for the same number of steps.
# Entry: a value not used. Exit: coaster_is_first_frame is 0 from the first frame on.
.section .text.RemoveCoasterScenery, "ax", @progbits
.globl RemoveCoasterScenery
RemoveCoasterScenery:
    lui $v1, %hi(coaster_is_first_frame)
    lbu $v1, %lo(coaster_is_first_frame)($v1)
    lui $v0, %hi(coaster_frame_steps)
    lw $v0, %lo(coaster_frame_steps)($v0)
    addiu $sp, $sp, -0x30
    sw $s0, 0x20($sp)
    addu $s0, $zero, $zero
    sw $ra, 0x2C($sp)
    sw $s2, 0x28($sp)
    addu $v0, $v0, $v1
    beq $v0, $zero, .L800A37BC
     sw $s1, 0x24($sp)
    lui $s1, %hi(coaster_triangles_out)
    addiu $s1, $s1, %lo(coaster_triangles_out)
    ori $s2, $zero, 0xFFFF
.L800A3768:
    lw $v1, 0x0($s1)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0x0($s1)
    lhu $a0, 0x0($v1)
    nop
    beq $a0, $s2, .L800A3798
     nop
    jal HideSceneryTriangle
     nop
    j .L800A3768
     nop
.L800A3798:
    lui $v1, %hi(coaster_is_first_frame)
    lbu $v1, %lo(coaster_is_first_frame)($v1)
    lui $v0, %hi(coaster_frame_steps)
    lw $v0, %lo(coaster_frame_steps)($v0)
    addiu $s0, $s0, 0x1
    addu $v0, $v0, $v1
    sltu $v0, $s0, $v0
    bne $v0, $zero, .L800A3768
     nop
.L800A37BC:
    lui $v0, %hi(coaster_frame_steps)
    lw $v0, %lo(coaster_frame_steps)($v0)
    nop
    beq $v0, $zero, .L800A3824
     addu $s0, $zero, $zero
    lui $s1, %hi(coaster_pieces_out)
    addiu $s1, $s1, %lo(coaster_pieces_out)
    ori $s2, $zero, 0xFFFF
.L800A37DC:
    lw $v1, 0x0($s1)
    nop
    addiu $v0, $v1, 0x2
    sw $v0, 0x0($s1)
    lhu $a0, 0x0($v1)
    nop
    beq $a0, $s2, .L800A380C
     nop
    jal HideTrackPiece
     nop
    j .L800A37DC
     nop
.L800A380C:
    lui $v0, %hi(coaster_frame_steps)
    lw $v0, %lo(coaster_frame_steps)($v0)
    addiu $s0, $s0, 0x1
    sltu $v0, $s0, $v0
    bne $v0, $zero, .L800A37DC
     nop
.L800A3824:
    lui $a0, %hi(coaster_is_first_frame)
    addiu $a0, $a0, %lo(coaster_is_first_frame)
    lbu $v1, 0x0($a0)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A3840
     nop
    sb $zero, 0x0($a0)
.L800A3840:
    lw $ra, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine jet 800A385C ShowSceneryTriangle
# WHAT IT DOES: Adds a triangle to the end of the list of those drawn.
# HOW: The links lie in a table with an entry for each triangle. Its old link is read, but not used.
# Entry: the triangle's number. Exit: nothing.
.section .text.ShowSceneryTriangle, "ax", @progbits
.globl ShowSceneryTriangle
ShowSceneryTriangle:
    addu $a1, $a0, $zero
    andi $v0, $a1, 0xFFFF
    sll $v0, $v0, 2
    lui $t0, %hi(coaster_triangle_links)
    addiu $t0, $t0, %lo(coaster_triangle_links)
    lui $a3, %hi(coaster_listed_triangles)
    addiu $a3, $a3, %lo(coaster_listed_triangles)
    lhu $a0, 0x0($a3)
    nop
    bne $a0, $zero, .L800A38A4
     addu $a2, $v0, $t0
    ori $v0, $zero, 0x1
    lui $at, %hi(coaster_first_triangle)
    sh $a1, %lo(coaster_first_triangle)($at)
    lui $at, %hi(coaster_last_triangle)
    sh $a1, %lo(coaster_last_triangle)($at)
    j .L800A38CC
     sh $v0, 0x0($a3)
.L800A38A4:
    lui $v0, %hi(coaster_last_triangle)
    addiu $v0, $v0, %lo(coaster_last_triangle)
    lhu $v1, 0x0($v0)
    addiu $a0, $a0, 0x1
    sh $v1, 0x0($a2)
    sll $v1, $v1, 2
    addu $v1, $v1, $t0
    sh $a1, 0x2($v1)
    sh $a1, 0x0($v0)
    sh $a0, 0x0($a3)
.L800A38CC:
    jr $ra
     nop

# @routine jet 800A38D4 HideSceneryTriangle
# WHAT IT DOES: Takes a triangle out of the list of those drawn.
# HOW: Its two neighbours are linked with each other, or the list's end is moved. Then its own link is cleared.
# Entry: the triangle's number. Exit: nothing.
.section .text.HideSceneryTriangle, "ax", @progbits
.globl HideSceneryTriangle
HideSceneryTriangle:
    andi $v0, $a0, 0xFFFF
    sll $v0, $v0, 2
    lui $t0, %hi(coaster_triangle_links)
    addiu $t0, $t0, %lo(coaster_triangle_links)
    addu $v0, $v0, $t0
    ori $v1, $zero, 0xFFFF
    lhu $a3, 0x0($v0)
    lhu $a1, 0x2($v0)
    andi $a2, $a3, 0xFFFF
    beq $a2, $v1, .L800A390C
     sll $v0, $a2, 2
    addu $v0, $v0, $t0
    j .L800A3914
     sh $a1, 0x2($v0)
.L800A390C:
    lui $at, %hi(coaster_first_triangle)
    sh $a1, %lo(coaster_first_triangle)($at)
.L800A3914:
    andi $v1, $a1, 0xFFFF
    ori $v0, $zero, 0xFFFF
    beq $v1, $v0, .L800A393C
     sll $v0, $v1, 2
    lui $at, %hi(coaster_triangle_links)
    addiu $at, $at, %lo(coaster_triangle_links)
    addu $at, $at, $v0
    sh $a3, 0x0($at)
    j .L800A3944
     nop
.L800A393C:
    lui $at, %hi(coaster_last_triangle)
    sh $a3, %lo(coaster_last_triangle)($at)
.L800A3944:
    lui $v1, %hi(coaster_triangle_links)
    addiu $v1, $v1, %lo(coaster_triangle_links)
    andi $v0, $a0, 0xFFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    ori $v1, $zero, 0xFFFF
    sh $v1, 0x0($v0)
    sh $v1, 0x2($v0)
    lui $v1, %hi(coaster_listed_triangles)
    addiu $v1, $v1, %lo(coaster_listed_triangles)
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, -0x1
    jr $ra
     sh $v0, 0x0($v1)

# @routine jet 800A3980 ShowTrackPiece
# WHAT IT DOES: Adds a track piece to the end of the list of those drawn.
# HOW: As ShowSceneryTriangle, with the links of the track pieces.
# Entry: the piece's number. Exit: nothing.
.section .text.ShowTrackPiece, "ax", @progbits
.globl ShowTrackPiece
ShowTrackPiece:
    lui $t1, %hi(coaster_piece_count)
    addiu $t1, $t1, %lo(coaster_piece_count)
    lhu $a3, 0x0($t1)
    nop
    bne $a3, $zero, .L800A39D4
     addu $t0, $a0, $zero
    lui $v1, %hi(coaster_piece_links)
    addiu $v1, $v1, %lo(coaster_piece_links)
    andi $v0, $t0, 0xFFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    ori $v1, $zero, 0xFFFF
    sh $v1, 0x0($v0)
    sh $v1, 0x2($v0)
    ori $v0, $zero, 0x1
    lui $at, %hi(coaster_first_piece)
    sh $t0, %lo(coaster_first_piece)($at)
    lui $at, %hi(coaster_last_piece)
    sh $t0, %lo(coaster_last_piece)($at)
    j .L800A3A18
     sh $v0, 0x0($t1)
.L800A39D4:
    addiu $a3, $a3, 0x1
    lui $a2, %hi(coaster_piece_links)
    addiu $a2, $a2, %lo(coaster_piece_links)
    andi $v1, $t0, 0xFFFF
    sll $v1, $v1, 2
    addu $v1, $v1, $a2
    lui $a1, %hi(coaster_last_piece)
    addiu $a1, $a1, %lo(coaster_last_piece)
    lhu $v0, 0x0($a1)
    ori $a0, $zero, 0xFFFF
    sh $a0, 0x2($v1)
    sh $v0, 0x0($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    sh $t0, 0x2($v0)
    sh $t0, 0x0($a1)
    sh $a3, 0x0($t1)
.L800A3A18:
    jr $ra
     nop

# @routine jet 800A3A20 HideTrackPiece
# WHAT IT DOES: Takes a track piece out of the list of those drawn.
# HOW: As HideSceneryTriangle, but its own link is left as it was.
# Entry: the piece's number. Exit: nothing.
.section .text.HideTrackPiece, "ax", @progbits
.globl HideTrackPiece
HideTrackPiece:
    andi $a0, $a0, 0xFFFF
    sll $a0, $a0, 2
    lui $a3, %hi(coaster_piece_links)
    addiu $a3, $a3, %lo(coaster_piece_links)
    addu $a0, $a0, $a3
    ori $v0, $zero, 0xFFFF
    lhu $a2, 0x0($a0)
    lhu $v1, 0x2($a0)
    andi $a1, $a2, 0xFFFF
    beq $a1, $v0, .L800A3A58
     sll $v0, $a1, 2
    addu $v0, $v0, $a3
    j .L800A3A60
     sh $v1, 0x2($v0)
.L800A3A58:
    lui $at, %hi(coaster_first_piece)
    sh $v1, %lo(coaster_first_piece)($at)
.L800A3A60:
    andi $v1, $v1, 0xFFFF
    ori $v0, $zero, 0xFFFF
    beq $v1, $v0, .L800A3A88
     sll $v0, $v1, 2
    lui $at, %hi(coaster_piece_links)
    addiu $at, $at, %lo(coaster_piece_links)
    addu $at, $at, $v0
    sh $a2, 0x0($at)
    j .L800A3A90
     nop
.L800A3A88:
    lui $at, %hi(coaster_last_piece)
    sh $a2, %lo(coaster_last_piece)($at)
.L800A3A90:
    lui $v1, %hi(coaster_piece_count)
    addiu $v1, $v1, %lo(coaster_piece_count)
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, -0x1
    jr $ra
     sh $v0, 0x0($v1)
